// Functions of gamebryo/corelibs/niparticle/NiPSysData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>
#include "types/NiParticleInfo.h"

// @f4 0x141c63fc0  gamebryo/corelibs/niparticle/NiPSysData.cpp:354
// NiPSysData::IsEqual (vtable slot 31): equal when the base particles data
// matches, both have or lack rotation speeds, every particle info (and
// rotation speed) is equal, and the max-added and added counts are the same.


bool NiParticleInfo_IsEqual(NiParticleInfo* info, NiParticleInfo* other);

struct NiPSysData
{
	char pad00[0x14];
	uint16_t vertexCount;            // +0x14
	char pad16[0x90 - 0x16];
	NiParticleInfo* particleInfo;    // +0x90
	float* rotationSpeeds;           // +0x98
	uint16_t maxAdded;               // +0xA0
	uint16_t numAdded;               // +0xA2
};

bool NiParticlesData_IsEqual(NiPSysData* self, NiPSysData* other);

bool NiPSysData_IsEqual(NiPSysData* self, NiPSysData* pkObject)
{
	if (!NiParticlesData_IsEqual(self, pkObject))
		return false;
	if (self->rotationSpeeds && !pkObject->rotationSpeeds || !self->rotationSpeeds && pkObject->rotationSpeeds)
		return false;
	for (uint16_t i = 0; i < self->vertexCount; ++i) {
		if (!NiParticleInfo_IsEqual(&self->particleInfo[i], &pkObject->particleInfo[i]))
			return false;
		if (self->rotationSpeeds && self->rotationSpeeds[i] != pkObject->rotationSpeeds[i])
			return false;
	}
	if (self->maxAdded != pkObject->maxAdded || self->numAdded != pkObject->numAdded)
		return false;
	return true;
}

// @f4 0x142af2ad0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysData;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysData()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysData = result;
}

// @f4 0x142af2af0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysData;

void init_ISQRT_FACTOR_NiPSysData()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysData = result;
}
