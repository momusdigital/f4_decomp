// Functions of game/interface/menus/HUDMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiObject.h"
#include <stdlib.h>
#include <type_traits>
#include "Actor.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <new>
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <memory>
#include <atomic>
#include "shared/AllocatorStub.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTValueState.h"
#include "shared/Collector.h"
#include "shared/EntryFilter.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/GlobalEventSourceHolder.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ItemBase.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerObj.h"
#include "shared/Part.h"
#include "shared/Scratch.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "BSTEventSource.h"
#include "shared/BSTValueEvent.h"
#include "BSTEventSink.h"
#include "shared/NiColor.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "shared/StringHandle.h"
#include "shared/Form.h"
#include "shared/BSTValueRequestEvent.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "fields/PowerArmorGeometry.h"
#include "types/ColorUpdateEvent.h"
#include "NiObjectNET.h"
#include "types/NiNode.h"
#include "NiPointer.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSTSingletonSDM.h"
#include "types/NiCamera.h"
#include "types/ImageSpaceModifierInstanceForm.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/HUDExplosiveIndicatorData.h"
#include "types/HUDExplosiveIndicatorDataArray.h"
#include "types/HUDComponentBase.h"
#include "types/UIMessage.h"
#include "types/HUDModeType.h"
#include "types/CurrentRadiationSourceCount.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/UI_DEPTH_PRIORITY.h"
#include "types/HUDMenu.h"

// @f4 0x141278360  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool HUDMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_HUDMenu_lambda_3917b636_operator_call

// @f4 0x1412783b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HUDMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_HUDMenu_lambda_4b841932_operator_call

// @f4 0x141278420  bsmain/Setting.h:704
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

int HUDMenu_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x141278480  bsmain/Setting.h:728
namespace ns_HUDMenu_lambda_8070c6ed_operator_call {
// HUDMenu_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool ReadSetting(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t HUDMenu_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::HUDMenu_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_HUDMenu_lambda_8070c6ed_operator_call

// @f4 0x1412784c0  game/interface/menus/HUDMenu.cpp:142
namespace ns_HUDMenuUtils_GetPlayerSetColor {
struct Float3 {
    float x;
    float y;
    float z;
};

extern uint8_t iHUDColorR_uValue_str;
extern uint8_t iHUDColorG_uValue_str;
extern uint8_t iHUDColorB_uValue_str;
extern float real_3b808081;

// HUDMenuUtils_GetPlayerSetColor: scales three byte globals into a three-float vector.
Float3 HUDMenuUtils_GetPlayerSetColor() {
    Float3 result;
    result.x = iHUDColorR_uValue_str * real_3b808081;
    result.y = iHUDColorG_uValue_str * real_3b808081;
    result.z = iHUDColorB_uValue_str * real_3b808081;
    return result;
}
}   // namespace ns_HUDMenuUtils_GetPlayerSetColor

// @f4 0x141278520  game/interface/menus/HUDMenu.cpp:133
namespace ns_HUDMenuUtils_GetPowerArmorHUDColor {
extern float fPAEffectColorR_uValue_str;
extern float fPAEffectColorG_uValue_str;
extern float fPAEffectColorB_uValue_str;

struct HUDMenuUtils
{
    static NiColor GetPowerArmorHUDColor();
};

// src: PC_PDB_2019 0x141278520
NiColor HUDMenuUtils::GetPowerArmorHUDColor()
{
    NiColor result;
    float level = 0.003921569f;
    float scale = 255.0f;
    int64_t red = (int64_t)(fPAEffectColorR_uValue_str * scale);
    int64_t green = (int64_t)(fPAEffectColorG_uValue_str * scale);
    int64_t blue = (int64_t)(fPAEffectColorB_uValue_str * scale);
    uint8_t redByte = (uint8_t)red;
    uint8_t greenByte = (uint8_t)green;
    uint8_t blueByte = (uint8_t)blue;
    result.r = (float)redByte * level;
    result.g = (float)greenByte * level;
    result.b = (float)blueByte * level;
    return result;
}
}   // namespace ns_HUDMenuUtils_GetPowerArmorHUDColor

// @f4 0x1412785b0  game/interface/menus/HUDMenu.cpp:117
namespace ns_HUDMenuUtils_GetGameplayHUDColor {
// src: PC_PDB_2019 0x1412785b0
// HUDMenuUtils::GetGameplayHUDColor

class NiColor
{
public:
    float r;
    float g;
    float b;

    NiColor(float afR = 0.0f, float afG = 0.0f, float afB = 0.0f) : r(afR), g(afG), b(afB) {}
};


namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

extern unsigned char Main_bGameDataLoaded;
extern void* pPlayer_2;
extern const float real_437f0000;
extern const float real_3b808081;
extern const float fPAEffectColorR_uValue_str;
extern const float fPAEffectColorG_uValue_str;
extern const float fPAEffectColorB_uValue_str;
extern unsigned char iHUDColorR_uValue_str;
extern unsigned char iHUDColorG_uValue_str;
extern unsigned char iHUDColorB_uValue_str;

namespace HUDMenuUtils
{
    NiColor GetGameplayHUDColor();
}

NiColor HUDMenuUtils::GetGameplayHUDColor()
{
    NiColor kColor(0.0f, 0.0f, 0.0f);

    if (Main_bGameDataLoaded)
    {
        Actor* pActor = (Actor*)pPlayer_2;
        if (pActor && PowerArmor::QActorInPowerArmor(*pActor))
        {
            float fScale = real_437f0000;
            kColor = NiColor((float)(unsigned char)(__int64)(fPAEffectColorR_uValue_str * fScale) * real_3b808081,
                             (float)(unsigned char)(__int64)(fPAEffectColorG_uValue_str * fScale) * real_3b808081,
                             (float)(unsigned char)(__int64)(fPAEffectColorB_uValue_str * fScale) * real_3b808081);
            return kColor;
        }
    }

    kColor = NiColor((float)iHUDColorR_uValue_str * real_3b808081,
                     (float)iHUDColorG_uValue_str * real_3b808081,
                     (float)iHUDColorB_uValue_str * real_3b808081);
    return kColor;
}
}   // namespace ns_HUDMenuUtils_GetGameplayHUDColor

// @f4 0x1412786d0  game/interface/menus/HUDMenu.cpp:151
namespace ns_HUDMenuUtils_GetHUDWarningColor {
struct Float3 {
    float x;
    float y;
    float z;
};

extern uint8_t iHUDColorWarningR_uValue_str;
extern uint8_t iHUDColorWarningG_uValue_str;
extern uint8_t iHUDColorWarningB_uValue_str;
extern float real_3b808081;

// HUDMenuUtils_GetHUDWarningColor: scales three byte globals into a three-float vector.
Float3 HUDMenuUtils_GetHUDWarningColor() {
    Float3 result;
    result.x = iHUDColorWarningR_uValue_str * real_3b808081;
    result.y = iHUDColorWarningG_uValue_str * real_3b808081;
    result.z = iHUDColorWarningB_uValue_str * real_3b808081;
    return result;
}
}   // namespace ns_HUDMenuUtils_GetHUDWarningColor

// @f4 0x141278730  game/interface/menus/HUDMenu.cpp:160
namespace ns_HUDMenuUtils_GetHUDAltWarningColor {
struct Float3 {
    float x;
    float y;
    float z;
};

extern uint8_t iHUDColorAltWarningR_uValue_str;
extern uint8_t iHUDColorAltWarningG_uValue_str;
extern uint8_t iHUDColorAltWarningB_uValue_str;
extern float real_3b808081;

// HUDMenuUtils_GetHUDAltWarningColor: scales three byte globals into a three-float vector.
Float3 HUDMenuUtils_GetHUDAltWarningColor() {
    Float3 result;
    result.x = iHUDColorAltWarningR_uValue_str * real_3b808081;
    result.y = iHUDColorAltWarningG_uValue_str * real_3b808081;
    result.z = iHUDColorAltWarningB_uValue_str * real_3b808081;
    return result;
}
}   // namespace ns_HUDMenuUtils_GetHUDAltWarningColor

// @f4 0x141278790  game/interface/menus/HUDMenu.cpp:169
namespace ns_HUDMenuUtils_GetPlayerSetBackgroundColor {
extern SettingT<INIPrefSettingCollection> iHUDColorR, iHUDColorG, iHUDColorB;
extern SettingT<INISettingCollection> fShadedBackgroundDimFactor;

class NiColor
{
public:
    float r, g, b;
    NiColor() {}
    NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
    NiColor& operator/=(float divisor)
    {
        const float inverse = 1.0f / divisor;
        r *= inverse;
        g *= inverse;
        b *= inverse;
        return *this;
    }
};

namespace HUDMenuUtils
{
    inline void GetPlayerColor(NiColor& color) {
        const float scale = 1.0f / 255.0f;
        color = NiColor(static_cast<unsigned char>(iHUDColorR.uValue.i) * scale,
                      static_cast<unsigned char>(iHUDColorG.uValue.i) * scale,
                      static_cast<unsigned char>(iHUDColorB.uValue.i) * scale);
    }
    // src: PC_PDB_2019 0x141278790
    NiColor GetPlayerSetBackgroundColor()
    {
        NiColor color;
        GetPlayerColor(color);
        color /= fShadedBackgroundDimFactor.uValue.f;
        return color;
    }
}
}   // namespace ns_HUDMenuUtils_GetPlayerSetBackgroundColor

// @f4 0x141278820  game/interface/menus/HUDMenu.cpp:177
namespace ns_HUDMenuUtils_GetPowerArmorBackgroundColor {

extern SettingT<INISettingCollection> fPAEffectColorR, fPAEffectColorG, fPAEffectColorB;
extern SettingT<INISettingCollection> fShadedBackgroundDimFactor;

class NiColor
{
public:
    float r, g, b;
    NiColor() {}
    NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
    NiColor& operator/=(float divisor)
    {
        const float inverse = 1.0f / divisor;
        r *= inverse;
        g *= inverse;
        b *= inverse;
        return *this;
    }
};

namespace HUDMenuUtils
{
    inline void GetPowerArmorColor(NiColor& color) {
        const float scale = 1.0f / 255.0f;
        color = NiColor(static_cast<unsigned char>(fPAEffectColorR.uValue.f * 255.0f) * scale,
                      static_cast<unsigned char>(fPAEffectColorG.uValue.f * 255.0f) * scale,
                      static_cast<unsigned char>(fPAEffectColorB.uValue.f * 255.0f) * scale);
    }
    // src: PC_PDB_2019 0x141278820
    NiColor GetPowerArmorBackgroundColor()
    {
        NiColor color;
        GetPowerArmorColor(color);
        color /= fShadedBackgroundDimFactor.uValue.f;
        return color;
    }
}
}   // namespace ns_HUDMenuUtils_GetPowerArmorBackgroundColor

// @f4 0x1412788f0  game/interface/menus/HUDMenu.cpp:185
namespace ns_HUDMenuUtils_GetGameplayHUDBackgroundColor {
// NiColor: NetImmerse 3-component RGB float color
class NiColor {
public:
    float r;
    float g;
    float b;

    NiColor() {}
    NiColor(float _r, float _g, float _b) : r(_r), g(_g), b(_b) {}

    NiColor& operator/=(float fScalar)
    {
        float fInvScalar = 1.0f / fScalar;
        r *= fInvScalar;
        g *= fInvScalar;
        b *= fInvScalar;
        return *this;
    }

    NiColor operator/(float fScalar) const
    {
        NiColor kResult;
        kResult = *this;
        kResult /= fScalar;
        return kResult;
    }
};

extern float fShadedBackgroundDimFactor_uValue_str;

namespace HUDMenuUtils {
    NiColor GetGameplayHUDColor();

    // src: PC_PDB_2019 0x1412788f0
    // Returns the gameplay HUD background color by scaling HUD color.
    NiColor GetGameplayHUDBackgroundColor()
    {
        return GetGameplayHUDColor() / fShadedBackgroundDimFactor_uValue_str;
    }
}
}   // namespace ns_HUDMenuUtils_GetGameplayHUDBackgroundColor

// @f4 0x141278d00  game/interface/menus/HUDMenu.cpp:442
namespace ns_HUDMenu_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct HUDMenu;
struct Object2;
struct PowerArmorGeometry;
struct Object4;

struct HUDMenu
{
    ~HUDMenu();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc8];
    void* me0; // +0xe0
    void* me8; // +0xe8
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x10f];
    unsigned char m200; // +0x200
    uint8_t pad201[0x17];
    int eHUDShowMenuState; // +0x218
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct PowerArmorGeometry
{
    virtual void* vf0(int);
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern Object2* BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;
extern PowerArmorGeometry* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
extern unsigned char BSTEventSink_UserEventEnabledEvent_vftable[];
extern unsigned char BSTEventSink_RequestHUDModesEvent_vftable[];
extern unsigned char HUDMenu_vftable_SWFToCodeFunctionHandler[];
extern unsigned char HUDMenu_vftable_BSInputEventUser[];
extern unsigned char HUDMenu_vftable_UserEventEnabledEvent[];
extern unsigned char HUDMenu_vftable_RequestHUDModesEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
void* SendHUDMessage_ShowHUD();
void GameMenuBase_dtor(void*);
void* BSTArray_dtor_HUDComponentBase(void*);
void* BSTEventSource_RequestHUDModesEvent_UnregisterSink(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object4*);
void* BSTArrayHeapAllocator_dtor(Object4*);
void* BSInputEnableManager_UnregisterForUserEventEnabled(void*, void*);
void* BSFixedString_dtor(void*);

// src: PC_PDB_2019 0x141278d00
HUDMenu::~HUDMenu()
{
    this->m0 = HUDMenu_vftable_SWFToCodeFunctionHandler;
    this->m10 = HUDMenu_vftable_BSInputEventUser;
    this->me0 = HUDMenu_vftable_UserEventEnabledEvent;
    this->me8 = HUDMenu_vftable_RequestHUDModesEvent;
    if (BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent != 0)
    {
        BSTEventSource_RequestHUDModesEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent->m10, &this->me8);
    }
    if (BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry != 0)
    {
        BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->vf0(0);
        BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry = 0;
    }
    BSInputEnableManager_UnregisterForUserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, &this->me0);
    if (this->eHUDShowMenuState == ::HUDMenu::SMS_RESHOW_ON_DESTRUCTOR)
    {
        SendHUDMessage_ShowHUD();
    }
    Object4* sub = (Object4*)&this->m200;
    void* value13 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value11 = sub->m0;
        if (sub->m10 != 0)
        {
            int value6 = sub->m10;
            void* value7 = sub->m0;
            void* cur = value7;
            unsigned __int64 cur2 = (unsigned int)value6;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value11 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value13 = value11;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    BSTArray_dtor_HUDComponentBase(&this->mf0);
    this->me8 = BSTEventSink_RequestHUDModesEvent_vftable;
    this->me0 = BSTEventSink_UserEventEnabledEvent_vftable;
    GameMenuBase_dtor(this);
}
}   // namespace ns_HUDMenu_dtor

// @f4 0x141279010  game/interface/menus/HUDMenu.cpp:677
namespace ns_HUDMenu_UpdateHUD {
struct Manager;
extern Manager* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
void PowerArmorGeometry_UpdatePowerArmorHUD(Manager*);

struct Listener;
struct ListenerMethods {
    void* precedingMethods[4];
    void (*Notify)(Listener*);
};
struct Listener {
    const ListenerMethods* methods;
};

struct ListenerArray {
    uint32_t capacityFlags;
    union {
        Listener* inlineEntries[32];
        Listener** heapEntries;
    } storage;
    uint32_t count;


};
struct HUDMenu {
    unsigned char groupState[0xf0];
    ListenerArray listeners;
    void HUDMenu_UpdateHUD();
};

void HUDMenu::HUDMenu_UpdateHUD()
{
    PowerArmorGeometry_UpdatePowerArmorHUD(BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry);
    const uint32_t count = listeners.count;
    Listener** current;
    if (!count)
        current = 0;
    else if (listeners.capacityFlags & 0x80000000u)
        current = listeners.storage.inlineEntries;
    else
        current = listeners.storage.heapEntries;

    Listener** end = 0;
    if (count) {
        Listener** entries;
        if (listeners.capacityFlags & 0x80000000u)
            entries = listeners.storage.inlineEntries;
        else
            entries = listeners.storage.heapEntries;
        end = entries + count;
    }
    for (; current != end; ++current) {
        Listener* listener = *current;
        listener->methods->Notify(listener);
    }
}
}   // namespace ns_HUDMenu_UpdateHUD

// @f4 0x1412790b0  game/interface/menus/HUDMenu.cpp:655
namespace ns_HUDMenu_OnHUDMessage {
extern void* HUDCRC32_HDT_SET_MODE;
extern void* HUDCRC32_HDT_UPDATE_HUD_OPACITY;
extern void* BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent;
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_ColorUpdateEvent;
extern float fHUDOpacity_uValue_str;

struct HUDDataBase {
    uint8_t pad00[0x18];
    void* MessageType;
    uint8_t pad20[0x10];
    BSFixedString FixedStringData;
};

struct HUDData {
    HUDDataBase base;
};

struct HUDModeType {
    void* Name;
};


struct ColorUpdateEventSource {
    uint8_t pad00[0x10];
};

class HUDMenu;

extern void HUDMenu_OnHUDMessage_SetMode(HUDMenu* thisPtr, const HUDData& arHUDData);
extern const HUDModeType& HUDMode_QPowerArmor();
extern ColorUpdateEventSource* BSTGlobalEvent_EventSource_ColorUpdateEvent_ctor(void* a1, void* a2);
extern void BSTEventSource_ColorUpdateEvent_Notify(ColorUpdateEventSource* source, const ColorUpdateEvent& event);
extern void* Interface3D_Renderer_GetByName(const BSFixedString& name);

class HUDMenu {
public:
    bool OnHUDMessage(const HUDData& arHUDData);
};

// src: PC_PDB_2019 0x1412790b0
bool HUDMenu::OnHUDMessage(const HUDData& arHUDData)
{
    void* messageType = arHUDData.base.MessageType;

    if (messageType == HUDCRC32_HDT_SET_MODE) {
        HUDMenu_OnHUDMessage_SetMode(this, arHUDData);
        const HUDModeType& mode = HUDMode_QPowerArmor();
        if (*(void**)&arHUDData.base.FixedStringData == mode.Name) {
            ColorUpdateEvent event = {};
            ColorUpdateEventSource* source = (ColorUpdateEventSource*)BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent;
            if (!source) {
                source = BSTGlobalEvent_EventSource_ColorUpdateEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_ColorUpdateEvent, (uint8_t*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
                BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent = source;
            }
            BSTEventSource_ColorUpdateEvent_Notify((ColorUpdateEventSource*)((uint8_t*)source + 0x10), event);
        }
        return true;
    }

    if (messageType == HUDCRC32_HDT_UPDATE_HUD_OPACITY) {
        void* renderer = Interface3D_Renderer_GetByName(*(const BSFixedString*)(this + 0x48));
        if (renderer)
            *(float*)((uint8_t*)renderer + 0x48) = fHUDOpacity_uValue_str;
        return true;
    }

    return false;
}
}   // namespace ns_HUDMenu_OnHUDMessage

// @f4 0x141279230  game/interface/menus/HUDMenu.cpp:894
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t HUDMenu_ProcessEvent_RequestHUDModesEvent(char* self, char* arEvent)
{
    char* v1 = *reinterpret_cast<char**>(arEvent);
    char* v2 = *reinterpret_cast<char**>((v1 + 0xE8));
    char* v3 = *reinterpret_cast<char**>(v2);
    (*reinterpret_cast<void (***)(char*, char*, char*)>(v2))[5](v2, (self + 0x118), self);
    return 0;
}

// @f4 0x1412792f0  game/interface/menus/HUDMenu.cpp:458
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void HUDMenu_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "GetButtonFromUserEvent", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "PlaySound", 1);
}

// @f4 0x1412796d0  game/interface/menus/HUDMenu.cpp:1008
namespace ns_HUDMenu_UpdateHUDOpacity {
char* Interface3D_Renderer_GetByName(char*);
extern float fHUDOpacity_uValue_str;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void HUDMenu_UpdateHUDOpacity(char* self)
{
    char* result1 = Interface3D_Renderer_GetByName((self + 0x48));
    if (result1 != 0) {
        float value2 = fHUDOpacity_uValue_str;
        *reinterpret_cast<float*>((result1 + 0x48)) = value2;
    }
}
}   // namespace ns_HUDMenu_UpdateHUDOpacity

// @f4 0x141279700  game/interface/menus/HUDMenu.cpp:939
namespace ns_HUDMenu_CheckHudMode {
struct Listener;

struct ListenerArrayStorage
{
    Listener** entries;
    uint32_t capacity;
};

struct ListenerArray
{
    ListenerArrayStorage storage;
    uint32_t size;
};

struct HUDMenu
{
    bool HUDMenu_CheckHudMode(Listener* const& listener) const;

    const ListenerArray& Listeners() const
    {
        return *reinterpret_cast<const ListenerArray*>(
            this + 0x200);
    }
};

bool HUDMenu::HUDMenu_CheckHudMode(Listener* const& arMode) const
{
    const uint32_t count = Listeners().size;
    uint32_t match = UINT32_MAX;
    uint32_t index = 0;
    if (count != 0)
    {
        size_t byteOffset = 0;
        do
        {
            if (match != UINT32_MAX)
                break;
            const unsigned char* entries = reinterpret_cast<const unsigned char*>(Listeners().storage.entries);
            if (*reinterpret_cast<Listener* const*>(entries + byteOffset) == arMode)
                match = index;
            byteOffset += sizeof(Listener*);
        } while (++index < count);
    }
    return match != UINT32_MAX;
}
}   // namespace ns_HUDMenu_CheckHudMode

// @f4 0x141279770  game/interface/menus/HUDMenu.cpp:903
namespace ns_HUDMenu_OnHUDModeChanged {
struct HUDComponentBase
{
    virtual void unk00();
    virtual void AppendShaderFXInfos();
    virtual void ProcessHUDMessage();
    virtual void Reinitialize();
    virtual void UpdateDisplayObject();
    virtual void UpdateHUDMode(void* context);
};

struct SmallArray
{
    uint32_t capacityAndStorage;
    uint32_t unk04;
    union
    {
        HUDComponentBase** heapEntries;
        HUDComponentBase* inlineStorage[32];
    };
    uint32_t count;

    HUDComponentBase** begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return inlineStorage;
        return heapEntries;
    }

    HUDComponentBase** end()
    {
        if (!count)
            return 0;
        HUDComponentBase** entries;
        if (capacityAndStorage & 0x80000000)
            entries = inlineStorage;
        else
            entries = heapEntries;
        return entries + count;
    }
};

struct Buffer
{
    uint64_t unk00;
    uint64_t unk08;
};

struct HUDMenu
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pFilterHolder;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    SmallArray HUDObjectsA;
    Buffer HUDModesA;
    void OnHUDModeChanged();
};

extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent;
extern "C" uint8_t* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;

extern "C" void HUDModes_OnHUDModesChanged(void* allocator, void* buffer);
extern "C" void* BSTGlobalEvent_EventSource_HUDModeEvent_ctor(void* type, void* context);
extern "C" void BSTEventSource_HUDModeEvent_Notify(void* sink, void** local);
extern "C" void* BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(void* type, void* context);
extern "C" void BSTEventSource_PickRefStateChangedEvent_Notify(void* sink, uint16_t* flags);

// src: PC_PDB_2019 0x141279770
void HUDMenu::OnHUDModeChanged()
{
    Buffer* buffer = &HUDModesA;
    HUDModes_OnHUDModesChanged(BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry + 0x140, buffer);

    HUDComponentBase** it = HUDObjectsA.begin();
    HUDComponentBase** end = HUDObjectsA.end();
    for (; it != end; ++it)
        (*it)->UpdateHUDMode(buffer);

    {
        uint8_t* sink = BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
        void* local = buffer;
        if (!sink) {
            sink = (uint8_t *)(BSTGlobalEvent_EventSource_HUDModeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10));
            BSTSingletonSDMBase_pinstanceS_HUDModeEvent = sink;
        }
        BSTEventSource_HUDModeEvent_Notify(sink + 0x10, &local);
    }

    {
        uint8_t* sink = BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
        struct PickRefStateChangedEvent { char type[2]; };
        PickRefStateChangedEvent flags;
        flags.type[0] = 1;
        flags.type[1] = 1;
        if (!sink) {
            sink = (uint8_t *)(BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10));
            BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = sink;
        }
        BSTEventSource_PickRefStateChangedEvent_Notify(sink + 0x10, (uint16_t*)&flags);
    }
}
}   // namespace ns_HUDMenu_OnHUDModeChanged

// @f4 0x1412798b0  game/interface/menus/HUDMenu.cpp:920
namespace ns_HUDMenu_SetHUDColor {

// src: PDB 1.10.155
class HUDComponentBase {
public:
    virtual void vfunc00();
    virtual void AppendShaderFXInfos();
    virtual void ProcessHUDMessage();
    virtual void Reinitialize();
    virtual void UpdateDisplayObject();
    virtual void UpdateHUDMode();
    virtual void updateColor();
};

struct ComponentPtr {
    HUDComponentBase* ptr;
    HUDComponentBase* operator->() const { return this->ptr; }
};

struct ColorEventSource {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t eventSource;
};

template <class T, uint32_t N>
struct BSTSmallArrayStorage {
    uint32_t capacity;
    uint32_t pad;
    union {
        T* heap;
        T local[N];
    } buffer;
};

template <class T, uint32_t N>
struct BSTSmallArray : BSTSmallArrayStorage<T, N>, BSTArrayBase {
    T* getData() {
        return (this->capacity & 0x80000000u) ? this->buffer.local : this->buffer.heap;
    }
    static T* first(BSTSmallArray* array, uint32_t count) {
        return count == 0 ? nullptr : array->getData();
    }
    static T* last(BSTSmallArray* array, uint64_t count, T* empty) {
        return (uint32_t)count == 0 ? empty : array->getData() + count;
    }
};

struct GameMenuBase {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie_pObject;
    uint64_t CustomRendererName_pData;
    uint64_t MenuName_pData;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t ShaderFXObjectsA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pFilterHolder__Myptr;
    uint64_t pButtonHintBar_mc__Myptr;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkD8;
};

struct UserEventEnabledEventSink {
    uint64_t vtable;
};

struct RequestHUDModesEventSink {
    uint64_t vtable;
};

// src: PDB 1.10.155
class HUDMenu : public GameMenuBase, public UserEventEnabledEventSink, public RequestHUDModesEventSink {
public:
    BSTSmallArray<ComponentPtr, 32> HUDObjectsA;

    void SetHUDColor();
};

extern "C" {
extern ColorEventSource* BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_ColorUpdateEvent[];
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
ColorEventSource* BSTGlobalEvent_EventSource_ColorUpdateEvent_ctor(void* storage, void* killer);
void BSTEventSource_ColorUpdateEvent_Notify(void* source, const ColorUpdateEvent* event);
}

// src: PC_PDB_2019 0x1412798b0
void HUDMenu::SetHUDColor()
{
    ComponentPtr* end;
    ComponentPtr* begin;
    HUDMenu* menu = this;
    ColorUpdateEvent event = {};
    ColorEventSource* source = BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent;
    if (source == nullptr) {
        source = BSTGlobalEvent_EventSource_ColorUpdateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_ColorUpdateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_ColorUpdateEvent = source;
    }
    BSTEventSource_ColorUpdateEvent_Notify(&source->eventSource, &event);

    uint32_t count = menu->HUDObjectsA.size;
    begin = BSTSmallArray<ComponentPtr, 32>::first(&menu->HUDObjectsA, count);
    end = nullptr;
    end = BSTSmallArray<ComponentPtr, 32>::last(&menu->HUDObjectsA, (uint64_t)count, end);
    for (; begin != end; ++begin) {
        (*begin)->updateColor();
    }
}
}   // namespace ns_HUDMenu_SetHUDColor

// @f4 0x141279980  game/interface/menus/HUDMenu.cpp:880
struct Arg1;

struct Arg1
{
	unsigned int u0;
	unsigned char u4;
	char pad05[0x3];
	unsigned int u8;
};

unsigned __int64 HUDMode_QMovementDisabled();
void SendHUDMessage_PushHudMode(unsigned __int64);
void SendHUDMessage_PopHudMode(unsigned __int64);

unsigned int HUDMenu_ProcessEvent_UserEventEnabledEvent(void*, Arg1* apArg1)
{
	if (apArg1->u8 != 2)
	{
	if (!(apArg1->u0 & 1))
	{
	if ((apArg1->u4 & 1))
	{
	unsigned __int64 movementDisabled = HUDMode_QMovementDisabled();
	SendHUDMessage_PushHudMode(movementDisabled);
	return 0;
	}
	}
	if ((apArg1->u0 & 1))
	{
	unsigned __int64 movementDisabled2 = HUDMode_QMovementDisabled();
	SendHUDMessage_PopHudMode(movementDisabled2);
	}
	}
	return 0;
}

// @f4 0x141279c60  game/interface/menus/HUDMenu.cpp:1152
namespace ns_PowerArmorHUDMenu_dtor {
void BSTEventSource_HUDModeEvent_UnregisterSink(char*, char*);
void GameMenuBase_dtor(char*);
extern char BSTEventSink_HUDModeEvent_vftable[];
extern char PowerArmorHUDMenu_vftable_SWFToCodeFunctionHandler[];
extern char PowerArmorHUDMenu_vftable_BSInputEventUser[];
extern char PowerArmorHUDMenu_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PowerArmorHUDMenu_dtor(char* self)
{
    *reinterpret_cast<char**>(self) = PowerArmorHUDMenu_vftable_SWFToCodeFunctionHandler;
    *reinterpret_cast<char**>((self + 0x10)) = PowerArmorHUDMenu_vftable_BSInputEventUser;
    *reinterpret_cast<char**>((self + 0xE0)) = PowerArmorHUDMenu_vftable;
    char* value1 = BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
    if (value1 != 0) {
        BSTEventSource_HUDModeEvent_UnregisterSink((value1 + 0x10), (self + 0xE0));
    }
    char* value4 = *reinterpret_cast<char**>((self + 0xE8));
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 1);
    }
    *reinterpret_cast<char**>((self + 0xE0)) = BSTEventSink_HUDModeEvent_vftable;
    GameMenuBase_dtor(self);
}
}   // namespace ns_PowerArmorHUDMenu_dtor

// @f4 0x141279d10  game/interface/menus/HUDMenu.cpp:1167
extern "C" void IMenu_AdvanceMovie(void* self, float time, uint64_t flags);

struct PowerArmorHUDMenu_AdvanceMovie_Sub {
    void* vtable;
};

struct PowerArmorHUDMenu_AdvanceMovie_Self {
    uint8_t unk00[0xE8];
    PowerArmorHUDMenu_AdvanceMovie_Sub* sub;
};

extern "C" void PowerArmorHUDMenu_AdvanceMovie(PowerArmorHUDMenu_AdvanceMovie_Self* self, float time, uint64_t flags)
{
    PowerArmorHUDMenu_AdvanceMovie_Sub* sub = self->sub;
    void** vtable = *reinterpret_cast<void***>(sub);
    typedef void (*VFunc)(PowerArmorHUDMenu_AdvanceMovie_Sub*);
    reinterpret_cast<VFunc>(vtable[4])(sub);
    IMenu_AdvanceMovie(self, time, flags);
}

// @f4 0x141279d60  game/interface/menus/HUDMenu.cpp:1176
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PowerArmorHUDMenu_ProcessEvent(char* self, char* arEvent)
{
    char* v1 = *reinterpret_cast<char**>((self + 0x8));
    char* v2 = *reinterpret_cast<char**>(arEvent);
    char* v3 = *reinterpret_cast<char**>(v1);
    (*reinterpret_cast<void (***)(char*, char*)>(v1))[5](v1, v2);
    return 0;
}

// @f4 0x141279d80  game/interface/menus/HUDMenu.cpp:1188
namespace ns_PreloadPowerArmor_RegisterSink {
struct Object;
struct Owner;
Owner* PreloadPowerArmor_QEventSource(Object* object);
void BSTEventSource_PreloadPowerArmor_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PreloadPowerArmor_RegisterSink(Object* apSink)
{
    BSTEventSource_PreloadPowerArmor_Event_RegisterSink(PreloadPowerArmor_QEventSource(apSink), apSink);
}
}   // namespace ns_PreloadPowerArmor_RegisterSink

// @f4 0x141279db0  game/interface/menus/HUDMenu.cpp:1188
namespace ns_PreloadPowerArmor_UnregisterSink {
struct Object;
struct Owner;
Owner* PreloadPowerArmor_QEventSource(Object* object);
void BSTEventSource_PreloadPowerArmor_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void PreloadPowerArmor_UnregisterSink(Object* apSink)
{
    BSTEventSource_PreloadPowerArmor_Event_UnregisterSink(PreloadPowerArmor_QEventSource(apSink), apSink);
}
}   // namespace ns_PreloadPowerArmor_UnregisterSink

// @f4 0x141279de0  game/interface/menus/HUDMenu.cpp:1188
namespace ns_PreloadPowerArmor_NotifyOfPreloadPowerArmor {
struct Manager;

Manager* PreloadPowerArmor_QEventSource();
void BSTEventSource_PreloadPowerArmor_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void PreloadPowerArmor_NotifyOfPreloadPowerArmor()
{
    Scratch scratch;
    BSTEventSource_PreloadPowerArmor_Event_Notify(PreloadPowerArmor_QEventSource(), &scratch);
}
}   // namespace ns_PreloadPowerArmor_NotifyOfPreloadPowerArmor

// @f4 0x141279e10  game/interface/menus/HUDMenu.cpp:1189
namespace ns_ExitPowerArmor_RegisterSink {
struct Object;
struct Owner;
Owner* ExitPowerArmor_QEventSource(Object* object);
void BSTEventSource_ExitPowerArmor_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ExitPowerArmor_RegisterSink(Object* apSink)
{
    BSTEventSource_ExitPowerArmor_Event_RegisterSink(ExitPowerArmor_QEventSource(apSink), apSink);
}
}   // namespace ns_ExitPowerArmor_RegisterSink

// @f4 0x141279e40  game/interface/menus/HUDMenu.cpp:1189
namespace ns_ExitPowerArmor_UnregisterSink {
struct Object;
struct Owner;
Owner* ExitPowerArmor_QEventSource(Object* object);
void BSTEventSource_ExitPowerArmor_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void ExitPowerArmor_UnregisterSink(Object* apSink)
{
    BSTEventSource_ExitPowerArmor_Event_UnregisterSink(ExitPowerArmor_QEventSource(apSink), apSink);
}
}   // namespace ns_ExitPowerArmor_UnregisterSink

