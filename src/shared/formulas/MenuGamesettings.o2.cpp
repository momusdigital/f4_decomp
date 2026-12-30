// Functions of shared/formulas/MenuGamesettings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"
#include <string.h>

// @f4 0x140666480  bsmain/Setting.h:704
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

int MenuGamesettings_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x1406664e0  bsmain/Setting.h:728
// MenuGamesettings_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t MenuGamesettings_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::MenuGamesettings_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x140666520  shared/formulas/MenuGamesettings.cpp:1000
namespace ns_MenuGameSettings_IsStimpak {
extern "C" void* StimpakObject_pForm;

struct TESForm
{
    uint8_t unk00[0x14];
    uint32_t iFormID;
};

struct CompareStruct
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

extern "C" bool MenuGameSettings_IsStimpak(TESForm* arForm, void* unused)
{
    CompareStruct* comp = (CompareStruct*)StimpakObject_pForm;
    if (comp != nullptr)
    {
        if (comp->unk14 == arForm->iFormID)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_MenuGameSettings_IsStimpak

// @f4 0x140666540  shared/formulas/MenuGamesettings.cpp:1011
namespace ns_MenuGameSettings_IsRepairKit {
extern "C" void* RepairKitObject_pForm;

struct TESForm
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct CompareStruct
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

extern "C" bool MenuGameSettings_IsRepairKit(TESForm* arForm, void* unused)
{
    CompareStruct* comp = (CompareStruct*)RepairKitObject_pForm;
    if (comp != nullptr)
    {
        if (comp->unk14 == arForm->unk14)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_MenuGameSettings_IsRepairKit

// @f4 0x140666560  shared/formulas/MenuGamesettings.cpp:1178
struct TESForm {
    char baseFields[0x14];
    uint32_t formID;
};

void BSTArrayBase_SetAllocSize(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t, uint32_t);
extern uint32_t NumHolotapeGamesSC;
extern TESForm *AtomicCommand_HolotapeGame_DO_pForm, *ZetaInvaders_HolotapeGame_DO_pForm, *Pipfall_HolotapeGame_DO_pForm;
extern TESForm *RedMenace_HolotapeGame_DO_pForm, *Grognak_HolotapeGame_DO_pForm, *DLC_HolotapeGame1_DO_pForm;

struct FormIDArray : BSScrapArrayAllocator, BSTArrayBase {
    void Reserve(uint32_t wanted) {
        if (wanted > capacity) {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
            BSTArrayBase_SetAllocSize(this, allocator, capacity, wanted, sizeof(uint32_t));
        }
    }

    void Append(const TESForm* form) {
        uint32_t id = form ? form->formID : 0;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, capacity, sizeof(id));
        new (static_cast<uint32_t*>(data) + index) uint32_t(id);
    }
};

// src: reasoned from reserving space and collecting the IDs of six global forms.
void AppendGlobalFormIDs(FormIDArray& ids) {
    ids.Reserve(ids.size + NumHolotapeGamesSC);
    ids.Append(AtomicCommand_HolotapeGame_DO_pForm);
    ids.Append(ZetaInvaders_HolotapeGame_DO_pForm);
    ids.Append(Pipfall_HolotapeGame_DO_pForm);
    ids.Append(RedMenace_HolotapeGame_DO_pForm);
    ids.Append(Grognak_HolotapeGame_DO_pForm);
    ids.Append(DLC_HolotapeGame1_DO_pForm);
}

// @f4 0x142a3c6e0  shared/formulas/MenuGamesettings.cpp:1167
namespace ns_init_AtomicCommand_HolotapeGame_DO {
extern unsigned char AtomicCommand_HolotapeGame_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_AtomicCommand_HolotapeGame_DO();

void init_AtomicCommand_HolotapeGame_DO()
{
    BGSDefaultObject_ctor(AtomicCommand_HolotapeGame_DO, "AtomicCommand_HolotapeGame_DO", 0x32, "Atomic Command Holotape Game");
    atexit_atonexit(atexit_AtomicCommand_HolotapeGame_DO);
}
}   // namespace ns_init_AtomicCommand_HolotapeGame_DO

// @f4 0x142a3c720  shared/formulas/MenuGamesettings.cpp:652
namespace ns_init_AutoLoadHolotape_DO {
extern unsigned char AutoLoadHolotape_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_AutoLoadHolotape_DO();

void init_AutoLoadHolotape_DO()
{
    BGSDefaultObject_ctor(AutoLoadHolotape_DO, "AutoLoadHolotape_DO", 4, "Keyword used on terminals to autoload a holotape");
    atexit_atonexit(atexit_AutoLoadHolotape_DO);
}
}   // namespace ns_init_AutoLoadHolotape_DO

// @f4 0x142a3c760  shared/formulas/MenuGamesettings.cpp:1172
namespace ns_init_DLC_HolotapeGame1_DO {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition DLC_HolotapeGame1_DO;

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key, uint8_t formType,
                    const char* description);
void atexit_DLC_HolotapeGame1_DO();
int atexit_atonexit(void (*cleanup)());

int init_DLC_HolotapeGame1_DO()
{
    BGSDefaultObject_ctor(&DLC_HolotapeGame1_DO, "DLC_HolotapeGame1_DO", 0x32, "Future Use Holotape Game");
    return atexit_atonexit(atexit_DLC_HolotapeGame1_DO);
}
}   // namespace ns_init_DLC_HolotapeGame1_DO

// @f4 0x142a3c7a0  shared/formulas/MenuGamesettings.cpp:1071
namespace ns_init_FastTravelSkipEncumberanceTest_DO {
extern unsigned char FastTravelSkipEncumberanceTest_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FastTravelSkipEncumberanceTest_DO();

void init_FastTravelSkipEncumberanceTest_DO()
{
    BGSDefaultObject_ctor(FastTravelSkipEncumberanceTest_DO, "FastTravelSkipEncumberanceTest_DO", 0x62, "When this actor value is not 0 the over encumbered test will be ignored for fast travel.");
    atexit_atonexit(atexit_FastTravelSkipEncumberanceTest_DO);
}
}   // namespace ns_init_FastTravelSkipEncumberanceTest_DO

// @f4 0x142a3c7e0  shared/formulas/MenuGamesettings.cpp:1171
namespace ns_init_Grognak_HolotapeGame_DO {
extern unsigned char Grognak_HolotapeGame_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Grognak_HolotapeGame_DO();

void init_Grognak_HolotapeGame_DO()
{
    BGSDefaultObject_ctor(Grognak_HolotapeGame_DO, "Grognak_HolotapeGame_DO", 0x32, "Grognak Holotape Game");
    atexit_atonexit(atexit_Grognak_HolotapeGame_DO);
}
}   // namespace ns_init_Grognak_HolotapeGame_DO

// @f4 0x142a3c820  shared/formulas/MenuGamesettings.cpp:1112
namespace ns_init_HC_ActorValueCausesAlchemyItemRepopulateList {
extern unsigned char HC_ActorValueCausesAlchemyItemRepopulateList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HC_ActorValueCausesAlchemyItemRepopulateList();

void init_HC_ActorValueCausesAlchemyItemRepopulateList()
{
    BGSDefaultObject_ctor(HC_ActorValueCausesAlchemyItemRepopulateList, "HC_ActorValueCausesAlchemyItemRepopulateList", 0x5e, "Form list for actor values that update pipboy alchemy stats display");
    atexit_atonexit(atexit_HC_ActorValueCausesAlchemyItemRepopulateList);
}
}   // namespace ns_init_HC_ActorValueCausesAlchemyItemRepopulateList

// @f4 0x142a3c860  shared/formulas/MenuGamesettings.cpp:868
namespace ns_init_HardcoreAdrenalineEffectKeyword_DO {
extern unsigned char HardcoreAdrenalineEffectKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HardcoreAdrenalineEffectKeyword_DO();

void init_HardcoreAdrenalineEffectKeyword_DO()
{
    BGSDefaultObject_ctor(HardcoreAdrenalineEffectKeyword_DO, "HardcoreAdrenalineEffectKeyword_DO", 4, "Keyword that marks a potion that gives adrenaline effects.");
    atexit_atonexit(atexit_HardcoreAdrenalineEffectKeyword_DO);
}
}   // namespace ns_init_HardcoreAdrenalineEffectKeyword_DO

// @f4 0x142a3c8a0  shared/formulas/MenuGamesettings.cpp:863
extern unsigned char HardcoreAllowFastTravelGlobal_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HardcoreAllowFastTravelGlobal_DO();

void init_HardcoreAllowFastTravelGlobal_DO()
{
    BGSDefaultObject_ctor(HardcoreAllowFastTravelGlobal_DO, "HardcoreAllowFastTravelGlobal_DO", 0xb, "Global variable that overrides disabled Hardcore fast-travel.");
    atexit_atonexit(atexit_HardcoreAllowFastTravelGlobal_DO);
}

// @f4 0x142a3c8e0  shared/formulas/MenuGamesettings.cpp:862
namespace ns_init_HardcoreAllowFastTravelList_DO {
extern unsigned char HardcoreAllowFastTravelList_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HardcoreAllowFastTravelList_DO();

void init_HardcoreAllowFastTravelList_DO()
{
    BGSDefaultObject_ctor(HardcoreAllowFastTravelList_DO, "HardcoreAllowFastTravelList_DO", 0x5e, "List of map markers that we are allowed to fast-travel to while in Hardcore mode.");
    atexit_atonexit(atexit_HardcoreAllowFastTravelList_DO);
}
}   // namespace ns_init_HardcoreAllowFastTravelList_DO

// @f4 0x142a3c920  shared/formulas/MenuGamesettings.cpp:867
namespace ns_init_HardcoreDiseaseEffectKeyword_DO {
extern unsigned char HardcoreDiseaseEffectKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HardcoreDiseaseEffectKeyword_DO();

void init_HardcoreDiseaseEffectKeyword_DO()
{
    BGSDefaultObject_ctor(HardcoreDiseaseEffectKeyword_DO, "HardcoreDiseaseEffectKeyword_DO", 4, "Keyword that marks a potion that gives disease effects.");
    atexit_atonexit(atexit_HardcoreDiseaseEffectKeyword_DO);
}
}   // namespace ns_init_HardcoreDiseaseEffectKeyword_DO

// @f4 0x142a3c960  shared/formulas/MenuGamesettings.cpp:865
namespace ns_init_HardcoreHungerEffectKeyword_DO {
extern unsigned char HardcoreHungerEffectKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HardcoreHungerEffectKeyword_DO();

void init_HardcoreHungerEffectKeyword_DO()
{
    BGSDefaultObject_ctor(HardcoreHungerEffectKeyword_DO, "HardcoreHungerEffectKeyword_DO", 4, "Keyword that marks a potion that gives hunger effects.");
    atexit_atonexit(atexit_HardcoreHungerEffectKeyword_DO);
}
}   // namespace ns_init_HardcoreHungerEffectKeyword_DO

// @f4 0x142a3c9a0  shared/formulas/MenuGamesettings.cpp:872
namespace ns_init_HardcoreIconColorKeywordOrange_DO {
extern unsigned char HardcoreIconColorKeywordOrange_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HardcoreIconColorKeywordOrange_DO();

void init_HardcoreIconColorKeywordOrange_DO()
{
    BGSDefaultObject_ctor(HardcoreIconColorKeywordOrange_DO, "HardcoreIconColorKeywordOrange_DO", 4, "Keyword that marks the active effect icon on the hud should be orange.");
    atexit_atonexit(atexit_HardcoreIconColorKeywordOrange_DO);
}
}   // namespace ns_init_HardcoreIconColorKeywordOrange_DO

// @f4 0x142a3c9e0  shared/formulas/MenuGamesettings.cpp:871
namespace ns_init_HardcoreIconColorKeywordRed_DO {
extern unsigned char HardcoreIconColorKeywordRed_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HardcoreIconColorKeywordRed_DO();

void init_HardcoreIconColorKeywordRed_DO()
{
    BGSDefaultObject_ctor(HardcoreIconColorKeywordRed_DO, "HardcoreIconColorKeywordRed_DO", 4, "Keyword that marks the active effect icon on the hud should be red.");
    atexit_atonexit(atexit_HardcoreIconColorKeywordRed_DO);
}
}   // namespace ns_init_HardcoreIconColorKeywordRed_DO

// @f4 0x142a3ca20  shared/formulas/MenuGamesettings.cpp:873
namespace ns_init_HardcoreIconColorKeywordYellow_DO {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition HardcoreIconColorKeywordYellow_DO;
extern const char str_Keyword_that_marks_the_active_effect_ico[];
extern void atexit_HardcoreIconColorKeywordYellow_DO();

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key, uint8_t formType, const char* description);
int atexit_atonexit(void (*cleanup)());

int init_HardcoreIconColorKeywordYellow_DO()
{
    BGSDefaultObject_ctor(&HardcoreIconColorKeywordYellow_DO, "HardcoreIconColorKeywordYellow_DO", 4, str_Keyword_that_marks_the_active_effect_ico);
    return atexit_atonexit(atexit_HardcoreIconColorKeywordYellow_DO);
}
}   // namespace ns_init_HardcoreIconColorKeywordYellow_DO

// @f4 0x142a3ca60  shared/formulas/MenuGamesettings.cpp:1111
namespace ns_init_HardcoreModeSettingsFormList {
extern unsigned char HardcoreModeSettingsFormList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HardcoreModeSettingsFormList();

void init_HardcoreModeSettingsFormList()
{
    BGSDefaultObject_ctor(HardcoreModeSettingsFormList, "HardcoreModeSettingsFormList", 0x5e, "Form list for hard core settings");
    atexit_atonexit(atexit_HardcoreModeSettingsFormList);
}
}   // namespace ns_init_HardcoreModeSettingsFormList

// @f4 0x142a3caa0  shared/formulas/MenuGamesettings.cpp:864
extern unsigned char HardcoreSleepEffectKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HardcoreSleepEffectKeyword_DO();

void init_HardcoreSleepEffectKeyword_DO()
{
    BGSDefaultObject_ctor(HardcoreSleepEffectKeyword_DO, "HardcoreSleepEffectKeyword_DO", 4, "Keyword that marks a potion that gives sleep effects.");
    atexit_atonexit(atexit_HardcoreSleepEffectKeyword_DO);
}

// @f4 0x142a3cae0  shared/formulas/MenuGamesettings.cpp:866
namespace ns_init_HardcoreThirstEffectKeyword_DO {
extern unsigned char HardcoreThirstEffectKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HardcoreThirstEffectKeyword_DO();

void init_HardcoreThirstEffectKeyword_DO()
{
    BGSDefaultObject_ctor(HardcoreThirstEffectKeyword_DO, "HardcoreThirstEffectKeyword_DO", 4, "Keyword that marks a potion that gives thirst effects.");
    atexit_atonexit(atexit_HardcoreThirstEffectKeyword_DO);
}
}   // namespace ns_init_HardcoreThirstEffectKeyword_DO

// @f4 0x142a3cb20  shared/formulas/MenuGamesettings.cpp:1070
namespace ns_init_HoloTapeFSound_DO {
extern unsigned char HoloTapeFSound_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_HoloTapeFSound_DO();

void init_HoloTapeFSound_DO()
{
    BGSDefaultObject_ctor(HoloTapeFSound_DO, "HoloTapeFXSound_DO", 0x84, "Sound played when holo tape starts playing.");
    atexit_atonexit(atexit_HoloTapeFSound_DO);
}
}   // namespace ns_init_HoloTapeFSound_DO

// @f4 0x142a3cb60  shared/formulas/MenuGamesettings.cpp:1075
namespace ns_init_ImmortalModeKillSound_DO {
extern unsigned char ImmortalModeKillSound_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ImmortalModeKillSound_DO();

void init_ImmortalModeKillSound_DO()
{
    BGSDefaultObject_ctor(ImmortalModeKillSound_DO, "ImmortalModeKillSound_DO", 0x84, "Sound played when the player would have been killed while in Immortal Mode.");
    atexit_atonexit(atexit_ImmortalModeKillSound_DO);
}
}   // namespace ns_init_ImmortalModeKillSound_DO

// @f4 0x142a3cba0  shared/formulas/MenuGamesettings.cpp:1083
namespace ns_init_IronSightsSoundDefaultIn {
extern unsigned char IronSightsSoundDefaultIn[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundDefaultIn();

void init_IronSightsSoundDefaultIn()
{
    BGSDefaultObject_ctor(IronSightsSoundDefaultIn, "IronSightsSoundDefaultIn", 0x84, "Default sound played when entering iron sights");
    atexit_atonexit(atexit_IronSightsSoundDefaultIn);
}
}   // namespace ns_init_IronSightsSoundDefaultIn

// @f4 0x142a3cbe0  shared/formulas/MenuGamesettings.cpp:1084
namespace ns_init_IronSightsSoundDefaultOut {
extern unsigned char IronSightsSoundDefaultOut[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundDefaultOut();

void init_IronSightsSoundDefaultOut()
{
    BGSDefaultObject_ctor(IronSightsSoundDefaultOut, "IronSightsSoundDefaultOut", 0x84, "Default sound played when exiting iron sights");
    atexit_atonexit(atexit_IronSightsSoundDefaultOut);
}
}   // namespace ns_init_IronSightsSoundDefaultOut

// @f4 0x142a3cc20  shared/formulas/MenuGamesettings.cpp:1086
namespace ns_init_IronSightsSoundWeaponAIn {
extern unsigned char IronSightsSoundWeaponAIn[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponAIn();

void init_IronSightsSoundWeaponAIn()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponAIn, "IronSightsSoundWeaponAIn", 0x84, "Sound played when entering iron sights with Weapon A");
    atexit_atonexit(atexit_IronSightsSoundWeaponAIn);
}
}   // namespace ns_init_IronSightsSoundWeaponAIn

// @f4 0x142a3cc60  shared/formulas/MenuGamesettings.cpp:1104
namespace ns_init_IronSightsSoundWeaponAKeyword {
extern unsigned char IronSightsSoundWeaponAKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponAKeyword();

void init_IronSightsSoundWeaponAKeyword()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponAKeyword, "IronSightsSoundWeaponAKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    atexit_atonexit(atexit_IronSightsSoundWeaponAKeyword);
}
}   // namespace ns_init_IronSightsSoundWeaponAKeyword

// @f4 0x142a3cca0  shared/formulas/MenuGamesettings.cpp:1087
extern unsigned char IronSightsSoundWeaponAOut[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponAOut();

void init_IronSightsSoundWeaponAOut()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponAOut, "IronSightsSoundWeaponAOut", 0x84, "Sound played when exiting iron sights with Weapon A");
    atexit_atonexit(atexit_IronSightsSoundWeaponAOut);
}

// @f4 0x142a3cce0  shared/formulas/MenuGamesettings.cpp:1089
namespace ns_init_IronSightsSoundWeaponBIn {
extern unsigned char IronSightsSoundWeaponBIn[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponBIn();

void init_IronSightsSoundWeaponBIn()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponBIn, "IronSightsSoundWeaponBIn", 0x84, "Sound played when entering iron sights with Weapon B");
    atexit_atonexit(atexit_IronSightsSoundWeaponBIn);
}
}   // namespace ns_init_IronSightsSoundWeaponBIn

// @f4 0x142a3cd20  shared/formulas/MenuGamesettings.cpp:1105
namespace ns_init_IronSightsSoundWeaponBKeyword {
extern unsigned char IronSightsSoundWeaponBKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponBKeyword();

void init_IronSightsSoundWeaponBKeyword()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponBKeyword, "IronSightsSoundWeaponBKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    atexit_atonexit(atexit_IronSightsSoundWeaponBKeyword);
}
}   // namespace ns_init_IronSightsSoundWeaponBKeyword

