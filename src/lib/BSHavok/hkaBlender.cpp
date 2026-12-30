// Functions of lib/BSHavok/hkaBlender in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <Windows.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x14201a8e0  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:11
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaBlender_blend_float {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace hkaBlender {
enum BLEND_MODE { SUBTRACTIVE = -1, NORMAL = 0, ADDITIVE = 1 };
void blend(float *__restrict dst, const float *__restrict srcL, const float *__restrict srcR, const hkSimdFloat32 &alpha, int n, BLEND_MODE blendMode);
}

// src: PC_PDB_2019 0x14201a8e0
void hkaBlender::blend(float *__restrict dst, const float *__restrict srcL, const float *__restrict srcR, const hkSimdFloat32 &alpha, int n, BLEND_MODE blendMode) {
    if (n <= 0)
        return;
    const hkSimdFloat32 oneMinusAlpha = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - alpha;
    switch (blendMode) {
    case ADDITIVE:
    {
        hkSimdFloat32 l; l.load<1>(srcL);
        hkSimdFloat32 r; r.load<1>(srcR);
        const int last = n - 1;
        for (int i = 0; i < last; i++) {
            hkSimdFloat32 res = alpha * r + l;
            l.load<1>(srcL + i + 1);
            r.load<1>(srcR + i + 1);
            res.store<1>(dst + i);
        }
        hkSimdFloat32 res = alpha * r + l;
        res.store<1>(dst + last);
    }
        break;
    case NORMAL:
    {
        hkSimdFloat32 l; l.load<1>(srcL);
        hkSimdFloat32 r; r.load<1>(srcR);
        const int last = n - 1;
        for (int i = 0; i < last; i++) {
            hkSimdFloat32 res = alpha * r + oneMinusAlpha * l;
            l.load<1>(srcL + i + 1);
            r.load<1>(srcR + i + 1);
            res.store<1>(dst + i);
        }
        hkSimdFloat32 res = alpha * r + oneMinusAlpha * l;
        res.store<1>(dst + last);
    }
        break;
    case SUBTRACTIVE:
    {
        hkSimdFloat32 l; l.load<1>(srcL);
        hkSimdFloat32 r; r.load<1>(srcR);
        const int last = n - 1;
        for (int i = 0; i < last; i++) {
            hkSimdFloat32 res = l - alpha * r;
            l.load<1>(srcL + i + 1);
            r.load<1>(srcR + i + 1);
            res.store<1>(dst + i);
        }
        hkSimdFloat32 res = l - alpha * r;
        res.store<1>(dst + last);
    }
        break;
    }
}
}   // namespace ns_hkaBlender_blend_float
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201aa90  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:77
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaBlender_blend_hkVector4f {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace hkaBlender {
enum BLEND_MODE { SUBTRACTIVE = -1, NORMAL = 0, ADDITIVE = 1 };
void blend(hkVector4f *__restrict dst, const hkVector4f *__restrict srcL, const hkVector4f *__restrict srcR, const hkSimdFloat32 &alpha, int n, BLEND_MODE blendMode);
}

// src: PC_PDB_2019 0x14201aa90
void hkaBlender::blend(hkVector4f *__restrict dst, const hkVector4f *__restrict srcL, const hkVector4f *__restrict srcR,
                       const hkSimdFloat32 &alpha, int n, BLEND_MODE blendMode) {
    switch (blendMode) {
    case ADDITIVE:
        for (int i = 0; i < n; ++i)
            dst[i].setAddMul(srcL[i], srcR[i], alpha);
        break;
    case NORMAL:
        for (int i = 0; i < n; ++i)
            dst[i].setInterpolate(srcL[i], srcR[i], alpha);
        break;
    case SUBTRACTIVE:
        for (int i = 0; i < n; ++i)
            dst[i].setSubMul(srcL[i], srcR[i], alpha);
        break;
    }
}
}   // namespace ns_hkaBlender_blend_hkVector4f
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201ab60  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:107
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSimdReal_1")
namespace ns_hkaBlender_blend_hkQuaternionf {
#define HK_DISABLE_MATH_CONSTRUCTORS

// hkMathHeaderConstantDefinitions.h (Havok 2014.1)
#define hkSimdReal_1 (hkSimdReal::getConstant<HK_QUADREAL_1>())

// hkaBlender.h (Havok 2014.1 Animation)
namespace hkaBlender
{
	enum BLEND_MODE
	{
		NORMAL = 0,
		ADDITIVE = 1,
		SUBTRACTIVE = -1
	};

	enum ROTATION_MODE
	{
		LERP = 0,
		SLERP = 1
	};

	void blend( hkQuaternion* __restrict dst, const hkQuaternion* __restrict srcL, const hkQuaternion* __restrict srcR, const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode );
}

// hkaIndividualBlenderUtils.inl (Havok 2014.1 Animation)
namespace hkaIndividualBlenderUtilities
{
	__forceinline void qlerp( hkQuaternion& dst, const hkQuaternion& srcL, const hkQuaternion& srcR, hkReal alphaR )
	{
		const hkSimdReal dot = srcL.m_vec.dot<4>( srcR.m_vec );
		const hkSimdReal alpha = hkSimdReal::fromFloat(alphaR);
		hkSimdReal beta; beta.setFlipSign(hkSimdReal_1 - alpha, dot.lessZero());
		hkQuaternion tmp;
		tmp.m_vec.setMul( alpha, srcR.m_vec );
		tmp.m_vec.addMul( beta, srcL.m_vec );
		dst = tmp;
	}
}

// hkaIndividualBlender.inl (Havok 2014.1 Animation)
// src: PC_PDB_2019 0x14201ab60
void hkaBlender::blend( hkQuaternion* __restrict dst, const hkQuaternion* __restrict srcL, const hkQuaternion* __restrict srcR, const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode )
{
	if ( rotationMode == SLERP )
	{
		// SLERP
		switch ( blendMode )
		{
		case NORMAL:
			for ( int i = 0; i < n; i++ )
			{
				dst[ i ].setSlerp( srcL[ i ], srcR[ i ], alpha );
			}
			break;

		case ADDITIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkQuaternion comp;
				comp.setMul( srcL[ i ], srcR[ i ] );
				dst[ i ].setSlerp( srcL[ i ], comp, alpha );
			}
			break;

		case SUBTRACTIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkQuaternion comp;
				comp.setMulInverse( srcL[ i ], srcR[ i ] );
				dst[ i ].setSlerp( srcL[ i ], comp, alpha );
			}
			break;
		}
	}
	else
	{
		// LERP
		switch ( blendMode )
		{
		case NORMAL:
			for ( int i = 0; i < n; i++ )
			{
				hkaIndividualBlenderUtilities::qlerp( dst[ i ], srcL[ i ], srcR[ i ], alpha.getReal() );
			}
			break;

		case ADDITIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkQuaternion comp;
				comp.setMul( srcL[ i ], srcR[ i ] );
				hkaIndividualBlenderUtilities::qlerp( dst[ i ], srcL[ i ], comp, alpha.getReal() );
			}
			break;

		case SUBTRACTIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkQuaternion comp;
				comp.setMulInverse( srcL[ i ], srcR[ i ] );
				hkaIndividualBlenderUtilities::qlerp( dst[ i ], srcL[ i ], comp, alpha.getReal() );
			}
			break;
		}
	}
}
}   // namespace ns_hkaBlender_blend_hkQuaternionf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSimdReal_1")