// @f4 0x141279e70  game/interface/menus/HUDMenu.cpp:1189
namespace ns_ExitPowerArmor_NotifyOfExitPowerArmor {
struct Manager;

Manager* ExitPowerArmor_QEventSource();
void BSTEventSource_ExitPowerArmor_Event_Notify(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void ExitPowerArmor_NotifyOfExitPowerArmor()
{
    Scratch scratch;
    BSTEventSource_ExitPowerArmor_Event_Notify(ExitPowerArmor_QEventSource(), &scratch);
}
}   // namespace ns_ExitPowerArmor_NotifyOfExitPowerArmor

// @f4 0x14127a000  game/interface/menus/HUDMenu.cpp:1206
namespace ns_PowerArmorGeometry_dtor {
struct NiRefObject {
    virtual void Unk_00();
    virtual void DeleteThis();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void DeleteThis();
};
struct VObject3 {
    virtual void Unk_00();
    virtual void DeleteThis();
};

extern unsigned char atexit_anonymous_namespace_QHUDRainRenderer_HUDRainRendererStr_address[];
extern unsigned char atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr_address[];
extern unsigned char BSTEventSink_PlayerAmmoCountEvent_vftable[];
extern unsigned char BSTValueEventSink_PlayerAmmoCountEvent_vftable[];
extern unsigned char BSTEventSink_PlayerWeaponReloadEvent_vftable[];
extern unsigned char BSTValueEventSink_PlayerWeaponReloadEvent_vftable[];
extern unsigned char BSTEventSink_CurrentRadsPercentOfLethal_vftable[];
extern unsigned char BSTValueEventSink_CurrentRadsPercentOfLethal_vftable[];
extern unsigned char BSTEventSink_CurrentRadsDisplayMagnitude_vftable[];
extern unsigned char BSTValueEventSink_CurrentRadsDisplayMagnitude_vftable[];
extern unsigned char BSTEventSink_PreloadPowerArmor_Event_vftable[];
extern unsigned char BSTEventSink_ExitPowerArmor_Event_vftable[];
extern unsigned char BSTEventSink_PipboyLightEvent_vftable[];
extern unsigned char BSTValueEventSink_PipboyLightEvent_vftable[];
extern unsigned char BSTEventSink_CurrentRadiationSourceCount_vftable[];
extern unsigned char BSTValueEventSink_CurrentRadiationSourceCount_vftable[];
extern unsigned char PowerArmorGeometry_vftable_SimpleAnimationGraphManagerHolder[];
extern unsigned char PowerArmorGeometry_vftable_PreloadPowerArmor[];
extern unsigned char PowerArmorGeometry_vftable_ExitPowerArmor[];
extern unsigned char str_PowerArmorRenderer[];
extern unsigned char str_HUDRainRenderer[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent[];
extern unsigned char PowerArmorRendererStr[];
extern unsigned char S47_HUDMenu[];
extern unsigned char HUDRainRendererStr[];
extern unsigned char S48_HUDMenu[];
void BSTArray_Clear_NiNode(__int64, unsigned char);
void SimpleAnimationGraphManagerHolder_dtor(__int64);
void BSTEventSource_PlayerAmmoCountEvent_UnregisterSink(__int64, __int64);
void BSTEventSource_PlayerWeaponReloadEvent_UnregisterSink(__int64, __int64);
void BSTEventSource_CurrentRadsPercentOfLethal_UnregisterSink(__int64, __int64);
void BSTEventSource_CurrentRadsDisplayMagnitude_UnregisterSink(__int64, __int64);
__int64 Interface3D_Renderer_Create(__int64, int, float, int);
void Interface3D_Renderer_Release(__int64);
__int64 Interface3D_Renderer_GetByName(__int64);
__int64 PreloadPowerArmor_QEventSource();
__int64 ExitPowerArmor_QEventSource();
void BSTEventSource_CurrentRadiationSourceCount_UnregisterSink(__int64, __int64);
void BSTEventSource_ExitPowerArmor_Event_UnregisterSink(__int64, __int64);
void BSTEventSource_PreloadPowerArmor_Event_UnregisterSink(__int64, __int64);
void BSTEventSource_PipboyLightEvent_UnregisterSink(__int64, __int64);
void BSTArrayBase_dtor(__int64);
void BSTArrayHeapAllocator_Deallocate(__int64);
void BSTArrayHeapAllocator_dtor(__int64);
void BSFixedString_ctor_char(__int64, __int64);
void BSFixedString_dtor(__int64);
void atexit_atonexit(__int64);

void PowerArmorGeometry_dtor(__int64 obj)
{
    unsigned int value;
    unsigned int value2;
    __int64 value3;
    unsigned int value4;
    __int64 value5;
    unsigned int value6;
    unsigned int value7;
    __int64 value8;
    unsigned int value9;
    __int64 value10;
    __int64 eventSource;
    __int64 value12;
    __int64 value13;
    __int64 eventSource2;
    __int64 value15;
    __int64 value16;
    __int64 ptr;
    __int64 ptr2;
    __int64 index;
    unsigned int value17;
    __int64 count;
    __int64 value18;
    __int64 value19;
    __int64 value20;
    __int64 value21;
    __int64 value22;
    __int64 value23;
    __int64 value24;
    __int64 ptr3;
    __int64 ptr4;
    __int64 value25;
    __int64 value26;
    __int64 value27;
    __int64 value28;
    __int64 value29;
    __int64 value30;
    __int64 value31;
    __int64 value32;
    __int64 value33;
    __int64 value34;
    __int64 value35;
    __int64 value36;
    __int64 value37;
    __int64 value38;
    __int64 value39;
    __int64 value40;
    __int64 value41;
    __int64 value42;
    unsigned char flag;
    unsigned char flag2;
    __int64 ptr5;
    int interlockedDecrement;
    __int64 ptr6;
    int interlockedDecrement2;
    __int64 ptr7;
    int interlockedDecrement3;
    *(__int64*)obj = (__int64)PowerArmorGeometry_vftable_SimpleAnimationGraphManagerHolder;
    *(__int64*)(obj + 0x18) = (__int64)PowerArmorGeometry_vftable_PreloadPowerArmor;
    *(__int64*)(obj + 0x20) = (__int64)PowerArmorGeometry_vftable_ExitPowerArmor;
    value = *(int*)S47_HUDMenu;
    flag = (unsigned char)((unsigned char)value & 1);
    if (flag == 0) {
        value2 = value | 1;
        *(int*)S47_HUDMenu = value2;
        BSFixedString_ctor_char((__int64)PowerArmorRendererStr, (__int64)str_PowerArmorRenderer);
        atexit_atonexit((__int64)atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr_address);
    }
    value3 = Interface3D_Renderer_GetByName((__int64)PowerArmorRendererStr);
    if (value3 == 0) {
        value4 = (unsigned int)value3 + 6;
        value3 = Interface3D_Renderer_Create((__int64)PowerArmorRendererStr, value4, (float)0, 0);
        if (value3 == 0) goto done;
    }
    value5 = value3;
    Interface3D_Renderer_Release(value5);
    done:
    value6 = *(int*)S48_HUDMenu;
    flag2 = (unsigned char)((unsigned char)value6 & 1);
    if (flag2 == 0) {
        value7 = value6 | 1;
        *(int*)S48_HUDMenu = value7;
        BSFixedString_ctor_char((__int64)HUDRainRendererStr, (__int64)str_HUDRainRenderer);
        atexit_atonexit((__int64)atexit_anonymous_namespace_QHUDRainRenderer_HUDRainRendererStr_address);
    }
    value8 = Interface3D_Renderer_GetByName((__int64)HUDRainRendererStr);
    if (value8 == 0) {
        value9 = (unsigned int)value8 + 6;
        value8 = Interface3D_Renderer_Create((__int64)HUDRainRendererStr, value9, (float)0, 0);
        if (value8 == 0) goto done2;
    }
    value10 = value8;
    Interface3D_Renderer_Release(value10);
    done2:
    eventSource = PreloadPowerArmor_QEventSource();
    value12 = obj + 24;
    value13 = eventSource;
    BSTEventSource_PreloadPowerArmor_Event_UnregisterSink(value13, value12);
    eventSource2 = ExitPowerArmor_QEventSource();
    value15 = obj + 32;
    value16 = eventSource2;
    BSTEventSource_ExitPowerArmor_Event_UnregisterSink(value16, value15);
    ptr = *(__int64 *)&((fields::PowerArmorGeometry *)obj)->spdbHUDRain_m_pObject;
    if (ptr != 0) {
        ptr5 = (__int64)(int*)(ptr + 8);
        interlockedDecrement = _InterlockedDecrement((long*)ptr5);
        if (interlockedDecrement == 0) {
            *(__int64*)ptr;
            ((NiRefObject*)ptr)->DeleteThis();
        }
    }
    ptr2 = obj + 320;
    index = *(__int64*)ptr2;
    if (index != 0) {
        value17 = *(int*)(ptr2 + 0x10);
        if (value17 != 0) {
            count = value17;
            do {
                value18 = index;
                BSFixedString_dtor(value18);
                index = index + 8;
                count = count - 1;
            } while (count != 0);
        }
        value19 = ptr2;
        BSTArrayHeapAllocator_Deallocate(value19);
        *(int*)(ptr2 + 0x10) = 0;
    }
    value20 = ptr2 + 16;
    BSTArrayBase_dtor(value20);
    value21 = ptr2;
    BSTArrayHeapAllocator_dtor(value21);
    value22 = obj + 296;
    BSTArray_Clear_NiNode(value22, 1);
    value23 = obj + 312;
    BSTArrayBase_dtor(value23);
    value24 = obj + 296;
    BSTArrayHeapAllocator_dtor(value24);
    ptr3 = *(__int64 *)&((fields::PowerArmorGeometry *)obj)->spPipboyPAGlass_m_pObject;
    if (ptr3 != 0) {
        ptr6 = (__int64)(int*)(ptr3 + 8);
        interlockedDecrement2 = _InterlockedDecrement((long*)ptr6);
        if (interlockedDecrement2 == 0) {
            *(__int64*)ptr3;
            ((VObject2*)ptr3)->DeleteThis();
        }
    }
    ptr4 = *(__int64 *)&((fields::PowerArmorGeometry *)obj)->spPADashDials_m_pObject;
    if (ptr4 != 0) {
        ptr7 = (__int64)(int*)(ptr4 + 8);
        interlockedDecrement3 = _InterlockedDecrement((long*)ptr7);
        if (interlockedDecrement3 == 0) {
            *(__int64*)ptr4;
            ((VObject3*)ptr4)->DeleteThis();
        }
    }
    *(__int64*)(obj + 0xc0) = (__int64)BSTValueEventSink_CurrentRadiationSourceCount_vftable;
    value25 = *(__int64*)BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;
    if (value25 != 0) {
        value26 = obj + 192;
        value27 = value25 + 16;
        BSTEventSource_CurrentRadiationSourceCount_UnregisterSink(value27, value26);
    }
    if (*(unsigned char *)&((fields::PowerArmorGeometry *)obj)->RadiationSourceCount_EventDataStruct_OptionalValue_hasValue != 0) {
        *(unsigned char *)&((fields::PowerArmorGeometry *)obj)->RadiationSourceCount_EventDataStruct_OptionalValue_hasValue = 0;
    }
    *(__int64*)(obj + 0xc0) = (__int64)BSTEventSink_CurrentRadiationSourceCount_vftable;
    *(__int64*)(obj + 0xa0) = (__int64)BSTValueEventSink_CurrentRadsPercentOfLethal_vftable;
    value28 = *(__int64*)BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsPercentOfLethal;
    if (value28 != 0) {
        value29 = obj + 160;
        value30 = value28 + 16;
        BSTEventSource_CurrentRadsPercentOfLethal_UnregisterSink(value30, value29);
    }
    if (*(unsigned char *)&((fields::PowerArmorGeometry *)obj)->RadsPercentOfLethal_EventDataStruct_OptionalValue_hasValue != 0) {
        *(unsigned char *)&((fields::PowerArmorGeometry *)obj)->RadsPercentOfLethal_EventDataStruct_OptionalValue_hasValue = 0;
    }
    *(__int64*)(obj + 0xa0) = (__int64)BSTEventSink_CurrentRadsPercentOfLethal_vftable;
    *(__int64*)(obj + 0x80) = (__int64)BSTValueEventSink_CurrentRadsDisplayMagnitude_vftable;
    value31 = *(__int64*)BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;
    if (value31 != 0) {
        value32 = obj + 128;
        value33 = value31 + 16;
        BSTEventSource_CurrentRadsDisplayMagnitude_UnregisterSink(value33, value32);
    }
    if (*(unsigned char *)&((fields::PowerArmorGeometry *)obj)->RadsCount_EventDataStruct_OptionalValue_hasValue != 0) {
        *(unsigned char *)&((fields::PowerArmorGeometry *)obj)->RadsCount_EventDataStruct_OptionalValue_hasValue = 0;
    }
    *(__int64*)(obj + 0x80) = (__int64)BSTEventSink_CurrentRadsDisplayMagnitude_vftable;
    *(__int64*)(obj + 0x68) = (__int64)BSTValueEventSink_PlayerWeaponReloadEvent_vftable;
    value34 = *(__int64*)BSTSingletonSDMBase_pinstanceS_EventSource_PlayerWeaponReloadEvent;
    if (value34 != 0) {
        value35 = obj + 104;
        value36 = value34 + 16;
        BSTEventSource_PlayerWeaponReloadEvent_UnregisterSink(value36, value35);
    }
    if (*(unsigned char *)&((fields::PowerArmorGeometry *)obj)->PlayerReloaded_EventDataStruct_OptionalValue_hasValue != 0) {
        *(unsigned char *)&((fields::PowerArmorGeometry *)obj)->PlayerReloaded_EventDataStruct_OptionalValue_hasValue = 0;
    }
    *(__int64*)(obj + 0x68) = (__int64)BSTEventSink_PlayerWeaponReloadEvent_vftable;
    *(__int64*)(obj + 0x48) = (__int64)BSTValueEventSink_PlayerAmmoCountEvent_vftable;
    value37 = *(__int64*)BSTSingletonSDMBase_pinstanceS_EventSource_PlayerAmmoCountEvent;
    if (value37 != 0) {
        value38 = obj + 72;
        value39 = value37 + 16;
        BSTEventSource_PlayerAmmoCountEvent_UnregisterSink(value39, value38);
    }
    if (*(unsigned char *)&((fields::PowerArmorGeometry *)obj)->NextAmmoCount_EventDataStruct_OptionalValue_hasValue != 0) {
        *(unsigned char *)&((fields::PowerArmorGeometry *)obj)->NextAmmoCount_EventDataStruct_OptionalValue_hasValue = 0;
    }
    *(__int64*)(obj + 0x48) = (__int64)BSTEventSink_PlayerAmmoCountEvent_vftable;
    *(__int64*)(obj + 0x30) = (__int64)BSTValueEventSink_PipboyLightEvent_vftable;
    value40 = *(__int64*)BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;
    if (value40 != 0) {
        value41 = obj + 48;
        value42 = value40 + 16;
        BSTEventSource_PipboyLightEvent_UnregisterSink(value42, value41);
    }
    if (*(unsigned char *)&((fields::PowerArmorGeometry *)obj)->PipboySpotLightEvent_EventDataStruct_OptionalValue_hasValue != 0) {
        *(unsigned char *)&((fields::PowerArmorGeometry *)obj)->PipboySpotLightEvent_EventDataStruct_OptionalValue_hasValue = 0;
    }
    *(__int64*)(obj + 0x30) = (__int64)BSTEventSink_PipboyLightEvent_vftable;
    *(__int64*)(obj + 0x20) = (__int64)BSTEventSink_ExitPowerArmor_Event_vftable;
    *(__int64*)(obj + 0x18) = (__int64)BSTEventSink_PreloadPowerArmor_Event_vftable;
    *(__int64*)BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry = 0;
    SimpleAnimationGraphManagerHolder_dtor(obj);
}
}   // namespace ns_PowerArmorGeometry_dtor

// @f4 0x14127aa80  game/interface/menus/HUDMenu.cpp:810
namespace ns_PowerArmorGeometry_GetPowerArmorShouldBeVisible {
class Actor;
struct PowerArmorGeometry;

class Actor
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void V50();
	virtual void V51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void V76();
	virtual void V77();
	virtual void IsTalking();
	virtual void ForceEditorLocation();
	virtual void Update3DPosition();
	virtual void UpdateSoundCallBack();
	virtual void SetDialoguewithPlayer();
	virtual void AddDynamicIdleCRC();
	virtual void GetPreviousDynamicIdleCRCS();
	virtual void GetFullLODRef();
	virtual void SetFullLODRef();
	virtual void GetSequencer();
	virtual void QCanUpdateSync();
	virtual void GetAllowPromoteToPersistent();
	virtual void DoesFloat();
	virtual void CheckForCurrentAliasPackage();
	virtual void GetCurrentScene();
	virtual void SetCurrentScene();
	virtual void UpdateInDialogue();
	virtual void GetExclusiveBranch();
	virtual void SetExclusiveBranch();
	virtual void StopCurrentDialogue();
	virtual void FadeCurrentDialogue();
	virtual void PauseCurrentDialogue();
	virtual void ResumeCurrentDialogue();
	virtual void SetActorCause();
	virtual void GetActorCause();
	virtual void GetActorWidthOrRefDiameter();
	virtual void GetActorHeightOrRefBound();
	virtual void GetStartingAngle();
	virtual void GetStartingLocation();
	virtual void SetStartingPosition();
	virtual void UpdateRefLight();
	virtual void RemoveItem();
	virtual void AddWornOutfitImpl();
	virtual void AddWornItem();
	virtual void V112();
	virtual void V113();
	virtual void SetEquipStateLocked();
	virtual void SendContainerChangedEvent();
	virtual void UnequipArmorFromSlot();
	virtual void RemoveAllObjectsWorn();
	virtual void PostRemoveWornObject();
	virtual void Set3DUpdateFlag();
	virtual void ClearAll3DUpdateFlags();
	virtual void AdjustItemWeight();
	virtual void AddObjecttoContainer();
	virtual void GetLookingAtLocation();
	virtual void GetMagicCaster();
	virtual void GetMagicTarget();
	virtual void IsChild();
	virtual void GetTemplateActorBase();
	virtual void SetTemplateActorBase();
	virtual void GetFaceNodeSkinned();
	virtual void GetFaceNode();
	virtual void ClampToGround();
	virtual void DetachHavok();
	virtual void InitHavok();
	virtual void Load3D();
	virtual void Release3DRelatedData();
	virtual void Set3D();
	virtual void ShouldBackgroundClone();
	virtual void IsReadyForAttach();
	virtual void V139();
	virtual void V140();
	virtual void GetFullyLoaded3D();
	virtual void Is3rdPersonVisible();
	virtual void PopulateGraphProjectsToLoad();
	virtual void GetTESModel();
	virtual unsigned __int64 GetVisualsRace();
};

struct PowerArmorGeometry
{
	char pad00[0x15c];
	unsigned char ValidHUDModes_bCanBeVisible;
    unsigned char GetPowerArmorShouldBeVisible();
};

extern Actor* pPlayer_2;
unsigned __int64 PowerArmor_GetPowerArmorRace();

unsigned char PowerArmorGeometry::GetPowerArmorShouldBeVisible()
{
	unsigned __int64 r0 = pPlayer_2->GetVisualsRace();
	unsigned __int64 v0 = r0;
	unsigned __int64 powerArmorRace = PowerArmor_GetPowerArmorRace();
	unsigned __int64 v1 = powerArmorRace;
	if (v0 == v1)
	{
	if (ValidHUDModes_bCanBeVisible)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_PowerArmorGeometry_GetPowerArmorShouldBeVisible

// @f4 0x14127aae0  game/interface/menus/HUDMenu.cpp:1429
namespace ns_PowerArmorGeometry_ShowPipboyPAGeometry {
struct BSAnimationGraphManager
{
    virtual void Delete(uint32_t flags);
    volatile long references;
};

struct ObjectReference
{
    BSAnimationGraphManager* object;

    void Release()
    {
        BSAnimationGraphManager* target = object;
        if (target && !_InterlockedDecrement(&target->references))
            target->Delete(1);
    }
};

struct QueryObject
{
    typedef bool (*QueryFunction)(QueryObject*, ObjectReference*);
    const uintptr_t* dispatch;

    bool Query(ObjectReference* result)
    {
        const size_t querySlot = 4;
        return reinterpret_cast<QueryFunction>(dispatch[querySlot])(this, result);
    }
};

struct RenderState;
struct RenderController
{
    typedef void (*SetEnabledFunction)(RenderController*, bool);
    const uintptr_t* dispatch;

    void SetEnabled(bool enabled)
    {
        const size_t setEnabledSlot = 45;
        reinterpret_cast<SetEnabledFunction>(dispatch[setEnabledSlot])(this, enabled);
    }
};

struct PowerArmorGeometry : QueryObject
{
    RenderState* GetState()
    {
        return *reinterpret_cast<RenderState**>(reinterpret_cast<char*>(this) + 0xe0);
    }

    RenderController* GetController()
    {
        return *reinterpret_cast<RenderController**>(reinterpret_cast<char*>(this) + 0xf0);
    }
    void ShowPipboyPAGeometry();
};

struct ViewService
{
    QueryObject* GetQuery()
    {
        return reinterpret_cast<QueryObject*>(reinterpret_cast<char*>(this) + 0x48);
    }
};

extern ViewService* pPlayer_2;
void ImageSpaceModifierInstanceForm_Trigger(RenderState* state, float scale, void* options);
void BSAnimationGraphManager_AddDependentManager(BSAnimationGraphManager* service, ObjectReference* view, bool enabled);

void PowerArmorGeometry::ShowPipboyPAGeometry()
{
    if (RenderController* controller = GetController())
        controller->SetEnabled(false);
    ImageSpaceModifierInstanceForm_Trigger(GetState(), 1.0f, 0);

    QueryObject* service = pPlayer_2->GetQuery();
    ObjectReference spplayerManager = {};
    ObjectReference spgeometryManager = {};
    if (service->Query(&spplayerManager) && Query(&spgeometryManager))
        BSAnimationGraphManager_AddDependentManager(spplayerManager.object, &spgeometryManager, true);
    spgeometryManager.Release();
    spplayerManager.Release();
}
}   // namespace ns_PowerArmorGeometry_ShowPipboyPAGeometry

// @f4 0x14127abb0  game/interface/menus/HUDMenu.cpp:1444
namespace ns_PowerArmorGeometry_HidePipboyPAGeometry {
class PowerArmorGeometry;
class NiNode;
struct Type;
struct Local10;
class BSAnimationGraphManager;
struct Local8;
class Type6_0;

class PowerArmorGeometry
{

public:
	virtual void V0();
	virtual void NotifyAnimationGraphImpl();
	virtual void EventSuccessfullyProcessed();
	virtual void ModifyInitialAnimationStateImpl();
	virtual unsigned char GetAnimationGraphManagerImpl(void*);
	char pad08[0xd8];
	unsigned __int64 pPAPipboyEffect;
	char pade8[0x8];
	NiNode* spPipboyPAGlass;
public:
    void HidePipboyPAGeometry();
};

class NiNode
{

public:
	virtual void V0();
	virtual void DeleteThis();
	virtual void GetRTTI();
	virtual void V3();
	virtual void V4();
	virtual void IsSwitchNode();
	virtual void IsFadeNode();
	virtual void IsMultiBoundNode();
	virtual void IsGeometry();
	virtual void IsTriStrips();
	virtual void IsTriShape();
	virtual void IsDynamicTriShape();
	virtual void IsSegmentedTriShape();
	virtual void IsSubIndexTriShape();
	virtual void IsNiGeometry();
	virtual void IsNiTriBasedGeom();
	virtual void IsNiTriShape();
	virtual void IsParticlesGeom();
	virtual void IsParticleSystem();
	virtual void IsLinesGeom();
	virtual void IsLight();
	virtual void IsBhkNiCollisionObject();
	virtual void IsBhkBlendCollisionObject();
	virtual void IsBhkRigidBody();
	virtual void IsBhkLimitedHingeConstraint();
	virtual void IsbhkNPCollisionObject();
	virtual void CreateClone();
	virtual void LoadBinary();
	virtual void LinkObject();
	virtual void RegisterStreamables();
	virtual void SaveBinary();
	virtual void IsEqual();
	virtual void ProcessClone();
	virtual void PostLinkObject();
	virtual void StreamCanSkip();
	virtual void GetStreamableRTTI();
	virtual void GetBlockAllocationSize();
	virtual void GetGroup();
	virtual void SetGroup();
	virtual void IsNiControllerManager();
	virtual void UpdateControllers();
	virtual void PerformOp();
	virtual void AttachProperty();
	virtual void SetMaterialNeedsUpdate();
	virtual void SetDefaultMaterialNeedsUpdateFlag();
	virtual void SetAppCulled(unsigned char);
};

class IAnimationGraphManagerHolder
{
public:
	virtual void V0();
	virtual void NotifyAnimationGraphImpl();
	virtual void EventSuccessfullyProcessed();
	virtual void ModifyInitialAnimationStateImpl();
	virtual unsigned char GetAnimationGraphManagerImpl(void*);
};

struct Type
{
	char pad00[0x48];
	IAnimationGraphManagerHolder k48;
};

struct Local10
{
	BSAnimationGraphManager* p0;
};

class BSAnimationGraphManager
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Local8
{
	Type6_0* p0;
};

class Type6_0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern Type* pPlayer_2;
void ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(unsigned __int64);
void BSAnimationGraphManager_RemoveDependentManager(BSAnimationGraphManager*, void*);

void PowerArmorGeometry::HidePipboyPAGeometry()
{
	Local8 spgeometryManager;
	Local10 spplayerManager;
	NiNode* pf02 = spPipboyPAGlass;
	if (pf02)
	{
	pf02->SetAppCulled(1);
	}
	ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(pPAPipboyEffect);
	spplayerManager.p0 = 0;
	spgeometryManager.p0 = 0;
	unsigned char r2 = pPlayer_2->k48.GetAnimationGraphManagerImpl(&spplayerManager);
	if ((unsigned char)r2)
	{
	unsigned char r3 = GetAnimationGraphManagerImpl(&spgeometryManager);
	if ((unsigned char)r3)
	{
	BSAnimationGraphManager_RemoveDependentManager(spplayerManager.p0, &spgeometryManager);
	}
	}
	Type6_0* v1 = spgeometryManager.p0;
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	BSAnimationGraphManager* v2 = spplayerManager.p0;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
}
}   // namespace ns_PowerArmorGeometry_HidePipboyPAGeometry

// @f4 0x14127ac70  game/interface/menus/HUDMenu.cpp:1419
namespace ns_PowerArmorGeometry_GetPipboyPAGeometry {
    struct PowerArmorGeometry { char m_pad[1];
    PowerArmorGeometry* GetPipboyPAGeometry();
};
PowerArmorGeometry* PowerArmorGeometry::GetPipboyPAGeometry() { return (PowerArmorGeometry*)(this + 0xf0); }
}   // namespace ns_PowerArmorGeometry_GetPipboyPAGeometry

// @f4 0x14127ac80  game/interface/menus/HUDMenu.cpp:1466
void PowerArmorGeometry_RequestPowerArmorGeometry(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PowerArmorGeometry_ProcessEvent(char* self)
{
    PowerArmorGeometry_RequestPowerArmorGeometry((self - 0x18));
    return 0;
}

// @f4 0x14127aca0  game/interface/menus/HUDMenu.cpp:1473
namespace ns_PowerArmorGeometry_ProcessEvent_ExitPowerArmor {

class TESImageSpaceModifier;



// src: PC_PDB_2019 0x140ae59b0
enum UI_DEPTH_PRIORITY {
    kPowerArmorDepth = 6  // src: renderer creation for the power armor HUD
};

namespace Interface3D {
class Renderer {
public:
    static Renderer* GetByName(const BSFixedString& name);
    static Renderer* Create(const BSFixedString& name, UI_DEPTH_PRIORITY priority, float fov, bool);
    void Release();
};
}

// src: modding community
enum BSEventNotifyControl {
    kContinue
};

// src: PC_PDB_2019 0x14127aca0
namespace ExitPowerArmor {
struct Event {};
}

namespace PreloadPowerArmor {
struct Event;
}


template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};


class BSAnimationGraphLoadTask;

// src: PC_PDB_2019 0x1408216e0
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
    BSAnimationGraphLoadTask* loadingTask;
    BSSpinLock loadingTaskLock;
};



template <class T, class Allocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    void Clear(bool freeMemory);
};

namespace BSResource {
template <class T, class Args>
class Entry;
template <class Traits>
class EntryDB;
template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs;
};
template <class Entry, class DB>
class RHandleType;
}

namespace BSModelDB {
struct DBTraits;
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
typedef BSResource::Entry<NiPointer<NiNode>,
    BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelEntryDB>::CArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelEntryDB> ModelHandle;

// src: PC_PDB_2019 0x14127aca0
class PowerArmorGeometry
    : public SimpleAnimationGraphManagerHolder,
      public BSIntrusiveRefCounted,
      public BSTSingletonSDM<PowerArmorGeometry, BSTSingletonSDMOpStaticBuffer>,
      public BSTEventSink<PreloadPowerArmor::Event>,
      public BSTEventSink<ExitPowerArmor::Event> {
public:
    virtual ~PowerArmorGeometry();
    virtual BSEventNotifyControl ProcessEvent(const PreloadPowerArmor::Event&, BSTEventSource<PreloadPowerArmor::Event>*);
    virtual BSEventNotifyControl ProcessEvent(const ExitPowerArmor::Event& event, BSTEventSource<ExitPowerArmor::Event>* source);

private:
    // src: PC_PDB_2019 0x14127bfe0
    Interface3D::Renderer* GetRenderer(const BSFixedString& name)
    {
        Interface3D::Renderer* renderer = Interface3D::Renderer::GetByName(name);
        return renderer ? renderer : Interface3D::Renderer::Create(name, kPowerArmorDepth, 0.0f, false);
    }

    std::aligned_storage<24, 8>::type PipboySpotLightEvent;
    std::aligned_storage<32, 8>::type NextAmmoCount;
    std::aligned_storage<24, 8>::type PlayerReloaded;
    std::aligned_storage<32, 8>::type RadsCount;
    std::aligned_storage<32, 8>::type RadsPercentOfLethal;
    std::aligned_storage<32, 8>::type RadiationSourceCount;
    TESImageSpaceModifier* pPAPipboyEffect;
    NiPointer<NiNode> spPADashDials;
    NiPointer<NiNode> spPipboyPAGlass;
    NiAVObject* pPADashLightSpot;
    NiAVObject* pPADashLightScope;
    NiAVObject* pPADashLightAux;
    NiAVObject* pPADash;
    NiAVObject* pPlane;
    NiAVObject* pCompass;
    BSTArray<ModelHandle, BSTArrayHeapAllocator> Queued3D;
    std::aligned_storage<32, 8>::type ValidHUDModes;
    float fRadiationSmoother;
    NiPointer<NiNode> spdbHUDRain;
};

// src: PC_PDB_2019 renderer-name statics and their initialization guards
extern BSFixedString PowerArmorRendererStr;
extern unsigned int S47_HUDMenu;
extern BSFixedString HUDRainRendererStr;
extern unsigned int S48_HUDMenu;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr();
void atexit_anonymous_namespace_QHUDRainRenderer_HUDRainRendererStr();

// src: renderer name string
inline const BSFixedString& PowerArmorRendererName()
{
    const unsigned int initialized = S47_HUDMenu;
    if (!(initialized & 1)) {
        S47_HUDMenu = initialized | 1;
        BSFixedString_ctor_char(&PowerArmorRendererStr, "PowerArmorRenderer");
        atexit(atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr);
    }

    return PowerArmorRendererStr;
}

// src: renderer name string
inline const BSFixedString& HUDRainRendererName()
{
    const unsigned int initialized = S48_HUDMenu;
    if (!(initialized & 1)) {
        S48_HUDMenu = initialized | 1;
        BSFixedString_ctor_char(&HUDRainRendererStr, "HUDRainRenderer");
        atexit(atexit_anonymous_namespace_QHUDRainRenderer_HUDRainRendererStr);
    }

    return HUDRainRendererStr;
}

// src: PC_PDB_2019 0x14127aca0
BSEventNotifyControl PowerArmorGeometry::ProcessEvent(const ExitPowerArmor::Event& event, BSTEventSource<ExitPowerArmor::Event>* source)
{
    SimpleAnimationGraphManagerHolder::ClearAnimationGraphManager();
    Queued3D.Clear(true);
    this->GetRenderer(PowerArmorRendererName())->Release();
    spPADashDials = nullptr;
    this->GetRenderer(HUDRainRendererName())->Release();
    spdbHUDRain = nullptr;
    spPipboyPAGlass = nullptr;
    return kContinue;
}
}   // namespace ns_PowerArmorGeometry_ProcessEvent_ExitPowerArmor

// @f4 0x14127b480  game/interface/menus/HUDMenu.cpp:1278
namespace ns_PowerArmorGeometry_HidePowerArmorGeometry {
class NiAVObject
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetVisible(bool visible);
};

struct Holder;
struct Object;

void* TESImageSpaceModifier_GetPowerArmorHudRain();
void ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(void* p);
Object* QPowerArmorRenderer();
Object* QHUDRainRenderer();
void* Interface3D_Renderer_GetByName(Object* o);
void* Interface3D_Renderer_Create(Object* o, uint32_t id, float f, uint32_t flags);
void Interface3D_Renderer_Disable(void* p);

class NiNode;
struct PowerArmorGeometry
{
    char pad00[0xe8];
    NiNode* spPADashDials;                    // 0xe8
    char pad_f0[0x110 - 0xf0];
    NiAVObject* widget110;        // 0x110
    NiAVObject* widget118;        // 0x118
    char pad120[0x168 - 0x120];
    NiAVObject* widget168;        // 0x168
    char pad170[3];
    uint8_t bQueueInit;                    // 0x173
    uint8_t bPrevIsFirstPerson;                    // 0x174