// @f4 0x142a3cd60  shared/formulas/MenuGamesettings.cpp:1090
namespace ns_init_IronSightsSoundWeaponBOut {
extern unsigned char IronSightsSoundWeaponBOut[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponBOut();

void init_IronSightsSoundWeaponBOut()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponBOut, "IronSightsSoundWeaponBOut", 0x84, "Sound played when exiting iron sights with Weapon B");
    atexit_atonexit(atexit_IronSightsSoundWeaponBOut);
}
}   // namespace ns_init_IronSightsSoundWeaponBOut

// @f4 0x142a3cda0  shared/formulas/MenuGamesettings.cpp:1092
namespace ns_init_IronSightsSoundWeaponCIn {
extern unsigned char IronSightsSoundWeaponCIn[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponCIn();

void init_IronSightsSoundWeaponCIn()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponCIn, "IronSightsSoundWeaponCIn", 0x84, "Sound played when entering iron sights with Weapon C");
    atexit_atonexit(atexit_IronSightsSoundWeaponCIn);
}
}   // namespace ns_init_IronSightsSoundWeaponCIn

// @f4 0x142a3cde0  shared/formulas/MenuGamesettings.cpp:1106
namespace ns_init_IronSightsSoundWeaponCKeyword {
extern unsigned char IronSightsSoundWeaponCKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponCKeyword();

void init_IronSightsSoundWeaponCKeyword()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponCKeyword, "IronSightsSoundWeaponCKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    atexit_atonexit(atexit_IronSightsSoundWeaponCKeyword);
}
}   // namespace ns_init_IronSightsSoundWeaponCKeyword

// @f4 0x142a3ce20  shared/formulas/MenuGamesettings.cpp:1093
namespace ns_init_IronSightsSoundWeaponCOut {
extern unsigned char IronSightsSoundWeaponCOut[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponCOut();

void init_IronSightsSoundWeaponCOut()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponCOut, "IronSightsSoundWeaponCOut", 0x84, "Sound played when exiting iron sights with Weapon C");
    atexit_atonexit(atexit_IronSightsSoundWeaponCOut);
}
}   // namespace ns_init_IronSightsSoundWeaponCOut

// @f4 0x142a3ce60  shared/formulas/MenuGamesettings.cpp:1095
namespace ns_init_IronSightsSoundWeaponDIn {
extern unsigned char IronSightsSoundWeaponDIn[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponDIn();

void init_IronSightsSoundWeaponDIn()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponDIn, "IronSightsSoundWeaponDIn", 0x84, "Sound played when entering iron sights with Weapon D");
    atexit_atonexit(atexit_IronSightsSoundWeaponDIn);
}
}   // namespace ns_init_IronSightsSoundWeaponDIn

// @f4 0x142a3cea0  shared/formulas/MenuGamesettings.cpp:1107
extern unsigned char IronSightsSoundWeaponDKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponDKeyword();

void init_IronSightsSoundWeaponDKeyword()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponDKeyword, "IronSightsSoundWeaponDKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    atexit_atonexit(atexit_IronSightsSoundWeaponDKeyword);
}

// @f4 0x142a3cee0  shared/formulas/MenuGamesettings.cpp:1096
namespace ns_init_IronSightsSoundWeaponDOut {
extern unsigned char IronSightsSoundWeaponDOut[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponDOut();

void init_IronSightsSoundWeaponDOut()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponDOut, "IronSightsSoundWeaponDOut", 0x84, "Sound played when exiting iron sights with Weapon D");
    atexit_atonexit(atexit_IronSightsSoundWeaponDOut);
}
}   // namespace ns_init_IronSightsSoundWeaponDOut

// @f4 0x142a3cf20  shared/formulas/MenuGamesettings.cpp:1098
namespace ns_init_IronSightsSoundWeaponEIn {
extern unsigned char IronSightsSoundWeaponEIn[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponEIn();

void init_IronSightsSoundWeaponEIn()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponEIn, "IronSightsSoundWeaponEIn", 0x84, "Sound played when entering iron sights with Weapon E");
    atexit_atonexit(atexit_IronSightsSoundWeaponEIn);
}
}   // namespace ns_init_IronSightsSoundWeaponEIn

// @f4 0x142a3cf60  shared/formulas/MenuGamesettings.cpp:1108
namespace ns_init_IronSightsSoundWeaponEKeyword {
extern unsigned char IronSightsSoundWeaponEKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponEKeyword();

void init_IronSightsSoundWeaponEKeyword()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponEKeyword, "IronSightsSoundWeaponEKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    atexit_atonexit(atexit_IronSightsSoundWeaponEKeyword);
}
}   // namespace ns_init_IronSightsSoundWeaponEKeyword

// @f4 0x142a3cfa0  shared/formulas/MenuGamesettings.cpp:1099
namespace ns_init_IronSightsSoundWeaponEOut {
extern unsigned char IronSightsSoundWeaponEOut[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponEOut();

void init_IronSightsSoundWeaponEOut()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponEOut, "IronSightsSoundWeaponEOut", 0x84, "Sound played when exiting iron sights with Weapon E");
    atexit_atonexit(atexit_IronSightsSoundWeaponEOut);
}
}   // namespace ns_init_IronSightsSoundWeaponEOut

// @f4 0x142a3cfe0  shared/formulas/MenuGamesettings.cpp:1101
namespace ns_init_IronSightsSoundWeaponFIn {
extern unsigned char IronSightsSoundWeaponFIn[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponFIn();

void init_IronSightsSoundWeaponFIn()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponFIn, "IronSightsSoundWeaponFIn", 0x84, "Sound played when entering iron sights with Weapon F");
    atexit_atonexit(atexit_IronSightsSoundWeaponFIn);
}
}   // namespace ns_init_IronSightsSoundWeaponFIn

// @f4 0x142a3d020  shared/formulas/MenuGamesettings.cpp:1109
namespace ns_init_IronSightsSoundWeaponFKeyword {
extern unsigned char IronSightsSoundWeaponFKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponFKeyword();

void init_IronSightsSoundWeaponFKeyword()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponFKeyword, "IronSightsSoundWeaponFKeyword", 4, "Keyword used to identify weapons that play iron sights sounds");
    atexit_atonexit(atexit_IronSightsSoundWeaponFKeyword);
}
}   // namespace ns_init_IronSightsSoundWeaponFKeyword

// @f4 0x142a3d060  shared/formulas/MenuGamesettings.cpp:1102
namespace ns_init_IronSightsSoundWeaponFOut {
extern unsigned char IronSightsSoundWeaponFOut[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IronSightsSoundWeaponFOut();

void init_IronSightsSoundWeaponFOut()
{
    BGSDefaultObject_ctor(IronSightsSoundWeaponFOut, "IronSightsSoundWeaponFOut", 0x84, "Sound played when exiting iron sights with Weapon F");
    atexit_atonexit(atexit_IronSightsSoundWeaponFOut);
}
}   // namespace ns_init_IronSightsSoundWeaponFOut

// @f4 0x142a3d0a0  shared/formulas/MenuGamesettings.cpp:861
extern unsigned char IsCircularTerminal_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IsCircularTerminal_DO();

void init_IsCircularTerminal_DO()
{
    BGSDefaultObject_ctor(IsCircularTerminal_DO, "IsCircularTerminal_DO", 4, "Keyword used to mark a terminal as having a circular monitor.");
    atexit_atonexit(atexit_IsCircularTerminal_DO);
}

// @f4 0x142a3d0e0  shared/formulas/MenuGamesettings.cpp:1025
namespace ns_init_Keyword1HMeleeWeap_DO {
extern unsigned char Keyword1HMeleeWeap_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Keyword1HMeleeWeap_DO();

void init_Keyword1HMeleeWeap_DO()
{
    BGSDefaultObject_ctor(Keyword1HMeleeWeap_DO, "Keyword1HMeleeWeap_DO", 4, "This keyword is used to identify any one-handed melee weapons.");
    atexit_atonexit(atexit_Keyword1HMeleeWeap_DO);
}
}   // namespace ns_init_Keyword1HMeleeWeap_DO

// @f4 0x142a3d120  shared/formulas/MenuGamesettings.cpp:1026
namespace ns_init_Keyword2HMeleeWeap_DO {
extern unsigned char Keyword2HMeleeWeap_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Keyword2HMeleeWeap_DO();

void init_Keyword2HMeleeWeap_DO()
{
    BGSDefaultObject_ctor(Keyword2HMeleeWeap_DO, "Keyword2HMeleeWeap_DO", 4, "This keyword is used to identify any two handed melee weapons.");
    atexit_atonexit(atexit_Keyword2HMeleeWeap_DO);
}
}   // namespace ns_init_Keyword2HMeleeWeap_DO

// @f4 0x142a3d160  shared/formulas/MenuGamesettings.cpp:1040
namespace ns_init_KeywordAlienBlaster_DO {
extern unsigned char KeywordAlienBlaster_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordAlienBlaster_DO();

void init_KeywordAlienBlaster_DO()
{
    BGSDefaultObject_ctor(KeywordAlienBlaster_DO, "KeywordAlienBlaster_DO", 4, "This keyword is used to identify the Alien Blaster and variants.");
    atexit_atonexit(atexit_KeywordAlienBlaster_DO);
}
}   // namespace ns_init_KeywordAlienBlaster_DO

// @f4 0x142a3d1a0  shared/formulas/MenuGamesettings.cpp:1022
namespace ns_init_KeywordAssaultRifle_DO {
extern unsigned char KeywordAssaultRifle_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordAssaultRifle_DO();

void init_KeywordAssaultRifle_DO()
{
    BGSDefaultObject_ctor(KeywordAssaultRifle_DO, "KeywordAssaultRifle_DO", 4, "This keyword is used to identify any assault rifle weapons.");
    atexit_atonexit(atexit_KeywordAssaultRifle_DO);
}
}   // namespace ns_init_KeywordAssaultRifle_DO

// @f4 0x142a3d1e0  shared/formulas/MenuGamesettings.cpp:1017
namespace ns_init_KeywordBasicPistol_DO {
extern unsigned char KeywordBasicPistol_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordBasicPistol_DO();

void init_KeywordBasicPistol_DO()
{
    BGSDefaultObject_ctor(KeywordBasicPistol_DO, "KeywordBasicPistol_DO", 4, "This keyword is used to identify any basic pistol weapons.");
    atexit_atonexit(atexit_KeywordBasicPistol_DO);
}
}   // namespace ns_init_KeywordBasicPistol_DO

// @f4 0x142a3d220  shared/formulas/MenuGamesettings.cpp:1021
namespace ns_init_KeywordBasicRifle_DO {
extern unsigned char KeywordBasicRifle_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordBasicRifle_DO();

void init_KeywordBasicRifle_DO()
{
    BGSDefaultObject_ctor(KeywordBasicRifle_DO, "KeywordBasicRifle_DO", 4, "This keyword is used to identify any basic rifle weapons.");
    atexit_atonexit(atexit_KeywordBasicRifle_DO);
}
}   // namespace ns_init_KeywordBasicRifle_DO

// @f4 0x142a3d260  shared/formulas/MenuGamesettings.cpp:1043
namespace ns_init_KeywordBottlecapMine_DO {
// A default object slot registered by name (BGSDefaultObject).
struct BGSDefaultObject;

extern BGSDefaultObject KeywordBottlecapMine_DO;
extern const char str_This_keyword_is_used_to_identify_any_bot[];

void BGSDefaultObject_ctor(BGSDefaultObject* object, const char* name, uint8_t formType, const char* description);
int atexit_atonexit(void (*function)());
void atexit_KeywordBottlecapMine_DO();

// Dynamic initializer: registers the "KeywordBottlecapMine_DO" keyword slot and its release at exit.
void init_KeywordBottlecapMine_DO()
{
    BGSDefaultObject_ctor(&KeywordBottlecapMine_DO, "KeywordBottlecapMine_DO", 4, str_This_keyword_is_used_to_identify_any_bot);
    atexit_atonexit(atexit_KeywordBottlecapMine_DO);
}
}   // namespace ns_init_KeywordBottlecapMine_DO

// @f4 0x142a3d2a0  shared/formulas/MenuGamesettings.cpp:1039
extern unsigned char KeywordBroadsider_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordBroadsider_DO();

void init_KeywordBroadsider_DO()
{
    BGSDefaultObject_ctor(KeywordBroadsider_DO, "KeywordBroadsider_DO", 4, "This keyword is used to identify the Broadsider and variants.");
    atexit_atonexit(atexit_KeywordBroadsider_DO);
}

// @f4 0x142a3d2e0  shared/formulas/MenuGamesettings.cpp:1044
namespace ns_init_KeywordCryoGrenade_DO {
extern unsigned char KeywordCryoGrenade_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordCryoGrenade_DO();

void init_KeywordCryoGrenade_DO()
{
    BGSDefaultObject_ctor(KeywordCryoGrenade_DO, "KeywordCryoGrenade_DO", 4, "This keyword is used to identify any cryo grenade weapons.");
    atexit_atonexit(atexit_KeywordCryoGrenade_DO);
}
}   // namespace ns_init_KeywordCryoGrenade_DO

// @f4 0x142a3d320  shared/formulas/MenuGamesettings.cpp:1045
namespace ns_init_KeywordCryoMine_DO {
extern unsigned char KeywordCryoMine_DO[]; // src: PDB 1.10.155 (KeywordCryoMine_DO)
extern const char str_KeywordCryoMine_DO[];    // "KeywordCryoMine_DO"
extern const char str_This_keyword_is_used_to_identify_any_cry[];    // "This keyword is used to identify any cryo mine weapons."

void BGSDefaultObject_ctor(void* obj, const char* name, unsigned char type, const char* description); // src: PDB 1.10.155 (BGSDefaultObject::BGSDefaultObject)
__int64 atexit_atonexit(__int64 func); // src: PDB 1.10.155 (atexit)
void atexit_KeywordCryoMine_DO(void); // src: PDB 1.10.155 (dynamic atexit destructor for KeywordCryoMine_DO)

// dynamic initializer for 'KeywordCryoMine_DO'  // src: PDB 1.10.155
__int64 init_KeywordCryoMine_DO()
{
    BGSDefaultObject_ctor(&KeywordCryoMine_DO, str_KeywordCryoMine_DO, 4, str_This_keyword_is_used_to_identify_any_cry);
    return atexit_atonexit((__int64)atexit_KeywordCryoMine_DO);
}
}   // namespace ns_init_KeywordCryoMine_DO

// @f4 0x142a3d360  shared/formulas/MenuGamesettings.cpp:1032
namespace ns_init_KeywordCryolator_DO {
extern unsigned char KeywordCryolator_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordCryolator_DO();

void init_KeywordCryolator_DO()
{
    BGSDefaultObject_ctor(KeywordCryolator_DO, "KeywordCryolator_DO", 4, "This keyword is used to identify the Cryolator and variants.");
    atexit_atonexit(atexit_KeywordCryolator_DO);
}
}   // namespace ns_init_KeywordCryolator_DO

// @f4 0x142a3d3a0  shared/formulas/MenuGamesettings.cpp:1029
namespace ns_init_KeywordFatman_DO {
extern unsigned char KeywordFatman_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordFatman_DO();

void init_KeywordFatman_DO()
{
    BGSDefaultObject_ctor(KeywordFatman_DO, "KeywordFatman_DO", 4, "This keyword is used to identify the Fatman and variants.");
    atexit_atonexit(atexit_KeywordFatman_DO);
}
}   // namespace ns_init_KeywordFatman_DO

// @f4 0x142a3d3e0  shared/formulas/MenuGamesettings.cpp:1033
namespace ns_init_KeywordFlamer_DO {
extern unsigned char KeywordFlamer_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordFlamer_DO();

void init_KeywordFlamer_DO()
{
    BGSDefaultObject_ctor(KeywordFlamer_DO, "KeywordFlamer_DO", 4, "This keyword is used to identify the Flamer and variants.");
    atexit_atonexit(atexit_KeywordFlamer_DO);
}
}   // namespace ns_init_KeywordFlamer_DO

// @f4 0x142a3d420  shared/formulas/MenuGamesettings.cpp:1034
namespace ns_init_KeywordFlareGun_DO {
extern unsigned char KeywordFlareGun_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordFlareGun_DO();

void init_KeywordFlareGun_DO()
{
    BGSDefaultObject_ctor(KeywordFlareGun_DO, "KeywordFlareGun_DO", 4, "This keyword is used to identify the Flare Gun and variants.");
    atexit_atonexit(atexit_KeywordFlareGun_DO);
}
}   // namespace ns_init_KeywordFlareGun_DO

// @f4 0x142a3d460  shared/formulas/MenuGamesettings.cpp:1035
namespace ns_init_KeywordGammaGun_DO {
extern unsigned char KeywordGammaGun_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordGammaGun_DO();

void init_KeywordGammaGun_DO()
{
    BGSDefaultObject_ctor(KeywordGammaGun_DO, "KeywordGammaGun_DO", 4, "This keyword is used to identify the Gamma Gun and variants.");
    atexit_atonexit(atexit_KeywordGammaGun_DO);
}
}   // namespace ns_init_KeywordGammaGun_DO

// @f4 0x142a3d4a0  shared/formulas/MenuGamesettings.cpp:1031
extern unsigned char KeywordGatlingLaser_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordGatlingLaser_DO();

void init_KeywordGatlingLaser_DO()
{
    BGSDefaultObject_ctor(KeywordGatlingLaser_DO, "KeywordGatlingLaser_DO", 4, "This keyword is used to identify the Gatling Laser and variants.");
    atexit_atonexit(atexit_KeywordGatlingLaser_DO);
}

// @f4 0x142a3d4e0  shared/formulas/MenuGamesettings.cpp:1023
namespace ns_init_KeywordGaussRifle_DO {
extern unsigned char KeywordGaussRifle_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordGaussRifle_DO();

void init_KeywordGaussRifle_DO()
{
    BGSDefaultObject_ctor(KeywordGaussRifle_DO, "KeywordGaussRifle_DO", 4, "This keyword is used to identify any gauss rifle weapons.");
    atexit_atonexit(atexit_KeywordGaussRifle_DO);
}
}   // namespace ns_init_KeywordGaussRifle_DO

// @f4 0x142a3d520  shared/formulas/MenuGamesettings.cpp:1027
namespace ns_init_KeywordH2HWeap_DO {
// A default object slot registered by name (BGSDefaultObject).
struct BGSDefaultObject;

extern BGSDefaultObject KeywordH2HWeap_DO;

void BGSDefaultObject_ctor(BGSDefaultObject* object, const char* name, uint8_t formType, const char* description);
int atexit_atonexit(void (*function)());
void atexit_KeywordH2HWeap_DO();

// Dynamic initializer: registers the "KeywordH2HWeap_DO" keyword slot and its release at exit.
void init_KeywordH2HWeap_DO()
{
    BGSDefaultObject_ctor(&KeywordH2HWeap_DO, "KeywordH2HWeap_DO", 4, "This keyword is used to identify any hand-to-hand weapons.");
    atexit_atonexit(atexit_KeywordH2HWeap_DO);
}
}   // namespace ns_init_KeywordH2HWeap_DO

// @f4 0x142a3d560  shared/formulas/MenuGamesettings.cpp:1036
namespace ns_init_KeywordJunkJet_DO {
extern unsigned char KeywordJunkJet_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordJunkJet_DO();

void init_KeywordJunkJet_DO()
{
    BGSDefaultObject_ctor(KeywordJunkJet_DO, "KeywordJunkJet_DO", 4, "This keyword is used to identify the Junk Jet and variants.");
    atexit_atonexit(atexit_KeywordJunkJet_DO);
}
}   // namespace ns_init_KeywordJunkJet_DO

// @f4 0x142a3d5a0  shared/formulas/MenuGamesettings.cpp:1024
namespace ns_init_KeywordLaserMusket_DO {
struct DefaultObjectDefinition;

extern DefaultObjectDefinition KeywordLaserMusket_DO;
extern const char str_This_keyword_is_used_to_identify_any_las[];

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key,
                   uint8_t formType, const char* description);
void atexit_KeywordLaserMusket_DO();
int atexit_atonexit(void (*cleanup)());

int init_KeywordLaserMusket_DO()
{
    BGSDefaultObject_ctor(&KeywordLaserMusket_DO, "KeywordLaserMusket_DO", 4, str_This_keyword_is_used_to_identify_any_las);
    return atexit_atonexit(atexit_KeywordLaserMusket_DO);
}
}   // namespace ns_init_KeywordLaserMusket_DO