// @f4 0x14201b060  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:178
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaBlender_blend_hkQsTransformf {
// Note: __forceinline on qlerp is the Havok SDK's own HK_FORCE_INLINE: hkaIndividualBlenderUtils.inl:61 (declaration) and :212 (definition), Havok 2014.1.0 r1; HK_FORCE_INLINE is __forceinline on MSVC (Common/Base/Types/hkBaseDefs.h:464).
// src: PC_PDB_2019 0x14201b060
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Animation/Animation/Playback/Utilities/hkaIndividualBlender.inl:177
// hkaBlender::blend for hkQsTransforms. x64 has 16 SIMD registers, so hkaBlender.h picks the individual (not batch) blender.
// qlerp is from hkaIndividualBlenderUtils.inl:212. Types from the shared hkPlanarPrelude.h.
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkaBlender
{
    enum BLEND_MODE
    {
        NORMAL = 0,
        ADDITIVE = 1,
        SUBTRACTIVE = -1
    };

    enum ROTATION_MODE
    {
        LERP = 0,
        SLERP = 1
    };

    void blend(hkQsTransform* __restrict dst, const hkQsTransform* __restrict srcL, const hkQsTransform* __restrict srcR,
               const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode);
}

namespace hkaIndividualBlenderUtilities
{
    // Linearly interpolates two quaternions, keeping polarity into account
    __forceinline void qlerp(hkQuaternion& dst, const hkQuaternion& srcL, const hkQuaternion& srcR, hkReal alphaR)
    {
        const hkSimdReal dot = srcL.m_vec.dot<4>(srcR.m_vec);
        const hkSimdReal alpha = hkSimdReal::fromFloat(alphaR);
        hkSimdReal beta; beta.setFlipSign(hkSimdReal::getConstant<HK_QUADREAL_1>() - alpha, dot.lessZero());
        hkQuaternion tmp;
        tmp.m_vec.setMul(alpha, srcR.m_vec);
        tmp.m_vec.addMul(beta, srcL.m_vec);
        dst = tmp;
    }
}

// Interpolates n hkQsTransform pairs with a single alpha
void hkaBlender::blend(hkQsTransform* __restrict dst, const hkQsTransform* __restrict srcL, const hkQsTransform* __restrict srcR,
                       const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode)
{
    hkQsTransform const* __restrict srcLPtr = srcL;
    hkQsTransform const* __restrict srcRPtr = srcR;
    hkQsTransform* __restrict dstPtr = dst;

    if (rotationMode == SLERP)
    {
        // SLERP
        switch (blendMode)
        {
        case NORMAL:
            for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
            {
                dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, srcRPtr->m_translation, alpha);
                dstPtr->m_rotation.setSlerp(srcLPtr->m_rotation, srcRPtr->m_rotation, alpha);
                dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, srcRPtr->m_scale, alpha);
            }
            break;

        case ADDITIVE:
            for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
            {
                hkQsTransform comp;
                comp.setMul(srcL[i], srcR[i]);
                dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, alpha);
                dstPtr->m_rotation.setSlerp(srcLPtr->m_rotation, comp.m_rotation, alpha);
                dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, comp.m_scale, alpha);
            }
            break;

        case SUBTRACTIVE:
            for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
            {
                hkQsTransform comp;
                comp.setMulMulInverse(srcL[i], srcR[i]);
                dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, alpha);
                dstPtr->m_rotation.setSlerp(srcLPtr->m_rotation, comp.m_rotation, alpha);
                dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, comp.m_scale, alpha);
            }
            break;
        }
    }
    else
    {
        // LERP
        switch (blendMode)
        {
        case NORMAL:
            {
                for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
                {
                    dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, srcRPtr->m_translation, alpha);
                    hkaIndividualBlenderUtilities::qlerp(dstPtr->m_rotation, srcLPtr->m_rotation, srcRPtr->m_rotation, alpha.getReal());
                    dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, srcRPtr->m_scale, alpha);
                }
            }
            break;

        case ADDITIVE:
            {
                for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
                {
                    hkQsTransform comp;
                    comp.setMul(*srcLPtr, *srcRPtr);

                    dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, alpha);
                    hkaIndividualBlenderUtilities::qlerp(dstPtr->m_rotation, srcLPtr->m_rotation, comp.m_rotation, alpha.getReal());
                    dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, comp.m_scale, alpha);
                }
            }
            break;

        case SUBTRACTIVE:
            {
                for (int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++)
                {
                    hkQsTransform comp;
                    comp.setMulMulInverse(*srcLPtr, *srcRPtr);

                    dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, alpha);
                    hkaIndividualBlenderUtilities::qlerp(dstPtr->m_rotation, srcLPtr->m_rotation, comp.m_rotation, alpha.getReal());
                    dstPtr->m_scale.setInterpolate(srcLPtr->m_scale, comp.m_scale, alpha);
                }
            }
            break;
        }
    }
}
}   // namespace ns_hkaBlender_blend_hkQsTransformf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14201b9a0  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:273
namespace ns_hkaBlender_blend_float_2 {
// src: Havok 2014.1.0 r1 hkaBlender.h:14-22, hkaIndividualBlenderUtils.inl:114-210, hkaIndividualBlender.inl:272-316; PDB 1.10.155 0x14201b9a0

namespace hkaIndividualBlenderUtilities
{
	// src: Havok 2014.1.0 r1 hkaIndividualBlenderUtils.inl:114-164 (HK_FORCE_INLINE)
	static __forceinline void computeBlendFactorAndWeights1(
		hkReal& alphaOut, hkReal& weightOut,
		const hkReal alpha,
		const hkReal weightL, const hkReal weightR )
	{
		const hkSimdFloat32 alphaS = hkSimdFloat32::fromFloat(alpha);
		const hkSimdFloat32 weightLS = hkSimdFloat32::fromFloat(weightL);
		const hkSimdFloat32 weightRS = hkSimdFloat32::fromFloat(weightR);

		const hkVector4fComparison wR_gt0 = weightRS.greaterZero();

		hkSimdFloat32 alphaOutS1, weightOutS1;
		{
			const hkVector4fComparison L_gt_R = weightLS.greater(weightRS);
			hkSimdFloat32 alphaTmp;
			alphaTmp.setSelect(
				L_gt_R,
				alphaS * ( weightRS / weightLS ),
				hkSimdFloat32::getConstant<HK_QUADREAL_1>() - ( hkSimdFloat32::getConstant<HK_QUADREAL_1>() - alphaS ) * ( weightLS / weightRS ) );
			hkSimdFloat32 weightTmp = ( hkSimdFloat32::getConstant<HK_QUADREAL_1>() - alphaTmp ) * weightLS + alphaTmp * weightRS;

			alphaOutS1.setSelect(wR_gt0, alphaTmp, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
			weightOutS1.setSelect(wR_gt0, weightTmp, weightLS);
		}

		hkSimdFloat32 alphaOutS2, weightOutS2;
		{
			weightOutS2.setSelect(wR_gt0, weightRS, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
			alphaOutS2.setSelect(wR_gt0, hkSimdFloat32::getConstant<HK_QUADREAL_1>(), alphaS);
		}

		hkSimdFloat32 alphaOutS, weightOutS;
		{
			const hkVector4fComparison wL_gt0 = weightLS.greaterZero();
			alphaOutS.setSelect(wL_gt0, alphaOutS1, alphaOutS2);
			weightOutS.setSelect(wL_gt0, weightOutS1, weightOutS2);
		}

		alphaOutS.store<1>(&alphaOut);
		weightOutS.store<1>(&weightOut);
	}

	// src: Havok 2014.1.0 r1 hkaIndividualBlenderUtils.inl:201-210 (HK_FORCE_INLINE)
	static __forceinline void computeBlendFactorAndWeightsAdditive1(
		hkReal& alphaOut, hkReal& weightOut,
		hkReal alpha, hkReal weightL, hkReal weightR )
	{
		alphaOut = alpha * weightR;
		weightOut = weightL;
	}
}

namespace hkaBlender
{
	// src: Havok 2014.1.0 r1 hkaBlender.h:17-22
	enum BLEND_MODE
	{
		NORMAL = 0,
		ADDITIVE = 1,
		SUBTRACTIVE = -1
	};

	// src: Havok 2014.1.0 r1 hkaIndividualBlender.inl:272-316; PDB 1.10.155 hkaBlender::blend
	void blend(
		hkReal* __restrict dst,
		hkReal* __restrict weightsOut,
		const hkReal* __restrict srcL,
		const hkReal* __restrict weightsL,
		const hkReal* __restrict srcR,
		const hkReal* __restrict weightsR,
		const hkSimdFloat32& alphaIn,
		int n,
		BLEND_MODE blendMode )
	{
		hkReal alpha;

		switch ( blendMode )
		{
		case NORMAL:
			for ( int i = 0; i < n; i++ )
			{
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1( alpha, weightsOut[ i ], alphaIn.getReal(), weightsL[ i ], weightsR[ i ] );
				hkSimdFloat32 srcLi; srcLi.load<1>(&srcL[i]);
				hkSimdFloat32 srcRi; srcRi.load<1>(&srcR[i]);
				hkSimdFloat32 a; a.setFromFloat(alpha);
				hkSimdFloat32 dsti; dsti.setInterpolate(srcLi, srcRi, a);
				dsti.store<1>(&dst[ i ]);
			}
			break;

		case ADDITIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, weightsOut[ i ], alphaIn.getReal(), weightsL[ i ], weightsR[ i ] );
				hkSimdFloat32 srcLi; srcLi.load<1>(&srcL[i]);
				hkSimdFloat32 srcRi; srcRi.load<1>(&srcR[i]);
				hkSimdFloat32 a; a.setFromFloat(alpha);
				hkSimdFloat32 dsti = srcLi + srcRi * a;
				dsti.store<1>(&dst[ i ]);
			}
			break;

		case SUBTRACTIVE:
			for ( int i = 0; i < n; i++ )
			{
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, weightsOut[ i ], alphaIn.getReal(), weightsL[ i ], weightsR[ i ] );
				hkSimdFloat32 srcLi; srcLi.load<1>(&srcL[i]);
				hkSimdFloat32 srcRi; srcRi.load<1>(&srcR[i]);
				hkSimdFloat32 a; a.setFromFloat(alpha);
				hkSimdFloat32 dsti = srcLi - srcRi * a;
				dsti.store<1>(&dst[ i ]);
			}
			break;
		}
	}
}
}   // namespace ns_hkaBlender_blend_float_2