    void PowerArmorGeometry_HidePowerArmorGeometry();
};

void PowerArmorGeometry::PowerArmorGeometry_HidePowerArmorGeometry()
{
    if (!bQueueInit && spPADashDials)
    {
        bPrevIsFirstPerson = 0;
        if (widget110)
            widget110->SetVisible(true);
        if (widget118)
            widget118->SetVisible(true);
        if (widget168)
            widget168->SetVisible(true);
        ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(TESImageSpaceModifier_GetPowerArmorHudRain());
        Object* a = QPowerArmorRenderer();
        void* r = Interface3D_Renderer_GetByName(a);
        if (!r)
            r = Interface3D_Renderer_Create(a, UIDP_STANDARD, 0.0f, 0);
        Interface3D_Renderer_Disable(r);
        Object* b = QHUDRainRenderer();
        r = Interface3D_Renderer_GetByName(b);
        if (!r)
            r = Interface3D_Renderer_Create(b, UIDP_STANDARD, 0.0f, 0);
        Interface3D_Renderer_Disable(r);
    }
}
}   // namespace ns_PowerArmorGeometry_HidePowerArmorGeometry

// @f4 0x14127b570  game/interface/menus/HUDMenu.cpp:1220
namespace ns_PowerArmorGeometry_BackgroundTaskFinishedLoading {
// IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject: external helper; called with (object, child, updateChildren).
void IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject(void* object, void* child, bool updateChildren);

// PowerArmorGeometry, virtual function slot 26.  src: RTTI
// Only the fields this function reads are modelled; the pointer at +0xe8 is
// the geometry's child object that gets propagated to the helper.
class NiNode;
class PowerArmorGeometry {
public:
    void BackgroundTaskFinishedLoading();

private:
    char reserved[0xe8];
    NiNode* child;
};

void PowerArmorGeometry::BackgroundTaskFinishedLoading() {
    void* childObject = child;
    if (childObject)
        IAnimationGraphManagerHolder_SetAnimationGraphTargets_NiAVObject(this, childObject, true);
}
}   // namespace ns_PowerArmorGeometry_BackgroundTaskFinishedLoading

// @f4 0x14127b590  game/interface/menus/HUDMenu.cpp:1225
namespace ns_PowerArmorGeometry_Update {
class NiUpdateData
{
public:
    NiUpdateData(float t) : time(t), camera(0), flags(1), renderObjects(0), fadeNodeDepth(0) {}
    float time;
    NiCamera* camera;
    unsigned int flags;
    unsigned int renderObjects;
    unsigned int fadeNodeDepth;
};

class NiAVObject
{
public:
    void Update(NiUpdateData& data);
};


class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    char pad[0x30 - sizeof(IAnimationGraphManagerHolder)];
};

extern unsigned __int64 appTimer_uiLastTime;
extern const float real_3a83126f;

class PowerArmorGeometry : public SimpleAnimationGraphManagerHolder
{
public:
    void Update(float aDeltaTime);

private:
    void UpdateHUDRain();

public:
    char pad30[0xe8 - 0x30];
    NiAVObject* spPADashDials;
};

// src: PC_PDB_2019 0x14127b590
void PowerArmorGeometry::Update(float aDeltaTime)
{
    if (spPADashDials)
    {
        UpdateAnimationGraphManager(aDeltaTime);
        NiUpdateData updateData((float)appTimer_uiLastTime * real_3a83126f);
        spPADashDials->Update(updateData);
        UpdateHUDRain();
    }
}
}   // namespace ns_PowerArmorGeometry_Update

// @f4 0x14127bf80  game/interface/menus/HUDMenu.cpp:1457
extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_PowerArmorLightData;
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_PowerArmorLightData[];
void* BSTGlobalEvent_EventSource_PowerArmorLightData_ctor(void* object, void* allocator);
void BSTEventSource_PowerArmorLightData_Notify(void* array, const bool* value);
}

struct FlagOwner {
    char earlierFields[0x172];
    bool flag;
};

void PowerArmorGeometry_SetLight(FlagOwner* self, bool value)
{
    if (self->flag == value)
        return;
    self->flag = value;
    void* registry = BSTSingletonSDMBase_pinstanceS_PowerArmorLightData;
    bool item = value;
    if (!registry) {
        registry = BSTGlobalEvent_EventSource_PowerArmorLightData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_PowerArmorLightData, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_PowerArmorLightData = registry;
    }
    BSTEventSource_PowerArmorLightData_Notify((char*)registry + 0x10, &item);
}

// @f4 0x14127bfe0  game/interface/menus/HUDMenu.cpp:1579
namespace ns_PowerArmorGeometry_GetRenderer {
unsigned __int64 Interface3D_Renderer_GetByName(unsigned __int64);
void Interface3D_Renderer_Create(unsigned __int64, unsigned int, float, unsigned int);

void PowerArmorGeometry_GetRenderer(void*, unsigned __int64 astrName)
{
	unsigned __int64 byName = Interface3D_Renderer_GetByName(astrName);
	if (!byName)
	{
	Interface3D_Renderer_Create(astrName, (unsigned int)byName + 6, 0.0f, 0);
	return;
	}
}
}   // namespace ns_PowerArmorGeometry_GetRenderer

// @f4 0x14127c250  game/interface/menus/HUDMenu.cpp:1241
namespace ns_PowerArmorGeometry_UpdateHUDRain {
class TESImageSpaceModifier;
class Sky;

struct NiUpdateData {
  float fTime;
  NiCamera* pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
  NiUpdateData(float t, unsigned f)
      : fTime(t), pCamera(0), uiFlags(f), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};


struct TESWeather {
  char pad[0xa77];
  unsigned char ucWeatherFlags;
};

class Sky {
public:
  char pad[0x48];
  TESWeather *pCurrentWeather;
  static Sky *GetInstance();
};

extern bool Sky_IsRaining(Sky *self);
extern float Actor_IsPointDeepUnderWater(Actor const *self, NiPoint3 const &arPoint, TESObjectCELL *apCell, void *aphOutWaterHandle);
extern bool TESObjectREFR_GetInterior(TESObjectREFR const *self);
extern TESImageSpaceModifier *TESImageSpaceModifier_GetPowerArmorHudRain();
extern BSFixedString const &QHUDRainRenderer();
extern void *Interface3D_Renderer_GetByName(BSFixedString const &astrName);
extern void *Interface3D_Renderer_Create(BSFixedString const &astrName, int aeDepth, float aFOV, bool aAlwaysRenderWhenEnabled);
extern void Interface3D_Renderer_Enable(void *self, bool aUnhideGeometries);
extern void Interface3D_Renderer_Disable(void *self);
extern void ProcessForwardableRequest(void *, void *);
extern ImageSpaceModifierInstanceForm *ImageSpaceModifierInstanceForm_TriggerIfNotActive(TESImageSpaceModifier *apMod, float afStrength, NiAVObject *apTarget);
extern void ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(TESImageSpaceModifier *apMod);

extern Actor *pPlayer_2;
extern unsigned __int64 appTimer_uiLastTime;

static __forceinline void *GetHUDRainRenderer() {
  const BSFixedString &name = QHUDRainRenderer();
  void *pRenderer = Interface3D_Renderer_GetByName(name);
  if (!pRenderer)
    pRenderer = Interface3D_Renderer_Create(name, UIDP_STANDARD, 0.0f, false);
  return pRenderer;
}

class PowerArmorGeometry {
public:
  char pad[0x168];
  NiNode *spdbHUDRain;
  bool bHudRain;

private:
  void UpdateHUDRain();
};

// src: PC_PDB_2019 0x14127c250
void PowerArmorGeometry::UpdateHUDRain() {
  if (!spdbHUDRain)
    return;
  bool bRaining = Sky_IsRaining(Sky::GetInstance()) && Sky::GetInstance()->pCurrentWeather &&
                  (Sky::GetInstance()->pCurrentWeather->ucWeatherFlags & 0x80);
  bool bUnderwater = Actor_IsPointDeepUnderWater(pPlayer_2, pPlayer_2->data.Location, pPlayer_2->pParentCell, 0) >= 1.1f;
  if (!bHudRain) {
    if (!TESObjectREFR_GetInterior(pPlayer_2) && bRaining && !bUnderwater)
      bHudRain = true;
  }
  if (bHudRain) {
    if (TESObjectREFR_GetInterior(pPlayer_2) || !bRaining || bUnderwater)
      bHudRain = false;
  }
  TESImageSpaceModifier *pHudRain = TESImageSpaceModifier_GetPowerArmorHudRain();
  if (bHudRain) {
    Interface3D_Renderer_Enable(GetHUDRainRenderer(), false);
    spdbHUDRain->SetAppCulled(false);
    NiUpdateData updateData((float)appTimer_uiLastTime * 0.001f, 1);
    ProcessForwardableRequest(spdbHUDRain, &updateData);
    ImageSpaceModifierInstanceForm_TriggerIfNotActive(pHudRain, 1.0f, 0);
  } else {
    Interface3D_Renderer_Disable(GetHUDRainRenderer());
    spdbHUDRain->SetAppCulled(true);
    ImageSpaceModifierInstanceForm_Stop_TESImageSpaceModifier(pHudRain);
  }
}
}   // namespace ns_PowerArmorGeometry_UpdateHUDRain

// @f4 0x14127c540  game/interface/menus/HUDMenu.cpp:1617
namespace ns_HUDPowerArmorLowBatterWarningText_dtor {
struct RuntimeVTable;
extern const RuntimeVTable HUDPowerArmorLowBatterWarningText_vftable_BSGFxDisplayObject;
extern const RuntimeVTable HUDPowerArmorLowBatterWarningText_vftable_BSTEventSink;
extern const RuntimeVTable HUDPowerArmorLowBatterWarningText_vftable;
extern const RuntimeVTable BSTEventSink_PowerArmorLightData_vftable;

struct PowerArmorLightSink
{
    const RuntimeVTable* dispatch;
};

struct BSGFxDisplayObject {};
struct PowerArmorLightEventSource {};

struct PowerArmorHud
{
    uintptr_t unknown00;
    uintptr_t unknown08;
    PowerArmorLightEventSource powerLightEvents;
};

struct HUDPowerArmorLowBatterWarningText
{
    const RuntimeVTable* dispatch;
    std::aligned_storage<0x48, 8>::type textData;
    const RuntimeVTable* navigationDispatch;
    std::aligned_storage<0xa0, 8>::type navigationData;
    PowerArmorLightSink lightSink;
    BSGFxDisplayObject WarningText_mc;
};

extern PowerArmorHud* BSTSingletonSDMBase_pinstanceS_PowerArmorLightData;
void BSTEventSource_PowerArmorLightData_UnregisterSink(PowerArmorLightEventSource* source, PowerArmorLightSink* sink);
void BSGFxDisplayObject_dtor(BSGFxDisplayObject* display);
void HUDComponentBase_dtor(HUDPowerArmorLowBatterWarningText* warning);

void HUDPowerArmorLowBatterWarningText_dtor(HUDPowerArmorLowBatterWarningText* warning)
{
    warning->dispatch = &HUDPowerArmorLowBatterWarningText_vftable_BSGFxDisplayObject;
    warning->navigationDispatch = &HUDPowerArmorLowBatterWarningText_vftable_BSTEventSink;
    warning->lightSink.dispatch = &HUDPowerArmorLowBatterWarningText_vftable;

    if (BSTSingletonSDMBase_pinstanceS_PowerArmorLightData)
        BSTEventSource_PowerArmorLightData_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_PowerArmorLightData->powerLightEvents, &warning->lightSink);

    BSGFxDisplayObject_dtor(&warning->WarningText_mc);
    warning->lightSink.dispatch = &BSTEventSink_PowerArmorLightData_vftable;
    HUDComponentBase_dtor(warning);
}
}   // namespace ns_HUDPowerArmorLowBatterWarningText_dtor

// @f4 0x14127c5c0  game/interface/menus/HUDMenu.cpp:1622
namespace ns_HUDPowerArmorLowBatterWarningText_UpdateDisplayObject {
extern void* sPANoPowerExitPrompt_uValue_str;

void BSGFxObject_SetMemberString(void* target, const char* name, void* value);

class HUDPowerArmorLowBatterWarningText
{
public:
    void UpdateDisplayObject();
    uint8_t HUDComponentBase_IsWidgetDisplayEnabled();
    void HUDComponentBase_EnableWidgetDisplay();
    void HUDComponentBase_DisableWidgetDisplay();
    void HUDComponentBase_UpdateDisplayObject();

    char pad00[0x108];
    char member108[0x48];
    uint8_t warningShown;       // 0x150
};

void HUDPowerArmorLowBatterWarningText::UpdateDisplayObject()
{
    uint8_t wasShown = warningShown;
    if (wasShown != HUDComponentBase_IsWidgetDisplayEnabled())
    {
        if (wasShown)
        {
            BSGFxObject_SetMemberString(member108, "warningText", sPANoPowerExitPrompt_uValue_str);
            HUDComponentBase_EnableWidgetDisplay();
        }
        else
        {
            HUDComponentBase_DisableWidgetDisplay();
        }
    }
    HUDComponentBase_UpdateDisplayObject();
}
}   // namespace ns_HUDPowerArmorLowBatterWarningText_UpdateDisplayObject

// @f4 0x14127c640  game/interface/menus/HUDMenu.cpp:1638
namespace ns_HUDPowerArmorLowBatterWarningText_ProcessEvent {
struct HUDPowerArmorLowBatterWarningText
{
    uint32_t HUDPowerArmorLowBatterWarningText_ProcessEvent(const bool* value);

    uint8_t unk00[0x58];
    bool    flag; // 0x58
};

// Sets the flag from the value; always returns 0.
uint32_t HUDPowerArmorLowBatterWarningText::HUDPowerArmorLowBatterWarningText_ProcessEvent(const bool* arEvent)
{
    flag = *arEvent;
    return Continue;
}
}   // namespace ns_HUDPowerArmorLowBatterWarningText_ProcessEvent

// @f4 0x14127c650  game/interface/menus/HUDMenu.cpp:1023
namespace ns_HUDStealthMeter_ctor {
struct HUDStealthMeter
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xa0];
	unsigned int LastTextCRC;
};
extern void* HUDStealthMeter_vftable_BSGFxDisplayObject[];
void FlashStealth_ctor(HUDStealthMeter* apThis);
extern void* HUDStealthMeter_vftable_BSTEventSink[];

HUDStealthMeter* HUDStealthMeter_ctor(HUDStealthMeter* apThis)
{
	FlashStealth_ctor(apThis);
	apThis->pVtable = HUDStealthMeter_vftable_BSGFxDisplayObject;
	apThis->LastTextCRC = 0;
	apThis->pVtable50 = HUDStealthMeter_vftable_BSTEventSink;
	return apThis;
}
}   // namespace ns_HUDStealthMeter_ctor

// @f4 0x14127c690  game/interface/menus/HUDMenu.cpp:1028
extern void* HUDCRC32_HDT_SHOW_STEALTH_METER;
extern void* HUDCRC32_HDT_HIDE_STEALTH_METER;

const char* BSFixedStringCS_QString(const void* value);
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* result, const char* text, int mode, uint32_t seed);
bool HUDComponentBase_IsWidgetDisplayEnabled(void* obj);
void HUDComponentBase_EnableWidgetDisplay(void* obj);
void HUDComponentBase_DisableWidgetDisplay();
void FlashStealth_SetStealthMeterValues(void* obj, const char* text, float value, bool changed, uint8_t flag);

struct HUDDataBase
{
    uint8_t pad00[0x18];
    void* MessageType;
    uint8_t pad20[8];
    uint8_t pad28[0x14];
    uint8_t flag;
    uint8_t pad3D[0xB];
    float value;
};

struct HUDStealthMeter
{
    uint8_t pad00[0xF8];
    uint32_t LastTextCRC;

    bool ProcessHUDMessage(const HUDDataBase& arHUDDataBase);
};

// src: PC_PDB_2019 0x14127c690
bool HUDStealthMeter::ProcessHUDMessage(const HUDDataBase& arHUDDataBase)
{
    void* messageType = arHUDDataBase.MessageType;
    if (messageType == HUDCRC32_HDT_SHOW_STEALTH_METER)
    {
        uint32_t crc;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, BSFixedStringCS_QString((const uint8_t*)&arHUDDataBase + 0x28), BSCRC32::FORCE_CASE_NONE, 0);

        bool enabled = HUDComponentBase_IsWidgetDisplayEnabled(this);
        uint32_t oldCRC = LastTextCRC;
        bool changed;
        if (enabled && oldCRC == crc)
            changed = false;
        else
            changed = true;

        LastTextCRC = crc;
        HUDComponentBase_EnableWidgetDisplay(this);
        FlashStealth_SetStealthMeterValues(this, BSFixedStringCS_QString((const uint8_t*)&arHUDDataBase + 0x28), arHUDDataBase.value, changed, arHUDDataBase.flag);
        return true;
    }
    if (messageType == HUDCRC32_HDT_HIDE_STEALTH_METER)
    {
        HUDComponentBase_DisableWidgetDisplay();
        return true;
    }
    return false;
}

// @f4 0x14127c770  game/interface/menus/HUDMenu.cpp:1058
namespace ns_HUDLocationText_ctor {
extern "C" void FlashLocationText_ctor(void* self);
extern "C" void* HUDLocationText_vftable_BSGFxDisplayObject;
extern "C" void* HUDLocationText_vftable_BSTEventSink;

struct HUDLocationText {
    void* vtable;
    uint8_t unk08[0x48];
    void* vtable50;
    uint8_t unk58[0xb8];
    void* ThrottleA_pHead;
    void* ThrottleA_ppTail;
    void* ThrottleA_pCurr;
    void* ThrottleA_pAvail;
    void* ThrottleA_pCurrAddPos;
    void* ThrottleA_pCurrHeadPos;
    uint32_t ThrottleA_Size;
};

extern "C" HUDLocationText* HUDLocationText_ctor(HUDLocationText* self)
{
    FlashLocationText_ctor(self);
    self->vtable = &HUDLocationText_vftable_BSGFxDisplayObject;
    self->vtable50 = &HUDLocationText_vftable_BSTEventSink;
    void** p = &self->ThrottleA_pHead;
    p[0] = nullptr;
    p[1] = p;
    p[2] = nullptr;
    p[3] = nullptr;
    p[4] = nullptr;
    p[5] = nullptr;
    *reinterpret_cast<uint32_t*>(p + 6) = 0;
    return self;
}
}   // namespace ns_HUDLocationText_ctor

// @f4 0x14127cab0  game/interface/menus/HUDMenu.cpp:1649
extern "C" void FlashExplosiveIndicators_ctor(void* self);
extern "C" void BSTValueEventSink_ExplosiveIndicatorResultEvent_ctor(void* self);
extern "C" void* ExplosiveIndicators_vftable_BSGFxDisplayObject;
extern "C" void* ExplosiveIndicators_vftable_BSTEventSink;

extern "C" void* ExplosiveIndicators_ctor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FlashExplosiveIndicators_ctor(p);
    *reinterpret_cast<void**>(p) = &ExplosiveIndicators_vftable_BSGFxDisplayObject;
    *reinterpret_cast<void**>(p + 0x50) = &ExplosiveIndicators_vftable_BSTEventSink;
    BSTValueEventSink_ExplosiveIndicatorResultEvent_ctor(p + 0x110);
    return self;
}

// @f4 0x14127caf0  game/interface/menus/HUDMenu.cpp:1657
namespace ns_ExplosiveIndicators_UpdateDisplayObject {

// The HUD's shared base for its components.  src: modding community (CommonLibF4)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
	virtual void UpdateDisplayObject();   // 0x140a22b10

	uint64_t FadeOutTimer_StartTime;       // 0xB0
	uint64_t FadeOutTimer_EndTime;       // 0xB8
	bool     FadeOutTimer_IsActive;       // 0xC0
	uint64_t unkC8[4];    // 0xC8  the component's HUD modes
	float    fFadePerSecond;       // 0xE8
	float    eFadeState;       // 0xEC
	bool     bFlashElementsRegistered;       // 0xF0
	bool     bWidgetDisplayEnabled;       // 0xF1
	bool     DisplayWarningColor;       // 0xF2
};

// The base classes' destructors, which the shared header does not declare yet.
void BSTArrayBase_dtor(BSTArrayBase* base);               // 0x141b10fc0
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // 0x141b11250


// One directional hit indicator's data.

// The hit indicators the component currently holds.  src: PC_PDB_2019 (declaration of ProcessActiveExplosives)
class Unknown
	: public BSTArrayHeapAllocator, public BSTArrayBase {
public:
	Unknown() {}
	Unknown(const Unknown& other) throw();
};


// The HUD's directional hit indicators, before the results of a hit are known.
class FlashExplosiveIndicators : public HUDComponentBase {
protected:
	void ProcessActiveExplosives(const HUDExplosiveIndicatorDataArray& hits);   // 0x140b35790

	HUDExplosiveIndicatorDataArray m_activeHits;   // 0xF8
};

// The directional hit indicators: the hit data, and the last hit result.  src: PC_PDB_2019
class ExplosiveIndicators : public FlashExplosiveIndicators {
public:
	virtual void UpdateDisplayObject();   // 0x14127cc30

	uint8_t  unk110[0x8];                                 // 0x110  the last DirectionalHitIndicatorResultEvent
	Unknown m_indicatorData;  // 0x118
	bool     m_bIndicatorsChanged;                        // 0x130
	uint32_t unk134;                                      // 0x134
	bool     m_bShowIndicators;                           // 0x138
	uint32_t unk13C;                                      // 0x13C
	BSSpinLock m_lock;                                    // 0x140
};

static_assert(sizeof(HUDComponentBase) == 0xF8, "HUDComponentBase layout");
static_assert(sizeof(FlashExplosiveIndicators) == 0x110, "FlashExplosiveIndicators layout");
static_assert(sizeof(ExplosiveIndicators) == 0x148, "ExplosiveIndicators layout");

void HUDComponentBase_EnableWidgetDisplay(HUDComponentBase* component);   // shows the component's widget
void HUDComponentBase_DisableWidgetDisplay(HUDComponentBase* component);   // hides the component's widget

// The hit data one update carries: the array itself, whether it was copied out at all, and the
// indicator flag the update consumed.
struct ExplosiveUpdate {
	Unknown data;   // 0x00
	bool bHaveData;                             // 0x18
	__declspec(align(8)) bool bShow;            // 0x20
};

// src: PC_PDB_2019 0x14127cc30
void ExplosiveIndicators::UpdateDisplayObject()
{
	ExplosiveUpdate currentData;

	{
		BSAutoLock<BSSpinLock> lock(m_lock);

		currentData.bHaveData = false;
		if (m_bIndicatorsChanged) {
			new (&currentData.data) Unknown(m_indicatorData);
			currentData.bHaveData = true;
		}

		currentData.bShow = m_bShowIndicators;
		m_bShowIndicators = false;
	}

	if (currentData.bShow) {
		if (currentData.bHaveData) {
			HUDComponentBase_EnableWidgetDisplay(this);
			ProcessActiveExplosives(*reinterpret_cast<const HUDExplosiveIndicatorDataArray*>(&currentData.data));
		} else {
			HUDComponentBase_DisableWidgetDisplay(this);
		}
	}

	HUDComponentBase::UpdateDisplayObject();

	if (currentData.bHaveData) {
		if (currentData.data.data) {
			currentData.data.Deallocate();
			currentData.data.size = 0;
		}
		BSTArrayBase_dtor(&currentData.data);
		BSTArrayHeapAllocator_dtor(&currentData.data);
	}
}
}   // namespace ns_ExplosiveIndicators_UpdateDisplayObject

// @f4 0x14127cbf0  game/interface/menus/HUDMenu.cpp:1681
namespace ns_DirectionalHitIndicators_ctor {
struct Member110
{
	char data[0x8];
};

struct DirectionalHitIndicators
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xb8];
	Member110 CurrentDirectionalHitIndicatorResultEvent;
};
void FlashDirectionalHitIndicators_ctor(DirectionalHitIndicators* apThis);
extern void* DirectionalHitIndicators_vftable_BSGFxDisplayObject[];
extern void* DirectionalHitIndicators_vftable_BSTEventSink[];
void BSTValueEventSink_DirectionalHitIndicatorResultEvent_ctor(void* apThis);

DirectionalHitIndicators* DirectionalHitIndicators_ctor(DirectionalHitIndicators* apThis)
{
	FlashDirectionalHitIndicators_ctor(apThis);
	apThis->pVtable = DirectionalHitIndicators_vftable_BSGFxDisplayObject;
	apThis->pVtable50 = DirectionalHitIndicators_vftable_BSTEventSink;
	BSTValueEventSink_DirectionalHitIndicatorResultEvent_ctor(&apThis->CurrentDirectionalHitIndicatorResultEvent);
	return apThis;
}
}   // namespace ns_DirectionalHitIndicators_ctor

// @f4 0x14127cd30  game/interface/menus/HUDMenu.cpp:1710
namespace ns_HUDFlashLightWidget_ctor {
struct HUDFlashLightWidget;

struct Memberf8_Object
{
	char data[0x8];
};

struct HUDFlashLightWidget
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0xa0];
	Memberf8_Object ShowPipboyLightIndicator;
};

extern void* HUDFlashLightWidget_vftable_BSGFxDisplayObject[];
extern void* HUDFlashLightWidget_vftable_BSTEventSink[];
unsigned __int64 nsHUDModes_QFlashLightWidgetModesA();
void HUDComponentBase_ctor(HUDFlashLightWidget*, unsigned __int64, unsigned __int64, unsigned __int64);
void BSTValueEventSink_PipboyLightEvent_ctor(void*);

HUDFlashLightWidget* HUDFlashLightWidget_ctor(HUDFlashLightWidget* apThis, unsigned __int64 arFlashObject, unsigned __int64 apMemberName)
{
	unsigned __int64 flashLightWidgetModesA = nsHUDModes_QFlashLightWidgetModesA();
	unsigned __int64 v0 = flashLightWidgetModesA;
	HUDComponentBase_ctor(apThis, arFlashObject, apMemberName, v0);
	apThis->pVtable = HUDFlashLightWidget_vftable_BSGFxDisplayObject;
	apThis->pVtable50 = HUDFlashLightWidget_vftable_BSTEventSink;
	BSTValueEventSink_PipboyLightEvent_ctor(&apThis->ShowPipboyLightIndicator);
	return apThis;
}
}   // namespace ns_HUDFlashLightWidget_ctor

// @f4 0x14127cda0  game/interface/menus/HUDMenu.cpp:1715
namespace ns_HUDFlashLightWidget_UpdateDisplayObject {
struct BSSpinLock
{
    long OwningThread;
    volatile long depth;

    void Unlock()
    {
        const long held = depth;
        const long remaining = held - 1;
        if (remaining == 0)
        {
            OwningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, held);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

struct LockScope
{
    BSSpinLock* lock;

    void Enter(BSSpinLock* stateLock)
    {
        lock = stateLock;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Unlock();
    }
};

struct OptionalFlag
{
    bool value;
    bool available;

    OptionalFlag(const OptionalFlag& source) : available(false)
    {
        if (source.available)
        {
            new (&value) bool(source.value);
            available = true;
        }
    }
};

struct HUDPerkVaultBoy
{
    uint8_t menuState[0x100];
    OptionalFlag visibility;
    bool visibilityChanged;
    BSSpinLock lock;

    void HUDFlashLightWidget_UpdateDisplayObject();
};

void HUDComponentBase_EnableWidgetDisplay(HUDPerkVaultBoy* menu);
void HUDComponentBase_DisableWidgetDisplay(HUDPerkVaultBoy* menu);
void HUDComponentBase_UpdateDisplayObject(HUDPerkVaultBoy* menu);

void HUDPerkVaultBoy::HUDFlashLightWidget_UpdateDisplayObject()
{
    LockScope scope;
    scope.Enter(&lock);
    struct VisibilityChange
    {
        OptionalFlag visible;
        bool changed;
    };
    const VisibilityChange pipboyLightEvent = {visibility, visibilityChanged};

    visibilityChanged = false;
    scope.Leave();

    if (pipboyLightEvent.changed)
    {
        if (pipboyLightEvent.visible.available && pipboyLightEvent.visible.value)
            HUDComponentBase_EnableWidgetDisplay(this);
        else
            HUDComponentBase_DisableWidgetDisplay(this);
    }
    return HUDComponentBase_UpdateDisplayObject(this);
}
}   // namespace ns_HUDFlashLightWidget_UpdateDisplayObject

// @f4 0x14127ce70  game/ai/AIProcess.h:1380
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int HUDMenu_lambda_f600a51a_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x14127cea0  game/ai/AIProcess.h:1395
namespace ns_HUDMenu_lambda_e804d537_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int HUDMenu_lambda_e804d537_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_HUDMenu_lambda_e804d537_operator_call

// @f4 0x14127cec0  game/interface/menus/HUDMenu.cpp:203
namespace ns_QfHUD_HPDial {
extern int S20_HUDMenu;
extern unsigned char fHUD_HPDialStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_HPDial_fHUD_HPDialStr();

void* QfHUD_HPDial()
{
    if ((S20_HUDMenu & 1) == 0)
    {
        S20_HUDMenu = S20_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_HPDialStr, "fHUD_HPDial");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_HPDial_fHUD_HPDialStr);
    }
    return fHUD_HPDialStr;
}
}   // namespace ns_QfHUD_HPDial

// @f4 0x14127cf20  game/interface/menus/HUDMenu.cpp:204
namespace ns_QfHUD_PowerDial {
extern int S21_HUDMenu;
extern unsigned char fHUD_PowerDialStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_PowerDial_fHUD_PowerDialStr();

void* QfHUD_PowerDial()
{
    if ((S21_HUDMenu & 1) == 0)
    {
        S21_HUDMenu = S21_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_PowerDialStr, "fHUD_PowerDial");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_PowerDial_fHUD_PowerDialStr);
    }
    return fHUD_PowerDialStr;
}
}   // namespace ns_QfHUD_PowerDial

// @f4 0x14127cf80  game/interface/menus/HUDMenu.cpp:205
namespace ns_QfHUD_RadioDial {
extern int S22_HUDMenu;
extern unsigned char fHUD_RadioDialStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_RadioDial_fHUD_RadioDialStr();

void* QfHUD_RadioDial()
{
    if ((S22_HUDMenu & 1) == 0)
    {
        S22_HUDMenu = S22_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_RadioDialStr, "fHUD_RadioDial");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_RadioDial_fHUD_RadioDialStr);
    }
    return fHUD_RadioDialStr;
}
}   // namespace ns_QfHUD_RadioDial

// @f4 0x14127cfe0  game/interface/menus/HUDMenu.cpp:206
namespace ns_QfHUD_RadsDial {
extern int S23_HUDMenu;
extern unsigned char fHUD_RadsDialStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_RadsDial_fHUD_RadsDialStr();

void* QfHUD_RadsDial()
{
    if ((S23_HUDMenu & 1) == 0)
    {
        S23_HUDMenu = S23_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_RadsDialStr, "fHUD_RadsDial");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_RadsDial_fHUD_RadsDialStr);
    }
    return fHUD_RadsDialStr;
}
}   // namespace ns_QfHUD_RadsDial

// @f4 0x14127d040  game/interface/menus/HUDMenu.cpp:207
namespace ns_QfHUD_CompassDial {
extern int S24_HUDMenu;
extern unsigned char fHUD_CompassDialStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_CompassDial_fHUD_CompassDialStr();

void* QfHUD_CompassDial()
{
    if ((S24_HUDMenu & 1) == 0)
    {
        S24_HUDMenu = S24_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_CompassDialStr, "fHUD_CompassDial");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_CompassDial_fHUD_CompassDialStr);
    }
    return fHUD_CompassDialStr;
}
}   // namespace ns_QfHUD_CompassDial

// @f4 0x14127d0a0  game/interface/menus/HUDMenu.cpp:208
namespace ns_QfHUD_MaxPowerDial {
extern int S25_HUDMenu;
extern unsigned char fHUD_MaxPowerDialStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_MaxPowerDial_fHUD_MaxPowerDialStr();

void* QfHUD_MaxPowerDial()
{
    if ((S25_HUDMenu & 1) == 0)
    {
        S25_HUDMenu = S25_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_MaxPowerDialStr, "fHUD_MaxPowerDial");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_MaxPowerDial_fHUD_MaxPowerDialStr);
    }
    return fHUD_MaxPowerDialStr;
}
}   // namespace ns_QfHUD_MaxPowerDial

// @f4 0x14127d100  game/interface/menus/HUDMenu.cpp:209
namespace ns_QfHUD_FatigueDial {
extern int S26_HUDMenu;
extern unsigned char fHUD_FatigueDialStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_FatigueDial_fHUD_FatigueDialStr();

void* QfHUD_FatigueDial()
{
    if ((S26_HUDMenu & 1) == 0)
    {
        S26_HUDMenu = S26_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_FatigueDialStr, "fHUD_FatigueDial");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_FatigueDial_fHUD_FatigueDialStr);
    }
    return fHUD_FatigueDialStr;
}
}   // namespace ns_QfHUD_FatigueDial

// @f4 0x14127d160  game/interface/menus/HUDMenu.cpp:210
namespace ns_QfHUD_ClipCounterHunds {
extern int S27_HUDMenu;
extern unsigned char fHUD_ClipCounterHundsStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_ClipCounterHunds_fHUD_ClipCounterHundsStr();

void* QfHUD_ClipCounterHunds()
{
    if ((S27_HUDMenu & 1) == 0)
    {
        S27_HUDMenu = S27_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_ClipCounterHundsStr, "fHUD_ClipCounterHunds");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_ClipCounterHunds_fHUD_ClipCounterHundsStr);
    }
    return fHUD_ClipCounterHundsStr;
}
}   // namespace ns_QfHUD_ClipCounterHunds

// @f4 0x14127d1c0  game/interface/menus/HUDMenu.cpp:211
namespace ns_QfHUD_ClipCounterTens {
extern const char* fHUD_ClipCounterTensStr;
extern uint32_t S28_HUDMenu;
void BSFixedString_ctor_char(const char** string, const char* value);
void atexit_anonymous_namespace_QfHUD_ClipCounterTens_fHUD_ClipCounterTensStr();
int atexit_atonexit(void (*callback)());

// src: string fHUD_ClipCounterTens; REASONED returns the cached HUD number variable name.
const char** GetHudClipCounterTensName() {
    const uint32_t initialized = S28_HUDMenu;
    if ((initialized & 1) == 0) {
        S28_HUDMenu = initialized | 1;
        BSFixedString_ctor_char(&fHUD_ClipCounterTensStr, "fHUD_ClipCounterTens");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_ClipCounterTens_fHUD_ClipCounterTensStr);
    }
    return &fHUD_ClipCounterTensStr;
}
}   // namespace ns_QfHUD_ClipCounterTens

