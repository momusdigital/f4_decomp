// src/f4staging/f4blk_140330000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <stddef.h>
#include <xmmintrin.h>

// @f4 0x140336050
namespace f4m_140336050 {
struct ActorValueInfo;
struct BGSDestructibleObjectForm;
struct BGSFeaturedItemMessage;
struct BGSKeyword;
struct BGSKeywordForm;
struct BGSLocalizedString;
struct BGSLocalizedStringDL;
struct BGSMaterialSwap;
struct BGSMessage;
struct BGSMessageIcon;
struct BGSMod__Template__Items;
struct BGSModelMaterialSwap;
struct BGSPerk;
struct BGSPickupPutdownSounds;
struct BGSPreviewTransform;
struct BGSSoundDescriptorForm;
struct BGSSoundTagComponent;
struct BGSTransform;
struct BSFixedStringCS;
struct BSResource__ID;
struct BSStringPool__Entry;
struct BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_;
struct DestructibleObjectData;
struct NiNPShortPoint3;
struct OBJ_BOOK;
union OBJ_BOOK__Teaches;
struct SpellItem;
struct TESBoundObject;
struct TESBoundObject__BOUND_DATA;
struct TESDescription;
struct TESFileArray;
struct TESFileContainer;
struct TESIcon;
struct TESObjectBOOK;
struct TESObjectSTAT;
struct TESTexture;
struct TESValueForm;
struct TESWeightForm;
struct BGSDestructibleObjectForm {
    uint8_t pad_0[8];
    DestructibleObjectData *pData;
};
static_assert(sizeof(BGSDestructibleObjectForm) == 16, "size of BGSDestructibleObjectForm");
static_assert(offsetof(BGSDestructibleObjectForm, pData) == 8, "pData offset");
struct BGSFeaturedItemMessage {
    uint8_t pad_0[8];
    BGSMessage *pFeaturedItemMessage;
};
static_assert(sizeof(BGSFeaturedItemMessage) == 16, "size of BGSFeaturedItemMessage");
static_assert(offsetof(BGSFeaturedItemMessage, pFeaturedItemMessage) == 8, "pFeaturedItemMessage offset");
struct BGSKeywordForm {
    uint8_t pad_0[16];
    BGSKeyword **pKeywordsA;
    uint32_t uiNumKeywords;
    uint8_t pad_1c[4];
};
static_assert(sizeof(BGSKeywordForm) == 32, "size of BGSKeywordForm");
static_assert(offsetof(BGSKeywordForm, pKeywordsA) == 16, "pKeywordsA offset");
static_assert(offsetof(BGSKeywordForm, uiNumKeywords) == 24, "uiNumKeywords offset");
struct BSFixedStringCS {
    BSStringPool__Entry *pData;
};
static_assert(sizeof(BSFixedStringCS) == 8, "size of BSFixedStringCS");
static_assert(offsetof(BSFixedStringCS, pData) == 0, "pData offset");
struct BGSLocalizedString {
    BSFixedStringCS StringData;
};
static_assert(sizeof(BGSLocalizedString) == 8, "size of BGSLocalizedString");
static_assert(offsetof(BGSLocalizedString, StringData) == 0, "StringData offset");
struct BGSLocalizedStringDL {
    uint32_t uiID;
};
static_assert(sizeof(BGSLocalizedStringDL) == 4, "size of BGSLocalizedStringDL");
static_assert(offsetof(BGSLocalizedStringDL, uiID) == 0, "uiID offset");
static_assert(sizeof(BSFixedString) == 8, "size of BSFixedString");
static_assert(offsetof(BSFixedString, pData) == 0, "pData offset");
struct TESIcon {
    uint8_t pad_0[8];
    BSFixedString TextureName;
};
static_assert(sizeof(TESIcon) == 16, "size of TESIcon");
static_assert(offsetof(TESIcon, TextureName) == 8, "TextureName offset");
struct BGSMessageIcon {
    uint8_t pad_0[8];
    TESIcon Icon;
};
static_assert(sizeof(BGSMessageIcon) == 24, "size of BGSMessageIcon");
static_assert(offsetof(BGSMessageIcon, Icon) == 8, "Icon offset");
struct BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_ {
    BSTArrayHeapAllocator base_BSTArrayHeapAllocator;
    BSTArrayBase base_BSTArrayBase;
    uint8_t pad_14[4];
};
static_assert(sizeof(BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_) == 24, "size of BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_");
static_assert(offsetof(BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_, base_BSTArrayHeapAllocator) == 0, "base_BSTArrayHeapAllocator offset");
static_assert(offsetof(BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_, base_BSTArrayBase) == 16, "base_BSTArrayBase offset");
struct BGSMod__Template__Items {
    uint8_t pad_0[8];
    BSTArray_BGSMod__Template__Item___BSTArrayHeapAllocator_ ItemA;
};
static_assert(sizeof(BGSMod__Template__Items) == 32, "size of BGSMod__Template__Items");
static_assert(offsetof(BGSMod__Template__Items, ItemA) == 8, "ItemA offset");
struct BGSModelMaterialSwap {
    uint8_t pad_0[8];
    BSFixedString cModel;
    BSResource__ID *pTexturesA;
    BSResource__ID *pMaterialsA;
    uint32_t *pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
    uint8_t cFlags;
    uint8_t pad_2d[3];
    BGSMaterialSwap *pSwapForm;
    float fColorRemappingIndex;
    uint8_t pad_3c[4];
};
static_assert(sizeof(BGSModelMaterialSwap) == 64, "size of BGSModelMaterialSwap");
static_assert(offsetof(BGSModelMaterialSwap, cModel) == 8, "cModel offset");
static_assert(offsetof(BGSModelMaterialSwap, pTexturesA) == 16, "pTexturesA offset");
static_assert(offsetof(BGSModelMaterialSwap, pMaterialsA) == 24, "pMaterialsA offset");
static_assert(offsetof(BGSModelMaterialSwap, pAddonsA) == 32, "pAddonsA offset");
static_assert(offsetof(BGSModelMaterialSwap, uiNumTextures) == 40, "uiNumTextures offset");
static_assert(offsetof(BGSModelMaterialSwap, uiNumTexturesSRGB) == 41, "uiNumTexturesSRGB offset");
static_assert(offsetof(BGSModelMaterialSwap, uiNumAddons) == 42, "uiNumAddons offset");
static_assert(offsetof(BGSModelMaterialSwap, NumMaterials) == 43, "NumMaterials offset");
static_assert(offsetof(BGSModelMaterialSwap, cFlags) == 44, "cFlags offset");
static_assert(offsetof(BGSModelMaterialSwap, pSwapForm) == 48, "pSwapForm offset");
static_assert(offsetof(BGSModelMaterialSwap, fColorRemappingIndex) == 56, "fColorRemappingIndex offset");
struct BGSPickupPutdownSounds {
    uint8_t pad_0[8];
    BGSSoundDescriptorForm *pPickupSound;
    BGSSoundDescriptorForm *pPutdownSound;
};
static_assert(sizeof(BGSPickupPutdownSounds) == 24, "size of BGSPickupPutdownSounds");
static_assert(offsetof(BGSPickupPutdownSounds, pPickupSound) == 8, "pPickupSound offset");
static_assert(offsetof(BGSPickupPutdownSounds, pPutdownSound) == 16, "pPutdownSound offset");
struct BGSPreviewTransform {
    uint8_t pad_0[8];
    BGSTransform *pTransform;
};
static_assert(sizeof(BGSPreviewTransform) == 16, "size of BGSPreviewTransform");
static_assert(offsetof(BGSPreviewTransform, pTransform) == 8, "pTransform offset");
struct BGSSoundTagComponent {
    uint8_t pad_0[8];
};
static_assert(sizeof(BGSSoundTagComponent) == 8, "size of BGSSoundTagComponent");
struct NiNPShortPoint3 {
    int16_t x;
    int16_t y;
    int16_t z;
};
static_assert(sizeof(NiNPShortPoint3) == 6, "size of NiNPShortPoint3");
static_assert(offsetof(NiNPShortPoint3, x) == 0, "x offset");
static_assert(offsetof(NiNPShortPoint3, y) == 2, "y offset");
static_assert(offsetof(NiNPShortPoint3, z) == 4, "z offset");
union OBJ_BOOK__Teaches {
    ActorValueInfo *pActorValueToAdvance;
    SpellItem *pSpell;
    BGSPerk *pPerk;
};
static_assert(sizeof(OBJ_BOOK__Teaches) == 8, "size of OBJ_BOOK__Teaches");
static_assert(offsetof(OBJ_BOOK__Teaches, pActorValueToAdvance) == 0, "pActorValueToAdvance offset");
static_assert(offsetof(OBJ_BOOK__Teaches, pSpell) == 0, "pSpell offset");
static_assert(offsetof(OBJ_BOOK__Teaches, pPerk) == 0, "pPerk offset");
struct OBJ_BOOK {
    uint8_t cFlags;
    uint8_t pad_1[7];
    OBJ_BOOK__Teaches uTeaches;
    uint32_t uiTextOffsetX;
    uint32_t uiTextOffsetY;
};
static_assert(sizeof(OBJ_BOOK) == 24, "size of OBJ_BOOK");
static_assert(offsetof(OBJ_BOOK, cFlags) == 0, "cFlags offset");
static_assert(offsetof(OBJ_BOOK, uTeaches) == 8, "uTeaches offset");
static_assert(offsetof(OBJ_BOOK, uiTextOffsetX) == 16, "uiTextOffsetX offset");
static_assert(offsetof(OBJ_BOOK, uiTextOffsetY) == 20, "uiTextOffsetY offset");
struct TESFileContainer {
    TESFileArray *pArray;
};
static_assert(sizeof(TESFileContainer) == 8, "size of TESFileContainer");
static_assert(offsetof(TESFileContainer, pArray) == 0, "pArray offset");
struct TESBoundObject__BOUND_DATA {
    NiNPShortPoint3 BoundMin;
    NiNPShortPoint3 BoundMax;
};
static_assert(sizeof(TESBoundObject__BOUND_DATA) == 12, "size of TESBoundObject__BOUND_DATA");
static_assert(offsetof(TESBoundObject__BOUND_DATA, BoundMin) == 0, "BoundMin offset");
static_assert(offsetof(TESBoundObject__BOUND_DATA, BoundMax) == 6, "BoundMax offset");
struct TESBoundObject {
    uint8_t pad_0[8];
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad_1b[5];
    TESBoundObject__BOUND_DATA BoundData;
    uint8_t pad_2c[4];
    BGSMod__Template__Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};
static_assert(sizeof(TESBoundObject) == 104, "size of TESBoundObject");
static_assert(offsetof(TESBoundObject, SourceFiles) == 8, "SourceFiles offset");
static_assert(offsetof(TESBoundObject, iFormFlags) == 16, "iFormFlags offset");
static_assert(offsetof(TESBoundObject, iFormID) == 20, "iFormID offset");
static_assert(offsetof(TESBoundObject, sInGameFormFlags) == 24, "sInGameFormFlags offset");
static_assert(offsetof(TESBoundObject, cFormType) == 26, "cFormType offset");
static_assert(offsetof(TESBoundObject, BoundData) == 32, "BoundData offset");
static_assert(offsetof(TESBoundObject, ObjectTemplate) == 48, "ObjectTemplate offset");
static_assert(offsetof(TESBoundObject, PreviewTransform) == 80, "PreviewTransform offset");
static_assert(offsetof(TESBoundObject, SoundTagComponent) == 96, "SoundTagComponent offset");
struct TESDescription {
    uint8_t pad_0[8];
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
    uint8_t pad_14[4];
};
static_assert(sizeof(TESDescription) == 24, "size of TESDescription");
static_assert(offsetof(TESDescription, uiFileOffset) == 8, "uiFileOffset offset");
static_assert(offsetof(TESDescription, uiChunkOffset) == 12, "uiChunkOffset offset");
static_assert(offsetof(TESDescription, DescriptionText) == 16, "DescriptionText offset");
struct TESObjectBOOK {
    uint8_t pad_0[8];
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad_1b[5];
    TESBoundObject__BOUND_DATA BoundData;
    uint8_t pad_2c[4];
    BGSMod__Template__Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
    uint8_t pad_68[8];
    BGSLocalizedString strFullName;
    uint8_t pad_78[8];
    BSFixedString cModel;
    BSResource__ID *pTexturesA;
    BSResource__ID *pMaterialsA;
    uint32_t *pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
    uint8_t cFlags;
    uint8_t pad_a5[3];
    BGSMaterialSwap *pSwapForm;
    float fColorRemappingIndex;
    uint8_t pad_b4[12];
    BSFixedString TextureName;
    uint8_t pad_c8[8];
    int32_t iValue;
    uint8_t pad_d4[12];
    float fWeight;
    uint8_t pad_e4[12];
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
    uint8_t pad_fc[12];
    DestructibleObjectData *pData;
    uint8_t pad_110[8];
    TESIcon Icon;
    uint8_t pad_128[8];
    BGSSoundDescriptorForm *pPickupSound;
    BGSSoundDescriptorForm *pPutdownSound;
    uint8_t pad_140[16];
    BGSKeyword **pKeywordsA;
    uint32_t uiNumKeywords;
    uint8_t pad_15c[12];
    BGSMessage *pFeaturedItemMessage;
    OBJ_BOOK Data;
    TESObjectSTAT *pInventoryModel;
    TESDescription ItemCardDescription;
};
static_assert(sizeof(TESObjectBOOK) == 424, "size of TESObjectBOOK");
static_assert(offsetof(TESObjectBOOK, SourceFiles) == 8, "SourceFiles offset");
static_assert(offsetof(TESObjectBOOK, iFormFlags) == 16, "iFormFlags offset");
static_assert(offsetof(TESObjectBOOK, iFormID) == 20, "iFormID offset");
static_assert(offsetof(TESObjectBOOK, sInGameFormFlags) == 24, "sInGameFormFlags offset");
static_assert(offsetof(TESObjectBOOK, cFormType) == 26, "cFormType offset");
static_assert(offsetof(TESObjectBOOK, BoundData) == 32, "BoundData offset");
static_assert(offsetof(TESObjectBOOK, ObjectTemplate) == 48, "ObjectTemplate offset");
static_assert(offsetof(TESObjectBOOK, PreviewTransform) == 80, "PreviewTransform offset");
static_assert(offsetof(TESObjectBOOK, SoundTagComponent) == 96, "SoundTagComponent offset");
static_assert(offsetof(TESObjectBOOK, strFullName) == 112, "strFullName offset");
static_assert(offsetof(TESObjectBOOK, cModel) == 128, "cModel offset");
static_assert(offsetof(TESObjectBOOK, pTexturesA) == 136, "pTexturesA offset");
static_assert(offsetof(TESObjectBOOK, pMaterialsA) == 144, "pMaterialsA offset");
static_assert(offsetof(TESObjectBOOK, pAddonsA) == 152, "pAddonsA offset");
static_assert(offsetof(TESObjectBOOK, uiNumTextures) == 160, "uiNumTextures offset");
static_assert(offsetof(TESObjectBOOK, uiNumTexturesSRGB) == 161, "uiNumTexturesSRGB offset");
static_assert(offsetof(TESObjectBOOK, uiNumAddons) == 162, "uiNumAddons offset");
static_assert(offsetof(TESObjectBOOK, NumMaterials) == 163, "NumMaterials offset");
static_assert(offsetof(TESObjectBOOK, cFlags) == 164, "cFlags offset");
static_assert(offsetof(TESObjectBOOK, pSwapForm) == 168, "pSwapForm offset");
static_assert(offsetof(TESObjectBOOK, fColorRemappingIndex) == 176, "fColorRemappingIndex offset");
static_assert(offsetof(TESObjectBOOK, TextureName) == 192, "TextureName offset");
static_assert(offsetof(TESObjectBOOK, iValue) == 208, "iValue offset");
static_assert(offsetof(TESObjectBOOK, fWeight) == 224, "fWeight offset");
static_assert(offsetof(TESObjectBOOK, uiFileOffset) == 240, "uiFileOffset offset");
static_assert(offsetof(TESObjectBOOK, uiChunkOffset) == 244, "uiChunkOffset offset");
static_assert(offsetof(TESObjectBOOK, DescriptionText) == 248, "DescriptionText offset");
static_assert(offsetof(TESObjectBOOK, pData) == 264, "pData offset");
static_assert(offsetof(TESObjectBOOK, Icon) == 280, "Icon offset");
static_assert(offsetof(TESObjectBOOK, pPickupSound) == 304, "pPickupSound offset");
static_assert(offsetof(TESObjectBOOK, pPutdownSound) == 312, "pPutdownSound offset");
static_assert(offsetof(TESObjectBOOK, pKeywordsA) == 336, "pKeywordsA offset");
static_assert(offsetof(TESObjectBOOK, uiNumKeywords) == 344, "uiNumKeywords offset");
static_assert(offsetof(TESObjectBOOK, pFeaturedItemMessage) == 360, "pFeaturedItemMessage offset");
static_assert(offsetof(TESObjectBOOK, Data) == 368, "Data offset");
static_assert(offsetof(TESObjectBOOK, pInventoryModel) == 392, "pInventoryModel offset");
static_assert(offsetof(TESObjectBOOK, ItemCardDescription) == 400, "ItemCardDescription offset");
struct TESTexture {
    uint8_t pad_0[8];
    BSFixedString TextureName;
};
static_assert(sizeof(TESTexture) == 16, "size of TESTexture");
static_assert(offsetof(TESTexture, TextureName) == 8, "TextureName offset");
struct TESValueForm {
    uint8_t pad_0[8];
    int32_t iValue;
    uint8_t pad_c[4];
};
static_assert(sizeof(TESValueForm) == 16, "size of TESValueForm");
static_assert(offsetof(TESValueForm, iValue) == 8, "iValue offset");
struct TESWeightForm {
    uint8_t pad_0[8];
    float fWeight;
    uint8_t pad_c[4];
};
static_assert(sizeof(TESWeightForm) == 16, "size of TESWeightForm");
static_assert(offsetof(TESWeightForm, fWeight) == 8, "fWeight offset");

extern uint8_t DAT_142c4bf38[];
extern uint8_t DAT_142c7c428[];
extern uint8_t DAT_142c7c768[];
extern uint8_t DAT_142c7c7b8[];
extern uint8_t DAT_142c7c818[];
extern uint8_t DAT_142c7c878[];
extern uint8_t DAT_142c7c8b8[];
extern uint8_t DAT_142c7c8f8[];
extern uint8_t DAT_142c7c938[];
extern uint8_t DAT_142c7c978[];
extern uint8_t DAT_142c7c9b8[];
extern uint8_t DAT_142c7c9f8[];
extern uint8_t DAT_142c7ca40[];
extern uint8_t DAT_142c7ca68[];
extern void FUN_140049b30(BGSFeaturedItemMessage*);
extern void FUN_140052c90(BGSModelMaterialSwap*);
extern void FUN_140139580(BGSDestructibleObjectForm*);
extern void FUN_140140f30(BGSKeywordForm*);
extern void FUN_140142580(BGSMessageIcon*);
extern void FUN_140146e10(BGSPickupPutdownSounds*);
extern void FUN_1401690c0(TESTexture*);
extern void FUN_140169a50(TESValueForm*);
extern void FUN_14016a200(TESWeightForm*);
extern void FUN_140324400(TESBoundObject*);
extern void FUN_141b427e0(BSFixedStringCS*);

void FUN_140336050(TESObjectBOOK *self)
{
  *(uint8_t ***)self = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c428));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x68)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c768));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x78)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c7b8));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0xb8)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c818));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0xc8)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c878));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0xd8)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c8b8));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0xe8)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c8f8));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x100)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c938));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x110)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c978));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x128)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c9b8));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x140)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7c9f8));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x148)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7ca40));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x160)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c7ca68));
  *(uint8_t ***)&self->ItemCardDescription = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c4bf38));
  FUN_140049b30((BGSFeaturedItemMessage*)((BGSFeaturedItemMessage *)&(*(uint8_t *)((char *)self + 0x160))));
  FUN_140140f30((BGSKeywordForm*)((BGSKeywordForm *)&(*(uint8_t *)((char *)self + 0x140))));
  FUN_140146e10((BGSPickupPutdownSounds*)((BGSPickupPutdownSounds *)&(*(uint8_t *)((char *)self + 0x128))));
  FUN_140142580((BGSMessageIcon*)((BGSMessageIcon *)&(*(uint8_t *)((char *)self + 0x110))));
  FUN_140139580((BGSDestructibleObjectForm*)((BGSDestructibleObjectForm *)&(*(uint8_t *)((char *)self + 0x100))));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0xe8)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c4bf38));
  FUN_14016a200((TESWeightForm*)((TESWeightForm *)&(*(uint8_t *)((char *)self + 0xd8))));
  FUN_140169a50((TESValueForm*)((TESValueForm *)&(*(uint8_t *)((char *)self + 0xc8))));
  FUN_1401690c0((TESTexture*)((TESTexture *)&(*(uint8_t *)((char *)self + 0xb8))));
  FUN_140052c90((BGSModelMaterialSwap*)((BGSModelMaterialSwap *)&(*(uint8_t *)((char *)self + 0x78))));
  FUN_141b427e0((BSFixedStringCS*)(&(self->strFullName).StringData));
  *(uint8_t ***)&(*(uint8_t *)((char *)self + 0x68)) = (uint8_t **)(reinterpret_cast<uint64_t>(DAT_142c4bf38));
  FUN_140324400((TESBoundObject*)((TESBoundObject *)self));
  return;
}
}   // namespace f4m_140336050