// @f4 0x14201bd90  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:320
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaBlender_blend_hkVector4f_float {
// src: Havok 2014.1.0 r1 SDK:
//   Source/Animation/Animation/Playback/Utilities/hkaBlender.h (lines 17-22, 72)
//   Source/Animation/Animation/Playback/Utilities/hkaIndividualBlenderUtils.inl (lines 114-164, 201-210)
//   Source/Animation/Animation/Playback/Utilities/hkaIndividualBlender.inl (lines 319-354)
//   Source/Common/Base/Math/Header/hkMathHeaderConstantDefinitions.h (lines 15-16)

#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

namespace hkaBlender
{
	enum BLEND_MODE
	{
		NORMAL = 0,
		ADDITIVE = 1,
		SUBTRACTIVE = -1
	};

	void __cdecl blend( hkVector4* __restrict dstOut, hkReal* __restrict weightsOut, const hkVector4* __restrict srcL, const hkReal* __restrict weightL, const hkVector4* __restrict srcR, const hkReal* __restrict weightR, const hkSimdReal& alpha, int n, BLEND_MODE blendMode );
}

namespace hkaIndividualBlenderUtilities
{
	// HK_FORCE_INLINE in hkaIndividualBlenderUtils.inl:114
	__forceinline void __cdecl computeBlendFactorAndWeights1(
		hkReal& alphaOut, hkReal& weightOut,
		const hkReal alpha,
		const hkReal weightL, const hkReal weightR )
	{
		const hkSimdReal alphaS = hkSimdReal::fromFloat(alpha);
		const hkSimdReal weightLS = hkSimdReal::fromFloat(weightL);
		const hkSimdReal weightRS = hkSimdReal::fromFloat(weightR);

		const hkVector4Comparison wR_gt0 = weightRS.greaterZero();

		hkSimdReal alphaOutS1, weightOutS1;
		{
			const hkVector4Comparison L_gt_R = weightLS.greater(weightRS);
			hkSimdReal alphaTmp;
			alphaTmp.setSelect(
				L_gt_R,
				alphaS * ( weightRS / weightLS ),
				hkSimdReal::getConstant<HK_QUADREAL_1>() - ( hkSimdReal::getConstant<HK_QUADREAL_1>() - alphaS ) * ( weightLS / weightRS ) );
			hkSimdReal weightTmp = ( hkSimdReal::getConstant<HK_QUADREAL_1>() - alphaTmp ) * weightLS + alphaTmp * weightRS;

			alphaOutS1.setSelect(wR_gt0, alphaTmp, hkSimdReal::getConstant<HK_QUADREAL_0>());
			weightOutS1.setSelect(wR_gt0, weightTmp, weightLS);
		}

		hkSimdReal alphaOutS2, weightOutS2;
		{
			weightOutS2.setSelect(wR_gt0, weightRS, hkSimdReal::getConstant<HK_QUADREAL_0>());
			alphaOutS2.setSelect(wR_gt0, hkSimdReal::getConstant<HK_QUADREAL_1>(), alphaS);
		}

		hkSimdReal alphaOutS, weightOutS;
		{
			const hkVector4Comparison wL_gt0 = weightLS.greaterZero();
			alphaOutS.setSelect(wL_gt0, alphaOutS1, alphaOutS2);
			weightOutS.setSelect(wL_gt0, weightOutS1, weightOutS2);
		}

		alphaOutS.store<1>(&alphaOut);
		weightOutS.store<1>(&weightOut);
	}

	// HK_FORCE_INLINE in hkaIndividualBlenderUtils.inl:201
	__forceinline void __cdecl computeBlendFactorAndWeightsAdditive1(
		hkReal& alphaOut, hkReal& weightOut,
		hkReal alpha, hkReal weightL, hkReal weightR )
	{
		alphaOut = alpha * weightR;
		weightOut = weightL;
	}
}

void hkaBlender::blend(
	hkVector4* __restrict dst,
	hkReal* weightsOut,
	const hkVector4* __restrict srcL,
	const hkReal* weightsL,
	const hkVector4* __restrict srcR,
	const hkReal* weightsR,
	const hkSimdReal& alphaIn,
	int n,
	BLEND_MODE blendMode )
{
	hkReal alpha;

	switch ( blendMode )
	{
	case NORMAL:
		for ( int i = 0; i < n; i++ )
		{
			hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1( alpha, weightsOut[ i ], alphaIn.getReal(), weightsL[ i ], weightsR[ i ] );
			hkSimdReal a; a.setFromFloat(alpha);
			dst[ i ].setInterpolate( srcL[ i ], srcR[ i ], a );
		}
		break;

	case ADDITIVE:
		for ( int i = 0; i < n; i++ )
		{
			hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, weightsOut[ i ], alphaIn.getReal(), weightsL[ i ], weightsR[ i ] );
			hkSimdReal a; a.setFromFloat(alpha);
			dst[ i ].setAddMul( srcL[ i ], srcR[ i ], a );
		}
		break;

	case SUBTRACTIVE:
		for ( int i = 0; i < n; i++ )
		{
			hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, weightsOut[ i ], alphaIn.getReal(), weightsL[ i ], weightsR[ i ] );
			hkSimdReal a; a.setFromFloat(alpha);
			dst[ i ].setSubMul( srcL[ i ], srcR[ i ], a );
		}
		break;
	}
}
}   // namespace ns_hkaBlender_blend_hkVector4f_float
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14201c0c0  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:358
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaBlender_blend_hkQuaternionf_float_ROTATION_MODE {
// Note: __forceinline on computeBlendFactorAndWeights1, computeBlendFactorAndWeightsAdditive1 and qlerp is the Havok SDK's own HK_FORCE_INLINE: hkaIndividualBlenderUtils.inl:51/56/61 (declarations) and :114/:201/:212 (definitions), Havok 2014.1.0 r1; HK_FORCE_INLINE is __forceinline on MSVC (Common/Base/Types/hkBaseDefs.h:464).
// src: PC_PDB_2019 0x14201c0c0
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Animation/Animation/Playback/Utilities/hkaIndividualBlender.inl:357
// hkaBlender::blend for weighted quaternions. x64 has 16 SIMD registers, so hkaBlender.h picks the individual (not batch)
// blender. The helpers are from hkaIndividualBlenderUtils.inl (SIMD branch of computeBlendFactorAndWeights1).
// Types from the shared hkPlanarPrelude.h.
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkaBlender
{
    enum BLEND_MODE
    {
        NORMAL = 0,
        ADDITIVE = 1,
        SUBTRACTIVE = -1
    };

    enum ROTATION_MODE
    {
        LERP = 0,
        SLERP = 1
    };

    void blend(hkQuaternion* __restrict dst, hkReal* __restrict weightsOut, const hkQuaternion* __restrict srcL,
               const hkReal* __restrict weightsL, const hkQuaternion* __restrict srcR, const hkReal* __restrict weightsR,
               const hkSimdReal& alphaIn, int n,
               BLEND_MODE blendMode, ROTATION_MODE rotationMode);
}

namespace hkaIndividualBlenderUtilities
{
    // Computes new blend amount alphaOut from the given alpha and weights
    __forceinline void computeBlendFactorAndWeights1(hkReal& alphaOut, hkReal& weightOut, const hkReal alpha,
                                                     const hkReal weightL, const hkReal weightR)
    {
        const hkSimdReal alphaS = hkSimdReal::fromFloat(alpha);
        const hkSimdReal weightLS = hkSimdReal::fromFloat(weightL);
        const hkSimdReal weightRS = hkSimdReal::fromFloat(weightR);

        const hkVector4Comparison wR_gt0 = weightRS.greaterZero();

        hkSimdReal alphaOutS1, weightOutS1;
        {
            // first col
            const hkVector4Comparison L_gt_R = weightLS.greater(weightRS);
            hkSimdReal alphaTmp; alphaTmp.setSelect(L_gt_R, alphaS * (weightRS / weightLS), hkSimdReal::getConstant<HK_QUADREAL_1>() - (hkSimdReal::getConstant<HK_QUADREAL_1>() - alphaS) * (weightLS / weightRS));
            hkSimdReal weightTmp = (hkSimdReal::getConstant<HK_QUADREAL_1>() - alphaTmp) * weightLS + alphaTmp * weightRS;

            alphaOutS1.setSelect(wR_gt0, alphaTmp, hkSimdReal::getConstant<HK_QUADREAL_0>());
            weightOutS1.setSelect(wR_gt0, weightTmp, weightLS);
        }

        hkSimdReal alphaOutS2, weightOutS2;
        {
            // second col
            weightOutS2.setSelect(wR_gt0, weightRS, hkSimdReal::getConstant<HK_QUADREAL_0>());
            alphaOutS2.setSelect(wR_gt0, hkSimdReal::getConstant<HK_QUADREAL_1>(), alphaS);
        }

        hkSimdReal alphaOutS, weightOutS;
        {
            const hkVector4Comparison wL_gt0 = weightLS.greaterZero();
            alphaOutS.setSelect(wL_gt0, alphaOutS1, alphaOutS2);
            weightOutS.setSelect(wL_gt0, weightOutS1, weightOutS2);
        }

        alphaOutS.store<1>(&alphaOut);
        weightOutS.store<1>(&weightOut);
    }

    // Output alpha is input alpha * right weight, output weight is the left weight
    __forceinline void computeBlendFactorAndWeightsAdditive1(hkReal& alphaOut, hkReal& weightOut, hkReal alpha,
                                                             hkReal weightL, hkReal weightR)
    {
        alphaOut = alpha * weightR;
        weightOut = weightL;
    }

    // Linearly interpolates two quaternions, keeping polarity into account
    __forceinline void qlerp(hkQuaternion& dst, const hkQuaternion& srcL, const hkQuaternion& srcR, hkReal alphaR)
    {
        const hkSimdReal dot = srcL.m_vec.dot<4>(srcR.m_vec);
        const hkSimdReal alpha = hkSimdReal::fromFloat(alphaR);
        hkSimdReal beta; beta.setFlipSign(hkSimdReal::getConstant<HK_QUADREAL_1>() - alpha, dot.lessZero());
        hkQuaternion tmp;
        tmp.m_vec.setMul(alpha, srcR.m_vec);
        tmp.m_vec.addMul(beta, srcL.m_vec);
        dst = tmp;
    }
}

// Interpolates n hkQuaternion pairs with n weight pairs and a single alpha
void hkaBlender::blend(hkQuaternion* __restrict dst, hkReal* weightsOut, const hkQuaternion* __restrict srcL, const hkReal* weightsL,
                       const hkQuaternion* __restrict srcR, const hkReal* weightsR, const hkSimdReal& alphaIn, int n,
                       BLEND_MODE blendMode, ROTATION_MODE rotationMode)
{
    hkReal alpha;

    if (rotationMode == SLERP)
    {
        // SLERP
        switch (blendMode)
        {
        case NORMAL:
            for (int i = 0; i < n; i++)
            {
                hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1(alpha, weightsOut[i], alphaIn.getReal(), weightsL[i], weightsR[i]);
                hkSimdReal a; a.setFromFloat(alpha);
                dst[i].setSlerp(srcL[i], srcR[i], a);
            }
            break;

        case ADDITIVE:
            for (int i = 0; i < n; i++)
            {
                hkQuaternion comp;
                comp.setMul(srcL[i], srcR[i]);
                hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1(alpha, weightsOut[i], alphaIn.getReal(), weightsL[i], weightsR[i]);
                hkSimdReal a; a.setFromFloat(alpha);
                dst[i].setSlerp(srcL[i], comp, a);
            }
            break;

        case SUBTRACTIVE:
            for (int i = 0; i < n; i++)
            {
                hkQuaternion comp;
                comp.setMulInverse(srcL[i], srcR[i]);
                hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1(alpha, weightsOut[i], alphaIn.getReal(), weightsL[i], weightsR[i]);
                hkSimdReal a; a.setFromFloat(alpha);
                dst[i].setSlerp(srcL[i], comp, a);
            }
            break;
        }
    }
    else
    {
        // LERP
        switch (blendMode)
        {
        case NORMAL:
            for (int i = 0; i < n; i++)
            {
                hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1(alpha, weightsOut[i], alphaIn.getReal(), weightsL[i], weightsR[i]);
                hkaIndividualBlenderUtilities::qlerp(dst[i], srcL[i], srcR[i], alpha);
            }
            break;

        case ADDITIVE:
            for (int i = 0; i < n; i++)
            {
                hkQuaternion comp;
                comp.setMul(srcL[i], srcR[i]);
                hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1(alpha, weightsOut[i], alphaIn.getReal(), weightsL[i], weightsR[i]);
                hkaIndividualBlenderUtilities::qlerp(dst[i], srcL[i], comp, alpha);
            }
            break;

        case SUBTRACTIVE:
            for (int i = 0; i < n; i++)
            {
                hkQuaternion comp;
                hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1(alpha, weightsOut[i], alphaIn.getReal(), weightsL[i], weightsR[i]);
                comp.setMulInverse(srcL[i], srcR[i]);
                hkaIndividualBlenderUtilities::qlerp(dst[i], srcL[i], comp, alpha);
            }
            break;
        }
    }
}
}   // namespace ns_hkaBlender_blend_hkQuaternionf_float_ROTATION_MODE
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14201c8f0  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:439
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSimdReal_0")
#pragma push_macro("hkSimdReal_1")
#define HK_DISABLE_MATH_CONSTRUCTORS

