// Functions of gamebryo/corelibs/niparticle/NiPSysSpawnModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <xmmintrin.h>
#include <cmath>
#include <math.h>
#include "types/NiPSysSpawnModifier.h"

// @f4 0x141c790b0  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:311
// NiPSysSpawnModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the spawn counts, ratios, speed and direction chaos values are the same.


bool NiPSysModifier_IsEqual(NiPSysSpawnModifier* self, NiPSysSpawnModifier* other);

bool NiPSysSpawnModifier_IsEqual(NiPSysSpawnModifier* self, NiPSysSpawnModifier* other)
{
	return NiPSysModifier_IsEqual(self, other) && other->m_usNumSpawnGenerations == self->m_usNumSpawnGenerations
		&& other->m_fPercentageSpawned == self->m_fPercentageSpawned
		&& other->m_usMinNumToSpawn == self->m_usMinNumToSpawn
		&& other->m_usMaxNumToSpawn == self->m_usMaxNumToSpawn
		&& other->m_fSpawnSpeedChaos == self->m_fSpawnSpeedChaos
		&& other->m_fSpawnDirChaos == self->m_fSpawnDirChaos
		&& other->m_fLifeSpan == self->m_fLifeSpan
		&& other->m_fLifeSpanVar == self->m_fLifeSpanVar;
}

// @f4 0x141c792d0  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:58
namespace ns_NiPSysSpawnModifier_SpawnParticles {
extern "C" float NiParticles_fGlobalEmissionScaleS; // NiParticles::fGlobalEmissionScaleS  // src: PDB 1.10.155
extern "C" float BSRandom_Float0To1(); // BSRandom::Float0To1  // src: PDB 1.10.155

struct ModelData
{
    char pad[0x90];
    void* m_pObject;
};

struct NiParticleSystem
{
    char pad[0x160];
    ModelData* m_spModelData;
};

struct SpawnEntry
{
    char pad[0x18];
    unsigned short m_usGeneration;
    char pad2[0x6];
};

struct NiPSysSpawnModifier
{
    char pad[0x30];
    unsigned short m_usNumSpawnGenerations; // src: PDB 1.10.155
    float m_fPercentageSpawned;            // src: PDB 1.10.155

    void SpawnParticles(float fCurrentTime, float fSpawnTime, unsigned short usOldIndex, NiParticleSystem* pkOldPSystem);
};

// NiPSysSpawnModifier::SpawnParticles  // src: PDB 1.10.155
void NiPSysSpawnModifier::SpawnParticles(float fCurrentTime, float fSpawnTime, unsigned short usOldIndex, NiParticleSystem* pkOldPSystem)
{
    NiParticleSystem* system = pkOldPSystem;
    unsigned short index = usOldIndex;
    void* modelDataPtr = system->m_spModelData;
    unsigned short numGenerations = m_usNumSpawnGenerations;
    SpawnEntry* entries = (SpawnEntry*)((ModelData*)modelDataPtr)->m_pObject;

    if (entries[index].m_usGeneration < numGenerations)
    {
        float randomValue = BSRandom_Float0To1();
        if (randomValue <= NiParticles_fGlobalEmissionScaleS * m_fPercentageSpawned)
            BSRandom_Float0To1();
    }
}
}   // namespace ns_NiPSysSpawnModifier_SpawnParticles

// @f4 0x142af3ce0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysSpawnModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysSpawnModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysSpawnModifier = result;
}

// @f4 0x142af3d00  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysSpawnModifier;

void init_ISQRT_FACTOR_NiPSysSpawnModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysSpawnModifier = result;
}
