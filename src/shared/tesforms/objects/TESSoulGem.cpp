// Functions of shared/tesforms/objects/TESSoulGem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <new>
#include "shared/IFormFactory.h"

// @f4 0x14035b650  bsmain/Setting.h:704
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

int TESSoulGem_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x14035b6b0  bsmain/Setting.h:728
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int TESSoulGem_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}

// @f4 0x14035b6f0  shared/tesforms/objects/TESSoulGem.cpp:36
namespace ns_TESSoulGem_ctor {
struct FormVTable;
struct TESSoulGem
{
    const FormVTable* formVtable;
    uint64_t SourceFiles;
    uint64_t unidentified10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t unidentified1b;
    uint32_t unidentified1c;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    const FormVTable* componentVtable68;
    uint64_t strFullName;
    const FormVTable* componentVtable78;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unidentifieda0;
    uint64_t pSwapForm;
    uint64_t unidentifiedb0;
    const FormVTable* componentVtableB8;
    uint64_t TextureName;
    const FormVTable* componentVtableC8;
    uint64_t unidentifiedd0;
    const FormVTable* componentVtableD8;
    uint64_t unidentifiede0;
    const FormVTable* componentVtableE8;
    uint64_t pData;
    const FormVTable* componentVtableF8;
    uint64_t unidentified100;
    uint64_t Icon_TextureName;
    const FormVTable* componentVtable110;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    const FormVTable* componentVtable128;
    const FormVTable* componentVtable130;
    uint64_t pKeywordsA;
    uint64_t unidentified140;
    const FormVTable* componentVtable148;
    uint64_t pFeaturedItemMessage;
    uint64_t pComponentDataA;
    uint64_t pDisplayIndexA;
    const TESSoulGem* pLinkedSoulGem;
    uint8_t cCurrentSoul;
    uint8_t cSoulCapacity;
};

extern const FormVTable TESSoulGem_vftable_TESBoundObject;
extern const FormVTable TESSoulGem_vftable_TESFullName;
extern const FormVTable TESSoulGem_vftable_BGSModelMaterialSwap;
extern const FormVTable TESSoulGem_vftable_TESIcon;
extern const FormVTable TESSoulGem_vftable_TESValueForm;
extern const FormVTable TESSoulGem_vftable_TESWeightForm;
extern const FormVTable TESSoulGem_vftable_BGSDestructibleObjectForm;
extern const FormVTable TESSoulGem_vftable_BGSMessageIcon;
extern const FormVTable TESSoulGem_vftable_BGSPickupPutdownSounds;
extern const FormVTable TESSoulGem_vftable_BaseFormComponent;
extern const FormVTable TESSoulGem_vftable_IKeywordFormBase;
extern const FormVTable TESSoulGem_vftable_BGSFeaturedItemMessage;

void TESObjectMISC_ctor(TESSoulGem* gem);
void TESForm_InitializeData(TESSoulGem* gem);

TESSoulGem* TESSoulGem_ctor(TESSoulGem* gem)
{
    TESObjectMISC_ctor(gem);
    gem->formVtable = &TESSoulGem_vftable_TESBoundObject;
    gem->componentVtable68 = &TESSoulGem_vftable_TESFullName;
    gem->componentVtable78 = &TESSoulGem_vftable_BGSModelMaterialSwap;
    gem->componentVtableB8 = &TESSoulGem_vftable_TESIcon;
    gem->componentVtableC8 = &TESSoulGem_vftable_TESValueForm;
    gem->componentVtableD8 = &TESSoulGem_vftable_TESWeightForm;
    gem->componentVtableE8 = &TESSoulGem_vftable_BGSDestructibleObjectForm;
    gem->componentVtableF8 = &TESSoulGem_vftable_BGSMessageIcon;
    gem->componentVtable110 = &TESSoulGem_vftable_BGSPickupPutdownSounds;
    gem->componentVtable128 = &TESSoulGem_vftable_BaseFormComponent;
    gem->componentVtable130 = &TESSoulGem_vftable_IKeywordFormBase;
    gem->componentVtable148 = &TESSoulGem_vftable_BGSFeaturedItemMessage;
    gem->cFormType = 0x36;
    gem->pLinkedSoulGem = 0;
    gem->cCurrentSoul = 0;
    gem->cSoulCapacity = 0;
    TESForm_InitializeData(gem);
    return gem;
}
}   // namespace ns_TESSoulGem_ctor

