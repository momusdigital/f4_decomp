// Functions of game/interface/menus/HUDFlashObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include "BSTArray.h"
#include <memory>
#include <new>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/BSFixedString_dtor_.h"
#include "shared/BSTArrayIterator.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PointerEntry.h"
#include "shared/SinkFlag.h"
#include "shared/SinkLock.h"
#include "shared/BSGFxDisplayObject.h"
#include "shared/BSTValueEvent.h"
#include "BSTEventSink.h"
#include "Setting.h"
#include "types/BSGFxShaderFXTarget.h"
#include "types/FlashHitIndicator.h"

// @f4 0x140b346f0  game/interface/menus/HUDFlashObjects.cpp:39
namespace ns_FlashHitIndicator_ProcessHUDMessage {
extern const void* HUDCRC32_HDT_SHOW_HIT_MARKER;

struct UIMessage
{
    const void* unk00;
    const void* Menu_pData;
    const void* unk10;
    const void* type;
};

class FlashHitIndicator
{
public:
    void HUDComponentBase_EnableWidgetDisplay();
    void BSGFxDisplayObject_GotoAndPlay(const char* name);
    bool ProcessHUDMessage(const UIMessage* message);
};

// Starts the hit indicator animation when the matching message arrives.
bool FlashHitIndicator::ProcessHUDMessage(const UIMessage* arData)
{
    if (arData->type == HUDCRC32_HDT_SHOW_HIT_MARKER)
    {
        HUDComponentBase_EnableWidgetDisplay();
        BSGFxDisplayObject_GotoAndPlay("Start");
        return true;
    }
    return false;
}
}   // namespace ns_FlashHitIndicator_ProcessHUDMessage

// @f4 0x140b34730  game/interface/menus/HUDFlashObjects.cpp:54


void HUDComponentBase_EnableWidgetDisplay(void*);
void BSGFxDisplayObject_GotoAndPlay(void*, const char*);

void FlashHitIndicator::ShowHitIndicator()
{
    HUDComponentBase_EnableWidgetDisplay(this);
    BSGFxDisplayObject_GotoAndPlay(this, "Start");
}


// @f4 0x140b34760  game/interface/menus/HUDFlashObjects.cpp:60
namespace ns_FlashHitIndicator_onAnimationComplete {
// Same code as 0x14019c020 (matched). Original name unknown.
void HUDComponentBase_DisableWidgetDisplay();

void FlashHitIndicator_onAnimationComplete(void)
{
    HUDComponentBase_DisableWidgetDisplay();
    return;
}
}   // namespace ns_FlashHitIndicator_onAnimationComplete

// @f4 0x140b34770  game/interface/menus/HUDFlashObjects.cpp:66
namespace ns_FlashStealth_ctor {
char* nsHUDModes_QStealthMeterModesA();
void HUDComponentBase_ctor(char*, char*, char*, char*);
void HUDComponentBase_DisableWidgetDisplay(char*);
extern char FlashStealth_vftable_BSGFxDisplayObject[];
extern char FlashStealth_vftable_BSTEventSink[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FlashStealth_ctor(char* self, char* arFlashObject, char* apMemberName)
{
    char* result1 = nsHUDModes_QStealthMeterModesA();
    HUDComponentBase_ctor(self, arFlashObject, apMemberName, result1);
    *reinterpret_cast<char**>(self) = FlashStealth_vftable_BSGFxDisplayObject;
    *reinterpret_cast<char**>((self + 0x50)) = FlashStealth_vftable_BSTEventSink;
    HUDComponentBase_DisableWidgetDisplay(self);
    return self;
}
}   // namespace ns_FlashStealth_ctor

// @f4 0x140b34910  game/interface/menus/HUDFlashObjects.cpp:93
namespace ns_FlashLocationText_ctor {
// addr: 0x140b34910
// src: public symbol name, PC_PDB_2019 0x140b34910
// FlashLocationText::FlashLocationText(arFlashObject, apMemberName)

struct HUDModeInitParams;

class HUDComponentBase
{
public:
    void HUDComponentBase_ctor(const void* arFlashObject, const char* apMemberName, const HUDModeInitParams* arParams);

    void* vtable;
    char flashObject[0x48];
    void* sinkVtable;
    char pad58[0xa0];
};

struct ManualCountdownTimer
{
    // Zeroes the countdown and the running flag in one block.
    void Clear() { memset(this, 0, offsetof(ManualCountdownTimer, running) + sizeof(running)); }

    uint64_t remaining;
    bool running;
};

struct BSFixedString
{
    void BSFixedString_ctor(); // default constructor

    void* data;
};

class FlashLocationText : public HUDComponentBase
{
public:
    FlashLocationText* FlashLocationText_ctor(const void* arFlashObject, const char* apMemberName);

    ManualCountdownTimer LocationTextDisplayTimer;
    BSFixedString MostRecentLocationText;
};

extern const HUDModeInitParams* nsHUDModes_QLocationTextModesA();
extern void BSGFxObject_SetMemberString(void* object, const char* member, const char* value);
extern bool BSGFxDisplayObject_SetText(FlashLocationText* self, const char* text);
extern void* FlashLocationText_vftable_BSGFxDisplayObject[];
extern void* FlashLocationText_vftable_BSTEventSink[];
extern const char str_empty_11[];
extern const char str_autoSize[];
extern const char str_left[];

FlashLocationText* FlashLocationText::FlashLocationText_ctor(const void* arFlashObject, const char* apMemberName)
{
    HUDComponentBase_ctor(arFlashObject, apMemberName, nsHUDModes_QLocationTextModesA());
    vtable = FlashLocationText_vftable_BSGFxDisplayObject;
    sinkVtable = FlashLocationText_vftable_BSTEventSink;
    LocationTextDisplayTimer.Clear();
    MostRecentLocationText.BSFixedString_ctor();
    BSGFxObject_SetMemberString(flashObject, str_autoSize, str_left);
    BSGFxDisplayObject_SetText(this, str_empty_11);
    return this;
}
}   // namespace ns_FlashLocationText_ctor

// @f4 0x140b34a40  game/interface/menus/HUDFlashObjects.cpp:119
uint64_t BSFixedString_operator_shl(uint64_t);
uint64_t BSGFxDisplayObject_SetText(uint64_t, uint64_t);
uint64_t HUDComponentBase_EnableWidgetDisplay(uint64_t);

extern uint32_t uLocationTextDisplayTime_uValue_str;
extern float real_3a83126f;

uint32_t FlashLocationText_ShowLocationText(uint64_t self, uint64_t apLocationText)
{
    BSFixedString_operator_shl((self + 0x108));
    BSGFxDisplayObject_SetText(self, apLocationText);
    HUDComponentBase_EnableWidgetDisplay(self);
    const uint32_t value4 = uLocationTextDisplayTime_uValue_str;
    *reinterpret_cast<uint8_t*>(self + 0x100) = 1;
    const float value6 = real_3a83126f;
    *reinterpret_cast<float*>(self + 0xf8) = (static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value4))) * value6);
    *reinterpret_cast<float*>(self + 0xfc) = (static_cast<float>(static_cast<int64_t>(static_cast<uint64_t>(value4))) * value6);
    return value4;
}

// @f4 0x140b34ab0  game/interface/menus/HUDFlashObjects.cpp:130
namespace ns_FlashVaultBoyCondition_ctor {
uint64_t nsHUDModes_QVaultBoyConditionImageModesA();
uint64_t HUDComponentBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSGFxObject_GetMember(uint64_t, uint64_t, uint64_t);
uint64_t BSGFxDisplayObject_ctor_Scaleform_Value(uint64_t, uint64_t);
uint64_t BSTValueEventSink_ConditionBoyEvent_ctor(uint64_t);
uint64_t Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

extern unsigned char FlashVaultBoyCondition_vftable_BSGFxDisplayObject[];
extern unsigned char FlashVaultBoyCondition_vftable_BSTEventSink[];
extern unsigned char str_ConditionBoy_mc[];

uint64_t FlashVaultBoyCondition_ctor(uint64_t self, uint64_t arFlashObject, uint64_t apMemberName)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = nsHUDModes_QVaultBoyConditionImageModesA();
    HUDComponentBase_ctor(self, arFlashObject, apMemberName, callResult1);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(FlashVaultBoyCondition_vftable_BSGFxDisplayObject);
    *reinterpret_cast<uint64_t*>(self + 0x50) = reinterpret_cast<uintptr_t>(FlashVaultBoyCondition_vftable_BSTEventSink);
    const uint64_t callResult3 = BSGFxObject_GetMember(self + 0x8, reinterpret_cast<uintptr_t>(&localState1), reinterpret_cast<uintptr_t>(str_ConditionBoy_mc));
    BSGFxDisplayObject_ctor_Scaleform_Value(self + 0xf8, callResult3);
    const uint32_t value22 = localState1.value2;
    if ((static_cast<uint8_t>((value22 >> 6)) & 1) == 0) {
        const uint64_t callResult5 = BSTValueEventSink_ConditionBoyEvent_ctor(self + 0x148);
        return self;
    }
    const uint64_t value32 = localState1.value3;
    const uint64_t value12 = localState1.value1;
    const uint64_t callResult5 = Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value12, reinterpret_cast<uintptr_t>(&localState1), value32);
    BSTValueEventSink_ConditionBoyEvent_ctor(self + 0x148);
    return self;
}
}   // namespace ns_FlashVaultBoyCondition_ctor

