// Functions of shared/tesforms/character/TESRace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdlib.h>
#include <emmintrin.h>
#include <string.h>
#include "BSTArray.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "Setting.h"

// @f4 0x1429d7ab0  shared/tesforms/character/TESRace.cpp:96
namespace ns_init_ActorTypeHuman_DO {
extern unsigned char ActorTypeHuman_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActorTypeHuman_DO();

void init_ActorTypeHuman_DO()
{
    BGSDefaultObject_ctor(ActorTypeHuman_DO, "ActorTypeHuman_DO", 4, "Keyword - Human");
    atexit_atonexit(atexit_ActorTypeHuman_DO);
}
}   // namespace ns_init_ActorTypeHuman_DO

// @f4 0x1429d7af0  shared/tesforms/character/TESRace.cpp:97
namespace ns_init_ActorTypeSynth_DO {
extern unsigned char ActorTypeSynth_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActorTypeSynth_DO();

void init_ActorTypeSynth_DO()
{
    BGSDefaultObject_ctor(ActorTypeSynth_DO, "ActorTypeSynth_DO", 4, "Keyword - Synth");
    atexit_atonexit(atexit_ActorTypeSynth_DO);
}
}   // namespace ns_init_ActorTypeSynth_DO

// @f4 0x1429d7b30  shared/tesforms/character/TESRace.cpp:98
namespace ns_init_ActorTypeTurret_DO {
extern unsigned char ActorTypeTurret_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActorTypeTurret_DO();

void init_ActorTypeTurret_DO()
{
    BGSDefaultObject_ctor(ActorTypeTurret_DO, "ActorTypeTurret_DO", 4, "Keyword - Turret");
    atexit_atonexit(atexit_ActorTypeTurret_DO);
}
}   // namespace ns_init_ActorTypeTurret_DO

// @f4 0x1429d7b70  shared/tesforms/character/TESRace.cpp:147
namespace ns_init_ChargenOptionSortedList_DO {
extern unsigned char ChargenOptionSortedList_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ChargenOptionSortedList_DO();

void init_ChargenOptionSortedList_DO()
{
    BGSDefaultObject_ctor(ChargenOptionSortedList_DO, "ChargenOptionSortedList", 0x5e, "A sorted list of every option available in chargen");
    atexit_atonexit(atexit_ChargenOptionSortedList_DO);
}
}   // namespace ns_init_ChargenOptionSortedList_DO

// @f4 0x1429d7bb0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESRace {
extern float DEG_1_TESRace;
extern float real_41700000;
extern float DEG_15_TESRace;

void init_DEG_15_TESRace()
{
	DEG_15_TESRace = real_41700000 * DEG_1_TESRace;
}
}   // namespace ns_init_DEG_15_TESRace

// @f4 0x1429d7bd0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESRace {
extern float DEG_TO_RAD_TESRace;
extern float DEG_1_TESRace;

void init_DEG_1_TESRace()
{
    DEG_1_TESRace = DEG_TO_RAD_TESRace;
}
}   // namespace ns_init_DEG_1_TESRace

// @f4 0x1429d7bf0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESRace[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESRace()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESRace, 0);
}

// @f4 0x1429d7c00  shared/tesforms/character/TESRace.cpp:101


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bValidateStanceData;   // INISetting "bValidateStanceData:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bValidateStanceData();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bValidateStanceData:Animation": registers it with the INISettingCollection.
// src: STRING "bValidateStanceData:Animation" (the key of the setting at bValidateStanceData)
void InitINISetting_bValidateStanceData_Animation()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bValidateStanceData);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bValidateStanceData);
}

// @f4 0x1429d7c60  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESRace {
extern float fHk2BSScaleSC_TESRace;
extern float fBS2HkScaleSC_TESRace;