// @f4 0x14035b7d0  shared/tesforms/objects/TESSoulGem.cpp:44
namespace ns_TESSoulGem_dtor {
extern void* TESSoulGem_vftable_TESBoundObject[];
extern void* TESSoulGem_vftable_TESFullName[];
extern void* TESSoulGem_vftable_BGSModelMaterialSwap[];
extern void* TESSoulGem_vftable_TESIcon[];
extern void* TESSoulGem_vftable_TESValueForm[];
extern void* TESSoulGem_vftable_TESWeightForm[];
extern void* TESSoulGem_vftable_BGSDestructibleObjectForm[];
extern void* TESSoulGem_vftable_BGSMessageIcon[];
extern void* TESSoulGem_vftable_BGSPickupPutdownSounds[];
extern void* TESSoulGem_vftable_BaseFormComponent[];
extern void* TESSoulGem_vftable_IKeywordFormBase[];
extern void* TESSoulGem_vftable_BGSFeaturedItemMessage[];
struct TESSoulGem{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void* field70;void* field78;void* field80;void* field88;void* field90;void* field98;void* fielda0;void* fielda8;void* fieldb0;void* fieldb8;void* fieldc0;void* fieldc8;void* fieldd0;void* fieldd8;void* fielde0;void* fielde8;void* fieldf0;void* fieldf8;void* field100;void* field108;void* field110;void* field118;void* field120;void* field128;void* field130;void* field138;void* field140;void* field148;void TESObjectMISC_ClearData();void TESObjectMISC_dtor();void TESSoulGem_dtor();};
void TESSoulGem::TESSoulGem_dtor(){field0=TESSoulGem_vftable_TESBoundObject;field68=TESSoulGem_vftable_TESFullName;field78=TESSoulGem_vftable_BGSModelMaterialSwap;fieldb8=TESSoulGem_vftable_TESIcon;fieldc8=TESSoulGem_vftable_TESValueForm;fieldd8=TESSoulGem_vftable_TESWeightForm;fielde8=TESSoulGem_vftable_BGSDestructibleObjectForm;fieldf8=TESSoulGem_vftable_BGSMessageIcon;field110=TESSoulGem_vftable_BGSPickupPutdownSounds;field128=TESSoulGem_vftable_BaseFormComponent;field130=TESSoulGem_vftable_IKeywordFormBase;field148=TESSoulGem_vftable_BGSFeaturedItemMessage;TESObjectMISC_ClearData();TESObjectMISC_dtor();}
}   // namespace ns_TESSoulGem_dtor

// @f4 0x14035b890  shared/tesforms/objects/TESSoulGem.cpp:51
namespace ns_TESSoulGem_InitializeData {
// Sets a soul gem form's data to its defaults: no linked soul gem, empty and without capacity, then the form's own
// defaults.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class TESForm
{
public:
    void TESForm_InitializeData();                // TESForm::InitializeData
};

// src: RTTI (TESSoulGem)
class TESSoulGem : public TESForm
{
public:
    void InitializeData();

    unsigned char unknown000[0x168];
    TESSoulGem* linkedSoulGem;
    int8_t currentSoul;
    int8_t soulCapacity;
};

void TESSoulGem::InitializeData()
{
    linkedSoulGem = 0;
    currentSoul = 0;
    soulCapacity = 0;
    TESForm::TESForm_InitializeData();
}
}   // namespace ns_TESSoulGem_InitializeData

// @f4 0x14035b8b0  shared/tesforms/objects/TESSoulGem.cpp:181
// TESSoulGem_GetDefaultKeyword: the pointer at +0x780 of the object BSTSingletonImplicit_BGSDefaultObjectManager_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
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
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    void*    value;  // 780
};

Inner* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

void* TESSoulGem_GetDefaultKeyword()
{
    return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
}