// @f4 0x142a3d5e0  shared/formulas/MenuGamesettings.cpp:1018
namespace ns_init_KeywordLaserType_DO {
extern unsigned char KeywordLaserType_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordLaserType_DO();

void init_KeywordLaserType_DO()
{
    BGSDefaultObject_ctor(KeywordLaserType_DO, "KeywordLaserType_DO", 4, "This keyword is used to identify any laser-type weapons.");
    atexit_atonexit(atexit_KeywordLaserType_DO);
}
}   // namespace ns_init_KeywordLaserType_DO

// @f4 0x142a3d620  shared/formulas/MenuGamesettings.cpp:1030
namespace ns_init_KeywordMinigun_DO {
extern unsigned char KeywordMinigun_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordMinigun_DO();

void init_KeywordMinigun_DO()
{
    BGSDefaultObject_ctor(KeywordMinigun_DO, "KeywordMinigun_DO", 4, "This keyword is used to identify the Minigun and variants.");
    atexit_atonexit(atexit_KeywordMinigun_DO);
}
}   // namespace ns_init_KeywordMinigun_DO

// @f4 0x142a3d660  shared/formulas/MenuGamesettings.cpp:1028
namespace ns_init_KeywordMissileLauncher_DO {
extern unsigned char KeywordMissileLauncher_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordMissileLauncher_DO();

void init_KeywordMissileLauncher_DO()
{
    BGSDefaultObject_ctor(KeywordMissileLauncher_DO, "KeywordMissileLauncher_DO", 4, "This keyword is used to identify the Missile Launcher and variants.");
    atexit_atonexit(atexit_KeywordMissileLauncher_DO);
}
}   // namespace ns_init_KeywordMissileLauncher_DO

// @f4 0x142a3d6a0  shared/formulas/MenuGamesettings.cpp:1050
extern unsigned char KeywordMolotovCocktail_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordMolotovCocktail_DO();

void init_KeywordMolotovCocktail_DO()
{
    BGSDefaultObject_ctor(KeywordMolotovCocktail_DO, "KeywordMolotovCocktail_DO", 4, "This keyword is used to identify any molotov cocktail weapons.");
    atexit_atonexit(atexit_KeywordMolotovCocktail_DO);
}

// @f4 0x142a3d6e0  shared/formulas/MenuGamesettings.cpp:1051
namespace ns_init_KeywordNukaGrenade_DO {
extern unsigned char KeywordNukaGrenade_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordNukaGrenade_DO();

void init_KeywordNukaGrenade_DO()
{
    BGSDefaultObject_ctor(KeywordNukaGrenade_DO, "KeywordNukaGrenade_DO", 4, "This keyword is used to identify any nuka grenade weapons.");
    atexit_atonexit(atexit_KeywordNukaGrenade_DO);
}
}   // namespace ns_init_KeywordNukaGrenade_DO

// @f4 0x142a3d720  shared/formulas/MenuGamesettings.cpp:1052
namespace ns_init_KeywordNukaMine_DO {
extern unsigned char KeywordNukaMine_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordNukaMine_DO();

void init_KeywordNukaMine_DO()
{
    BGSDefaultObject_ctor(KeywordNukaMine_DO, "KeywordNukaMine_DO", 4, "This keyword is used to identify any nuka mine weapons.");
    atexit_atonexit(atexit_KeywordNukaMine_DO);
}
}   // namespace ns_init_KeywordNukaMine_DO

// @f4 0x142a3d760  shared/formulas/MenuGamesettings.cpp:1048
namespace ns_init_KeywordPlasmaGrenade_DO {
extern unsigned char KeywordPlasmaGrenade_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordPlasmaGrenade_DO();

void init_KeywordPlasmaGrenade_DO()
{
    BGSDefaultObject_ctor(KeywordPlasmaGrenade_DO, "KeywordPlasmaGrenade_DO", 4, "This keyword is used to identify any plasma grenade weapons.");
    atexit_atonexit(atexit_KeywordPlasmaGrenade_DO);
}
}   // namespace ns_init_KeywordPlasmaGrenade_DO

// @f4 0x142a3d7a0  shared/formulas/MenuGamesettings.cpp:1049
namespace ns_init_KeywordPlasmaMine_DO {
extern unsigned char KeywordPlasmaMine_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordPlasmaMine_DO();

void init_KeywordPlasmaMine_DO()
{
    BGSDefaultObject_ctor(KeywordPlasmaMine_DO, "KeywordPlasmaMine_DO", 4, "This keyword is used to identify any plasma mine weapons.");
    atexit_atonexit(atexit_KeywordPlasmaMine_DO);
}
}   // namespace ns_init_KeywordPlasmaMine_DO

// @f4 0x142a3d7e0  shared/formulas/MenuGamesettings.cpp:1019
namespace ns_init_KeywordPlasmaType_DO {
extern unsigned char KeywordPlasmaType_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordPlasmaType_DO();

void init_KeywordPlasmaType_DO()
{
    BGSDefaultObject_ctor(KeywordPlasmaType_DO, "KeywordPlasmaType_DO", 4, "This keyword is used to identify any plasma-type weapons.");
    atexit_atonexit(atexit_KeywordPlasmaType_DO);
}
}   // namespace ns_init_KeywordPlasmaType_DO

