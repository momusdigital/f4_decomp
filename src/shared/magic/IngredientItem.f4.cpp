// Functions of shared/magic/IngredientItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1400751e0  shared/magic/IngredientItem.cpp:70
// src: original RTTI IngredientItem; FNV form-constructor lifecycle reference.
extern const unsigned char IngredientItem_vftable_TESBoundObject[];
extern const unsigned char IngredientItem_vftable_TESFullName[];
extern const unsigned char IngredientItem_vftable_BaseFormComponent[];
extern const unsigned char IngredientItem_vftable_IKeywordFormBase[];
extern const unsigned char IngredientItem_vftable_BGSModelMaterialSwap[];
extern const unsigned char IngredientItem_vftable_TESIcon[];
extern const unsigned char IngredientItem_vftable_TESWeightForm[];
extern const unsigned char IngredientItem_vftable_BGSEquipType[];
extern const unsigned char IngredientItem_vftable_BGSDestructibleObjectForm[];
extern const unsigned char IngredientItem_vftable_BGSPickupPutdownSounds[];
extern const unsigned char IngredientItem_vftable_TESValueForm[];
struct Base_MagicItem_dtor {
const void* vptr0;
void* field8;
void* field10;
unsigned short field18;unsigned char formType;unsigned char field1b;unsigned field1c;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
const void* vptr68;
void* field70;
const void* vptr78;
const void* vptr80;
void* field88;
void* field90;
void* field98;
void* fielda0;
void* fielda8;
void* fieldb0;
void* fieldb8;
void* fieldc0;
void* fieldc8;
~Base_MagicItem_dtor();};
struct Base_BGSModelMaterialSwap_dtor {
const void* vptrd0;
void* fieldd8;
void* fielde0;
void* fielde8;
void* fieldf0;
void* fieldf8;
void* field100;
void* field108;
~Base_BGSModelMaterialSwap_dtor();};
struct Base_TESTexture_dtor {
const void* vptr110;
void* field118;
~Base_TESTexture_dtor();};
struct Base_TESWeightForm_dtor {
const void* vptr120;
void* field128;
~Base_TESWeightForm_dtor();};
struct Base_BGSEquipType_ctor {
const void* vptr130;
void* field138;
~Base_BGSEquipType_ctor();};
struct Base_BGSDestructibleObjectForm_dtor {
const void* vptr140;
void* field148;
~Base_BGSDestructibleObjectForm_dtor();};
struct Base_BGSPickupPutdownSounds_dtor {
const void* vptr150;
void* field158;
void* field160;
~Base_BGSPickupPutdownSounds_dtor();};
struct Base_TESValueForm_dtor {
const void* vptr168;
void* field170;
~Base_TESValueForm_dtor();};
extern const unsigned char BaseFormComponent_vftable[];
Base_BGSEquipType_ctor::~Base_BGSEquipType_ctor(){vptr130=BaseFormComponent_vftable;}
struct IngredientItem:Base_MagicItem_dtor,Base_BGSModelMaterialSwap_dtor,Base_TESTexture_dtor,Base_TESWeightForm_dtor,Base_BGSEquipType_ctor,Base_BGSDestructibleObjectForm_dtor,Base_BGSPickupPutdownSounds_dtor,Base_TESValueForm_dtor {void* field178;void* field180;~IngredientItem();void MagicItem_RemoveAllEffects();void TESForm_ClearData();};
IngredientItem::~IngredientItem(){
vptr0=IngredientItem_vftable_TESBoundObject;
vptr68=IngredientItem_vftable_TESFullName;
vptr78=IngredientItem_vftable_BaseFormComponent;
vptr80=IngredientItem_vftable_IKeywordFormBase;
vptrd0=IngredientItem_vftable_BGSModelMaterialSwap;
vptr110=IngredientItem_vftable_TESIcon;
vptr120=IngredientItem_vftable_TESWeightForm;
vptr130=IngredientItem_vftable_BGSEquipType;
vptr140=IngredientItem_vftable_BGSDestructibleObjectForm;
vptr150=IngredientItem_vftable_BGSPickupPutdownSounds;
vptr168=IngredientItem_vftable_TESValueForm;
MagicItem_RemoveAllEffects();TESForm_ClearData();}

// @f4 0x1429a4320  shared/magic/IngredientItem.cpp:50
namespace ns_init_fDefaultIngredientSkillUseModifier {
// src: PC_PDB_2019 0x1429a4320: fDefaultIngredientSkillUseModifier. One definition, two functions: its dynamic initializer 0x1429a4320 and its atexit
// destructor 0x142b53250.
SettingT<GameSettingCollection> fDefaultIngredientSkillUseModifier("fDefaultIngredientSkillUseModifier", 1.0f);
}   // namespace ns_init_fDefaultIngredientSkillUseModifier

// @f4 0x142b53250
// src: PC_PDB_2019 0x1429a4320: fDefaultIngredientSkillUseModifier. One definition, two functions: its dynamic initializer 0x1429a4320 and its atexit
// destructor 0x142b53250.
SettingT<GameSettingCollection> fDefaultIngredientSkillUseModifier("fDefaultIngredientSkillUseModifier", 1.0f);