// @f4 0x140b34fb0  game/interface/menus/HUDFlashObjects.cpp:214
namespace ns_FlashExplosiveIndicators_ProcessActiveExplosives {
// addr: 0x140b34fb0
// src: PC_PDB_2019 0x140b34fb0
// src: public symbol name, PC_PDB_2019 0x140b34fb0
extern const float real_42b40000;
extern float RAD_TO_DEG_HUDFlashObjects;
class BSGFxDisplayObject;
class BSGFxDisplayObjectScopedUpdate {
public:
    BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& aObj) { BSGFxDisplayObjectScopedUpdate_ctor(aObj); }
    ~BSGFxDisplayObjectScopedUpdate() { BSGFxDisplayObjectScopedUpdate_dtor(); }
    void SetVisible(bool abVisible) { BSGFxDisplayObjectScopedUpdate_SetVisible(abVisible); }
    void BSGFxDisplayObjectScopedUpdate_ctor(BSGFxDisplayObject& aObj) throw();
    void BSGFxDisplayObjectScopedUpdate_dtor() throw();
    void BSGFxDisplayObjectScopedUpdate_SetVisible(bool abVisible) throw();
    char pad[0x1d0];
};
enum ExplosiveIndicatorType { EIT_NONE };
struct HUDExplosiveIndicatorData { ExplosiveIndicatorType type; int pad; float time; };
struct HUDExplosiveIndicatorDataArray { HUDExplosiveIndicatorData* data; uint32_t cap; uint32_t pad; uint32_t size; };
struct FlashExplosiveIndicators {
    struct SingleExplosiveIndicator {
        void FlashExplosiveIndicators_SingleExplosiveIndicator_OnExplosiveIndicatorActive(ExplosiveIndicatorType aeType, float afTime);
    };
    char pad[0xf8];
    SingleExplosiveIndicator** indicators;
    uint32_t cap;
    uint32_t pad2;
    uint32_t count;
protected:
    void FlashExplosiveIndicators_ProcessActiveExplosives(const HUDExplosiveIndicatorDataArray& arActiveExplosives);
};
void FlashExplosiveIndicators::FlashExplosiveIndicators_ProcessActiveExplosives(const HUDExplosiveIndicatorDataArray& arActiveExplosives) {
    uint32_t total = count;
    uint32_t n = arActiveExplosives.size;
    if (total < n) n = total;
    uint32_t i = 0;
    if (i < n && n >= 1) {
        float bias = real_42b40000;
        for (; i < n; i++) {
            const HUDExplosiveIndicatorData& d = arActiveExplosives.data[i];
            indicators[i]->FlashExplosiveIndicators_SingleExplosiveIndicator_OnExplosiveIndicatorActive(d.type, RAD_TO_DEG_HUDFlashObjects * d.time - bias);
        }
    }
    for (uint32_t j = n; j < total; j++) {
        BSGFxDisplayObjectScopedUpdate u(*(BSGFxDisplayObject*)indicators[j]);
        u.SetVisible(false);
    }
}
}   // namespace ns_FlashExplosiveIndicators_ProcessActiveExplosives

// @f4 0x140b35210  game/interface/menus/HUDFlashObjects.cpp:262
namespace ns_FlashExplosiveIndicators_SingleExplosiveIndicator_OnExplosiveIndicatorActive {
namespace Scaleform {
namespace GFx {
class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  void *mValue;
  unsigned __int64 DataAux;
};
} // namespace GFx
} // namespace Scaleform

class BSGFxObject : public Scaleform::GFx::Value {
  char handler[24];
};
class BSGFxDisplayObjectScopedUpdate {
  __declspec(align(16)) char displayInfo[464];

public:
  BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject &) throw();
  ~BSGFxDisplayObjectScopedUpdate() throw();
  void SetVisible(bool) throw();
  void SetAlpha(float) throw();
};
extern void BSGFxDisplayObjectScopedUpdate_SetX(BSGFxDisplayObjectScopedUpdate *self, float x) throw();
extern void BSGFxDisplayObjectScopedUpdate_SetY(BSGFxDisplayObjectScopedUpdate *self, float y) throw();
extern void BSGFxDisplayObjectScopedUpdate_SetRotation(BSGFxDisplayObjectScopedUpdate *self, float rotation) throw();


extern float DEG_TO_RAD_HUDFlashObjects;
extern float fExplosiveIndicatorScreenRadius_uValue_str;

enum ExplosiveIndicatorType { EIT_GRENADE, EIT_CAR, EIT_MINE };

class FlashExplosiveIndicators {
public:
  class SingleExplosiveIndicator : public BSGFxShaderFXTarget {
  public:
    BSGFxDisplayObject GrenadeIcon_mc;
    BSGFxDisplayObject CarIcon_mc;
    BSGFxDisplayObject MineIcon_mc;
    BSGFxDisplayObject Arrow_mc;
    void OnExplosiveIndicatorActive(ExplosiveIndicatorType aType, float afTheta);
  };
};

// src: PC_PDB_2019 0x140b35210
void FlashExplosiveIndicators::SingleExplosiveIndicator::OnExplosiveIndicatorActive(ExplosiveIndicatorType aType,
                                                                                    float afTheta) {
  BSGFxDisplayObjectScopedUpdate DisplayInfoUpdaterThis(*this);
  DisplayInfoUpdaterThis.SetVisible(true);
  DisplayInfoUpdaterThis.SetAlpha(100.0f);
  BSGFxDisplayObjectScopedUpdate DisplayInfoUpdaterGrenadeIcon(GrenadeIcon_mc);
  BSGFxDisplayObjectScopedUpdate DisplayInfoUpdaterMineIcon(MineIcon_mc);
  BSGFxDisplayObjectScopedUpdate DisplayInfoUpdaterCarIcon(CarIcon_mc);
  BSGFxDisplayObjectScopedUpdate *pActiveUpdater = 0;
  if (aType == EIT_GRENADE)
    pActiveUpdater = &DisplayInfoUpdaterGrenadeIcon;
  else if (aType == EIT_CAR)
    pActiveUpdater = &DisplayInfoUpdaterCarIcon;
  else if (aType == EIT_MINE)
    pActiveUpdater = &DisplayInfoUpdaterMineIcon;
  DisplayInfoUpdaterGrenadeIcon.SetAlpha(aType == EIT_GRENADE ? 100.0f : 0.0f);
  DisplayInfoUpdaterCarIcon.SetAlpha(aType == EIT_CAR ? 100.0f : 0.0f);
  DisplayInfoUpdaterMineIcon.SetAlpha(aType == EIT_MINE ? 100.0f : 0.0f);
  if (pActiveUpdater) {
    BSGFxDisplayObjectScopedUpdate_SetX(pActiveUpdater, -(sinf(DEG_TO_RAD_HUDFlashObjects * afTheta) * fExplosiveIndicatorScreenRadius_uValue_str));
    BSGFxDisplayObjectScopedUpdate_SetY(pActiveUpdater, cosf(DEG_TO_RAD_HUDFlashObjects * afTheta) * fExplosiveIndicatorScreenRadius_uValue_str);
  }
  BSGFxDisplayObjectScopedUpdate DisplayInfoUpdaterArrow(Arrow_mc);
  BSGFxDisplayObjectScopedUpdate_SetRotation(&DisplayInfoUpdaterArrow, afTheta + 90.0f);
}
}   // namespace ns_FlashExplosiveIndicators_SingleExplosiveIndicator_OnExplosiveIndicatorActive