// @f4 0x14035b950  shared/tesforms/objects/TESSoulGem.cpp:151
extern uint32_t TESSoulGem_iSoulLevelValuePetty_uValue_str;
extern uint32_t TESSoulGem_iSoulLevelValueLesser_uValue_str;
extern uint32_t TESSoulGem_iSoulLevelValueCommon_uValue_str;
extern uint32_t TESSoulGem_iSoulLevelValueGreater_uValue_str;
extern uint32_t TESSoulGem_iSoulLevelValueGrand_uValue_str;
// src: reasoned selection of a configured value by its one-based category.
uint32_t GetConfiguredCategoryValue(uint32_t category) {
  uint32_t value = 0;
  switch (category) {
  case 1:
    value = TESSoulGem_iSoulLevelValuePetty_uValue_str;
    break;
  case 2:
    value = TESSoulGem_iSoulLevelValueLesser_uValue_str;
    break;
  case 3:
    value = TESSoulGem_iSoulLevelValueCommon_uValue_str;
    break;
  case 4:
    value = TESSoulGem_iSoulLevelValueGreater_uValue_str;
    break;
  case 5:
    value = TESSoulGem_iSoulLevelValueGrand_uValue_str;
    break;
  default:
    break;
  }
  return value;
}

// @f4 0x14035b990  shared/tesforms/objects/TESSoulGem.cpp:65
// The parsed record the chunk handler reads from.  src: reasoned name
struct Record {
    uint8_t m_pad00[0x2b8];
    uint32_t m_field2b8;  // +0x2b8
};

// The object the chunk data is stored on.  src: reasoned name
struct ChunkTarget {
    uint8_t m_pad00[0x168];
    uint64_t m_field168;  // +0x168
    uint8_t m_field170;   // +0x170
    uint8_t m_field171;   // +0x171
};

// Reads the record's chunk type.  src: traced callee
extern "C" int TESFile_GetTESForm(Record* record);
// Reads a chunk payload into a buffer.  src: traced callee
extern "C" void TESFile_GetChunkData_uint(Record* record, void* buffer, int size);

// Handles the sound chunks of a record.  src: reasoned name
void HandleSoundChunk(ChunkTarget* self, Record* record, uint32_t chunkType)
{
    if (record == 0)
        return;

    int kind = TESFile_GetTESForm(record);
    if (kind != 0x36)
        return;

    switch (chunkType) {
    case 0x304d414e:  // 'NAM0'
        if (record->m_field2b8 == 8) {
            uint32_t value;
            TESFile_GetChunkData_uint(record, &value, 4);
            self->m_field168 = value;
        }
        break;
    case 0x4c554f53:  // 'SOUL'
        if (record->m_field2b8 == 1)
            TESFile_GetChunkData_uint(record, &self->m_field170, 1);
        break;
    case 0x50434c53:  // 'SLCP'
        if (record->m_field2b8 == 1)
            TESFile_GetChunkData_uint(record, &self->m_field171, kind - 0x35);
        break;
    }
}

// @f4 0x14035ba70  shared/tesforms/objects/TESSoulGem.cpp:100
namespace ns_TESSoulGem_InitItemImpl {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char TESSoulGem_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void TESSoulGem_InitItemImpl(uint64_t self, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x168);
    outputValue1 = value1;
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = TESForm_GetFile(self, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult1);
    const uint32_t value5 = outputValue1;
    const uint64_t callResult3 = TESForm_GetFormByNumericID(value5);
    const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESSoulGem_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint64_t*>(self + 0x168) = callResult4;
    return;
}
}   // namespace ns_TESSoulGem_InitItemImpl

// @f4 0x14035bb10  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESSoulGem_DEFINED")
namespace ns_TESForm_InitItemTT_TESSoulGem_TESForm_DefaultFormIDResolver_TESSoulGem {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESSoulGem_DEFINED
#define F4_FORM_REFERENCE_TESSoulGem_DEFINED
class TESSoulGem : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESSoulGem_TESForm_DefaultFormIDResolver_TESSoulGem(FormReference<TESSoulGem>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESSoulGem*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESSoulGem_TESForm_DefaultFormIDResolver_TESSoulGem
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESSoulGem_DEFINED")

// @f4 0x14035bb90  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESSoulGem_54_ctor {
class TESSoulGem;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESSoulGem, 54>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(54, this);
}
}   // namespace ns_ConcreteFormFactory_TESSoulGem_54_ctor