float init_bhkConvert_fBS2HkScaleSC_TESRace()
{
    fBS2HkScaleSC_TESRace = 1.0f / fHk2BSScaleSC_TESRace;
    return 1.0f / fHk2BSScaleSC_TESRace;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESRace

// @f4 0x1429d7e40  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESRace {
extern float DEG_15_TESRace;
extern float fMaxAngleToConsiderForwardC_TESRace;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESRace()
{
    fMaxAngleToConsiderForwardC_TESRace = DEG_15_TESRace;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESRace

// @f4 0x1429d7e60  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESRace {
extern float DEG_1_TESRace;
extern float fSmallAngleS_TESRace;

void init_Movement_Constants_fSmallAngleS_TESRace()
{
    fSmallAngleS_TESRace = DEG_1_TESRace;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESRace

// @f4 0x1429d7e80  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESRace {
extern float DEG_1_TESRace;
extern float fSmallAngleSpeedS_TESRace;

void init_Movement_Constants_fSmallAngleSpeedS_TESRace()
{
    fSmallAngleSpeedS_TESRace = DEG_1_TESRace;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESRace

// @f4 0x1429d7ea0  shared/tesforms/character/TESRace.cpp:114
namespace ns_init_sRaceFactory {
extern void* sRaceFactory;
extern void* ConcreteObjectFormFactory_TESRace_17_50_5_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sRaceFactory();
int atexit_atonexit(void (*apFunc)());

void init_sRaceFactory()
{
	IFormFactory_RegisterFormFactory(0x11, &sRaceFactory);
	sRaceFactory = ConcreteObjectFormFactory_TESRace_17_50_5_vftable;
	atexit_atonexit(atexit_sRaceFactory);
}
}   // namespace ns_init_sRaceFactory

// @f4 0x1429d7ed0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESRace {
extern float fBS2HkScaleSC_TESRace;
extern float vBS2HkScaleSC_TESRace;
extern float vBS2HkScaleSC_m128_f32_1_TESRace;
extern float vBS2HkScaleSC_m128_f32_2_TESRace;

void init_bhkConvert_vBS2HkScaleSC_TESRace()
{
	vBS2HkScaleSC_TESRace = fBS2HkScaleSC_TESRace;
	vBS2HkScaleSC_m128_f32_1_TESRace = fBS2HkScaleSC_TESRace;
	vBS2HkScaleSC_m128_f32_2_TESRace = fBS2HkScaleSC_TESRace;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESRace

// @f4 0x1429d7f00  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESRace {
extern float fHk2BSScaleSC_TESRace;
extern float vHk2BSScaleSC_TESRace;
extern float vHk2BSScaleSC_m128_f32_1_TESRace;
extern float vHk2BSScaleSC_m128_f32_2_TESRace;

void init_bhkConvert_vHk2BSScaleSC_TESRace()
{
    const float coordinate = fHk2BSScaleSC_TESRace;
    vHk2BSScaleSC_TESRace = coordinate;
    vHk2BSScaleSC_m128_f32_1_TESRace = coordinate;
    vHk2BSScaleSC_m128_f32_2_TESRace = coordinate;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESRace

// @f4 0x142b6f430
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESRace_AllIdleChatterMinMaxMap_at_8;
void BSTScatterTableBase_dtor_TESRace(void *object);

void atexit_TESRace_AllIdleChatterMinMaxMap() { BSTScatterTableBase_dtor_TESRace(&TESRace_AllIdleChatterMinMaxMap_at_8); }

// @f4 0x142b6f440
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESRace()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142b6f4a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESRace()
{
}

// @f4 0x142b6f4b0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESRace()
{
}

// @f4 0x142b6f4c0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESRace()
{
}

// @f4 0x142b6f4d0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_TESRace()
{
}

// @f4 0x142b6f4e0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_TESRace()
{
}

// @f4 0x142b6f4f0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESRace()
{
}

// @f4 0x142b6f500
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TESRace_strUnknownBipedObjectName;
void BSFixedString_dtor(void *object);

void atexit_TESRace_strUnknownBipedObjectName() { BSFixedString_dtor(&TESRace_strUnknownBipedObjectName); }

// @f4 0x142b6f510
namespace ns_atexit_ActorTypeCreatureDLC03_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorTypeCreatureDLC03_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ActorTypeCreatureDLC03_DO() { BGSDefaultObject_dtor(&ActorTypeCreatureDLC03_DO); }
}   // namespace ns_atexit_ActorTypeCreatureDLC03_DO

// @f4 0x142b6f520
namespace ns_atexit_ActorTypeCreatureNukaWorld_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorTypeCreatureNukaWorld_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ActorTypeCreatureNukaWorld_DO() { BGSDefaultObject_dtor(&ActorTypeCreatureNukaWorld_DO); }
}   // namespace ns_atexit_ActorTypeCreatureNukaWorld_DO

// @f4 0x142b6f530
namespace ns_atexit_ActorTypeHuman_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorTypeHuman_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ActorTypeHuman_DO() { BGSDefaultObject_dtor(&ActorTypeHuman_DO); }
}   // namespace ns_atexit_ActorTypeHuman_DO

// @f4 0x142b6f540
namespace ns_atexit_ActorTypeSynth_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorTypeSynth_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ActorTypeSynth_DO() { BGSDefaultObject_dtor(&ActorTypeSynth_DO); }
}   // namespace ns_atexit_ActorTypeSynth_DO

// @f4 0x142b6f550
namespace ns_atexit_ActorTypeTurret_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActorTypeTurret_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ActorTypeTurret_DO() { BGSDefaultObject_dtor(&ActorTypeTurret_DO); }
}   // namespace ns_atexit_ActorTypeTurret_DO

// @f4 0x142b6f560
namespace ns_atexit_ChargenOptionSortedList_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ChargenOptionSortedList_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ChargenOptionSortedList_DO() { BGSDefaultObject_dtor(&ChargenOptionSortedList_DO); }
}   // namespace ns_atexit_ChargenOptionSortedList_DO

// @f4 0x142b6f570
namespace ns_atexit_bValidateStanceData {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bValidateStanceData:Animation".
extern SettingT<INISettingCollection> bValidateStanceData;

// Exit-time destructor of the INI setting "bValidateStanceData:Animation".  src: STRING "bValidateStanceData:Animation" (the setting's key)
void DestroyINISetting_bValidateStanceData_Animation()
{
    bValidateStanceData.~SettingT();
}
}   // namespace ns_atexit_bValidateStanceData
