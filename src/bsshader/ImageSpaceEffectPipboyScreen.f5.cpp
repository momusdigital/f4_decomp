// Functions of bsshader/ImageSpaceEffectPipboyScreen in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4eb80  bsshader/ImageSpaceEffectPipboyScreen.cpp:22
// src: PC_PDB_2019 0x142b4eb80: fPAEffectColorG. One definition, two functions: its dynamic initializer 0x142b4eb80 and its atexit
// destructor 0x142c0b360.
SettingT<INISettingCollection> fPAEffectColorG("fPAEffectColorG:Pipboy", 0.82f);

// @f4 0x142b4ebf0  bsshader/ImageSpaceEffectPipboyScreen.cpp:21
extern __declspec(thread) uint32_t etMemContextS; // per-thread memory context id

class StaticObjectRegistry
{
public:
    virtual ~StaticObjectRegistry();
    virtual void Register(void* object);
};

extern StaticObjectRegistry* SettingT_INISettingCollection_pCollection;
extern char fPAEffectColorR[];

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fPAEffectColorR_Pipboy();
int atexit_atonexit(void (*function)());

// Static initializer: registers this INI setting under memory context 0x63, then schedules its exit-time cleanup.
// src: STRING "fPAEffectColorR:Pipboy" (the setting's key, at setting+0x10); collection INISettingCollection
void InitINISetting_fPAEffectColorR_Pipboy()
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(fPAEffectColorR);
    etMemContextS = savedContext;
    atexit_atonexit(DestroyINISetting_fPAEffectColorR_Pipboy);
}

// @f4 0x142b4ec60  bsshader/ImageSpaceEffectPipboyScreen.cpp:20
// src: PC_PDB_2019 0x142b4ec60: fPipboyEffectColorB. One definition, two functions: its dynamic initializer 0x142b4ec60 and its atexit
// destructor 0x142c0b3e0.
SettingT<INIPrefSettingCollection> fPipboyEffectColorB("fPipboyEffectColorB:Pipboy", 0.09f);

// @f4 0x142b4ecd0  bsshader/ImageSpaceEffectPipboyScreen.cpp:19
// src: PC_PDB_2019 0x142b4ecd0: fPipboyEffectColorG. One definition, two functions: its dynamic initializer 0x142b4ecd0 and its atexit
// destructor 0x142c0b420.
SettingT<INIPrefSettingCollection> fPipboyEffectColorG("fPipboyEffectColorG:Pipboy", 1.0f);

// @f4 0x142b4ed40  bsshader/ImageSpaceEffectPipboyScreen.cpp:18
// src: PC_PDB_2019 0x142b4ed40: fPipboyEffectColorR. One definition, two functions: its dynamic initializer 0x142b4ed40 and its atexit
// destructor 0x142c0b460.
SettingT<INIPrefSettingCollection> fPipboyEffectColorR("fPipboyEffectColorR:Pipboy", 0.08f);
