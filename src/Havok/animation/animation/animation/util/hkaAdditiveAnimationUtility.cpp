// Functions of Havok/animation/animation/animation/util/hkaAdditiveAnimationUtility in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14198a4c0  Havok/animation/animation/animation/util/hkaAdditiveAnimationUtility.cpp:19
namespace ns_hkaAdditiveAnimationUtility_createAdditiveFromPose {
// Havok 2014.1 hkaAdditiveAnimationUtility.h
class hkaAdditiveAnimationUtility
{
	public:
		struct Input
		{
			int m_numberOfTransformTracks;
			int m_numberOfPoses;
			const hkQsTransform* m_baseData;
			const hkQsTransform* m_originalData;
		};

		static void __cdecl createAdditiveFromPose( const Input& input, hkQsTransform* deltaOut );
		static void __cdecl computeDefaultAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
};

// src: PC_PDB_2019 0x14198a4c0
void hkaAdditiveAnimationUtility::createAdditiveFromPose( const Input& input, hkQsTransform* deltaOut )
{
	for ( int p = input.m_numberOfPoses - 1; p >= 0; p-- )
	{
		for ( int t = 0; t < input.m_numberOfTransformTracks; ++t )
		{
			computeDefaultAdditiveTransform( input.m_originalData[p * input.m_numberOfTransformTracks + t], input.m_baseData[t], deltaOut[p * input.m_numberOfTransformTracks + t] );
		}
	}
}
}   // namespace ns_hkaAdditiveAnimationUtility_createAdditiveFromPose

// @f4 0x14198a550  Havok/animation/animation/animation/util/hkaAdditiveAnimationUtility.cpp:32
namespace ns_hkaAdditiveAnimationUtility_createAdditiveFromAnimation {
// Havok 2014.1 hkaAdditiveAnimationUtility.h
class hkaAdditiveAnimationUtility
{
	public:
		struct Input
		{
			int m_numberOfTransformTracks;
			int m_numberOfPoses;
			const hkQsTransform* m_baseData;
			const hkQsTransform* m_originalData;
		};

		static void __cdecl createAdditiveFromAnimation( const Input& input, hkQsTransform* deltaOut );
		static void __cdecl computeDefaultAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
};

// src: PC_PDB_2019 0x14198a550
void hkaAdditiveAnimationUtility::createAdditiveFromAnimation( const Input& input, hkQsTransform* deltaOut )
{
	for ( int p = input.m_numberOfPoses - 1; p >= 0; p-- )
	{
		for ( int t = 0; t < input.m_numberOfTransformTracks; ++t )
		{
			computeDefaultAdditiveTransform( input.m_originalData[p * input.m_numberOfTransformTracks + t], input.m_baseData[p * input.m_numberOfTransformTracks + t], deltaOut[p * input.m_numberOfTransformTracks + t] );
		}
	}
}
}   // namespace ns_hkaAdditiveAnimationUtility_createAdditiveFromAnimation

// @f4 0x14198a5d0  Havok/animation/animation/animation/util/hkaAdditiveAnimationUtility.cpp:45
namespace ns_hkaAdditiveAnimationUtility_createAdditiveFromReferencePose {
// Havok 2014.1 hkaAdditiveAnimationUtility.h
class hkaAdditiveAnimationUtility
{
	public:
		struct ReferencePoseInput
		{
			int m_numberOfTransformTracks;
			int m_numberOfPoses;
			const hkQsTransform* m_originalData;
			hkQsTransform* m_referencePose;
			int m_numReferencePose;
			hkInt16* m_transformTrackToBoneIndices;
			hkInt32 m_numTransformTrackToBoneIndices;
		};

		static void __cdecl createAdditiveFromReferencePose( const ReferencePoseInput& input, hkQsTransform* deltaOut );
		static void __cdecl computeDefaultAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
};

// src: PC_PDB_2019 0x14198a5d0
void hkaAdditiveAnimationUtility::createAdditiveFromReferencePose( const ReferencePoseInput& input, hkQsTransform* deltaOut )
{
	hkBool identityMapping = false;
	if ( input.m_transformTrackToBoneIndices == 0 )
	{
		identityMapping = true;
	}

	for ( int p = input.m_numberOfPoses - 1; p >= 0; p-- )
	{
		for ( int t = 0; t < input.m_numberOfTransformTracks; t++ )
		{
			const hkQsTransform& orig = input.m_originalData[p * input.m_numberOfTransformTracks + t];
			hkQsTransform& out = deltaOut[p * input.m_numberOfTransformTracks + t];
			const hkInt16 bone = identityMapping ? hkInt16( t ) : input.m_transformTrackToBoneIndices[t];
			computeDefaultAdditiveTransform( orig, input.m_referencePose[bone], out );
		}
	}
}
}   // namespace ns_hkaAdditiveAnimationUtility_createAdditiveFromReferencePose