// @f4 0x14035bc00  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESSoulGem_54_dtor {
class TESSoulGem;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESSoulGem, 54>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(54);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESSoulGem_54_dtor

// @f4 0x14035bc60  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESSoulGem_operator_call {
// src: RTTI
class TESSoulGem : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESSoulGem.
TESSoulGem* TESForm_DefaultFormIDResolver_TESSoulGem_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESSoulGem*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESSoulGem_operator_call

// @f4 0x14035bd20
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESSoulGem_54_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESSoulGem;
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

ConcreteFormFactory<TESSoulGem, 54>* ConcreteFormFactory_TESSoulGem_54_scalar_deleting_dtor(ConcreteFormFactory<TESSoulGem, 54>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESSoulGem, 54>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESSoulGem_54_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14035bd90
namespace ns_ConcreteObjectFormFactory_TESSoulGem_54_97_9_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESSoulGem_54_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESSoulGem; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESSoulGem(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESSoulGem_54_vftable;
    IFormFactory_UnregisterFormFactory(54);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESSoulGem_54_97_9_scalar_deleting_dtor

// @f4 0x14035be00
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESSoulGem_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESSoulGem_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESSoulGem_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x14035be60  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESSoulGem_54_Create {
class MemoryManager;
class TESSoulGem;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESSoulGem* TESSoulGem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESSoulGem, static_cast<ENUM_FORM_ID>(54)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESSoulGem* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESSoulGem* ConcreteFormFactory<TESSoulGem, static_cast<ENUM_FORM_ID>(54)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x178;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESSoulGem_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESSoulGem_54_Create

// @f4 0x14035beb0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESSoulGem_54_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESSoulGem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESSoulGemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x36);
}
}   // namespace ns_ConcreteFormFactory_TESSoulGem_54_GetFormID

// @f4 0x14035bec0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESSoulGem_54_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESSoulGem_54_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESSoulGem_54_GetFormName

// @f4 0x14035bed0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESSoulGem_54_97_9_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESSoulGem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESSoulGemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace ns_ConcreteObjectFormFactory_TESSoulGem_54_97_9_GetObjectCategory

// @f4 0x14035bee0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESSoulGem_54_97_9_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESSoulGem_54_97_9_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESSoulGem_54_97_9_GetObjectName

// @f4 0x14035bef0  shared/formcomponents/TESForm.h:234
class TESSoulGem;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9> {
public:
    virtual unsigned GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<TESSoulGem, 54, 97, 9>::GetObjectType() const
{
    return 97;
}

// @f4 0x1429ca3d0  shared/tesforms/objects/TESSoulGem.cpp:30
namespace ns_init_TESSoulGem_iSoulLevelValueCommon {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESSoulGem_iSoulLevelValueCommon[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESSoulGem_iSoulLevelValueCommon();
int atexit_atonexit(void (*callback)());

// src: string iSoulLevelValueCommon; registers the game setting and its exit handler.
int RegisterISoulLevelValueCommon() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESSoulGem_iSoulLevelValueCommon);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESSoulGem_iSoulLevelValueCommon);
}
}   // namespace ns_init_TESSoulGem_iSoulLevelValueCommon

// @f4 0x1429ca430  shared/tesforms/objects/TESSoulGem.cpp:32
namespace ns_init_TESSoulGem_iSoulLevelValueGrand {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESSoulGem_iSoulLevelValueGrand[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESSoulGem_iSoulLevelValueGrand();
int atexit_atonexit(void (*callback)());

// src: string iSoulLevelValueGrand; registers the game setting and its exit handler.
int RegisterISoulLevelValueGrand() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESSoulGem_iSoulLevelValueGrand);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESSoulGem_iSoulLevelValueGrand);
}
}   // namespace ns_init_TESSoulGem_iSoulLevelValueGrand

// @f4 0x1429ca490  shared/tesforms/objects/TESSoulGem.cpp:31
namespace ns_init_TESSoulGem_iSoulLevelValueGreater {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESSoulGem_iSoulLevelValueGreater[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESSoulGem_iSoulLevelValueGreater();
int atexit_atonexit(void (*callback)());

// src: string iSoulLevelValueGreater; registers the game setting and its exit handler.
int RegisterISoulLevelValueGreater() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESSoulGem_iSoulLevelValueGreater);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESSoulGem_iSoulLevelValueGreater);
}
}   // namespace ns_init_TESSoulGem_iSoulLevelValueGreater

