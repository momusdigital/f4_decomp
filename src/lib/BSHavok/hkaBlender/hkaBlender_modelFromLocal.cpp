// src: Havok 2010.2.0 hkaBatchBlender.inl:343 (hkaBlender::modelFromLocal); PC_PDB_2019 0x14201e290
#define HK_DISABLE_MATH_CONSTRUCTORS
#ifndef HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#endif
#include "hkPlanarPrelude.h"

namespace hkaBlender
{
	void modelFromLocal(hkQsTransformf* poseModelOut, hkQsTransformf* poseLocalIn, const hkInt16* parentIndices, int numBones, const hkQsTransformf& worldFromModel);
}

void hkaBlender::modelFromLocal(hkQsTransformf* poseModelOut, hkQsTransformf* poseLocalIn, const hkInt16* parentIndices, int numBones, const hkQsTransformf& worldFromModel)
{
	for (int i = 0; i < numBones; i++)
	{
		int p = parentIndices[i];

		const hkQsTransformf parentFromBone = poseLocalIn[i];
		const hkQsTransformf modelFromParent = p >= 0 ? poseModelOut[p] : worldFromModel;

		poseModelOut[i].setMul(modelFromParent, parentFromBone);
	}
}
