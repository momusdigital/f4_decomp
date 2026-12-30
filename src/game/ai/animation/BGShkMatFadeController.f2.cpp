// Functions of game/ai/animation/BGShkMatFadeController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiAVObject.h"
#include "hkbGeneratorOutput.h"
#include "types/BSShaderUtil.h"

// @f4 0x140f9a9d0  game/ai/animation/BGShkMatFadeController.cpp:53


class BShkFloatController
{
public:
    virtual ~BShkFloatController();
    virtual void UnidentifiedSlot01();
    float GetRawValue(const hkbGeneratorOutput& arOutput) const;  // src: PC_PDB_2019

protected:
    const void* binding;  // src: reasoned name for the controller state preceding its target
    NiAVObject* target;  // src: reasoned name from the scene object receiving the fade
};

class BGShkMatFadeController : public BShkFloatController
{
public:
    virtual void Sync(const hkbGeneratorOutput& arOutput);

private:
    float fLastFade;  // src: PC_PDB_2019
};

extern const float real_7f7fffee;
extern const float real_3f800000;

// src: PC_PDB_2019 0x140f9a9d0
void BGShkMatFadeController::Sync(const hkbGeneratorOutput& arOutput)
{
    NiAVObject* object = target;
    if (!object)
        return;

    const float rawFade = GetRawValue(arOutput);
    float alpha = rawFade;
    if (rawFade == real_7f7fffee && real_7f7fffee == fLastFade)
        return;

    if (rawFade > real_3f800000)
        alpha = real_3f800000;
    else if (rawFade < 0.0f)
        alpha = 0.0f;

    if (alpha == fLastFade)
        return;

    const bool culled = alpha == 0.0f;
    object->SetAppCulled(culled);
    fLastFade = rawFade;
    if (!culled)
        BSShaderUtil::SetMaterialAlpha(object, alpha, false);
}
