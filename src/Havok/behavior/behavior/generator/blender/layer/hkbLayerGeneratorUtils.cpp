// Functions of Havok/behavior/behavior/generator/blender/layer/hkbLayerGeneratorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x141fcf200  Havok/animation/animation/playback/sampleandblend/hkablend.inl:11
// src: PC_PDB_2019 0x141fcf200
void doBlendAddMul4(hkQsTransformf* base, const hkQsTransformf* sample, hkVector4fParameter sampleWeights)
{
    hkQsTransformf base0 = base[0];
    hkQsTransformf base1 = base[1];
    hkQsTransformf base2 = base[2];
    hkQsTransformf base3 = base[3];
    const hkQsTransformf sample0 = sample[0];
    const hkQsTransformf sample1 = sample[1];
    const hkQsTransformf sample2 = sample[2];
    const hkQsTransformf sample3 = sample[3];

    base0.blendAddMul(sample0, sampleWeights.getComponent<0>());
    base1.blendAddMul(sample1, sampleWeights.getComponent<1>());
    base2.blendAddMul(sample2, sampleWeights.getComponent<2>());
    base3.blendAddMul(sample3, sampleWeights.getComponent<3>());

    base[0] = base0;
    base[1] = base1;
    base[2] = base2;
    base[3] = base3;
}

// @f4 0x141fcf530  Havok/animation/animation/playback/sampleandblend/hkablend.inl:42
// src: PC_PDB_2019 0x141fcf530
void doBlendSetMul4(hkQsTransformf* base, const hkQsTransformf* sample, hkVector4fParameter sampleWeights)
{
    hkQsTransformf result[4];
    const hkQsTransformf sample0 = sample[0];
    const hkQsTransformf sample1 = sample[1];
    const hkQsTransformf sample2 = sample[2];
    const hkQsTransformf sample3 = sample[3];

    const hkSimdFloat32 weight0 = sampleWeights.getComponent<0>();
    result[0].m_translation.setMul(sample0.m_translation, weight0);
    result[0].m_scale.setMul(sample0.m_scale, weight0);
    result[0].m_rotation.m_vec.setMul(sample0.m_rotation.m_vec, weight0);

    const hkSimdFloat32 weight1 = sampleWeights.getComponent<1>();
    result[1].m_translation.setMul(sample1.m_translation, weight1);
    result[1].m_scale.setMul(sample1.m_scale, weight1);
    result[1].m_rotation.m_vec.setMul(sample1.m_rotation.m_vec, weight1);

    const hkSimdFloat32 weight2 = sampleWeights.getComponent<2>();
    result[2].m_translation.setMul(sample2.m_translation, weight2);
    result[2].m_scale.setMul(sample2.m_scale, weight2);
    result[2].m_rotation.m_vec.setMul(sample2.m_rotation.m_vec, weight2);

    const hkSimdFloat32 weight3 = sampleWeights.getComponent<3>();
    result[3].m_translation.setMul(sample3.m_translation, weight3);
    result[3].m_scale.setMul(sample3.m_scale, weight3);
    result[3].m_rotation.m_vec.setMul(sample3.m_rotation.m_vec, weight3);

    base[0] = result[0];
    base[1] = result[1];
    base[2] = result[2];
    base[3] = result[3];
}

// @f4 0x141fcf660  Havok/animation/animation/playback/sampleandblend/hkablend.inl:144
// src: Havok 2014.1.0 SDK, Animation/Animation/Playback/SampleAndBlend/hkaBlend.inl (doBlendAdditive4),
//      hkaBlend.h (BlendHint) and Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.inl
//      (applyAdditiveTransform)

struct hkaAnimationBinding
{
	enum BlendHint
	{
		NORMAL = 0,
		ADDITIVE_DEPRECATED = 1,
		ADDITIVE = 2
	};
};

template <hkaAnimationBinding::BlendHint B>
static __forceinline void applyAdditiveTransform( const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut )
{
	switch ( B )
	{
	case hkaAnimationBinding::ADDITIVE:
		resultOut.setMul( poseTransform, additiveTransform );
		break;
	case hkaAnimationBinding::ADDITIVE_DEPRECATED:
		resultOut.setMul( additiveTransform, poseTransform );
		break;
	}
}

void __cdecl doBlendAdditive4( hkQsTransformf* base, const hkQsTransformf* sample, const hkVector4f& sampleWeights, hkaAnimationBinding::BlendHint blendHint )
{
	hkQsTransformf b0, b1, b2, b3;
	b0 = base[0];
	b1 = base[1];
	b2 = base[2];
	b3 = base[3];

	hkQsTransformf s0, s1, s2, s3;
	s0 = sample[0];
	s1 = sample[1];
	s2 = sample[2];
	s3 = sample[3];

	hkQsTransformf a0, a1, a2, a3;
	if ( blendHint == hkaAnimationBinding::ADDITIVE_DEPRECATED )
	{
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b0, s0, a0 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b1, s1, a1 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b2, s2, a2 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>( b3, s3, a3 );
	}
	else
	{
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b0, s0, a0 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b1, s1, a1 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b2, s2, a2 );
		applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( b3, s3, a3 );
	}

	b0.setInterpolate4( b0, a0, sampleWeights.getComponent<0>() );
	b1.setInterpolate4( b1, a1, sampleWeights.getComponent<1>() );
	b2.setInterpolate4( b2, a2, sampleWeights.getComponent<2>() );
	b3.setInterpolate4( b3, a3, sampleWeights.getComponent<3>() );

	base[0] = b0;
	base[1] = b1;
	base[2] = b2;
	base[3] = b3;
}