// @f4 0x1403361e0
namespace f4m_1403361e0 {
// Sets a book form's data to its defaults: empty book data and no inventory model, then the form's own defaults.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class ActorValueInfo;
class SpellItem;
class BGSPerk;
class TESObjectSTAT;

struct OBJ_BOOK
{
    union Teaches
    {
        ActorValueInfo* actorValueToAdvance;
        SpellItem* spell;
        BGSPerk* perk;
    };

    int8_t flags;
    Teaches teaches;
    uint32_t textOffsetX;
    uint32_t textOffsetY;
};

class TESForm
{
public:
    void FUN_140152130();                // TESForm::InitializeData
};

// src: RTTI (TESObjectBOOK)
class TESObjectBOOK : public TESForm
{
public:
    void FUN_1403361e0();

    unsigned char unknown000[0x170];
    OBJ_BOOK data;
    TESObjectSTAT* inventoryModel;
};

void TESObjectBOOK::FUN_1403361e0()
{
    memset(&data, 0, sizeof(data));
    inventoryModel = 0;
    TESForm::FUN_140152130();
}
}   // namespace f4m_1403361e0

// @f4 0x140336210
namespace f4m_140336210 {
void FUN_140152220();

void FUN_140336210(void)
{
    FUN_140152220();
    return;
}
}   // namespace f4m_140336210