// @f4 0x14127d220  game/interface/menus/HUDMenu.cpp:212
namespace ns_QfHUD_ClipCounterOnes {
extern int S29_HUDMenu;
extern unsigned char fHUD_ClipCounterOnesStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_ClipCounterOnes_fHUD_ClipCounterOnesStr();

void* QfHUD_ClipCounterOnes()
{
    if ((S29_HUDMenu & 1) == 0)
    {
        S29_HUDMenu = S29_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_ClipCounterOnesStr, "fHUD_ClipCounterOnes");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_ClipCounterOnes_fHUD_ClipCounterOnesStr);
    }
    return fHUD_ClipCounterOnesStr;
}
}   // namespace ns_QfHUD_ClipCounterOnes

// @f4 0x14127d280  game/interface/menus/HUDMenu.cpp:213
namespace ns_QfHUD_AmmoCounterHunds {
extern int S30_HUDMenu;
extern unsigned char fHUD_AmmoCounterHundsStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_AmmoCounterHunds_fHUD_AmmoCounterHundsStr();

void* QfHUD_AmmoCounterHunds()
{
    if ((S30_HUDMenu & 1) == 0)
    {
        S30_HUDMenu = S30_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_AmmoCounterHundsStr, "fHUD_AmmoCounterHunds");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_AmmoCounterHunds_fHUD_AmmoCounterHundsStr);
    }
    return fHUD_AmmoCounterHundsStr;
}
}   // namespace ns_QfHUD_AmmoCounterHunds

// @f4 0x14127d2e0  game/interface/menus/HUDMenu.cpp:214
namespace ns_QfHUD_AmmoCounterTens {
extern int S31_HUDMenu;
extern unsigned char fHUD_AmmoCounterTensStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_AmmoCounterTens_fHUD_AmmoCounterTensStr();

void* QfHUD_AmmoCounterTens()
{
    if ((S31_HUDMenu & 1) == 0)
    {
        S31_HUDMenu = S31_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_AmmoCounterTensStr, "fHUD_AmmoCounterTens");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_AmmoCounterTens_fHUD_AmmoCounterTensStr);
    }
    return fHUD_AmmoCounterTensStr;
}
}   // namespace ns_QfHUD_AmmoCounterTens

// @f4 0x14127d340  game/interface/menus/HUDMenu.cpp:215
namespace ns_QfHUD_AmmoCounterOnes {
extern int S32_HUDMenu;
extern unsigned char fHUD_AmmoCounterOnesStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_AmmoCounterOnes_fHUD_AmmoCounterOnesStr();

void* QfHUD_AmmoCounterOnes()
{
    if ((S32_HUDMenu & 1) == 0)
    {
        S32_HUDMenu = S32_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_AmmoCounterOnesStr, "fHUD_AmmoCounterOnes");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_AmmoCounterOnes_fHUD_AmmoCounterOnesStr);
    }
    return fHUD_AmmoCounterOnesStr;
}
}   // namespace ns_QfHUD_AmmoCounterOnes

// @f4 0x14127d3a0  game/interface/menus/HUDMenu.cpp:216
namespace ns_QfHUD_RadsCounterTens {
extern int S33_HUDMenu;
extern unsigned char fHUD_RadsCounterTensStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_RadsCounterTens_fHUD_RadsCounterTensStr();

void* QfHUD_RadsCounterTens()
{
    if ((S33_HUDMenu & 1) == 0)
    {
        S33_HUDMenu = S33_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_RadsCounterTensStr, "fHUD_RadsCounterTens");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_RadsCounterTens_fHUD_RadsCounterTensStr);
    }
    return fHUD_RadsCounterTensStr;
}
}   // namespace ns_QfHUD_RadsCounterTens

// @f4 0x14127d400  game/interface/menus/HUDMenu.cpp:217
extern int S34_HUDMenu;
extern unsigned char fHUD_RadsCounterOnesStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_RadsCounterOnes_fHUD_RadsCounterOnesStr();

void* QfHUD_RadsCounterOnes()
{
    if ((S34_HUDMenu & 1) == 0)
    {
        S34_HUDMenu = S34_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_RadsCounterOnesStr, "fHUD_RadsCounterOnes");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_RadsCounterOnes_fHUD_RadsCounterOnesStr);
    }
    return fHUD_RadsCounterOnesStr;
}

// @f4 0x14127d460  game/interface/menus/HUDMenu.cpp:219
namespace ns_QfHUD_cArmLColor {
extern int S35_HUDMenu;
extern unsigned char fHUD_cArmLColorStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_cArmLColor_fHUD_cArmLColorStr();

void* QfHUD_cArmLColor()
{
    if ((S35_HUDMenu & 1) == 0)
    {
        S35_HUDMenu = S35_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_cArmLColorStr, "fHUD_cArmLColor");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cArmLColor_fHUD_cArmLColorStr);
    }
    return fHUD_cArmLColorStr;
}
}   // namespace ns_QfHUD_cArmLColor

// @f4 0x14127d4c0  game/interface/menus/HUDMenu.cpp:220
namespace ns_QfHUD_cArmLLamp {
extern int S36_HUDMenu;
extern unsigned char fHUD_cArmLLampStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_cArmLLamp_fHUD_cArmLLampStr();

void* QfHUD_cArmLLamp()
{
    if ((S36_HUDMenu & 1) == 0)
    {
        S36_HUDMenu = S36_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_cArmLLampStr, "fHUD_cArmLLamp");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cArmLLamp_fHUD_cArmLLampStr);
    }
    return fHUD_cArmLLampStr;
}
}   // namespace ns_QfHUD_cArmLLamp

// @f4 0x14127d520  game/interface/menus/HUDMenu.cpp:221
namespace ns_QfHUD_cArmRColor {
extern int S37_HUDMenu;
extern unsigned char fHUD_cArmRColorStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_cArmRColor_fHUD_cArmRColorStr();

void* QfHUD_cArmRColor()
{
    if ((S37_HUDMenu & 1) == 0)
    {
        S37_HUDMenu = S37_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_cArmRColorStr, "fHUD_cArmRColor");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cArmRColor_fHUD_cArmRColorStr);
    }
    return fHUD_cArmRColorStr;
}
}   // namespace ns_QfHUD_cArmRColor

// @f4 0x14127d580  game/interface/menus/HUDMenu.cpp:222
namespace ns_QfHUD_cArmRLamp {
extern int S38_HUDMenu;
extern unsigned char fHUD_cArmRLampStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_cArmRLamp_fHUD_cArmRLampStr();

void* QfHUD_cArmRLamp()
{
    if ((S38_HUDMenu & 1) == 0)
    {
        S38_HUDMenu = S38_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_cArmRLampStr, "fHUD_cArmRLamp");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cArmRLamp_fHUD_cArmRLampStr);
    }
    return fHUD_cArmRLampStr;
}
}   // namespace ns_QfHUD_cArmRLamp

// @f4 0x14127d5e0  game/interface/menus/HUDMenu.cpp:223
namespace ns_QfHUD_cHeadColor {
extern int S39_HUDMenu;
extern unsigned char fHUD_cHeadColorStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_cHeadColor_fHUD_cHeadColorStr();

void* QfHUD_cHeadColor()
{
    if ((S39_HUDMenu & 1) == 0)
    {
        S39_HUDMenu = S39_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_cHeadColorStr, "fHUD_cHeadColor");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cHeadColor_fHUD_cHeadColorStr);
    }
    return fHUD_cHeadColorStr;
}
}   // namespace ns_QfHUD_cHeadColor

// @f4 0x14127d640  game/interface/menus/HUDMenu.cpp:224
namespace ns_QfHUD_cHeadLamp {
extern int S40_HUDMenu;
extern unsigned char fHUD_cHeadLampStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_cHeadLamp_fHUD_cHeadLampStr();

void* QfHUD_cHeadLamp()
{
    if ((S40_HUDMenu & 1) == 0)
    {
        S40_HUDMenu = S40_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_cHeadLampStr, "fHUD_cHeadLamp");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cHeadLamp_fHUD_cHeadLampStr);
    }
    return fHUD_cHeadLampStr;
}
}   // namespace ns_QfHUD_cHeadLamp

// @f4 0x14127d6a0  game/interface/menus/HUDMenu.cpp:225
namespace ns_QfHUD_cLegLColor {
extern int S41_HUDMenu;
extern unsigned char fHUD_cLegLColorStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_cLegLColor_fHUD_cLegLColorStr();

void* QfHUD_cLegLColor()
{
    if ((S41_HUDMenu & 1) == 0)
    {
        S41_HUDMenu = S41_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_cLegLColorStr, "fHUD_cLegLColor");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cLegLColor_fHUD_cLegLColorStr);
    }
    return fHUD_cLegLColorStr;
}
}   // namespace ns_QfHUD_cLegLColor

// @f4 0x14127d700  game/interface/menus/HUDMenu.cpp:226
namespace ns_QfHUD_cLegLLamp {
extern int S42_HUDMenu;
extern unsigned char fHUD_cLegLLampStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_cLegLLamp_fHUD_cLegLLampStr();

void* QfHUD_cLegLLamp()
{
    if ((S42_HUDMenu & 1) == 0)
    {
        S42_HUDMenu = S42_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_cLegLLampStr, "fHUD_cLegLLamp");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cLegLLamp_fHUD_cLegLLampStr);
    }
    return fHUD_cLegLLampStr;
}
}   // namespace ns_QfHUD_cLegLLamp

// @f4 0x14127d760  game/interface/menus/HUDMenu.cpp:227
namespace ns_QfHUD_cLegRColor {
extern int S43_HUDMenu;
extern unsigned char fHUD_cLegRColorStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_cLegRColor_fHUD_cLegRColorStr();

void* QfHUD_cLegRColor()
{
    if ((S43_HUDMenu & 1) == 0)
    {
        S43_HUDMenu = S43_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_cLegRColorStr, "fHUD_cLegRColor");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cLegRColor_fHUD_cLegRColorStr);
    }
    return fHUD_cLegRColorStr;
}
}   // namespace ns_QfHUD_cLegRColor

// @f4 0x14127d7c0  game/interface/menus/HUDMenu.cpp:228
namespace ns_QfHUD_cLegRLamp {
// QfHUD_cLegRLamp: returns the type name string "fHUD_cLegRLamp", building the
// shared string on first use and scheduling its release at exit.

extern uint32_t S44_HUDMenu;
extern BSFixedString fHUD_cLegRLampStr;

BSFixedString* BSFixedString_ctor_char(BSFixedString* a_string, const char* a_text);
void atexit_anonymous_namespace_QfHUD_cLegRLamp_fHUD_cLegRLampStr();
int atexit_atonexit(void (*a_function)());

const BSFixedString* QfHUD_cLegRLamp()
{
    if (!(S44_HUDMenu & 1)) {
        S44_HUDMenu |= 1;
        BSFixedString_ctor_char(&fHUD_cLegRLampStr, "fHUD_cLegRLamp");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cLegRLamp_fHUD_cLegRLampStr);
    }
    return &fHUD_cLegRLampStr;
}
}   // namespace ns_QfHUD_cLegRLamp

// @f4 0x14127d820  game/interface/menus/HUDMenu.cpp:229
namespace ns_QfHUD_cTorsoColor {
extern int S45_HUDMenu;
extern unsigned char fHUD_cTorsoColorStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QfHUD_cTorsoColor_fHUD_cTorsoColorStr();

void* QfHUD_cTorsoColor()
{
    if ((S45_HUDMenu & 1) == 0)
    {
        S45_HUDMenu = S45_HUDMenu | 1;
        BSFixedString_ctor_char(fHUD_cTorsoColorStr, "fHUD_cTorsoColor");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cTorsoColor_fHUD_cTorsoColorStr);
    }
    return fHUD_cTorsoColorStr;
}
}   // namespace ns_QfHUD_cTorsoColor

// @f4 0x14127d880  game/interface/menus/HUDMenu.cpp:230
namespace ns_QfHUD_cTorsoLamp {

extern StringHandle fHUD_cTorsoLampStr;
extern uint32_t S46_HUDMenu;

void BSFixedString_ctor_char(StringHandle* string, const char* text);
void atexit_anonymous_namespace_QfHUD_cTorsoLamp_fHUD_cTorsoLampStr();
int atexit_atonexit(void (*cleanup)());

const StringHandle* QfHUD_cTorsoLamp()
{
    if (!(S46_HUDMenu & 1))
    {
        S46_HUDMenu |= 1;
        BSFixedString_ctor_char(&fHUD_cTorsoLampStr, "fHUD_cTorsoLamp");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cTorsoLamp_fHUD_cTorsoLampStr);
    }
    return &fHUD_cTorsoLampStr;
}
}   // namespace ns_QfHUD_cTorsoLamp

// @f4 0x14127d8e0  game/interface/menus/HUDMenu.cpp:232
namespace ns_QPowerArmorRenderer {
extern int S47_HUDMenu;
extern unsigned char PowerArmorRendererStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr();

void* QPowerArmorRenderer()
{
    if ((S47_HUDMenu & 1) == 0)
    {
        S47_HUDMenu = S47_HUDMenu | 1;
        BSFixedString_ctor_char(PowerArmorRendererStr, "PowerArmorRenderer");
        atexit_atonexit(atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr);
    }
    return PowerArmorRendererStr;
}
}   // namespace ns_QPowerArmorRenderer

// @f4 0x14127d940  game/interface/menus/HUDMenu.cpp:234
namespace ns_QHUDRainRenderer {
extern int S48_HUDMenu;
extern unsigned char HUDRainRendererStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_QHUDRainRenderer_HUDRainRendererStr();

void* QHUDRainRenderer()
{
    if ((S48_HUDMenu & 1) == 0)
    {
        S48_HUDMenu = S48_HUDMenu | 1;
        BSFixedString_ctor_char(HUDRainRendererStr, "HUDRainRenderer");
        atexit_atonexit(atexit_anonymous_namespace_QHUDRainRenderer_HUDRainRendererStr);
    }
    return HUDRainRendererStr;
}
}   // namespace ns_QHUDRainRenderer

// @f4 0x14127d9a0  game/interface/menus/HUDMenu.cpp:277
namespace ns_PowerArmorHUDUtils_InitPAHUDActorValuePointers {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" uint64_t PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue;
extern "C" uint64_t PowerArmorHUDUtils_powerArmorHUDStatusA_1_pActorValue;
extern "C" uint64_t PowerArmorHUDUtils_powerArmorHUDStatusA_2_pActorValue;
extern "C" uint64_t PowerArmorHUDUtils_powerArmorHUDStatusA_3_pActorValue;
extern "C" uint64_t PowerArmorHUDUtils_powerArmorHUDStatusA_4_pActorValue;
extern "C" uint64_t PowerArmorHUDUtils_powerArmorHUDStatusA_5_pActorValue;

extern "C" void PowerArmorHUDUtils_InitPAHUDActorValuePointers()
{
    uint8_t* p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_ActorValue_QInstance());
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue = *reinterpret_cast<uint64_t*>(p + 0x198);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_ActorValue_QInstance());
    PowerArmorHUDUtils_powerArmorHUDStatusA_1_pActorValue = *reinterpret_cast<uint64_t*>(p + 0x1A0);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_ActorValue_QInstance());
    PowerArmorHUDUtils_powerArmorHUDStatusA_2_pActorValue = *reinterpret_cast<uint64_t*>(p + 0x1A8);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_ActorValue_QInstance());
    PowerArmorHUDUtils_powerArmorHUDStatusA_3_pActorValue = *reinterpret_cast<uint64_t*>(p + 0x1B0);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_ActorValue_QInstance());
    PowerArmorHUDUtils_powerArmorHUDStatusA_4_pActorValue = *reinterpret_cast<uint64_t*>(p + 0x1B8);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_ActorValue_QInstance());
    PowerArmorHUDUtils_powerArmorHUDStatusA_5_pActorValue = *reinterpret_cast<uint64_t*>(p + 0x1C0);
}
}   // namespace ns_PowerArmorHUDUtils_InitPAHUDActorValuePointers

// @f4 0x14127da30  game/interface/menus/HUDMenu.cpp:315
namespace ns_PowerArmorHUDUtils_UpdateModStatusIndicator {
// src: PC_PDB_2019 0x14127da30

namespace PowerArmorHUDUtils { void UpdateModStatusIndicator(); }

struct Actor {
    virtual void vt00();
    virtual float GetVariable(const BSFixedString& arName);
};

struct LampHolder {
    char pad00[0x58];
    Actor sub;
};

struct IAnimationGraphManagerHolder {
    virtual void vt00();
    virtual void vt01();
    virtual void vt02();
    virtual void vt03();
    virtual void vt04();
    virtual void vt05();
    virtual void vt06();
    virtual void vt07();
    virtual void vt08();
    virtual void vt09();
    virtual void vt0A();
    virtual void vt0B();
    virtual void vt0C();
    virtual void vt0D();
    virtual void vt0E();
    virtual void vt0F();
    virtual void vt10();
    virtual void vt11();
    virtual void vt12();
    virtual bool GetGraphVariable(const BSFixedString& arName, float& arValue);
    bool SetGraphVariable(const BSFixedString& arName, float afValue);
};

struct ModIndicatorEntry {
    BSFixedString* pNameLamp;
    BSFixedString* pNameOld;
    BSFixedString* pNameNew;
    void* unk18;
};

extern ModIndicatorEntry PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[6];

extern LampHolder* pPlayer_2;

extern IAnimationGraphManagerHolder* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;

extern float fPowerArmorCriticalDamagePercent_uValue_str;

void PowerArmorHUDUtils::UpdateModStatusIndicator()
{
    for (uint32_t i = 0; i < 6; i++) {
        float percent = pPlayer_2->sub.GetVariable(*PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[i].pNameLamp);
        bool bValid = percent >= 0.0f && !(percent > 100.0f);

        float flamp = 0.0f;
        float fcolor = 0.0f;
        float flampOld = 0.0f;
        float fcolorOld = 0.0f;

        if (bValid) {
            if (percent > 0.0f) {
                flamp = 1.0f;
                if (!(percent >= fPowerArmorCriticalDamagePercent_uValue_str))
                    flampOld = 1.0f;
            }
        }

        BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->GetGraphVariable(*PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[i].pNameNew, fcolor);
        BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->GetGraphVariable(*PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[i].pNameOld, fcolorOld);

        BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->SetGraphVariable(*PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[i].pNameNew, flamp);
        BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry->SetGraphVariable(*PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[i].pNameOld, flampOld);
    }
}
}   // namespace ns_PowerArmorHUDUtils_UpdateModStatusIndicator

// @f4 0x14127dc50  game/interface/menus/HUDMenu.cpp:1188
namespace ns_PreloadPowerArmor_QEventSource {
extern "C" void BSTArrayHeapAllocator_ctor(void* object);
extern "C" void BSTArrayBase_ctor(void* object);
extern "C" int atexit_atonexit(void (*callback)());
extern "C" void atexit_PreloadPowerArmor_anonymous_namespace_QEventSource_evtSource();

extern "C" uint32_t evtSource_HUDMenu;
extern "C" uint32_t evtSource_mLock_uiLockCount;
extern "C" uint8_t evtSource_pSinksA_pBuffer_HUDMenu[];
extern "C" uint8_t evtSource_pSinksA_iSize_HUDMenu[];
extern "C" uint8_t evtSource_pPendingRegistersA_pBuffer_HUDMenu[];
extern "C" uint8_t evtSource_pPendingRegistersA_iSize_HUDMenu[];
extern "C" uint8_t evtSource_pPendingUnregistersA_pBuffer_HUDMenu[];
extern "C" uint8_t evtSource_pPendingUnregistersA_iSize_HUDMenu[];
extern "C" bool evtSource_cNotifying_HUDMenu;
extern "C" uint32_t S61_HUDMenu;

// The first word of the collection, viewed as a whole.  src: reasoned name
struct VolatileQword
{
    volatile uint64_t m_uiValue;
};

// The process-wide collection object returned to callers.  src: reasoned name
struct GlobalCollection
{
    uint64_t m_uiField00;      // 0x00
    uint8_t m_auArray1[0x18];  // 0x08
    uint8_t m_auArray2[0x18];  // 0x20
    uint8_t m_auArray3[0x18];  // 0x38
    bool m_bFlag;              // 0x50
};

// src: reasoned name — returns the collection, constructing it on first use.
GlobalCollection* GlobalCollection_Get()
{
    if ((S61_HUDMenu & 1) == 0)
    {
        S61_HUDMenu |= 1;

        evtSource_HUDMenu = 0;
        evtSource_mLock_uiLockCount = 0;
        (void)((VolatileQword*)&evtSource_HUDMenu)->m_uiValue;

        BSTArrayHeapAllocator_ctor(evtSource_pSinksA_pBuffer_HUDMenu);
        BSTArrayBase_ctor(evtSource_pSinksA_iSize_HUDMenu);
        BSTArrayHeapAllocator_ctor(evtSource_pPendingRegistersA_pBuffer_HUDMenu);
        BSTArrayBase_ctor(evtSource_pPendingRegistersA_iSize_HUDMenu);
        BSTArrayHeapAllocator_ctor(evtSource_pPendingUnregistersA_pBuffer_HUDMenu);
        BSTArrayBase_ctor(evtSource_pPendingUnregistersA_iSize_HUDMenu);

        evtSource_cNotifying_HUDMenu = false;
        atexit_atonexit(atexit_PreloadPowerArmor_anonymous_namespace_QEventSource_evtSource);
    }

    return (GlobalCollection*)&evtSource_HUDMenu;
}
}   // namespace ns_PreloadPowerArmor_QEventSource

// @f4 0x14127dcf0  game/interface/menus/HUDMenu.cpp:1189
namespace ns_ExitPowerArmor_QEventSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S62_HUDMenu;
extern EventSource evtSource_HUDMenu_2;
void atexit_ExitPowerArmor_anonymous_namespace_QEventSource_evtSource();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* ExitPowerArmor_QEventSource()
{
	if (!(S62_HUDMenu & 1))
	{
		S62_HUDMenu |= 1;
		evtSource_HUDMenu_2.kLock.owningThread = 0;
		evtSource_HUDMenu_2.kLock.lockCount = 0;
		(void)evtSource_HUDMenu_2.kLock;
		InitArray(&evtSource_HUDMenu_2.kSinks);
		InitArray(&evtSource_HUDMenu_2.kPendingRegister);
		InitArray(&evtSource_HUDMenu_2.kPendingUnregister);
		evtSource_HUDMenu_2.ucNotifying = 0;
		atexit_atonexit(atexit_ExitPowerArmor_anonymous_namespace_QEventSource_evtSource);
	}
	return &evtSource_HUDMenu_2;
}
}   // namespace ns_ExitPowerArmor_QEventSource

// @f4 0x14127dda0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool HUDMenu_lambda_a7986579_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x14127de20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDMenu_lambda_38394bd2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool HUDMenu_lambda_38394bd2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_HUDMenu_lambda_38394bd2_operator_call

// @f4 0x14127deb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMenu_lambda_2dd11a3b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDMenu_lambda_2dd11a3b_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDMenu_lambda_2dd11a3b_operator_call

// @f4 0x14127df00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMenu_lambda_2dd11a3b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDMenu_lambda_2dd11a3b_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_HUDMenu_lambda_2dd11a3b_helper_func_cdecl

// @f4 0x14127df80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMenu_lambda_859ee5d4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDMenu_lambda_859ee5d4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDMenu_lambda_859ee5d4_operator_call

// @f4 0x14127dfa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDMenu_lambda_859ee5d4_helper_func_cdecl {
struct Manager {
    void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* item);
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

// Hands the item to the manager; always returns true.
bool HUDMenu_lambda_859ee5d4_helper_func_cdecl(void* aHandle)
{
    BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(aHandle);
    return true;
}
}   // namespace ns_HUDMenu_lambda_859ee5d4_helper_func_cdecl

// @f4 0x14127e010  game/ai/AIProcess.h:1441
namespace ns_HUDMenu_lambda_b37a0710_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int HUDMenu_lambda_b37a0710_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_HUDMenu_lambda_b37a0710_operator_call

// @f4 0x14127e050  game/ai/AIProcess.h:1453
namespace ns_HUDMenu_lambda_481cd4d1_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int HUDMenu_lambda_481cd4d1_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_HUDMenu_lambda_481cd4d1_operator_call

// @f4 0x14127e090  game/ai/AIProcess.h:1441
namespace ns_HUDMenu_lambda_55fe4a42_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t HUDMenu_lambda_55fe4a42_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_HUDMenu_lambda_55fe4a42_operator_call

// @f4 0x14127e0c0  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Add_HUDComponentBase {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Add_HUDComponentBase(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_BSGFxShaderFXTarget_BSTArrayHeapAllocator_Add_HUDComponentBase

// @f4 0x14127e420  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_FlashHitIndicator {
struct OwnerObj {
    uint64_t unk00;
    uint64_t unk08;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* FlashHitIndicator_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct ContainerObj {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void AddItem(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void ContainerObj::AddItem(void* apMemberName) {
    void* ownerSub = &owner88->unk08;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xf8, 0, false);
    ItemBase* item = mem ? FlashHitIndicator_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_FlashHitIndicator

// @f4 0x14127e580  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_FlashVaultBoyCondition {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* FlashVaultBoyCondition_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_FlashVaultBoyCondition(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_FlashVaultBoyCondition(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x168, 0, false);
    ItemBase* item = mem ? FlashVaultBoyCondition_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_FlashVaultBoyCondition

// @f4 0x14127e6e0  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDActionPointMeter {
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);

template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t field_04;
    void* data;
    char localBuffer[Size - 8];

    void* Data() { return (capacity & 0x80000000) ? &data : data; }
};

struct BSGFxShaderFXTarget {
    char field_00[8];
    char field_08[1];
};

class HUDComponentBase {
public:
    virtual void* Destroy(uint32_t flags);
};

HUDComponentBase* HUDActionPointMeter_ctor(void* memory, void* parentField, void* arg);

struct IndicatorArray {
    BSTSmallArrayHeapAllocator<256> allocator;
    BSTArrayBase base;
};

struct ActiveArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct HUDMenu {
    char field_00[0x70];
    ActiveArray ShaderFXObjectsA;
    BSGFxShaderFXTarget* pFilterHolder;
    char field_90[0x60];
    IndicatorArray HUDObjectsA;
    void AddHUDObject(void* arg);
};

void HUDMenu::AddHUDObject(void* apMemberName)
{
    void* parentField = pFilterHolder->field_08;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x4e0, 0, false);
    HUDComponentBase* indicator = memory ? HUDActionPointMeter_ctor(memory, parentField, apMemberName) : 0;

    IndicatorArray& list = HUDObjectsA;
    uint32_t index = list.base.AddUninitialized(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256> >(&list.allocator), list.allocator.capacity & 0x7fffffff, 8);
    HUDComponentBase** slot = &static_cast<HUDComponentBase**>(list.allocator.Data())[index];
    if (slot) {
        *slot = indicator;
    } else if (indicator) {
        indicator->Destroy(1);
    }
    HUDComponentBase* last = static_cast<HUDComponentBase**>(list.allocator.Data())[list.base.size - 1];

    ActiveArray& active = ShaderFXObjectsA;
    uint32_t activeIndex = active.base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&active.allocator), active.allocator.capacity, 8);
    if (activeIndex != 0xFFFFFFFF) {
        HUDComponentBase** activeSlot = &static_cast<HUDComponentBase**>(active.allocator.data)[activeIndex];
        if (activeSlot) {
            *activeSlot = last;
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDActionPointMeter

// @f4 0x14127e840  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDActiveEffectsDisplay {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDActiveEffectsDisplay_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDActiveEffectsDisplay(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDActiveEffectsDisplay(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x218, 0, false);
    ItemBase* item = mem ? HUDActiveEffectsDisplay_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDActiveEffectsDisplay

// @f4 0x14127e9a0  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDAmmoCounter {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDAmmoCounter_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDAmmoCounter(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDAmmoCounter(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x230, 0, false);
    ItemBase* item = mem ? HUDAmmoCounter_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDAmmoCounter

// @f4 0x14127eb00  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDCompass {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDCompass_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDCompass(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDCompass(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x588, 0, false);
    ItemBase* item = mem ? HUDCompass_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDCompass

// @f4 0x14127ec60  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDCriticalMeter {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDCriticalMeter_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDCriticalMeter(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDCriticalMeter(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x3e0, 0, false);
    ItemBase* item = mem ? HUDCriticalMeter_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDCriticalMeter

// @f4 0x14127edc0  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDCrosshair {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDCrosshair_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDCrosshair(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDCrosshair(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x630, 0, false);
    ItemBase* item = mem ? HUDCrosshair_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDCrosshair

// @f4 0x14127ef20  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDEnemyHealthMeter {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDEnemyHealthMeter_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDEnemyHealthMeter(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDEnemyHealthMeter(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x4d0, 0, false);
    ItemBase* item = mem ? HUDEnemyHealthMeter_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDEnemyHealthMeter

// @f4 0x14127f080  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDExperienceMeter {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDExperienceMeter_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDExperienceMeter(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDExperienceMeter(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x3e8, 0, false);
    ItemBase* item = mem ? HUDExperienceMeter_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDExperienceMeter

// @f4 0x14127f1e0  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDExplosiveAmmoCounter {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDExplosiveAmmoCounter_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDExplosiveAmmoCounter(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDExplosiveAmmoCounter(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1b0, 0, false);
    ItemBase* item = mem ? HUDExplosiveAmmoCounter_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDExplosiveAmmoCounter

// @f4 0x14127f340  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDFatigueWarning {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDFatigueWarning_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDFatigueWarning(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDFatigueWarning(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x288, 0, false);
    ItemBase* item = mem ? HUDFatigueWarning_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDFatigueWarning

// @f4 0x14127f4a0  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDFlashLightWidget {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern uint64_t HUDFlashLightWidget_vftable_BSGFxDisplayObject;
extern uint64_t HUDFlashLightWidget_vftable_BSTEventSink;
extern uint64_t BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable;
extern uint64_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);

struct InitParams {
    uint8_t unk00;
};

struct BSGFxShaderFXTarget {
    uint64_t unk00;
    uint64_t pObjectInterface;
};

struct Widget {
    void* vtable;
    uint8_t unk08[0x48];
    void* colorSinkVtable;
    uint8_t unk58[0xa0];
    uint8_t lightSink;
    uint8_t unkF9[0x17];
};

const InitParams& nsHUDModes_QFlashLightWidgetModesA();
void HUDComponentBase_ctor(Widget* component, const uint64_t* value, const char* name,
                   const InitParams& params);
void BSTValueEventSink_PipboyLightEvent_ctor(void* sink);

struct FunctorLocal {
    void* vtable;
    void* allocator;
};

struct SmallArray {
    uint32_t capacity : 31;
    uint32_t inlineStorage : 1;
    uint8_t unk04[4];
    Widget** data;
    uint8_t unk10[0xf8];
    BSTArrayBase base;
};

struct HeapArray {
    Widget** data;
    uint32_t capacity;
    uint8_t unk0c[4];
    BSTArrayBase base;
};

static inline Widget** GetSmallData(SmallArray* array)
{
    return array->inlineStorage
        ? reinterpret_cast<Widget**>(&array->data)
        : array->data;
}

static inline void ReleaseWidget(Widget* widget)
{
    typedef void (*ReleaseFn)(Widget*, int);
    ((ReleaseFn*)widget->vtable)[0](widget, 1);
}

class HUDMenu {
    template <class T> void AddHUDObject(char const* apMemberName);

public:
    uint8_t m_00[0x70];
    HeapArray m_HUDObjects;          // +0x70
    BSGFxShaderFXTarget* m_pValue;        // +0x88
    uint8_t m_90[0x60];
    SmallArray m_HUDObjects2;        // +0xf0
};

class HUDFlashLightWidget;

// src: PC_PDB_2019 0x14127f4a0
template <class T>
void HUDMenu::AddHUDObject(char const* apMemberName)
{
    uint64_t* pValue = &m_pValue->pObjectInterface;
    const char* objectName = apMemberName;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Widget* widget =
        (Widget*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x110, 0, false);
    if (widget)
    {
        const InitParams& params = nsHUDModes_QFlashLightWidgetModesA();
        HUDComponentBase_ctor(widget, pValue, objectName, params);
        widget->vtable = &HUDFlashLightWidget_vftable_BSGFxDisplayObject;
        widget->colorSinkVtable = &HUDFlashLightWidget_vftable_BSTEventSink;
        BSTValueEventSink_PipboyLightEvent_ctor(&widget->lightSink);
    }
    else
        widget = 0;

    SmallArray* widgets = &m_HUDObjects2;
    FunctorLocal functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable;
    functor.allocator = widgets;
    uint32_t index = widgets->base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
        widgets->capacity, 8);

    Widget** slot = &GetSmallData(widgets)[index];
    if (slot)
        *slot = widget;
    else if (widget)
        ReleaseWidget(widget);

    Widget* lastWidget = GetSmallData(widgets)[widgets->base.size - 1];
    HeapArray* objects = &m_HUDObjects;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = objects;
    uint32_t secondIndex = objects->base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
        objects->capacity, 8);
    if (secondIndex != 0xFFFFFFFF)
    {
        Widget** secondSlot = &objects->data[secondIndex];
        if (secondSlot)
            *secondSlot = lastWidget;
    }
}

template void HUDMenu::AddHUDObject<HUDFlashLightWidget>(char const* apMemberName);
}   // namespace ns_HUDMenu_AddHUDObject_HUDFlashLightWidget

// @f4 0x14127f620  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDFloatingQuestMarkers {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDFloatingQuestMarkers_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDFloatingQuestMarkers(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDFloatingQuestMarkers(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x118, 0, false);
    ItemBase* item = mem ? HUDFloatingQuestMarkers_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDFloatingQuestMarkers

// @f4 0x14127f910  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDMessages {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDMessages_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDMessages(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDMessages(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1e0, 0, false);
    ItemBase* item = mem ? HUDMessages_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDMessages

// @f4 0x14127fa70  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDObjectiveUpdates {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDObjectiveUpdates_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDObjectiveUpdates(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDObjectiveUpdates(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x270, 0, false);
    ItemBase* item = mem ? HUDObjectiveUpdates_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDObjectiveUpdates

// @f4 0x14127fbd0  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDPerkVaultBoy {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDPerkVaultBoy_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDPerkVaultBoy(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDPerkVaultBoy(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x150, 0, false);
    ItemBase* item = mem ? HUDPerkVaultBoy_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDPerkVaultBoy

// @f4 0x14127fd30  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDPlayerHealthMeter {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDPlayerHealthMeter_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDPlayerHealthMeter(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDPlayerHealthMeter(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x4f0, 0, false);
    ItemBase* item = mem ? HUDPlayerHealthMeter_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDPlayerHealthMeter

// @f4 0x14127fe90  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDPowerArmorLowBatterWarningText {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDPowerArmorLowBatterWarningText_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDPowerArmorLowBatterWarningText(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDPowerArmorLowBatterWarningText(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x158, 0, false);
    ItemBase* item = mem ? HUDPowerArmorLowBatterWarningText_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDPowerArmorLowBatterWarningText

// @f4 0x14127fff0  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDQuestUpdates {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDQuestUpdates_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDQuestUpdates(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDQuestUpdates(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x288, 0, false);
    ItemBase* item = mem ? HUDQuestUpdates_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDQuestUpdates

// @f4 0x141280150  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDQuestVaultBoy {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDQuestVaultBoy_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDQuestVaultBoy(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDQuestVaultBoy(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x128, 0, false);
    ItemBase* item = mem ? HUDQuestVaultBoy_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDQuestVaultBoy

// @f4 0x1412802b0  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDQuickContainer {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDQuickContainer_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDQuickContainer(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDQuickContainer(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x7f8, 0, false);
    ItemBase* item = mem ? HUDQuickContainer_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDQuickContainer

// @f4 0x141280410  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDRadiationMeter {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDRadiationMeter_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDRadiationMeter(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDRadiationMeter(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x360, 0, false);
    ItemBase* item = mem ? HUDRadiationMeter_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDRadiationMeter

// @f4 0x141280570  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDRollover {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDRollover_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDRollover(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDRollover(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x5a8, 0, false);
    ItemBase* item = mem ? HUDRollover_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDRollover

// @f4 0x141280850  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDSubtitleText {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDSubtitleText_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDSubtitleText(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDSubtitleText(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x2d0, 0, false);
    ItemBase* item = mem ? HUDSubtitleText_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDSubtitleText

// @f4 0x1412809b0  game/interface/menus/HUDMenu.h:116
namespace ns_HUDMenu_AddHUDObject_HUDTutorialText {
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t pad04;
    union {
        void* data;
        uint8_t local[N];
    };
};

template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<N> alloc;
    BSTArrayBase base;

    T* Data() {
        return (alloc.capacity & 0x80000000u) ? (T*)alloc.local : (T*)alloc.data;
    }
};

template <class T>
struct BSTArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern "C" {
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void* MemoryManager_Allocate(void* mm, size_t size, uint32_t align, bool zero);
ItemBase* HUDTutorialText_ctor(void* mem, void* ownerSub, void* arg);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

struct HUDMenu {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MenuObj_pObjectInterface;
    uint64_t unk28;
    uint64_t MenuObj_mValue;
    uint64_t MenuObj_DataAux;
    uint64_t pUIMovie;
    uint64_t CustomRendererName;
    uint64_t MenuName;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<ItemBase*> arr70;
    OwnerObj* owner;
    uint64_t pButtonHintBar_mc;
    uint64_t CachedColorFXInfosA_pBuffer;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t CachedBackgroundFXInfosA_pBuffer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t CachedQuadsLock;
    uint64_t MenuHUDMode_AlignedBuffer;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    BSTSmallArray<ItemBase*, 256> smallArrF0;

    void HUDMenu_AddHUDObject_HUDTutorialText(void* arg); // src: reasoned name (BSTSmallArray/BSTArray item append)
};

void HUDMenu::HUDMenu_AddHUDObject_HUDTutorialText(void* apMemberName) {
    void* ownerSub = &owner->sub;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x120, 0, false);
    ItemBase* item = mem ? HUDTutorialText_ctor(mem, ownerSub, apMemberName) : 0;

    BSTSmallArray<ItemBase*, 256>* smallArr = &smallArrF0;
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>> f1(&smallArr->alloc);
        uint32_t idx1 = smallArr->base.AddUninitialized(f1, smallArr->alloc.capacity & 0x7fffffffu, sizeof(ItemBase*));
        ItemBase** slot1 = &smallArr->Data()[idx1];
        if (slot1) {
            *slot1 = item;
        } else if (item) {
            item->Delete(1);
        }
    }
    ItemBase* back = smallArr->Data()[smallArr->base.size - 1];
    BSTArray<ItemBase*>* arr = &arr70;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f2(&arr->alloc);
        uint32_t idx2 = arr->base.AddUninitialized(f2, arr->alloc.capacity, sizeof(ItemBase*));
        if (idx2 != (uint32_t)-1) {
            ItemBase** slot2 = &((ItemBase**)arr->alloc.data)[idx2];
            if (slot2) {
                *slot2 = back;
            }
        }
    }
}
}   // namespace ns_HUDMenu_AddHUDObject_HUDTutorialText

// @f4 0x141280c00  bscore/BSTArray.inl:1352
namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_ConstructItems_HUDModeType {
// A fixed string handle: one pointer to the interned string data.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& rhs);

    void* data;
};

// The block an array of fixed strings lives in.
struct FixedStringArray {
    BSFixedString* data;
};

// Constructs count strings at data[index], copying each one from value.
void BSTArray_HUDModeType_BSTArrayHeapAllocator_ConstructItems_HUDModeType(FixedStringArray* array, uint32_t aiStartIndex, uint32_t aiCount, const BSFixedString& aP0)
{
    BSFixedString* slot = array->data + aiStartIndex;
    if (aiCount == 0)
        return;

    uint64_t remaining = aiCount;
    do {
        if (slot)
            slot->BSFixedString::BSFixedString(aP0);
        ++slot;
    } while (--remaining);
}
}   // namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_ConstructItems_HUDModeType

// @f4 0x141280cb0  bscore/bstarrayalg.h:197
namespace ns_Find_ExitPowerArmor_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ExitPowerArmor_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ExitPowerArmor_Event_ArrayEqualFunctor

// @f4 0x141280d00  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ExitPowerArmor_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ExitPowerArmor_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ExitPowerArmor_Event

// @f4 0x141280d50  bscore/bstarrayalg.h:197
namespace ns_Find_PreloadPowerArmor_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_PreloadPowerArmor_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PreloadPowerArmor_Event_ArrayEqualFunctor

// @f4 0x141280da0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PreloadPowerArmor_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PreloadPowerArmor_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PreloadPowerArmor_Event

// @f4 0x141280df0  bscore/bstarrayalg.h:197
namespace ns_Find_PowerArmorLightData_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_PowerArmorLightData_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PowerArmorLightData_ArrayEqualFunctor

// @f4 0x141280e40  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PowerArmorLightData {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PowerArmorLightData(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PowerArmorLightData

// @f4 0x141280e90  bscore/bstarrayalg.h:197
namespace ns_Find_RequestHUDModesEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_RequestHUDModesEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_RequestHUDModesEvent_ArrayEqualFunctor

// @f4 0x141280ee0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_RequestHUDModesEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_RequestHUDModesEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_RequestHUDModesEvent

// @f4 0x141280f30  bscore/bstarrayalg.h:197
namespace ns_Find_BSTValueRequestEvent_PipboyLightEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTValueRequestEvent_PipboyLightEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTValueRequestEvent_PipboyLightEvent_ArrayEqualFunctor

// @f4 0x141280f80  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PipboyLightEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_BSTValueRequestEvent_PipboyLightEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTValueRequestEvent_PipboyLightEvent

// @f4 0x141280fd0  bscore/BSTObjectArena.h:433
namespace ns_BSTObjectArena_ForEach_lambda_84043e36 {
// src: PC_PDB_2019 0x141280fd0
// BSContainer::ForEachResult BSTObjectArena<ThrottleMessageData,BSTObjectArenaHeapAlloc,8>::ForEach<lambda>(lambda&)
// const (Game/Interface/Menus/HUDMenu.cpp): visits the queued throttle messages in order (pages of 8) until the
// functor stops; the lambda here flags whether a message with the given key is queued.

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (ThrottleMessageData, reduced)
struct ThrottleMessageData
{
    const void* pKey;   // 00
    char unk08[0x10];
};


// src: PC_PDB_2019 (BSTObjectArena<T, Alloc, N>)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T Objects[N];
        Page* pNext;
    };

    template <class F>
    BSContainer::ForEachResult ForEach(F& aFunctor) const
    {
        Page* page = pHead;
        const T* item = (const T*)pCurrHeadPos;
        const T* pageEnd = page->Objects + N;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        unsigned int count = Size;
        while (count--) {
            if (result != BSContainer::kContinue)
                break;
            result = aFunctor(*item);
            ++item;
            if (item >= pageEnd) {
                page = page->pNext;
                if (page) {
                    item = page->Objects;
                    pageEnd = page->Objects + N;
                }
            }
        }
        return result;
    }

    Page* pHead;           // 00
    Page** ppTail;         // 08
    Page* pCurr;           // 10
    Page* pAvail;          // 18
    char* pCurrAddPos;     // 20
    char* pCurrHeadPos;    // 28
    unsigned int Size;     // 30
};

// The HUDMenu lambda: records whether the message with the captured key is queued.
struct FindKeyLambda
{
    BSContainer::ForEachResult operator()(const ThrottleMessageData& data)
    {
        *found = data.pKey == *key;
        return *found ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool* found;           // 00
    const void* const* key; // 08
};

template BSContainer::ForEachResult
BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8>::ForEach<FindKeyLambda>(
    FindKeyLambda& aFunctor) const;
}   // namespace ns_BSTObjectArena_ForEach_lambda_84043e36