// @f4 0x1429ca4f0  shared/tesforms/objects/TESSoulGem.cpp:29
namespace ns_init_TESSoulGem_iSoulLevelValueLesser {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESSoulGem_iSoulLevelValueLesser[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESSoulGem_iSoulLevelValueLesser();
int atexit_atonexit(void (*callback)());

// src: string iSoulLevelValueLesser; registers the game setting and its exit handler.
int RegisterISoulLevelValueLesser() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESSoulGem_iSoulLevelValueLesser);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESSoulGem_iSoulLevelValueLesser);
}
}   // namespace ns_init_TESSoulGem_iSoulLevelValueLesser

// @f4 0x1429ca550  shared/tesforms/objects/TESSoulGem.cpp:28
namespace ns_init_TESSoulGem_iSoulLevelValuePetty {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESSoulGem_iSoulLevelValuePetty[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESSoulGem_iSoulLevelValuePetty();
int atexit_atonexit(void (*callback)());

// src: string iSoulLevelValuePetty; registers the game setting and its exit handler.
int RegisterISoulLevelValuePetty() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESSoulGem_iSoulLevelValuePetty);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESSoulGem_iSoulLevelValuePetty);
}
}   // namespace ns_init_TESSoulGem_iSoulLevelValuePetty

// @f4 0x1429ca5b0  shared/tesforms/objects/TESSoulGem.cpp:23
namespace ns_init_TESSoulGem_sSoulLevelNameCommon {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESSoulGem_sSoulLevelNameCommon[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESSoulGem_sSoulLevelNameCommon();
int atexit_atonexit(void (*callback)());

// src: string sSoulLevelNameCommon; registers the game setting and its exit handler.
int RegisterSSoulLevelNameCommon() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESSoulGem_sSoulLevelNameCommon);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESSoulGem_sSoulLevelNameCommon);
}
}   // namespace ns_init_TESSoulGem_sSoulLevelNameCommon

// @f4 0x1429ca610  shared/tesforms/objects/TESSoulGem.cpp:25
namespace ns_init_TESSoulGem_sSoulLevelNameGrand {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESSoulGem_sSoulLevelNameGrand[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESSoulGem_sSoulLevelNameGrand();
int atexit_atonexit(void (*callback)());

// src: string sSoulLevelNameGrand; registers the game setting and its exit handler.
int RegisterSSoulLevelNameGrand() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESSoulGem_sSoulLevelNameGrand);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESSoulGem_sSoulLevelNameGrand);
}
}   // namespace ns_init_TESSoulGem_sSoulLevelNameGrand

// @f4 0x1429ca670  shared/tesforms/objects/TESSoulGem.cpp:24
namespace ns_init_TESSoulGem_sSoulLevelNameGreater {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESSoulGem_sSoulLevelNameGreater[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESSoulGem_sSoulLevelNameGreater();
int atexit_atonexit(void (*callback)());

// src: string sSoulLevelNameGreater; registers the game setting and its exit handler.
int RegisterSSoulLevelNameGreater() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESSoulGem_sSoulLevelNameGreater);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESSoulGem_sSoulLevelNameGreater);
}
}   // namespace ns_init_TESSoulGem_sSoulLevelNameGreater

// @f4 0x1429ca6d0  shared/tesforms/objects/TESSoulGem.cpp:22
namespace ns_init_TESSoulGem_sSoulLevelNameLesser {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESSoulGem_sSoulLevelNameLesser[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESSoulGem_sSoulLevelNameLesser();
int atexit_atonexit(void (*callback)());

// src: string sSoulLevelNameLesser; registers the game setting and its exit handler.
int RegisterSSoulLevelNameLesser() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESSoulGem_sSoulLevelNameLesser);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESSoulGem_sSoulLevelNameLesser);
}
}   // namespace ns_init_TESSoulGem_sSoulLevelNameLesser