// @f4 0x140336220
namespace f4m_140336220 {
// src: RTTI (TESObjectBOOK, virtual slot 9). Loads a book record from the
// plugin file: reads every chunk into the form's parts.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

class BookFormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08[12];
};

class BookFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class BookModel
{
public:
    virtual void Unk00();
    uint64_t unk08[5];
    uint64_t unk30;              // +0x30
    float    unk38;              // +0x38
    uint32_t unk3c;
};

class BookIcon
{
public:
    virtual void Unk00();
    uint64_t unk08[5];
};

class BookDescription
{
public:
    virtual void Unk00();
    uint64_t unk08[2];
};

class BookDestructible
{
public:
    virtual void Unk00();
    uint64_t unk08;
};

class BookMessageIcon
{
public:
    virtual void Unk00();
    uint64_t unk08[3];
};

struct TESForm
{
    uint64_t unk00[2];
    uint32_t unk10;
    uint32_t formID;             // +0x14
};

struct BookTeaches
{
    uint8_t  flags;
    uint64_t value;
};

class TESObjectBOOK : public BookFormPart, public BookFullName, public BookModel, public BookIcon,
                      public BookDescription, public BookDestructible, public BookMessageIcon
{
public:
    bool FUN_140336220(TESFile* file);

    uint64_t        unk130;      // +0x130
    uint64_t        unk138;      // +0x138
    uint64_t        keywords[4]; // +0x140
    uint64_t        unk160;
    uint64_t        unk168;      // +0x168
    BookTeaches     teaches;     // +0x170
    uint64_t        unk180;
    uint64_t        unk188;      // +0x188
    BookDescription inventoryText; // +0x190
};