// @f4 0x140b353f0  game/interface/menus/HUDFlashObjects.cpp:304
namespace ns_FlashExplosiveIndicators_SingleExplosiveIndicator_OnExplosiveIndicatorInactive {
extern "C" void BSGFxDisplayObjectScopedUpdate_ctor(void* obj, void* arg);
extern "C" void BSGFxDisplayObjectScopedUpdate_SetVisible(void* obj, uint32_t v);
extern "C" void BSGFxDisplayObjectScopedUpdate_dtor(void* obj);

void FlashExplosiveIndicators_SingleExplosiveIndicator_OnExplosiveIndicatorInactive(void* arg)
{
    uint8_t DisplayInfoUpdater[0x1d0];
    BSGFxDisplayObjectScopedUpdate_ctor(DisplayInfoUpdater, arg);
    BSGFxDisplayObjectScopedUpdate_SetVisible(DisplayInfoUpdater, 0);
    BSGFxDisplayObjectScopedUpdate_dtor(DisplayInfoUpdater);
}
}   // namespace ns_FlashExplosiveIndicators_SingleExplosiveIndicator_OnExplosiveIndicatorInactive

// @f4 0x140b35790  game/interface/menus/HUDFlashObjects.cpp:355
namespace ns_FlashDirectionalHitIndicators_ProcessActiveDirectionalHits {
// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return ((T*)data)[index]; }
};

// src: PC_PDB_2019 (Scaleform display object wrapper, B0 bytes)
class BSGFxDisplayObject
{
public:
    char kValue[0xb0];
};

// src: PC_PDB_2019 (scoped display-object update, stack size from the frame)
class BSGFxDisplayObjectScopedUpdate
{
public:
    BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& arObject) throw();
    ~BSGFxDisplayObjectScopedUpdate() throw();
    void SetVisible(bool abVisible) throw();
    void BSGFxDisplayObjectScopedUpdate_SetRotation(float afRotation) throw();   // rotation setter (shares its body with SetXScale)

    char kState[0x1d0];
};

// src: PC_PDB_2019 (HUDDirectionalHitIndicatorData, 0x18 bytes)
struct HUDDirectionalHitIndicatorData
{
    uint64_t uiTarget;   // 00
    float    fAngle;     // 08
    float    fTimer;     // 0C
    float    fAlpha;     // 10
    bool     bNewHit;    // 14
};

// src: PC_PDB_2019
class HUDDirectionalHitIndicatorDataArray
{
public:
    BSTArray<HUDDirectionalHitIndicatorData> ActiveDirectionalHitsA;
};

// GFx value of the indicator's flash clip (GotoAndPlay wrapper)
void BSGFxDisplayObject_GotoAndPlayI(void* apValue, uint32_t auiFrame) throw();

extern const float RAD_TO_DEG_HUDFlashObjects;   // RAD_TO_DEG
extern float frotateAdjust;        // frotateAdjust

// src: PC_PDB_2019 (HUDComponentBase at 0, 0x110 bytes)
class FlashDirectionalHitIndicators
{
public:
    class SingleDirectionalHitIndicator;

    void ProcessActiveDirectionalHits(const HUDDirectionalHitIndicatorDataArray& arActiveDirectionalHits);

    char HUDComponentBase_[0xf8];
    BSTArray<std::unique_ptr<SingleDirectionalHitIndicator> > DirectionalHitIndicatorsA;   // F8
};

// src: PC_PDB_2019 (a BSGFxDisplayObject; flash clip value at B0)
class FlashDirectionalHitIndicators::SingleDirectionalHitIndicator : public BSGFxDisplayObject
{
public:
    char  FlashClip[0x20];   // B0
};

// src: PC_PDB_2019 0x140b35790
void FlashDirectionalHitIndicators::ProcessActiveDirectionalHits(const HUDDirectionalHitIndicatorDataArray& arActiveDirectionalHits)
{
    uint32_t uiIndicators = DirectionalHitIndicatorsA.size;
    uint32_t uiActive = arActiveDirectionalHits.ActiveDirectionalHitsA.size;
    if (uiIndicators < uiActive) {
        uiActive = uiIndicators;
    }
    if (uiActive > 0) {
        for (uint32_t i = 0; i < uiActive; ++i) {
            float fRotation = arActiveDirectionalHits.ActiveDirectionalHitsA[i].fAngle * RAD_TO_DEG_HUDFlashObjects + frotateAdjust;
            SingleDirectionalHitIndicator* pIndicator = DirectionalHitIndicatorsA[i].get();
            bool bNewHit = arActiveDirectionalHits.ActiveDirectionalHitsA[i].bNewHit;
            BSGFxDisplayObjectScopedUpdate kUpdate(*pIndicator);
            kUpdate.SetVisible(true);
            kUpdate.BSGFxDisplayObjectScopedUpdate_SetRotation(fRotation);
            if (bNewHit) {
                BSGFxDisplayObject_GotoAndPlayI(pIndicator->FlashClip, 0);
            }
        }
    }
    for (uint32_t i = uiActive; i < uiIndicators; ++i) {
        BSGFxDisplayObjectScopedUpdate kUpdate(*DirectionalHitIndicatorsA[i]);
        kUpdate.SetVisible(false);
    }
}
}   // namespace ns_FlashDirectionalHitIndicators_ProcessActiveDirectionalHits

// @f4 0x140b358f0  game/interface/menus/HUDFlashObjects.cpp:382
namespace ns_FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_ctor {
uint64_t BSGFxShaderFXTarget_ctor_BSGFxDisplayObject();
uint64_t BSGFxObject_GetMember(uint64_t, uint64_t, uint64_t);
uint64_t BSGFxDisplayObject_ctor_Scaleform_Value(uint64_t, uint64_t);
uint64_t Scaleform_GFx_Value_ObjectInterface_ObjectRelease(uint64_t, uint64_t, uint64_t);

extern unsigned char FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_vftable_BSGFxDisplayObject[];
extern unsigned char FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_vftable_BSTEventSink[];
extern unsigned char str_Arc_mc[];

uint64_t FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_ctor(uint64_t self)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint64_t value3;
    };
    LocalHelperState1 localState1;
    BSGFxShaderFXTarget_ctor_BSGFxDisplayObject();
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_vftable_BSGFxDisplayObject);
    *reinterpret_cast<uint64_t*>(self + 0x50) = reinterpret_cast<uintptr_t>(FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_vftable_BSTEventSink);
    const uint64_t callResult2 = BSGFxObject_GetMember(self + 0x8, reinterpret_cast<uintptr_t>(&localState1), reinterpret_cast<uintptr_t>(str_Arc_mc));
    BSGFxDisplayObject_ctor_Scaleform_Value(self + 0xb0, callResult2);
    const uint32_t value22 = localState1.value2;
    if ((static_cast<uint8_t>((value22 >> 6)) & 1) == 0) {
        return self;
    }
    const uint64_t value32 = localState1.value3;
    const uint64_t value12 = localState1.value1;
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(value12, reinterpret_cast<uintptr_t>(&localState1), value32);
    return self;
}
}   // namespace ns_FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_ctor

// @f4 0x140b35970  game/interface/menus/HUDFlashObjects.cpp:393
namespace ns_FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_OnDirectionalHitIndicatorActive {
struct Localm1e8;
struct SingleDirectionalHitIndicator;

struct Localm1e8
{
	char pad00[0x1d0];
};


struct SingleDirectionalHitIndicator
{
	char pad00[0xb0];
	BSGFxDisplayObject Arc_mc;
    void OnDirectionalHitIndicatorActive(float afArg1, bool auiArg2);
};

void BSGFxDisplayObjectScopedUpdate_ctor(void*, SingleDirectionalHitIndicator*);
void BSGFxDisplayObjectScopedUpdate_SetVisible(void*, unsigned char);
void BSGFxDisplayObjectScopedUpdate_SetRotation(void*, float);
void BSGFxDisplayObject_GotoAndPlayI(void*, unsigned int);
void BSGFxDisplayObjectScopedUpdate_dtor(void*);

void SingleDirectionalHitIndicator::OnDirectionalHitIndicatorActive(float afTheta, bool aIsNew)
{
	Localm1e8 DisplayInfoUpdater;
	BSGFxDisplayObjectScopedUpdate_ctor(&DisplayInfoUpdater, this);
	BSGFxDisplayObjectScopedUpdate_SetVisible(&DisplayInfoUpdater, 1);
	BSGFxDisplayObjectScopedUpdate_SetRotation(&DisplayInfoUpdater, afTheta);
	if ((unsigned char)((unsigned char)aIsNew))
	{
	BSGFxDisplayObject_GotoAndPlayI(&Arc_mc, 0);
	}
	BSGFxDisplayObjectScopedUpdate_dtor(&DisplayInfoUpdater);
}
}   // namespace ns_FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_OnDirectionalHitIndicatorActive