// @f4 0x1412810c0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_PowerArmorLightData {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_PowerArmorLightData[];
extern void* BSTSingletonSDMBase_pinstanceS_PowerArmorLightData;
void* BSTGlobalEvent_EventSource_PowerArmorLightData_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_PowerArmorLightData(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_PowerArmorLightData == 0)
    {
        BSTSingletonSDMBase_pinstanceS_PowerArmorLightData = BSTGlobalEvent_EventSource_PowerArmorLightData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_PowerArmorLightData, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_PowerArmorLightData

// @f4 0x1412810f0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_RequestHUDModesEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_RequestHUDModesEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;
void* BSTGlobalEvent_EventSource_RequestHUDModesEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_RequestHUDModesEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent = BSTGlobalEvent_EventSource_RequestHUDModesEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_RequestHUDModesEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_RequestHUDModesEvent

// @f4 0x141281120  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PipboyLightEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PipboyLightEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent;
void* BSTGlobalEvent_EventSource_BSTValueRequestEvent_PipboyLightEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PipboyLightEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent = BSTGlobalEvent_EventSource_BSTValueRequestEvent_PipboyLightEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PipboyLightEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSTValueRequestEvent_PipboyLightEvent

// @f4 0x141281150  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_PowerArmorLightData {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_PowerArmorLightData[];
extern void* BSTSingletonSDMBase_pinstanceS_PowerArmorLightData;
void* BSTGlobalEvent_EventSource_PowerArmorLightData_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_PowerArmorLightData(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_PowerArmorLightData == 0)
    {
        BSTSingletonSDMBase_pinstanceS_PowerArmorLightData = BSTGlobalEvent_EventSource_PowerArmorLightData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_PowerArmorLightData, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_PowerArmorLightData

// @f4 0x141281180  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_RequestHUDModesEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_RequestHUDModesEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;
void* BSTGlobalEvent_EventSource_RequestHUDModesEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_RequestHUDModesEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent = BSTGlobalEvent_EventSource_RequestHUDModesEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_RequestHUDModesEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_RequestHUDModesEvent

// @f4 0x1412811b0  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PipboyLightEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PipboyLightEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent;
void* BSTGlobalEvent_EventSource_BSTValueRequestEvent_PipboyLightEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PipboyLightEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent = BSTGlobalEvent_EventSource_BSTValueRequestEvent_PipboyLightEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PipboyLightEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSTValueRequestEvent_PipboyLightEvent

// @f4 0x1412811e0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ExitPowerArmor_Event_ArrayEqualFunctor {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ExitPowerArmor::Event>*, BSTEventSink<ExitPowerArmor::Event>*>: tells whether two items are the same.
struct BSTEventSinkExitPowerArmor_EventEqualFunctor {
    bool operator()(const BSTEventSinkExitPowerArmor_Event* a, const BSTEventSinkExitPowerArmor_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkExitPowerArmor_EventPtrArray& arArray, BSTEventSinkExitPowerArmor_Event*& arValue, BSTEventSinkExitPowerArmor_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkExitPowerArmor_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ExitPowerArmor_Event_ArrayEqualFunctor

// @f4 0x141281240  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ExitPowerArmor_Event {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkExitPowerArmor_EventPtrArray& arArray, BSTEventSinkExitPowerArmor_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkExitPowerArmor_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ExitPowerArmor_Event

// @f4 0x1412812a0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PreloadPowerArmor_Event_ArrayEqualFunctor {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PreloadPowerArmor::Event>*, BSTEventSink<PreloadPowerArmor::Event>*>: tells whether two items are the same.
struct BSTEventSinkPreloadPowerArmor_EventEqualFunctor {
    bool operator()(const BSTEventSinkPreloadPowerArmor_Event* a, const BSTEventSinkPreloadPowerArmor_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPreloadPowerArmor_EventPtrArray& arArray, BSTEventSinkPreloadPowerArmor_Event*& arValue, BSTEventSinkPreloadPowerArmor_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPreloadPowerArmor_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PreloadPowerArmor_Event_ArrayEqualFunctor

// @f4 0x141281300  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PreloadPowerArmor_Event {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPreloadPowerArmor_EventPtrArray& arArray, BSTEventSinkPreloadPowerArmor_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPreloadPowerArmor_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PreloadPowerArmor_Event

// @f4 0x141281360  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PowerArmorLightData_ArrayEqualFunctor {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PowerArmorLightData>*, BSTEventSink<PowerArmorLightData>*>: tells whether two items are the same.
struct BSTEventSinkPowerArmorLightDataEqualFunctor {
    bool operator()(const BSTEventSinkPowerArmorLightData* a, const BSTEventSinkPowerArmorLightData* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPowerArmorLightDataPtrArray& arArray, BSTEventSinkPowerArmorLightData*& arValue, BSTEventSinkPowerArmorLightDataEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPowerArmorLightData**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PowerArmorLightData_ArrayEqualFunctor

// @f4 0x1412813c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PowerArmorLightData {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPowerArmorLightDataPtrArray& arArray, BSTEventSinkPowerArmorLightData*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPowerArmorLightData**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PowerArmorLightData

// @f4 0x141281420  bscore/bstarrayalg.h:305
namespace ns_IsInArray_RequestHUDModesEvent_ArrayEqualFunctor {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RequestHUDModesEvent>*, BSTEventSink<RequestHUDModesEvent>*>: tells whether two items are the same.
struct BSTEventSinkRequestHUDModesEventEqualFunctor {
    bool operator()(const BSTEventSinkRequestHUDModesEvent* a, const BSTEventSinkRequestHUDModesEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRequestHUDModesEventPtrArray& arArray, BSTEventSinkRequestHUDModesEvent*& arValue, BSTEventSinkRequestHUDModesEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkRequestHUDModesEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_RequestHUDModesEvent_ArrayEqualFunctor

// @f4 0x141281480  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_RequestHUDModesEvent {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRequestHUDModesEventPtrArray& arArray, BSTEventSinkRequestHUDModesEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRequestHUDModesEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_RequestHUDModesEvent

// @f4 0x1412814e0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTValueRequestEvent_PipboyLightEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*>: tells whether two items are the same.
struct BSTEventSinkBSTValueRequestEventPipboyLightEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTValueRequestEventPipboyLightEvent* a, const BSTEventSinkBSTValueRequestEventPipboyLightEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventPipboyLightEvent*& arValue, BSTEventSinkBSTValueRequestEventPipboyLightEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTValueRequestEventPipboyLightEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTValueRequestEvent_PipboyLightEvent_ArrayEqualFunctor

// @f4 0x141281540  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_PipboyLightEvent {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray& arArray, BSTEventSinkBSTValueRequestEventPipboyLightEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTValueRequestEventPipboyLightEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTValueRequestEvent_PipboyLightEvent

// @f4 0x1412815a0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDModeEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_HUDModeEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent;
Owner* BSTGlobalEvent_EventSource_HUDModeEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_HUDModeEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_HUDModeEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDModeEvent)
        BSTSingletonSDMBase_pinstanceS_HUDModeEvent = BSTGlobalEvent_EventSource_HUDModeEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDModeEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_HUDModeEvent_Notify(&BSTSingletonSDMBase_pinstanceS_HUDModeEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDModeEvent

// @f4 0x1412815f0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDReinitializedEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDReinitializedEvent;
Owner* BSTGlobalEvent_EventSource_HUDReinitializedEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_HUDReinitializedEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_HUDReinitializedEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent = BSTGlobalEvent_EventSource_HUDReinitializedEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDReinitializedEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_HUDReinitializedEvent_Notify(&BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDReinitializedEvent

// @f4 0x141281640  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_PowerArmorLightData {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_PowerArmorLightData;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_PowerArmorLightData;
Owner* BSTGlobalEvent_EventSource_PowerArmorLightData_ctor(Pool* pool, Part* part);
void BSTEventSource_PowerArmorLightData_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_PowerArmorLightData(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_PowerArmorLightData)
        BSTSingletonSDMBase_pinstanceS_PowerArmorLightData = BSTGlobalEvent_EventSource_PowerArmorLightData_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_PowerArmorLightData, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_PowerArmorLightData_Notify(&BSTSingletonSDMBase_pinstanceS_PowerArmorLightData->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_PowerArmorLightData

// @f4 0x141281690  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_RequestHUDModesEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_RequestHUDModesEvent[];
Manager* BSTGlobalEvent_EventSource_RequestHUDModesEvent_ctor(void* storage, void* source);
void BSTEventSource_RequestHUDModesEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_RequestHUDModesEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_RequestHUDModesEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_RequestHUDModesEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent = manager;
    }
    BSTEventSource_RequestHUDModesEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_RequestHUDModesEvent

// @f4 0x1412816e0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_CurrentRadiationSourceCount {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadiationSourceCount[];
Manager* BSTGlobalEvent_EventSource_ctor_CurrentRadiationSourceCount(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_CurrentRadiationSourceCount(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ctor_CurrentRadiationSourceCount(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadiationSourceCount, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount = manager;
    }
    BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_CurrentRadiationSourceCount

// @f4 0x141281730  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDMenu {
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;

char* BSTGlobalEvent_EventSource_ctor_DirectionalHitIndicatorResultEvent(char* a, char* b);
void BSTEventSource_Notify_DirectionalHitIndicatorResultEvent(char* obj, void* arg);

// Lazily creates the shared object, then invokes the worker on its data section.
void BSTGlobalEvent_Notify_HUDMenu(void* arEvent)
{
    char* object = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;
    if (!object) {
        object = BSTGlobalEvent_EventSource_ctor_DirectionalHitIndicatorResultEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent = object;
    }
    BSTEventSource_Notify_DirectionalHitIndicatorResultEvent(object + 0x10, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDMenu

// @f4 0x141281780  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ExplosiveIndicatorResultEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExplosiveIndicatorResultEvent;
Owner* BSTGlobalEvent_EventSource_ctor_ExplosiveIndicatorResultEvent(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_ExplosiveIndicatorResultEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent = BSTGlobalEvent_EventSource_ctor_ExplosiveIndicatorResultEvent(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExplosiveIndicatorResultEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ExplosiveIndicatorResultEvent

// @f4 0x1412817d0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PipboyLightEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PipboyLightEvent;
Owner* BSTGlobalEvent_EventSource_BSTValueRequestEvent_PipboyLightEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_PipboyLightEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent)
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent = BSTGlobalEvent_EventSource_BSTValueRequestEvent_PipboyLightEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PipboyLightEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_Notify(&BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_PipboyLightEvent

// @f4 0x141281960  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_ExplosiveIndicatorResultEvent {
// Looks up (once) the entry registered under the name held by BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer and forwards the argument to its handler.

struct NameHolder
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	void* name;      // 10
};

struct EntryHandler
{
	void BSTEventSource_ExplosiveIndicatorResultEvent_RegisterSink(void* a_argument);
};

struct RegisteredEntry
{
	uint64_t unk00;        // 00
	uint64_t unk08;        // 08
	EntryHandler handler;  // 10
};

struct EntryRegistry
{
	RegisteredEntry* BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor(void* const* a_name);  // find by name
};

extern EntryRegistry BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExplosiveIndicatorResultEvent;
extern NameHolder* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern RegisteredEntry* BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;  // cached entry

void BSTGlobalEvent_RegisterSink_ExplosiveIndicatorResultEvent(void* apSink)
{
	RegisteredEntry* entry = BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;
	if (!entry) {
		entry = BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExplosiveIndicatorResultEvent.BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->name);
		BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent = entry;
	}
	entry->handler.BSTEventSource_ExplosiveIndicatorResultEvent_RegisterSink(apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_ExplosiveIndicatorResultEvent

// @f4 0x141281a00  bscore/bstarrayalg.h:428
namespace ns_RemoveAllEqual_HUDModeType {
class BSFixedString {
public:
    ~BSFixedString();
    const char* pData;
};

struct HUDModeType {
    BSFixedString ModeString;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return (T*)this->data; }
};

template <class T>
struct ArrayEqualFunctor {
    bool operator()(const T& a, const T& b) const { return a.ModeString.pData == b.ModeString.pData; }
};

typedef BSTArrayT<HUDModeType, BSTArrayHeapAllocator> ModeArray;
struct Iter { HUDModeType* p; };

// src: PC_PDB_2019 0x141281a00
int RemoveAllEqual_HUDModeType(ModeArray& arArray, const HUDModeType& arValue, const ArrayEqualFunctor<HUDModeType>& arFunctor)
{
    const unsigned int oldSize = arArray.size;
    Iter it = { arArray.size == 0 ? nullptr : arArray.GetData() };
    while (it.p != (arArray.size == 0 ? nullptr : arArray.GetData() + arArray.size))
    {
        if (arFunctor(*it.p, arValue))
        {
            HUDModeType* data = arArray.GetData();
            const unsigned int index = (unsigned int)(it.p - data);
            if (arArray.size == 1)
            {
                if (data)
                {
                    size_t n = arArray.size;
                    do {
                        data->~HUDModeType();
                        ++data;
                    } while (--n);
                    arArray.size = 0;
                }
            }
            else
            {
                data[index].~HUDModeType();
                arArray.MoveItems(arArray.data, index, index + 1, arArray.size - index - 1, sizeof(HUDModeType));
                --arArray.size;
            }
            it.p = arArray.size == 0 ? nullptr : arArray.GetData() + index;
        }
        else
        {
            ++it.p;
        }
    }
    return (int)(oldSize - arArray.size);
}
}   // namespace ns_RemoveAllEqual_HUDModeType

// @f4 0x141281c30  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_ExitPowerArmor_Event_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSTEventSink_ExitPowerArmor_Event_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_ExitPowerArmor_Event_BSTArrayHeapAllocator_ctor

// @f4 0x141281c50  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_PreloadPowerArmor_Event_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_PreloadPowerArmor_Event_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141281c70  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_PowerArmorLightData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_PowerArmorLightData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141281c90  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_RequestHUDModesEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_RequestHUDModesEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141281cb0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_PipboyLightEvent: construct the array allocator and base, then return it.
void* BSTArray_ctor_PipboyLightEvent(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141281cd0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_HUDComponentBase {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_HUDComponentBase(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_HUDComponentBase

// @f4 0x141281f20  bscore/bstevent.h:126
namespace ns_BSTEventSource_ExitPowerArmor_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141281F20 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141281F20();
};

// Starts unlocked with empty lists.
LockedLists141281F20::LockedLists141281F20() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ExitPowerArmor_Event_ctor

// @f4 0x141281f90  bscore/bstevent.h:126
namespace ns_BSTEventSource_PreloadPowerArmor_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists141281F90 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists141281F90();
};

// Starts unlocked with empty lists.
LockedLists141281F90::LockedLists141281F90() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PreloadPowerArmor_Event_ctor

// @f4 0x141282000  bscore/bstevent.h:126
namespace ns_BSTEventSource_PowerArmorLightData_ctor {
// BSTEventSource_PowerArmorLightData_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct BSSpinLock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_PowerArmorLightData_ctor();

    BSSpinLock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_PowerArmorLightData_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_PowerArmorLightData_ctor

// @f4 0x141282070  bscore/bstevent.h:126
namespace ns_BSTEventSource_RequestHUDModesEvent_ctor {
// BSTEventSource_RequestHUDModesEvent_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct BSSpinLock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_RequestHUDModesEvent_ctor();

    BSSpinLock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_RequestHUDModesEvent_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_RequestHUDModesEvent_ctor

// @f4 0x1412820e0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1412820E0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1412820E0();
};

// Starts unlocked with empty lists.
LockedLists1412820E0::LockedLists1412820E0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_ctor

// @f4 0x141282170  bscore/BSTOptional.h:142
namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_ctor_HUDMenu {
extern "C" {
    void BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(void* self);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t unk_field_10[8];
    uint8_t flag_18;
};

void* BSTOptional_HUDDirectionalHitIndicatorDataArray_ctor_HUDMenu(TargetObject* self, TargetObject* arRHS) {
    self->flag_18 = 0;
    if (arRHS->flag_18 != 0) {
        BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(self);
        self->flag_18 = 1;
    }
    return self;
}
}   // namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_ctor_HUDMenu

// @f4 0x1412821a0  bscore/BSTOptional.h:142
namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_ctor_HUDMenu {
extern "C" {
    void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(void* self);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t unk_field_10[8];
    uint8_t flag_18;
};

void* BSTOptional_HUDExplosiveIndicatorDataArray_ctor_HUDMenu(TargetObject* self, TargetObject* arRHS) {
    self->flag_18 = 0;
    if (arRHS->flag_18 != 0) {
        BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(self);
        self->flag_18 = 1;
    }
    return self;
}
}   // namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_ctor_HUDMenu

// @f4 0x141282390  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_HUDComponentBase {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor_HUDComponentBase(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_ctor_HUDComponentBase

// @f4 0x1412823c0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_CurrentRadiationSourceCount_ctor {
extern "C" const unsigned char BSTValueEventSink_CurrentRadiationSourceCount_vftable[];
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount;
extern "C" unsigned __int64 BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;
extern "C" unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadiationSourceCount[];
extern "C" unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadiationSourceCount[];

extern "C" unsigned __int64 BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_ctor(void* buffer, void* killer);
extern "C" unsigned __int64 BSTGlobalEvent_EventSource_ctor_CurrentRadiationSourceCount(void* buffer, void* killer);
extern "C" void BSTEventSource_CurrentRadiationSourceCount_RegisterSink(void* eventSource, void* sink);
extern "C" void BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_Notify(void* eventSource, const void* event);

// BSTValueEventSink<CurrentRadiationSourceCount>  // src: PDB 1.10.155
#pragma pack(push, 4)
struct RadiationSourceCountSink {
    const void* volatile vftable;          // 0x00
    char gap08[4];                         // 0x08
    volatile bool optionalValueHasValue;   // 0x0c
    char gap0d[3];                         // 0x0d
    volatile bool eventReceived;           // 0x10
    char gap11[3];                         // 0x11
    union {
        BSSpinLock dataLock;               // 0x14
        struct {
            volatile uint32_t dataLockOwner;
            volatile uint32_t dataLockCount;
        };
        volatile uint64_t dataLockPair;
    };
};
#pragma pack(pop)

// BSTValueEventSink<CurrentRadiationSourceCount>::BSTValueEventSink  // src: PDB 1.10.155
extern "C" RadiationSourceCountSink* RadiationSourceCountSinkConstructor(RadiationSourceCountSink* self)
{
    self->vftable = BSTValueEventSink_CurrentRadiationSourceCount_vftable;
    self->optionalValueHasValue = false;
    self->eventReceived = false;
    self->dataLockOwner = 0;
    self->dataLockCount = 0;
    (void)self->dataLockPair;

    unsigned __int64 radiationSource = BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;
    if (radiationSource == 0) {
        radiationSource = BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadiationSourceCount, (void*)(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10));
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount = radiationSource;
    }
    BSTEventSource_CurrentRadiationSourceCount_RegisterSink((void*)(radiationSource + 0x10), self);

    unsigned __int64 requestSource = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount;
    RadiationSourceCountSink* sinkSlot = self;
    if (requestSource == 0) {
        requestSource = BSTGlobalEvent_EventSource_ctor_CurrentRadiationSourceCount(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadiationSourceCount, (void*)(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10));
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadiationSourceCount = requestSource;
    }
    BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_Notify((void*)(requestSource + 0x10), &sinkSlot);
    return self;
}
}   // namespace ns_BSTValueEventSink_CurrentRadiationSourceCount_ctor

// @f4 0x141282470  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_DirectionalHitIndicatorResultEvent_ctor {
// vtable of BSTValueEventSink<DirectionalHitIndicatorResultEvent> (src: RTTI)
extern const void* const BSTValueEventSink_DirectionalHitIndicatorResultEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_DirectionalHitIndicatorResultEvent_vftable) {}
};

// BSTValueEventSink<DirectionalHitIndicatorResultEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_DirectionalHitIndicatorResultEvent {
public: // members
    BSTValueEventSink_DirectionalHitIndicatorResultEvent();

    SinkVtableSlot vtable;
    uint8_t value[24];
    SinkFlag hasValue;
    uint8_t pad21[7];
    SinkFlag pending;
    uint8_t pad29[7];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DirectionalHitIndicatorResultEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_DirectionalHitIndicatorResultEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_DirectionalHitIndicatorResultEvent_RegisterSink(void* source, BSTValueEventSink_DirectionalHitIndicatorResultEvent* sink);
void BSTEventSource_Notify_DirectionalHitIndicatorResultEvent(void* source, BSTValueEventSink_DirectionalHitIndicatorResultEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<DirectionalHitIndicatorResultEvent> (registers with the value event source)
BSTValueEventSink_DirectionalHitIndicatorResultEvent::BSTValueEventSink_DirectionalHitIndicatorResultEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_DirectionalHitIndicatorResultEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_DirectionalHitIndicatorResultEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_DirectionalHitIndicatorResultEvent = source;
    }
    BSTEventSource_DirectionalHitIndicatorResultEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_DirectionalHitIndicatorResultEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_DirectionalHitIndicatorResultEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_DirectionalHitIndicatorResultEvent = requests;
    }
    BSTEventSource_Notify_DirectionalHitIndicatorResultEvent(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_DirectionalHitIndicatorResultEvent_ctor

// @f4 0x141282520  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_ExplosiveIndicatorResultEvent_ctor {
// vtable of BSTValueEventSink<ExplosiveIndicatorResultEvent> (src: RTTI)
extern const void* const BSTValueEventSink_ExplosiveIndicatorResultEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_ExplosiveIndicatorResultEvent_vftable) {}
};

// BSTValueEventSink<ExplosiveIndicatorResultEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_ExplosiveIndicatorResultEvent {
public: // members
    BSTValueEventSink_ExplosiveIndicatorResultEvent();

    SinkVtableSlot vtable;
    uint8_t value[24];
    SinkFlag hasValue;
    uint8_t pad21[7];
    SinkFlag pending;
    uint8_t pad29[7];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExplosiveIndicatorResultEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExplosiveIndicatorResultEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_ctor_ExplosiveIndicatorResultEvent(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_ExplosiveIndicatorResultEvent_RegisterSink(void* source, BSTValueEventSink_ExplosiveIndicatorResultEvent* sink);
void BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_Notify(void* source, BSTValueEventSink_ExplosiveIndicatorResultEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<ExplosiveIndicatorResultEvent> (registers with the value event source)
BSTValueEventSink_ExplosiveIndicatorResultEvent::BSTValueEventSink_ExplosiveIndicatorResultEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ExplosiveIndicatorResultEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ExplosiveIndicatorResultEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ExplosiveIndicatorResultEvent = source;
    }
    BSTEventSource_ExplosiveIndicatorResultEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_ExplosiveIndicatorResultEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_ctor_ExplosiveIndicatorResultEvent(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ExplosiveIndicatorResultEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ExplosiveIndicatorResultEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_ExplosiveIndicatorResultEvent_ctor

// @f4 0x1412825d0  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_PipboyLightEvent_ctor {
// Value event PipboyLightEvent.  src: RTTI
class PipboyLightEvent {
public:
    bool value;
};

// Request sent to the value source asking it to resend its current value.  src: RTTI
template <class T>
class BSTValueRequestEvent {
public:
    void* sink;
};

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// Spin lock guarding the cached value.
struct ValueLock {
    ValueLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

// Sink that caches the latest value of a value event.  src: RTTI
template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    BSTValueEventSink();
    virtual int ProcessEvent(const T& event, void* source);

    BSTValueState<T> state;
    ValueLock lock;
};

extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;
extern GlobalEventSourceHolder* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PipboyLightEvent[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PipboyLightEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

GlobalEventSourceHolder* BSTGlobalEvent_EventSource_PipboyLightEvent_ctor(void* buffer, void* manager);
GlobalEventSourceHolder* BSTGlobalEvent_EventSource_BSTValueRequestEvent_PipboyLightEvent_ctor(void* buffer, void* manager);
void BSTEventSource_PipboyLightEvent_RegisterSink(void* source, BSTEventSink<PipboyLightEvent>* sink);
void BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_Notify(void* source, BSTValueRequestEvent<PipboyLightEvent>* event);

template <>
BSTValueEventSink<PipboyLightEvent>::BSTValueEventSink()
{
    GlobalEventSourceHolder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_PipboyLightEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PipboyLightEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent = holder;
    }
    BSTEventSource_PipboyLightEvent_RegisterSink(holder->source, this);

    BSTValueRequestEvent<PipboyLightEvent> request;
    request.sink = this;
    GlobalEventSourceHolder* requestHolder = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent;
    if (!requestHolder) {
        requestHolder = BSTGlobalEvent_EventSource_BSTValueRequestEvent_PipboyLightEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PipboyLightEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent = requestHolder;
    }
    BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_Notify(requestHolder->source, &request);
}
}   // namespace ns_BSTValueEventSink_PipboyLightEvent_ctor

// @f4 0x1412828d0  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_HUDMenu_g_pHUDMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_HUDMenu_g_pHUDMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the HUDMenu creator with the UI, creating the UI on first use.  src: STRING "HUDMenu"
Registration* TMenuFactory_HUDMenu_g_pHUDMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "HUDMenu", TMenuFactory_HUDMenu_g_pHUDMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_HUDMenu_g_pHUDMenuNameA_ctor

// @f4 0x141282930  bsmenu/tmenufactory.h:39
namespace ns_TMenuFactory_PowerArmorHUDMenu_g_pPowerArmorHUDMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_PowerArmorHUDMenu_g_pPowerArmorHUDMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PowerArmorHUDMenu creator with the UI, creating the UI on first use.  src: STRING "PowerArmorHUDMenu"
Registration* TMenuFactory_PowerArmorHUDMenu_g_pPowerArmorHUDMenuNameA_ctor(Registration* registration, Argument* apfStaticUpdate)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "PowerArmorHUDMenu", TMenuFactory_PowerArmorHUDMenu_g_pPowerArmorHUDMenuNameA_CreateMenu, apfStaticUpdate);
    return registration;
}
}   // namespace ns_TMenuFactory_PowerArmorHUDMenu_g_pPowerArmorHUDMenuNameA_ctor

// @f4 0x141282a30
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_DirectionalHitIndicatorResultEvent {
extern "C" void BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(void* self, void* other);

struct Obj {
    uint8_t unk00[0x18];
    uint8_t flag18;
    uint8_t unk19[0x7];
    uint8_t flag20;
};

extern "C" Obj* BSTValueEventSink_BSTEventValueData_ctor_DirectionalHitIndicatorResultEvent(Obj* self, Obj* other)
{
    self->flag18 = 0;
    if (other->flag18 != 0) {
        BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(self, other);
        self->flag18 = 1;
    }
    self->flag20 = other->flag20;
    return self;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_DirectionalHitIndicatorResultEvent

// @f4 0x141282a80
namespace ns_BSTValueEventSink_BSTEventValueData_ctor_ExplosiveIndicatorResultEvent {
extern "C" void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(void* self, void* other);

struct Obj {
    uint8_t unk00[0x18];
    uint8_t flag18;
    uint8_t unk19[0x7];
    uint8_t flag20;
};

extern "C" Obj* BSTValueEventSink_BSTEventValueData_ctor_ExplosiveIndicatorResultEvent(Obj* self, Obj* other)
{
    self->flag18 = 0;
    if (other->flag18 != 0) {
        BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(self, other);
        self->flag18 = 1;
    }
    self->flag20 = other->flag20;
    return self;
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_ctor_ExplosiveIndicatorResultEvent

// @f4 0x141282b40  game/interface/menus/HUDMenu.cpp:289
namespace ns_PowerArmorHUDUtils_MainStatusHandler_ctor {
extern void* PowerArmorHUDUtils_MainStatusHandler_vftable[];
void MainStatus_RegisterForStageEvents(void* apThis);

void** PowerArmorHUDUtils_MainStatusHandler_ctor(void** apThis)
{
	*apThis = PowerArmorHUDUtils_MainStatusHandler_vftable;
	MainStatus_RegisterForStageEvents(apThis);
	return apThis;
}
}   // namespace ns_PowerArmorHUDUtils_MainStatusHandler_ctor

// @f4 0x141282b90  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_ExitPowerArmor_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_ExitPowerArmor_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkExitPowerArmor_EventPtrArray::BSTArray_BSTEventSink_ExitPowerArmor_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_ExitPowerArmor_Event_BSTArrayHeapAllocator_dtor

// @f4 0x141282bd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_PreloadPowerArmor_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PreloadPowerArmor_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPreloadPowerArmor_EventPtrArray::BSTArray_BSTEventSink_PreloadPowerArmor_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PreloadPowerArmor_Event_BSTArrayHeapAllocator_dtor

// @f4 0x141282c10  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_PowerArmorLightData_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PowerArmorLightData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPowerArmorLightDataPtrArray::BSTArray_BSTEventSink_PowerArmorLightData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PowerArmorLightData_BSTArrayHeapAllocator_dtor

// @f4 0x141282c50  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_RequestHUDModesEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_RequestHUDModesEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkRequestHUDModesEventPtrArray::BSTArray_BSTEventSink_RequestHUDModesEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_RequestHUDModesEvent_BSTArrayHeapAllocator_dtor

// @f4 0x141282c90  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PipboyLightEvent {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PipboyLightEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::BSTArray_dtor_PipboyLightEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PipboyLightEvent

// @f4 0x141282cd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HUDComponentBase {
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
void BSTArrayBase_dtor(void* base);

class HUDComponentBase {
public:
    virtual ~HUDComponentBase();
};

struct PtrArray {
    uint32_t capacity;
    uint32_t pad04;
    HUDComponentBase** data;
    uint8_t inlineRest[0xf8];
    uint32_t size;

    uint32_t IsInline() const { return capacity >> 31; }
    HUDComponentBase** Data() { return IsInline() ? (HUDComponentBase**)&data : data; }
};

void BSTArray_dtor_HUDComponentBase(PtrArray* self)
{
    if (self->Data()) {
        uint32_t count = self->size;
        HUDComponentBase** item = self->Data();
        if (count) {
            size_t n = count;
            do {
                if (*item)
                    delete *item;
                ++item;
                --n;
            } while (n);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->size = 0;
    }
    BSTArrayBase_dtor(&self->size);
}
}   // namespace ns_BSTArray_dtor_HUDComponentBase

// @f4 0x141282f60
namespace ns_BSTEventSource_ExitPowerArmor_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_ExitPowerArmor_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_ExitPowerArmor_Event_dtor

// @f4 0x141283000
namespace ns_BSTEventSource_PreloadPowerArmor_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PreloadPowerArmor_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PreloadPowerArmor_Event_dtor

// @f4 0x1412830a0
namespace ns_BSTEventSource_PowerArmorLightData_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PowerArmorLightData_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PowerArmorLightData_dtor

// @f4 0x141283140
namespace ns_BSTEventSource_RequestHUDModesEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_RequestHUDModesEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_RequestHUDModesEvent_dtor

// @f4 0x1412831e0
namespace ns_BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // Frees the block, empties the count, then destroys the base and the allocator.
    void Destroy()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ArrayTriple
{
    void* unk00;
    HeapArray first;   // 0x08
    HeapArray second;  // 0x20
    HeapArray third;   // 0x38

    void BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_dtor();
};

// Destroys the three arrays, last one first.
void ArrayTriple::BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_dtor()
{
    third.Destroy();
    second.Destroy();
    first.Destroy();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_dtor

// @f4 0x141283350  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_CurrentRadiationSourceCount_dtor {
// BSTValueEventSink<CurrentRadiationSourceCount>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_CurrentRadiationSourceCount {
    const void* const* vtable;
    uint32_t value;
    bool hasValue;
};

// vtables of BSTValueEventSink<CurrentRadiationSourceCount> and of its base BSTEventSink<CurrentRadiationSourceCount> (src: RTTI)
extern const void* const BSTValueEventSink_CurrentRadiationSourceCount_vftable[];
extern const void* const BSTEventSink_CurrentRadiationSourceCount_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;
// BSTEventSource<CurrentRadiationSourceCount>::UnregisterSink
void BSTEventSource_CurrentRadiationSourceCount_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<CurrentRadiationSourceCount> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_CurrentRadiationSourceCount(BSTValueEventSink_CurrentRadiationSourceCount* sink)
{
    sink->vtable = BSTValueEventSink_CurrentRadiationSourceCount_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount) {
        BSTEventSource_CurrentRadiationSourceCount_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_CurrentRadiationSourceCount_vftable;
}
}   // namespace ns_BSTValueEventSink_CurrentRadiationSourceCount_dtor

// @f4 0x1412834a0  bscore/BSTValueEvent.h:201
namespace ns_BSTValueEventSink_PipboyLightEvent_dtor {
// BSTValueEventSink<PipboyLightEvent>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_PipboyLightEvent {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<PipboyLightEvent> and of its base BSTEventSink<PipboyLightEvent> (src: RTTI)
extern const void* const BSTValueEventSink_PipboyLightEvent_vftable[];
extern const void* const BSTEventSink_PipboyLightEvent_vftable[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;
// BSTEventSource<PipboyLightEvent>::UnregisterSink
void BSTEventSource_PipboyLightEvent_UnregisterSink(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<PipboyLightEvent> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_PipboyLightEvent(BSTValueEventSink_PipboyLightEvent* sink)
{
    sink->vtable = BSTValueEventSink_PipboyLightEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent) {
        BSTEventSource_PipboyLightEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = BSTEventSink_PipboyLightEvent_vftable;
}
}   // namespace ns_BSTValueEventSink_PipboyLightEvent_dtor

// @f4 0x1412834f0
namespace ns_BSTGlobalEvent_EventSource_PowerArmorLightData_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_PowerArmorLightData;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_PowerArmorLightData_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_PowerArmorLightData_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_PowerArmorLightData_dtor()
{
    BSTEventSource_PowerArmorLightData_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_PowerArmorLightData = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PowerArmorLightData_dtor

// @f4 0x141283520
namespace ns_BSTGlobalEvent_EventSource_RequestHUDModesEvent_dtor {
// A listener singleton that sinks BSTGlobalEvent::KillSDMEvent notifications.
// src: RTTI (the BSTEventSink<KillSDMEvent> vftable) and the matching destroy
// routine at 0x140a8cdc0 in the executable.
struct KillSDMEventListener {
    void* vfptr;            // +0x00
    uint64_t unk08;         // +0x08
    uint64_t unk10;         // +0x10
};

// The vftable installed into the listener when it is reset.  src: RTTI symbol.
extern "C" char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// Releases the listener's arrays, restores its base vftable and clears the
// singleton pointer.  src: reasoned name from the sibling destroy routine.
extern "C" void BSTEventSource_RequestHUDModesEvent_dtor(void* arrays);

// The singleton instance pointer maintained by this listener.
extern "C" void* BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;

void KillSDMEventListener_DestroyInstance(KillSDMEventListener* listener)
{
    BSTEventSource_RequestHUDModesEvent_dtor(&listener->unk10);
    listener->vfptr = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_RequestHUDModesEvent_dtor

// @f4 0x141283550
namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_PipboyLightEvent_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void BSTGlobalEvent_EventSource_BSTValueRequestEvent_PipboyLightEvent_dtor();
};
// BSTEventSource destructor.
void BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_dtor(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void LocalEventSource::BSTGlobalEvent_EventSource_BSTValueRequestEvent_PipboyLightEvent_dtor()
{
    BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent = NULL;
}
}   // namespace ns_BSTGlobalEvent_EventSource_BSTValueRequestEvent_PipboyLightEvent_dtor

// @f4 0x1412835b0
namespace ns_BSTValueEventSink_BSTEventValueData_dtor_DirectionalHitIndicatorResultEvent {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

// An array that may be absent: destroys the array if present and marks it empty.
struct OptionalArray
{
    HeapArray value;
    bool hasValue;

    void BSTValueEventSink_BSTEventValueData_dtor_DirectionalHitIndicatorResultEvent();
};

void OptionalArray::BSTValueEventSink_BSTEventValueData_dtor_DirectionalHitIndicatorResultEvent()
{
    if (hasValue) {
        value.Destroy();
        hasValue = false;
    }
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_dtor_DirectionalHitIndicatorResultEvent

// @f4 0x1412835f0
namespace ns_BSTValueEventSink_BSTEventValueData_dtor_ExplosiveIndicatorResultEvent {
void BSTArrayHeapAllocator_Deallocate();
void BSTArrayBase_dtor(char*);
void BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTValueEventSink_BSTEventValueData_dtor_ExplosiveIndicatorResultEvent(char* self)
{
    uint8_t value1 = *((self + 0x18));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(self);
        if (value2 != 0) {
            BSTArrayHeapAllocator_Deallocate();
            *reinterpret_cast<uint32_t*>((self + 0x10)) = 0;
        }
        BSTArrayBase_dtor((self + 0x10));
        BSTArrayHeapAllocator_dtor(self);
        *((self + 0x18)) = 0;
    }
}
}   // namespace ns_BSTValueEventSink_BSTEventValueData_dtor_ExplosiveIndicatorResultEvent

// @f4 0x141283640
namespace ns_DirectionalHitIndicators_dtor {
struct Memberf8
{
	char data[0x18];
};

struct Member110
{
	char data[0x8];
};

struct DirectionalHitIndicators
{
	char pad00[0xf8];
	Memberf8 DirectionalHitIndicatorsA;
	Member110 CurrentDirectionalHitIndicatorResultEvent;
};
void BSTValueEventSink_DirectionalHitIndicatorResultEvent_dtor(void* apThis);
void BSTArray_dtor_FlashDirectionalHitIndicators(void* apThis);
void HUDComponentBase_dtor(DirectionalHitIndicators* apThis);

void DirectionalHitIndicators_dtor(DirectionalHitIndicators* apThis)
{
	BSTValueEventSink_DirectionalHitIndicatorResultEvent_dtor(&apThis->CurrentDirectionalHitIndicatorResultEvent);
	BSTArray_dtor_FlashDirectionalHitIndicators(&apThis->DirectionalHitIndicatorsA);
	HUDComponentBase_dtor(apThis);
}
}   // namespace ns_DirectionalHitIndicators_dtor

// @f4 0x141283670
namespace ns_ExplosiveIndicators_dtor {
struct Memberf8
{
	char data[0x18];
};

struct Member110
{
	char data[0x8];
};

struct ExplosiveIndicators
{
	char pad00[0xf8];
	Memberf8 ExplosiveIndicatorsA;
	Member110 CurrentExplosiveIndicatorResultEvent;
};
void BSTValueEventSink_ExplosiveIndicatorResultEvent_dtor(void* apThis);
void BSTArray_dtor_FlashExplosiveIndicators(void* apThis);
void HUDComponentBase_dtor(ExplosiveIndicators* apThis);

void ExplosiveIndicators_dtor(ExplosiveIndicators* apThis)
{
	BSTValueEventSink_ExplosiveIndicatorResultEvent_dtor(&apThis->CurrentExplosiveIndicatorResultEvent);
	BSTArray_dtor_FlashExplosiveIndicators(&apThis->ExplosiveIndicatorsA);
	HUDComponentBase_dtor(apThis);
}
}   // namespace ns_ExplosiveIndicators_dtor

// @f4 0x1412836a0
namespace ns_HUDFlashLightWidget_dtor {
// Destructor of a record holding a value event sink for PipboyLightEvent (+0xf8) after another part (+0, destroyed by
// HUDComponentBase_dtor). The sink unregisters from the global PipboyLightEvent source (BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent, sink list at +0x10,
// BSTEventSource_PipboyLightEvent_UnregisterSink) and drops its stored value. Record name unknown.
// src: RTTI (BSTEventSink<PipboyLightEvent>, BSTValueEventSink<PipboyLightEvent>)

// src: RTTI (PipboyLightEvent)
class PipboyLightEvent
{
public:
    bool lightOn;
};

struct EventSource
{
    char unk00[0x10];
    char sinks[8];   // 10
};

extern EventSource* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;   // the PipboyLightEvent source
void BSTEventSource_PipboyLightEvent_UnregisterSink(void* sinks, void* sink) throw();   // removes a sink

// src: RTTI (BSTEventSink<T>)
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& event, void* source) = 0;
};

// src: modding community (BSTOptional<T>)
template <class T>
struct BSTOptional
{
    ~BSTOptional()
    {
        if (hasValue)
            hasValue = false;
    }

    T value;
    bool hasValue;
};

// src: RTTI (BSTValueEventSink<T>)
template <class T>
class BSTValueEventSink : public BSTEventSink<T>
{
public:
    virtual ~BSTValueEventSink()
    {
        EventSource* source = BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;
        if (source)
            BSTEventSource_PipboyLightEvent_UnregisterSink(source->sinks, this);
    }
    virtual int ProcessEvent(const T& event, void* source);

    BSTOptional<T> optionalValue;   // 08
};

struct FirstPart
{
    ~FirstPart() throw() { HUDComponentBase_dtor(); }
    void HUDComponentBase_dtor() throw();

    char unk00[0xf8];
};

struct LocalRecord
{
    ~LocalRecord();

    FirstPart first;                        // 00
    BSTValueEventSink<PipboyLightEvent> lightSink;   // f8
};

LocalRecord::~LocalRecord()
{
}
}   // namespace ns_HUDFlashLightWidget_dtor

// @f4 0x141283710
namespace ns_HUDLocationText_dtor {
struct OwnedMember
{
    uint8_t data[8];
};

// Object with a string name at 0x108 and a member object at 0x110, built on a base at 0x00.
struct HUDLocationText
{
    uint8_t base[0x108];
    FixedString name;     // 0x108
    OwnedMember ThrottleA;   // 0x110

    void HUDLocationText_dtor();
};

void BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_dtor(OwnedMember* member);
void BSFixedString_dtor(FixedString* string);
void HUDComponentBase_dtor(HUDLocationText* object);

// Destructor body: destroys the members in reverse order, then the base.
void HUDLocationText::HUDLocationText_dtor()
{
    BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_dtor(&ThrottleA);
    BSFixedString_dtor(&name);
    HUDComponentBase_dtor(this);
}
}   // namespace ns_HUDLocationText_dtor

// @f4 0x141283760  game/interface/menus/HUDMenu.cpp:295
namespace ns_PowerArmorHUDUtils_MainStatusHandler_dtor {
extern void* PowerArmorHUDUtils_MainStatusHandler_vftable[];
extern void* BSTEventSink_MainStatus_StageEvent_vftable[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void PowerArmorHUDUtils_MainStatusHandler_dtor(void** apThis)
{
	*apThis = PowerArmorHUDUtils_MainStatusHandler_vftable;
	MainStatus_UnregisterForStageEvents(apThis);
	*apThis = BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_PowerArmorHUDUtils_MainStatusHandler_dtor

// @f4 0x1412837d0  bscore/BSTOptional.h:200
namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_operator_assign {
extern "C" void BSTArray_CopyTo_HUDDirectionalHitIndicatorData(void* self, void* other);
extern "C" void BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(void* self, void* other);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);

struct BSTOptional_HUDDirectionalHitIndicatorDataArray_operator_assign_Struct {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" BSTOptional_HUDDirectionalHitIndicatorDataArray_operator_assign_Struct* BSTOptional_HUDDirectionalHitIndicatorDataArray_operator_assign(BSTOptional_HUDDirectionalHitIndicatorDataArray_operator_assign_Struct* self, BSTOptional_HUDDirectionalHitIndicatorDataArray_operator_assign_Struct* arRHS)
{
    if (arRHS == self) {
        return self;
    }
    if (arRHS->unk18 != 0) {
        if (self->unk18 != 0) {
            BSTArray_CopyTo_HUDDirectionalHitIndicatorData(arRHS, self);
            return self;
        }
        BSTArray_HUDDirectionalHitIndicatorData_BSTArrayHeapAllocator_ctor_HUDDirectionalHitIndicatorDataModel(self, arRHS);
        self->unk18 = 1;
        return self;
    }
    if (self->unk18 != 0) {
        if (self->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(self));
            self->unk10 = 0;
        }
        BSTArrayBase_dtor(&self->unk10);
        BSTArrayHeapAllocator_dtor(self);
        self->unk18 = 0;
    }
    return self;
}
}   // namespace ns_BSTOptional_HUDDirectionalHitIndicatorDataArray_operator_assign

// @f4 0x141283850  bscore/BSTOptional.h:200
namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_operator_assign {
extern "C" void BSTArray_CopyTo_HUDExplosiveIndicatorData(void* self, void* other);
extern "C" void BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(void* self, void* other);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);

struct BSTOptional_HUDDirectionalHitIndicatorDataArray_operator_assign_Struct {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
};

extern "C" BSTOptional_HUDDirectionalHitIndicatorDataArray_operator_assign_Struct* BSTOptional_HUDExplosiveIndicatorDataArray_operator_assign(BSTOptional_HUDDirectionalHitIndicatorDataArray_operator_assign_Struct* self, BSTOptional_HUDDirectionalHitIndicatorDataArray_operator_assign_Struct* arRHS)
{
    if (arRHS == self) {
        return self;
    }
    if (arRHS->unk18 != 0) {
        if (self->unk18 != 0) {
            BSTArray_CopyTo_HUDExplosiveIndicatorData(arRHS, self);
            return self;
        }
        BSTArray_HUDExplosiveIndicatorData_BSTArrayHeapAllocator_ctor_HUDExplosivesDataModel(self, arRHS);
        self->unk18 = 1;
        return self;
    }
    if (self->unk18 != 0) {
        if (self->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(self));
            self->unk10 = 0;
        }
        BSTArrayBase_dtor(&self->unk10);
        BSTArrayHeapAllocator_dtor(self);
        self->unk18 = 0;
    }
    return self;
}
}   // namespace ns_BSTOptional_HUDExplosiveIndicatorDataArray_operator_assign

// @f4 0x1412838d0  VC/Memory:1381
struct Base {
    virtual void* ScalarDtor(uint32_t flags) = 0;
};

struct Ptr {
    Base* p;

    // src: reasoned name
    Ptr* __fastcall MoveAssign(Ptr* rhs);
};

Ptr* __fastcall Ptr::MoveAssign(Ptr* rhs) {
    if (this != rhs) {
        Base* np = rhs->p;
        rhs->p = 0;
        Base* cur = p;
        if (np != cur) {
            if (cur) {
                cur->ScalarDtor(1);
            }
            p = np;
        }
    }
    return this;
}

// @f4 0x141283cf0
namespace ns_BSTEventSink_CurrentRadiationSourceCount_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct CurrentRadiationSourceCount;

// src: RTTI (BSTEventSink<CurrentRadiationSourceCount>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_CurrentRadiationSourceCount_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<CurrentRadiationSourceCount>::BSTEventSink_CurrentRadiationSourceCount_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_CurrentRadiationSourceCount_scalar_deleting_dtor

// @f4 0x141283d40
namespace ns_BSTEventSink_ExitPowerArmor_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace ExitPowerArmor {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@ExitPowerArmor@@@@)
template <>
class BSTEventSink<ExitPowerArmor::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ExitPowerArmor::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ExitPowerArmor::Event>* object, unsigned int flags)
{
    object->BSTEventSink<ExitPowerArmor::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ExitPowerArmor_Event_scalar_deleting_dtor

// @f4 0x141283d90
namespace ns_BSTEventSink_PreloadPowerArmor_Event_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

namespace PreloadPowerArmor {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@PreloadPowerArmor@@@@)
template <>
class BSTEventSink<PreloadPowerArmor::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<PreloadPowerArmor::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<PreloadPowerArmor::Event>* object, unsigned int flags)
{
    object->BSTEventSink<PreloadPowerArmor::Event>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_PreloadPowerArmor_Event_scalar_deleting_dtor

// @f4 0x141283de0
namespace ns_BSTEventSink_PowerArmorLightData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct PowerArmorLightData;

// src: RTTI (BSTEventSink<PowerArmorLightData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_PowerArmorLightData_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<PowerArmorLightData>::BSTEventSink_PowerArmorLightData_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_PowerArmorLightData_scalar_deleting_dtor

// @f4 0x141283e30
namespace ns_BSTEventSink_RequestHUDModesEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct RequestHUDModesEvent;

// src: RTTI (BSTEventSink<RequestHUDModesEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_RequestHUDModesEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<RequestHUDModesEvent>::BSTEventSink_RequestHUDModesEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_RequestHUDModesEvent_scalar_deleting_dtor

// @f4 0x141283e80
namespace ns_BSTEventSink_DirectionalHitIndicatorResultEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class DirectionalHitIndicatorResultEvent;

// src: RTTI (BSTEventSink<DirectionalHitIndicatorResultEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_DirectionalHitIndicatorResultEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<DirectionalHitIndicatorResultEvent>::BSTEventSink_DirectionalHitIndicatorResultEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_DirectionalHitIndicatorResultEvent_scalar_deleting_dtor

// @f4 0x141283ed0
namespace ns_BSTEventSink_ExplosiveIndicatorResultEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class ExplosiveIndicatorResultEvent;

// src: RTTI (BSTEventSink<ExplosiveIndicatorResultEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_ExplosiveIndicatorResultEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<ExplosiveIndicatorResultEvent>::BSTEventSink_ExplosiveIndicatorResultEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_ExplosiveIndicatorResultEvent_scalar_deleting_dtor

// @f4 0x141283f20
namespace ns_BSTEventSink_PipboyLightEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class PipboyLightEvent;

// src: RTTI (BSTEventSink<PipboyLightEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_PipboyLightEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<PipboyLightEvent>::BSTEventSink_PipboyLightEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_PipboyLightEvent_scalar_deleting_dtor

// @f4 0x141283f70
namespace ns_BSTValueEventSink_CurrentRadiationSourceCount_scalar_deleting_dtor {
extern const void* const BSTValueEventSink_CurrentRadiationSourceCount_vftable[];
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;
void BSTEventSource_CurrentRadiationSourceCount_UnregisterSink(void* source, void* sink);
extern const void* const BSTEventSink_CurrentRadiationSourceCount_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTValueEventSinkOfCurrentRadiationSourceCount; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSTValueEventSinkOfCurrentRadiationSourceCount(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSTValueEventSink_CurrentRadiationSourceCount_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount) {
        BSTEventSource_CurrentRadiationSourceCount_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount + 0x10, object);
    }
    auto active = static_cast<unsigned char*>(object) + 12;
    if (*active) {
        *active = 0;
    }
    *static_cast<const void* const**>(object) = BSTEventSink_CurrentRadiationSourceCount_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTValueEventSink_CurrentRadiationSourceCount_scalar_deleting_dtor

// @f4 0x141284000
namespace ns_BSTValueEventSink_scalar_deleting_dtor_DirectionalHitIndicatorResultEvent {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSink_DirectionalHitIndicatorResultEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSink_scalar_deleting_dtor_DirectionalHitIndicatorResultEvent(void* apArg1, int apArg2)
{
    BSTValueEventSink_DirectionalHitIndicatorResultEvent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTValueEventSink_scalar_deleting_dtor_DirectionalHitIndicatorResultEvent

// @f4 0x141284060
namespace ns_BSTValueEventSink_ExplosiveIndicatorResultEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTValueEventSink_ExplosiveIndicatorResultEvent_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSink_ExplosiveIndicatorResultEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTValueEventSink_ExplosiveIndicatorResultEvent_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTValueEventSink_ExplosiveIndicatorResultEvent_scalar_deleting_dtor

// @f4 0x1412840c0
namespace ns_BSTValueEventSink_PipboyLightEvent_scalar_deleting_dtor {
extern const void* const BSTValueEventSink_PipboyLightEvent_vftable[];
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;
void BSTEventSource_PipboyLightEvent_UnregisterSink(void* source, void* sink);
extern const void* const BSTEventSink_PipboyLightEvent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTValueEventSinkOfPipboyLightEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTValueEventSinkOfPipboyLightEvent(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSTValueEventSink_PipboyLightEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent) {
        BSTEventSource_PipboyLightEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent + 0x10, object);
    }
    auto active = static_cast<unsigned char*>(object) + 9;
    if (*active) {
        *active = 0;
    }
    *static_cast<const void* const**>(object) = BSTEventSink_PipboyLightEvent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTValueEventSink_PipboyLightEvent_scalar_deleting_dtor

// @f4 0x141284150
namespace ns_BSTGlobalEvent_EventSource_PowerArmorLightData_scalar_deleting_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_PowerArmorLightData;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_PowerArmorLightData_scalar_deleting_dtor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_PowerArmorLightData_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_PowerArmorLightData_scalar_deleting_dtor(uint32_t flags)
{
    BSTEventSource_PowerArmorLightData_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_PowerArmorLightData = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PowerArmorLightData_scalar_deleting_dtor

// @f4 0x1412841c0
namespace ns_BSTGlobalEvent_EventSource_RequestHUDModesEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_RequestHUDModesEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfRequestHUDModesEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfRequestHUDModesEvent(void* object, uint32_t flags) {
    BSTEventSource_RequestHUDModesEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_RequestHUDModesEvent_scalar_deleting_dtor

// @f4 0x141284230
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PipboyLightEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventPipboyLightEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventPipboyLightEvent(void* object, uint32_t flags) {
    BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_PipboyLightEvent

// @f4 0x1412842a0
namespace ns_std_unique_ptr_scalar_deleting_dtor_HUDComponentBase {

struct ObjectOwner
{
    HUDComponentBase* object;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ObjectOwner* std_unique_ptr_scalar_deleting_dtor_HUDComponentBase(ObjectOwner* owner, uint32_t deletionFlags)
{
    delete owner->object;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, false);
    }
    return owner;
}
}   // namespace ns_std_unique_ptr_scalar_deleting_dtor_HUDComponentBase

// @f4 0x141284310
namespace ns_DirectionalHitIndicators_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberf8
{
	char data[0x18];
};

struct Member110
{
	char data[0x8];
};

struct DirectionalHitIndicators
{
	char pad00[0xf8];
	Memberf8 DirectionalHitIndicatorsA;
	Member110 CurrentDirectionalHitIndicatorResultEvent;
};
void BSTValueEventSink_DirectionalHitIndicatorResultEvent_dtor(void* apThis);
void BSTArray_dtor_FlashDirectionalHitIndicators(void* apThis);
void HUDComponentBase_dtor(DirectionalHitIndicators* apThis);

DirectionalHitIndicators* DirectionalHitIndicators_scalar_deleting_dtor(DirectionalHitIndicators* apThis, unsigned int auiFlags)
{
	BSTValueEventSink_DirectionalHitIndicatorResultEvent_dtor(&apThis->CurrentDirectionalHitIndicatorResultEvent);
	BSTArray_dtor_FlashDirectionalHitIndicators(&apThis->DirectionalHitIndicatorsA);
	HUDComponentBase_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_DirectionalHitIndicators_scalar_deleting_dtor

// @f4 0x141284380
namespace ns_ExplosiveIndicators_scalar_deleting_dtor {
struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state) throw();  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned) throw();

	static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern int32_t MemoryManager_Instance_uiinitFence;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

struct IndicatorList
{
	~IndicatorList() { BSTArray_dtor_FlashExplosiveIndicators(); }
	void BSTArray_dtor_FlashExplosiveIndicators() throw();

	uint8_t storage[0x18];
};

struct IndicatorMap
{
	~IndicatorMap() { BSTValueEventSink_ExplosiveIndicatorResultEvent_dtor(); }
	void BSTValueEventSink_ExplosiveIndicatorResultEvent_dtor() throw();

	uint8_t storage[0x30];
};

// The base class part (its destructor is called by address).
struct IndicatorsBase
{
	~IndicatorsBase() { HUDComponentBase_dtor(); }

	void HUDComponentBase_dtor() throw();  // base class destructor

	uint8_t storage[0xF8];
};

// src: RTTI owner (ExplosiveIndicators, virtual function slot 0) - scalar deleting destructor
struct ExplosiveIndicators : IndicatorsBase
{
	ExplosiveIndicators* ExplosiveIndicators_scalar_deleting_dtor(uint32_t a_flags);

	IndicatorList list;        // 0F8
	IndicatorMap  map;         // 110
};

ExplosiveIndicators* ExplosiveIndicators::ExplosiveIndicators_scalar_deleting_dtor(uint32_t a_flags)
{
	this->~ExplosiveIndicators();
	if (a_flags & 1)
		MemoryManager::GetSingleton().Deallocate(this, false);
	return this;
}
}   // namespace ns_ExplosiveIndicators_scalar_deleting_dtor

// @f4 0x1412843f0
namespace ns_HUDFlashLightWidget_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDFlashLightWidget_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDFlashLightWidget_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDFlashLightWidget_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_HUDFlashLightWidget_scalar_deleting_dtor

// @f4 0x141284450
namespace ns_HUDLocationText_scalar_deleting_dtor {
class HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// Pooled string handle; its destructor releases the pool entry.
struct BSFixedString
{
    const char* data;
    void BSFixedString_dtor();
};

// Queue of pending location texts.
struct LocationTextQueue
{
    void* head;
    void BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_dtor();
};

// HUDLocationText  // src: RTTI
// Its own members start at +0x108, after the HUD component base (destroyed by HUDComponentBase_dtor).
struct HUDLocationText
{
    const void* const* vtable;

    void HUDComponentBase_dtor();
    HUDLocationText* HUDLocationText_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: destroys the two members in reverse order, runs the base destructor, then frees the block
// when asked.
HUDLocationText* HUDLocationText::HUDLocationText_scalar_deleting_dtor(uint32_t flags)
{
    reinterpret_cast<LocationTextQueue*>(reinterpret_cast<char*>(this) + 0x110)->BSTObjectArena_ThrottleMessageData_BSTObjectArenaHeapAlloc_8_dtor();
    reinterpret_cast<BSFixedString*>(reinterpret_cast<char*>(this) + 0x108)->BSFixedString_dtor();
    HUDComponentBase_dtor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_HUDLocationText_scalar_deleting_dtor

// @f4 0x1412844c0
namespace ns_HUDMenu_scalar_deleting_dtor {
extern "C" void HUDMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct HUDMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *HUDMenu_scalar_deleting_dtor(unsigned int flag);
};

void *HUDMenu::HUDMenu_scalar_deleting_dtor(unsigned int flag)
{
    HUDMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_HUDMenu_scalar_deleting_dtor

// @f4 0x141284500
namespace ns_HUDPowerArmorLowBatterWarningText_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDPowerArmorLowBatterWarningText_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDPowerArmorLowBatterWarningText_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDPowerArmorLowBatterWarningText_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_HUDPowerArmorLowBatterWarningText_scalar_deleting_dtor

// @f4 0x141284560
namespace ns_HUDStealthMeter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void HUDComponentBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HUDStealthMeter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HUDComponentBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_HUDStealthMeter_scalar_deleting_dtor

// @f4 0x1412845c0
namespace ns_PowerArmorHUDUtils_MainStatusHandler_scalar_deleting_dtor {
// The sink that tracks the power-armor status shown in the HUD, registered for MainStatus stage events. // src: RTTI
namespace PowerArmorHUDUtils {
class MainStatusHandler {
public:
    void* vftable;
};
}

extern const unsigned char PowerArmorHUDUtils_MainStatusHandler_vftable[];  // MainStatusHandler vtable // src: RTTI
extern const unsigned char BSTEventSink_MainStatus_StageEvent_vftable[];  // BSTEventSink<MainStatus::StageEvent> vtable // src: RTTI
extern unsigned char MemoryManager_Instance_cbuffer[];        // memory manager instance buffer
extern unsigned MemoryManager_Instance_uiinitFence;               // init fence

// MainStatus::UnregisterForStageEvents // src: PDB 1.10.155
void MainStatus_UnregisterForStageEvents(PowerArmorHUDUtils::MainStatusHandler* handler);
// MemoryManager::UpdateInitState // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* initState, unsigned* initFence);
// MemoryManager::Deallocate // src: PDB 1.10.155
void* MemoryManager_Deallocate(unsigned char* memory, void* memoryBlock, bool zeroFill);

// Scalar deleting destructor (virtual slot 0): restores the handler vtable, unregisters the sink from the
// main-status stage events, drops back to the base vtable, and frees the handler through the memory manager
// when the caller set the deleting flag. // src: PDB 1.10.155
PowerArmorHUDUtils::MainStatusHandler* PowerArmorHUDUtils_MainStatusHandler_scalar_deleting_dtor(PowerArmorHUDUtils::MainStatusHandler* handler, int flags)
{
    handler->vftable = (void*)PowerArmorHUDUtils_MainStatusHandler_vftable;
    MainStatus_UnregisterForStageEvents(handler);
    handler->vftable = (void*)BSTEventSink_MainStatus_StageEvent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, handler, false);
    }
    return handler;
}
}   // namespace ns_PowerArmorHUDUtils_MainStatusHandler_scalar_deleting_dtor

// @f4 0x141284630
namespace ns_PowerArmorGeometry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PowerArmorGeometry_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PowerArmorGeometry_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PowerArmorGeometry_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PowerArmorGeometry_scalar_deleting_dtor

// @f4 0x141284690
namespace ns_PowerArmorHUDMenu_scalar_deleting_dtor {
extern "C" void PowerArmorHUDMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct PowerArmorHUDMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *PowerArmorHUDMenu_scalar_deleting_dtor(unsigned int flag);
};

void *PowerArmorHUDMenu::PowerArmorHUDMenu_scalar_deleting_dtor(unsigned int flag)
{
    PowerArmorHUDMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_PowerArmorHUDMenu_scalar_deleting_dtor

// @f4 0x1412846d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ExitPowerArmor_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkExitPowerArmor_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkExitPowerArmor_EventPtrArray::Add(BSTEventSinkExitPowerArmor_Event* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkExitPowerArmor_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkExitPowerArmor_Event**>(data)[index]) BSTEventSinkExitPowerArmor_Event*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ExitPowerArmor_Event_BSTArrayHeapAllocator_Add

// @f4 0x141284730  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_PreloadPowerArmor_Event_BSTArrayHeapAllocator_Add {
// BSTArray<void*, BSTArrayHeapAllocator>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a pointer and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_BSTEventSink_PreloadPowerArmor_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(aValue));
    if (index != uint32_t(-1))
        ::new (static_cast<void**>(array->data) + index) void*(aValue);
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PreloadPowerArmor_Event_BSTArrayHeapAllocator_Add

// @f4 0x141284790  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_PowerArmorLightData_BSTArrayHeapAllocator_Add {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkPowerArmorLightData* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPowerArmorLightDataPtrArray::Add(BSTEventSinkPowerArmorLightData* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPowerArmorLightData*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPowerArmorLightData**>(data)[index]) BSTEventSinkPowerArmorLightData*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PowerArmorLightData_BSTArrayHeapAllocator_Add

// @f4 0x1412847f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_RequestHUDModesEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkRequestHUDModesEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkRequestHUDModesEventPtrArray::Add(BSTEventSinkRequestHUDModesEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkRequestHUDModesEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkRequestHUDModesEvent**>(data)[index]) BSTEventSinkRequestHUDModesEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_RequestHUDModesEvent_BSTArrayHeapAllocator_Add

// @f4 0x141284850  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_PipboyLightEvent {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSTValueRequestEventPipboyLightEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::Add(BSTEventSinkBSTValueRequestEventPipboyLightEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSTValueRequestEventPipboyLightEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSTValueRequestEventPipboyLightEvent**>(data)[index]) BSTEventSinkBSTValueRequestEventPipboyLightEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PipboyLightEvent

// @f4 0x1412848b0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_HUDComponentBase {
// BSTSmallArrayHeapAllocator<256> storage: capacity/flag word, then either the
// inline element buffer or the heap block, then the shared array base.  // src: PDB 1.10.155
struct HudComponentArray {
    uint32_t Core;  // bit 31: using the inline buffer; bits 0..30: capacity
    uint32_t pad;
    union {
        void* pExternal;
        uint64_t Buffer[32];
    };
    BSTArrayBase base;  // offset 0x108
};

// A component reference held by the array.  // src: PDB 1.10.155
struct HudComponentBase;
struct HudComponentPtr {
    HudComponentBase* pObject;
};

extern const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable[];  // BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<256>>

// The allocator callback value passed to AddUninitialized.  // src: PDB 1.10.155
struct HudComponentArrayFunctor {
    const void* vftable;
    HudComponentArray* allocator;

    HudComponentArrayFunctor(HudComponentArray* a) : vftable(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_256_vftable), allocator(a) {}
};

// BSTArray<std::unique_ptr<HUDComponentBase>, BSTSmallArrayHeapAllocator<256>>::Add  // src: PDB 1.10.155
uint32_t BSTArray_Add_HUDComponentBase(HudComponentArray* array, HudComponentPtr* amValue)
{
    uint32_t core = array->Core;
    HudComponentArrayFunctor functor(array);
    uint32_t index = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        core & 0x7FFFFFFF, sizeof(HudComponentBase*));

    HudComponentBase** data;
    if (array->Core & 0x80000000u)
        data = reinterpret_cast<HudComponentBase**>(array->Buffer);
    else
        data = static_cast<HudComponentBase**>(array->pExternal);

    HudComponentBase** slot = data + index;
    if (slot != nullptr) {
        HudComponentBase* component = amValue->pObject;
        amValue->pObject = nullptr;
        *slot = component;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_HUDComponentBase

// @f4 0x141284930  bscore/BSTArray.inl:584
namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_Add_HUDMenu {
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable;
extern "C" void BSFixedString_ctor_2(void* dst, void* src);

struct Cls {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

extern "C" uint32_t BSTArray_HUDModeType_BSTArrayHeapAllocator_Add(Cls* self, void* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(self);
    *reinterpret_cast<void**>(&functor) = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    uint32_t index = reinterpret_cast<BSTArrayBase*>(&self->size)->AddUninitialized(functor, self->capacity, 8);
    *reinterpret_cast<void**>(&functor) = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFFU) {
        void* slot = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 8;
        if (slot != nullptr) {
            BSFixedString_ctor_2(slot, aValue);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_Add_HUDMenu

// @f4 0x1412849b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ExitPowerArmor {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkExitPowerArmor_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkExitPowerArmor_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_ExitPowerArmor

// @f4 0x1412849f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PreloadPowerArmor {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPreloadPowerArmor_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPreloadPowerArmor_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_PreloadPowerArmor

// @f4 0x141284a30  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PowerArmorLightData {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPowerArmorLightDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPowerArmorLightData*));
}
}   // namespace ns_BSTArray_AddUninitialized_PowerArmorLightData

// @f4 0x141284a70  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_RequestHUDModesEvent {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRequestHUDModesEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRequestHUDModesEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_RequestHUDModesEvent

// @f4 0x141284ab0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PipboyLightEvent {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventPipboyLightEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTValueRequestEvent_PipboyLightEvent

// @f4 0x141284af0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HUDComponentBase {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x100>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_HUDComponentBase();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_HUDComponentBase()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x100> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_HUDComponentBase

// @f4 0x141284b30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_ExitPowerArmor_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkExitPowerArmor_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ExitPowerArmor_Event_BSTArrayHeapAllocator_Clear

// @f4 0x141284b60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PreloadPowerArmor {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPreloadPowerArmor_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PreloadPowerArmor

// @f4 0x141284b90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_PowerArmorLightData_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPowerArmorLightDataPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PowerArmorLightData_BSTArrayHeapAllocator_Clear

// @f4 0x141284bc0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_RequestHUDModesEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkRequestHUDModesEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_RequestHUDModesEvent_BSTArrayHeapAllocator_Clear

// @f4 0x141284bf0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_PipboyLightEvent {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PipboyLightEvent

// @f4 0x141284c20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_HUDComponentBase {
// src: PC_PDB_2019 0x141284c20
// void BSTArray<std::unique_ptr<HUDComponentBase>, BSTSmallArrayHeapAllocator<256> >::Clear(bool abFreeMemory)
// (Game/Interface/Menus/HUDMenu.cpp): deletes the owned components and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};


template void BSTArray<std::unique_ptr<HUDComponentBase>, BSTSmallArrayHeapAllocator<256> >::Clear(bool abFreeMemory);
}   // namespace ns_BSTArray_Clear_HUDComponentBase

// @f4 0x141284cb0  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_CurrentRadiationSourceCount_CopyEventData {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x04
};




template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<uint32_t> OptionalValue;     // +0x00
        bool EventReceived;     // +0x08
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x14
};

// src: PC_PDB_2019 0x141284cb0
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<CurrentRadiationSourceCount>::BSTEventValueData
BSTValueEventSink<CurrentRadiationSourceCount>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_CurrentRadiationSourceCount_CopyEventData

// @f4 0x141284f10  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_PipboyLightEvent_CopyEventData {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    BSSpinLock_Lock(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_BSTValueEventSink_PipboyLightEvent_CopyEventData

// @f4 0x141285040  bsmenu/tmenufactory.h:49
namespace ns_TMenuFactory_PowerArmorHUDMenu_g_pPowerArmorHUDMenuNameA_CreateMenu {
extern unsigned __int64 Scaleform_Memory_pGlobalHeap;
extern __declspec(thread) int etMemContextS;

struct PowerArmorHUDMenu;

struct MemoryHeap {
    void** vtable;
};

void* PowerArmorHUDMenu_ctor(void* pMenu, const UIMessage* pMessage);

struct AllocationTagScope {
    int saved;
    AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

// TMenuFactory<PowerArmorHUDMenu,&g_pPowerArmorHUDMenuNameA>::CreateMenu  // src: PDB 1.10.155
PowerArmorHUDMenu* TMenuFactory_PowerArmorHUDMenu_g_pPowerArmorHUDMenuNameA_CreateMenu(const UIMessage* arMessage)
{
    AllocationTagScope scope(0x42);
    MemoryHeap* heap = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
    PowerArmorHUDMenu* result = (PowerArmorHUDMenu*)((void* (__fastcall*)(MemoryHeap*, unsigned int, void*))heap->vtable[10])(heap, 240, nullptr);
    if (result != nullptr)
    {
        result = (PowerArmorHUDMenu*)PowerArmorHUDMenu_ctor(result, arMessage);
        etMemContextS = scope.saved;
        return result;
    }
    etMemContextS = scope.saved;
    return result;
}
}   // namespace ns_TMenuFactory_PowerArmorHUDMenu_g_pPowerArmorHUDMenuNameA_CreateMenu

// @f4 0x141285100  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ExitPowerArmor {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_ExitPowerArmor()
{
}
}   // namespace ns_BSTArray_DestructItems_ExitPowerArmor

// @f4 0x141285110  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_PreloadPowerArmor {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_PreloadPowerArmor()
{
}
}   // namespace ns_BSTArray_DestructItems_PreloadPowerArmor

// @f4 0x141285120  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_PowerArmorLightData()
{
}

// @f4 0x141285130  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_RequestHUDModesEvent()
{
}

// @f4 0x141285140  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_PipboyLightEvent()
{
}

// @f4 0x141285150  bscore/BSTArray.inl:1452
struct Element
{
    virtual ~Element();
};

struct ElementStorage
{
    uint32_t capacityAndFlags;
    union
    {
        Element** allocation;
        Element* inlineElements[1];
    };

    Element** Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineElements : allocation;
    }
};

void BSTArray_DestructItems_HUDComponentBase(ElementStorage* storage, uint32_t first, uint32_t count)
{
    Element** cursor = storage->Data() + first;
    if (count)
    {
        size_t remaining = count;
        do
        {
            delete *cursor;
            ++cursor;
        } while (--remaining);
    }
}

// @f4 0x141285230  bscore/bstsingleton.h:184
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PowerArmorGeometry_QBuffer_cBuffer;
Singleton* PowerArmorGeometry_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_PowerArmorGeometry_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry)
        BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry = PowerArmorGeometry_ctor(&BSTSingletonSDMOpStaticBuffer_PowerArmorGeometry_QBuffer_cBuffer);
}

// @f4 0x141285260  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_PowerArmorGeometry {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_PowerArmorGeometry_QBuffer_cBuffer;
Singleton* PowerArmorGeometry_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_PowerArmorGeometry()
{
    if (!BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry)
        BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry = PowerArmorGeometry_ctor(&BSTSingletonSDMOpStaticBuffer_PowerArmorGeometry_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_PowerArmorGeometry

// @f4 0x141285290  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_PowerArmorLightData {
// BSTGlobalEvent::EventSource<PowerArmorLightData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePowerArmorLightData {
public:
    virtual ~BSTGlobalEvent_EventSourcePowerArmorLightData();
};

extern BSTGlobalEvent_EventSourcePowerArmorLightData* BSTSingletonSDMBase_pinstanceS_PowerArmorLightData;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PowerArmorLightData>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePowerArmorLightDataSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePowerArmorLightDataSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PowerArmorLightData) {
        BSTSingletonSDMBase_pinstanceS_PowerArmorLightData->~BSTGlobalEvent_EventSourcePowerArmorLightData();
        BSTSingletonSDMBase_pinstanceS_PowerArmorLightData = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_PowerArmorLightData

// @f4 0x1412852c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_RequestHUDModesEvent {
// BSTGlobalEvent::EventSource<RequestHUDModesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRequestHUDModesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRequestHUDModesEvent();
};

extern BSTGlobalEvent_EventSourceRequestHUDModesEvent* BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<RequestHUDModesEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceRequestHUDModesEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRequestHUDModesEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent) {
        BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent->~BSTGlobalEvent_EventSourceRequestHUDModesEvent();
        BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_RequestHUDModesEvent

// @f4 0x1412852f0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PipboyLightEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSTValueRequestEvent_PipboyLightEvent

// @f4 0x141285320  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_PowerArmorGeometry_BSTSingletonSDMOpStaticBuffer_KillSDM {
// PowerArmorGeometry: the singleton object (destroyed through its virtual destructor).
class PowerArmorGeometry {
public:
    virtual ~PowerArmorGeometry();
};

extern PowerArmorGeometry* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<PowerArmorGeometry,BSTSingletonSDMOpStaticBuffer>
struct PowerArmorGeometrySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PowerArmorGeometrySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry_global) {
        BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry_global->~PowerArmorGeometry();
        BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_PowerArmorGeometry_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141285350  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_PowerArmorLightData {
// BSTGlobalEvent::EventSource<PowerArmorLightData>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePowerArmorLightData {
public:
    virtual ~BSTGlobalEvent_EventSourcePowerArmorLightData();
};

extern BSTGlobalEvent_EventSourcePowerArmorLightData* BSTSingletonSDMBase_pinstanceS_PowerArmorLightData;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PowerArmorLightData>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PowerArmorLightData>>>>
struct BSTGlobalEvent_EventSourcePowerArmorLightDataSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePowerArmorLightDataSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PowerArmorLightData) {
        BSTSingletonSDMBase_pinstanceS_PowerArmorLightData->~BSTGlobalEvent_EventSourcePowerArmorLightData();
        BSTSingletonSDMBase_pinstanceS_PowerArmorLightData = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_PowerArmorLightData

// @f4 0x141285380  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_RequestHUDModesEvent {
// BSTGlobalEvent::EventSource<RequestHUDModesEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceRequestHUDModesEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceRequestHUDModesEvent();
};

extern BSTGlobalEvent_EventSourceRequestHUDModesEvent* BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<RequestHUDModesEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<RequestHUDModesEvent>>>>
struct BSTGlobalEvent_EventSourceRequestHUDModesEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceRequestHUDModesEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent) {
        BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent->~BSTGlobalEvent_EventSourceRequestHUDModesEvent();
        BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_RequestHUDModesEvent

// @f4 0x1412853b0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PipboyLightEvent {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent->~BSTGlobalEvent_EventSourceBSTValueRequestEventPipboyLightEvent();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSTValueRequestEvent_PipboyLightEvent

// @f4 0x1412853e0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_PowerArmorGeometry {
// PowerArmorGeometry: the singleton object (destroyed through its virtual destructor).
class PowerArmorGeometry {
public:
    virtual ~PowerArmorGeometry();
};

extern PowerArmorGeometry* BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<PowerArmorGeometry,BSTSingletonSDMOpStaticBuffer<PowerArmorGeometry>>>
struct PowerArmorGeometrySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void PowerArmorGeometrySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry_global) {
        BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry_global->~PowerArmorGeometry();
        BSTSingletonSDMBase_pinstanceS_PowerArmorGeometry_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_PowerArmorGeometry

// @f4 0x141285420  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ExitPowerArmor {
struct BSTEventSinkExitPowerArmor_Event;  // BSTEventSink<ExitPowerArmor::Event>

// BSTArray<BSTEventSink<ExitPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkExitPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkExitPowerArmor_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkExitPowerArmor_Event*));
}
}   // namespace ns_BSTArray_MoveItems_ExitPowerArmor

// @f4 0x141285450  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PreloadPowerArmor {
struct BSTEventSinkPreloadPowerArmor_Event;  // BSTEventSink<PreloadPowerArmor::Event>

// BSTArray<BSTEventSink<PreloadPowerArmor::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkPreloadPowerArmor_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPreloadPowerArmor_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPreloadPowerArmor_Event*));
}
}   // namespace ns_BSTArray_MoveItems_PreloadPowerArmor

// @f4 0x141285480  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PowerArmorLightData {
struct BSTEventSinkPowerArmorLightData;  // BSTEventSink<PowerArmorLightData>

// BSTArray<BSTEventSink<PowerArmorLightData>*, BSTArrayHeapAllocator>
struct BSTEventSinkPowerArmorLightDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPowerArmorLightDataPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPowerArmorLightData*));
}
}   // namespace ns_BSTArray_MoveItems_PowerArmorLightData

// @f4 0x1412854b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_RequestHUDModesEvent {
struct BSTEventSinkRequestHUDModesEvent;  // BSTEventSink<RequestHUDModesEvent>

// BSTArray<BSTEventSink<RequestHUDModesEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRequestHUDModesEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRequestHUDModesEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkRequestHUDModesEvent*));
}
}   // namespace ns_BSTArray_MoveItems_RequestHUDModesEvent

// @f4 0x1412854e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PipboyLightEvent {
struct BSTEventSinkBSTValueRequestEventPipboyLightEvent;  // BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<PipboyLightEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventPipboyLightEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTValueRequestEventPipboyLightEvent*));
}
}   // namespace ns_BSTArray_MoveItems_PipboyLightEvent

// @f4 0x141285510  bscore/BSTArray.inl:1478
namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_MoveItems {
struct HUDModeType;  // HUDModeType

// BSTArray<HUDModeType, BSTArrayHeapAllocator>
struct HUDModeTypeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void HUDModeTypeArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(HUDModeType) */);
}
}   // namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_MoveItems

// @f4 0x141285540  bscore/bstevent.h:207
namespace ns_BSTEventSource_ExitPowerArmor_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ExitPowerArmor_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ExitPowerArmor_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ExitPowerArmor_Event_Notify

// @f4 0x141285840  bscore/bstevent.h:207
namespace ns_BSTEventSource_PreloadPowerArmor_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PreloadPowerArmor_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PreloadPowerArmor_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PreloadPowerArmor_Event_Notify

// @f4 0x141285b40  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDModeEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_HUDModeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HUDModeEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_HUDModeEvent_Notify

// @f4 0x141285e40  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDReinitializedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_HUDReinitializedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_HUDReinitializedEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_HUDReinitializedEvent_Notify

// @f4 0x141286140  bscore/bstevent.h:207
namespace ns_BSTEventSource_PowerArmorLightData_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PowerArmorLightData_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PowerArmorLightData_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PowerArmorLightData_Notify

// @f4 0x141286440  bscore/bstevent.h:207
namespace ns_BSTEventSource_RequestHUDModesEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_RequestHUDModesEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_RequestHUDModesEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_RequestHUDModesEvent_Notify

// @f4 0x141286740  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_CurrentRadiationSourceCount_Notify

// @f4 0x141286a40  bscore/bstevent.h:207
namespace ns_BSTEventSource_Notify_DirectionalHitIndicatorResultEvent {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify_DirectionalHitIndicatorResultEvent(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Notify_DirectionalHitIndicatorResultEvent(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_Notify_DirectionalHitIndicatorResultEvent

// @f4 0x141286d40  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ExplosiveIndicatorResultEvent_Notify

// @f4 0x141287040  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PipboyLightEvent_Notify

// @f4 0x141287360  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_CurrentRadiationSourceCount_OnEventReceived {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            uint32_t remaining = lockCount - 1;
            if (remaining == 0) {
                lock->owningThread = remaining;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

struct OptionalUInt32 {
    uint32_t value;
    bool hasValue;

    OptionalUInt32& operator=(const OptionalUInt32& other)
    {
        if (&other != this) {
            if (other.hasValue) {
                if (hasValue) {
                    value = other.value;
                } else {
                    value = other.value;
                    hasValue = true;
                }
            } else if (hasValue) {
                hasValue = false;
            }
        }
        return *this;
    }
};

struct LockedOptionalValue {
    void SetValue(const OptionalUInt32& newValue);

    void* vtable;
    OptionalUInt32 current;
    bool dirty;
    BSSpinLock lock;
};

// src: reasoned name (assigns the optional value under the lock and marks it dirty)
void LockedOptionalValue::SetValue(const OptionalUInt32& arRHS)
{
    BSAutoLock guard(&lock);
    current = arRHS;
    dirty = true;
}
}   // namespace ns_BSTValueEventSink_CurrentRadiationSourceCount_OnEventReceived

// @f4 0x1412874e0  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_PipboyLightEvent_OnEventReceived {
// BSTValueEventSink_PipboyLightEvent_OnEventReceived: under the object's spin lock, copies an optional byte into the object's own and marks the object
// changed. The shared BSSpinLock (scoped lock and unlock after CommonLibF4's BSAutoLock); the object and the optional
// value are private stand-ins.

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        BSSpinLock_Lock(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct OptionalByte
{
    OptionalByte& operator=(const OptionalByte& other)
    {
        if (&other != this)
        {
            if (other.hasValue)
            {
                if (hasValue)
                    value = other.value;
                else
                    Emplace(other.value);
            }
            else if (hasValue)
            {
                Reset();
            }
        }
        return *this;
    }

    void Emplace(uint8_t newValue)
    {
        value = newValue;
        hasValue = true;
    }

    void Reset() { hasValue = false; }

    uint8_t value;
    bool hasValue;
};

struct LockedSetting
{
    void BSTValueEventSink_PipboyLightEvent_OnEventReceived(const OptionalByte& newValue);

    uint8_t unknown000[8];
    OptionalByte value;
    bool changed;
    uint8_t unknown00b[1];
    BSSpinLock lock;
};

void LockedSetting::BSTValueEventSink_PipboyLightEvent_OnEventReceived(const OptionalByte& arRHS)
{
    AutoLock guard(lock);
    value = arRHS;
    changed = true;
}
}   // namespace ns_BSTValueEventSink_PipboyLightEvent_OnEventReceived

// @f4 0x141287580  bscore/BSTValueEvent.h:210
void BSTValueEventSink_CurrentRadiationSourceCount_OnEventReceived();

int BSTValueEventSink_CurrentRadiationSourceCount_ProcessEvent()
{
    BSTValueEventSink_CurrentRadiationSourceCount_OnEventReceived();
    return 0;
}

// @f4 0x141287590  bscore/BSTValueEvent.h:210
struct RequestQueue;
struct Request;

void BSTValueEventSink_DirectionalHitIndicatorResultEvent_OnEventReceived(RequestQueue* queue, const Request& request);

uint32_t BSTValueEventSink_DirectionalHitIndicatorResultEvent_ProcessEvent(RequestQueue* queue, const Request& request)
{
    BSTValueEventSink_DirectionalHitIndicatorResultEvent_OnEventReceived(queue, request);
    return 0;
}

// @f4 0x1412875a0  bscore/BSTValueEvent.h:210
void BSTValueEventSink_ExplosiveIndicatorResultEvent_OnEventReceived();

int BSTValueEventSink_ExplosiveIndicatorResultEvent_ProcessEvent()
{
    BSTValueEventSink_ExplosiveIndicatorResultEvent_OnEventReceived();
    return 0;
}

// @f4 0x1412875b0  bscore/BSTValueEvent.h:210
namespace ns_BSTValueEventSink_PipboyLightEvent_ProcessEvent {
void BSTValueEventSink_PipboyLightEvent_OnEventReceived();

int BSTValueEventSink_PipboyLightEvent_ProcessEvent()
{
    BSTValueEventSink_PipboyLightEvent_OnEventReceived();
    return Continue;
}
}   // namespace ns_BSTValueEventSink_PipboyLightEvent_ProcessEvent

// @f4 0x1412875c0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_PowerArmorLightData_ProcessEvent {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_PowerArmorLightData;
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int BSTGlobalEvent_EventSource_PowerArmorLightData_ProcessEvent(void* source, void*, void* apEventSource) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, source);
    if (BSTSingletonSDMBase_pinstanceS_PowerArmorLightData) {
        BSTSingletonSDMBase_pinstanceS_PowerArmorLightData->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_PowerArmorLightData = nullptr;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PowerArmorLightData_ProcessEvent

// @f4 0x141287600  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_RequestHUDModesEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct RequestHUDModesEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<RequestHUDModesEvent >* BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<RequestHUDModesEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent) {
        BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_RequestHUDModesEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_RequestHUDModesEvent_ProcessEvent

// @f4 0x141287640  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PipboyLightEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};


// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

class PipboyLightEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent > >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PipboyLightEvent > >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent->~EventSource();
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PipboyLightEvent = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ProcessEvent_PipboyLightEvent

// @f4 0x141287680  game/interface/menus/HUDMenu.cpp:304
namespace ns_PowerArmorHUDUtils_MainStatusHandler_ProcessEvent {
void PowerArmorHUDUtils_InitPAHUDActorValuePointers(void* object, const uint32_t& value);

int PowerArmorHUDUtils_MainStatusHandler_ProcessEvent(void* object, const uint32_t& arEvt)
{
    if (arEvt == 2)
        PowerArmorHUDUtils_InitPAHUDActorValuePointers(object, arEvt);
    return Continue;
}
}   // namespace ns_PowerArmorHUDUtils_MainStatusHandler_ProcessEvent

// @f4 0x1412878d0  bscore/bstevent.h:131
namespace ns_BSTEventSource_CurrentRadiationSourceCount_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_CurrentRadiationSourceCount_RegisterSink

// @f4 0x141287a80  bscore/bstevent.h:131
namespace ns_BSTEventSource_ExitPowerArmor_Event_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_ExitPowerArmor_Event_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_ExitPowerArmor_Event_RegisterSink

// @f4 0x141287c30  bscore/bstevent.h:131
namespace ns_BSTEventSource_PreloadPowerArmor_Event_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_PreloadPowerArmor_Event_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_PreloadPowerArmor_Event_RegisterSink

// @f4 0x141287de0  bscore/bstevent.h:131
namespace ns_BSTEventSource_PowerArmorLightData_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_PowerArmorLightData_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_PowerArmorLightData_RegisterSink

// @f4 0x141287f90  bscore/bstevent.h:131
namespace ns_BSTEventSource_RequestHUDModesEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(pSink);
        }
    } else {
        if (sinks.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(pSink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_RequestHUDModesEvent_RegisterSink

// @f4 0x141288140  bscore/bstevent.h:131
namespace ns_BSTEventSource_DirectionalHitIndicatorResultEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_DirectionalHitIndicatorResultEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_DirectionalHitIndicatorResultEvent_RegisterSink

// @f4 0x1412882f0  bscore/bstevent.h:131
namespace ns_BSTEventSource_ExplosiveIndicatorResultEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_ExplosiveIndicatorResultEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_ExplosiveIndicatorResultEvent_RegisterSink

// @f4 0x1412884a0  bscore/bstevent.h:131
namespace ns_BSTEventSource_PipboyLightEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_PipboyLightEvent_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_PipboyLightEvent_RegisterSink

// @f4 0x141288650  bscore/BSTArray.inl:1040
namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_Remove {

void BSFixedString_dtor(FixedString* string);
void BSTArrayBase_MoveItems(uint32_t* count, void* entries, uint32_t destinationIndex,
                   uint32_t sourceIndex, uint32_t countToMove, uint32_t stride);

inline void DestroyStrings(FixedString* string, uint32_t count)
{
    if (count)
    {
        size_t remaining = count;
        do
        {
            BSFixedString_dtor(string);
            ++string;
        } while (--remaining);
    }
}

struct StringArray
{
    FixedString* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    void BSTArray_HUDModeType_BSTArrayHeapAllocator_Remove(uint32_t first, uint32_t length);
};

void StringArray::BSTArray_HUDModeType_BSTArrayHeapAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == count)
    {
        if (entries)
        {
            DestroyStrings(entries, count);
            count = 0;
        }
    }
    else
    {
        DestroyStrings(entries + aiIndex, aiHowMany);
        BSTArrayBase_MoveItems(&count, entries, aiIndex, aiIndex + aiHowMany, count - aiIndex - aiHowMany, sizeof(FixedString));
        count -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_Remove

// @f4 0x141288710  bscore/BSTArray.inl:1076
namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_RemoveAt {

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x141288710
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<HUDModeType> BSTArray<HUDModeType, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<HUDModeType>);
}   // namespace ns_BSTArray_HUDModeType_BSTArrayHeapAllocator_RemoveAt

// @f4 0x141288780  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ExitPowerArmor {
void BSTArray_RemoveFast_ExitPowerArmor(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ExitPowerArmor

// @f4 0x1412887e0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PreloadPowerArmor {
void BSTArray_RemoveFast_PreloadPowerArmor(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PreloadPowerArmor

// @f4 0x141288840  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PowerArmorLightData {
void BSTArray_RemoveFast_PowerArmorLightData(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PowerArmorLightData

// @f4 0x1412888a0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_RequestHUDModesEvent {
void BSTArray_RemoveFast_RequestHUDModesEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_RequestHUDModesEvent

// @f4 0x141288900  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_PipboyLightEvent(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x141288960  bscore/bstevent.h:166
namespace ns_BSTEventSource_CurrentRadiationSourceCount_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_CurrentRadiationSourceCount(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_CurrentRadiationSourceCount_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BSTEventSink_CurrentRadiationSourceCount(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_CurrentRadiationSourceCount_UnregisterSink

// @f4 0x141288b00  bscore/bstevent.h:166
namespace ns_BSTEventSource_ExitPowerArmor_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_ExitPowerArmor(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_ExitPowerArmor(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ExitPowerArmor_Event_UnregisterSink

// @f4 0x141288ca0  bscore/bstevent.h:166
namespace ns_BSTEventSource_PreloadPowerArmor_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PreloadPowerArmor(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PreloadPowerArmor(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PreloadPowerArmor_Event_UnregisterSink

// @f4 0x141288e40  bscore/bstevent.h:166
namespace ns_BSTEventSource_PowerArmorLightData_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PowerArmorLightData(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PowerArmorLightData(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PowerArmorLightData_UnregisterSink

// @f4 0x141288fe0  bscore/bstevent.h:166
namespace ns_BSTEventSource_RequestHUDModesEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_RequestHUDModesEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_RequestHUDModesEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_RequestHUDModesEvent_UnregisterSink

// @f4 0x141289180  bscore/bstevent.h:166
namespace ns_BSTEventSource_DirectionalHitIndicatorResultEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_DirectionalHitIndicatorResultEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_DirectionalHitIndicatorResultEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_DirectionalHitIndicatorResultEvent_UnregisterSink

// @f4 0x141289320  bscore/bstevent.h:166
namespace ns_BSTEventSource_ExplosiveIndicatorResultEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTEventSink_ExplosiveIndicatorResultEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTEventSink_ExplosiveIndicatorResultEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ExplosiveIndicatorResultEvent_UnregisterSink

// @f4 0x1412894c0  bscore/bstevent.h:166
namespace ns_BSTEventSource_PipboyLightEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_PipboyLightEvent_UnregisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_BSTEventSink_PipboyLightEvent_BSTArrayHeapAllocator_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_PipboyLightEvent_UnregisterSink

// @f4 0x141289aa0  VC/Memory:1432
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_reset_HUDComponentBase(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}

// @f4 0x142ac8c80  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMenu

// @f4 0x142ac8cb0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac8cc0  bsresource/BSResourceEntryDB.h:534
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142ac8d10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMenu

// @f4 0x142ac8d20  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMenu);
}

// @f4 0x142ac8d30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDMenu

// @f4 0x142ac8d40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMenu

// @f4 0x142ac8d50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HUDMenu {
extern float DEG_1_HUDMenu;
extern float real_41700000;
extern float DEG_15_HUDMenu;

void init_DEG_15_HUDMenu()
{
	DEG_15_HUDMenu = real_41700000 * DEG_1_HUDMenu;
}
}   // namespace ns_init_DEG_15_HUDMenu

// @f4 0x142ac8d70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HUDMenu {
extern float DEG_TO_RAD_HUDMenu;
extern float DEG_1_HUDMenu;

void init_DEG_1_HUDMenu()
{
    DEG_1_HUDMenu = DEG_TO_RAD_HUDMenu;
}
}   // namespace ns_init_DEG_1_HUDMenu

// @f4 0x142ac8d90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDMenu, 0);
}

// @f4 0x142ac8da0  game/interface/menus/HUDMenu.cpp:195
namespace ns_init_HealthMeterFunc {
class BSFixedString;

extern BSFixedString HealthMeterFunc;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_HealthMeterFunc();
extern int atexit_atonexit(void (*cleanup)());

void init_HealthMeterFunc()
{
    BSFixedString_ctor_char(&HealthMeterFunc, "SetHealthMeterPercent");
    atexit_atonexit(atexit_HealthMeterFunc);
}
}   // namespace ns_init_HealthMeterFunc

// @f4 0x142ac8dd0  game/interface/menus/HUDMenu.cpp:198
namespace ns_init_MagickaFlashFunc {
class BSFixedString;

extern BSFixedString MagickaFlashFunc;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_MagickaFlashFunc();
extern int atexit_atonexit(void (*cleanup)());

void init_MagickaFlashFunc()
{
    BSFixedString_ctor_char(&MagickaFlashFunc, "StartMagickaBlinking");
    atexit_atonexit(atexit_MagickaFlashFunc);
}
}   // namespace ns_init_MagickaFlashFunc

// @f4 0x142ac8e00  game/interface/menus/HUDMenu.cpp:196
namespace ns_init_MagickaMeterFunc {
class BSFixedString;

extern BSFixedString MagickaMeterFunc;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_MagickaMeterFunc();
extern int atexit_atonexit(void (*cleanup)());

void init_MagickaMeterFunc()
{
    BSFixedString_ctor_char(&MagickaMeterFunc, "SetMagickaMeterPercent");
    atexit_atonexit(atexit_MagickaMeterFunc);
}
}   // namespace ns_init_MagickaMeterFunc

// @f4 0x142ac8e30  game/interface/menus/HUDMenu.cpp:199
namespace ns_init_StaminaFlashFunc {
class BSFixedString;

extern BSFixedString StaminaFlashFunc;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_StaminaFlashFunc();
extern int atexit_atonexit(void (*cleanup)());

void init_StaminaFlashFunc()
{
    BSFixedString_ctor_char(&StaminaFlashFunc, "StartStaminaBlinking");
    atexit_atonexit(atexit_StaminaFlashFunc);
}
}   // namespace ns_init_StaminaFlashFunc

// @f4 0x142ac8e60  game/interface/menus/HUDMenu.cpp:200
namespace ns_init_StaminaHideFunc {
class BSFixedString;

extern BSFixedString StaminaHideFunc;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_StaminaHideFunc();
extern int atexit_atonexit(void (*cleanup)());

void init_StaminaHideFunc()
{
    BSFixedString_ctor_char(&StaminaHideFunc, "FadeOutStamina");
    atexit_atonexit(atexit_StaminaHideFunc);
}
}   // namespace ns_init_StaminaHideFunc

// @f4 0x142ac8e90  game/interface/menus/HUDMenu.cpp:197
namespace ns_init_StaminaMeterFunc {
class BSFixedString;

extern BSFixedString StaminaMeterFunc;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_StaminaMeterFunc();
extern int atexit_atonexit(void (*cleanup)());

void init_StaminaMeterFunc()
{
    BSFixedString_ctor_char(&StaminaMeterFunc, "SetStaminaMeterPercent");
    atexit_atonexit(atexit_StaminaMeterFunc);
}
}   // namespace ns_init_StaminaMeterFunc

// @f4 0x142ac8ec0  game/interface/menus/HUDMenu.cpp:312
namespace ns_init_PowerArmorHUDUtils_StatusHandler {
extern unsigned char PowerArmorHUDUtils_StatusHandler[];
void MainStatus_RegisterForStageEvents(void*);
void atexit_atonexit(void (*)());
void atexit_PowerArmorHUDUtils_StatusHandler();

void init_PowerArmorHUDUtils_StatusHandler()
{
    MainStatus_RegisterForStageEvents(PowerArmorHUDUtils_StatusHandler);
    atexit_atonexit(atexit_PowerArmorHUDUtils_StatusHandler);
}
}   // namespace ns_init_PowerArmorHUDUtils_StatusHandler

// @f4 0x142ac8f40  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDMenu {
extern float fHk2BSScaleSC_HUDMenu;
extern float fBS2HkScaleSC_HUDMenu;

float init_bhkConvert_fBS2HkScaleSC_HUDMenu()
{
    fBS2HkScaleSC_HUDMenu = 1.0f / fHk2BSScaleSC_HUDMenu;
    return 1.0f / fHk2BSScaleSC_HUDMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HUDMenu

// @f4 0x142ac8f60  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDMenu {
extern float DEG_15_HUDMenu;
extern float fMaxAngleToConsiderForwardC_HUDMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDMenu()
{
    fMaxAngleToConsiderForwardC_HUDMenu = DEG_15_HUDMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HUDMenu

// @f4 0x142ac8f80  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDMenu {
extern float DEG_15_HUDMenu;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDMenu;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDMenu()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDMenu = DEG_15_HUDMenu;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_HUDMenu

// @f4 0x142ac90f0  bspathfinding/MovementDefines.h:205
extern float DEG_1_HUDMenu;
extern float fSmallAngleS_HUDMenu;

void init_Movement_Constants_fSmallAngleS_HUDMenu()
{
    fSmallAngleS_HUDMenu = DEG_1_HUDMenu;
}

// @f4 0x142ac9110  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDMenu {
extern float DEG_1_HUDMenu;
extern float fSmallAngleSpeedS_HUDMenu;

void init_Movement_Constants_fSmallAngleSpeedS_HUDMenu()
{
    fSmallAngleSpeedS_HUDMenu = DEG_1_HUDMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HUDMenu

// @f4 0x142ac93d0  game/interface/menus/HUDMenu.cpp:65
namespace ns_init_g_HUDMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_HUDMenu_g_pHUDMenuNameA_CreateMenu();

uint64_t init_g_HUDMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "HUDMenu", (void*)&TMenuFactory_HUDMenu_g_pHUDMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_HUDMenuFactory

// @f4 0x142ac9410  game/interface/menus/HUDMenu.cpp:66
namespace ns_init_g_PowerArmorHUDMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_PowerArmorHUDMenu_g_pPowerArmorHUDMenuNameA_CreateMenu();

uint64_t init_g_PowerArmorHUDMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "PowerArmorHUDMenu", (void*)&TMenuFactory_PowerArmorHUDMenu_g_pPowerArmorHUDMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_PowerArmorHUDMenuFactory

// @f4 0x142ac9570  game/interface/menus/HUDMenu.cpp:82
namespace ns_init_iHUDColorAltWarningR {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iHUDColorAltWarningR;   // INISetting "iHUDColorAltWarningR:Interface"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iHUDColorAltWarningR();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iHUDColorAltWarningR:Interface": registers it with the INISettingCollection.
// src: STRING "iHUDColorAltWarningR:Interface" (the key of the setting at iHUDColorAltWarningR)
void InitINISetting_iHUDColorAltWarningR_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iHUDColorAltWarningR);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iHUDColorAltWarningR);
}
}   // namespace ns_init_iHUDColorAltWarningR

// @f4 0x142ac95d0  game/interface/menus/HUDMenu.cpp:78
namespace ns_init_iHUDColorB {
// Per-thread memory context id; 0x63 while static settings are being registered.
extern __declspec(thread) int etMemContextS;

// The INIPrefSettingCollection singleton; slot 1 adds a setting.
struct SettingCollection {
    virtual void Slot0();
    virtual void AddSetting(Setting* setting);
};
extern SettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern Setting iHUDColorB;
extern uint32_t iHUDColorB_uValue_str;        // the setting's value
extern const uint32_t DefaultGameMenuColors_FalloutB_SC;  // its default
// Makes sure the collection singleton exists.
void SettingT_INIPrefSettingCollection_InitCollection();
void atexit_iHUDColorB();
int atexit_atonexit(void (*function)());

// Static initializer: give the setting at iHUDColorB its default, register it under memory context 0x63,
// then schedule its destructor.
void init_iHUDColorB()
{
    iHUDColorB_uValue_str = DefaultGameMenuColors_FalloutB_SC;
    int savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->AddSetting(&iHUDColorB);
    etMemContextS = savedContext;
    atexit_atonexit(atexit_iHUDColorB);
}
}   // namespace ns_init_iHUDColorB

// @f4 0x142ac9640  game/interface/menus/HUDMenu.cpp:77
namespace ns_init_iHUDColorG {
// Per-thread memory context id; 0x63 while static settings are being registered.
extern __declspec(thread) int etMemContextS;

// The INIPrefSettingCollection singleton; slot 1 adds a setting.
struct SettingCollection {
    virtual void Slot0();
    virtual void AddSetting(Setting* setting);
};
extern SettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern Setting iHUDColorG;
extern uint32_t iHUDColorG_uValue_str;        // the setting's value
extern const uint32_t DefaultGameMenuColors_FalloutG_SC;  // its default
// Makes sure the collection singleton exists.
void SettingT_INIPrefSettingCollection_InitCollection();
void atexit_iHUDColorG();
int atexit_atonexit(void (*function)());

// Static initializer: give the setting at iHUDColorG its default, register it under memory context 0x63,
// then schedule its destructor.
void init_iHUDColorG()
{
    iHUDColorG_uValue_str = DefaultGameMenuColors_FalloutG_SC;
    int savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->AddSetting(&iHUDColorG);
    etMemContextS = savedContext;
    atexit_atonexit(atexit_iHUDColorG);
}
}   // namespace ns_init_iHUDColorG

// @f4 0x142ac96b0  game/interface/menus/HUDMenu.cpp:76
namespace ns_init_iHUDColorR {
// Per-thread memory context id; 0x63 while static settings are being registered.
extern __declspec(thread) int etMemContextS;

// The INIPrefSettingCollection singleton; slot 1 adds a setting.
struct SettingCollection {
    virtual void Slot0();
    virtual void AddSetting(Setting* setting);
};
extern SettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern Setting iHUDColorR;
extern uint32_t iHUDColorR_uValue_str;        // the setting's value
extern const uint32_t DefaultGameMenuColors_FalloutR_SC;  // its default
// Makes sure the collection singleton exists.
void SettingT_INIPrefSettingCollection_InitCollection();
void atexit_iHUDColorR();
int atexit_atonexit(void (*function)());

// Static initializer: give the setting at iHUDColorR its default, register it under memory context 0x63,
// then schedule its destructor.
void init_iHUDColorR()
{
    iHUDColorR_uValue_str = DefaultGameMenuColors_FalloutR_SC;
    int savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->AddSetting(&iHUDColorR);
    etMemContextS = savedContext;
    atexit_atonexit(atexit_iHUDColorR);
}
}   // namespace ns_init_iHUDColorR

// @f4 0x142ac97e0  game/interface/menus/HUDMenu.cpp:79
namespace ns_init_iHUDColorWarningR {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iHUDColorWarningR;   // INISetting "iHUDColorWarningR:Interface"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iHUDColorWarningR();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iHUDColorWarningR:Interface": registers it with the INISettingCollection.
// src: STRING "iHUDColorWarningR:Interface" (the key of the setting at iHUDColorWarningR)
void InitINISetting_iHUDColorWarningR_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iHUDColorWarningR);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iHUDColorWarningR);
}
}   // namespace ns_init_iHUDColorWarningR

// @f4 0x142ac98a0  game/interface/menus/HUDMenu.cpp:100
namespace ns_init_iHUDElementDisplayTimeShort {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;   // the GameSettingCollection singleton
extern Setting iHUDElementDisplayTimeShort;   // GameSetting "iHUDElementDisplayTimeShort"
void SettingT_GameSettingCollection_InitCollection();   // creates the GameSettingCollection singleton on first use
void atexit_iHUDElementDisplayTimeShort();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "iHUDElementDisplayTimeShort": registers it with the GameSettingCollection.
// src: STRING "iHUDElementDisplayTimeShort" (the key of the setting at iHUDElementDisplayTimeShort)
void InitGameSetting_iHUDElementDisplayTimeShort()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Add(&iHUDElementDisplayTimeShort);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iHUDElementDisplayTimeShort);
}
}   // namespace ns_init_iHUDElementDisplayTimeShort

// @f4 0x142ac9900  game/interface/menus/HUDMenu.cpp:261
namespace ns_init_PowerArmorHUDUtils_powerArmorHUDStatusA {
// Fills the table of HUD body-part colour entries (head, torso, arms, legs): each entry takes its part
// from the owner BSTSingletonImplicit_ActorValue_QInstance returns and points at the two setting names (fHUD_c*Color, fHUD_c*Lamp),
// which are function-local static strings constructed once and destroyed at exit.

// The object BSTSingletonImplicit_ActorValue_QInstance returns: it holds one part per body region.
struct BodyPartOwner
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    void* head;   // 0x198
    void* torso;   // 0x1a0
    void* leftArm;   // 0x1a8
    void* rightArm;   // 0x1b0
    void* leftLeg;   // 0x1b8
    void* rightLeg;   // 0x1c0
};

// One entry of the table.
struct BodyPartColorEntry
{
    void* part;                      // 0x00
    BSFixedString* colorSetting;     // 0x08
    BSFixedString* lampSetting;      // 0x10
    int32_t unk18;                   // 0x18
};

extern BSFixedString fHUD_cHeadColorStr;
extern uint32_t S39_HUDMenu;
void atexit_anonymous_namespace_QfHUD_cHeadColor_fHUD_cHeadColorStr();
extern BSFixedString fHUD_cHeadLampStr;
extern uint32_t S40_HUDMenu;
void atexit_anonymous_namespace_QfHUD_cHeadLamp_fHUD_cHeadLampStr();
extern BSFixedString fHUD_cTorsoColorStr;
extern uint32_t S45_HUDMenu;
void atexit_anonymous_namespace_QfHUD_cTorsoColor_fHUD_cTorsoColorStr();
extern BSFixedString fHUD_cTorsoLampStr;
extern uint32_t S46_HUDMenu;
void atexit_anonymous_namespace_QfHUD_cTorsoLamp_fHUD_cTorsoLampStr();
extern BSFixedString fHUD_cArmLColorStr;
extern uint32_t S35_HUDMenu;
void atexit_anonymous_namespace_QfHUD_cArmLColor_fHUD_cArmLColorStr();
extern BSFixedString fHUD_cArmLLampStr;
extern uint32_t S36_HUDMenu;
void atexit_anonymous_namespace_QfHUD_cArmLLamp_fHUD_cArmLLampStr();
extern BSFixedString fHUD_cArmRColorStr;
extern uint32_t S37_HUDMenu;
void atexit_anonymous_namespace_QfHUD_cArmRColor_fHUD_cArmRColorStr();
extern BSFixedString fHUD_cArmRLampStr;
extern uint32_t S38_HUDMenu;
void atexit_anonymous_namespace_QfHUD_cArmRLamp_fHUD_cArmRLampStr();
extern BSFixedString fHUD_cLegLColorStr;
extern uint32_t S41_HUDMenu;
void atexit_anonymous_namespace_QfHUD_cLegLColor_fHUD_cLegLColorStr();
extern BSFixedString fHUD_cLegLLampStr;
extern uint32_t S42_HUDMenu;
void atexit_anonymous_namespace_QfHUD_cLegLLamp_fHUD_cLegLLampStr();
extern BSFixedString fHUD_cLegRColorStr;
extern uint32_t S43_HUDMenu;
void atexit_anonymous_namespace_QfHUD_cLegRColor_fHUD_cLegRColorStr();
extern BSFixedString fHUD_cLegRLampStr;
extern uint32_t S44_HUDMenu;
void atexit_anonymous_namespace_QfHUD_cLegRLamp_fHUD_cLegRLampStr();
extern BodyPartColorEntry PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[6];

BodyPartOwner* BSTSingletonImplicit_ActorValue_QInstance();
BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
int atexit_atonexit(void (*function)());

void init_PowerArmorHUDUtils_powerArmorHUDStatusA()
{
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[0].part = BSTSingletonImplicit_ActorValue_QInstance()->head;
    if (!(S39_HUDMenu & 1))
    {
        S39_HUDMenu |= 1;
        BSFixedString_ctor_char(&fHUD_cHeadColorStr, "fHUD_cHeadColor");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cHeadColor_fHUD_cHeadColorStr);
    }
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[0].colorSetting = &fHUD_cHeadColorStr;
    if (!(S40_HUDMenu & 1))
    {
        S40_HUDMenu |= 1;
        BSFixedString_ctor_char(&fHUD_cHeadLampStr, "fHUD_cHeadLamp");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cHeadLamp_fHUD_cHeadLampStr);
    }
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[0].lampSetting = &fHUD_cHeadLampStr;
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[0].unk18 = 0;
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[1].part = BSTSingletonImplicit_ActorValue_QInstance()->torso;
    if (!(S45_HUDMenu & 1))
    {
        S45_HUDMenu |= 1;
        BSFixedString_ctor_char(&fHUD_cTorsoColorStr, "fHUD_cTorsoColor");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cTorsoColor_fHUD_cTorsoColorStr);
    }
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[1].colorSetting = &fHUD_cTorsoColorStr;
    if (!(S46_HUDMenu & 1))
    {
        S46_HUDMenu |= 1;
        BSFixedString_ctor_char(&fHUD_cTorsoLampStr, "fHUD_cTorsoLamp");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cTorsoLamp_fHUD_cTorsoLampStr);
    }
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[1].lampSetting = &fHUD_cTorsoLampStr;
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[1].unk18 = 6;
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[2].part = BSTSingletonImplicit_ActorValue_QInstance()->leftArm;
    if (!(S35_HUDMenu & 1))
    {
        S35_HUDMenu |= 1;
        BSFixedString_ctor_char(&fHUD_cArmLColorStr, "fHUD_cArmLColor");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cArmLColor_fHUD_cArmLColorStr);
    }
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[2].colorSetting = &fHUD_cArmLColorStr;
    if (!(S36_HUDMenu & 1))
    {
        S36_HUDMenu |= 1;
        BSFixedString_ctor_char(&fHUD_cArmLLampStr, "fHUD_cArmLLamp");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cArmLLamp_fHUD_cArmLLampStr);
    }
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[2].lampSetting = &fHUD_cArmLLampStr;
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[2].unk18 = 8;
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[3].part = BSTSingletonImplicit_ActorValue_QInstance()->rightArm;
    if (!(S37_HUDMenu & 1))
    {
        S37_HUDMenu |= 1;
        BSFixedString_ctor_char(&fHUD_cArmRColorStr, "fHUD_cArmRColor");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cArmRColor_fHUD_cArmRColorStr);
    }
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[3].colorSetting = &fHUD_cArmRColorStr;
    if (!(S38_HUDMenu & 1))
    {
        S38_HUDMenu |= 1;
        BSFixedString_ctor_char(&fHUD_cArmRLampStr, "fHUD_cArmRLamp");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cArmRLamp_fHUD_cArmRLampStr);
    }
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[3].lampSetting = &fHUD_cArmRLampStr;
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[3].unk18 = 10;
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[4].part = BSTSingletonImplicit_ActorValue_QInstance()->leftLeg;
    if (!(S41_HUDMenu & 1))
    {
        S41_HUDMenu |= 1;
        BSFixedString_ctor_char(&fHUD_cLegLColorStr, "fHUD_cLegLColor");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cLegLColor_fHUD_cLegLColorStr);
    }
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[4].colorSetting = &fHUD_cLegLColorStr;
    if (!(S42_HUDMenu & 1))
    {
        S42_HUDMenu |= 1;
        BSFixedString_ctor_char(&fHUD_cLegLLampStr, "fHUD_cLegLLamp");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cLegLLamp_fHUD_cLegLLampStr);
    }
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[4].lampSetting = &fHUD_cLegLLampStr;
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[4].unk18 = 13;
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[5].part = BSTSingletonImplicit_ActorValue_QInstance()->rightLeg;
    if (!(S43_HUDMenu & 1))
    {
        S43_HUDMenu |= 1;
        BSFixedString_ctor_char(&fHUD_cLegRColorStr, "fHUD_cLegRColor");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cLegRColor_fHUD_cLegRColorStr);
    }
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[5].colorSetting = &fHUD_cLegRColorStr;
    if (!(S44_HUDMenu & 1))
    {
        S44_HUDMenu |= 1;
        BSFixedString_ctor_char(&fHUD_cLegRLampStr, "fHUD_cLegRLamp");
        atexit_atonexit(atexit_anonymous_namespace_QfHUD_cLegRLamp_fHUD_cLegRLampStr);
    }
    PowerArmorHUDUtils_powerArmorHUDStatusA_0_pActorValue[5].lampSetting = &fHUD_cLegRLampStr;
}
}   // namespace ns_init_PowerArmorHUDUtils_powerArmorHUDStatusA

