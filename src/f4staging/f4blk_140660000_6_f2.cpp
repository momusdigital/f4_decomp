// src/f4staging/f4blk_140660000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"


// @f4 0x140666820
namespace f4m_140666820 {
class hkbGeneratorOutput;

struct NiAVObject;

class BShkFloatController
{
public:
    virtual ~BShkFloatController();
    virtual void vf08();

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

extern float DAT_142cbf224;
extern float DAT_142c4b198;
extern float DAT_142c48d60;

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
            if (value != DAT_142cbf224)
            {
                value = value * DAT_142c4b198;
                if (value >= DAT_142c48d60)
                    value = DAT_142c48d60;
                PhonemeMorphTarget* morph = ((PhonemeRoot*)root)->morph;
                if (morph != nullptr)
                {
                    uint32_t index = nTarget;
                    if (index < 0x36 && value >= 0.0f && value <= DAT_142c48d60)
                        morph->weights[index] = value;
                }
            }
        }
    }
}
}   // namespace f4m_140666820