// @f4 0x140b359f0  game/interface/menus/HUDFlashObjects.cpp:408
extern "C" void BSGFxDisplayObjectScopedUpdate_ctor(void* obj, void* arg);
extern "C" void BSGFxDisplayObjectScopedUpdate_SetVisible(void* obj, uint32_t v);
extern "C" void BSGFxDisplayObjectScopedUpdate_dtor(void* obj);

void FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_OnDirectionalHitIndicatorInactive(void* arg)
{
    uint8_t buffer[0x1d0];
    BSGFxDisplayObjectScopedUpdate_ctor(buffer, arg);
    BSGFxDisplayObjectScopedUpdate_SetVisible(buffer, 0);
    BSGFxDisplayObjectScopedUpdate_dtor(buffer);
}

// @f4 0x140b35a40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDFlashObjects_lambda_66738b21_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDFlashObjects_lambda_66738b21_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDFlashObjects_lambda_66738b21_operator_call

// @f4 0x140b35ac0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HUDFlashObjects_lambda_2fc8638c_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool HUDFlashObjects_lambda_2fc8638c_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_HUDFlashObjects_lambda_2fc8638c_operator_call

// @f4 0x140b35b50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDFlashObjects_lambda_ae37c29d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDFlashObjects_lambda_ae37c29d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HUDFlashObjects_lambda_ae37c29d_operator_call

// @f4 0x140b35ba0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HUDFlashObjects_lambda_ae37c29d_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140b35c20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDFlashObjects_lambda_0f50ef1f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool HUDFlashObjects_lambda_0f50ef1f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDFlashObjects_lambda_0f50ef1f_operator_call

// @f4 0x140b35c40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HUDFlashObjects_lambda_0f50ef1f_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool HUDFlashObjects_lambda_0f50ef1f_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HUDFlashObjects_lambda_0f50ef1f_helper_func_cdecl

// @f4 0x140b35c70  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_FlashHitIndicator {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_FlashHitIndicator(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_FlashHitIndicator

// @f4 0x140b35cd0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSGFxShaderFXTarget_FlashDirectionalHitIndicators_SingleDirectionalHitIndicator {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BSGFxShaderFXTarget_FlashDirectionalHitIndicators_SingleDirectionalHitIndicator(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BSGFxShaderFXTarget_FlashDirectionalHitIndicators_SingleDirectionalHitIndicator

// @f4 0x140b35d30  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_unique_ptr_FlashDirectionalHitIndicators_SingleDirectionalHitIndicator {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_unique_ptr_FlashDirectionalHitIndicators_SingleDirectionalHitIndicator(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_unique_ptr_FlashDirectionalHitIndicators_SingleDirectionalHitIndicator

// @f4 0x140b35d90  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSGFxShaderFXTarget_FlashExplosiveIndicators_SingleExplosiveIndicator {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BSGFxShaderFXTarget_FlashExplosiveIndicators_SingleExplosiveIndicator(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BSGFxShaderFXTarget_FlashExplosiveIndicators_SingleExplosiveIndicator

// @f4 0x140b35df0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_unique_ptr_FlashExplosiveIndicators_SingleExplosiveIndicator {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_unique_ptr_FlashExplosiveIndicators_SingleExplosiveIndicator(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_unique_ptr_FlashExplosiveIndicators_SingleExplosiveIndicator

// @f4 0x140b35f10  bsmenu/components/BSGFxDisplayObject.h:72
namespace ns_BSGFxDisplayObject_AddChild_FlashExplosiveIndicators {
extern "C" char MemoryManager_Instance_cbuffer[];          // cbuffer
extern "C" unsigned int MemoryManager_Instance_uiinitFence;    // initFence

// The engine memory manager.  src: reasoned
class MemoryManager
{
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);

public:
    static MemoryManager* Get()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return (MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void* Allocate(unsigned long long auiSize, unsigned int auiAlign, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
};

// The display object a child is parented to.  src: PC_PDB_2019
class BSGFxDisplayObject
{
public:
    struct DisplayObjectInit
    {
        char m_kDisplayInfo[224];       // 0x00
        char m_kSymbolName[8];          // 0xe0
        char m_kInstanceName[8];        // 0xe8
        int m_iDepth;                   // 0xf0
        char m_pad0f8[0x10];            // 0xf8
        char m_kInitArgs[8];            // 0x108
    };
};

namespace FlashExplosiveIndicators
{
    // src: PC_PDB_2019
    class SingleExplosiveIndicator
    {
    public:
        SingleExplosiveIndicator(BSGFxDisplayObject& arParent,
                                 BSGFxDisplayObject::DisplayObjectInit const& arInit) throw();

        char m_pad[0x1f0];
    };
}

// The array of indicators.  src: PC_PDB_2019
struct IndicatorArray
{
    BSTArrayHeapAllocator m_kAllocator;   // 0x00
    BSTArrayBase m_kBase;                 // 0x10
};

// src: PC_PDB_2019 0x140b35f10
FlashExplosiveIndicators::SingleExplosiveIndicator&
BSGFxDisplayObject_AddChild_FlashExplosiveIndicators(BSGFxDisplayObject* pThis, IndicatorArray& arArray,
              BSGFxDisplayObject::DisplayObjectInit const& arInit)
{
    FlashExplosiveIndicators::SingleExplosiveIndicator* pChild;
    void* pMemory = MemoryManager::Get()->Allocate(sizeof(FlashExplosiveIndicators::SingleExplosiveIndicator), 0, false);
    if (pMemory != NULL)
        pChild = new (pMemory) FlashExplosiveIndicators::SingleExplosiveIndicator(*pThis, arInit);
    else
        pChild = NULL;

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&arArray.m_kAllocator);
    const unsigned int uiIndex = arArray.m_kBase.AddUninitialized(kFunctor, arArray.m_kAllocator.capacity, 8);
    if (uiIndex != (unsigned int)-1)
    {
        FlashExplosiveIndicators::SingleExplosiveIndicator** ppSlot =
            (FlashExplosiveIndicators::SingleExplosiveIndicator**)arArray.m_kAllocator.data + uiIndex;
        if (ppSlot != NULL)
            *ppSlot = pChild;
    }

    FlashExplosiveIndicators::SingleExplosiveIndicator** ppData =
        (FlashExplosiveIndicators::SingleExplosiveIndicator**)arArray.m_kAllocator.data;
    return *ppData[arArray.m_kBase.size - 1];
}
}   // namespace ns_BSGFxDisplayObject_AddChild_FlashExplosiveIndicators