// hkMathHeaderConstantDefinitions.h (Havok 2014.1)
#define hkSimdReal_0 (hkSimdReal::getConstant<HK_QUADREAL_0>())
#define hkSimdReal_1 (hkSimdReal::getConstant<HK_QUADREAL_1>())

// hkaAnimationBinding.h (Havok 2014.1 Animation)
namespace hkaAnimationBinding
{
	enum BlendHint
	{
		NORMAL = 0,
		ADDITIVE_DEPRECATED = 1,
		ADDITIVE = 2,
	};
}

// hkaAdditiveAnimationUtility.h / .inl (Havok 2014.1 Animation)
class hkaAdditiveAnimationUtility
{
	public:
		template<hkaAnimationBinding::BlendHint>
		static void applyAdditiveTransform( const hkQsTransform& poseTransform, const hkQsTransform& additiveTransform, hkQsTransform& resultOut );
};

template <hkaAnimationBinding::BlendHint B>
void __forceinline hkaAdditiveAnimationUtility::applyAdditiveTransform( const hkQsTransform& poseTransform, const hkQsTransform& additiveTransform, hkQsTransform& resultOut )
{
	switch (B)
	{
	case hkaAnimationBinding::ADDITIVE:
		{
			resultOut.setMul( poseTransform, additiveTransform );
			break;
		}
	case hkaAnimationBinding::ADDITIVE_DEPRECATED:
		{
			resultOut.setMul( additiveTransform, poseTransform );
			break;
		}
	default:
		{
		}
	}
}