uint8_t FUN_1401312a0(TESFile* file);
void    FUN_140154520(TESObjectBOOK* form, TESFile* file);
void    FUN_140153d70(TESObjectBOOK* form, uint32_t value);
int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_140139650(BookDestructible* part, TESFile* file);
void    FUN_1401523a0(TESObjectBOOK* form, TESFile* file, void* buffer, uint32_t size);
void    FUN_14014fc20(BookDescription* description, TESFile* file);
void    FUN_140154230(TESObjectBOOK* form, TESFile* file);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
void    FUN_140159870(BookFullName* fullName, TESFile* file);
void    FUN_1403377d0(TESFile* file, BookTeaches* teaches);
void    FUN_140337750(TESFile* file, BookTeaches* teaches);
TESForm* FUN_14069b3a0(uint32_t formID);
void    FUN_140169570(BookIcon* icon, TESFile* file);
void    FUN_140142610(BookMessageIcon* icon, TESFile* file);
void    FUN_1401600f0(BookModel* model, TESFile* file);
void    FUN_1401544d0(TESObjectBOOK* form, TESFile* file);
void    FUN_140051400(void* objectTemplate, TESFile* file);
void    FUN_1401410d0(void* keywords, TESFile* file);

bool TESObjectBOOK::FUN_140336220(TESFile* file)
{
    if (FUN_1401312a0(file) != 0x1e)
        return false;
    FUN_140154520(this, file);
    FUN_140153d70(this, 0);
    int32_t chunk = FUN_1401316e0(file);
    while (chunk) {
        switch (chunk) {
        case 'CMAD':
        case 'DTSD':
        case 'TSED':
            FUN_140139650(static_cast<BookDestructible*>(this), file);
            break;
        case 'CDOM':
            {
                float value = 0.0f;
                FUN_1401317f0(file, &value, 4);
                static_cast<BookModel*>(this)->unk38 = value;
            }
            break;
        case 'ATAD':
            if (file->version < 0x3e)
                FUN_1401523a0(this, file, &teaches, 0x18);
            else
                FUN_1401523a0(this, file, 0, 0);
            break;
        case 'CSED':
            FUN_14014fc20(static_cast<BookDescription*>(this), file);
            break;
        case 'DIDE':
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                FUN_1401317f0(file, text, file->chunkSize);
                SetFormEditorID(text);
                FUN_141b0ed40(&buffer);
                context.Restore();
            }
            break;
        case 'DAMV':
            FUN_140154230(this, file);
            break;
        case 'DMIF':
            {
                uint32_t value = 0;
                if (FUN_1401317f0(file, &value, 4))
                    unk168 = value;
            }
            break;
        case 'DNBO':
            LoadBounds(file);
            break;
        case 'LLUF':
            FUN_140159870(static_cast<BookFullName*>(this), file);
            break;
        case 'MANI':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                unk188 = value;
            }
            break;
        case 'MAND':
            if (file->version < 0x4e) {
                BookTeaches old;
                FUN_1403377d0(file, &old);
                uint8_t flags = old.flags;
                teaches.flags = flags;
                if (flags & 1) {
                    TESForm* form = FUN_14069b3a0((uint32_t)old.value);
                    teaches.value = form ? form->formID : 0;
                } else if (flags & 4) {
                    teaches.value = old.value;
                }
            } else {
                FUN_140337750(file, &teaches);
            }
            break;
        case 'MANC':
            FUN_14014fc20(&inventoryText, file);
            break;
        case 'MANY':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                unk130 = value;
            }
            break;
        case 'NRTP':
            LoadPattern(file);
            break;
        case 'NOCI':
            FUN_140169570(static_cast<BookIcon*>(this), file);
            break;
        case 'MANZ':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                unk138 = value;
            }
            break;
        case 'OCIM':
            FUN_140142610(static_cast<BookMessageIcon*>(this), file);
            break;
        case 'LDOM':
        case 'DDOM':
        case 'DSOM':
        case 'TDOM':
            FUN_1401600f0(static_cast<BookModel*>(this), file);
            break;
        case 'SDOM':
            {
                uint32_t value = 0;
                FUN_1401317f0(file, &value, 4);
                static_cast<BookModel*>(this)->unk30 = value;
            }
            break;
        case 'PCTS':
            FUN_1401544d0(this, file);
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    FUN_140051400(objectTemplate, file);
            }
            break;
        case 'ZISK':
            FUN_1401410d0(keywords, file);
            break;
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }
    return true;
}
}   // namespace f4m_140336220

