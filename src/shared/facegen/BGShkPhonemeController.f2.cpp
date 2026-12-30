// Functions of shared/facegen/BGShkPhonemeController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "hkbGeneratorOutput.h"
#include "NiAVObject.h"

// @f4 0x140666820  shared/facegen/BGShkPhonemeController.cpp:108


class BShkFloatController
{
public:
    virtual ~BShkFloatController();
    virtual void Init();

    float GetRawValue(const hkbGeneratorOutput& arOutput) const;

    void* pad08[1];
    NiAVObject* m_target;
};

class BGShkPhonemeController : public BShkFloatController
{
public:
    virtual void Sync(const hkbGeneratorOutput& arOutput);

    BSFixedString TargetName;
    uint16_t nTarget;
    int16_t iTargetState;
};

extern float real_7f7fffee;
extern float real_3c23d70a;
extern float real_3f800000;

struct PhonemeMorphTarget
{
    uint8_t pad00[0xf0];
    float weights[0x36];
};

struct PhonemeRoot
{
    uint8_t pad00[0x170];
    PhonemeMorphTarget* morph;
};

typedef void (__fastcall *FindTargetFn)(BGShkPhonemeController*, const char*, NiAVObject*);

// src: PC_PDB_2019 0x140666820
void BGShkPhonemeController::Sync(const hkbGeneratorOutput& arOutput)
{
    if (iTargetState >= 1)
    {
        NiAVObject* target = m_target;
        const char* name = TargetName.QString();
        FindTargetFn findTarget = (FindTargetFn)(*(uint64_t**)this)[3];
        findTarget(this, name, target);
    }
    if (iTargetState == -1)
    {
        NiAVObject* root = m_target;
        if (root != nullptr)
        {
            float value = GetRawValue(arOutput);
            if (value != real_7f7fffee)
            {
                value = value * real_3c23d70a;
                if (value >= real_3f800000)
                    value = real_3f800000;
                PhonemeMorphTarget* morph = ((PhonemeRoot*)root)->morph;
                if (morph != nullptr)
                {
                    uint32_t index = nTarget;
                    if (index < 0x36 && value >= 0.0f && value <= real_3f800000)
                        morph->weights[index] = value;
                }
            }
        }
    }
}