// hkaBlender.h (Havok 2014.1 Animation)
namespace hkaBlender
{
	enum BLEND_MODE
	{
		NORMAL = 0,
		ADDITIVE = 1,
		SUBTRACTIVE = -1
	};

	enum ROTATION_MODE
	{
		LERP = 0,
		SLERP = 1
	};

	void blend( hkQsTransform* __restrict dstOut, hkReal* __restrict weightsOut, const hkQsTransform* __restrict srcL, const hkReal* __restrict weightL, const hkQsTransform* __restrict srcR, const hkReal* __restrict weightR, const hkSimdReal& alpha, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode );
}

// hkaIndividualBlenderUtils.inl (Havok 2014.1 Animation)
namespace hkaIndividualBlenderUtilities
{
	__forceinline void computeBlendFactorAndWeights1(
		hkReal& alphaOut, hkReal& weightOut,
		const hkReal alpha,
		const hkReal weightL, const hkReal weightR )
	{
		const hkSimdReal alphaS = hkSimdReal::fromFloat(alpha);
		const hkSimdReal weightLS = hkSimdReal::fromFloat(weightL);
		const hkSimdReal weightRS = hkSimdReal::fromFloat(weightR);

		const hkVector4Comparison wR_gt0 = weightRS.greaterZero();

		hkSimdReal alphaOutS1, weightOutS1;
		{
			// first col
			const hkVector4Comparison L_gt_R = weightLS.greater(weightRS);
			hkSimdReal alphaTmp; alphaTmp.setSelect(L_gt_R, alphaS * ( weightRS / weightLS ), hkSimdReal_1 - ( hkSimdReal_1 - alphaS ) * ( weightLS / weightRS ));
			hkSimdReal weightTmp = ( hkSimdReal_1 - alphaTmp ) * weightLS + alphaTmp * weightRS;

			alphaOutS1.setSelect(wR_gt0, alphaTmp, hkSimdReal_0);
			weightOutS1.setSelect(wR_gt0, weightTmp, weightLS);
		}

		hkSimdReal alphaOutS2, weightOutS2;
		{
			// second col
			weightOutS2.setSelect(wR_gt0, weightRS, hkSimdReal_0);
			alphaOutS2.setSelect(wR_gt0, hkSimdReal_1, alphaS);
		}

		hkSimdReal alphaOutS, weightOutS;
		{
			const hkVector4Comparison wL_gt0 = weightLS.greaterZero();
			alphaOutS.setSelect(wL_gt0, alphaOutS1, alphaOutS2);
			weightOutS.setSelect(wL_gt0, weightOutS1, weightOutS2);
		}

		alphaOutS.store<1>(&alphaOut);
		weightOutS.store<1>(&weightOut);
	}

