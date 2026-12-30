// Functions of game/interface/hud/HUDCrosshair in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "NiPoint2.h"
#include "shared/BGSEquipIndex.h"
#include "types/BSFixedStringCS.h"
#include "types/BSSceneGraph.h"
#include "types/AimModel.h"

// @f4 0x140a23a10  game/interface/hud/HUDCrosshair.cpp:61
namespace ns_HUDCrosshair_ctor {
class Value
{
public:
    void* pObjectInterface;
    uint32_t Type;
    uint32_t unk0c;
    void* mValue;
    uint8_t HasLooped[0x8];
};


struct FXCrosshairBase
{
    uint8_t unk00[0x4d0];
};

struct CrosshairModeSink
{
    uint8_t unk00[0x20];
};

struct RolloverSink
{
    uint8_t unk00[0x18];
};

struct PointerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct DisplayInfo
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};


struct Movie
{
    virtual void unk00();
    virtual void ProcessEvent();
    virtual void GetCurrentFrame();
    virtual void HasLooped();
    virtual void GotoFrame();
    virtual void GotoLabeledFrame();
    virtual void SetPlayState();
    virtual void GetPlayState();
    virtual void IsValid();
    virtual void SetVisible();
    virtual void GetVisible();
    virtual void GetASTimerMs();
    virtual void SetViewport();
    virtual void GetViewport();
    virtual void SetViewScaleMode();
    virtual void GetViewScaleMode();
    virtual void SetViewAlignment();
    virtual void GetViewAlignment();
    virtual void getDisplayInfo(DisplayInfo* info);
};

struct Timer
{
    uint8_t unk00[0x1d0];
};

struct HUDCrosshair
{
    void* unk00;
    Value value;
    uint8_t GotoLabeledFrame[0x28];
    void* eventSinkVtable;
    uint8_t GetASTimerMs[0x38];
    PointerArray ShaderFXObjectsA;
    uint8_t unka8[0x50];
    FXCrosshairBase CrosshairBase_mc;
    CrosshairModeSink CrosshairModeEvent;
    RolloverSink RolloverIsCrime;
    BSFixedStringCS fixedString;
    uint64_t TopLeft;
    uint64_t BottomRight;
    float fScreenWidth;
    float fMinRadius;
    float fMaxRadius;
    float fOldRadius;
    float CrosshairAlphaPercent;
    uint8_t CrosshairSettingEnabled;
};

extern "C" {
    extern void* HUDCrosshair_vftable_BSGFxDisplayObject[];
    extern void* HUDCrosshair_vftable_BSTEventSink[];
    extern char str_CrosshairBase_mc[];
    extern char str_None[];
}
extern uint32_t S21_HUDCrosshair;
extern BSFixedStringCS NoneStr;
extern void atexit_nsFlashCrosshair_QCSNone_NoneStr();
extern uint32_t BSGraphics_gState_uiScreenWidth;
extern float fCrosshairAlphaPercent_uValue_str;
extern float real_42c80000;
extern uint8_t bCrosshairEnabled_uValue_str;

const void* nsHUDModes_QCrosshairModesA(HUDCrosshair* self, const Value& value, const char* name);
void HUDComponentBase_ctor(HUDCrosshair* self, const Value& value, const char* name, const void* params);
Value* GetChildElement(Value* parent, Value& result, const char* name);
void HUDCrosshair_FXCrosshairBase_ctor(FXCrosshairBase* fxBase, Value* value);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* iface, Value* value, void* object);
void BSTValueEventSink_PlayerCrosshairModeEvent_ctor(CrosshairModeSink* sink);
void BSTValueEventSink_HUDRolloverIsCrime_ctor(RolloverSink* sink);
void BSFixedStringCS_ctor_char(BSFixedStringCS* string, const char* text);
void atexit_atonexit(void (*fn)());
void BSFixedStringCS_ctor_2(BSFixedStringCS* dest, const BSFixedStringCS* source);
Movie* BSGFxObject_GetParentMovie(Value* value);
void HUDComponentBase_SetWidgetDisplayEnabled(HUDCrosshair* self, uint8_t mode);
void BSGFxDisplayObjectScopedUpdate_ctor(Timer* timer, FXCrosshairBase* fxBase);
void BSGFxDisplayObjectScopedUpdate_SetAlpha(Timer* timer, float scale);
void BSGFxDisplayObjectScopedUpdate_dtor(Timer* timer);