// @f4 0x140b361c0  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ConditionBoyEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ConditionBoyEvent[];
Manager* BSTGlobalEvent_EventSource_BSTValueRequestEvent_ConditionBoyEvent_ctor(void* storage, void* source);
void BSTEventSource_BSTValueRequestEvent_ConditionBoyEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_BSTValueRequestEvent_ConditionBoyEvent(void* arEvent)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_BSTValueRequestEvent_ConditionBoyEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ConditionBoyEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent = manager;
    }
    BSTEventSource_BSTValueRequestEvent_ConditionBoyEvent_Notify(manager->items, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_BSTValueRequestEvent_ConditionBoyEvent

// @f4 0x140b36280  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_FlashDirectionalHitIndicators {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_FlashDirectionalHitIndicators(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_ctor_FlashDirectionalHitIndicators

// @f4 0x140b362e0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_FlashExplosiveIndicators {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_ctor_FlashExplosiveIndicators(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_ctor_FlashExplosiveIndicators

// @f4 0x140b36370  bsmenu/components/BSGFxFunctionHandler.h:88
namespace ns_BSTFunction_FlashHitIndicator_ctor {
extern uint8_t BSTFunction_FlashHitIndicator_vftable[];
void BSGFxFunctionBase_ctor(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t *
BSTFunction_FlashHitIndicator_ctor(uint64_t *self,int64_t arParentObject,uint64_t *apMemberFunc,uint64_t arFuncName,
             uint64_t arFlashTarget)

{
  int64_t value1;

  value1 = arParentObject;
  if (arParentObject != 0) {
    value1 = arParentObject + 0x28;
  }
  BSGFxFunctionBase_ctor((uint64_t)(self),(uint64_t)(value1),(uint64_t)(arFuncName),(uint64_t)(arFlashTarget));
  *self = (uint64_t)BSTFunction_FlashHitIndicator_vftable;
  self[4] = *apMemberFunc;
  self[5] = apMemberFunc[1];
  self[6] = arParentObject;
  return self;
}
}   // namespace ns_BSTFunction_FlashHitIndicator_ctor

// @f4 0x140b36400  bscore/BSTValueEvent.h:192
namespace ns_BSTValueEventSink_ConditionBoyEvent_ctor {
// vtable of BSTValueEventSink<ConditionBoyEvent> (src: RTTI)
extern const void* const BSTValueEventSink_ConditionBoyEvent_vftable[];

// The sink's vtable slot.  src: RTTI (stored first by the constructor)
struct SinkVtableSlot {
    const void* const* vtable;
    SinkVtableSlot() : vtable(BSTValueEventSink_ConditionBoyEvent_vftable) {}
};

// BSTValueEventSink<ConditionBoyEvent>: an event sink that keeps the last value it was sent.  src: RTTI
class BSTValueEventSink_ConditionBoyEvent {
public: // members
    BSTValueEventSink_ConditionBoyEvent();

    SinkVtableSlot vtable;
    uint8_t value[8];
    SinkFlag hasValue;
    uint8_t pad11[3];
    SinkFlag pending;
    uint8_t pad15[3];
    SinkLock lock;
};

// the value event source and the value request source this sink registers with, created on first use
extern char* BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent;
extern char* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ConditionBoyEvent[];
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ConditionBoyEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
char* BSTGlobalEvent_EventSource_ConditionBoyEvent_ctor(void* storage, void* heap);
char* BSTGlobalEvent_EventSource_BSTValueRequestEvent_ConditionBoyEvent_ctor(void* storage, void* heap);
// register the sink with the event source; queue the sink for the current value
void BSTEventSource_ConditionBoyEvent_RegisterSink(void* source, BSTValueEventSink_ConditionBoyEvent* sink);
void BSTEventSource_BSTValueRequestEvent_ConditionBoyEvent_Notify(void* source, BSTValueEventSink_ConditionBoyEvent** sink);

// src: RTTI: constructor of BSTValueEventSink<ConditionBoyEvent> (registers with the value event source)
BSTValueEventSink_ConditionBoyEvent::BSTValueEventSink_ConditionBoyEvent()
{
    char* source = BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent;
    if (!source) {
        source = BSTGlobalEvent_EventSource_ConditionBoyEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_ConditionBoyEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent = source;
    }
    BSTEventSource_ConditionBoyEvent_RegisterSink(source + 0x10, this);
    BSTValueEventSink_ConditionBoyEvent* self = this;
    char* requests = BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent;
    if (!requests) {
        requests = BSTGlobalEvent_EventSource_BSTValueRequestEvent_ConditionBoyEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_ConditionBoyEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_ConditionBoyEvent = requests;
    }
    BSTEventSource_BSTValueRequestEvent_ConditionBoyEvent_Notify(requests + 0x10, &self);
}
}   // namespace ns_BSTValueEventSink_ConditionBoyEvent_ctor

// @f4 0x140b36550  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_FlashDirectionalHitIndicators {
struct SingleDirectionalHitIndicator
{
    virtual ~SingleDirectionalHitIndicator();
};

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// An array of owned objects.
struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_dtor_FlashDirectionalHitIndicators();
};

// Destructor: deletes every element and frees the storage.
void Array::BSTArray_dtor_FlashDirectionalHitIndicators()
{
    if (data)
    {
        SingleDirectionalHitIndicator** element = static_cast<SingleDirectionalHitIndicator**>(data);
        uint32_t count = size;
        if (count)
        {
            uint64_t remaining = count;
            do
            {
                if (*element)
                {
                    delete *element;
                }
                ++element;
            } while (--remaining);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_FlashDirectionalHitIndicators

// @f4 0x140b365c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_FlashExplosiveIndicators {
// One element of the released array: a heap object with a virtual deleting
// destructor (the loop calls its vtable slot 0 with the delete flag).
// src: reasoned name
struct SingleExplosiveIndicator {
    virtual ~SingleExplosiveIndicator();
};

// The array object: the heap allocator followed by the element count.
// src: reasoned name (layout from the teardown code)
struct ArrayOwner {
    BSTArrayHeapAllocator alloc;  // 0x00
    BSTArrayBase base;            // 0x10
};

// The array base and allocator teardown routines, bound by address.
// src: traced callees
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);

// Destroys every element, frees the block, clears the count, then tears down the
// base and the allocator.  src: reasoned name (array teardown at +0xF8 of its owner)
void BSTArray_dtor_FlashExplosiveIndicators(ArrayOwner* self)
{
    SingleExplosiveIndicator** data = static_cast<SingleExplosiveIndicator**>(self->alloc.data);
    if (data)
    {
        if (self->base.size)
        {
            size_t count = self->base.size;
            do
            {
                if (*data)
                    delete *data;
                ++data;
            } while (--count);
        }
        self->alloc.Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(&self->alloc);
}
}   // namespace ns_BSTArray_dtor_FlashExplosiveIndicators

// @f4 0x140b36710
namespace ns_FlashDirectionalHitIndicators_dtor {
// FlashDirectionalHitIndicators_dtor: runs BSTArray_dtor_FlashDirectionalHitIndicators on its part at +0xF8, then HUDComponentBase_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSTArray_dtor_FlashDirectionalHitIndicators();
};

struct FlashDirectionalHitIndicators {
    uint64_t unk00;  // 00
    uint64_t pObjectInterface;  // 08
    uint64_t unk10;  // 10
    uint64_t mValue;  // 18
    uint64_t DataAux;  // 20
    uint64_t pFunctionsA_pBuffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t pParentDisplayObject;  // 40
    uint64_t InitialState;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t ShaderFXObjectsA_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t FadeOutTimer_StartTime;  // B0
    uint64_t FadeOutTimer_EndTime;  // B8
    uint64_t unkC0;  // C0
    uint64_t ValidHUDModes_ValidHUDModesA_pBuffer;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    Inner part;  // F8

    void HUDComponentBase_dtor();
    void FlashDirectionalHitIndicators_dtor();
};

void FlashDirectionalHitIndicators::FlashDirectionalHitIndicators_dtor()
{
    part.BSTArray_dtor_FlashDirectionalHitIndicators();
    HUDComponentBase_dtor();
}
}   // namespace ns_FlashDirectionalHitIndicators_dtor

// @f4 0x140b36740
namespace ns_FlashExplosiveIndicators_dtor {
// FlashExplosiveIndicators_dtor: runs BSTArray_dtor_FlashExplosiveIndicators on its part at +0xF8, then HUDComponentBase_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSTArray_dtor_FlashExplosiveIndicators();
};

struct FlashExplosiveIndicators {
    uint64_t unk00;  // 00
    uint64_t pObjectInterface;  // 08
    uint64_t unk10;  // 10
    uint64_t mValue;  // 18
    uint64_t DataAux;  // 20
    uint64_t pFunctionsA_pBuffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t pParentDisplayObject;  // 40
    uint64_t InitialState;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t ShaderFXObjectsA_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t FadeOutTimer_StartTime;  // B0
    uint64_t FadeOutTimer_EndTime;  // B8
    uint64_t unkC0;  // C0
    uint64_t ValidHUDModes_ValidHUDModesA_pBuffer;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    Inner part;  // F8

    void HUDComponentBase_dtor();
    void FlashExplosiveIndicators_dtor();
};

void FlashExplosiveIndicators::FlashExplosiveIndicators_dtor()
{
    part.BSTArray_dtor_FlashExplosiveIndicators();
    HUDComponentBase_dtor();
}
}   // namespace ns_FlashExplosiveIndicators_dtor

// @f4 0x140b36780
namespace ns_FlashLocationText_dtor {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t HUDComponentBase_dtor(uint64_t);

uint64_t FlashLocationText_dtor(uint64_t self)
{
    BSFixedString_dtor((self + 0x108));
    return HUDComponentBase_dtor(self);
}
}   // namespace ns_FlashLocationText_dtor

// @f4 0x140b367c0
namespace ns_FlashVaultBoyCondition_dtor {
extern const unsigned char BSTEventSink_ConditionBoyEvent_vftable[];
extern const unsigned char BSTValueEventSink_ConditionBoyEvent_vftable[];
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent;

extern "C" void HUDComponentBase_dtor(void* self);
extern "C" void BSTEventSource_ConditionBoyEvent_UnregisterSink(void* source, void* sink);
extern "C" void BSGFxDisplayObject_dtor(void* object);

struct HUDComponentBase
{
    virtual ~HUDComponentBase();
    unsigned char data[0xF0];
};

struct BSGFxDisplayObject
{
    unsigned char data[0x50];
};

struct BSTValueEventSink
{
    const unsigned char* vftable;
    unsigned char pad0[8];
    unsigned char hasValue;
    unsigned char pad1[0xF];
};

inline void UnregisterConditionBoy(BSTValueEventSink& sink)
{
    sink.vftable = BSTValueEventSink_ConditionBoyEvent_vftable;
    unsigned __int64 source = BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent;
    if (source)
        BSTEventSource_ConditionBoyEvent_UnregisterSink((void*)(source + 0x10), &sink);
    if (sink.hasValue)
        sink.hasValue = 0;
    sink.vftable = BSTEventSink_ConditionBoyEvent_vftable;
}

struct __declspec(novtable) FlashVaultBoyCondition : HUDComponentBase
{
    BSGFxDisplayObject ConditionBoy_mc;
    BSTValueEventSink ConditionBoy;
    virtual ~FlashVaultBoyCondition();
};

// src: PC_PDB_2019 0x140b367c0
FlashVaultBoyCondition::~FlashVaultBoyCondition()
{
    UnregisterConditionBoy(ConditionBoy);
    BSGFxDisplayObject_dtor(&ConditionBoy_mc);
}
}   // namespace ns_FlashVaultBoyCondition_dtor

// @f4 0x140b36840
namespace ns_FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_dtor {
// FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_dtor: runs BSGFxDisplayObject_dtor on its part at +0xB0, then BSGFxShaderFXTarget_dtor on itself.
// src: reasoned (name unknown)
struct BSGFxDisplayObject {
    uint64_t unk00;  // 00

    void BSGFxDisplayObject_dtor();
};

struct SingleDirectionalHitIndicator {
    uint64_t unk00;  // 00
    uint64_t pObjectInterface;  // 08
    uint64_t unk10;  // 10
    uint64_t mValue;  // 18
    uint64_t DataAux;  // 20
    uint64_t pFunctionsA_pBuffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t pParentDisplayObject;  // 40
    uint64_t InitialState;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t ShaderFXObjectsA_pBuffer;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    BSGFxDisplayObject part;  // B0

    void BSGFxShaderFXTarget_dtor();
    void FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_dtor();
};

void SingleDirectionalHitIndicator::FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_dtor()
{
    part.BSGFxDisplayObject_dtor();
    BSGFxShaderFXTarget_dtor();
}
}   // namespace ns_FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_dtor

// @f4 0x140b36870
namespace ns_FlashExplosiveIndicators_SingleExplosiveIndicator_dtor {
extern "C" void BSGFxDisplayObject_dtor(void* self);
extern "C" void BSGFxShaderFXTarget_dtor(void* self);

extern "C" void FlashExplosiveIndicators_SingleExplosiveIndicator_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSGFxDisplayObject_dtor(p + 0x1A0);
    BSGFxDisplayObject_dtor(p + 0x150);
    BSGFxDisplayObject_dtor(p + 0x100);
    BSGFxDisplayObject_dtor(p + 0xB0);
    BSGFxShaderFXTarget_dtor(p);
}
}   // namespace ns_FlashExplosiveIndicators_SingleExplosiveIndicator_dtor