// @f4 0x140336790
namespace f4m_140336790 {
// src: RTTI
class TESForm { public: virtual ~TESForm(); unsigned f8,fc,flags,f14; bool IsDeleted()const{return (flags>>3)&1;} void* FUN_140153690(int); void FUN_140153d70(bool); };
// src: RTTI
class TESObjectSTAT:public TESForm{};
// src: RTTI
class SpellItem:public TESForm{};
// src: RTTI
class ActorValueInfo:public TESForm{};
// src: RTTI
class BGSPerk:public TESForm{};
void FUN_1401549f0(unsigned&,void*);TESForm* FUN_140152c90(unsigned);
class Object_FUN_140336790:public TESForm { public: char unknown18[0x158]; unsigned char kind; char unknown171[7]; TESForm* effect; void* p180; TESObjectSTAT* object; void FUN_140336790(); };
void Object_FUN_140336790::FUN_140336790() {
 if(IsDeleted()) return;
 unsigned id=(unsigned)(size_t)object;
 if(id){FUN_1401549f0(id,FUN_140153690(-1));object=dynamic_cast<TESObjectSTAT*>(FUN_140152c90(id));}
 if(kind&4){id=(unsigned)(size_t)effect;if(id){FUN_1401549f0(id,FUN_140153690(-1));effect=dynamic_cast<SpellItem*>(FUN_140152c90(id));}}
 else if(kind&1){id=(unsigned)(size_t)effect;if(id){FUN_1401549f0(id,FUN_140153690(-1));effect=dynamic_cast<ActorValueInfo*>(FUN_140152c90(id));}}
 else if(kind&16){id=(unsigned)(size_t)effect;if(id){FUN_1401549f0(id,FUN_140153690(-1));effect=dynamic_cast<BGSPerk*>(FUN_140152c90(id));}}
 FUN_140153d70(true);
}
}   // namespace f4m_140336790

