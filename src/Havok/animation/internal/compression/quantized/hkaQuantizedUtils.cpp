// Functions of Havok/animation/internal/compression/quantized/hkaQuantizedUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "types/hkaCompression.h"

// @f4 0x14201a730  Havok/animation/internal/compression/quantized/hkaQuantizedUtils.cpp:20
// Animation feature-enabled flag, set by hkaProcessFlyingColors (unnamed in the symbol map)
extern hkBool HK_flyingcolors_animation_hkaQuantizedUtils;

extern "C" void hkaCheckKeycode();
extern "C" void hkaProcessFlyingColors(hkBool* pEnabled);


// src: PC_PDB_2019 0x14201a730
void hkaCompression::sampleDynamicScalarsInternal(float* poseOut, int numPoseOut, unsigned short const* elements, float const* minimums, float const* spans, unsigned short const* values, int n)
{
	if (!HK_flyingcolors_animation_hkaQuantizedUtils)
	{
		hkaCheckKeycode();
		hkaProcessFlyingColors(&HK_flyingcolors_animation_hkaQuantizedUtils);
		if (!HK_flyingcolors_animation_hkaQuantizedUtils)
		{
			return;
		}
	}

	// Four scalars at a time
	int i = 0;
	const int numBlocks = n & ~3;
	for (; i < numBlocks; i += 4)
	{
		hkIntVector quantized;
		quantized.load<2>(reinterpret_cast<const hkUint32*>(values + i));
		quantized.setConvertLowerU16ToU32(quantized);

		hkVector4f value;
		quantized.convertS32ToF32(value);

		hkVector4f span;
		span.load<4>(spans + i);
		hkVector4f minimum;
		minimum.load<4>(minimums + i);

		value.mul(span);
		value.add(minimum);

		value.getComponent<0>().store<1>(poseOut + elements[i]);
		value.getComponent<1>().store<1>(poseOut + elements[i + 1]);
		value.getComponent<2>().store<1>(poseOut + elements[i + 2]);
		value.getComponent<3>().store<1>(poseOut + elements[i + 3]);
	}

	// Remaining scalars one by one
	for (; i < n; i++)
	{
		hkSimdFloat32 value;
		value.setFromUint16(values[i]);

		hkSimdFloat32 span;
		span.load<1>(spans + i);
		hkSimdFloat32 minimum;
		minimum.load<1>(minimums + i);

		value.mul(span);
		value.add(minimum);
		value.store<1>(poseOut + elements[i]);
	}
}
