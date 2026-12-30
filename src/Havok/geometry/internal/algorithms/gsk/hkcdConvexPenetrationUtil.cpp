// Functions of Havok/geometry/internal/algorithms/gsk/hkcdConvexPenetrationUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141946f00  Havok/geometry/internal/algorithms/gsk/hkcdConvexPenetrationUtil.cpp:47
namespace ns_hkcdConvexPenetrationUtil_getPointForSimplex {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVector4f
{
    __m128 unknown000;
};

struct hkcdConvexPenetrationUtil;

struct ShapeInterface
{
    virtual void unknown000();
    virtual void getSupportingVertices(uint64_t second, const hkVector4f& point,
                            uint64_t fourth, hkcdConvexPenetrationUtil* fifth,
                            hkVector4f* sixth, hkVector4f* seventh,
                            hkVector4f* eighth);
};

struct hkcdConvexPenetrationUtil
{
    uint8_t unknown000[0x50];
    ShapeInterface* m_shapeInterface_m_storage;
    uint8_t unknown058[0x18];
    uint64_t m_shapeA_m_storage;
    uint64_t m_shapeB_m_storage;
};

namespace hkcdWingedEdge
{
    struct Vertex
    {
        hkVector4f unknown000;
        hkVector4f unknown010;
        hkVector4f unknown020;
    };
}

void hkcdConvexPenetrationUtil_getPointForSimplex(hkcdConvexPenetrationUtil* object, const hkVector4f& direction,
                   hkcdWingedEdge::Vertex* result)
{
    hkVector4f firstPoint;
    hkVector4f secondPoint;
    object->m_shapeInterface_m_storage->getSupportingVertices(object->m_shapeA_m_storage, direction, object->m_shapeB_m_storage,
                                   object, &result->unknown010, &secondPoint,
                                   &firstPoint);
    result->unknown000.unknown000 = _mm_sub_ps(result->unknown010.unknown000,
                                               firstPoint.unknown000);
    result->unknown020.unknown000 = _mm_shuffle_ps(
        firstPoint.unknown000,
        _mm_unpackhi_ps(firstPoint.unknown000, secondPoint.unknown000),
        0xc4);
}
}   // namespace ns_hkcdConvexPenetrationUtil_getPointForSimplex

// @f4 0x141946f80  Havok/geometry/internal/algorithms/gsk/hkcdConvexPenetrationUtil.cpp:14
namespace ns_hkcdConvexPenetrationUtil_findBestProjection {
class hkVector4f {
public:
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& other)
    {
        m_quad = other.m_quad;
        return *this;
    }
};



namespace hkcdWingedEdge {
    struct Edge;

    struct Vertex {
        hkVector4f m_position;
        hkVector4f m_pointAinA;
        hkVector4f m_pointBinX;
        hkPadSpu<Edge*> m_referee;
    };
}

// Sum of the x, y and z products, splatted to every lane.
inline __m128 dot(__m128 a, __m128 b)
{
    __m128 product = _mm_mul_ps(a, b);
    __m128 x = _mm_shuffle_ps(product, product, 0x00);
    __m128 y = _mm_shuffle_ps(product, product, 0x55);
    __m128 z = _mm_shuffle_ps(product, product, 0xaa);
    return _mm_add_ps(_mm_add_ps(y, x), z);
}

class hkcdConvexPenetrationUtil {
public:
    hkSimdFloat32 findBestProjection(const hkVector4f& direction, const hkVector4f& from, hkcdWingedEdge::Vertex& result);
    void getPointForSimplex(const hkVector4f& direction, hkcdWingedEdge::Vertex* __restrict vertexOut);
};

// Finds the support vertices along the direction and its negation and keeps the one projecting further from the point.
// src: PC_PDB_2019 0x141946f80
hkSimdFloat32 hkcdConvexPenetrationUtil::findBestProjection(const hkVector4f& direction, const hkVector4f& from, hkcdWingedEdge::Vertex& result)
{
    hkVector4f directionNeg;
    __m128i signMask = _mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0);
    directionNeg.m_quad = _mm_xor_ps(_mm_castsi128_ps(signMask), direction.m_quad);

    hkcdWingedEdge::Vertex pA;
    getPointForSimplex(direction, &pA);
    getPointForSimplex(directionNeg, &result);

    __m128 projection = dot(_mm_sub_ps(pA.m_position.m_quad, from.m_quad), direction.m_quad);
    __m128 negProjection = dot(_mm_sub_ps(result.m_position.m_quad, from.m_quad), directionNeg.m_quad);

    hkSimdFloat32 best;
    best.m_real = _mm_max_ps(projection, negProjection);
    if (_mm_ucomilt_ss(negProjection, projection))
        result = pA;
    return best;
}
}   // namespace ns_hkcdConvexPenetrationUtil_findBestProjection
