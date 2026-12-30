// src: Havok 2014.1.0 r1 hkaBlender.h:97, hkaIndividualBlender.inl:638-649 (hkaBlender::localFromModel), hkQsTransformf.inl:307-312 (setMulInverseMul); PDB 1.10.155 0x14201e000
#define HK_DISABLE_MATH_CONSTRUCTORS
#ifndef HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"

namespace hkaBlender
{
	void localFromModel(hkQsTransformf* poseLocalOut, hkQsTransformf* poseModelIn, const hkInt16* parentIndices, int numBones, const hkQsTransformf& worldFromModel);
}

void hkaBlender::localFromModel(hkQsTransformf* poseLocalOut, hkQsTransformf* poseModelIn, const hkInt16* parentIndices, int numBones, const hkQsTransformf& worldFromModel)
{
	for (int i = numBones; i--; )
	{
		int p = parentIndices[i];

		const hkQsTransformf modelFromBone = poseModelIn[i];
		const hkQsTransformf modelFromParent = p >= 0 ? poseModelIn[p] : worldFromModel;

		poseLocalOut[i].setMulInverseMul(modelFromParent, modelFromBone);
	}
}
