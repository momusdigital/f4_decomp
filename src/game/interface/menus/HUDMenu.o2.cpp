// Functions of game/interface/menus/HUDMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142bf1f60
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cLegRLampStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cLegRLamp_fHUD_cLegRLampStr() { BSFixedString_dtor(&fHUD_cLegRLampStr); }

// @f4 0x142bf1f70
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cTorsoColorStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cTorsoColor_fHUD_cTorsoColorStr() { BSFixedString_dtor(&fHUD_cTorsoColorStr); }

// @f4 0x142bf1f80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cTorsoLampStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cTorsoLamp_fHUD_cTorsoLampStr() { BSFixedString_dtor(&fHUD_cTorsoLampStr); }

// @f4 0x142bf2190


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fUIPowerArmorGeometry_TranslateZ;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fUIPowerArmorGeometry_TranslateZ:Interface" (the key of the setting at fUIPowerArmorGeometry_TranslateZ)
void DestroyINISetting_fUIPowerArmorGeometry_TranslateZ_Interface()
{
	fUIPowerArmorGeometry_TranslateZ = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fUIPowerArmorGeometry_TranslateZ));
	Setting_dtor(&fUIPowerArmorGeometry_TranslateZ);
}

// @f4 0x142bf2290


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* iHUDColorAltWarningR;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iHUDColorAltWarningR:Interface" (the key of the setting at iHUDColorAltWarningR)
void DestroyINISetting_iHUDColorAltWarningR_Interface()
{
	iHUDColorAltWarningR = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iHUDColorAltWarningR));
	Setting_dtor(&iHUDColorAltWarningR);
}

// @f4 0x142bf22d0


extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* iHUDColorB;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iHUDColorB:Interface" (the key of the setting at iHUDColorB)
void DestroyINIPrefSetting_iHUDColorB_Interface()
{
	iHUDColorB = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iHUDColorB));
	Setting_dtor(&iHUDColorB);
}

// @f4 0x142bf2310
namespace ns_atexit_iHUDColorG {

// src: RTTI
template <class Collection>
class SettingT
{
public:
    // Only installs the vtable.
    SettingT() {}
    virtual void unk00();
};

struct LocalCollection
{
    virtual void unk00();
    virtual void unk01();
    virtual void Add(SettingT<INIPrefSettingCollection>* setting); // slot 2
};

extern SettingT<INIPrefSettingCollection> iHUDColorG;
extern LocalCollection*              SettingT_INIPrefSettingCollection_pCollection;

void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(SettingT<INIPrefSettingCollection>* setting);

// Start-up initialiser: constructs the setting and adds it to the INI preference collection.
void atexit_iHUDColorG()
{
    iHUDColorG.SettingT<INIPrefSettingCollection>::SettingT();
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&iHUDColorG);
    Setting_dtor(&iHUDColorG);
}
}   // namespace ns_atexit_iHUDColorG

// @f4 0x142bf2350


extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* iHUDColorR;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iHUDColorR:Interface" (the key of the setting at iHUDColorR)
void DestroyINIPrefSetting_iHUDColorR_Interface()
{
	iHUDColorR = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iHUDColorR));
	Setting_dtor(&iHUDColorR);
}

// @f4 0x142bf2410


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* iHUDColorWarningR;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iHUDColorWarningR:Interface" (the key of the setting at iHUDColorWarningR)
void DestroyINISetting_iHUDColorWarningR_Interface()
{
	iHUDColorWarningR = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iHUDColorWarningR));
	Setting_dtor(&iHUDColorWarningR);
}

// @f4 0x142bf2490
namespace ns_atexit_iHUDElementDisplayTimeShort {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "iHUDElementDisplayTimeShort".
extern SettingT<GameSettingCollection> iHUDElementDisplayTimeShort;

// Exit-time destructor of the game setting "iHUDElementDisplayTimeShort".  src: STRING "iHUDElementDisplayTimeShort" (the setting's key)
void DestroyGameSetting_iHUDElementDisplayTimeShort()
{
    iHUDElementDisplayTimeShort.~SettingT();
}
}   // namespace ns_atexit_iHUDElementDisplayTimeShort