	__forceinline void computeBlendFactorAndWeightsAdditive1(
		hkReal& alphaOut, hkReal& weightOut,
		hkReal alpha, hkReal weightL, hkReal weightR )
	{
		// Output alpha is input alpha * right weights
		alphaOut = alpha * weightR;

		// Output weights are the same as the left weights
		weightOut = weightL;
	}

	__forceinline void qlerp( hkQuaternion& dst, const hkQuaternion& srcL, const hkQuaternion& srcR, hkReal alphaR )
	{
		const hkSimdReal dot = srcL.m_vec.dot<4>( srcR.m_vec );
		const hkSimdReal alpha = hkSimdReal::fromFloat(alphaR);
		hkSimdReal beta; beta.setFlipSign(hkSimdReal_1 - alpha, dot.lessZero());
		hkQuaternion tmp;
		tmp.m_vec.setMul( alpha, srcR.m_vec );
		tmp.m_vec.addMul( beta, srcL.m_vec );
		dst = tmp;
	}
}

// hkaIndividualBlender.inl (Havok 2014.1 Animation)
// src: PC_PDB_2019 0x14201c8f0
void hkaBlender::blend( hkQsTransform* __restrict dst, hkReal* weightsOut,const hkQsTransform* __restrict srcL, const hkReal* weightsL, const hkQsTransform* __restrict srcR, const hkReal* weightsR, const hkSimdReal& alphaIn, int n, BLEND_MODE blendMode, ROTATION_MODE rotationMode )
{
	hkReal alpha;
	hkQsTransform const* __restrict srcLPtr = srcL;
	hkQsTransform const* __restrict srcRPtr = srcR;
	hkQsTransform* __restrict dstPtr = dst;
	hkReal const* weightsLPtr = weightsL;
	hkReal const* weightsRPtr = weightsR;
	hkReal* weightsOutPtr = weightsOut;

	if ( rotationMode == SLERP )
	{
		// SLERP
		switch ( blendMode )
		{
		case NORMAL:
			for( int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++, weightsLPtr++, weightsRPtr++, weightsOutPtr++ )
			{
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1( alpha, *weightsOutPtr, alphaIn.getReal(), *weightsLPtr, *weightsRPtr );
				hkSimdReal a; a.setFromFloat(alpha);
				dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, srcRPtr->m_translation, a);
				dstPtr->m_rotation.setSlerp( srcLPtr->m_rotation, srcRPtr->m_rotation, a );
				dstPtr->m_scale.setInterpolate( srcLPtr->m_scale, srcRPtr->m_scale, a );
			}
			break;

		case ADDITIVE:
			for( int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++, weightsLPtr++, weightsRPtr++, weightsOutPtr++ )
			{
				hkQsTransform comp;
				hkaAdditiveAnimationUtility::applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( *srcLPtr, *srcRPtr, comp );
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, *weightsOutPtr, alphaIn.getReal(), *weightsLPtr, *weightsRPtr );
				hkSimdReal a; a.setFromFloat(alpha);
				dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, a);
				dstPtr->m_rotation.setSlerp( srcLPtr->m_rotation, comp.m_rotation, a );
				dstPtr->m_scale.setInterpolate( srcLPtr->m_scale, comp.m_scale, a );
			}
			break;

		case SUBTRACTIVE:
			for( int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++, weightsLPtr++, weightsRPtr++, weightsOutPtr++ )
			{
				hkQsTransform comp;
				comp.setMulMulInverse( *srcLPtr, *srcRPtr );
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, *weightsOutPtr, alphaIn.getReal(), *weightsLPtr, *weightsRPtr );
				hkSimdReal a; a.setFromFloat(alpha);
				dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, a);
				dstPtr->m_rotation.setSlerp( srcLPtr->m_rotation, comp.m_rotation, a );
				dstPtr->m_scale.setInterpolate( srcLPtr->m_scale, comp.m_scale, a );
			}
			break;
		}
	}
	else
	{
		// LERP
		switch ( blendMode )
		{
		case NORMAL:
			for( int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++, weightsLPtr++, weightsRPtr++, weightsOutPtr++ )
			{
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1( alpha, *weightsOutPtr, alphaIn.getReal(), *weightsLPtr, *weightsRPtr );
				hkSimdReal a; a.setFromFloat(alpha);
				dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, srcRPtr->m_translation, a);
				hkaIndividualBlenderUtilities::qlerp( dstPtr->m_rotation, srcLPtr->m_rotation, srcRPtr->m_rotation, alpha );
				dstPtr->m_scale.setInterpolate( srcLPtr->m_scale, srcRPtr->m_scale, a );
			}
			break;

		case ADDITIVE:
			for( int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++, weightsLPtr++, weightsRPtr++, weightsOutPtr++ )
			{
				hkQsTransform comp;
				hkaAdditiveAnimationUtility::applyAdditiveTransform<hkaAnimationBinding::ADDITIVE>( *srcLPtr, *srcRPtr, comp );
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, *weightsOutPtr, alphaIn.getReal(), *weightsLPtr, *weightsRPtr );
				hkSimdReal a; a.setFromFloat(alpha);
				dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, a);
				hkaIndividualBlenderUtilities::qlerp( dstPtr->m_rotation, srcLPtr->m_rotation, comp.m_rotation, alpha );
				dstPtr->m_scale.setInterpolate( srcLPtr->m_scale, comp.m_scale, a );
			}
			break;

		case SUBTRACTIVE:
			for( int i = 0; i < n; i++, srcLPtr++, srcRPtr++, dstPtr++, weightsLPtr++, weightsRPtr++, weightsOutPtr++ )
			{
				hkQsTransform comp;
				comp.setMulMulInverse( *srcLPtr, *srcRPtr );
				hkaIndividualBlenderUtilities::computeBlendFactorAndWeightsAdditive1( alpha, *weightsOutPtr, alphaIn.getReal(), *weightsLPtr, *weightsRPtr );
				hkSimdReal a; a.setFromFloat(alpha);
				dstPtr->m_translation.setInterpolate(srcLPtr->m_translation, comp.m_translation, a);
				hkaIndividualBlenderUtilities::qlerp( dstPtr->m_rotation, srcLPtr->m_rotation, comp.m_rotation, alpha );
				dstPtr->m_scale.setInterpolate( srcLPtr->m_scale, comp.m_scale, a );
			}
			break;
		}
	}
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSimdReal_0")
#pragma pop_macro("hkSimdReal_1")

