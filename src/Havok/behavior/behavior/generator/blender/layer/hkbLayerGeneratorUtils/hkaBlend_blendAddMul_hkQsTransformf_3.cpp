// src: Havok 2014.1.0 SDK, Animation/Animation/Playback/SampleAndBlend/hkaBlend.inl (doBlendAddMul4 :10,
//      hkaBlend::blendAddMul :69) and hkaBlend.h (BLEND_* flags)
#include "hkPlanarPrelude.h"

namespace hkaBlend
{
	enum BlendFlags
	{
		BLEND_USE_SAMPLE_WEIGHT = 1,
		BLEND_USE_BASE = 2,
		BLEND_USE_SAMPLE_ALPHA = 4
	};

	template <class Type, int flags>
	void __cdecl blendAddMul( Type* base, float* baseW, const Type* sample, const float* sampleW, const hkSimdFloat32& sampleAlpha, int n );
}

static __forceinline void doBlendAddMul4( hkQsTransformf* __restrict base, const hkQsTransformf* __restrict sample, const hkVector4f& sampleWeights )
{
	hkQsTransformf b[4];
	b[0] = base[0];
	b[1] = base[1];
	b[2] = base[2];
	b[3] = base[3];

	hkQsTransformf s[4];
	s[0] = sample[0];
	s[1] = sample[1];
	s[2] = sample[2];
	s[3] = sample[3];

	b[0].blendAddMul( s[0], sampleWeights.getComponent<0>() );
	b[1].blendAddMul( s[1], sampleWeights.getComponent<1>() );
	b[2].blendAddMul( s[2], sampleWeights.getComponent<2>() );
	b[3].blendAddMul( s[3], sampleWeights.getComponent<3>() );

	base[0] = b[0];
	base[1] = b[1];
	base[2] = b[2];
	base[3] = b[3];
}

template <class Type, int flags>
void __cdecl hkaBlend::blendAddMul( Type* base, float* baseW, const Type* sample, const float* sampleW, const hkSimdFloat32& sampleAlpha, int n )
{
	enum
	{
		useSampleW = flags & BLEND_USE_SAMPLE_WEIGHT,
		useSampleAlpha = flags & BLEND_USE_SAMPLE_ALPHA,
		useBase = flags & BLEND_USE_BASE
	};

	const int num = ( n + 3 ) / 4;

	hkVector4f* baseWV = reinterpret_cast<hkVector4f*>( baseW );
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

		// The SDK's doBlendSetMul4 branch (no BLEND_USE_BASE) is left out: this instance always has BLEND_USE_BASE, and the
		// shared hkQsTransformf header has no scalar-weight setMul for that helper.
		doBlendAddMul4( base, sample, sampleWeights );

		if ( useBase )
		{
			baseWV->setAdd( *baseWV, sampleWeights );
		}
		else
		{
			*baseWV = sampleWeights;
		}
		++baseWV;
		if ( useSampleW )
		{
			++sampleWV;
		}
	}
}

template void __cdecl hkaBlend::blendAddMul<hkQsTransformf, 3>( hkQsTransformf*, float*, const hkQsTransformf*, const float*, const hkSimdFloat32&, int );