// @f4 0x140336900
namespace f4m_140336900 {
// FUN_140336900: the pointer at +0x760 of the object FUN_14006b2a0 returns.
// src: reasoned (name unknown)
struct Inner_140336900 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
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
    void*    value;  // 760
};

Inner_140336900* FUN_14006b2a0();

void* FUN_140336900()
{
    return FUN_14006b2a0()->value;
}
}   // namespace f4m_140336900

// @f4 0x140336940
namespace f4m_140336940 {
void FUN_140338870(void* self, int index, void* arg);

struct Holder_140336940
{
    char pad[0x170];
    uint8_t flags;
    char pad2[7];
    void* target;

    void FUN_140336940(void* p);
};

void Holder_140336940::FUN_140336940(void* p)
{
    if (p) {
        uint8_t* f = &flags;
        target = p;
        *f |= 1;
        for (int i = 0; i < 5; ++i) {
            if (((i - 2) & ~2) == 0)
                FUN_140338870(f, i, 0);
        }
    } else if (flags & 1) {
        target = 0;
        flags &= 0xfe;
    }
}
}   // namespace f4m_140336940

// @f4 0x1403369e0
namespace f4m_1403369e0 {
// addr: 0x1403369e0
// src: reasoned from PC_PDB_2019 0x1403369e0 (TESObjectBOOK::SetTeaches)

class SpellItem_1403369e0;

enum BookFlag_1403369e0 { BOOKFLAG_0 = 0, BOOKFLAG_1, BOOKFLAG_2, BOOKFLAG_3, BOOKFLAG_4, BOOKFLAG_COUNT };

struct OBJ_BOOK_1403369e0 {
    uint8_t cFlags;
    uint8_t pad[7];
    SpellItem_1403369e0* pTeaches;
};

// OBJ_BOOK::SetFlag
extern "C" void FUN_140338870(OBJ_BOOK_1403369e0* data, BookFlag_1403369e0 eFlag, bool bSet);

struct TESObjectBOOK_1403369e0 {
    uint8_t pad[0x170];
    OBJ_BOOK_1403369e0 Data;
};

void FUN_1403369e0(TESObjectBOOK_1403369e0* self, SpellItem_1403369e0* apSpell) {
    if (apSpell) {
        self->Data.pTeaches = apSpell;
        self->Data.cFlags |= 4;
        for (int i = 0; i < BOOKFLAG_COUNT; ++i) {
            if (i == BOOKFLAG_0 || i == BOOKFLAG_4) {
                FUN_140338870(&self->Data, (BookFlag_1403369e0)i, false);
            }
        }
    } else if (self->Data.cFlags & 4) {
        self->Data.pTeaches = 0;
        self->Data.cFlags &= ~4;
    }
}
}   // namespace f4m_1403369e0