HUDCrosshair* HUDCrosshair_ctor(HUDCrosshair* self, const Value& arFlashObject, const char* apMemberName)
{
    const void* params = nsHUDModes_QCrosshairModesA(self, arFlashObject, apMemberName);
    HUDComponentBase_ctor(self, arFlashObject, apMemberName, params);

    FXCrosshairBase* fxBase = &self->CrosshairBase_mc;
    self->unk00 = HUDCrosshair_vftable_BSGFxDisplayObject;
    self->eventSinkVtable = HUDCrosshair_vftable_BSTEventSink;

    {
        Value child;
        Value* childValue = GetChildElement(&self->value, child, str_CrosshairBase_mc);
        HUDCrosshair_FXCrosshairBase_ctor(fxBase, childValue);
        unsigned int childFlags = child.Type >> 6;
        bool isRef = (childFlags & 1) != 0;
        if (isRef)
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(child.pObjectInterface, &child, child.mValue);
    }

    BSTValueEventSink_PlayerCrosshairModeEvent_ctor(&self->CrosshairModeEvent);
    BSTValueEventSink_HUDRolloverIsCrime_ctor(&self->RolloverIsCrime);

    if ((S21_HUDCrosshair & 1) == 0)
    {
        S21_HUDCrosshair |= 1;
        BSFixedStringCS_ctor_char(&NoneStr, str_None);
        atexit_atonexit(atexit_nsFlashCrosshair_QCSNone_NoneStr);
    }
    BSFixedStringCS_ctor_2(&self->fixedString, &NoneStr);

    uint64_t scaleBase = BSGraphics_gState_uiScreenWidth;
    float scale = static_cast<float>(scaleBase);
    self->fMinRadius = 10.0f;
    self->fScreenWidth = scale;
    self->fMaxRadius = 100.0f;
    self->fOldRadius = 10.0f;

    float currentScale = fCrosshairAlphaPercent_uValue_str;
    float maxScale = real_42c80000;
    float resultScale;
    if (currentScale > maxScale)
        resultScale = maxScale;
    else if (currentScale < 0.0f)
        resultScale = 0.0f;
    else
        resultScale = currentScale;
    self->CrosshairAlphaPercent = resultScale;

    self->CrosshairSettingEnabled = bCrosshairEnabled_uValue_str;

    Movie* movie = BSGFxObject_GetParentMovie(&self->value);
    DisplayInfo visibleRect;
    movie->getDisplayInfo(&visibleRect);
    NiPoint2 bottomRight = { visibleRect.unk08, visibleRect.unk0c };
    NiPoint2 topLeft = { visibleRect.unk00, visibleRect.unk04 };
    self->TopLeft = *reinterpret_cast<uint64_t*>(&topLeft);
    self->BottomRight = *reinterpret_cast<uint64_t*>(&bottomRight);

    HUDComponentBase_SetWidgetDisplayEnabled(self, self->CrosshairSettingEnabled);

    {
        PointerArray* array = &self->ShaderFXObjectsA;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
        if (index != 0xffffffff)
        {
            void** data = static_cast<void**>(array->allocator.data);
            void** slot = &data[index];
            if (slot)
                *slot = fxBase;
        }
    }

    Timer displayInfo;
    BSGFxDisplayObjectScopedUpdate_ctor(&displayInfo, fxBase);
    BSGFxDisplayObjectScopedUpdate_SetAlpha(&displayInfo, self->CrosshairAlphaPercent);
    BSGFxDisplayObjectScopedUpdate_dtor(&displayInfo);

    return self;
}
}   // namespace ns_HUDCrosshair_ctor

// @f4 0x140a23dc0  game/interface/hud/HUDCrosshair.cpp:126
namespace ns_HUDCrosshair_UpdateCrosshairAlpha {
extern "C" void BSGFxDisplayObjectScopedUpdate_ctor(void* self, void* src);
extern "C" void BSGFxDisplayObjectScopedUpdate_SetAlpha(void* self, float value);
extern "C" void BSGFxDisplayObjectScopedUpdate_dtor(void* self);
extern "C" float fCrosshairAlphaPercent_uValue_str;
extern "C" float real_42c80000;

struct HUDCrosshair {
    uint8_t unk00[0xf8];
    uint8_t unk_f8[0x530];
    float CrosshairAlphaPercent;
};

extern "C" void HUDCrosshair_UpdateCrosshairAlpha(HUDCrosshair* self)
{
    float xmm1 = fCrosshairAlphaPercent_uValue_str;
    if (xmm1 == self->CrosshairAlphaPercent) {
        return;
    }
    float xmm0 = real_42c80000;
    if (!(xmm1 > xmm0)) {
        xmm0 = 0.0f;
        if (!(xmm1 < xmm0)) {
            xmm0 = xmm1;
        }
    }
    self->CrosshairAlphaPercent = xmm0;
    uint8_t displayInfo[0x1d0];
    BSGFxDisplayObjectScopedUpdate_ctor(displayInfo, &self->unk_f8);
    BSGFxDisplayObjectScopedUpdate_SetAlpha(displayInfo, self->CrosshairAlphaPercent);
    BSGFxDisplayObjectScopedUpdate_dtor(displayInfo);
}
}   // namespace ns_HUDCrosshair_UpdateCrosshairAlpha

// @f4 0x140a24010  game/interface/hud/HUDCrosshair.cpp:205
namespace ns_HUDCrosshair_UpdateSpreadReticleRadius {



class BSGFxObject
{
public:
    void SetMemberFloat(const char* memberName, float value);