// @f4 0x14198a6a0  Havok/animation/animation/animation/util/hkaAdditiveAnimationUtility.cpp:66
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaAdditiveAnimationUtility_computeDefaultAdditiveTransform {
// hkaAdditiveAnimationUtility::computeDefaultAdditiveTransform  // src: PC_PDB_2019 0x14198a6a0
// Written after the Havok 2014.1.0 SDK headers (Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.h and
// .inl, Animation/Animation/Animation/hkaAnimationBinding.h).
// The additive transform of an original transform against a base transform, for the default blend hint (ADDITIVE).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/hkaAnimationBinding.h (its blend hints); a private stand-in
// until include/ has the class
class hkaAnimationBinding
{
public:
	enum BlendHint
	{
		NORMAL = 0,
		ADDITIVE_DEPRECATED = 1,
		ADDITIVE = 2,
	};
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.h (the members this file
// uses); a private stand-in until include/ has the class
class hkaAdditiveAnimationUtility
{
public:
	template<hkaAnimationBinding::BlendHint>
	static void __cdecl computeAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
	static void __cdecl computeDefaultAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.inl
template <hkaAnimationBinding::BlendHint HINT>
void __forceinline __cdecl hkaAdditiveAnimationUtility::computeAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut )
{
	switch (HINT)
	{
	case hkaAnimationBinding::ADDITIVE:
		{
			resultOut.setMulInverseMul( baseTransform, origTransform );
			break;
		}
	case hkaAnimationBinding::ADDITIVE_DEPRECATED:
		{
			resultOut.setMulMulInverse( origTransform, baseTransform );
			break;
		}
	}
}

// src: Havok 2014.1.0 SDK, hkaAnimation.lib (hkaAdditiveAnimationUtility.obj): the .cpp is not shipped; its debug
// build calls the ADDITIVE instance
void __cdecl hkaAdditiveAnimationUtility::computeDefaultAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut )
{
	computeAdditiveTransform<hkaAnimationBinding::ADDITIVE>( origTransform, baseTransform, resultOut );
}
}   // namespace ns_hkaAdditiveAnimationUtility_computeDefaultAdditiveTransform
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14198a850  Havok/animation/animation/animation/util/hkaAdditiveAnimationUtility.cpp:71
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// hkaAdditiveAnimationUtility::applyAdditiveTransform  // src: PC_PDB_2019 0x14198a850
// Written after the Havok 2014.1.0 SDK headers (Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.h and .inl).
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/hkaAnimationBinding.h (the blend hints only); a private
// stand-in until include/ has the class
class hkaAnimationBinding
{
public:
    enum BlendHint
    {
        NORMAL = 0,
        ADDITIVE_DEPRECATED = 1,
        ADDITIVE = 2,
    };
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.h (the members this file
// uses); a private stand-in until include/ has the class
class hkaAdditiveAnimationUtility
{
public:
    template <hkaAnimationBinding::BlendHint Hint>
    static void applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut);
    static void applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkaAnimationBinding::BlendHint blendHint, hkQsTransformf& resultOut);
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.inl
// Applies an additive transform to a pose transform as the blend hint asks (only the two additive hints are supported).
template <hkaAnimationBinding::BlendHint Hint>
__forceinline void hkaAdditiveAnimationUtility::applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut)
{
    switch (Hint)
    {
    case hkaAnimationBinding::ADDITIVE:
        {
            resultOut.setMul(poseTransform, additiveTransform);
            break;
        }
    case hkaAnimationBinding::ADDITIVE_DEPRECATED:
        {
            resultOut.setMul(additiveTransform, poseTransform);
            break;
        }
    }
}

// Applies the additive transform for a blend hint known only at run time; other hints are not supported.
void hkaAdditiveAnimationUtility::applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkaAnimationBinding::BlendHint blendHint, hkQsTransformf& resultOut)
{
    switch (blendHint)
    {
    case hkaAnimationBinding::ADDITIVE:
        {
            applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>(poseTransform, additiveTransform, resultOut);
            break;
        }
    case hkaAnimationBinding::ADDITIVE_DEPRECATED:
        {
            applyAdditiveTransform<hkaAnimationBinding::ADDITIVE_DEPRECATED>(poseTransform, additiveTransform, resultOut);
            break;
        }
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14198aa10  Havok/animation/animation/animation/util/hkaAdditiveAnimationUtility.inl:33
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaAdditiveAnimationUtility_applyAdditiveTransform_1 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaAdditiveAnimationUtility {
public:
    template <int T>
    static void applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut);
};

// src: PC_PDB_2019 0x14198aa10
template <>
void hkaAdditiveAnimationUtility::applyAdditiveTransform<1>(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut)
{
    hkVector4f extraTrans;
    extraTrans._setRotatedDir(additiveTransform.m_rotation, poseTransform.m_translation);
    resultOut.m_translation.setAdd(additiveTransform.m_translation, extraTrans);
    resultOut.m_rotation.setMul(additiveTransform.m_rotation, poseTransform.m_rotation);
    resultOut.m_scale.setMul(additiveTransform.m_scale, poseTransform.m_scale);
}
}   // namespace ns_hkaAdditiveAnimationUtility_applyAdditiveTransform_1
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14198ab10  Havok/animation/animation/animation/util/hkaAdditiveAnimationUtility.inl:33
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaAdditiveAnimationUtility_applyAdditiveTransform_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaAdditiveAnimationUtility {
public:
    template <int T>
    static void applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut);
};