// @f4 0x140b36a10
namespace ns_BSTEventSink_ConditionBoyEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ConditionBoyEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VConditionBoyEvent@@@@)
template <>
class BSTEventSink<ConditionBoyEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ConditionBoyEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ConditionBoyEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ConditionBoyEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ConditionBoyEvent_scalar_deleting_dtor

// @f4 0x140b36a60
namespace ns_BSTFunction_FlashHitIndicator_scalar_deleting_dtor {
extern const void* const BSTFunction_FlashHitIndicator_vftable[];
void BSGFxFunctionBase_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfFlashHitIndicator; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfFlashHitIndicator(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSTFunction_FlashHitIndicator_vftable;
    BSGFxFunctionBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTFunction_FlashHitIndicator_scalar_deleting_dtor

// @f4 0x140b36ac0
namespace ns_BSTValueEventSink_ConditionBoyEvent_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2* BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_ConditionBoyEvent_vftable[];
extern unsigned char BSTValueEventSink_ConditionBoyEvent_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTEventSource_ConditionBoyEvent_UnregisterSink(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSTValueEventSink_ConditionBoyEvent_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSTValueEventSink_ConditionBoyEvent_vftable;
    if (BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent != 0)
    {
        BSTEventSource_ConditionBoyEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_EventSource_ConditionBoyEvent->m10, apArg1);
    }
    if (apArg1->m10 != 0)
    {
        apArg1->m10 = 0;
    }
    apArg1->m0 = BSTEventSink_ConditionBoyEvent_vftable;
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
}   // namespace ns_BSTValueEventSink_ConditionBoyEvent_scalar_deleting_dtor

// @f4 0x140b36b50
namespace ns_std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* threadId);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object {
    void** vtable;
};