// @f4 0x140336a80
namespace f4m_140336a80 {
void FUN_140338870(void*,unsigned int,unsigned int);

struct StateController_140336a80 {
    uint8_t unk000[0x170];
    uint8_t stateFlags;          
    uint8_t unk171[0x7];         
    void* pendingTarget;         
};

void FUN_140336a80(StateController_140336a80* controller, void* target)
{
    if (target != 0)
    {
        controller->pendingTarget = target;
        controller->stateFlags |= 0x10;
        for (int index = 0; index < 5; ++index)
        {
            if ((index & ~2) == 0)
            {
                FUN_140338870(&controller->stateFlags, index, 0);
            }
        }
    }
    else
    {
        uint8_t flags = controller->stateFlags;
        if (flags & 0x10)
        {
            controller->pendingTarget = 0;
            flags &= 0xEF;
            controller->stateFlags = flags;
        }
    }
}
}   // namespace f4m_140336a80

// @f4 0x140336b00
namespace f4m_140336b00 {
class TESForm;
class TESBoundObject;
class ExtraDataList;
class TESObjectBOOK;
class TESObjectREFR;
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
};
struct __declspec(align(16)) NiPoint4 {
  float x, y, z, w;
  void Set(float vx,float vy,float vz,float vw) { x=vx; y=vy; z=vz; w=vw; }
  NiPoint4 &operator=(const NiPoint4 &other) {
    Set(other.x, other.y, other.z, other.w);
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 rows[3];
};
struct NiAVObject {
  char objectState[0x6c];
  float scale;
  NiMatrix3 rotate;
  NiPoint3 translate;
};
class TESForm {
public:
  struct Methods {
    void *formMethods[140];
    NiAVObject *(*Get3D)(TESObjectREFR *);
    void *referenceMethods[95];
    void (*PickUpObject)(TESObjectREFR *, TESObjectREFR *, int, bool);
  };
  virtual ~TESForm();
  Methods *Dispatch() { return *reinterpret_cast<Methods **>(this); }
  char formState[0x12];
  unsigned char formType;
};
struct KeywordForm {
  virtual ~KeywordForm();
  virtual bool HasKeyword(const void *, unsigned) const;
};
class TESObjectREFR : public TESForm {
public:
  char referenceState[0x30];
  KeywordForm keywords;
  char handleAndScripts[0x88];
  TESBoundObject *objectReference;
  char referencePlacement[0x18];
  ExtraDataList *extraList;
  NiAVObject *Get3D() { return Dispatch()->Get3D(this); }
};
struct BookData { unsigned char flags; };
struct TESDescription { void *methods; };
class TESObjectBOOK : public TESForm {
public:
  char objectAndModel[0xc8];
  TESDescription description;
  char components[0x80];
  BookData Data;
  virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
};
struct BookText { char *data; unsigned short length, capacity; BookText():data(0),length(0),capacity(0) {} };
extern const void *DAT_1459d7430;
extern TESObjectREFR *DAT_1459d6fd0;
extern const NiMatrix3 DAT_145c08e40;
extern const NiPoint3 DAT_145c08da0;
extern bool FUN_140098530(const ExtraDataList *, int);
extern void *FUN_140049c00(TESForm *);
extern void FUN_14014faf0(const TESDescription *, BookText *, const TESForm *);
extern void FUN_141258680(const BookText &, const ExtraDataList *, TESObjectREFR *, TESObjectBOOK *, NiPoint3, const NiMatrix3 &, float, bool);
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(char *, unsigned *);
extern void FUN_141b0f2e0(void *, void *, bool);
// src: PC_PDB_2019 0x140336b00
bool TESObjectBOOK::Activate(TESObjectREFR *apItemActivated, TESObjectREFR *apActionRef, TESBoundObject *, int aiCount) {
  if (apItemActivated && apItemActivated->objectReference) {
    if (!(apItemActivated->keywords.HasKeyword(DAT_1459d7430, 0) &&
          !FUN_140098530(apItemActivated->extraList, 32) &&
          FUN_140049c00(this)) &&
        apActionRef && apActionRef == DAT_1459d6fd0 && !(Data.flags & 4)) {
      NiMatrix3 rot(DAT_145c08e40);
      NiPoint3 location(DAT_145c08da0);
      float scale = 1.0f;
      if (apItemActivated->Get3D()) {
        location = apItemActivated->Get3D()->translate;
        rot = apItemActivated->Get3D()->rotate;
        scale = apItemActivated->Get3D()->scale;
      }
      BookText booktext;
      FUN_14014faf0(&description, &booktext, 0);
      FUN_141258680(booktext, apItemActivated->extraList, apItemActivated, this, location, rot, scale, true);
      char *buffer = booktext.data;
      if (buffer) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, buffer, false);
      }
    } else {
      if (Data.flags & 2) return false;
      if (apActionRef) {
        TESObjectREFR *actor = apActionRef->formType == 65 ? apActionRef : 0;
        if (actor) actor->Dispatch()->PickUpObject(actor, apItemActivated, aiCount, true);
      }
    }
  }
  return true;
}
}   // namespace f4m_140336b00