// @f4 0x14201d5b0  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:541
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaBlender_mul_float {
// src: PC_PDB_2019 0x14201d5b0
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

namespace hkaBlender {

// src: PC_PDB_2019 0x14201d5b0
void mul(hkFloat32* __restrict dst, const hkFloat32* __restrict srcL, const hkFloat32* __restrict srcR, int n) {
    for (int i = 0; i < n; ++i) {
        dst[i] = srcL[i] * srcR[i];
    }
}

} // namespace hkaBlender
}   // namespace ns_hkaBlender_mul_float
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201d770  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:557
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaBlender_mul_hkQuaternionf {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkaBlender
{
// src: PC_PDB_2019 0x14201d770
void mul(hkQuaternionf* __restrict dst, const hkQuaternionf* __restrict srcL, const hkQuaternionf* __restrict srcR, int n)
{
    for (int index = 0; index < n; ++index)
    {
        dst[index].setMul(srcL[index], srcR[index]);
    }
}
}
}   // namespace ns_hkaBlender_mul_hkQuaternionf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14201d820  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:565
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaBlender_mul_hkQsTransformf {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace hkaBlender {
void mul(hkQsTransformf *__restrict dst, const hkQsTransformf *__restrict srcL, const hkQsTransformf *__restrict srcR, int n);
}

// src: PC_PDB_2019 0x14201d820
void hkaBlender::mul(hkQsTransformf *__restrict dst, const hkQsTransformf *__restrict srcL, const hkQsTransformf *__restrict srcR, int n) {
    for (int i = 0; i < n; ++i)
        dst[i].setMul(srcL[i], srcR[i]);
}
}   // namespace ns_hkaBlender_mul_hkQsTransformf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201d9f0  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:573
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaBlender_mulInv {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace hkaBlender {
void mulInv(hkQsTransformf *__restrict dst, const hkQsTransformf *__restrict srcL, const hkQsTransformf *__restrict srcR, int n);
}

// src: PC_PDB_2019 0x14201d9f0
void hkaBlender::mulInv(hkQsTransformf *__restrict dst, const hkQsTransformf *__restrict srcL, const hkQsTransformf *__restrict srcR, int n) {
    for (int i = 0; i < n; ++i)
        dst[i].setMulMulInverse(srcL[i], srcR[i]);
}
}   // namespace ns_hkaBlender_mulInv
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201dcd0  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:607
namespace ns_hkaBlender_rotate {
// src: PC_PDB_2019 0x14201dcd0
// hkaBlender::rotate(hkVector4f* dst, hkQuaternionf const* srcL, hkVector4f const* srcR, int n)
extern const hkQuadFloat32 g_vectorfConstants_18_m128_f32_0;

namespace hkaBlender {
void rotate(hkVector4f* __restrict dst, hkQuaternionf const* __restrict srcL, hkVector4f const* __restrict srcR, int n)
{
    for (int i = 0; i < n; ++i) {
        const hkQuaternionf& q = srcL[i];
        const hkVector4f& dir = srcR[i];
        const hkVector4f& imag = q.getImag();
        hkSimdFloat32 qreal = q.m_vec.getComponent<3>();
        hkSimdFloat32 q2minus1 = qreal * qreal - hkSimdFloat32::convert(g_vectorfConstants_18_m128_f32_0);
        hkVector4f ret; ret.setMul(dir, q2minus1);
        hkSimdFloat32 imagDotDir = imag.dot<3>(dir);
        ret.addMul(imag, imagDotDir);
        hkVector4f cross; cross.setCross(imag, dir);
        ret.addMul(cross, qreal);

        dst[i].setAdd(ret, ret);
    }
}
}
}   // namespace ns_hkaBlender_rotate