    char pad_0000[8];
};


// src: PC_PDB_2019 0x140a24010
class HUDCrosshair
{
public:
    void UpdateSpreadReticleRadius();

private:
    char pad_0000[0x100];
    BSGFxObject CrosshairBase_mc;               // 0x100
    char pad_0108[0x600 - 0x108];
    BSFixedStringCS CurrentReticleState;        // 0x600
    NiPoint2 TopLeft;                           // 0x608
    NiPoint2 BottomRight;                       // 0x610
    float fScreenWidth;                         // 0x618
    float fMinRadius;                           // 0x61c
    float fMaxRadius;                           // 0x620
    float fOldRadius;                           // 0x624
};

extern const float real_3f800000;               // 1.0f
extern const char str_Standard[];              // "Standard"
extern const char str_requestedRadius[];              // "requestedRadius"
extern float RAD_TO_DEG_HUDCrosshair;                     // RAD_TO_DEG
extern BGSEquipIndex BGSEquipIndex_DEFAULT;             // BGSEquipIndex::DEFAULT
extern BSFixedStringCS StandardStr;           // the "Standard" reticle state name
extern unsigned S22_HUDCrosshair;                  // its initialization guard
extern BSSceneGraph* Main_spWorldRoot;             // Main::spWorldRoot's scene graph
extern Actor* pPlayer_2;                    // the player
extern unsigned BSGraphics_gState_uiBackBufferWidth;                  // BSGraphics::gState.uiBackBufferWidth

extern AimModel* Actor_GetAimModel(Actor* pActor, BGSEquipIndex equipIndex);
extern void BSFixedStringCS_ctor_char(BSFixedStringCS* pString, const char* pcName);
extern void atexit_nsFlashCrosshair_QCSStandard_StandardStr();

static inline float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

// src: PC_PDB_2019 0x140a24010
void HUDCrosshair::UpdateSpreadReticleRadius()
{
    if ((S22_HUDCrosshair & 1) == 0)
    {
        S22_HUDCrosshair |= 1;
        BSFixedStringCS_ctor_char(&StandardStr, str_Standard);
        atexit(atexit_nsFlashCrosshair_QCSStandard_StandardStr);
    }

    if (this->CurrentReticleState.pData == StandardStr.pData)
    {
        float fDegreesPerPixel = (float)BSGraphics_gState_uiBackBufferWidth / Main_spWorldRoot->fCurrentFOV;

        float fminRadius = 0.0f;
        float fmaxRadius = 0.0f;

        AimModel* pAimModel = Actor_GetAimModel(pPlayer_2, BGSEquipIndex_DEFAULT);

        if (!pAimModel)
            return;

        pAimModel->GetFireConeRadiusExtents(fmaxRadius, fminRadius);

        fmaxRadius = fmaxRadius * (RAD_TO_DEG_HUDCrosshair * fDegreesPerPixel);
        fminRadius = fminRadius * (RAD_TO_DEG_HUDCrosshair * fDegreesPerPixel);

        float fRadius = pAimModel->GetFireConeRadius() * (RAD_TO_DEG_HUDCrosshair * fDegreesPerPixel);

        if (fRadius != this->fOldRadius)
        {
            float width = this->BottomRight.x - this->TopLeft.x;
            float k = real_3f800000 / this->fScreenWidth;
            this->fMinRadius = Lerp(this->TopLeft.x, width, k * fminRadius);
            this->fMaxRadius = Lerp(this->TopLeft.x, width, k * fmaxRadius);
            float fRequestedRadius = Lerp(this->TopLeft.x, width, k * fRadius);

            if (fRequestedRadius > this->fMaxRadius)
                fRequestedRadius = this->fMaxRadius;
            else if (fRequestedRadius < this->fMinRadius)
                fRequestedRadius = this->fMinRadius;

            this->CrosshairBase_mc.SetMemberFloat(str_requestedRadius, fRequestedRadius);

            this->fOldRadius = fRadius;
        }
    }
}
}   // namespace ns_HUDCrosshair_UpdateSpreadReticleRadius

// @f4 0x140a24200  game/interface/hud/HUDCrosshair.cpp:98
namespace ns_HUDCrosshair_SetExtents {

class HUDCrosshair
{
public:
    void SetExtents(float afMaxRadius, float afMinRadius);
    uint8_t unk000[0x608];
    NiPoint2 TopLeft;          // 608
    NiPoint2 BottomRight;      // 610
    float fScreenWidth;        // 618
    float fMinRadius;          // 61c
    float fMaxRadius;          // 620
};

inline float Lerp(float a, float b, float t) { return (b - a) * t + a; }

// src: PC_PDB_2019 0x140a24200
void HUDCrosshair::SetExtents(float afMaxRadius, float afMinRadius)
{
    float fMax = afMaxRadius / fScreenWidth;
    float fMin = afMinRadius / fScreenWidth;
    fMinRadius = Lerp(TopLeft.x, BottomRight.x - TopLeft.x, fMin);
    fMaxRadius = Lerp(TopLeft.x, BottomRight.x - TopLeft.x, fMax);
}
}   // namespace ns_HUDCrosshair_SetExtents