// src: PC_PDB_2019 0x14198ab10
template <>
void hkaAdditiveAnimationUtility::applyAdditiveTransform<2>(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform, hkQsTransformf& resultOut)
{
    hkVector4f extraTrans;
    extraTrans._setRotatedDir(poseTransform.m_rotation, additiveTransform.m_translation);
    resultOut.m_translation.setAdd(poseTransform.m_translation, extraTrans);
    resultOut.m_rotation.setMul(poseTransform.m_rotation, additiveTransform.m_rotation);
    resultOut.m_scale.setMul(poseTransform.m_scale, additiveTransform.m_scale);
}
}   // namespace ns_hkaAdditiveAnimationUtility_applyAdditiveTransform_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14198ac10  Havok/animation/animation/animation/util/hkaAdditiveAnimationUtility.inl:11
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaAdditiveAnimationUtility_computeAdditiveTransform_2 {
// hkaAdditiveAnimationUtility::computeDefaultAdditiveTransform  // src: PC_PDB_2019 0x14198ac10
// Written after the Havok 2014.1.0 SDK headers (Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.h and
// .inl, Animation/Animation/Animation/hkaAnimationBinding.h).
// The additive transform of an original transform against a base transform, for the default blend hint (ADDITIVE).
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/hkaAnimationBinding.h (its blend hints); a private stand-in
// until include/ has the class
class hkaAnimationBinding
{
public:
	enum BlendHint
	{
		NORMAL = 0,
		ADDITIVE_DEPRECATED = 1,
		ADDITIVE = 2,
	};
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.h (the members this file
// uses); a private stand-in until include/ has the class
class hkaAdditiveAnimationUtility
{
public:
	template<hkaAnimationBinding::BlendHint>
	static void __cdecl computeAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
	static void __cdecl computeDefaultAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut );
};

// src: Havok 2014.1.0 SDK, Animation/Animation/Animation/Util/hkaAdditiveAnimationUtility.inl
template <hkaAnimationBinding::BlendHint HINT>
void __forceinline __cdecl hkaAdditiveAnimationUtility::computeAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut )
{
	switch (HINT)
	{
	case hkaAnimationBinding::ADDITIVE:
		{
			resultOut.setMulInverseMul( baseTransform, origTransform );
			break;
		}
	case hkaAnimationBinding::ADDITIVE_DEPRECATED:
		{
			resultOut.setMulMulInverse( origTransform, baseTransform );
			break;
		}
	}
}

// src: Havok 2014.1.0 SDK, hkaAnimation.lib (hkaAdditiveAnimationUtility.obj): the .cpp is not shipped; its debug
// build calls the ADDITIVE instance
void __cdecl hkaAdditiveAnimationUtility::computeDefaultAdditiveTransform( const hkQsTransform& origTransform, const hkQsTransform& baseTransform, hkQsTransform& resultOut )
{
	computeAdditiveTransform<hkaAnimationBinding::ADDITIVE>( origTransform, baseTransform, resultOut );
}
}   // namespace ns_hkaAdditiveAnimationUtility_computeAdditiveTransform_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