// @f4 0x142a3d820  shared/formulas/MenuGamesettings.cpp:1008
namespace ns_init_KeywordPlayerCanRepairKit {
extern unsigned char KeywordPlayerCanRepairKit[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordPlayerCanRepairKit();

void init_KeywordPlayerCanRepairKit()
{
    BGSDefaultObject_ctor(KeywordPlayerCanRepairKit, "KeywordPlayerCanRepairKit_DO", 4, "This identifies a robot that can receive a repairkit.");
    atexit_atonexit(atexit_KeywordPlayerCanRepairKit);
}
}   // namespace ns_init_KeywordPlayerCanRepairKit

// @f4 0x142a3d860  shared/formulas/MenuGamesettings.cpp:1046
namespace ns_init_KeywordPulseGrenade_DO {
extern unsigned char KeywordPulseGrenade_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordPulseGrenade_DO();

void init_KeywordPulseGrenade_DO()
{
    BGSDefaultObject_ctor(KeywordPulseGrenade_DO, "KeywordPulseGrenade_DO", 4, "This keyword is used to identify any pulse grenade weapons.");
    atexit_atonexit(atexit_KeywordPulseGrenade_DO);
}
}   // namespace ns_init_KeywordPulseGrenade_DO

// @f4 0x142a3d8a0  shared/formulas/MenuGamesettings.cpp:1047
extern unsigned char KeywordPulseMine_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordPulseMine_DO();

void init_KeywordPulseMine_DO()
{
    BGSDefaultObject_ctor(KeywordPulseMine_DO, "KeywordPulseMine_DO", 4, "This keyword is used to identify any pulse mine weapons.");
    atexit_atonexit(atexit_KeywordPulseMine_DO);
}

// @f4 0x142a3d8e0  shared/formulas/MenuGamesettings.cpp:1037
namespace ns_init_KeywordRailwayRifle_DO {
extern unsigned char KeywordRailwayRifle_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordRailwayRifle_DO();

void init_KeywordRailwayRifle_DO()
{
    BGSDefaultObject_ctor(KeywordRailwayRifle_DO, "KeywordRailwayRifle_DO", 4, "This keyword is used to identify the Railway Rifle and variants.");
    atexit_atonexit(atexit_KeywordRailwayRifle_DO);
}
}   // namespace ns_init_KeywordRailwayRifle_DO

// @f4 0x142a3d920  shared/formulas/MenuGamesettings.cpp:1007
namespace ns_init_KeywordRepairKitObject {
extern unsigned char KeywordRepairKitObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordRepairKitObject();

void init_KeywordRepairKitObject()
{
    BGSDefaultObject_ctor(KeywordRepairKitObject, "KeywordRepairKitObject_DO", 4, "This keyword is used to identify any repairkit-like objects.");
    atexit_atonexit(atexit_KeywordRepairKitObject);
}
}   // namespace ns_init_KeywordRepairKitObject

// @f4 0x142a3d960  shared/formulas/MenuGamesettings.cpp:1041
namespace ns_init_KeywordRipper_DO {
extern unsigned char KeywordRipper_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordRipper_DO();

void init_KeywordRipper_DO()
{
    BGSDefaultObject_ctor(KeywordRipper_DO, "KeywordRipper_DO", 4, "This keyword is used to identify the Ripper and variants.");
    atexit_atonexit(atexit_KeywordRipper_DO);
}
}   // namespace ns_init_KeywordRipper_DO

// @f4 0x142a3d9a0  shared/formulas/MenuGamesettings.cpp:1042
namespace ns_init_KeywordShishkebab_DO {
extern unsigned char KeywordShishkebab_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordShishkebab_DO();

void init_KeywordShishkebab_DO()
{
    BGSDefaultObject_ctor(KeywordShishkebab_DO, "KeywordShishkebab_DO", 4, "This keyword is used to identify the Shishkebab and variants.");
    atexit_atonexit(atexit_KeywordShishkebab_DO);
}
}   // namespace ns_init_KeywordShishkebab_DO

// @f4 0x142a3d9e0  shared/formulas/MenuGamesettings.cpp:1020
namespace ns_init_KeywordShotgun_DO {
extern unsigned char KeywordShotgun_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordShotgun_DO();

void init_KeywordShotgun_DO()
{
    BGSDefaultObject_ctor(KeywordShotgun_DO, "KeywordShotgun_DO", 4, "This keyword is used to identify any shotgun weapons.");
    atexit_atonexit(atexit_KeywordShotgun_DO);
}
}   // namespace ns_init_KeywordShotgun_DO

// @f4 0x142a3da20  shared/formulas/MenuGamesettings.cpp:987
namespace ns_init_KeywordStimpakObject {
extern unsigned char KeywordStimpakObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordStimpakObject();

void init_KeywordStimpakObject()
{
    BGSDefaultObject_ctor(KeywordStimpakObject, "KeywordStimpakObject_DO", 4, "This keyword is used to identify any stimpak-like objects.");
    atexit_atonexit(atexit_KeywordStimpakObject);
}
}   // namespace ns_init_KeywordStimpakObject

// @f4 0x142a3da60  shared/formulas/MenuGamesettings.cpp:1038
namespace ns_init_KeywordSyringer_DO {
extern unsigned char KeywordSyringer_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordSyringer_DO();

void init_KeywordSyringer_DO()
{
    BGSDefaultObject_ctor(KeywordSyringer_DO, "KeywordSyringer_DO", 4, "This keyword is used to identify the Syringer and variants.");
    atexit_atonexit(atexit_KeywordSyringer_DO);
}
}   // namespace ns_init_KeywordSyringer_DO

// @f4 0x142a3daa0  shared/formulas/MenuGamesettings.cpp:1065
extern unsigned char MapMarkerAlwaysExclude_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MapMarkerAlwaysExclude_DO();

void init_MapMarkerAlwaysExclude_DO()
{
    BGSDefaultObject_ctor(MapMarkerAlwaysExclude_DO, "MapMarkerAlwaysExclude_DO", 4, "This is a map marker that should never be shown.");
    atexit_atonexit(atexit_MapMarkerAlwaysExclude_DO);
}

// @f4 0x142a3dae0  shared/formulas/MenuGamesettings.cpp:1063
namespace ns_init_MapMarkerRaider_DO {
extern unsigned char MapMarkerRaider_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MapMarkerRaider_DO();

void init_MapMarkerRaider_DO()
{
    BGSDefaultObject_ctor(MapMarkerRaider_DO, "MapMarkerRaider_DO", 4, "This is a map marker for a raider settlement.");
    atexit_atonexit(atexit_MapMarkerRaider_DO);
}
}   // namespace ns_init_MapMarkerRaider_DO

// @f4 0x142a3db20  shared/formulas/MenuGamesettings.cpp:1061
namespace ns_init_MapMarkerRefType_DO {
extern unsigned char MapMarkerRefType_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MapMarkerRefType_DO();

void init_MapMarkerRefType_DO()
{
    BGSDefaultObject_ctor(MapMarkerRefType_DO, "MapMarkerRefType_DO", 5, "Keyword used to mark a special ref in a given location as the map marker for that location.");
    atexit_atonexit(atexit_MapMarkerRefType_DO);
}
}   // namespace ns_init_MapMarkerRefType_DO

// @f4 0x142a3db60  shared/formulas/MenuGamesettings.cpp:1064
namespace ns_init_MapMarkerVassal_DO {
extern unsigned char MapMarkerVassal_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_MapMarkerVassal_DO();

void init_MapMarkerVassal_DO()
{
    BGSDefaultObject_ctor(MapMarkerVassal_DO, "MapMarkerVassal_DO", 4, "This is a map marker for a vassal settlement.");
    atexit_atonexit(atexit_MapMarkerVassal_DO);
}
}   // namespace ns_init_MapMarkerVassal_DO

// @f4 0x142a3dba0  shared/formulas/MenuGamesettings.cpp:1123
namespace ns_init_ModMenuSlotKeywordList {
extern unsigned char ModMenuSlotKeywordList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ModMenuSlotKeywordList();

void init_ModMenuSlotKeywordList()
{
    BGSDefaultObject_ctor(ModMenuSlotKeywordList, "ModMenuSlotKeywordList", 0x5e, "This form list should contain keywords for all possible slots, in the order they should appear in the menu.");
    atexit_atonexit(atexit_ModMenuSlotKeywordList);
}
}   // namespace ns_init_ModMenuSlotKeywordList

// @f4 0x142a3dbe0  shared/formulas/MenuGamesettings.cpp:895
namespace ns_init_ModdableBotKeyword {
extern unsigned char ModdableBotKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ModdableBotKeyword();

void init_ModdableBotKeyword()
{
    BGSDefaultObject_ctor(ModdableBotKeyword, "ModdableBotKeyword", 4, "Keyword indicating a bot can be modded");
    atexit_atonexit(atexit_ModdableBotKeyword);
}
}   // namespace ns_init_ModdableBotKeyword

// @f4 0x142a3dc20  shared/formulas/MenuGamesettings.cpp:894
namespace ns_init_NoDetachKeyword {
extern unsigned char NoDetachKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_NoDetachKeyword();

void init_NoDetachKeyword()
{
    BGSDefaultObject_ctor(NoDetachKeyword, "NoDetachKeyword", 4, "Keyword indicating a Mod cannot be detached");
    atexit_atonexit(atexit_NoDetachKeyword);
}
}   // namespace ns_init_NoDetachKeyword

// @f4 0x142a3dc60  shared/formulas/MenuGamesettings.cpp:1067
namespace ns_init_NoFirstTimeLootKeyword_DO {
extern unsigned char NoFirstTimeLootKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_NoFirstTimeLootKeyword_DO();

void init_NoFirstTimeLootKeyword_DO()
{
    BGSDefaultObject_ctor(NoFirstTimeLootKeyword_DO, "NoFirstTimeLootKeyword_DO", 4, "This object will not be removed from a dead actor the first time the player loots the body.");
    atexit_atonexit(atexit_NoFirstTimeLootKeyword_DO);
}
}   // namespace ns_init_NoFirstTimeLootKeyword_DO

// @f4 0x142a3dca0  shared/formulas/MenuGamesettings.cpp:1058
extern unsigned char PerkBulletPenetration[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PerkBulletPenetration();

void init_PerkBulletPenetration()
{
    BGSDefaultObject_ctor(PerkBulletPenetration, "PerkBulletPenetration_DO", 0x5f, "Perk indicating an actor's bullets penetrate geometry.");
    atexit_atonexit(atexit_PerkBulletPenetration);
}

// @f4 0x142a3dce0  shared/formulas/MenuGamesettings.cpp:1055
namespace ns_init_PerkImmuneCold {
extern unsigned char PerkImmuneCold[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PerkImmuneCold();

void init_PerkImmuneCold()
{
    BGSDefaultObject_ctor(PerkImmuneCold, "PerkImmuneCold_DO", 0x5f, "Perk indicating an actor is immune to cold.");
    atexit_atonexit(atexit_PerkImmuneCold);
}
}   // namespace ns_init_PerkImmuneCold

// @f4 0x142a3dd20  shared/formulas/MenuGamesettings.cpp:1054
namespace ns_init_PerkImmuneFire {
extern unsigned char PerkImmuneFire[]; // src: PDB 1.10.155 (PerkImmuneFire_DO)
extern const char str_PerkImmuneFire_DO[];    // "PerkImmuneFire_DO"
extern const char str_Perk_indicating_an_actor_is_immune_to_fi[];    // "Perk indicating an actor is immune to fire."

void BGSDefaultObject_ctor(void* obj, const char* name, unsigned char type, const char* description); // src: PDB 1.10.155 (BGSDefaultObject::BGSDefaultObject)
__int64 atexit_atonexit(__int64 func); // src: PDB 1.10.155 (atexit)
void atexit_PerkImmuneFire(void);            // src: PDB 1.10.155 (dynamic atexit destructor for 'PerkImmuneFire')

// dynamic initializer for 'PerkImmuneFire'  // src: PDB 1.10.155
__int64 init_PerkImmuneFire()
{
    BGSDefaultObject_ctor(&PerkImmuneFire, str_PerkImmuneFire_DO, 0x5f, str_Perk_indicating_an_actor_is_immune_to_fi);
    return atexit_atonexit((__int64)atexit_PerkImmuneFire);
}
}   // namespace ns_init_PerkImmuneFire

// @f4 0x142a3dd60  shared/formulas/MenuGamesettings.cpp:1057
namespace ns_init_PerkImmunePoison {
extern unsigned char PerkImmunePoison[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PerkImmunePoison();

void init_PerkImmunePoison()
{
    BGSDefaultObject_ctor(PerkImmunePoison, "PerkImmunePoison_DO", 0x5f, "Perk indicating an actor is immune to poison.");
    atexit_atonexit(atexit_PerkImmunePoison);
}
}   // namespace ns_init_PerkImmunePoison

// @f4 0x142a3dda0  shared/formulas/MenuGamesettings.cpp:1056
namespace ns_init_PerkImmuneRadiation {
extern unsigned char PerkImmuneRadiation[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PerkImmuneRadiation();

void init_PerkImmuneRadiation()
{
    BGSDefaultObject_ctor(PerkImmuneRadiation, "PerkImmuneRadiation_DO", 0x5f, "Perk indicating an actor is immune to radiation.");
    atexit_atonexit(atexit_PerkImmuneRadiation);
}
}   // namespace ns_init_PerkImmuneRadiation

// @f4 0x142a3dde0  shared/formulas/MenuGamesettings.cpp:992
namespace ns_init_PipboyClean {
extern unsigned char PipboyClean[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PipboyClean();

void init_PipboyClean()
{
    BGSDefaultObject_ctor(PipboyClean, "PipboyCleanObject_DO", 0x1d, "This is the cleaned version of the pipboy.");
    atexit_atonexit(atexit_PipboyClean);
}
}   // namespace ns_init_PipboyClean

// @f4 0x142a3de20  shared/formulas/MenuGamesettings.cpp:993
namespace ns_init_PipboyDusty {
extern unsigned char PipboyDusty[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PipboyDusty();

void init_PipboyDusty()
{
    BGSDefaultObject_ctor(PipboyDusty, "PipboyDustyObject_DO", 0x1d, "This is the pipboy object that is in the player's inventory until it's cleaned.");
    atexit_atonexit(atexit_PipboyDusty);
}
}   // namespace ns_init_PipboyDusty

// @f4 0x142a3de60  shared/formulas/MenuGamesettings.cpp:1169
namespace ns_init_Pipfall_HolotapeGame_DO {
extern unsigned char Pipfall_HolotapeGame_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_Pipfall_HolotapeGame_DO();

void init_Pipfall_HolotapeGame_DO()
{
    BGSDefaultObject_ctor(Pipfall_HolotapeGame_DO, "Pipfall_HolotapeGame_DO", 0x32, "Pipfall Holotape Game");
    atexit_atonexit(atexit_Pipfall_HolotapeGame_DO);
}
}   // namespace ns_init_Pipfall_HolotapeGame_DO

// @f4 0x142a3dea0  shared/formulas/MenuGamesettings.cpp:994
extern unsigned char PlayAnimOnActivateKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayAnimOnActivateKeyword();

void init_PlayAnimOnActivateKeyword()
{
    BGSDefaultObject_ctor(PlayAnimOnActivateKeyword, "PlayAnimOnActivateKeyword_DO", 4, "When an object with this keyword is used by the player he will exit the pipboy and play an animation.");
    atexit_atonexit(atexit_PlayAnimOnActivateKeyword);
}

// @f4 0x142a3dee0  shared/formulas/MenuGamesettings.cpp:573
namespace ns_init_PlayerCannotEquipKeyword {
extern unsigned char PlayerCannotEquipKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PlayerCannotEquipKeyword();

void init_PlayerCannotEquipKeyword()
{
    BGSDefaultObject_ctor(PlayerCannotEquipKeyword, "PlayerCannotEquipKeyword_DO", 4, "Objects with this keyword cannot be equipped by the player.");
    atexit_atonexit(atexit_PlayerCannotEquipKeyword);
}
}   // namespace ns_init_PlayerCannotEquipKeyword

// @f4 0x142a3df20  shared/formulas/MenuGamesettings.cpp:990
namespace ns_init_RadAwayObject {
extern unsigned char RadAwayObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RadAwayObject();

void init_RadAwayObject()
{
    BGSDefaultObject_ctor(RadAwayObject, "RadAwayObject_DO", 0x30, "This is the object which is consumed when the player presses the RadAway button in the menu.");
    atexit_atonexit(atexit_RadAwayObject);
}
}   // namespace ns_init_RadAwayObject

// @f4 0x142a3df60  shared/formulas/MenuGamesettings.cpp:991
namespace ns_init_RadXObject {
extern unsigned char RadXObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RadXObject();

void init_RadXObject()
{
    BGSDefaultObject_ctor(RadXObject, "RadXObject_DO", 0x30, "This is the object which is consumed when the player presses the RadX button in the menu.");
    atexit_atonexit(atexit_RadXObject);
}
}   // namespace ns_init_RadXObject

// @f4 0x142a3dfa0  shared/formulas/MenuGamesettings.cpp:1170
namespace ns_init_RedMenace_HolotapeGame_DO {
extern unsigned char RedMenace_HolotapeGame_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RedMenace_HolotapeGame_DO();

void init_RedMenace_HolotapeGame_DO()
{
    BGSDefaultObject_ctor(RedMenace_HolotapeGame_DO, "RedMenace_HolotapeGame_DO", 0x32, "Red Menace Holotape Game");
    atexit_atonexit(atexit_RedMenace_HolotapeGame_DO);
}
}   // namespace ns_init_RedMenace_HolotapeGame_DO

// @f4 0x142a3dfe0  shared/formulas/MenuGamesettings.cpp:1006
namespace ns_init_RepairKitObject {
extern unsigned char RepairKitObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RepairKitObject();

void init_RepairKitObject()
{
    BGSDefaultObject_ctor(RepairKitObject, "RepairKitObject_DO", 0x30, "This is the object which is consumed when the player uses a repair kit.");
    atexit_atonexit(atexit_RepairKitObject);
}
}   // namespace ns_init_RepairKitObject

// @f4 0x142a3e020  shared/formulas/MenuGamesettings.cpp:1128
namespace ns_init_RobotModMenuBaseBot {
extern unsigned char RobotModMenuBaseBot[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotModMenuBaseBot();

void init_RobotModMenuBaseBot()
{
    BGSDefaultObject_ctor(RobotModMenuBaseBot, "RobotModMenuBaseBot", 0x2d, "This is the robot used for the robot mod menu if the player has no follower.");
    atexit_atonexit(atexit_RobotModMenuBaseBot);
}
}   // namespace ns_init_RobotModMenuBaseBot

// @f4 0x142a3e060  shared/formulas/MenuGamesettings.cpp:1137
namespace ns_init_RobotWorkBench_Codsworth {
extern unsigned char RobotWorkBench_Codsworth[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_Codsworth();

void init_RobotWorkBench_Codsworth()
{
    BGSDefaultObject_ctor(RobotWorkBench_Codsworth, "RobotWorkBench_Codsworth", 0x2d, "A form Robot Workbench utilizes to check for replacing mods upon entering the build a bot menu");
    atexit_atonexit(atexit_RobotWorkBench_Codsworth);
}
}   // namespace ns_init_RobotWorkBench_Codsworth

// @f4 0x142a3e0a0  shared/formulas/MenuGamesettings.cpp:1138
extern unsigned char RobotWorkBench_CodsworthOriginalModList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_CodsworthOriginalModList();

void init_RobotWorkBench_CodsworthOriginalModList()
{
    BGSDefaultObject_ctor(RobotWorkBench_CodsworthOriginalModList, "RobotWorkBench_CodsworthOriginalModList", 0x5e, "Mods attached to the original Codsworth reference.");
    atexit_atonexit(atexit_RobotWorkBench_CodsworthOriginalModList);
}

// @f4 0x142a3e0e0  shared/formulas/MenuGamesettings.cpp:1139
namespace ns_init_RobotWorkBench_CodsworthReplacementModList {
extern unsigned char RobotWorkBench_CodsworthReplacementModList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_CodsworthReplacementModList();

void init_RobotWorkBench_CodsworthReplacementModList()
{
    BGSDefaultObject_ctor(RobotWorkBench_CodsworthReplacementModList, "RobotWorkBench_CodsworthReplacementModList", 0x5e, "DLC01 mods which should replace the mods contained in the CodsworthOriginalModList default object.  Order of mods should match between the two lists.");
    atexit_atonexit(atexit_RobotWorkBench_CodsworthReplacementModList);
}
}   // namespace ns_init_RobotWorkBench_CodsworthReplacementModList

// @f4 0x142a3e120  shared/formulas/MenuGamesettings.cpp:1141
namespace ns_init_RobotWorkBench_Curie {
extern unsigned char RobotWorkBench_Curie[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_Curie();

void init_RobotWorkBench_Curie()
{
    BGSDefaultObject_ctor(RobotWorkBench_Curie, "RobotWorkBench_Curie", 0x2d, "A form Robot Workbench utilizes to check for replacing mods upon entering the build a bot menu");
    atexit_atonexit(atexit_RobotWorkBench_Curie);
}
}   // namespace ns_init_RobotWorkBench_Curie

// @f4 0x142a3e160  shared/formulas/MenuGamesettings.cpp:1142
namespace ns_init_RobotWorkBench_CurieOriginalModList {
extern unsigned char RobotWorkBench_CurieOriginalModList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_CurieOriginalModList();

void init_RobotWorkBench_CurieOriginalModList()
{
    BGSDefaultObject_ctor(RobotWorkBench_CurieOriginalModList, "RobotWorkBench_CurieOriginalModList", 0x5e, "Mods attached to the original Curie reference.");
    atexit_atonexit(atexit_RobotWorkBench_CurieOriginalModList);
}
}   // namespace ns_init_RobotWorkBench_CurieOriginalModList

// @f4 0x142a3e1a0  shared/formulas/MenuGamesettings.cpp:1143
namespace ns_init_RobotWorkBench_CurieReplacementModList {
extern unsigned char RobotWorkBench_CurieReplacementModList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_CurieReplacementModList();

void init_RobotWorkBench_CurieReplacementModList()
{
    BGSDefaultObject_ctor(RobotWorkBench_CurieReplacementModList, "RobotWorkBench_CurieReplacementModList", 0x5e, "DLC01 mods which should replace the mods contained in the RobotWorkBench_CurieOriginalModList default object.  Order of mods should match between the two lists.");
    atexit_atonexit(atexit_RobotWorkBench_CurieReplacementModList);
}
}   // namespace ns_init_RobotWorkBench_CurieReplacementModList

// @f4 0x142a3e1e0  shared/formulas/MenuGamesettings.cpp:1163
namespace ns_init_RobotWorkBench_DefaultBotRecipe {
extern unsigned char RobotWorkBench_DefaultBotRecipe[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_DefaultBotRecipe();

void init_RobotWorkBench_DefaultBotRecipe()
{
    BGSDefaultObject_ctor(RobotWorkBench_DefaultBotRecipe, "RobotWorkBench_DefaultBotRecipe", 0x8f, "Recipe to build the default bot.");
    atexit_atonexit(atexit_RobotWorkBench_DefaultBotRecipe);
}
}   // namespace ns_init_RobotWorkBench_DefaultBotRecipe

// @f4 0x142a3e220  shared/formulas/MenuGamesettings.cpp:1159
namespace ns_init_RobotWorkBench_EquipWeapFirstKeywordList {
extern unsigned char RobotWorkBench_EquipWeapFirstKeywordList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_EquipWeapFirstKeywordList();

void init_RobotWorkBench_EquipWeapFirstKeywordList()
{
    BGSDefaultObject_ctor(RobotWorkBench_EquipWeapFirstKeywordList, "RobotWorkBench_EquipWeapFirstKeywordList", 0x5e, "List of keywords used to equipped weapons first in the Robot Workbench.");
    atexit_atonexit(atexit_RobotWorkBench_EquipWeapFirstKeywordList);
}
}   // namespace ns_init_RobotWorkBench_EquipWeapFirstKeywordList

// @f4 0x142a3e260  shared/formulas/MenuGamesettings.cpp:1157
namespace ns_init_RobotWorkBench_LegsKeyword {
extern unsigned char RobotWorkBench_LegsKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_LegsKeyword();

void init_RobotWorkBench_LegsKeyword()
{
    BGSDefaultObject_ctor(RobotWorkBench_LegsKeyword, "RobotWorkBench_LegsKeyword", 4, "Keyword used to build list of leg mods for the Robot Workbench.");
    atexit_atonexit(atexit_RobotWorkBench_LegsKeyword);
}
}   // namespace ns_init_RobotWorkBench_LegsKeyword

// @f4 0x142a3e2a0  shared/formulas/MenuGamesettings.cpp:1148
extern unsigned char RobotWorkBench_ModExclusionList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_ModExclusionList();

void init_RobotWorkBench_ModExclusionList()
{
    BGSDefaultObject_ctor(RobotWorkBench_ModExclusionList, "RobotWorkBench_ModExclusionList", 0x5e, "A list of mods which when added to a bot cause the removal of the corresponding entry in RobotWorkBench_ModExclusionRemovalList.");
    atexit_atonexit(atexit_RobotWorkBench_ModExclusionList);
}

// @f4 0x142a3e2e0  shared/formulas/MenuGamesettings.cpp:1149
namespace ns_init_RobotWorkBench_ModExclusionRemovalList {
extern unsigned char RobotWorkBench_ModExclusionRemovalList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_ModExclusionRemovalList();

void init_RobotWorkBench_ModExclusionRemovalList()
{
    BGSDefaultObject_ctor(RobotWorkBench_ModExclusionRemovalList, "RobotWorkBench_ModExclusionRemovalList", 0x5e, "A list of mods which are removed when the corresponding mod from  RobotWorkBench_ModExclusionList is added to the bot.");
    atexit_atonexit(atexit_RobotWorkBench_ModExclusionRemovalList);
}
}   // namespace ns_init_RobotWorkBench_ModExclusionRemovalList

// @f4 0x142a3e320  shared/formulas/MenuGamesettings.cpp:1161
namespace ns_init_RobotWorkBench_ModIndexAssignmentList {
extern unsigned char RobotWorkBench_ModIndexAssignmentList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_ModIndexAssignmentList();

void init_RobotWorkBench_ModIndexAssignmentList()
{
    BGSDefaultObject_ctor(RobotWorkBench_ModIndexAssignmentList, "RobotWorkBench_ModIndexAssignmentList", 0x5e, "A list of form lists used to specify mods which can only be placed at certain indices.");
    atexit_atonexit(atexit_RobotWorkBench_ModIndexAssignmentList);
}
}   // namespace ns_init_RobotWorkBench_ModIndexAssignmentList

// @f4 0x142a3e360  shared/formulas/MenuGamesettings.cpp:1153
namespace ns_init_RobotWorkBench_ModIndexPrefixLists {
extern unsigned char RobotWorkBench_ModIndexPrefixLists[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_ModIndexPrefixLists();

void init_RobotWorkBench_ModIndexPrefixLists()
{
    BGSDefaultObject_ctor(RobotWorkBench_ModIndexPrefixLists, "RobotWorkBench_ModIndexPrefixLists", 0x5e, "A list of form lists used to define the prefixes for a mod at a particular index in the mod list menu.");
    atexit_atonexit(atexit_RobotWorkBench_ModIndexPrefixLists);
}
}   // namespace ns_init_RobotWorkBench_ModIndexPrefixLists

// @f4 0x142a3e3a0  shared/formulas/MenuGamesettings.cpp:1154
namespace ns_init_RobotWorkBench_ModIndexPrefix_ModSlotOnly {
extern unsigned char RobotWorkBench_ModIndexPrefix_ModSlotOnly[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_ModIndexPrefix_ModSlotOnly();

void init_RobotWorkBench_ModIndexPrefix_ModSlotOnly()
{
    BGSDefaultObject_ctor(RobotWorkBench_ModIndexPrefix_ModSlotOnly, "RobotWorkBench_ModIndexPrefix_ModSlotOnly", 4, "Keyword that can be added to the entries of RobotWorkBench_ModIndexPrefixLists to indicate the prefix should only be shown for mods without entries selected.");
    atexit_atonexit(atexit_RobotWorkBench_ModIndexPrefix_ModSlotOnly);
}
}   // namespace ns_init_RobotWorkBench_ModIndexPrefix_ModSlotOnly

// @f4 0x142a3e3e0  shared/formulas/MenuGamesettings.cpp:1146
namespace ns_init_RobotWorkBench_ModRaceChangeList {
// The parser helper, its output target, and the registration target; they live in other units.
void BGSDefaultObject_ctor(void* self, const char* name, unsigned char delimiter, void* out);
void atexit_atonexit(void* target);

extern unsigned char RobotWorkBench_ModRaceChangeList;
extern unsigned char str_List_of_lists_of_mods_correspond_to_race;
extern unsigned char atexit_RobotWorkBench_ModRaceChangeList;

// Registers the RobotWorkBench_ModRaceChangeList handler: parses the entry name with the
// caret delimiter into the parse result, then initializes the registration target.
void init_RobotWorkBench_ModRaceChangeList() {
    BGSDefaultObject_ctor(&RobotWorkBench_ModRaceChangeList, "RobotWorkBench_ModRaceChangeList", '^', &str_List_of_lists_of_mods_correspond_to_race);
    atexit_atonexit(&atexit_RobotWorkBench_ModRaceChangeList);
}
}   // namespace ns_init_RobotWorkBench_ModRaceChangeList

// @f4 0x142a3e420  shared/formulas/MenuGamesettings.cpp:1145
namespace ns_init_RobotWorkBench_RaceChangeList {
extern unsigned char RobotWorkBench_RaceChangeList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_RaceChangeList();

void init_RobotWorkBench_RaceChangeList()
{
    BGSDefaultObject_ctor(RobotWorkBench_RaceChangeList, "RobotWorkBench_RaceChangeList", 0x5e, "A list of races which are changed to when a mod is selected from the RobotWorkBench_ModRaceChangeList form list.");
    atexit_atonexit(atexit_RobotWorkBench_RaceChangeList);
}
}   // namespace ns_init_RobotWorkBench_RaceChangeList

// @f4 0x142a3e460  shared/formulas/MenuGamesettings.cpp:1152
namespace ns_init_RobotWorkBench_SlotSubLists {
extern unsigned char RobotWorkBench_SlotSubLists[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_SlotSubLists();

void init_RobotWorkBench_SlotSubLists()
{
    BGSDefaultObject_ctor(RobotWorkBench_SlotSubLists, "RobotWorkBench_SlotSubLists", 0x5e, "A list of form lists used to fill the second level of slots.");
    atexit_atonexit(atexit_RobotWorkBench_SlotSubLists);
}
}   // namespace ns_init_RobotWorkBench_SlotSubLists

// @f4 0x142a3e4a0  shared/formulas/MenuGamesettings.cpp:1151
extern unsigned char RobotWorkBench_TopSlotList[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_TopSlotList();

void init_RobotWorkBench_TopSlotList()
{
    BGSDefaultObject_ctor(RobotWorkBench_TopSlotList, "RobotWorkBench_TopSlotList", 0x5e, "A list of attach points used to fill the top level slots.");
    atexit_atonexit(atexit_RobotWorkBench_TopSlotList);
}

// @f4 0x142a3e4e0  shared/formulas/MenuGamesettings.cpp:1156
namespace ns_init_RobotWorkBench_TorsoKeyword {
extern unsigned char RobotWorkBench_TorsoKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotWorkBench_TorsoKeyword();

void init_RobotWorkBench_TorsoKeyword()
{
    BGSDefaultObject_ctor(RobotWorkBench_TorsoKeyword, "RobotWorkBench_TorsoKeyword", 4, "Keyword used to build list of torso mods for the Robot Workbench.");
    atexit_atonexit(atexit_RobotWorkBench_TorsoKeyword);
}
}   // namespace ns_init_RobotWorkBench_TorsoKeyword

// @f4 0x142a3e520  shared/formulas/MenuGamesettings.cpp:997
namespace ns_init_ShowWornItemsKeyword_DO {
extern unsigned char ShowWornItemsKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ShowWornItemsKeyword_DO();

void init_ShowWornItemsKeyword_DO()
{
    BGSDefaultObject_ctor(ShowWornItemsKeyword_DO, "ShowWornItemsKeyword_DO", 4, "This keyword will allow the teammate container menu to show worn items.");
    atexit_atonexit(atexit_ShowWornItemsKeyword_DO);
}
}   // namespace ns_init_ShowWornItemsKeyword_DO

// @f4 0x142a3e560  shared/formulas/MenuGamesettings.cpp:995
namespace ns_init_StealthBoyObject {
extern unsigned char StealthBoyObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_StealthBoyObject();

void init_StealthBoyObject()
{
    BGSDefaultObject_ctor(StealthBoyObject, "StealthBoyObject_DO", 0x30, "This is the object which is consumed when the player presses the StealthBoy button in the menu.");
    atexit_atonexit(atexit_StealthBoyObject);
}
}   // namespace ns_init_StealthBoyObject

// @f4 0x142a3e5a0  shared/formulas/MenuGamesettings.cpp:988
namespace ns_init_StimpakObject {
extern unsigned char StimpakObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_StimpakObject();

void init_StimpakObject()
{
    BGSDefaultObject_ctor(StimpakObject, "StimpackObject_DO", 0x30, "This is the object which is consumed when the player presses the Stimpak button in the menu.");
    atexit_atonexit(atexit_StimpakObject);
}
}   // namespace ns_init_StimpakObject

// @f4 0x142a3e5e0  shared/formulas/MenuGamesettings.cpp:989
namespace ns_init_SuperStimpakObject {
extern unsigned char SuperStimpakObject[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_SuperStimpakObject();

void init_SuperStimpakObject()
{
    BGSDefaultObject_ctor(SuperStimpakObject, "SuperStimpackObject_DO", 0x30, "This is the object which is consumed when the player presses the Super Stimpak button in the menu.");
    atexit_atonexit(atexit_SuperStimpakObject);
}
}   // namespace ns_init_SuperStimpakObject

// @f4 0x142a3e620  shared/formulas/MenuGamesettings.cpp:859
namespace ns_init_UltraLegendaryObject_DO {
extern unsigned char UltraLegendaryObject_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_UltraLegendaryObject_DO();

void init_UltraLegendaryObject_DO()
{
    BGSDefaultObject_ctor(UltraLegendaryObject_DO, "UltraLegendaryObject_DO", 4, "Ultra-legendary object");
    atexit_atonexit(atexit_UltraLegendaryObject_DO);
}
}   // namespace ns_init_UltraLegendaryObject_DO

// @f4 0x142a3e660  shared/formulas/MenuGamesettings.cpp:996
namespace ns_init_UnarmedPlayerWeapon_DO {
extern unsigned char UnarmedPlayerWeapon_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_UnarmedPlayerWeapon_DO();

void init_UnarmedPlayerWeapon_DO()
{
    BGSDefaultObject_ctor(UnarmedPlayerWeapon_DO, "UnarmedPlayerWeapon_DO", 0x2b, "The unarmed weapon used to calculate the player's displayed attack stats when no weapon is equipped.");
    atexit_atonexit(atexit_UnarmedPlayerWeapon_DO);
}
}   // namespace ns_init_UnarmedPlayerWeapon_DO

// @f4 0x142a3e6a0  shared/formulas/MenuGamesettings.cpp:858
extern unsigned char UnscrappableObject_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_UnscrappableObject_DO();

void init_UnscrappableObject_DO()
{
    BGSDefaultObject_ctor(UnscrappableObject_DO, "UnscrappableObject_DO", 4, "Unscrappable object");
    atexit_atonexit(atexit_UnscrappableObject_DO);
}

// @f4 0x142a3e6e0  shared/formulas/MenuGamesettings.cpp:562
namespace ns_init_VATSApplyCriticalImageSpaceModifier {
extern unsigned char VATSApplyCriticalImageSpaceModifier[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VATSApplyCriticalImageSpaceModifier();

void init_VATSApplyCriticalImageSpaceModifier()
{
    BGSDefaultObject_ctor(VATSApplyCriticalImageSpaceModifier, "VATSApplyCriticalImageSpaceModifier", 0x5d, "Imagespace modifier applied when critical attack is used.");
    atexit_atonexit(atexit_VATSApplyCriticalImageSpaceModifier);
}
}   // namespace ns_init_VATSApplyCriticalImageSpaceModifier

// @f4 0x142a3e720  shared/formulas/MenuGamesettings.cpp:561
namespace ns_init_VATSCriticalButtonImageSpaceModifier {
extern unsigned char VATSCriticalButtonImageSpaceModifier[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VATSCriticalButtonImageSpaceModifier();

void init_VATSCriticalButtonImageSpaceModifier()
{
    BGSDefaultObject_ctor(VATSCriticalButtonImageSpaceModifier, "VATSCriticalButtonImageSpaceModifier", 0x5d, "Imagespace modifier applied when critical attack button is pressed.");
    atexit_atonexit(atexit_VATSCriticalButtonImageSpaceModifier);
}
}   // namespace ns_init_VATSCriticalButtonImageSpaceModifier

// @f4 0x142a3e760  shared/formulas/MenuGamesettings.cpp:570
namespace ns_init_VATSGlassOccludeMaterial {
extern unsigned char VATSGlassOccludeMaterial[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VATSGlassOccludeMaterial();

void init_VATSGlassOccludeMaterial()
{
    BGSDefaultObject_ctor(VATSGlassOccludeMaterial, "VATSGlassOccludeMaterial", 0x66, "Glass material which will occlude targets from VATS targeting.");
    atexit_atonexit(atexit_VATSGlassOccludeMaterial);
}
}   // namespace ns_init_VATSGlassOccludeMaterial

// @f4 0x142a3e7a0  shared/formulas/MenuGamesettings.cpp:564
namespace ns_init_VATSLongBurstKeyword {
extern unsigned char VATSLongBurstKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VATSLongBurstKeyword();

void init_VATSLongBurstKeyword()
{
    BGSDefaultObject_ctor(VATSLongBurstKeyword, "VATSLongBurstKeyword", 4, "Keyword used on weapons that fire extra rounds during a VATS attack action (minigun)");
    atexit_atonexit(atexit_VATSLongBurstKeyword);
}
}   // namespace ns_init_VATSLongBurstKeyword

// @f4 0x142a3e7e0  shared/formulas/MenuGamesettings.cpp:563
namespace ns_init_VATSMenuImageSpaceModifier {
extern unsigned char VATSMenuImageSpaceModifier[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VATSMenuImageSpaceModifier();

void init_VATSMenuImageSpaceModifier()
{
    BGSDefaultObject_ctor(VATSMenuImageSpaceModifier, "VATSMenuImageSpaceModifier", 0x5d, "Imagespace modifier applied when in VATS menu.");
    atexit_atonexit(atexit_VATSMenuImageSpaceModifier);
}
}   // namespace ns_init_VATSMenuImageSpaceModifier

// @f4 0x142a3e820  shared/formulas/MenuGamesettings.cpp:567
namespace ns_init_VATSMysteriousStranger {
extern unsigned char VATSMysteriousStranger[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VATSMysteriousStranger();

void init_VATSMysteriousStranger()
{
    BGSDefaultObject_ctor(VATSMysteriousStranger, "VATSMysteriousStranger", 0x2d, "Actor used as the Mysterious Stranger.");
    atexit_atonexit(atexit_VATSMysteriousStranger);
}
}   // namespace ns_init_VATSMysteriousStranger

// @f4 0x142a3e860  shared/formulas/MenuGamesettings.cpp:568
namespace ns_init_VATSMysteriousStrangerPerk {
extern unsigned char VATSMysteriousStrangerPerk[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VATSMysteriousStrangerPerk();

void init_VATSMysteriousStrangerPerk()
{
    BGSDefaultObject_ctor(VATSMysteriousStrangerPerk, "VATSMysteriousStrangerPerk", 0x5f, "Perk which allows Mysterious Stranger to appear.");
    atexit_atonexit(atexit_VATSMysteriousStrangerPerk);
}
}   // namespace ns_init_VATSMysteriousStrangerPerk

// @f4 0x142a3e8a0  shared/formulas/MenuGamesettings.cpp:569
extern char VATSMysteriousStrangerSoundCategorySnapshot;
extern char str_Sound_category_snapshot_applied_when_Mys;
extern char atexit_VATSMysteriousStrangerSoundCategorySnapshot;
void BGSDefaultObject_ctor(void *, const char *, unsigned char, void *);
void atexit_atonexit(void *);

void init_VATSMysteriousStrangerSoundCategorySnapshot()
{
    BGSDefaultObject_ctor(&VATSMysteriousStrangerSoundCategorySnapshot, "VATSMysteriousStrangerSoundCategorySnapshot", 0x98, &str_Sound_category_snapshot_applied_when_Mys);
    atexit_atonexit(&atexit_VATSMysteriousStrangerSoundCategorySnapshot);
}

// @f4 0x142a3e8e0  shared/formulas/MenuGamesettings.cpp:565
namespace ns_init_VATSRestrictedTarget_DO {
extern unsigned char VATSRestrictedTarget_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VATSRestrictedTarget_DO();

void init_VATSRestrictedTarget_DO()
{
    BGSDefaultObject_ctor(VATSRestrictedTarget_DO, "VATSRestrictedTarget_DO", 4, "Specifies a VATS target that will only display a full body highlight and cannot be attacked.");
    atexit_atonexit(atexit_VATSRestrictedTarget_DO);
}
}   // namespace ns_init_VATSRestrictedTarget_DO

// @f4 0x142a3e920  shared/formulas/MenuGamesettings.cpp:566
namespace ns_init_VATSWeakSpotPerk {
extern unsigned char VATSWeakSpotPerk[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VATSWeakSpotPerk();

void init_VATSWeakSpotPerk()
{
    BGSDefaultObject_ctor(VATSWeakSpotPerk, "VATSWeakSpotPerk", 0x5f, "Perk that enables VATS to show a target's resistances.");
    atexit_atonexit(atexit_VATSWeakSpotPerk);
}
}   // namespace ns_init_VATSWeakSpotPerk

// @f4 0x142a3e960  shared/formulas/MenuGamesettings.cpp:1068
namespace ns_init_VaultSuit_DO {
extern unsigned char VaultSuit_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_VaultSuit_DO();

void init_VaultSuit_DO()
{
    BGSDefaultObject_ctor(VaultSuit_DO, "VaultSuit_DO", 4, "This piece of armor is a vault suit.");
    atexit_atonexit(atexit_VaultSuit_DO);
}
}   // namespace ns_init_VaultSuit_DO

// @f4 0x142a3e9a0  shared/formulas/MenuGamesettings.cpp:860
namespace ns_init_WorkbenchScrappableKeyword {
extern unsigned char WorkbenchScrappableKeyword[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkbenchScrappableKeyword();

void init_WorkbenchScrappableKeyword()
{
    BGSDefaultObject_ctor(WorkbenchScrappableKeyword, "WorkbenchScrappableKeyword", 4, "Keyword indicating a constructible object represents a workbench scrap list.");
    atexit_atonexit(atexit_WorkbenchScrappableKeyword);
}
}   // namespace ns_init_WorkbenchScrappableKeyword

// @f4 0x142a3e9e0  shared/formulas/MenuGamesettings.cpp:854
namespace ns_init_WorkshopBonusHappiness_DO {
extern unsigned char WorkshopBonusHappiness_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopBonusHappiness_DO();

void init_WorkshopBonusHappiness_DO()
{
    BGSDefaultObject_ctor(WorkshopBonusHappiness_DO, "WorkshopBonusHappiness_DO", 0x62, "Workshop bonushappiness av");
    atexit_atonexit(atexit_WorkshopBonusHappiness_DO);
}
}   // namespace ns_init_WorkshopBonusHappiness_DO

// @f4 0x142a3ea20  shared/formulas/MenuGamesettings.cpp:853
namespace ns_init_WorkshopHappiness_DO {
extern unsigned char WorkshopHappiness_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopHappiness_DO();

void init_WorkshopHappiness_DO()
{
    BGSDefaultObject_ctor(WorkshopHappiness_DO, "WorkshopHappiness_DO", 0x62, "Workshop happiness av");
    atexit_atonexit(atexit_WorkshopHappiness_DO);
}
}   // namespace ns_init_WorkshopHappiness_DO

// @f4 0x142a3ea60  shared/formulas/MenuGamesettings.cpp:1060
namespace ns_init_WorkshopLocRefType_DO {
extern unsigned char WorkshopLocRefType_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopLocRefType_DO();

void init_WorkshopLocRefType_DO()
{
    BGSDefaultObject_ctor(WorkshopLocRefType_DO, "WorkshopLocRefType_DO", 5, "Keyword used to mark a special ref in a given location as the workshop container for that location.");
    atexit_atonexit(atexit_WorkshopLocRefType_DO);
}
}   // namespace ns_init_WorkshopLocRefType_DO

// @f4 0x142a3eaa0  shared/formulas/MenuGamesettings.cpp:852
extern unsigned char WorkshopPopulationNoBed_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopPopulationNoBed_DO();

void init_WorkshopPopulationNoBed_DO()
{
    BGSDefaultObject_ctor(WorkshopPopulationNoBed_DO, "WorkshopPopulationNoBed_DO", 0x62, "The number of NPCs assigned to a workshop that do not require beds.");
    atexit_atonexit(atexit_WorkshopPopulationNoBed_DO);
}

// @f4 0x142a3eae0  shared/formulas/MenuGamesettings.cpp:851
namespace ns_init_WorkshopPopulation_DO {
extern unsigned char WorkshopPopulation_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopPopulation_DO();

void init_WorkshopPopulation_DO()
{
    BGSDefaultObject_ctor(WorkshopPopulation_DO, "WorkshopPopulation_DO", 0x62, "Number of NPCs assigned to a workshop.");
    atexit_atonexit(atexit_WorkshopPopulation_DO);
}
}   // namespace ns_init_WorkshopPopulation_DO

// @f4 0x142a3eb20  shared/formulas/MenuGamesettings.cpp:855
namespace ns_init_WorkshopRatingHappinessTarget_DO {
extern unsigned char WorkshopRatingHappinessTarget_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopRatingHappinessTarget_DO();

void init_WorkshopRatingHappinessTarget_DO()
{
    BGSDefaultObject_ctor(WorkshopRatingHappinessTarget_DO, "WorkshopRatingHappinessTarget_DO", 0x62, "Workshop happiness Target av");
    atexit_atonexit(atexit_WorkshopRatingHappinessTarget_DO);
}
}   // namespace ns_init_WorkshopRatingHappinessTarget_DO

// @f4 0x142a3eb60  shared/formulas/MenuGamesettings.cpp:856
namespace ns_init_WorkshopRatingMissingFood_DO {
extern unsigned char WorkshopRatingMissingFood_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkshopRatingMissingFood_DO();

void init_WorkshopRatingMissingFood_DO()
{
    BGSDefaultObject_ctor(WorkshopRatingMissingFood_DO, "WorkshopRatingMissingFood_DO", 0x62, "Workshop Missing Food av");
    atexit_atonexit(atexit_WorkshopRatingMissingFood_DO);
}
}   // namespace ns_init_WorkshopRatingMissingFood_DO

// @f4 0x142a3eba0  shared/formulas/MenuGamesettings.cpp:857
namespace ns_init_WorkshopRatingMissingWater_DO {
struct DefaultObjectDefinition;
extern DefaultObjectDefinition WorkshopRatingMissingWater_DO;

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key,
                   uint8_t formType, const char* description);
void atexit_WorkshopRatingMissingWater_DO();
int atexit_atonexit(void (*cleanup)());

int init_WorkshopRatingMissingWater_DO()
{
    BGSDefaultObject_ctor(&WorkshopRatingMissingWater_DO, "WorkshopRatingMissingWater_DO", 0x62,
                  "Workshop Missing Water av");
    return atexit_atonexit(atexit_WorkshopRatingMissingWater_DO);
}
}   // namespace ns_init_WorkshopRatingMissingWater_DO

// @f4 0x142a3ebe0  shared/formulas/MenuGamesettings.cpp:1168
namespace ns_init_ZetaInvaders_HolotapeGame_DO {
extern unsigned char ZetaInvaders_HolotapeGame_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ZetaInvaders_HolotapeGame_DO();

void init_ZetaInvaders_HolotapeGame_DO()
{
    BGSDefaultObject_ctor(ZetaInvaders_HolotapeGame_DO, "ZetaInvaders_HolotapeGame_DO", 0x32, "Zeta Invaders Holotape Game");
    atexit_atonexit(atexit_ZetaInvaders_HolotapeGame_DO);
}
}   // namespace ns_init_ZetaInvaders_HolotapeGame_DO

// @f4 0x142ba91e0
namespace ns_atexit_AtomicCommand_HolotapeGame_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AtomicCommand_HolotapeGame_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_AtomicCommand_HolotapeGame_DO() { BGSDefaultObject_dtor(&AtomicCommand_HolotapeGame_DO); }
}   // namespace ns_atexit_AtomicCommand_HolotapeGame_DO

// @f4 0x142ba91f0
namespace ns_atexit_AutoLoadHolotape_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AutoLoadHolotape_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_AutoLoadHolotape_DO() { BGSDefaultObject_dtor(&AutoLoadHolotape_DO); }
}   // namespace ns_atexit_AutoLoadHolotape_DO

// @f4 0x142ba9200
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DLC_HolotapeGame1_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_DLC_HolotapeGame1_DO() { BGSDefaultObject_dtor(&DLC_HolotapeGame1_DO); }

// @f4 0x142ba9210
namespace ns_atexit_FastTravelSkipEncumberanceTest_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FastTravelSkipEncumberanceTest_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_FastTravelSkipEncumberanceTest_DO() { BGSDefaultObject_dtor(&FastTravelSkipEncumberanceTest_DO); }
}   // namespace ns_atexit_FastTravelSkipEncumberanceTest_DO

// @f4 0x142ba9220
namespace ns_atexit_Grognak_HolotapeGame_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Grognak_HolotapeGame_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_Grognak_HolotapeGame_DO() { BGSDefaultObject_dtor(&Grognak_HolotapeGame_DO); }
}   // namespace ns_atexit_Grognak_HolotapeGame_DO

// @f4 0x142ba9230
namespace ns_atexit_HC_ActorValueCausesAlchemyItemRepopulateList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HC_ActorValueCausesAlchemyItemRepopulateList;
void BGSDefaultObject_dtor(void *object);

void atexit_HC_ActorValueCausesAlchemyItemRepopulateList() { BGSDefaultObject_dtor(&HC_ActorValueCausesAlchemyItemRepopulateList); }
}   // namespace ns_atexit_HC_ActorValueCausesAlchemyItemRepopulateList

// @f4 0x142ba9240
namespace ns_atexit_HardcoreAdrenalineEffectKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreAdrenalineEffectKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_HardcoreAdrenalineEffectKeyword_DO() { BGSDefaultObject_dtor(&HardcoreAdrenalineEffectKeyword_DO); }
}   // namespace ns_atexit_HardcoreAdrenalineEffectKeyword_DO

// @f4 0x142ba9250
namespace ns_atexit_HardcoreAllowFastTravelGlobal_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreAllowFastTravelGlobal_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_HardcoreAllowFastTravelGlobal_DO() { BGSDefaultObject_dtor(&HardcoreAllowFastTravelGlobal_DO); }
}   // namespace ns_atexit_HardcoreAllowFastTravelGlobal_DO

// @f4 0x142ba9260
namespace ns_atexit_HardcoreAllowFastTravelList_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreAllowFastTravelList_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_HardcoreAllowFastTravelList_DO() { BGSDefaultObject_dtor(&HardcoreAllowFastTravelList_DO); }
}   // namespace ns_atexit_HardcoreAllowFastTravelList_DO

// @f4 0x142ba9270
namespace ns_atexit_HardcoreDiseaseEffectKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreDiseaseEffectKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_HardcoreDiseaseEffectKeyword_DO() { BGSDefaultObject_dtor(&HardcoreDiseaseEffectKeyword_DO); }
}   // namespace ns_atexit_HardcoreDiseaseEffectKeyword_DO

// @f4 0x142ba9280
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreHungerEffectKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_HardcoreHungerEffectKeyword_DO() { BGSDefaultObject_dtor(&HardcoreHungerEffectKeyword_DO); }

// @f4 0x142ba9290
namespace ns_atexit_HardcoreIconColorKeywordOrange_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreIconColorKeywordOrange_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_HardcoreIconColorKeywordOrange_DO() { BGSDefaultObject_dtor(&HardcoreIconColorKeywordOrange_DO); }
}   // namespace ns_atexit_HardcoreIconColorKeywordOrange_DO

// @f4 0x142ba92a0
namespace ns_atexit_HardcoreIconColorKeywordRed_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreIconColorKeywordRed_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_HardcoreIconColorKeywordRed_DO() { BGSDefaultObject_dtor(&HardcoreIconColorKeywordRed_DO); }
}   // namespace ns_atexit_HardcoreIconColorKeywordRed_DO

// @f4 0x142ba92b0
namespace ns_atexit_HardcoreIconColorKeywordYellow_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreIconColorKeywordYellow_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_HardcoreIconColorKeywordYellow_DO() { BGSDefaultObject_dtor(&HardcoreIconColorKeywordYellow_DO); }
}   // namespace ns_atexit_HardcoreIconColorKeywordYellow_DO

// @f4 0x142ba92c0
namespace ns_atexit_HardcoreModeSettingsFormList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreModeSettingsFormList;
void BGSDefaultObject_dtor(void *object);

void atexit_HardcoreModeSettingsFormList() { BGSDefaultObject_dtor(&HardcoreModeSettingsFormList); }
}   // namespace ns_atexit_HardcoreModeSettingsFormList

// @f4 0x142ba92d0
namespace ns_atexit_HardcoreSleepEffectKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreSleepEffectKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_HardcoreSleepEffectKeyword_DO() { BGSDefaultObject_dtor(&HardcoreSleepEffectKeyword_DO); }
}   // namespace ns_atexit_HardcoreSleepEffectKeyword_DO

// @f4 0x142ba92e0
namespace ns_atexit_HardcoreThirstEffectKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HardcoreThirstEffectKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_HardcoreThirstEffectKeyword_DO() { BGSDefaultObject_dtor(&HardcoreThirstEffectKeyword_DO); }
}   // namespace ns_atexit_HardcoreThirstEffectKeyword_DO

// @f4 0x142ba92f0
namespace ns_atexit_HoloTapeFSound_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HoloTapeFSound_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_HoloTapeFSound_DO() { BGSDefaultObject_dtor(&HoloTapeFSound_DO); }
}   // namespace ns_atexit_HoloTapeFSound_DO

// @f4 0x142ba9300
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ImmortalModeKillSound_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ImmortalModeKillSound_DO() { BGSDefaultObject_dtor(&ImmortalModeKillSound_DO); }

// @f4 0x142ba9310
namespace ns_atexit_IronSightsSoundDefaultIn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundDefaultIn;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundDefaultIn() { BGSDefaultObject_dtor(&IronSightsSoundDefaultIn); }
}   // namespace ns_atexit_IronSightsSoundDefaultIn

// @f4 0x142ba9320
namespace ns_atexit_IronSightsSoundDefaultOut {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundDefaultOut;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundDefaultOut() { BGSDefaultObject_dtor(&IronSightsSoundDefaultOut); }
}   // namespace ns_atexit_IronSightsSoundDefaultOut

// @f4 0x142ba9330
namespace ns_atexit_IronSightsSoundWeaponAIn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponAIn;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponAIn() { BGSDefaultObject_dtor(&IronSightsSoundWeaponAIn); }
}   // namespace ns_atexit_IronSightsSoundWeaponAIn

// @f4 0x142ba9340
namespace ns_atexit_IronSightsSoundWeaponAKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponAKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponAKeyword() { BGSDefaultObject_dtor(&IronSightsSoundWeaponAKeyword); }
}   // namespace ns_atexit_IronSightsSoundWeaponAKeyword

// @f4 0x142ba9350
namespace ns_atexit_IronSightsSoundWeaponAOut {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponAOut;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponAOut() { BGSDefaultObject_dtor(&IronSightsSoundWeaponAOut); }
}   // namespace ns_atexit_IronSightsSoundWeaponAOut

// @f4 0x142ba9360
namespace ns_atexit_IronSightsSoundWeaponBIn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponBIn;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponBIn() { BGSDefaultObject_dtor(&IronSightsSoundWeaponBIn); }
}   // namespace ns_atexit_IronSightsSoundWeaponBIn

// @f4 0x142ba9370
namespace ns_atexit_IronSightsSoundWeaponBKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponBKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponBKeyword() { BGSDefaultObject_dtor(&IronSightsSoundWeaponBKeyword); }
}   // namespace ns_atexit_IronSightsSoundWeaponBKeyword

// @f4 0x142ba9380
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponBOut;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponBOut() { BGSDefaultObject_dtor(&IronSightsSoundWeaponBOut); }

// @f4 0x142ba9390
namespace ns_atexit_IronSightsSoundWeaponCIn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponCIn;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponCIn() { BGSDefaultObject_dtor(&IronSightsSoundWeaponCIn); }
}   // namespace ns_atexit_IronSightsSoundWeaponCIn

// @f4 0x142ba93a0
namespace ns_atexit_IronSightsSoundWeaponCKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponCKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponCKeyword() { BGSDefaultObject_dtor(&IronSightsSoundWeaponCKeyword); }
}   // namespace ns_atexit_IronSightsSoundWeaponCKeyword