// @f4 0x140336e00
namespace f4m_140336e00 {
// The object whose flags choose the log label.  src: reasoned name
struct Object
{
    uint8_t pad000[0x170];
    uint8_t field170;   // +0x170
    uint8_t pad171[7];
    void*   field178;   // +0x178
};

// The item being described.  src: reasoned name
struct Item
{
    uint8_t pad000[8];
};

// The log destination.  src: reasoned name
struct Log
{
    uint8_t pad000[8];
};

// The action labels.  src: strings in the executable
extern "C" char* DAT_14372fc08;   // "Take"
extern "C" char* DAT_14372f590;   // "Steal"
extern "C" char* DAT_14372fbd8;   // "Read"

// The line format.  src: string in the executable
extern "C" char DAT_142c72c24[];  // "%s\n%s"

extern "C" bool FUN_140410140(Item* item);
extern "C" char* FUN_14040b760(Item* item);
extern "C" void FUN_14006e490(Log* log, const char* format, const char* name,
                              const char* action);

// Logs the action that applies to the item.  src: reasoned name
bool FUN_140336e00(Object* self, Item* item, Log* log)
{
    if ((self->field170 & 4) != 0 && self->field178 != NULL)
    {
        const char* action = FUN_140410140(item) ? DAT_14372f590 : DAT_14372fc08;
        const char* name = FUN_14040b760(item);
        FUN_14006e490(log, DAT_142c72c24, name, action);
        return true;
    }

    const char* name = FUN_14040b760(item);
    FUN_14006e490(log, DAT_142c72c24, name, DAT_14372fbd8);
    return true;
}
}   // namespace f4m_140336e00
