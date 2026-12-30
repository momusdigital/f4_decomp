// src/f4staging/f4blk_140f90000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiAVObject.h"


// @f4 0x140f9a9d0
namespace f4m_140f9a9d0 {
class hkbGeneratorOutput;

class BSShaderUtil
{
public:
    static void SetMaterialAlpha(NiAVObject* object, float alpha, bool recurse);  // src: PC_PDB_2019
};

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

extern const float DAT_142cbf224;
extern const float DAT_142c48d60;

// src: PC_PDB_2019 0x140f9a9d0
void BGShkMatFadeController::Sync(const hkbGeneratorOutput& arOutput)
{
    NiAVObject* object = target;
    if (!object)
        return;

    const float rawFade = GetRawValue(arOutput);
    float alpha = rawFade;
    if (rawFade == DAT_142cbf224 && DAT_142cbf224 == fLastFade)
        return;

    if (rawFade > DAT_142c48d60)
        alpha = DAT_142c48d60;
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
}   // namespace f4m_140f9a9d0