// @f4 0x142ba93b0
namespace ns_atexit_IronSightsSoundWeaponCOut {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponCOut;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponCOut() { BGSDefaultObject_dtor(&IronSightsSoundWeaponCOut); }
}   // namespace ns_atexit_IronSightsSoundWeaponCOut

// @f4 0x142ba93c0
namespace ns_atexit_IronSightsSoundWeaponDIn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponDIn;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponDIn() { BGSDefaultObject_dtor(&IronSightsSoundWeaponDIn); }
}   // namespace ns_atexit_IronSightsSoundWeaponDIn

// @f4 0x142ba93d0
namespace ns_atexit_IronSightsSoundWeaponDKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponDKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponDKeyword() { BGSDefaultObject_dtor(&IronSightsSoundWeaponDKeyword); }
}   // namespace ns_atexit_IronSightsSoundWeaponDKeyword

// @f4 0x142ba93e0
namespace ns_atexit_IronSightsSoundWeaponDOut {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponDOut;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponDOut() { BGSDefaultObject_dtor(&IronSightsSoundWeaponDOut); }
}   // namespace ns_atexit_IronSightsSoundWeaponDOut

// @f4 0x142ba93f0
namespace ns_atexit_IronSightsSoundWeaponEIn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponEIn;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponEIn() { BGSDefaultObject_dtor(&IronSightsSoundWeaponEIn); }
}   // namespace ns_atexit_IronSightsSoundWeaponEIn

