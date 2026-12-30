// Functions of Havok/behavior/behavior/utils/hkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkbUtils.h"

// @f4 0x1418831c0  Havok/behavior/behavior/utils/hkbUtils.cpp:843
// src: PC_PDB_2019 0x1418831c0
float hkbUtils::calcTimeDeltaAdjustedGain(float gain, float currentTimestep, float baseTimestep)
{
	if (baseTimestep <= 0.0f) return gain;
	float r = 1.0f - powf(1.0f - gain, currentTimestep / baseTimestep);
	return hkMath::clamp<float, float, float>(r, 0.0f, 1.0f);
}
