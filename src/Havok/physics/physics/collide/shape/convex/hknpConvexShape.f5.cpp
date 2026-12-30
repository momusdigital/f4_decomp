// Functions of Havok/physics/physics/collide/shape/convex/hknpConvexShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14164e260  Havok/physics/physics/collide/shape/convex/hknpConvexShape.cpp:496
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
// The Havok trigonometric tables used by this unit have no mapped names.
#define hkSse_sinCoeff0 hkMath_hkSse_sinCoeff0
#define hkSse_sinCoeff1 hkMath_hkSse_sinCoeff1
#define hkSse_sinCoeff2 hkMath_hkSse_sinCoeff2
#define hkSse_cosCoeff0 hkMath_hkSse_cosCoeff0
#define hkSse_cosCoeff1 hkMath_hkSse_cosCoeff1
#define hkSse_cosCoeff2 hkMath_hkSse_cosCoeff2
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_fourOverPi hkMath_hkSse_fourOverPi
#define hkSse_DP1 hkMath_hkSse_DP1
#define hkSse_DP2 hkMath_hkSse_DP2
#define hkSse_DP3 hkMath_hkSse_DP3
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_intOne hkMath_hkSse_intOne

struct hkStridedVertices
{
    hkStridedVertices(const hkReal* vertices, int numVertices, int striding)
        : m_vertices(vertices), m_numVertices(numVertices), m_striding(striding)
    {}

    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hknpConvexShape
{
public:
    struct BuildConfig
    {
        hkReal m_convexHullSimplificationTolerance;
        bool m_shrinkByConvexRadius;
        int m_convexHullFlags;
        bool m_buildConvexHull;
        bool m_buildMassProperties;
        int m_massQuality;
        hkReal m_inertiaFactor;
        hkReal m_massOrNegativeDensity;
        const hkTransformf* m_extraTransform;
        int m_sizeOfBaseClass;
        int m_maxNumVertices;
        bool m_fallbackToConvexShape;
        bool m_warnOnInvalidHull;
    };

    static hknpConvexShape* createFromVertices(
        const hkStridedVertices& vertices, hkReal convexRadius, const BuildConfig& config);
    static hknpConvexShape* createFromCylinder(
        const hkVector4f& halfExtents, int numVertices, hkReal convexRadius, const BuildConfig& config);
};

// src: PC_PDB_2019 0x14164e260
hknpConvexShape* hknpConvexShape::createFromCylinder(
    const hkVector4f& halfExtent, int numVertices, hkReal radius, const BuildConfig& config)
{
    hkArray<hkVector4f> vertices;
    vertices.reserve(numVertices);

    extern const hkReal real_40c90fdb; // Full turn in radians.
    const hkReal halfHeight = halfExtent(1);
    const int numSides = numVertices / 2;
    for (int side = 0; side < numSides; ++side) {
        const hkReal x = hkMath::sin((static_cast<hkReal>(side) * real_40c90fdb) / numSides)
            * (halfExtent(0) - radius);
        const hkReal z = hkMath::cos((static_cast<hkReal>(side) * real_40c90fdb) / numSides)
            * (halfExtent(2) - radius);
        vertices.expandByUnchecked(1)->set(x, radius - halfHeight, z);
        vertices.expandByUnchecked(1)->set(x, halfHeight - radius, z);
    }

    // The generated vertices already account for the convex margin.
    BuildConfig conf = config;
    conf.m_shrinkByConvexRadius = false;
    return createFromVertices(
        hkStridedVertices(reinterpret_cast<const hkReal*>(vertices.begin()), vertices.getSize(), sizeof(hkVector4f)),
        radius,
        conf);
}
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")