// @f4 0x142ba9400
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponEKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponEKeyword() { BGSDefaultObject_dtor(&IronSightsSoundWeaponEKeyword); }

// @f4 0x142ba9410
namespace ns_atexit_IronSightsSoundWeaponEOut {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponEOut;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponEOut() { BGSDefaultObject_dtor(&IronSightsSoundWeaponEOut); }
}   // namespace ns_atexit_IronSightsSoundWeaponEOut

// @f4 0x142ba9420
namespace ns_atexit_IronSightsSoundWeaponFIn {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponFIn;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponFIn() { BGSDefaultObject_dtor(&IronSightsSoundWeaponFIn); }
}   // namespace ns_atexit_IronSightsSoundWeaponFIn

// @f4 0x142ba9430
namespace ns_atexit_IronSightsSoundWeaponFKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponFKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponFKeyword() { BGSDefaultObject_dtor(&IronSightsSoundWeaponFKeyword); }
}   // namespace ns_atexit_IronSightsSoundWeaponFKeyword

// @f4 0x142ba9440
namespace ns_atexit_IronSightsSoundWeaponFOut {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IronSightsSoundWeaponFOut;
void BGSDefaultObject_dtor(void *object);

void atexit_IronSightsSoundWeaponFOut() { BGSDefaultObject_dtor(&IronSightsSoundWeaponFOut); }
}   // namespace ns_atexit_IronSightsSoundWeaponFOut