// @f4 0x14201dd90  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:615
namespace ns_hkaBlender_rotateInv {
// src: PC_PDB_2019 0x14201dd90

extern const __m128 g_vectorfConstants_18_m128_f32_0;

static __forceinline void rotateInvOne(hkVector4f& dst, const hkQuaternionf& quat, const hkVector4f& direction)
{
    hkSimdFloat32 qreal = quat.m_vec.getComponent<3>();
    hkSimdFloat32 half;
    half.m_real = g_vectorfConstants_18_m128_f32_0;
    hkSimdFloat32 q2minus1 = qreal * qreal - half;

    hkVector4f ret;
    ret.setMul(direction, q2minus1);
    hkSimdFloat32 imagDotDir = quat.getImag().dot<3>(direction);
    ret.addMul(quat.getImag(), imagDotDir);

    hkVector4f imagCrossDir;
    imagCrossDir.setCross(direction, quat.getImag());
    ret.addMul(imagCrossDir, qreal);

    dst.setAdd(ret, ret);
}

namespace hkaBlender {
void rotateInv(hkVector4f* __restrict dst, const hkQuaternionf* __restrict srcL, const hkVector4f* __restrict srcR, int n)
{
    for (int i = 0; i < n; ++i)
    {
        rotateInvOne(dst[i], srcL[i], srcR[i]);
    }
}
}
}   // namespace ns_hkaBlender_rotateInv

// @f4 0x14201de50  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:623
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaBlender_transform {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace hkaBlender {
void transform(hkVector4f *__restrict dst, const hkQsTransformf *__restrict srcL, const hkVector4f *__restrict srcR, int n);
}

// src: PC_PDB_2019 0x14201de50
void hkaBlender::transform(hkVector4f *__restrict dst, const hkQsTransformf *__restrict srcL, const hkVector4f *__restrict srcR, int n) {
    for (int i = 0; i < n; ++i)
        dst[i]._setTransformedPos(srcL[i], srcR[i]);
}
}   // namespace ns_hkaBlender_transform
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201df10  Havok/animation/animation/playback/utilities/hkaindividualblender.inl:631
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaBlender_transformInv {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace hkaBlender {
void transformInv(hkVector4f *__restrict dst, const hkQsTransformf *__restrict srcL, const hkVector4f *__restrict srcR, int n);
}

// src: PC_PDB_2019 0x14201df10
void hkaBlender::transformInv(hkVector4f *__restrict dst, const hkQsTransformf *__restrict srcL, const hkVector4f *__restrict srcR, int n) {
    for (int i = 0; i < n; ++i)
        dst[i]._setTransformedInversePos(srcL[i], srcR[i]);
}
}   // namespace ns_hkaBlender_transformInv
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201e420  Havok/animation/animation/playback/utilities/hkaindividualblenderutils.inl:118
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaIndividualBlenderUtilities_computeBlendFactorAndWeights1 {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hkaIndividualBlenderUtilities
{
public:
    static void computeBlendFactorAndWeights1(float& alphaOut, float& weightOut, float alpha, float weightL, float weightR);
};

// src: PC_PDB_2019 0x14201e420
void hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1(float& alphaOut, float& weightOut, float alpha, float weightL, float weightR)
{
    hkSimdFloat32 blend; blend.setFromFloat(alpha);
    hkSimdFloat32 left; left.setFromFloat(weightL);
    hkSimdFloat32 right; right.setFromFloat(weightR);

    const hkVector4fComparison rightPositive = right.greaterZero();
    const hkVector4fComparison leftPositive = left.greaterZero();
    const hkVector4fComparison rightLess = right.less(left);

    // Blend factor when the right weight dominates.
    hkSimdFloat32 leftOverRight; leftOverRight.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(left, right);
    hkSimdFloat32 factorRight; factorRight.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - blend) * leftOverRight);
    // Blend factor when the left weight dominates.
    hkSimdFloat32 rightOverLeft; rightOverLeft.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(right, left);
    hkSimdFloat32 factorLeft; factorLeft.setMul(rightOverLeft, blend);

    hkSimdFloat32 factor; factor.setSelect(rightLess, factorLeft, factorRight);

    hkSimdFloat32 weight; weight.setAdd((hkSimdFloat32::getConstant<HK_QUADREAL_1>() - factor) * left, factor * right);

    hkSimdFloat32 alphaBoth; alphaBoth.setSelect(rightPositive, factor, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 alphaRightOnly; alphaRightOnly.setSelect(rightPositive, hkSimdFloat32::getConstant<HK_QUADREAL_1>(), blend);
    hkSimdFloat32 weightBoth; weightBoth.setSelect(rightPositive, weight, left);
    hkSimdFloat32 weightRightOnly; weightRightOnly.setSelect(rightPositive, right, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkSimdFloat32 resultAlpha; resultAlpha.setSelect(leftPositive, alphaBoth, alphaRightOnly);
    hkSimdFloat32 resultWeight; resultWeight.setSelect(leftPositive, weightBoth, weightRightOnly);

    resultAlpha.store<1>(&alphaOut);
    resultWeight.store<1>(&weightOut);
}
}   // namespace ns_hkaIndividualBlenderUtilities_computeBlendFactorAndWeights1
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