extern "C" void* std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators(std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object* self, int flags)
{
    std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object* obj = *reinterpret_cast<std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object**>(self);
    if (obj != nullptr) {
        typedef void (*VFunc)(std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object*, int);
        VFunc fn = reinterpret_cast<VFunc>(obj->vtable[0]);
        fn(obj, 1);
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators

// @f4 0x140b36bc0
namespace ns_std_unique_ptr_scalar_deleting_dtor_FlashExplosiveIndicators {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* threadId);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object {
    void** vtable;
};

extern "C" void* std_unique_ptr_scalar_deleting_dtor_FlashExplosiveIndicators(std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object* self, int flags)
{
    std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object* obj = *reinterpret_cast<std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object**>(self);
    if (obj != nullptr) {
        typedef void (*VFunc)(std_unique_ptr_scalar_deleting_dtor_FlashDirectionalHitIndicators_Object*, int);
        VFunc fn = reinterpret_cast<VFunc>(obj->vtable[0]);
        fn(obj, 1);
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_std_unique_ptr_scalar_deleting_dtor_FlashExplosiveIndicators

// @f4 0x140b36c30
namespace ns_FlashDirectionalHitIndicators_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberf8
{
	char data[0x8];
};

struct FlashDirectionalHitIndicators
{
	char pad00[0xf8];
	Memberf8 DirectionalHitIndicatorsA;
};
void BSTArray_dtor_FlashDirectionalHitIndicators(void* apThis);
void HUDComponentBase_dtor(FlashDirectionalHitIndicators* apThis);

FlashDirectionalHitIndicators* FlashDirectionalHitIndicators_scalar_deleting_dtor(FlashDirectionalHitIndicators* apThis, unsigned int auiFlags)
{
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
}   // namespace ns_FlashDirectionalHitIndicators_scalar_deleting_dtor

// @f4 0x140b36ca0
namespace ns_FlashExplosiveIndicators_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Memberf8
{
	char data[0x8];
};

struct FlashExplosiveIndicators
{
	char pad00[0xf8];
	Memberf8 ExplosiveIndicatorsA;
};
void BSTArray_dtor_FlashExplosiveIndicators(void* apThis);
void HUDComponentBase_dtor(FlashExplosiveIndicators* apThis);

FlashExplosiveIndicators* FlashExplosiveIndicators_scalar_deleting_dtor(FlashExplosiveIndicators* apThis, unsigned int auiFlags)
{
	BSTArray_dtor_FlashExplosiveIndicators(&apThis->ExplosiveIndicatorsA);
	HUDComponentBase_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_FlashExplosiveIndicators_scalar_deleting_dtor

// @f4 0x140b36d10
namespace ns_FlashHitIndicator_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class FlashHitIndicator;

void HUDComponentBase_dtor(FlashHitIndicator* object);  // FlashHitIndicator's destructor

// src: RTTI (slot 0 of FlashHitIndicator's vtable, .?AVFlashHitIndicator@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlashHitIndicator* object, unsigned int flags)
{
    HUDComponentBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlashHitIndicator_scalar_deleting_dtor

// @f4 0x140b36d70
namespace ns_FlashLocationText_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

class UIElement_HUDComponentBase_dtor
{
public:
    virtual ~UIElement_HUDComponentBase_dtor() throw();

    char pad08[0x100];
};

class FlashLocationText : public UIElement_HUDComponentBase_dtor
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }

    void* FlashLocationText_scalar_deleting_dtor(uint32_t flags);

    BSFixedString_dtor_ text;    // 0x108
};

void* FlashLocationText::FlashLocationText_scalar_deleting_dtor(uint32_t flags)
{
    this->FlashLocationText::~FlashLocationText();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_FlashLocationText_scalar_deleting_dtor

// @f4 0x140b36de0
namespace ns_FlashStealth_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class FlashStealth;

void HUDComponentBase_dtor(FlashStealth* object);  // FlashStealth's destructor

// src: RTTI (slot 0 of FlashStealth's vtable, .?AVFlashStealth@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlashStealth* object, unsigned int flags)
{
    HUDComponentBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlashStealth_scalar_deleting_dtor

// @f4 0x140b36e40
namespace ns_FlashVaultBoyCondition_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class FlashVaultBoyCondition;

void FlashVaultBoyCondition_dtor(FlashVaultBoyCondition* object);  // FlashVaultBoyCondition's destructor

// src: RTTI (slot 0 of FlashVaultBoyCondition's vtable, .?AVFlashVaultBoyCondition@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FlashVaultBoyCondition* object, unsigned int flags)
{
    FlashVaultBoyCondition_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FlashVaultBoyCondition_scalar_deleting_dtor

// @f4 0x140b36ea0
namespace ns_FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);


struct SingleDirectionalHitIndicator
{
	char pad00[0xb0];
	BSGFxDisplayObject Arc_mc;
};
void BSGFxDisplayObject_dtor(void* apThis);
void BSGFxShaderFXTarget_dtor(SingleDirectionalHitIndicator* apThis);

SingleDirectionalHitIndicator* FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_scalar_deleting_dtor(SingleDirectionalHitIndicator* apThis, unsigned int auiFlags)
{
	BSGFxDisplayObject_dtor(&apThis->Arc_mc);
	BSGFxShaderFXTarget_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_FlashDirectionalHitIndicators_SingleDirectionalHitIndicator_scalar_deleting_dtor

// @f4 0x140b36f10
namespace ns_FlashExplosiveIndicators_SingleExplosiveIndicator_scalar_deleting_dtor {
extern "C" void BSGFxDisplayObject_dtor(void* self);
extern "C" void BSGFxShaderFXTarget_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void* FlashExplosiveIndicators_SingleExplosiveIndicator_scalar_deleting_dtor(uint8_t* self, uint32_t flags)
{
    BSGFxDisplayObject_dtor(self + 0x1A0);
    BSGFxDisplayObject_dtor(self + 0x150);
    BSGFxDisplayObject_dtor(self + 0x100);
    BSGFxDisplayObject_dtor(self + 0xB0);
    BSGFxShaderFXTarget_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_FlashExplosiveIndicators_SingleExplosiveIndicator_scalar_deleting_dtor

// @f4 0x140b36fa0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_FlashDirectionalHitIndicators {
struct Std_unique_ptrFlashDirectionalHitIndicators_SingleDirectionalHitIndicator;  // std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>

// BSTArray<std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>, BSTArrayHeapAllocator>
struct Std_unique_ptrFlashDirectionalHitIndicators_SingleDirectionalHitIndicatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrFlashDirectionalHitIndicators_SingleDirectionalHitIndicatorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<FlashDirectionalHitIndicators::SingleDirectionalHitIndicator>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_FlashDirectionalHitIndicators

// @f4 0x140b36fe0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_FlashExplosiveIndicators {
struct Std_unique_ptrFlashExplosiveIndicators_SingleExplosiveIndicator;  // std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator>

// BSTArray<std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator>, BSTArrayHeapAllocator>
struct Std_unique_ptrFlashExplosiveIndicators_SingleExplosiveIndicatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Std_unique_ptrFlashExplosiveIndicators_SingleExplosiveIndicatorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(std::unique_ptr<FlashExplosiveIndicators::SingleExplosiveIndicator>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_FlashExplosiveIndicators

// @f4 0x140b37020  bsmenu/components/BSGFxFunctionHandler.h:98
struct VirtualTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    int32_t unk28;
    void* unk30;
};

void BSTFunction_FlashHitIndicator_CallFlashFunction(void* self)
{
    VirtualTable* vtable = static_cast<VirtualTable*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}

// @f4 0x140b37030  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_FlashDirectionalHitIndicators {
extern "C" void BSTArrayHeapAllocator_Deallocate(void* self);

struct Element {
    void* ptr;
};

struct Array {
    Element* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void BSTArray_Clear_FlashDirectionalHitIndicators(Array* self, uint8_t abFreeMemory)
{
    Element* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void* obj = p->ptr;
                if (obj != nullptr) {
                    typedef void (*VFunc)(void*, int);
                    VFunc fn = *reinterpret_cast<VFunc*>(*reinterpret_cast<void**>(obj));
                    fn(obj, 1);
                }
                ++p;
            }
        }
        if (abFreeMemory != 0) {
            BSTArrayHeapAllocator_Deallocate(self);
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_FlashDirectionalHitIndicators

// @f4 0x140b370b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_FlashExplosiveIndicators {
extern "C" void BSTArrayHeapAllocator_Deallocate(void* self);

struct Element {
    void* ptr;
};

struct Array {
    Element* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void BSTArray_Clear_FlashExplosiveIndicators(Array* self, uint8_t abFreeMemory)
{
    Element* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void* obj = p->ptr;
                if (obj != nullptr) {
                    typedef void (*VFunc)(void*, int);
                    VFunc fn = *reinterpret_cast<VFunc*>(*reinterpret_cast<void**>(obj));
                    fn(obj, 1);
                }
                ++p;
            }
        }
        if (abFreeMemory != 0) {
            BSTArrayHeapAllocator_Deallocate(self);
        }
        self->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_FlashExplosiveIndicators

// @f4 0x140b37130  bscore/BSTValueEvent.h:238
namespace ns_BSTValueEventSink_ConditionBoyEvent_CopyEventData {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

namespace nsStatsMenuUtils {
class ConditionBoyFunctor {
public:
    uint32_t BodyFlags;
    uint32_t HeadFlags;
};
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
    bool hasValue;       // +0x08
};


class ConditionBoyEvent : public BSTValueEvent<nsStatsMenuUtils::ConditionBoyFunctor> {};


template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor> OptionalValue;     // +0x00
        bool EventReceived;     // +0x0c
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x18
};

// src: PC_PDB_2019 0x140b37130
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<ConditionBoyEvent>::BSTEventValueData
BSTValueEventSink<ConditionBoyEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace ns_BSTValueEventSink_ConditionBoyEvent_CopyEventData

// @f4 0x140b371d0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_FlashDirectionalHitIndicators {
struct SingleDirectionalHitIndicator
{
    virtual void unknown000(int value) = 0;
};

struct PointerArray
{
    SingleDirectionalHitIndicator** elements;
};

void BSTArray_DestructItems_FlashDirectionalHitIndicators(PointerArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    SingleDirectionalHitIndicator** current = array->elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        SingleDirectionalHitIndicator* object = *current;
        if (object)
            object->unknown000(1);
        ++current;
    }
}
}   // namespace ns_BSTArray_DestructItems_FlashDirectionalHitIndicators

// @f4 0x140b37220  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_FlashExplosiveIndicators {
struct SingleExplosiveIndicator
{
    virtual void unknown000(int value) = 0;
};

struct PointerArray
{
    SingleExplosiveIndicator** elements;
};

void BSTArray_DestructItems_FlashExplosiveIndicators(PointerArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    SingleExplosiveIndicator** current = array->elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        SingleExplosiveIndicator* object = *current;
        if (object)
            object->unknown000(1);
        ++current;
    }
}
}   // namespace ns_BSTArray_DestructItems_FlashExplosiveIndicators

// @f4 0x140b37290  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_FlashDirectionalHitIndicators {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_FlashDirectionalHitIndicators(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_FlashDirectionalHitIndicators(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_FlashDirectionalHitIndicators

// @f4 0x140b372d0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_FlashExplosiveIndicators {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_FlashExplosiveIndicators(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_FlashExplosiveIndicators(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_FlashExplosiveIndicators

// @f4 0x140b37310  bscore/bstevent.h:207
namespace ns_BSTEventSource_BSTValueRequestEvent_ConditionBoyEvent_Notify {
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

    void BSTEventSource_BSTValueRequestEvent_ConditionBoyEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BSTValueRequestEvent_ConditionBoyEvent_Notify(const UnknownEvent* arEvent)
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
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_ConditionBoyEvent_Notify

// @f4 0x140b37610  bscore/BSTValueEvent.h:294
namespace ns_BSTValueEventSink_ConditionBoyEvent_OnEventReceived {
// The pointer/flag pair copied between containers.
struct ValueRef {
    void* ptr;       // +0x00
    uint8_t flag;    // +0x08
};

struct Container {
    uint64_t unk00;     // +0x00
    void* valuePtr;     // +0x08
    uint8_t valueFlag;  // +0x10
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t dirty;      // +0x14
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    BSSpinLock lock;    // +0x18
};

// The interlocked helpers operate on long-sized storage.
typedef long Long32;

// Acquires the container's spin lock before touching its value reference.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t count);

void BSTValueEventSink_ConditionBoyEvent_OnEventReceived(Container* self, ValueRef* arRHS)
{
    BSSpinLock* lock = &self->lock;
    BSSpinLock_Lock(lock, 0);

    ValueRef* dest = reinterpret_cast<ValueRef*>(&self->valuePtr);
    if (arRHS != dest) {
        if (arRHS->flag) {
            dest->ptr = arRHS->ptr;
            if (!dest->flag)
                dest->flag = 1;
        } else {
            if (dest->flag)
                dest->flag = 0;
        }
    }
    self->dirty = 1;

    if (lock) {
        uint32_t oldCount = lock->lockCount;
        uint32_t nextCount = oldCount - 1;
        if (nextCount == 0) {
            lock->owningThread = nextCount;
            _mm_mfence();
            _InterlockedCompareExchange((Long32*)&lock->lockCount,
                                        static_cast<Long32>(nextCount), static_cast<Long32>(oldCount));
        } else {
            _InterlockedDecrement((Long32*)&lock->lockCount);
        }
    }
}
}   // namespace ns_BSTValueEventSink_ConditionBoyEvent_OnEventReceived

// @f4 0x140b376b0  bscore/BSTValueEvent.h:210
void BSTValueEventSink_ConditionBoyEvent_OnEventReceived();

int BSTValueEventSink_ConditionBoyEvent_ProcessEvent()
{
    BSTValueEventSink_ConditionBoyEvent_OnEventReceived();
    return 0;
}

// @f4 0x140b37720  bscore/bstevent.h:131
namespace ns_BSTEventSource_ConditionBoyEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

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
}   // namespace ns_BSTEventSource_ConditionBoyEvent_RegisterSink

// @f4 0x140b378e0  bscore/bstevent.h:166
namespace ns_BSTEventSource_ConditionBoyEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_ConditionBoyEvent_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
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
            BSTArray_BSTEventSink_ConditionBoyEvent_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ConditionBoyEvent_UnregisterSink

// @f4 0x142a841a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDFlashObjects {
struct StartupSlot {
    void* value;
    uint32_t reserved;
};

extern StartupSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

extern "C" void atexit_atonexit(void (*cleanup)());
extern "C" void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDFlashObjects();

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDFlashObjects()
{
    int remaining = 0x1fffff;
    StartupSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do {
        --remaining;
        slot->value = nullptr;
        ++slot;
    } while (remaining >= 0);

    atexit_atonexit(&atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDFlashObjects);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDFlashObjects

// @f4 0x142a841d0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HUDFlashObjects()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a841e0  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a84230  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFlashObjects {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFlashObjects();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFlashObjects()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFlashObjects);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFlashObjects

// @f4 0x142a84240  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDFlashObjects();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDFlashObjects()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDFlashObjects);
}

// @f4 0x142a84250  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HUDFlashObjects[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HUDFlashObjects()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HUDFlashObjects, 0);
}

// @f4 0x142a842d0  game/interface/menus/HUDFlashObjects.cpp:27
namespace ns_init_HUDNamespace_iMaxDirectionalHitIndicators {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting HUDNamespace_iMaxDirectionalHitIndicators;   // INISetting "iMaxDirectionalHitIndicators:Interface"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_HUDNamespace_iMaxDirectionalHitIndicators();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxDirectionalHitIndicators:Interface": registers it with the INISettingCollection.
// src: STRING "iMaxDirectionalHitIndicators:Interface" (the key of the setting at HUDNamespace_iMaxDirectionalHitIndicators)
void InitINISetting_iMaxDirectionalHitIndicators_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&HUDNamespace_iMaxDirectionalHitIndicators);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_HUDNamespace_iMaxDirectionalHitIndicators);
}
}   // namespace ns_init_HUDNamespace_iMaxDirectionalHitIndicators

// @f4 0x142a84330  game/interface/menus/HUDFlashObjects.cpp:26
namespace ns_init_HUDNamespace_iMaxExplosiveIndicators {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting HUDNamespace_iMaxExplosiveIndicators;   // INISetting "iMaxExplosiveIndicators:Interface"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_HUDNamespace_iMaxExplosiveIndicators();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxExplosiveIndicators:Interface": registers it with the INISettingCollection.
// src: STRING "iMaxExplosiveIndicators:Interface" (the key of the setting at HUDNamespace_iMaxExplosiveIndicators)
void InitINISetting_iMaxExplosiveIndicators_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&HUDNamespace_iMaxExplosiveIndicators);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_HUDNamespace_iMaxExplosiveIndicators);
}
}   // namespace ns_init_HUDNamespace_iMaxExplosiveIndicators