// @f4 0x142ac9da0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDMenu {
extern float fBS2HkScaleSC_HUDMenu;
extern float vBS2HkScaleSC_HUDMenu;
extern float vBS2HkScaleSC_m128_f32_1_HUDMenu;
extern float vBS2HkScaleSC_m128_f32_2_HUDMenu;

void init_bhkConvert_vBS2HkScaleSC_HUDMenu()
{
	vBS2HkScaleSC_HUDMenu = fBS2HkScaleSC_HUDMenu;
	vBS2HkScaleSC_m128_f32_1_HUDMenu = fBS2HkScaleSC_HUDMenu;
	vBS2HkScaleSC_m128_f32_2_HUDMenu = fBS2HkScaleSC_HUDMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HUDMenu

// @f4 0x142ac9dd0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDMenu {
extern float fHk2BSScaleSC_HUDMenu;
extern float vHk2BSScaleSC_HUDMenu;
extern float vHk2BSScaleSC_m128_f32_1_HUDMenu;
extern float vHk2BSScaleSC_m128_f32_2_HUDMenu;

void init_bhkConvert_vHk2BSScaleSC_HUDMenu()
{
	vHk2BSScaleSC_HUDMenu = fHk2BSScaleSC_HUDMenu;
	vHk2BSScaleSC_m128_f32_1_HUDMenu = fHk2BSScaleSC_HUDMenu;
	vHk2BSScaleSC_m128_f32_2_HUDMenu = fHk2BSScaleSC_HUDMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HUDMenu

// @f4 0x142bf1a60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMenu {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMenu()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDMenu

// @f4 0x142bf1ac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDMenu

// @f4 0x142bf1ad0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDMenu

// @f4 0x142bf1ae0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_HUDMenu

// @f4 0x142bf1af0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HUDMenu

// @f4 0x142bf1b00
namespace ns_atexit_anonymous_namespace_QHUDRainRenderer_HUDRainRendererStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HUDRainRendererStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QHUDRainRenderer_HUDRainRendererStr() { BSFixedString_dtor(&HUDRainRendererStr); }
}   // namespace ns_atexit_anonymous_namespace_QHUDRainRenderer_HUDRainRendererStr

// @f4 0x142bf1b10
namespace ns_atexit_HealthMeterFunc {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HealthMeterFunc;
void BSFixedString_dtor(void *object);

void atexit_HealthMeterFunc() { BSFixedString_dtor(&HealthMeterFunc); }
}   // namespace ns_atexit_HealthMeterFunc

// @f4 0x142bf1b20
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagickaFlashFunc;
void BSFixedString_dtor(void *object);

void atexit_MagickaFlashFunc() { BSFixedString_dtor(&MagickaFlashFunc); }

// @f4 0x142bf1b30
namespace ns_atexit_MagickaMeterFunc {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagickaMeterFunc;
void BSFixedString_dtor(void *object);

void atexit_MagickaMeterFunc() { BSFixedString_dtor(&MagickaMeterFunc); }
}   // namespace ns_atexit_MagickaMeterFunc

// @f4 0x142bf1b40
namespace ns_atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmorRendererStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr() { BSFixedString_dtor(&PowerArmorRendererStr); }
}   // namespace ns_atexit_anonymous_namespace_QPowerArmorRenderer_PowerArmorRendererStr