// @f4 0x1429ca730  shared/tesforms/objects/TESSoulGem.cpp:21
namespace ns_init_TESSoulGem_sSoulLevelNamePetty {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_GameSettingCollection_pCollection;
extern unsigned char TESSoulGem_sSoulLevelNamePetty[];
void SettingT_GameSettingCollection_InitCollection();
void atexit_TESSoulGem_sSoulLevelNamePetty();
int atexit_atonexit(void (*callback)());

// src: string sSoulLevelNamePetty; registers the game setting and its exit handler.
int RegisterSSoulLevelNamePetty() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Register(TESSoulGem_sSoulLevelNamePetty);
    etMemContextS = previousCategory;
    return atexit_atonexit(atexit_TESSoulGem_sSoulLevelNamePetty);
}
}   // namespace ns_init_TESSoulGem_sSoulLevelNamePetty

// @f4 0x1429ca790  shared/tesforms/objects/TESSoulGem.cpp:17
namespace ns_init_sSoulGemFactory {
extern void* sSoulGemFactory;
extern void* ConcreteObjectFormFactory_TESSoulGem_54_97_9_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sSoulGemFactory();
int atexit_atonexit(void (*apFunc)());

void init_sSoulGemFactory()
{
	IFormFactory_RegisterFormFactory(0x36, &sSoulGemFactory);
	sSoulGemFactory = ConcreteObjectFormFactory_TESSoulGem_54_97_9_vftable;
	atexit_atonexit(atexit_sSoulGemFactory);
}
}   // namespace ns_init_sSoulGemFactory

// @f4 0x142b67b50
namespace ns_atexit_TESSoulGem_iSoulLevelValueCommon {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "iSoulLevelValueCommon" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESSoulGem_iSoulLevelValueCommon;

void SettingDestructor_iSoulLevelValueCommon()
{
    TESSoulGem_iSoulLevelValueCommon = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESSoulGem_iSoulLevelValueCommon);

    Setting_dtor(&TESSoulGem_iSoulLevelValueCommon);
}
}   // namespace ns_atexit_TESSoulGem_iSoulLevelValueCommon

// @f4 0x142b67b90
namespace ns_atexit_TESSoulGem_iSoulLevelValueGrand {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "iSoulLevelValueGrand" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESSoulGem_iSoulLevelValueGrand;

void SettingDestructor_iSoulLevelValueGrand()
{
    TESSoulGem_iSoulLevelValueGrand = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESSoulGem_iSoulLevelValueGrand);

    Setting_dtor(&TESSoulGem_iSoulLevelValueGrand);
}
}   // namespace ns_atexit_TESSoulGem_iSoulLevelValueGrand

// @f4 0x142b67bd0
namespace ns_atexit_TESSoulGem_iSoulLevelValueGreater {
struct GameSetting
{
    const void* dispatch;
};

struct GameSettingCollection;

struct CollectionDispatch
{
    void (*destroy)(GameSettingCollection* collection, uint32_t flags);
    void (*add)(GameSettingCollection* collection, GameSetting* setting);
    void (*remove)(GameSettingCollection* collection, GameSetting* setting);
};

struct GameSettingCollection
{
    const CollectionDispatch* dispatch;
};

extern const void* SettingT_GameSettingCollection_vftable[];
extern GameSetting TESSoulGem_iSoulLevelValueGreater;
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(GameSetting* setting);

void atexit_TESSoulGem_iSoulLevelValueGreater()
{
    TESSoulGem_iSoulLevelValueGreater.dispatch = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    GameSettingCollection* collection = SettingT_GameSettingCollection_pCollection;
    collection->dispatch->remove(collection, &TESSoulGem_iSoulLevelValueGreater);
    return Setting_dtor(&TESSoulGem_iSoulLevelValueGreater);
}
}   // namespace ns_atexit_TESSoulGem_iSoulLevelValueGreater

// @f4 0x142b67c10
namespace ns_atexit_TESSoulGem_iSoulLevelValueLesser {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "iSoulLevelValueLesser" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESSoulGem_iSoulLevelValueLesser;

void SettingDestructor_iSoulLevelValueLesser()
{
    TESSoulGem_iSoulLevelValueLesser = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESSoulGem_iSoulLevelValueLesser);

