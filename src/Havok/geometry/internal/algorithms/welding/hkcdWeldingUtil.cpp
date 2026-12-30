// Functions of Havok/geometry/internal/algorithms/welding/hkcdWeldingUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "types/hkcdWeldingUtil.h"

// @f4 0x1418ff660  Havok/geometry/internal/algorithms/welding/hkcdWeldingUtil.cpp:129
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdWeldingUtil_motionWeldCvxVsCvx {
// hkcdWeldingUtil::motionWeldCvxVsCvx  // src: PC_PDB_2019 0x1418ff660
// Written after the Havok 2014.1.0 SDK (Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.h).
// Motion welding of a convex shape against a convex shape: casts the shape along the relative velocity in steps (at most
// six GJK queries), moving the cast distance by the remaining gap divided by the approach speed along the welded normal,
// and stops when the shapes are within the tolerance, the gap stops shrinking, the cast reaches its limit or the query
// fails; it then removes the part of the normal along the velocity direction and renormalises it, and reports failure
// when not even one step was taken.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 0x1418ff660 (type names and layouts); private stand-ins until include/ has these types
class hkcdVertex;

namespace hkcdGsk
{
    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    enum GetClosestPointStatus
    {
        STATUS_OK_NOT_PENTRATING = 0,
        STATUS_OK_PENETRATING = 1,
        STATUS_PD_HEURISTIC_SAMPLING,
        STATUS_PD_OUT_OF_MEMORY,
        STATUS_OK_FLAG,
        STATUS_PD_DISTANCE_TOO_BIG,
        STATUS_PENETRATING,
        STATUS_PD_UNSOLVABLE,
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct GetClosestPointInput
    {
        GetClosestPointInput()
            : m_handlePenetration(true)
            , m_terminationGrowthRate(1.4f)
        {
            m_coreCollisionTolerance = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
        }

        hkTransformf m_aTb;
        hkPadSpu<hkUint32> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct GetClosestPointOutput
    {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct Cache
    {
        unsigned char m_vertexIds[4];
        unsigned char m_dimAb;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGsk.h
    GetClosestPointStatus getClosestPoint(const void* shapeA, const hkcdVertex* vertsA, int numVertsA, const void* shapeB, const hkcdVertex* vertsB, int numVertsB, const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.h (MotionWeldConfig, getClosestPountsFunc and the
// motionWeldCvxVsCvx declarations)
struct hkcdWeldingUtil
{
    struct MotionWeldConfig
    {
        hkTransformf m_transformA;
        const hkcdVertex* m_verticesA;
        int m_numVerticesA;
        const void* m_shapeA;

        hkVector4f m_velocityDirection;
        hkVector4f m_velocityDirectionA;
        hkSimdFloat32 m_relLinearVelocity;

        hkSimdFloat32 m_maxAllowedTotalCastDistance;
        hkSimdFloat32 m_gskDistance;
        hkSimdFloat32 m_extraConvexRadius;
        hkSimdFloat32 m_allowedApproachingVelocity;

        hkTransformf m_aTb;

        const hkcdVertex* m_verticesB;
        int m_numVerticesB;
        const void* m_shapeB;
        hkSimdFloat32 m_allowedPenetration;
    };

    typedef hkcdGsk::GetClosestPointStatus (*getClosestPountsFunc)(
        const void* shapeA, const hkcdVertex* vertsA, int numVertsA,
        const void* shapeB, const hkcdVertex* vertsB, int numVertsB,
        const hkcdGsk::GetClosestPointInput& input, hkcdGsk::Cache* __restrict cache,
        hkcdGsk::GetClosestPointOutput& output);

    static hkResult motionWeldCvxVsCvx(const MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4f* weldedNormalInOut);
};

// src: PC_PDB_2019 0x1418ffd80 (function name)
// @f4-second-body 0x1418ffd80
// The shared body the game inlines here, written as its own function
__forceinline hkResult hkcdWeldingUtil_motionWeldCvxVsCvxImpl(hkcdWeldingUtil::getClosestPountsFunc gCPFunc, const hkcdWeldingUtil::MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4f* weldedNormalInOut)
{
    int iteration = 0;
    hkcdGsk::GetClosestPointInput input;
    input.m_aTb = config.m_aTb;
    hkSimdReal castDistance;
    castDistance.setZero();
    hkVector4f weldedNormal = *weldedNormalInOut;

    {
        hkSimdReal gskDistance = config.m_gskDistance - config.m_extraConvexRadius;
        while (iteration < 6)
        {
            hkcdGsk::Cache cache = gskCacheBlueprint;
            hkSimdReal projection = -config.m_velocityDirection.dot<3>(weldedNormal);
            if ((projection * config.m_relLinearVelocity).isLess(config.m_allowedApproachingVelocity))
            {
                break;
            }

            {
                hkSimdReal projectionInv;
                projectionInv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(projection);

                hkSimdReal newCastDistance;
                newCastDistance = castDistance + config.m_allowedPenetration;
                newCastDistance = newCastDistance + gskDistance * projectionInv;
                newCastDistance.setMin(newCastDistance, config.m_maxAllowedTotalCastDistance);
                castDistance = newCastDistance;
            }

            input.m_aTb.getTranslation().setSubMul(config.m_aTb.getTranslation(), config.m_velocityDirectionA, castDistance);

            hkcdGsk::GetClosestPointOutput output;
            hkcdGsk::GetClosestPointStatus status = gCPFunc(config.m_shapeA, config.m_verticesA, config.m_numVerticesA, config.m_shapeB, config.m_verticesB, config.m_numVerticesB, input, &cache, output);
            if (status > hkcdGsk::STATUS_OK_FLAG)
            {
                break;
            }

            iteration++;
            weldedNormal._setRotatedDir(config.m_transformA.getRotation(), output.m_normalInA);
            hkSimdReal newGskDistance = output.m_distance - config.m_extraConvexRadius;
            hkSimdReal smallTolerance = hkSimdReal::getConstant<HK_QUADREAL_0>();

            if (newGskDistance.isLessEqual(smallTolerance))
            {
                break;
            }
            if (newGskDistance.isGreater(gskDistance - smallTolerance))
            {
                break;
            }
            if (castDistance.isGreaterEqual(config.m_maxAllowedTotalCastDistance))
            {
                break;
            }
            gskDistance = newGskDistance;
        }
    }

    if (iteration > 0)
    {
        {
            hkSimdReal normDotDir = weldedNormal.dot<3>(config.m_velocityDirection);
            if (normDotDir.isGreaterZero())
            {
                weldedNormal.subMul(normDotDir, config.m_velocityDirection);

                {
                    hkSimdReal length2 = weldedNormal.lengthSquared<3>();
                    hkVector4fComparison lengthLessEps = length2.less(hkSimdReal::fromFloat(0.001f));
                    hkSimdReal invLength = length2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
                    hkVector4f normalizeV;
                    normalizeV.setMul(weldedNormal, invLength);
                    hkVector4f fallBackNormal = *weldedNormalInOut;
                    weldedNormal.setSelect(lengthLessEps, fallBackNormal, normalizeV);
                }
            }
        }
        *weldedNormalInOut = weldedNormal;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

hkResult hkcdWeldingUtil::motionWeldCvxVsCvx(const MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4f* weldedNormalInOut)
{
    return hkcdWeldingUtil_motionWeldCvxVsCvxImpl(hkcdGsk::getClosestPoint, config, gskCacheBlueprint, weldedNormalInOut);
}
}   // namespace ns_hkcdWeldingUtil_motionWeldCvxVsCvx
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418ff960  Havok/geometry/internal/algorithms/welding/hkcdWeldingUtil.cpp:138
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdWeldingUtil_motionWeldCvxVsCvx_GetClosestPointStatus {
// hkcdWeldingUtil::motionWeldCvxVsCvx  // src: PC_PDB_2019 0x1418ff960
// Written after the Havok 2014.1.0 SDK (Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.h).
// Motion welding of a convex shape against a convex shape: casts the shape along the relative velocity in steps (at most
// six GJK queries), moving the cast distance by the remaining gap divided by the approach speed along the welded normal,
// and stops when the shapes are within the tolerance, the gap stops shrinking, the cast reaches its limit or the query
// fails; it then removes the part of the normal along the velocity direction and renormalises it, and reports failure
// when not even one step was taken.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 0x1418ff960 (type names and layouts); private stand-ins until include/ has these types
class hkcdVertex;

namespace hkcdGsk
{
    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    enum GetClosestPointStatus
    {
        STATUS_OK_NOT_PENTRATING = 0,
        STATUS_OK_PENETRATING = 1,
        STATUS_PD_HEURISTIC_SAMPLING,
        STATUS_PD_OUT_OF_MEMORY,
        STATUS_OK_FLAG,
        STATUS_PD_DISTANCE_TOO_BIG,
        STATUS_PENETRATING,
        STATUS_PD_UNSOLVABLE,
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct GetClosestPointInput
    {
        GetClosestPointInput()
            : m_handlePenetration(true)
            , m_terminationGrowthRate(1.4f)
        {
            m_coreCollisionTolerance = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
        }

        hkTransformf m_aTb;
        hkPadSpu<hkUint32> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct GetClosestPointOutput
    {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct Cache
    {
        unsigned char m_vertexIds[4];
        unsigned char m_dimAb;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGsk.h
    GetClosestPointStatus getClosestPoint(const void* shapeA, const hkcdVertex* vertsA, int numVertsA, const void* shapeB, const hkcdVertex* vertsB, int numVertsB, const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.h (MotionWeldConfig, getClosestPountsFunc and the
// motionWeldCvxVsCvx declarations)
struct hkcdWeldingUtil
{
    struct MotionWeldConfig
    {
        hkTransformf m_transformA;
        const hkcdVertex* m_verticesA;
        int m_numVerticesA;
        const void* m_shapeA;

        hkVector4f m_velocityDirection;
        hkVector4f m_velocityDirectionA;
        hkSimdFloat32 m_relLinearVelocity;

        hkSimdFloat32 m_maxAllowedTotalCastDistance;
        hkSimdFloat32 m_gskDistance;
        hkSimdFloat32 m_extraConvexRadius;
        hkSimdFloat32 m_allowedApproachingVelocity;

        hkTransformf m_aTb;

        const hkcdVertex* m_verticesB;
        int m_numVerticesB;
        const void* m_shapeB;
        hkSimdFloat32 m_allowedPenetration;
    };

    typedef hkcdGsk::GetClosestPointStatus (*getClosestPountsFunc)(
        const void* shapeA, const hkcdVertex* vertsA, int numVertsA,
        const void* shapeB, const hkcdVertex* vertsB, int numVertsB,
        const hkcdGsk::GetClosestPointInput& input, hkcdGsk::Cache* __restrict cache,
        hkcdGsk::GetClosestPointOutput& output);

    static hkResult motionWeldCvxVsCvx(getClosestPountsFunc func, const MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4f* weldedNormalInOut);
};

// src: PC_PDB_2019 0x1418ffd80 (function name)
// @f4-second-body 0x1418ffd80
// The shared body the game inlines here, written as its own function
__forceinline hkResult hkcdWeldingUtil_motionWeldCvxVsCvxImpl(hkcdWeldingUtil::getClosestPountsFunc gCPFunc, const hkcdWeldingUtil::MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4f* weldedNormalInOut)
{
    int iteration = 0;
    hkcdGsk::GetClosestPointInput input;
    input.m_aTb = config.m_aTb;
    hkSimdReal castDistance;
    castDistance.setZero();
    hkVector4f weldedNormal = *weldedNormalInOut;

    {
        hkSimdReal gskDistance = config.m_gskDistance - config.m_extraConvexRadius;
        while (iteration < 6)
        {
            hkcdGsk::Cache cache = gskCacheBlueprint;
            hkSimdReal projection = -config.m_velocityDirection.dot<3>(weldedNormal);
            if ((projection * config.m_relLinearVelocity).isLess(config.m_allowedApproachingVelocity))
            {
                break;
            }

            {
                hkSimdReal projectionInv;
                projectionInv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(projection);

                hkSimdReal newCastDistance;
                newCastDistance = castDistance + config.m_allowedPenetration;
                newCastDistance = newCastDistance + gskDistance * projectionInv;
                newCastDistance.setMin(newCastDistance, config.m_maxAllowedTotalCastDistance);
                castDistance = newCastDistance;
            }

            input.m_aTb.getTranslation().setSubMul(config.m_aTb.getTranslation(), config.m_velocityDirectionA, castDistance);

            hkcdGsk::GetClosestPointOutput output;
            hkcdGsk::GetClosestPointStatus status = gCPFunc(config.m_shapeA, config.m_verticesA, config.m_numVerticesA, config.m_shapeB, config.m_verticesB, config.m_numVerticesB, input, &cache, output);
            if (status > hkcdGsk::STATUS_OK_FLAG)
            {
                break;
            }

            iteration++;
            weldedNormal._setRotatedDir(config.m_transformA.getRotation(), output.m_normalInA);
            hkSimdReal newGskDistance = output.m_distance - config.m_extraConvexRadius;
            hkSimdReal smallTolerance = hkSimdReal::getConstant<HK_QUADREAL_0>();

            if (newGskDistance.isLessEqual(smallTolerance))
            {
                break;
            }
            if (newGskDistance.isGreater(gskDistance - smallTolerance))
            {
                break;
            }
            if (castDistance.isGreaterEqual(config.m_maxAllowedTotalCastDistance))
            {
                break;
            }
            gskDistance = newGskDistance;
        }
    }

    if (iteration > 0)
    {
        {
            hkSimdReal normDotDir = weldedNormal.dot<3>(config.m_velocityDirection);
            if (normDotDir.isGreaterZero())
            {
                weldedNormal.subMul(normDotDir, config.m_velocityDirection);

                {
                    hkSimdReal length2 = weldedNormal.lengthSquared<3>();
                    hkVector4fComparison lengthLessEps = length2.less(hkSimdReal::fromFloat(0.001f));
                    hkSimdReal invLength = length2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
                    hkVector4f normalizeV;
                    normalizeV.setMul(weldedNormal, invLength);
                    hkVector4f fallBackNormal = *weldedNormalInOut;
                    weldedNormal.setSelect(lengthLessEps, fallBackNormal, normalizeV);
                }
            }
        }
        *weldedNormalInOut = weldedNormal;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

hkResult hkcdWeldingUtil::motionWeldCvxVsCvx(getClosestPountsFunc func, const MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4f* weldedNormalInOut)
{
    return hkcdWeldingUtil_motionWeldCvxVsCvxImpl(func, config, gskCacheBlueprint, weldedNormalInOut);
}
}   // namespace ns_hkcdWeldingUtil_motionWeldCvxVsCvx_GetClosestPointStatus
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418ffc70  Havok/geometry/internal/algorithms/welding/hkcdWeldingUtil.cpp:22
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdWeldingUtil::applyModifiedNormal (0x1418ffc70, 266 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?applyModifiedNormal@hkcdWeldingUtil@@SAXAEBVhkVector4f@@AEBVhkSimdFloat32@@PEIAUhkcdManifold4@@@Z
// signature:  public: static void __cdecl hkcdWeldingUtil::applyModifiedNormal(class hkVector4f const &,class hkSimdFloat32 const &,struct hkcdManifold4 * __restrict)
// params:     hkVector4f const & newNormal, hkSimdFloat32 const & radiusA, hkcdManifold4 * __restrict manifoldBInOut
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    _applyModifiedNormal
// lines:      3 statement groups from the dev PDB line table (1.10.155 rva 0x18ffc60, relocations only)
//   +0x00..+0x03 hkcdweldingutil.cpp:22  1 ins
//   +0x04..+0x100 hkcdweldingutil.cpp:23  66 ins  INLINED hkcdWeldingUtil::_applyModifiedNormal (hkcdweldingutil.inl)
//   +0x101..+0x109 hkcdweldingutil.cpp:24  3 ins
//   statement order: 22 23 24
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdWeldingUtil.obj  (module hkcdWeldingUtil.obj, compiler 17.0.60610.1, build_diff relocations only, tier high)
// source:     Havok/Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Internal/hkcdInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/internal/algorithms/welding/hkcdweldingutil.h:21
// types:      2 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif


// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdWeldingUtil hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 1 ? 1 : -1];
typedef hkcdManifold4 hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 128 ? 1 : -1];
typedef char hkl_off1_m_numPoints[offsetof(hkl_t1, m_numPoints) == 0 ? 1 : -1];
typedef char hkl_off1_m_minimumDistance[offsetof(hkl_t1, m_minimumDistance) == 4 ? 1 : -1];
typedef char hkl_off1_m_normal[offsetof(hkl_t1, m_normal) == 16 ? 1 : -1];
typedef char hkl_off1_m_weldNormal[offsetof(hkl_t1, m_weldNormal) == 32 ? 1 : -1];
typedef char hkl_off1_m_distances[offsetof(hkl_t1, m_distances) == 48 ? 1 : -1];
typedef char hkl_off1_m_positions[offsetof(hkl_t1, m_positions) == 64 ? 1 : -1];

void hkcdWeldingUtil::applyModifiedNormal(hkVector4f const & newNormal, hkSimdFloat32 const & radiusA, hkcdManifold4 * __restrict manifoldBInOut)
{
	const int numPoints = manifoldBInOut->m_numPoints;
	hkVector4f minDist4; minDist4.setConstant<HK_QUADREAL_MAX>();
	hkVector4f projDirection;
	hkSimdFloat32 product = newNormal.dot<3>(manifoldBInOut->m_normal);
	projDirection.setAddMul(manifoldBInOut->m_normal, newNormal, -product);
	product.setAbs(product);
	if (numPoints > 0)
	{
	hkVector4f* d = (hkVector4f*)manifoldBInOut->m_distances;
	for (int i = 0; i < numPoints; i += 4, d++)
	{
		hkVector4f newDistances;
		newDistances.setAll(radiusA);
		newDistances.add(*d);
		hkVector4f p0 = manifoldBInOut->m_positions[0];
		hkVector4f p1 = manifoldBInOut->m_positions[1];
		p0.addMul(newDistances.getComponent<0>(), projDirection);
		p1.addMul(newDistances.getComponent<1>(), projDirection);
		manifoldBInOut->m_positions[0] = p0;
		manifoldBInOut->m_positions[1] = p1;
		manifoldBInOut->m_positions[2].addMul(newDistances.getComponent<2>(), projDirection);
		manifoldBInOut->m_positions[3].addMul(newDistances.getComponent<3>(), projDirection);
		hkVector4f radiusCorrectedDistance;
		radiusCorrectedDistance.setMul(newDistances, product);
		hkVector4f r4; r4.setAll(radiusA);
		radiusCorrectedDistance.sub(r4);
		minDist4.setMin(minDist4, radiusCorrectedDistance);
		*d = radiusCorrectedDistance;
	}
	}
	minDist4.horizontalMin<4>().store<1>(&manifoldBInOut->m_minimumDistance);
	manifoldBInOut->m_normal = newNormal;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418ffd80  Havok/geometry/internal/algorithms/welding/hkcdWeldingUtil.cpp:31
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdWeldingUtil_motionWeldCvxVsCvxImpl {
// hkcdWeldingUtil_motionWeldCvxVsCvxImpl  // src: PC_PDB_2019 0x1418ffd80
// Written after the Havok 2014.1.0 SDK (Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.h).
// Motion welding of a convex shape against a convex shape: casts the shape along the relative velocity in steps (at most
// six GJK queries), moving the cast distance by the remaining gap divided by the approach speed along the welded normal,
// and stops when the shapes are within the tolerance, the gap stops shrinking, the cast reaches its limit or the query
// fails; it then removes the part of the normal along the velocity direction and renormalises it, and reports failure
// when not even one step was taken.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 0x1418ffd80 (type names and layouts); private stand-ins until include/ has these types
class hkcdVertex;

namespace hkcdGsk
{
    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    enum GetClosestPointStatus
    {
        STATUS_OK_NOT_PENTRATING = 0,
        STATUS_OK_PENETRATING = 1,
        STATUS_PD_HEURISTIC_SAMPLING,
        STATUS_PD_OUT_OF_MEMORY,
        STATUS_OK_FLAG,
        STATUS_PD_DISTANCE_TOO_BIG,
        STATUS_PENETRATING,
        STATUS_PD_UNSOLVABLE,
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct GetClosestPointInput
    {
        GetClosestPointInput()
            : m_handlePenetration(true)
            , m_terminationGrowthRate(1.4f)
        {
            m_coreCollisionTolerance = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
        }

        hkTransformf m_aTb;
        hkPadSpu<hkUint32> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct GetClosestPointOutput
    {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
    struct Cache
    {
        unsigned char m_vertexIds[4];
        unsigned char m_dimAb;
    };

    // src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Gsk/hkcdGsk.h
    GetClosestPointStatus getClosestPoint(const void* shapeA, const hkcdVertex* vertsA, int numVertsA, const void* shapeB, const hkcdVertex* vertsB, int numVertsB, const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Welding/hkcdWeldingUtil.h (MotionWeldConfig, getClosestPountsFunc and the
// motionWeldCvxVsCvx declarations)
struct hkcdWeldingUtil
{
    struct MotionWeldConfig
    {
        hkTransformf m_transformA;
        const hkcdVertex* m_verticesA;
        int m_numVerticesA;
        const void* m_shapeA;

        hkVector4f m_velocityDirection;
        hkVector4f m_velocityDirectionA;
        hkSimdFloat32 m_relLinearVelocity;

        hkSimdFloat32 m_maxAllowedTotalCastDistance;
        hkSimdFloat32 m_gskDistance;
        hkSimdFloat32 m_extraConvexRadius;
        hkSimdFloat32 m_allowedApproachingVelocity;

        hkTransformf m_aTb;

        const hkcdVertex* m_verticesB;
        int m_numVerticesB;
        const void* m_shapeB;
        hkSimdFloat32 m_allowedPenetration;
    };

    typedef hkcdGsk::GetClosestPointStatus (*getClosestPountsFunc)(
        const void* shapeA, const hkcdVertex* vertsA, int numVertsA,
        const void* shapeB, const hkcdVertex* vertsB, int numVertsB,
        const hkcdGsk::GetClosestPointInput& input, hkcdGsk::Cache* __restrict cache,
        hkcdGsk::GetClosestPointOutput& output);

};

hkResult hkcdWeldingUtil_motionWeldCvxVsCvxImpl(hkcdWeldingUtil::getClosestPountsFunc gCPFunc, const hkcdWeldingUtil::MotionWeldConfig& config, const hkcdGsk::Cache& gskCacheBlueprint, hkVector4f* weldedNormalInOut)
{
    int iteration = 0;
    hkcdGsk::GetClosestPointInput input;
    input.m_aTb = config.m_aTb;
    hkSimdReal castDistance;
    castDistance.setZero();
    hkVector4f weldedNormal = *weldedNormalInOut;

    {
        hkSimdReal gskDistance = config.m_gskDistance - config.m_extraConvexRadius;
        while (iteration < 6)
        {
            hkcdGsk::Cache cache = gskCacheBlueprint;
            hkSimdReal projection = -config.m_velocityDirection.dot<3>(weldedNormal);
            if ((projection * config.m_relLinearVelocity).isLess(config.m_allowedApproachingVelocity))
            {
                break;
            }

            {
                hkSimdReal projectionInv;
                projectionInv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(projection);

                hkSimdReal newCastDistance;
                newCastDistance = castDistance + config.m_allowedPenetration;
                newCastDistance = newCastDistance + gskDistance * projectionInv;
                newCastDistance.setMin(newCastDistance, config.m_maxAllowedTotalCastDistance);
                castDistance = newCastDistance;
            }

            input.m_aTb.getTranslation().setSubMul(config.m_aTb.getTranslation(), config.m_velocityDirectionA, castDistance);

            hkcdGsk::GetClosestPointOutput output;
            hkcdGsk::GetClosestPointStatus status = gCPFunc(config.m_shapeA, config.m_verticesA, config.m_numVerticesA, config.m_shapeB, config.m_verticesB, config.m_numVerticesB, input, &cache, output);
            if (status > hkcdGsk::STATUS_OK_FLAG)
            {
                break;
            }

            iteration++;
            weldedNormal._setRotatedDir(config.m_transformA.getRotation(), output.m_normalInA);
            hkSimdReal newGskDistance = output.m_distance - config.m_extraConvexRadius;
            hkSimdReal smallTolerance = hkSimdReal::getConstant<HK_QUADREAL_0>();

            if (newGskDistance.isLessEqual(smallTolerance))
            {
                break;
            }
            if (newGskDistance.isGreater(gskDistance - smallTolerance))
            {
                break;
            }
            if (castDistance.isGreaterEqual(config.m_maxAllowedTotalCastDistance))
            {
                break;
            }
            gskDistance = newGskDistance;
        }
    }

    if (iteration > 0)
    {
        {
            hkSimdReal normDotDir = weldedNormal.dot<3>(config.m_velocityDirection);
            if (normDotDir.isGreaterZero())
            {
                weldedNormal.subMul(normDotDir, config.m_velocityDirection);

                {
                    hkSimdReal length2 = weldedNormal.lengthSquared<3>();
                    hkVector4fComparison lengthLessEps = length2.less(hkSimdReal::fromFloat(0.001f));
                    hkSimdReal invLength = length2.sqrtInverse<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
                    hkVector4f normalizeV;
                    normalizeV.setMul(weldedNormal, invLength);
                    hkVector4f fallBackNormal = *weldedNormalInOut;
                    weldedNormal.setSelect(lengthLessEps, fallBackNormal, normalizeV);
                }
            }
        }
        *weldedNormalInOut = weldedNormal;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace ns_hkcdWeldingUtil_motionWeldCvxVsCvxImpl
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