// @f4 0x142ba9450
namespace ns_atexit_IsCircularTerminal_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IsCircularTerminal_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_IsCircularTerminal_DO() { BGSDefaultObject_dtor(&IsCircularTerminal_DO); }
}   // namespace ns_atexit_IsCircularTerminal_DO

// @f4 0x142ba9460
namespace ns_atexit_Keyword1HMeleeWeap_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Keyword1HMeleeWeap_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_Keyword1HMeleeWeap_DO() { BGSDefaultObject_dtor(&Keyword1HMeleeWeap_DO); }
}   // namespace ns_atexit_Keyword1HMeleeWeap_DO

// @f4 0x142ba9470
namespace ns_atexit_Keyword2HMeleeWeap_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Keyword2HMeleeWeap_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_Keyword2HMeleeWeap_DO() { BGSDefaultObject_dtor(&Keyword2HMeleeWeap_DO); }
}   // namespace ns_atexit_Keyword2HMeleeWeap_DO

// @f4 0x142ba9480
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordAlienBlaster_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordAlienBlaster_DO() { BGSDefaultObject_dtor(&KeywordAlienBlaster_DO); }

// @f4 0x142ba9490
namespace ns_atexit_KeywordAssaultRifle_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordAssaultRifle_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordAssaultRifle_DO() { BGSDefaultObject_dtor(&KeywordAssaultRifle_DO); }
}   // namespace ns_atexit_KeywordAssaultRifle_DO

// @f4 0x142ba94a0
namespace ns_atexit_KeywordBasicPistol_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordBasicPistol_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordBasicPistol_DO() { BGSDefaultObject_dtor(&KeywordBasicPistol_DO); }
}   // namespace ns_atexit_KeywordBasicPistol_DO

// @f4 0x142ba94b0
namespace ns_atexit_KeywordBasicRifle_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordBasicRifle_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordBasicRifle_DO() { BGSDefaultObject_dtor(&KeywordBasicRifle_DO); }
}   // namespace ns_atexit_KeywordBasicRifle_DO

// @f4 0x142ba94c0
namespace ns_atexit_KeywordBottlecapMine_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordBottlecapMine_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordBottlecapMine_DO() { BGSDefaultObject_dtor(&KeywordBottlecapMine_DO); }
}   // namespace ns_atexit_KeywordBottlecapMine_DO

// @f4 0x142ba94d0
namespace ns_atexit_KeywordBroadsider_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordBroadsider_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordBroadsider_DO() { BGSDefaultObject_dtor(&KeywordBroadsider_DO); }
}   // namespace ns_atexit_KeywordBroadsider_DO

// @f4 0x142ba94e0
namespace ns_atexit_KeywordCryoGrenade_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCryoGrenade_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordCryoGrenade_DO() { BGSDefaultObject_dtor(&KeywordCryoGrenade_DO); }
}   // namespace ns_atexit_KeywordCryoGrenade_DO

// @f4 0x142ba94f0
namespace ns_atexit_KeywordCryoMine_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCryoMine_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordCryoMine_DO() { BGSDefaultObject_dtor(&KeywordCryoMine_DO); }
}   // namespace ns_atexit_KeywordCryoMine_DO

// @f4 0x142ba9500
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCryolator_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordCryolator_DO() { BGSDefaultObject_dtor(&KeywordCryolator_DO); }

// @f4 0x142ba9510
namespace ns_atexit_KeywordFatman_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordFatman_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordFatman_DO() { BGSDefaultObject_dtor(&KeywordFatman_DO); }
}   // namespace ns_atexit_KeywordFatman_DO

// @f4 0x142ba9520
namespace ns_atexit_KeywordFlamer_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordFlamer_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordFlamer_DO() { BGSDefaultObject_dtor(&KeywordFlamer_DO); }
}   // namespace ns_atexit_KeywordFlamer_DO

// @f4 0x142ba9530
namespace ns_atexit_KeywordFlareGun_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordFlareGun_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordFlareGun_DO() { BGSDefaultObject_dtor(&KeywordFlareGun_DO); }
}   // namespace ns_atexit_KeywordFlareGun_DO

// @f4 0x142ba9540
namespace ns_atexit_KeywordGammaGun_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordGammaGun_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordGammaGun_DO() { BGSDefaultObject_dtor(&KeywordGammaGun_DO); }
}   // namespace ns_atexit_KeywordGammaGun_DO

// @f4 0x142ba9550
namespace ns_atexit_KeywordGatlingLaser_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordGatlingLaser_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordGatlingLaser_DO() { BGSDefaultObject_dtor(&KeywordGatlingLaser_DO); }
}   // namespace ns_atexit_KeywordGatlingLaser_DO

// @f4 0x142ba9560
namespace ns_atexit_KeywordGaussRifle_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordGaussRifle_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordGaussRifle_DO() { BGSDefaultObject_dtor(&KeywordGaussRifle_DO); }
}   // namespace ns_atexit_KeywordGaussRifle_DO

// @f4 0x142ba9570
namespace ns_atexit_KeywordH2HWeap_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordH2HWeap_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordH2HWeap_DO() { BGSDefaultObject_dtor(&KeywordH2HWeap_DO); }
}   // namespace ns_atexit_KeywordH2HWeap_DO

// @f4 0x142ba9580
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordJunkJet_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordJunkJet_DO() { BGSDefaultObject_dtor(&KeywordJunkJet_DO); }

// @f4 0x142ba9590
namespace ns_atexit_KeywordLaserMusket_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordLaserMusket_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordLaserMusket_DO() { BGSDefaultObject_dtor(&KeywordLaserMusket_DO); }
}   // namespace ns_atexit_KeywordLaserMusket_DO

// @f4 0x142ba95a0
namespace ns_atexit_KeywordLaserType_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordLaserType_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordLaserType_DO() { BGSDefaultObject_dtor(&KeywordLaserType_DO); }
}   // namespace ns_atexit_KeywordLaserType_DO

// @f4 0x142ba95b0
namespace ns_atexit_KeywordMinigun_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordMinigun_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordMinigun_DO() { BGSDefaultObject_dtor(&KeywordMinigun_DO); }
}   // namespace ns_atexit_KeywordMinigun_DO

// @f4 0x142ba95c0
namespace ns_atexit_KeywordMissileLauncher_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordMissileLauncher_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordMissileLauncher_DO() { BGSDefaultObject_dtor(&KeywordMissileLauncher_DO); }
}   // namespace ns_atexit_KeywordMissileLauncher_DO

// @f4 0x142ba95d0
namespace ns_atexit_KeywordMolotovCocktail_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordMolotovCocktail_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordMolotovCocktail_DO() { BGSDefaultObject_dtor(&KeywordMolotovCocktail_DO); }
}   // namespace ns_atexit_KeywordMolotovCocktail_DO

// @f4 0x142ba95e0
namespace ns_atexit_KeywordNukaGrenade_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordNukaGrenade_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordNukaGrenade_DO() { BGSDefaultObject_dtor(&KeywordNukaGrenade_DO); }
}   // namespace ns_atexit_KeywordNukaGrenade_DO

// @f4 0x142ba95f0
namespace ns_atexit_KeywordNukaMine_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordNukaMine_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordNukaMine_DO() { BGSDefaultObject_dtor(&KeywordNukaMine_DO); }
}   // namespace ns_atexit_KeywordNukaMine_DO

// @f4 0x142ba9600
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPlasmaGrenade_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordPlasmaGrenade_DO() { BGSDefaultObject_dtor(&KeywordPlasmaGrenade_DO); }

// @f4 0x142ba9610
namespace ns_atexit_KeywordPlasmaMine_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPlasmaMine_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordPlasmaMine_DO() { BGSDefaultObject_dtor(&KeywordPlasmaMine_DO); }
}   // namespace ns_atexit_KeywordPlasmaMine_DO

// @f4 0x142ba9620
namespace ns_atexit_KeywordPlasmaType_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPlasmaType_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordPlasmaType_DO() { BGSDefaultObject_dtor(&KeywordPlasmaType_DO); }
}   // namespace ns_atexit_KeywordPlasmaType_DO

// @f4 0x142ba9630
namespace ns_atexit_KeywordPlayerCanRepairKit {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPlayerCanRepairKit;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordPlayerCanRepairKit() { BGSDefaultObject_dtor(&KeywordPlayerCanRepairKit); }
}   // namespace ns_atexit_KeywordPlayerCanRepairKit

// @f4 0x142ba9640
namespace ns_atexit_KeywordPulseGrenade_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPulseGrenade_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordPulseGrenade_DO() { BGSDefaultObject_dtor(&KeywordPulseGrenade_DO); }
}   // namespace ns_atexit_KeywordPulseGrenade_DO

// @f4 0x142ba9650
namespace ns_atexit_KeywordPulseMine_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPulseMine_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordPulseMine_DO() { BGSDefaultObject_dtor(&KeywordPulseMine_DO); }
}   // namespace ns_atexit_KeywordPulseMine_DO

// @f4 0x142ba9660
namespace ns_atexit_KeywordRailwayRifle_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordRailwayRifle_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordRailwayRifle_DO() { BGSDefaultObject_dtor(&KeywordRailwayRifle_DO); }
}   // namespace ns_atexit_KeywordRailwayRifle_DO

// @f4 0x142ba9670
namespace ns_atexit_KeywordRepairKitObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordRepairKitObject;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordRepairKitObject() { BGSDefaultObject_dtor(&KeywordRepairKitObject); }
}   // namespace ns_atexit_KeywordRepairKitObject

// @f4 0x142ba9680
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordRipper_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordRipper_DO() { BGSDefaultObject_dtor(&KeywordRipper_DO); }

// @f4 0x142ba9690
namespace ns_atexit_KeywordShishkebab_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordShishkebab_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordShishkebab_DO() { BGSDefaultObject_dtor(&KeywordShishkebab_DO); }
}   // namespace ns_atexit_KeywordShishkebab_DO

// @f4 0x142ba96a0
namespace ns_atexit_KeywordShotgun_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordShotgun_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordShotgun_DO() { BGSDefaultObject_dtor(&KeywordShotgun_DO); }
}   // namespace ns_atexit_KeywordShotgun_DO

// @f4 0x142ba96b0
namespace ns_atexit_KeywordStimpakObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordStimpakObject;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordStimpakObject() { BGSDefaultObject_dtor(&KeywordStimpakObject); }
}   // namespace ns_atexit_KeywordStimpakObject

// @f4 0x142ba96c0
namespace ns_atexit_KeywordSyringer_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordSyringer_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordSyringer_DO() { BGSDefaultObject_dtor(&KeywordSyringer_DO); }
}   // namespace ns_atexit_KeywordSyringer_DO

// @f4 0x142ba96d0
namespace ns_atexit_MapMarkerAlwaysExclude_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MapMarkerAlwaysExclude_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_MapMarkerAlwaysExclude_DO() { BGSDefaultObject_dtor(&MapMarkerAlwaysExclude_DO); }
}   // namespace ns_atexit_MapMarkerAlwaysExclude_DO

// @f4 0x142ba96e0
namespace ns_atexit_MapMarkerRaider_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MapMarkerRaider_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_MapMarkerRaider_DO() { BGSDefaultObject_dtor(&MapMarkerRaider_DO); }
}   // namespace ns_atexit_MapMarkerRaider_DO

// @f4 0x142ba96f0
namespace ns_atexit_MapMarkerRefType_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MapMarkerRefType_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_MapMarkerRefType_DO() { BGSDefaultObject_dtor(&MapMarkerRefType_DO); }
}   // namespace ns_atexit_MapMarkerRefType_DO

// @f4 0x142ba9700
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MapMarkerVassal_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_MapMarkerVassal_DO() { BGSDefaultObject_dtor(&MapMarkerVassal_DO); }

// @f4 0x142ba9710
namespace ns_atexit_ModMenuSlotKeywordList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ModMenuSlotKeywordList;
void BGSDefaultObject_dtor(void *object);

void atexit_ModMenuSlotKeywordList() { BGSDefaultObject_dtor(&ModMenuSlotKeywordList); }
}   // namespace ns_atexit_ModMenuSlotKeywordList

// @f4 0x142ba9720
namespace ns_atexit_ModdableBotKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ModdableBotKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_ModdableBotKeyword() { BGSDefaultObject_dtor(&ModdableBotKeyword); }
}   // namespace ns_atexit_ModdableBotKeyword

// @f4 0x142ba9730
namespace ns_atexit_NoDetachKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoDetachKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_NoDetachKeyword() { BGSDefaultObject_dtor(&NoDetachKeyword); }
}   // namespace ns_atexit_NoDetachKeyword

// @f4 0x142ba9740
namespace ns_atexit_NoFirstTimeLootKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NoFirstTimeLootKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_NoFirstTimeLootKeyword_DO() { BGSDefaultObject_dtor(&NoFirstTimeLootKeyword_DO); }
}   // namespace ns_atexit_NoFirstTimeLootKeyword_DO

// @f4 0x142ba9750
namespace ns_atexit_PerkBulletPenetration {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PerkBulletPenetration;
void BGSDefaultObject_dtor(void *object);

void atexit_PerkBulletPenetration() { BGSDefaultObject_dtor(&PerkBulletPenetration); }
}   // namespace ns_atexit_PerkBulletPenetration

// @f4 0x142ba9760
namespace ns_atexit_PerkImmuneCold {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PerkImmuneCold;
void BGSDefaultObject_dtor(void *object);

void atexit_PerkImmuneCold() { BGSDefaultObject_dtor(&PerkImmuneCold); }
}   // namespace ns_atexit_PerkImmuneCold

// @f4 0x142ba9770
namespace ns_atexit_PerkImmuneFire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PerkImmuneFire;
void BGSDefaultObject_dtor(void *object);

void atexit_PerkImmuneFire() { BGSDefaultObject_dtor(&PerkImmuneFire); }
}   // namespace ns_atexit_PerkImmuneFire

// @f4 0x142ba9780
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PerkImmunePoison;
void BGSDefaultObject_dtor(void *object);

void atexit_PerkImmunePoison() { BGSDefaultObject_dtor(&PerkImmunePoison); }

// @f4 0x142ba9790
namespace ns_atexit_PerkImmuneRadiation {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PerkImmuneRadiation;
void BGSDefaultObject_dtor(void *object);

void atexit_PerkImmuneRadiation() { BGSDefaultObject_dtor(&PerkImmuneRadiation); }
}   // namespace ns_atexit_PerkImmuneRadiation

// @f4 0x142ba97a0
namespace ns_atexit_PipboyClean {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyClean;
void BGSDefaultObject_dtor(void *object);

void atexit_PipboyClean() { BGSDefaultObject_dtor(&PipboyClean); }
}   // namespace ns_atexit_PipboyClean

