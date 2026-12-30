// Functions of bspathfinding/BSPathingSearchParameters in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Setting.h"
#include "shared/BSPathingSearchParameters.h"

// @f4 0x142562420  bspathfinding/BSPathingSearchParameters.cpp:39
// The two floats and the word below come from shared game data; the trailing
// word is a fixed discriminator value of eight.
extern float fDefaultPreferredFactorC_uValue_str;
extern float fDefaultTangentSmoothingFactorC_uValue_str;
extern uint16_t iDefaultRetryCountC_uValue_str;

struct InitRecord {
    float first;
    float second;
    uint16_t tag;
    uint16_t discriminator;
};

InitRecord* BSPathingSearchParameters_ctor(InitRecord* record) {
    record->first = fDefaultPreferredFactorC_uValue_str;
    record->second = fDefaultTangentSmoothingFactorC_uValue_str;
    record->tag = iDefaultRetryCountC_uValue_str;
    record->discriminator = 8;
    return record;
}

// @f4 0x142562460  bspathfinding/BSPathingSearchParameters.cpp:45

extern "C" void BSPathingSearchParameters_Write(const BSPathingSearchParameters* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn8)(void*, float);
    reinterpret_cast<Fn8>(vtable[1])(obj, self->fPreferredCostFactor);
    vtable = *reinterpret_cast<void***>(obj);
    reinterpret_cast<Fn8>(vtable[1])(obj, self->fTangentSmoothingFactor);
    vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn30)(void*, uint16_t);
    reinterpret_cast<Fn30>(vtable[6])(obj, self->uiRetryCount);
    vtable = *reinterpret_cast<void***>(obj);
    reinterpret_cast<Fn30>(vtable[6])(obj, self->uiFlags);
}

// @f4 0x1425624c0  bspathfinding/BSPathingSearchParameters.cpp:56
namespace ns_BSPathingSearchParameters_Read {
struct BSPathingSearchParameters {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
};

extern "C" void BSPathingSearchParameters_Read(BSPathingSearchParameters* self, void* arStream)
{
    void** vtable = *reinterpret_cast<void***>(arStream);
    typedef void (*Fn8)(void*, void*);
    typedef void (*Fn30)(void*, void*);
    reinterpret_cast<Fn8>(vtable[1])(arStream, self);
    vtable = *reinterpret_cast<void***>(arStream);
    reinterpret_cast<Fn8>(vtable[1])(arStream, &self->unk04);
    vtable = *reinterpret_cast<void***>(arStream);
    reinterpret_cast<Fn30>(vtable[6])(arStream, &self->unk08);
    vtable = *reinterpret_cast<void***>(arStream);
    reinterpret_cast<Fn30>(vtable[6])(arStream, &self->unk0a);
}
}   // namespace ns_BSPathingSearchParameters_Read

// @f4 0x142b404f0  bspathfinding/BSPathingSearchParameters.cpp:23
namespace ns_init_iDefaultRetryCountC {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iDefaultRetryCountC;   // INISetting "iDefaultRetryCount:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iDefaultRetryCountC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iDefaultRetryCount:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iDefaultRetryCount:Pathfinding" (the key of the setting at iDefaultRetryCountC)
void InitINISetting_iDefaultRetryCount_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iDefaultRetryCountC);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iDefaultRetryCountC);
}
}   // namespace ns_init_iDefaultRetryCountC

// @f4 0x142c04000


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fDefaultPreferredFactorC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDefaultPreferredFactor:Pathfinding" (the key of the setting at fDefaultPreferredFactorC)
void DestroyINISetting_fDefaultPreferredFactor_Pathfinding()
{
	fDefaultPreferredFactorC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fDefaultPreferredFactorC));
	Setting_dtor(&fDefaultPreferredFactorC);
}

// @f4 0x142c04080
namespace ns_atexit_iDefaultRetryCountC {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* iDefaultRetryCountC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iDefaultRetryCount:Pathfinding" (the key of the setting at iDefaultRetryCountC)
void DestroyINISetting_iDefaultRetryCount_Pathfinding()
{
	iDefaultRetryCountC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iDefaultRetryCountC));
	Setting_dtor(&iDefaultRetryCountC);
}
}   // namespace ns_atexit_iDefaultRetryCountC
