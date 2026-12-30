// Functions of shared/nvflex/Debris in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x14025ea30  shared/nvflex/Debris.cpp:539
namespace ns_NVFlex_GetDebris {

namespace NVFlex
{

struct DebrisTemplate
{
    uint8_t pad0[0x14];
    float mWeight;
};

struct DebrisList
{
    DebrisTemplate** mData;
    uint64_t mPad8;
    uint32_t mCount;
    uint32_t mPad14;
};

extern DebrisList* NVFlex_debrisTemplates;

uint32_t CalculateBaseDebrisType(const char*, const BSFixedString&, const char*);
float BSRandom_Float(float, float);

// src: PC_PDB_2019 0x14025ea30
DebrisTemplate* GetDebris(const char* nifName, const BSFixedString& matName, const char* collideeName, float decalSize)
{
    uint32_t idx = CalculateBaseDebrisType(nifName, matName, collideeName);
    if (idx == 0x19)
        return 0;

    uint32_t count = NVFlex_debrisTemplates[idx].mCount;
    if (count == 0)
        return 0;

    float maxWeight = 1.0f;
    if (decalSize > 30.0f)
        maxWeight = 2.0f;
    else if (decalSize > 20.0f)
        maxWeight = 1.5f;

    float r = BSRandom_Float(0.0f, maxWeight);
    DebrisList* arr = &NVFlex_debrisTemplates[idx];
    uint32_t i = 0;
    for (; i < count; ++i)
    {
        r -= arr->mData[i]->mWeight;
        if (r < 0.0f)
            break;
    }
    if (i == count)
        i = count - 1;
    return arr->mData[i];
}

} // namespace NVFlex
}   // namespace ns_NVFlex_GetDebris

// @f4 0x14025eb80  shared/nvflex/Debris.cpp:578
namespace ns_NVFlex_GetDebrisFromType {
namespace BSRandom
{
    float Float(float min, float max);
}

namespace NVFlex
{
    struct DebrisTemplate
    {
        char* path;
        void* asset;
        float scale;
        float frequency;
        float normalVelocity;
        float randomVelocity;
        float lifetime;
    };

    enum DebrisType : unsigned int
    {
        DebrisType_Count = 25
    };

    struct DebrisTypeInfo
    {
        DebrisTemplate** templates;
        void* field08;
        unsigned int count;
    };
}

extern NVFlex::DebrisTypeInfo* NVFlex_debrisTemplates;
extern const float real_3f800000;

namespace NVFlex
{

// src: PC_PDB_2019 0x14025eb80
DebrisTemplate* GetDebrisFromType(DebrisType type)
{
    if (type == DebrisType_Count)
        return 0;

    unsigned int count = NVFlex_debrisTemplates[type].count;
    if (!count)
        return 0;

    float chance = BSRandom::Float(0.0f, real_3f800000);
    unsigned int index = 0;
    for (; index < count; ++index)
    {
        chance -= NVFlex_debrisTemplates[type].templates[index]->frequency;
        if (0.0f > chance)
            break;
    }
    if (index == count)
        index = count - 1;
    return NVFlex_debrisTemplates[type].templates[index];
}

}
}   // namespace ns_NVFlex_GetDebrisFromType