// @f4 0x142ba97b0
namespace ns_atexit_PipboyDusty {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyDusty;
void BGSDefaultObject_dtor(void *object);

void atexit_PipboyDusty() { BGSDefaultObject_dtor(&PipboyDusty); }
}   // namespace ns_atexit_PipboyDusty

// @f4 0x142ba97c0
namespace ns_atexit_Pipfall_HolotapeGame_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char Pipfall_HolotapeGame_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_Pipfall_HolotapeGame_DO() { BGSDefaultObject_dtor(&Pipfall_HolotapeGame_DO); }
}   // namespace ns_atexit_Pipfall_HolotapeGame_DO

// @f4 0x142ba97d0
namespace ns_atexit_PlayAnimOnActivateKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayAnimOnActivateKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayAnimOnActivateKeyword() { BGSDefaultObject_dtor(&PlayAnimOnActivateKeyword); }
}   // namespace ns_atexit_PlayAnimOnActivateKeyword

// @f4 0x142ba97e0
namespace ns_atexit_PlayerCannotEquipKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerCannotEquipKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_PlayerCannotEquipKeyword() { BGSDefaultObject_dtor(&PlayerCannotEquipKeyword); }
}   // namespace ns_atexit_PlayerCannotEquipKeyword

// @f4 0x142ba97f0
namespace ns_atexit_RadAwayObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RadAwayObject;
void BGSDefaultObject_dtor(void *object);

void atexit_RadAwayObject() { BGSDefaultObject_dtor(&RadAwayObject); }
}   // namespace ns_atexit_RadAwayObject

// @f4 0x142ba9800
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RadXObject;
void BGSDefaultObject_dtor(void *object);

void atexit_RadXObject() { BGSDefaultObject_dtor(&RadXObject); }

// @f4 0x142ba9810
namespace ns_atexit_RedMenace_HolotapeGame_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RedMenace_HolotapeGame_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_RedMenace_HolotapeGame_DO() { BGSDefaultObject_dtor(&RedMenace_HolotapeGame_DO); }
}   // namespace ns_atexit_RedMenace_HolotapeGame_DO

// @f4 0x142ba9820
namespace ns_atexit_RepairKitObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RepairKitObject;
void BGSDefaultObject_dtor(void *object);

void atexit_RepairKitObject() { BGSDefaultObject_dtor(&RepairKitObject); }
}   // namespace ns_atexit_RepairKitObject

// @f4 0x142ba9830
namespace ns_atexit_RobotModMenuBaseBot {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotModMenuBaseBot;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotModMenuBaseBot() { BGSDefaultObject_dtor(&RobotModMenuBaseBot); }
}   // namespace ns_atexit_RobotModMenuBaseBot

// @f4 0x142ba9840
namespace ns_atexit_RobotWorkBench_Codsworth {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_Codsworth;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_Codsworth() { BGSDefaultObject_dtor(&RobotWorkBench_Codsworth); }
}   // namespace ns_atexit_RobotWorkBench_Codsworth

// @f4 0x142ba9850
namespace ns_atexit_RobotWorkBench_CodsworthOriginalModList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_CodsworthOriginalModList;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_CodsworthOriginalModList() { BGSDefaultObject_dtor(&RobotWorkBench_CodsworthOriginalModList); }
}   // namespace ns_atexit_RobotWorkBench_CodsworthOriginalModList

// @f4 0x142ba9860
namespace ns_atexit_RobotWorkBench_CodsworthReplacementModList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_CodsworthReplacementModList;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_CodsworthReplacementModList() { BGSDefaultObject_dtor(&RobotWorkBench_CodsworthReplacementModList); }
}   // namespace ns_atexit_RobotWorkBench_CodsworthReplacementModList

// @f4 0x142ba9870
namespace ns_atexit_RobotWorkBench_Curie {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_Curie;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_Curie() { BGSDefaultObject_dtor(&RobotWorkBench_Curie); }
}   // namespace ns_atexit_RobotWorkBench_Curie

// @f4 0x142ba9880
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_CurieOriginalModList;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_CurieOriginalModList() { BGSDefaultObject_dtor(&RobotWorkBench_CurieOriginalModList); }

// @f4 0x142ba9890
namespace ns_atexit_RobotWorkBench_CurieReplacementModList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_CurieReplacementModList;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_CurieReplacementModList() { BGSDefaultObject_dtor(&RobotWorkBench_CurieReplacementModList); }
}   // namespace ns_atexit_RobotWorkBench_CurieReplacementModList

// @f4 0x142ba98a0
namespace ns_atexit_RobotWorkBench_DefaultBotRecipe {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_DefaultBotRecipe;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_DefaultBotRecipe() { BGSDefaultObject_dtor(&RobotWorkBench_DefaultBotRecipe); }
}   // namespace ns_atexit_RobotWorkBench_DefaultBotRecipe

// @f4 0x142ba98b0
namespace ns_atexit_RobotWorkBench_EquipWeapFirstKeywordList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_EquipWeapFirstKeywordList;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_EquipWeapFirstKeywordList() { BGSDefaultObject_dtor(&RobotWorkBench_EquipWeapFirstKeywordList); }
}   // namespace ns_atexit_RobotWorkBench_EquipWeapFirstKeywordList

// @f4 0x142ba98c0
namespace ns_atexit_RobotWorkBench_LegsKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_LegsKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_LegsKeyword() { BGSDefaultObject_dtor(&RobotWorkBench_LegsKeyword); }
}   // namespace ns_atexit_RobotWorkBench_LegsKeyword

// @f4 0x142ba98d0
namespace ns_atexit_RobotWorkBench_ModExclusionList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_ModExclusionList;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_ModExclusionList() { BGSDefaultObject_dtor(&RobotWorkBench_ModExclusionList); }
}   // namespace ns_atexit_RobotWorkBench_ModExclusionList

// @f4 0x142ba98e0
namespace ns_atexit_RobotWorkBench_ModExclusionRemovalList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_ModExclusionRemovalList;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_ModExclusionRemovalList() { BGSDefaultObject_dtor(&RobotWorkBench_ModExclusionRemovalList); }
}   // namespace ns_atexit_RobotWorkBench_ModExclusionRemovalList

// @f4 0x142ba98f0
namespace ns_atexit_RobotWorkBench_ModIndexAssignmentList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_ModIndexAssignmentList;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_ModIndexAssignmentList() { BGSDefaultObject_dtor(&RobotWorkBench_ModIndexAssignmentList); }
}   // namespace ns_atexit_RobotWorkBench_ModIndexAssignmentList

// @f4 0x142ba9900
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_ModIndexPrefixLists;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_ModIndexPrefixLists() { BGSDefaultObject_dtor(&RobotWorkBench_ModIndexPrefixLists); }

// @f4 0x142ba9910
namespace ns_atexit_RobotWorkBench_ModIndexPrefix_ModSlotOnly {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_ModIndexPrefix_ModSlotOnly;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_ModIndexPrefix_ModSlotOnly() { BGSDefaultObject_dtor(&RobotWorkBench_ModIndexPrefix_ModSlotOnly); }
}   // namespace ns_atexit_RobotWorkBench_ModIndexPrefix_ModSlotOnly

// @f4 0x142ba9920
namespace ns_atexit_RobotWorkBench_ModRaceChangeList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_ModRaceChangeList;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_ModRaceChangeList() { BGSDefaultObject_dtor(&RobotWorkBench_ModRaceChangeList); }
}   // namespace ns_atexit_RobotWorkBench_ModRaceChangeList

// @f4 0x142ba9930
namespace ns_atexit_RobotWorkBench_RaceChangeList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_RaceChangeList;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_RaceChangeList() { BGSDefaultObject_dtor(&RobotWorkBench_RaceChangeList); }
}   // namespace ns_atexit_RobotWorkBench_RaceChangeList

// @f4 0x142ba9940
namespace ns_atexit_RobotWorkBench_SlotSubLists {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_SlotSubLists;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_SlotSubLists() { BGSDefaultObject_dtor(&RobotWorkBench_SlotSubLists); }
}   // namespace ns_atexit_RobotWorkBench_SlotSubLists

// @f4 0x142ba9950
namespace ns_atexit_RobotWorkBench_TopSlotList {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_TopSlotList;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_TopSlotList() { BGSDefaultObject_dtor(&RobotWorkBench_TopSlotList); }
}   // namespace ns_atexit_RobotWorkBench_TopSlotList

// @f4 0x142ba9960
namespace ns_atexit_RobotWorkBench_TorsoKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotWorkBench_TorsoKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotWorkBench_TorsoKeyword() { BGSDefaultObject_dtor(&RobotWorkBench_TorsoKeyword); }
}   // namespace ns_atexit_RobotWorkBench_TorsoKeyword

// @f4 0x142ba9970
namespace ns_atexit_ShowWornItemsKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ShowWornItemsKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ShowWornItemsKeyword_DO() { BGSDefaultObject_dtor(&ShowWornItemsKeyword_DO); }
}   // namespace ns_atexit_ShowWornItemsKeyword_DO

// @f4 0x142ba9980
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StealthBoyObject;
void BGSDefaultObject_dtor(void *object);

void atexit_StealthBoyObject() { BGSDefaultObject_dtor(&StealthBoyObject); }

// @f4 0x142ba9990
namespace ns_atexit_StimpakObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StimpakObject;
void BGSDefaultObject_dtor(void *object);

void atexit_StimpakObject() { BGSDefaultObject_dtor(&StimpakObject); }
}   // namespace ns_atexit_StimpakObject

// @f4 0x142ba99a0
namespace ns_atexit_SuperStimpakObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SuperStimpakObject;
void BGSDefaultObject_dtor(void *object);

void atexit_SuperStimpakObject() { BGSDefaultObject_dtor(&SuperStimpakObject); }
}   // namespace ns_atexit_SuperStimpakObject

// @f4 0x142ba99b0
namespace ns_atexit_UltraLegendaryObject_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UltraLegendaryObject_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_UltraLegendaryObject_DO() { BGSDefaultObject_dtor(&UltraLegendaryObject_DO); }
}   // namespace ns_atexit_UltraLegendaryObject_DO

// @f4 0x142ba99c0
namespace ns_atexit_UnarmedPlayerWeapon_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UnarmedPlayerWeapon_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_UnarmedPlayerWeapon_DO() { BGSDefaultObject_dtor(&UnarmedPlayerWeapon_DO); }
}   // namespace ns_atexit_UnarmedPlayerWeapon_DO

// @f4 0x142ba99d0
namespace ns_atexit_UnscrappableObject_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UnscrappableObject_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_UnscrappableObject_DO() { BGSDefaultObject_dtor(&UnscrappableObject_DO); }
}   // namespace ns_atexit_UnscrappableObject_DO

// @f4 0x142ba99e0
namespace ns_atexit_VATSApplyCriticalImageSpaceModifier {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSApplyCriticalImageSpaceModifier;
void BGSDefaultObject_dtor(void *object);

void atexit_VATSApplyCriticalImageSpaceModifier() { BGSDefaultObject_dtor(&VATSApplyCriticalImageSpaceModifier); }
}   // namespace ns_atexit_VATSApplyCriticalImageSpaceModifier

// @f4 0x142ba99f0
namespace ns_atexit_VATSCriticalButtonImageSpaceModifier {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSCriticalButtonImageSpaceModifier;
void BGSDefaultObject_dtor(void *object);

void atexit_VATSCriticalButtonImageSpaceModifier() { BGSDefaultObject_dtor(&VATSCriticalButtonImageSpaceModifier); }
}   // namespace ns_atexit_VATSCriticalButtonImageSpaceModifier

// @f4 0x142ba9a00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSGlassOccludeMaterial;
void BGSDefaultObject_dtor(void *object);

void atexit_VATSGlassOccludeMaterial() { BGSDefaultObject_dtor(&VATSGlassOccludeMaterial); }

// @f4 0x142ba9a10
namespace ns_atexit_VATSLongBurstKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSLongBurstKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_VATSLongBurstKeyword() { BGSDefaultObject_dtor(&VATSLongBurstKeyword); }
}   // namespace ns_atexit_VATSLongBurstKeyword

// @f4 0x142ba9a20
namespace ns_atexit_VATSMenuImageSpaceModifier {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSMenuImageSpaceModifier;
void BGSDefaultObject_dtor(void *object);

void atexit_VATSMenuImageSpaceModifier() { BGSDefaultObject_dtor(&VATSMenuImageSpaceModifier); }
}   // namespace ns_atexit_VATSMenuImageSpaceModifier

// @f4 0x142ba9a30
namespace ns_atexit_VATSMysteriousStranger {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSMysteriousStranger;
void BGSDefaultObject_dtor(void *object);

void atexit_VATSMysteriousStranger() { BGSDefaultObject_dtor(&VATSMysteriousStranger); }
}   // namespace ns_atexit_VATSMysteriousStranger

// @f4 0x142ba9a40
namespace ns_atexit_VATSMysteriousStrangerPerk {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSMysteriousStrangerPerk;
void BGSDefaultObject_dtor(void *object);

void atexit_VATSMysteriousStrangerPerk() { BGSDefaultObject_dtor(&VATSMysteriousStrangerPerk); }
}   // namespace ns_atexit_VATSMysteriousStrangerPerk

// @f4 0x142ba9a50
namespace ns_atexit_VATSMysteriousStrangerSoundCategorySnapshot {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSMysteriousStrangerSoundCategorySnapshot;
void BGSDefaultObject_dtor(void *object);

void atexit_VATSMysteriousStrangerSoundCategorySnapshot() { BGSDefaultObject_dtor(&VATSMysteriousStrangerSoundCategorySnapshot); }
}   // namespace ns_atexit_VATSMysteriousStrangerSoundCategorySnapshot

// @f4 0x142ba9a60
namespace ns_atexit_VATSRestrictedTarget_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSRestrictedTarget_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_VATSRestrictedTarget_DO() { BGSDefaultObject_dtor(&VATSRestrictedTarget_DO); }
}   // namespace ns_atexit_VATSRestrictedTarget_DO

// @f4 0x142ba9a70
namespace ns_atexit_VATSWeakSpotPerk {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSWeakSpotPerk;
void BGSDefaultObject_dtor(void *object);

void atexit_VATSWeakSpotPerk() { BGSDefaultObject_dtor(&VATSWeakSpotPerk); }
}   // namespace ns_atexit_VATSWeakSpotPerk

// @f4 0x142ba9a80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VaultSuit_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_VaultSuit_DO() { BGSDefaultObject_dtor(&VaultSuit_DO); }

// @f4 0x142ba9a90
namespace ns_atexit_WorkbenchScrappableKeyword {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkbenchScrappableKeyword;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkbenchScrappableKeyword() { BGSDefaultObject_dtor(&WorkbenchScrappableKeyword); }
}   // namespace ns_atexit_WorkbenchScrappableKeyword

// @f4 0x142ba9aa0
namespace ns_atexit_WorkshopBonusHappiness_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopBonusHappiness_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopBonusHappiness_DO() { BGSDefaultObject_dtor(&WorkshopBonusHappiness_DO); }
}   // namespace ns_atexit_WorkshopBonusHappiness_DO

// @f4 0x142ba9ab0
namespace ns_atexit_WorkshopHappiness_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopHappiness_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopHappiness_DO() { BGSDefaultObject_dtor(&WorkshopHappiness_DO); }
}   // namespace ns_atexit_WorkshopHappiness_DO

// @f4 0x142ba9ac0
namespace ns_atexit_WorkshopLocRefType_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopLocRefType_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopLocRefType_DO() { BGSDefaultObject_dtor(&WorkshopLocRefType_DO); }
}   // namespace ns_atexit_WorkshopLocRefType_DO

// @f4 0x142ba9ad0
namespace ns_atexit_WorkshopPopulationNoBed_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopPopulationNoBed_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopPopulationNoBed_DO() { BGSDefaultObject_dtor(&WorkshopPopulationNoBed_DO); }
}   // namespace ns_atexit_WorkshopPopulationNoBed_DO

// @f4 0x142ba9ae0
namespace ns_atexit_WorkshopPopulation_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopPopulation_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopPopulation_DO() { BGSDefaultObject_dtor(&WorkshopPopulation_DO); }
}   // namespace ns_atexit_WorkshopPopulation_DO

// @f4 0x142ba9af0
namespace ns_atexit_WorkshopRatingHappinessTarget_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopRatingHappinessTarget_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopRatingHappinessTarget_DO() { BGSDefaultObject_dtor(&WorkshopRatingHappinessTarget_DO); }
}   // namespace ns_atexit_WorkshopRatingHappinessTarget_DO

// @f4 0x142ba9b00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopRatingMissingFood_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopRatingMissingFood_DO() { BGSDefaultObject_dtor(&WorkshopRatingMissingFood_DO); }

// @f4 0x142ba9b10
namespace ns_atexit_WorkshopRatingMissingWater_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkshopRatingMissingWater_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkshopRatingMissingWater_DO() { BGSDefaultObject_dtor(&WorkshopRatingMissingWater_DO); }
}   // namespace ns_atexit_WorkshopRatingMissingWater_DO

// @f4 0x142ba9b20
namespace ns_atexit_ZetaInvaders_HolotapeGame_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ZetaInvaders_HolotapeGame_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ZetaInvaders_HolotapeGame_DO() { BGSDefaultObject_dtor(&ZetaInvaders_HolotapeGame_DO); }
}   // namespace ns_atexit_ZetaInvaders_HolotapeGame_DO