// @f4 0x142bcc490
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HUDFlashObjects()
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

// @f4 0x142bcc4f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFlashObjects {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFlashObjects()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HUDFlashObjects

// @f4 0x142bcc500
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDFlashObjects {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDFlashObjects()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HUDFlashObjects

// @f4 0x142bcc510
namespace ns_atexit_fExplosiveIndicatorScreenRadius {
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

// The INI setting "fExplosiveIndicatorScreenRadius:Interface".
extern SettingT<INISettingCollection> fExplosiveIndicatorScreenRadius;

// Exit-time destructor of the INI setting "fExplosiveIndicatorScreenRadius:Interface".  src: STRING "fExplosiveIndicatorScreenRadius:Interface" (the setting's key)
void DestroyINISetting_fExplosiveIndicatorScreenRadius_Interface()
{
    fExplosiveIndicatorScreenRadius.~SettingT();
}
}   // namespace ns_atexit_fExplosiveIndicatorScreenRadius

// @f4 0x142bcc550
namespace ns_atexit_HUDNamespace_iMaxDirectionalHitIndicators {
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

// The INI setting "iMaxDirectionalHitIndicators:Interface".
extern SettingT<INISettingCollection> HUDNamespace_iMaxDirectionalHitIndicators;

// Exit-time destructor of the INI setting "iMaxDirectionalHitIndicators:Interface".  src: STRING "iMaxDirectionalHitIndicators:Interface" (the setting's key)
void DestroyINISetting_iMaxDirectionalHitIndicators_Interface()
{
    HUDNamespace_iMaxDirectionalHitIndicators.~SettingT();
}
}   // namespace ns_atexit_HUDNamespace_iMaxDirectionalHitIndicators

// @f4 0x142bcc590
namespace ns_atexit_HUDNamespace_iMaxExplosiveIndicators {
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

// The INI setting "iMaxExplosiveIndicators:Interface".
extern SettingT<INISettingCollection> HUDNamespace_iMaxExplosiveIndicators;

// Exit-time destructor of the INI setting "iMaxExplosiveIndicators:Interface".  src: STRING "iMaxExplosiveIndicators:Interface" (the setting's key)
void DestroyINISetting_iMaxExplosiveIndicators_Interface()
{
    HUDNamespace_iMaxExplosiveIndicators.~SettingT();
}
}   // namespace ns_atexit_HUDNamespace_iMaxExplosiveIndicators
