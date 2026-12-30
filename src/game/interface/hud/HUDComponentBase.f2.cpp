// Functions of game/interface/hud/HUDComponentBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140a22b10  game/interface/hud/HUDComponentBase.cpp:85
extern float appTimer_fRealTimeDelta;
extern float real_3f800000;
extern float real_bf800000;
extern float real_42c80000;

struct HUDComponentBase
{
    virtual void unk00();
    virtual void AppendShaderFXInfos();
    virtual void ProcessHUDMessage();
    virtual void Reinitialize();
    virtual void UpdateDisplayObject();
    virtual void UpdateHUDMode();
    virtual void SetColor();
    virtual bool CanBeVisible();

    uint8_t unk08Bytes[0xe0];
    float fFadePerSecond;
    uint32_t eFadeState;
};

struct Solver
{
    uint8_t unk00[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(Solver* solver, HUDComponentBase* object);
float BSGFxDisplayObjectScopedUpdate_ModifyAlpha(Solver* solver, float value);
void BSGFxDisplayObjectScopedUpdate_dtor(Solver* solver);

void HUDComponentBase_UpdateDisplayObject(HUDComponentBase* object)
{
    uint32_t state = object->eFadeState;
    if (state - 2 <= 1)
    {
        Solver displayUpdater;
        float base = appTimer_fRealTimeDelta * object->fFadePerSecond;
        bool increasing = (state == 2);
        float signedValue = (increasing ? real_3f800000 : real_bf800000) * base;
        BSGFxDisplayObjectScopedUpdate_ctor(&displayUpdater, object);
        float result = BSGFxDisplayObjectScopedUpdate_ModifyAlpha(&displayUpdater, signedValue);
        if (signedValue > 0.0f ? result == real_42c80000 : result == 0.0f)
            object->eFadeState = increasing ? 0 : 1;
        BSGFxDisplayObjectScopedUpdate_dtor(&displayUpdater);
    }
    if (object->CanBeVisible())
    {
        if (object->eFadeState != 0)
            object->eFadeState = 2;
    }
    else
    {
        if (object->eFadeState != 1)
            object->eFadeState = 3;
    }
}