    Setting_dtor(&TESSoulGem_iSoulLevelValueLesser);
}
}   // namespace ns_atexit_TESSoulGem_iSoulLevelValueLesser

// @f4 0x142b67c50
namespace ns_atexit_TESSoulGem_iSoulLevelValuePetty {
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting TESSoulGem_iSoulLevelValuePetty;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_TESSoulGem_iSoulLevelValuePetty()
{
    TESSoulGem_iSoulLevelValuePetty.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESSoulGem_iSoulLevelValuePetty);
    Setting_dtor(&TESSoulGem_iSoulLevelValuePetty);
}
}   // namespace ns_atexit_TESSoulGem_iSoulLevelValuePetty

// @f4 0x142b67c90
namespace ns_atexit_TESSoulGem_sSoulLevelNameCommon {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sSoulLevelNameCommon" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESSoulGem_sSoulLevelNameCommon;

void SettingDestructor_sSoulLevelNameCommon()
{
    TESSoulGem_sSoulLevelNameCommon = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESSoulGem_sSoulLevelNameCommon);

    Setting_dtor(&TESSoulGem_sSoulLevelNameCommon);
}
}   // namespace ns_atexit_TESSoulGem_sSoulLevelNameCommon

// @f4 0x142b67cd0
namespace ns_atexit_TESSoulGem_sSoulLevelNameGrand {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sSoulLevelNameGrand" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESSoulGem_sSoulLevelNameGrand;

void SettingDestructor_sSoulLevelNameGrand()
{
    TESSoulGem_sSoulLevelNameGrand = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESSoulGem_sSoulLevelNameGrand);

    Setting_dtor(&TESSoulGem_sSoulLevelNameGrand);
}
}   // namespace ns_atexit_TESSoulGem_sSoulLevelNameGrand

// @f4 0x142b67d10
namespace ns_atexit_TESSoulGem_sSoulLevelNameGreater {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sSoulLevelNameGreater" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESSoulGem_sSoulLevelNameGreater;

void SettingDestructor_sSoulLevelNameGreater()
{
    TESSoulGem_sSoulLevelNameGreater = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESSoulGem_sSoulLevelNameGreater);

    Setting_dtor(&TESSoulGem_sSoulLevelNameGreater);
}
}   // namespace ns_atexit_TESSoulGem_sSoulLevelNameGreater

// @f4 0x142b67d50
namespace ns_atexit_TESSoulGem_sSoulLevelNameLesser {
class GameSettingCollection;

// Private stand-ins (Q5 debt until shared headers land).
template <class Owner>
class SettingT {
public:
    virtual ~SettingT();
    virtual void set(const Owner* setting);
};

class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void remove(const void* setting);
    virtual void add(const void* setting);
};

extern SettingT<GameSettingCollection> TESSoulGem_sSoulLevelNameLesser;   // the setting object storage
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;            // owning collection

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(void* setting);

// Builds the setting in place, runs the pre-add hook, registers it with the
// game's settings collection, then hands it to the shared disposer.
void atexit_TESSoulGem_sSoulLevelNameLesser()
{
    new (&TESSoulGem_sSoulLevelNameLesser) SettingT<GameSettingCollection>();

    SettingT_GameSettingCollection_InitCollection();

    SettingT_GameSettingCollection_pCollection->add(&TESSoulGem_sSoulLevelNameLesser);

    Setting_dtor(&TESSoulGem_sSoulLevelNameLesser);
}
}   // namespace ns_atexit_TESSoulGem_sSoulLevelNameLesser

// @f4 0x142b67d90
namespace ns_atexit_TESSoulGem_sSoulLevelNamePetty {
extern "C" void SettingT_GameSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_GameSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_GameSettingCollection_pCollection;

// src: STRING "sSoulLevelNamePetty" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESSoulGem_sSoulLevelNamePetty;

void SettingDestructor_sSoulLevelNamePetty()
{
    TESSoulGem_sSoulLevelNamePetty = &SettingT_GameSettingCollection_vftable;

    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&TESSoulGem_sSoulLevelNamePetty);

    Setting_dtor(&TESSoulGem_sSoulLevelNamePetty);
}
}   // namespace ns_atexit_TESSoulGem_sSoulLevelNamePetty