// @f4 0x141fd02b0  Havok/behavior/behavior/generator/blender/layer/hkbLayerGeneratorUtils.cpp:27
namespace hkaBlend
{
	template <class T, int N>
	void blendAddMul(T* blendedTransforms, float* blendedWeights, const T* transforms, const float* weights, const hkSimdFloat32& alpha, int numTransforms);
}

// src: PC_PDB_2019 0x141fd02b0
void blendInPartitions(const hkQsTransformf* partitionPose, int numBones,
	const float* partitionSpaceBoneWeights, int trackOutputOffset,
	hkQsTransformf* outputPose, float* outputBoneWeights)
{
	int firstAligned = (trackOutputOffset + 3) & ~3;
	int alignedCount = (numBones - firstAligned + trackOutputOffset) & ~3;
	int sourceIndex = 0;
	for (int outputIndex = trackOutputOffset; outputIndex < firstAligned; ++outputIndex)
	{
		if (sourceIndex >= numBones)
			break;
		float weight = partitionSpaceBoneWeights[sourceIndex];
		outputPose[outputIndex].blendAddMul(partitionPose[sourceIndex], hkSimdFloat32(weight));
		outputBoneWeights[outputIndex] += weight;
		++sourceIndex;
	}
	if (alignedCount > 0)
	{
		hkSimdFloat32 sampleAlpha = hkSimdFloat32::convert(_mm_set1_ps(1.0f));
		hkaBlend::blendAddMul<hkQsTransformf, 3>(outputPose + firstAligned, outputBoneWeights + firstAligned,
			partitionPose + sourceIndex, partitionSpaceBoneWeights + sourceIndex,
			sampleAlpha, alignedCount);
		sourceIndex += alignedCount;
	}
	int endIndex = trackOutputOffset + numBones;
	for (int outputIndex = trackOutputOffset + sourceIndex; outputIndex < endIndex; ++outputIndex, ++sourceIndex)
	{
		float weight = partitionSpaceBoneWeights[sourceIndex];
		outputPose[outputIndex].blendAddMul(partitionPose[sourceIndex], hkSimdFloat32(weight));
		outputBoneWeights[outputIndex] += weight;
	}
}

// @f4 0x141fd0580  Havok/behavior/behavior/generator/blender/layer/hkbLayerGeneratorUtils.cpp:77
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
extern void hkaAdditiveAnimationUtility_applyAdditiveTransform(const hkQsTransformf &, const hkQsTransformf &, int,
                          hkQsTransformf &);
extern void hkaBlend_blendAdditive_hkQsTransformf_3(hkQsTransformf *, const hkQsTransformf *,
                          const float *, const hkSimdFloat32 &, int, int);

// src: PC_PDB_2019 0x141fd0580
void addInPartitions(const hkQsTransformf *partitionPose, short numBones,
                     const float *partitionSpaceBoneWeights,
                     signed char additiveFlag, int trackOutputOffset,
                     hkQsTransformf *outputPose) {
  const int hint = (additiveFlag & 1) ? 2 : 1;
  const int aligned = (trackOutputOffset + 3) & ~3;
  const int bulk = (numBones - aligned + trackOutputOffset) & ~3;
  int bone = 0;
  for (int i = trackOutputOffset; i < aligned && bone < numBones; ++i, ++bone) {
    float w = partitionSpaceBoneWeights[bone];
    hkQsTransformf additiveResult;
    hkaAdditiveAnimationUtility_applyAdditiveTransform(outputPose[trackOutputOffset + bone], partitionPose[bone],
                  hint, additiveResult);
    outputPose[i].setInterpolate4(outputPose[i], additiveResult,
                                  hkSimdFloat32::convert(_mm_set1_ps(w)));
  }
  if (bulk > 0) {
    hkaBlend_blendAdditive_hkQsTransformf_3(outputPose + aligned, partitionPose + bone,
                  partitionSpaceBoneWeights + bone,
                  hkSimdFloat32::convert(_mm_set1_ps(1.0f)), bulk, hint);
    bone += bulk;
  }
  const int end = trackOutputOffset + numBones;
  for (int i = trackOutputOffset + bone; i < end; ++bone, ++i) {
    float w = partitionSpaceBoneWeights[bone];
    hkQsTransformf additiveResult;
    hkaAdditiveAnimationUtility_applyAdditiveTransform(outputPose[i], partitionPose[bone], hint, additiveResult);
    outputPose[i].setInterpolate4(outputPose[i], additiveResult,
                                  hkSimdFloat32::convert(_mm_set1_ps(w)));
  }
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141fd19c0  Havok/animation/animation/rig/hkaSkeleton.h:64
struct Partition;

struct Partition
{
    uint8_t pad0[0x8];
    unsigned short m_startBoneIndex; // +0x8
    unsigned short m_numBones; // +0xa
};

void hkStringPtr_ctor_char(void*, int, unsigned short);

void* hkaSkeleton_Partition_ctor_short(Partition* apArg1, short startIndex, short numBones)
{
    hkStringPtr_ctor_char(apArg1, 0, numBones);
    apArg1->m_startBoneIndex = startIndex;
    apArg1->m_numBones = numBones;
    return apArg1;
}
