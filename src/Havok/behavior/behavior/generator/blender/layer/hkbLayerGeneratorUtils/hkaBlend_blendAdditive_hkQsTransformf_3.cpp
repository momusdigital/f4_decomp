// src: Havok 2014.1.0 SDK, Animation/Animation/Playback/SampleAndBlend/hkaBlend.inl (doBlendAdditive4,
//      hkaBlend::blendAdditive), hkaBlend.h (BLEND_* flags, BlendHint) and
//      Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.inl (applyAdditiveTransform)
#include "hkPlanarPrelude.h"

struct hkaAnimationBinding
{
	enum BlendHint
	{
		NORMAL = 0,
		ADDITIVE_DEPRECATED = 1,
		ADDITIVE = 2
	};
};

namespace hkaBlend
{
	enum BlendFlags
	{
		BLEND_USE_BASE = 1,
		BLEND_USE_SAMPLE_WEIGHT = 2,
		BLEND_USE_SAMPLE_ALPHA = 4
	};

	template <class Type, int flags>
	void __cdecl blendAdditive( Type* base, const Type* sample, const float* sampleW, const hkSimdFloat32& sampleAlpha, int n, hkaAnimationBinding::BlendHint blendHint );
}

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

static __forceinline void doBlendAdditive4( hkQsTransformf* base, const hkQsTransformf* sample, const hkVector4f& sampleWeights, hkaAnimationBinding::BlendHint blendHint )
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

template <class Type, int flags>
void __cdecl hkaBlend::blendAdditive( Type* base, const Type* sample, const float* sampleW, const hkSimdFloat32& sampleAlpha, int n, hkaAnimationBinding::BlendHint blendHint )
{
	enum
	{
		useSampleW = flags & BLEND_USE_SAMPLE_WEIGHT,
		useSampleAlpha = flags & BLEND_USE_SAMPLE_ALPHA,
		useBase = flags & BLEND_USE_BASE
	};

	const int num = ( n + 3 ) / 4;

	const hkVector4f* sampleWV = reinterpret_cast<const hkVector4f*>( sampleW );

	for ( int i = 0; i < num; ++i, base += 4, sample += 4 )
	{
		hkVector4f sampleWeights;
		if ( useSampleAlpha && useSampleW )
		{
			sampleWeights.setMul( sampleAlpha, *sampleWV );
		}
		else if ( useSampleAlpha )
		{
			sampleWeights.setAll( sampleAlpha );
		}
		else if ( useSampleW )
		{
			sampleWeights = *sampleWV;
		}

		doBlendAdditive4( base, sample, sampleWeights, blendHint );

		if ( useSampleW )
		{
			++sampleWV;
		}
	}
}

template void __cdecl hkaBlend::blendAdditive<hkQsTransformf, 3>( hkQsTransformf*, const hkQsTransformf*, const float*, const hkSimdFloat32&, int, hkaAnimationBinding::BlendHint );
