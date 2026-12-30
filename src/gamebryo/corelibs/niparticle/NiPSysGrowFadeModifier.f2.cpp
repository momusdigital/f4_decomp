// Functions of gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <cmath>

// @f4 0x141c73bd0  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:158
// NiPSysGrowFadeModifier::IsEqual (vtable slot 31): equal when the base
// modifier data matches and the grow/fade times and generations are the same.

struct NiPSysGrowFadeModifier
{
	char pad00[0x30];
	float growTime;           // +0x30
	uint16_t growGeneration;  // +0x34
	char pad36[2];
	float fadeTime;           // +0x38
	uint16_t fadeGeneration;  // +0x3C
	char pad3E[2];
	float baseScale;          // +0x40
};

bool NiPSysModifier_IsEqual(NiPSysGrowFadeModifier* self, NiPSysGrowFadeModifier* other);

bool NiPSysGrowFadeModifier_IsEqual(NiPSysGrowFadeModifier* self, NiPSysGrowFadeModifier* pkObject)
{
	return NiPSysModifier_IsEqual(self, pkObject) && self->growTime == pkObject->growTime && self->growGeneration == pkObject->growGeneration && self->fadeTime == pkObject->fadeTime && self->baseScale == pkObject->baseScale && self->fadeGeneration == pkObject->fadeGeneration;
}

// @f4 0x141c73d90  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:49
// Reference: FNV nipsysgrowfademodifier.cpp; target data layout and result adapted.
extern const float NiPSysModifier_ms_fEpsilon;
struct NiParticleInfo {float field0,field4,field8,age,lifeSpan,m_numElementsToReadInThisBlock;unsigned short generation,field1a;unsigned int field1c;};
struct NiPSysData {
unsigned int field0;
unsigned int field4;
unsigned int m_uiRefCount;
unsigned int fieldc;
unsigned int field10;
unsigned short activeCount,field16;
unsigned int field18;
unsigned int field1c;
unsigned int m_kBound_m_kCenter_x;
unsigned int m_kBound_m_kCenter_y;
unsigned int m_kBound_m_kCenter_z;
unsigned int m_kBound_m_fRadius;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
float* m_pfSizes;
unsigned int field58;
unsigned int field5c;
unsigned int field60;
unsigned int field64;
unsigned int field68;
unsigned int field6c;
unsigned int field70;
unsigned int field74;
unsigned int m_uiSubTextureOffsetCount;
unsigned int fAspectRatio;
unsigned int fSpeedToAspectAspect2;
unsigned int fSpeedToAspectSpeed1;
unsigned int fSpeedToAspectSpeed2;
unsigned int field8c;
NiParticleInfo* m_pkParticleInfo;};
struct Modifier {
unsigned int field0;
unsigned int field4;
unsigned int field8;
unsigned int fieldc;
unsigned int m_numElementsToReadInOtherBlocks;
unsigned int m_numElementsToReadInThisBlock;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
float m_fGrowthTime;unsigned short m_usGrowGenerationLimit,field36;float m_fFadeDuration;unsigned short m_usFadeGenerationLimit,field3e;float m_fInitialScale;bool NiPSysGrowFadeModifier_Update(unsigned int,NiPSysData*);};
bool Modifier::NiPSysGrowFadeModifier_Update(unsigned int, NiPSysData* pkData)

{

    float scaleRange = 1.0f - m_fInitialScale;

    for (unsigned short i = 0; i < pkData->activeCount; ++i)

    {

        const NiParticleInfo& particle = pkData->m_pkParticleInfo[i];

        float fade = 1.0f;

        if (particle.generation == m_usGrowGenerationLimit && particle.age < m_fGrowthTime && m_fGrowthTime != 0.0f)

        {

            fade = particle.age / m_fGrowthTime;

        }

        float grow = 1.0f;

        float remaining = particle.lifeSpan - particle.age;

        if (particle.generation == m_usFadeGenerationLimit && remaining < m_fFadeDuration && m_fFadeDuration != 0.0f)

        {

            grow = remaining / m_fFadeDuration;

        }

        float ratio = grow > fade ? fade : grow;

        float scale = ratio * scaleRange + m_fInitialScale;

        if (scale < NiPSysModifier_ms_fEpsilon)

        {

            scale = NiPSysModifier_ms_fEpsilon;

        }

        pkData->m_pfSizes[i] = scale;

    }

    return true;
}

// @f4 0x142af3810  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_NiPSysGrowFadeModifier;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_NiPSysGrowFadeModifier()
{
    float divisor = real_3f758559;
    float factor = real_3f800a31;
    ISQRT_ADDITIVE_CONSTANT_NiPSysGrowFadeModifier = factor / sqrtf(divisor);
}

// @f4 0x142af3830  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysGrowFadeModifier;

void init_ISQRT_FACTOR_NiPSysGrowFadeModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysGrowFadeModifier = result;
}