// @f4 0x142bf1b50
namespace ns_atexit_StaminaFlashFunc {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StaminaFlashFunc;
void BSFixedString_dtor(void *object);

void atexit_StaminaFlashFunc() { BSFixedString_dtor(&StaminaFlashFunc); }
}   // namespace ns_atexit_StaminaFlashFunc

// @f4 0x142bf1b60
namespace ns_atexit_StaminaHideFunc {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StaminaHideFunc;
void BSFixedString_dtor(void *object);

void atexit_StaminaHideFunc() { BSFixedString_dtor(&StaminaHideFunc); }
}   // namespace ns_atexit_StaminaHideFunc

// @f4 0x142bf1b70
namespace ns_atexit_StaminaMeterFunc {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StaminaMeterFunc;
void BSFixedString_dtor(void *object);

void atexit_StaminaMeterFunc() { BSFixedString_dtor(&StaminaMeterFunc); }
}   // namespace ns_atexit_StaminaMeterFunc

// @f4 0x142bf1b80
namespace ns_atexit_PowerArmorHUDUtils_StatusHandler {

// Receiver of events of one type.  src: RTTI
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Main status events.  src: RTTI
namespace MainStatus
{
struct StageEvent;
}

namespace PowerArmorHUDUtils
{
class MainStatusHandler;
}

void MainStatus_UnregisterForStageEvents(PowerArmorHUDUtils::MainStatusHandler* handler) throw();

namespace PowerArmorHUDUtils
{
// Listens for main status stage changes for the power armor HUD.  src: RTTI
class MainStatusHandler : public BSTEventSink<MainStatus::StageEvent>
{
public:
    virtual ~MainStatusHandler() { MainStatus_UnregisterForStageEvents(this); }
    virtual int ProcessEvent(const MainStatus::StageEvent& event, BSTEventSource<MainStatus::StageEvent>* source);
};
}

extern PowerArmorHUDUtils::MainStatusHandler PowerArmorHUDUtils_StatusHandler;

// At-exit destructor of the HUD's main status handler.
void atexit_PowerArmorHUDUtils_StatusHandler()
{
    PowerArmorHUDUtils_StatusHandler.PowerArmorHUDUtils::MainStatusHandler::~MainStatusHandler();
}
}   // namespace ns_atexit_PowerArmorHUDUtils_StatusHandler

// @f4 0x142bf1c00
namespace ns_atexit_ExitPowerArmor_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_ExitPowerArmor(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_HUDMenu_2;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_HUDMenu_2;
extern ElementArray evtSource_pSinksA_pBuffer_HUDMenu_2;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_ExitPowerArmor(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_ExitPowerArmor_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_HUDMenu_2);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_HUDMenu_2);
    DestroyArray(&evtSource_pSinksA_pBuffer_HUDMenu_2);
}
}   // namespace ns_atexit_ExitPowerArmor_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bf1cf0
namespace ns_atexit_PreloadPowerArmor_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_PreloadPowerArmor(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_HUDMenu;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_HUDMenu;
extern ElementArray evtSource_pSinksA_pBuffer_HUDMenu;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_PreloadPowerArmor(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_PreloadPowerArmor_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_HUDMenu);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_HUDMenu);
    DestroyArray(&evtSource_pSinksA_pBuffer_HUDMenu);
}
}   // namespace ns_atexit_PreloadPowerArmor_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bf1de0
namespace ns_atexit_anonymous_namespace_QfHUD_AmmoCounterHunds_fHUD_AmmoCounterHundsStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_AmmoCounterHundsStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_AmmoCounterHunds_fHUD_AmmoCounterHundsStr() { BSFixedString_dtor(&fHUD_AmmoCounterHundsStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_AmmoCounterHunds_fHUD_AmmoCounterHundsStr

// @f4 0x142bf1df0
namespace ns_atexit_anonymous_namespace_QfHUD_AmmoCounterOnes_fHUD_AmmoCounterOnesStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_AmmoCounterOnesStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_AmmoCounterOnes_fHUD_AmmoCounterOnesStr() { BSFixedString_dtor(&fHUD_AmmoCounterOnesStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_AmmoCounterOnes_fHUD_AmmoCounterOnesStr

// @f4 0x142bf1e00
namespace ns_atexit_anonymous_namespace_QfHUD_AmmoCounterTens_fHUD_AmmoCounterTensStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_AmmoCounterTensStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_AmmoCounterTens_fHUD_AmmoCounterTensStr() { BSFixedString_dtor(&fHUD_AmmoCounterTensStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_AmmoCounterTens_fHUD_AmmoCounterTensStr

// @f4 0x142bf1e10
namespace ns_atexit_anonymous_namespace_QfHUD_ClipCounterHunds_fHUD_ClipCounterHundsStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_ClipCounterHundsStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_ClipCounterHunds_fHUD_ClipCounterHundsStr() { BSFixedString_dtor(&fHUD_ClipCounterHundsStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_ClipCounterHunds_fHUD_ClipCounterHundsStr

// @f4 0x142bf1e20
namespace ns_atexit_anonymous_namespace_QfHUD_ClipCounterOnes_fHUD_ClipCounterOnesStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_ClipCounterOnesStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_ClipCounterOnes_fHUD_ClipCounterOnesStr() { BSFixedString_dtor(&fHUD_ClipCounterOnesStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_ClipCounterOnes_fHUD_ClipCounterOnesStr

// @f4 0x142bf1e30
namespace ns_atexit_anonymous_namespace_QfHUD_ClipCounterTens_fHUD_ClipCounterTensStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_ClipCounterTensStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_ClipCounterTens_fHUD_ClipCounterTensStr() { BSFixedString_dtor(&fHUD_ClipCounterTensStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_ClipCounterTens_fHUD_ClipCounterTensStr

// @f4 0x142bf1e40
namespace ns_atexit_anonymous_namespace_QfHUD_CompassDial_fHUD_CompassDialStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_CompassDialStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_CompassDial_fHUD_CompassDialStr() { BSFixedString_dtor(&fHUD_CompassDialStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_CompassDial_fHUD_CompassDialStr

// @f4 0x142bf1e50
namespace ns_atexit_anonymous_namespace_QfHUD_FatigueDial_fHUD_FatigueDialStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_FatigueDialStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_FatigueDial_fHUD_FatigueDialStr() { BSFixedString_dtor(&fHUD_FatigueDialStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_FatigueDial_fHUD_FatigueDialStr

// @f4 0x142bf1e60
namespace ns_atexit_anonymous_namespace_QfHUD_HPDial_fHUD_HPDialStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_HPDialStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_HPDial_fHUD_HPDialStr() { BSFixedString_dtor(&fHUD_HPDialStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_HPDial_fHUD_HPDialStr

// @f4 0x142bf1e70
namespace ns_atexit_anonymous_namespace_QfHUD_MaxPowerDial_fHUD_MaxPowerDialStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_MaxPowerDialStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_MaxPowerDial_fHUD_MaxPowerDialStr() { BSFixedString_dtor(&fHUD_MaxPowerDialStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_MaxPowerDial_fHUD_MaxPowerDialStr

// @f4 0x142bf1e80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_PowerDialStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_PowerDial_fHUD_PowerDialStr() { BSFixedString_dtor(&fHUD_PowerDialStr); }

// @f4 0x142bf1e90
namespace ns_atexit_anonymous_namespace_QfHUD_RadioDial_fHUD_RadioDialStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_RadioDialStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_RadioDial_fHUD_RadioDialStr() { BSFixedString_dtor(&fHUD_RadioDialStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_RadioDial_fHUD_RadioDialStr

// @f4 0x142bf1ea0
namespace ns_atexit_anonymous_namespace_QfHUD_RadsCounterOnes_fHUD_RadsCounterOnesStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_RadsCounterOnesStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_RadsCounterOnes_fHUD_RadsCounterOnesStr() { BSFixedString_dtor(&fHUD_RadsCounterOnesStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_RadsCounterOnes_fHUD_RadsCounterOnesStr

// @f4 0x142bf1eb0
namespace ns_atexit_anonymous_namespace_QfHUD_RadsCounterTens_fHUD_RadsCounterTensStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_RadsCounterTensStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_RadsCounterTens_fHUD_RadsCounterTensStr() { BSFixedString_dtor(&fHUD_RadsCounterTensStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_RadsCounterTens_fHUD_RadsCounterTensStr

// @f4 0x142bf1ec0
namespace ns_atexit_anonymous_namespace_QfHUD_RadsDial_fHUD_RadsDialStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_RadsDialStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_RadsDial_fHUD_RadsDialStr() { BSFixedString_dtor(&fHUD_RadsDialStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_RadsDial_fHUD_RadsDialStr

// @f4 0x142bf1ed0
namespace ns_atexit_anonymous_namespace_QfHUD_cArmLColor_fHUD_cArmLColorStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cArmLColorStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cArmLColor_fHUD_cArmLColorStr() { BSFixedString_dtor(&fHUD_cArmLColorStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_cArmLColor_fHUD_cArmLColorStr

// @f4 0x142bf1ee0
namespace ns_atexit_anonymous_namespace_QfHUD_cArmLLamp_fHUD_cArmLLampStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cArmLLampStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cArmLLamp_fHUD_cArmLLampStr() { BSFixedString_dtor(&fHUD_cArmLLampStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_cArmLLamp_fHUD_cArmLLampStr

// @f4 0x142bf1ef0
namespace ns_atexit_anonymous_namespace_QfHUD_cArmRColor_fHUD_cArmRColorStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cArmRColorStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cArmRColor_fHUD_cArmRColorStr() { BSFixedString_dtor(&fHUD_cArmRColorStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_cArmRColor_fHUD_cArmRColorStr

// @f4 0x142bf1f00
namespace ns_atexit_anonymous_namespace_QfHUD_cArmRLamp_fHUD_cArmRLampStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cArmRLampStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cArmRLamp_fHUD_cArmRLampStr() { BSFixedString_dtor(&fHUD_cArmRLampStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_cArmRLamp_fHUD_cArmRLampStr

// @f4 0x142bf1f10
namespace ns_atexit_anonymous_namespace_QfHUD_cHeadColor_fHUD_cHeadColorStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cHeadColorStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cHeadColor_fHUD_cHeadColorStr() { BSFixedString_dtor(&fHUD_cHeadColorStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_cHeadColor_fHUD_cHeadColorStr

// @f4 0x142bf1f20
namespace ns_atexit_anonymous_namespace_QfHUD_cHeadLamp_fHUD_cHeadLampStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cHeadLampStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cHeadLamp_fHUD_cHeadLampStr() { BSFixedString_dtor(&fHUD_cHeadLampStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_cHeadLamp_fHUD_cHeadLampStr

// @f4 0x142bf1f30
namespace ns_atexit_anonymous_namespace_QfHUD_cLegLColor_fHUD_cLegLColorStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cLegLColorStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cLegLColor_fHUD_cLegLColorStr() { BSFixedString_dtor(&fHUD_cLegLColorStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_cLegLColor_fHUD_cLegLColorStr

// @f4 0x142bf1f40
namespace ns_atexit_anonymous_namespace_QfHUD_cLegLLamp_fHUD_cLegLLampStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cLegLLampStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cLegLLamp_fHUD_cLegLLampStr() { BSFixedString_dtor(&fHUD_cLegLLampStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_cLegLLamp_fHUD_cLegLLampStr

// @f4 0x142bf1f50
namespace ns_atexit_anonymous_namespace_QfHUD_cLegRColor_fHUD_cLegRColorStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cLegRColorStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cLegRColor_fHUD_cLegRColorStr() { BSFixedString_dtor(&fHUD_cLegRColorStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_cLegRColor_fHUD_cLegRColorStr
