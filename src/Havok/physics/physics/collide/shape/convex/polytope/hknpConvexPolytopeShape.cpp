// Functions of Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/ByteBuffer.h"
#include "shared/Vector4.h"
#include "hknpCollisionTypes.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x141655150  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hknpConvexPolytopeShape(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x141655170  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpConvexPolytopeShape(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x1416551a0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
namespace ns_hkMath_quadAsin_hknpConvexPolytopeShape {
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_hknpConvexPolytopeShape;
extern const __m128 coeff4_hknpConvexPolytopeShape;
extern const __m128 coeff3_hknpConvexPolytopeShape;
extern const __m128 coeff2_hknpConvexPolytopeShape;
extern const __m128 coeff1_hknpConvexPolytopeShape;
extern const __m128 coeff0_hknpConvexPolytopeShape;

namespace hkMath
{
// src: PC_PDB_2019 0x1416551a0
__m128 quadAsin(const __m128& xx)
{
    __m128 signMask = hkMath_hkSse_signMask;
    __m128 value = _mm_load_ps((const float*)&xx);
    __m128 absValue = _mm_andnot_ps(signMask, value);
    __m128 sign = _mm_and_ps(value, signMask);

    __m128 one = hkMath_hkSse_floatOne;
    __m128 x = _mm_min_ps(one, absValue);
    __m128 small = _mm_cmplt_ps(x, linearLimit_hknpConvexPolytopeShape);

    __m128 scale = hkMath_hkSse_floatHalf;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, x), scale);
    __m128 root = _mm_sqrt_ps(t);
    __m128 nearOne = _mm_cmplt_ps(scale, x);

    __m128 rootPart = _mm_or_ps(_mm_and_ps(root, nearOne), _mm_andnot_ps(nearOne, x));
    __m128 square = _mm_mul_ps(x, x);
    __m128 squarePart = _mm_or_ps(_mm_andnot_ps(nearOne, square), _mm_and_ps(nearOne, t));

    __m128 poly = coeff4_hknpConvexPolytopeShape;
    poly = _mm_mul_ps(poly, squarePart);
    poly = _mm_add_ps(poly, coeff3_hknpConvexPolytopeShape);
    poly = _mm_mul_ps(poly, squarePart);
    poly = _mm_add_ps(poly, coeff2_hknpConvexPolytopeShape);
    poly = _mm_mul_ps(poly, squarePart);
    poly = _mm_add_ps(poly, coeff1_hknpConvexPolytopeShape);
    poly = _mm_mul_ps(poly, squarePart);
    poly = _mm_add_ps(poly, coeff0_hknpConvexPolytopeShape);
    poly = _mm_mul_ps(poly, squarePart);
    poly = _mm_mul_ps(poly, rootPart);
    poly = _mm_add_ps(poly, rootPart);

    __m128 result = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(poly, poly));
    result = _mm_or_ps(_mm_and_ps(result, nearOne), _mm_andnot_ps(nearOne, poly));
    result = _mm_or_ps(_mm_andnot_ps(small, result), _mm_and_ps(small, x));
    return _mm_xor_ps(result, sign);
}
}
}   // namespace ns_hkMath_quadAsin_hknpConvexPolytopeShape

// @f4 0x1416552a0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2138
namespace ns_hkMath_asin_hknpConvexPolytopeShape {
extern const __m128 hkMath_hkSse_signMask;
extern const __m128 hkMath_hkSse_piOver2;
extern const __m128 hkMath_hkSse_floatOne;
extern const __m128 hkMath_hkSse_floatHalf;
extern const __m128 linearLimit_hknpConvexPolytopeShape;
extern const __m128 coeff4_hknpConvexPolytopeShape;
extern const __m128 coeff3_hknpConvexPolytopeShape;
extern const __m128 coeff2_hknpConvexPolytopeShape;
extern const __m128 coeff1_hknpConvexPolytopeShape;
extern const __m128 coeff0_hknpConvexPolytopeShape;

namespace hkMath {

// src: PC_PDB_2019 0x1416552a0
float asin(float r) {
    __m128 vr = _mm_load_ss(&r);
    __m128 sign = _mm_and_ps(hkMath_hkSse_signMask, vr);
    __m128 absR = _mm_andnot_ps(hkMath_hkSse_signMask, vr);
    __m128 x = _mm_min_ps(hkMath_hkSse_floatOne, absR);
    __m128 oneMinusX = _mm_sub_ps(hkMath_hkSse_floatOne, x);
    __m128 linearMask = _mm_cmplt_ps(x, linearLimit_hknpConvexPolytopeShape);
    __m128 zHi = _mm_mul_ps(oneMinusX, hkMath_hkSse_floatHalf);
    __m128 sqrtZHi = _mm_sqrt_ps(zHi);
    __m128 hiMask = _mm_cmplt_ps(hkMath_hkSse_floatHalf, x);

    __m128 y = _mm_or_ps(_mm_and_ps(sqrtZHi, hiMask), _mm_andnot_ps(hiMask, x));
    __m128 zLo = _mm_mul_ps(x, x);
    __m128 z = _mm_or_ps(_mm_andnot_ps(hiMask, zLo), _mm_and_ps(hiMask, zHi));

    __m128 p = _mm_mul_ps(coeff4_hknpConvexPolytopeShape, z);
    p = _mm_add_ps(p, coeff3_hknpConvexPolytopeShape);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff2_hknpConvexPolytopeShape);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff1_hknpConvexPolytopeShape);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, coeff0_hknpConvexPolytopeShape);
    p = _mm_mul_ps(p, z);
    p = _mm_mul_ps(p, y);
    p = _mm_add_ps(p, y);

    __m128 hiRes = _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(p, p));
    __m128 res = _mm_or_ps(_mm_and_ps(hiRes, hiMask), _mm_andnot_ps(hiMask, p));
    res = _mm_or_ps(_mm_andnot_ps(linearMask, res), _mm_and_ps(linearMask, x));
    res = _mm_xor_ps(res, sign);
    return _mm_cvtss_f32(res);
}

} // namespace hkMath
}   // namespace ns_hkMath_asin_hknpConvexPolytopeShape

// @f4 0x1416553d0  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.cpp:51
namespace ns_hknpConvexPolytopeShape_ctor {

class hknpShape
{
public:
    virtual ~hknpShape();
    uint16_t m_memSizeAndFlags;     // 0x08
    int16_t m_referenceCount;       // 0x0a
    char pad0c[4];
    uint16_t m_flags;               // 0x10
    char pad12[0x40 - 0x12];
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hknpConvexShape();
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    hknpConvexPolytopeShape(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hknpConvexPolytopeShape();

    int m_planes;       // 0x40
    int m_faces;        // 0x44
    int m_indices;      // 0x48
};

// src: PC_PDB_2019 0x1416553d0
hknpConvexPolytopeShape::hknpConvexPolytopeShape(hkFinishLoadedObjectFlag flag) throw()
    : hknpConvexShape(flag)
{
    if (flag.m_finishing)
        m_flags |= 3;
}
}   // namespace ns_hknpConvexPolytopeShape_ctor

// @f4 0x141655410  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.cpp:62
struct Layout
{
    uint8_t unk00[0x30];
    uint16_t unk30;
    uint16_t unk32;
    uint8_t unk34[0xc];
    uint16_t unk40;
    uint16_t unk42;
    uint16_t unk44;
    uint16_t unk46;
    uint16_t unk48;
    uint16_t unk4a;
};

uint32_t hknpConvexPolytopeShape_calcSize(Layout* layout)
{
    int32_t a = ((int32_t)layout->unk30 + 3) * 16 + layout->unk32;
    int32_t b = ((int32_t)layout->unk40 + 4) * 16 + layout->unk42;
    int32_t c = layout->unk46 + ((int32_t)layout->unk44 + 0x11) * 4;
    int32_t d = (int32_t)layout->unk48 + 0x48 + layout->unk4a;

    int32_t result = 0x50;
    if (a > b) b = a;
    if (c > d) d = c;
    if (b > d) d = b;
    if (d > result) result = d;

    return (result + 0xf) & 0xfffffff0;
}

// @f4 0x141655490  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.cpp:683
namespace ns_hknpConvexPolytopeShape_getFaceVertices {




class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    virtual int getFaceVertices(int faceIndex, hkVector4f& plane, hkcdVertex* const verticesOut) const;

private:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

extern const hkUint8 s_indexMask[];

// src: PC_PDB_2019 0x141655490
int hknpConvexPolytopeShape::getFaceVertices(int faceIndex, hkVector4f& plane,
                                            hkcdVertex* const __restrict vertexBuffer) const
{
    const hkcdVertex* vertices = m_vertices.begin();
    const Face& face = m_faces.begin()[faceIndex];
    const int count = face.m_numIndices;
    const hkUint8* masks = s_indexMask + (16 - count);
    const hkUint8* indices = m_indices.begin() + face.m_firstIndex;

    // The caller supplies separate output storage for the plane and vertices.
    hkVector4f* const __restrict planeOut = &plane;
    *planeOut = m_planes.begin()[faceIndex];

    // Padded lanes of the last batch repeat the first vertex.
    const hkcdVertex batch[4] = {
        vertices[indices[0]], vertices[indices[1]],
        vertices[indices[2 & masks[2]]], vertices[indices[3 & masks[3]]]
    };
    vertexBuffer[0] = batch[0];
    vertexBuffer[1] = batch[1];
    vertexBuffer[2] = batch[2];
    vertexBuffer[3] = batch[3];

    for (int i = 4; i < count; i += 4) {
        const hkcdVertex batch[4] = {
            vertices[indices[i]], vertices[indices[(i + 1) & masks[i + 1]]],
            vertices[indices[(i + 2) & masks[i + 2]]], vertices[indices[(i + 3) & masks[i + 3]]]
        };
        vertexBuffer[i] = batch[0];
        vertexBuffer[i + 1] = batch[1];
        vertexBuffer[i + 2] = batch[2];
        vertexBuffer[i + 3] = batch[3];
    }
    return count;
}
}   // namespace ns_hknpConvexPolytopeShape_getFaceVertices

// @f4 0x141655620  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.cpp:872
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpConvexPolytopeShape_getSupportingFace {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

// Havok 2014.1 Common/Base/Container/RelArray/hkRelArray.h
template <class T> struct hkRelArray {
    hkUint16 m_size, m_offset;
    int getSize() const {
        return m_size;
    }
    const T &operator[](int i) const {
        return begin()[i];
    }
    const T *begin() const {
        return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + m_offset);
    }
};
// Havok 2014.1 Geometry/Internal/Algorithms/Gsk/hkcdGskData.h
namespace hkcdGsk {
struct Cache {
    hkUint8 m_vertexIds[4], m_dimAb;
};
}
class __declspec(align(16)) hknpShape : public hkReferencedObject {
  public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hkUint8 m_padding[8];
};
class hknpConvexShape : public hknpShape {
  public:
    hkRelArray<hkVector4f> m_vertices;
};
extern const float hknpMotionUtil_s_cosTable[];

class hknpConvexPolytopeShape : public hknpConvexShape {
  public:
    struct Face {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices, m_minHalfAngle;
    };
    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
    // Helper name is ours; four-at-a-time search matches hkcdSupportingVertex.inl / 0x141657ee0.
    __forceinline int getSupportingPlaneIndex(const hkVector4f &normal) const {
        const int lastBlock = m_faces.getSize() - 4;
        const hkVector4f *planes = m_planes.begin();
        // Q14: declaration order of bestDots, curIndices, bestIndices, step settles the setSelect and dot<3> operand ties.
        hkVector4f bestDots;
        hkIntVector curIndices = hkIntVector::getConstant<HK_QUADINT_0123>();
        hkIntVector bestIndices;
        bestIndices.setAll(lastBlock);
        hkIntVector step;
        step.setAll(4);
        hkVector4fUtil::dot3_1vs4(normal, planes[lastBlock], planes[lastBlock + 1], planes[lastBlock + 2],
                                  planes[lastBlock + 3], bestDots);
        bestIndices.setAddS32(bestIndices, curIndices);
        for (int i = 0; i < lastBlock; i += 4, planes += 4) {
            hkVector4f dots;
            hkVector4fUtil::dot3_1vs4(normal, planes[0], planes[1], planes[2], planes[3], dots);
            hkVector4fComparison better = bestDots.less(dots);
            bestDots.setSelect(better, dots, bestDots);
            bestIndices.setSelect(better, curIndices, bestIndices);
            curIndices.setAddS32(curIndices, step);
        }
        return bestIndices.getFirstComponentAtVectorMax(bestDots);
    }
    __forceinline void getFaceInfo(int face, hkVector4f &planeOut, int &minAngleOut) const {
        planeOut = m_planes[face];
        minAngleOut = m_faces[face].m_minHalfAngle;
    }
    // Helper name is ours.
    __forceinline bool withinAngle(const hkVector4f &normal, const Face &face, unsigned index) const {
        const hkVector4f &plane = m_planes[index];
        hkSimdFloat32 dot = normal.dot<3>(plane);
        hkSimdFloat32 cosine;
        cosine.load<1>(&hknpMotionUtil_s_cosTable[face.m_minHalfAngle]);
        return dot.isGreaterEqual(cosine);
    }
    virtual int getSupportingFace(const hkVector4f &direction, const hkVector4f &surfacePoint,
                                  const hkcdGsk::Cache *gskCache, bool useB, unsigned prevFaceId,
                                  hkVector4f &planeOut, int &minAngleOut) const;
};
static_assert(offsetof(hknpConvexPolytopeShape, m_faces) == 0x44, "face layout");
namespace hknpConvexPolytopeShapeUtils {
static __forceinline int findBestFaceFromSingleVertex(const hknpConvexPolytopeShape::Face *faces, int count,
                                                      const hkUint8 *indices, const hkVector4f *vertices,
                                                      const hkVector4f *planes, int vertex,
                                                      const hkVector4f &normal, int face) {
    hkSimdFloat32 bestEdgeDot = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkSimdFloat32 bestFaceDot = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    for (int i = 0; i < count; ++i) {
        int n = faces[i].m_numIndices;
        // Q14: plane reference declared right after the face count keeps the dot product operand order and increment in place.
        const hkVector4f &plane = planes[i];
        int prev = n - 1;
        for (int j = 0; j < n; prev = j++) {
            unsigned a = indices[prev];
            hkVector4f edge;
            if (a == static_cast<unsigned>(vertex))
                edge.setSub(vertices[a], vertices[indices[j]]);
            else if (indices[j] == vertex)
                edge.setSub(vertices[indices[j]], vertices[a]);
            else
                continue;
            edge.normalize<3, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
            hkSimdFloat32 dot = edge.dot<3>(normal);
            if (dot.isEqual(bestEdgeDot)) {
                hkSimdFloat32 faceDot = normal.dot<3>(plane);
                if (faceDot > bestFaceDot) {
                    bestFaceDot = faceDot;
                    face = i;
                }
            } else if (dot.isLess(bestEdgeDot)) {
                bestEdgeDot = dot;
                bestFaceDot = normal.dot<3>(plane);
                face = i;
            }
        }
        indices += n;
    }
    return face;
}
static __forceinline int findBestFaceFromTwoVertices(const hknpConvexPolytopeShape::Face *faces, int count,
                                                     const hkUint8 *indices, const hkVector4f *,
                                                     const hkVector4f *planes, int a, int b,
                                                     const hkVector4f &normal, int face) {
    int adjacent[2], numAdjacent = 0;
    for (int i = 0; i < count; ++i) {
        bool hasA = false, hasB = false;
        for (int j = 0; j < faces[i].m_numIndices; ++j) {
            hkUint8 v = *indices;
            if (v == a)
                hasA = true;
            if (v == b)
                hasB = true;
            ++indices;
        }
        if (hasA && hasB) {
            adjacent[numAdjacent++] = i;
            if (numAdjacent == 2)
                break;
        }
    }
    if (numAdjacent) {
        int first = adjacent[0];
        if (numAdjacent == 2 && planes[adjacent[1]].dot<3>(normal) > planes[first].dot<3>(normal))
            return adjacent[1];
        return first;
    }
    return face;
}
}

// src: PC_PDB_2019 0x141655620
int hknpConvexPolytopeShape::getSupportingFace(const hkVector4f &direction, const hkVector4f &,
                                               const hkcdGsk::Cache *gskCache, bool useB, unsigned prevFaceId,
                                               hkVector4f &planeOut, int &minAngleOut) const {
    // Q14: reference to m_faces keeps the separate face-count load in getSupportingPlaneIndex.
    const hkRelArray<Face> &faceArray = m_faces;
    const Face *faces = faceArray.begin();
    int count = faceArray.getSize();
    hkVector4f normal;
    normal.setNeg<4>(direction);
    int face;
    if (prevFaceId != ~0u && withinAngle(normal, faces[prevFaceId], prevFaceId)) {
        face = prevFaceId;
    } else {
        const hkVector4f *planes = m_planes.begin();
        face = getSupportingPlaneIndex(normal);
        if (!(m_flags & 0x80) &&
            (prevFaceId == static_cast<unsigned>(face) || !withinAngle(normal, faces[face], face))) {
            const hkUint8 *ids = gskCache->m_vertexIds;
            int dim;
            if (!useB) {
                dim = gskCache->m_dimAb >> 6;
            } else {
                ids += gskCache->m_dimAb >> 6;
                dim = gskCache->m_dimAb & 3;
            }
            switch (dim) {
            case 2:
                face = hknpConvexPolytopeShapeUtils::findBestFaceFromTwoVertices(
                    faces, count, m_indices.begin(), m_vertices.begin(), planes, ids[0], ids[1], normal, face);
                break;
            case 1:
                face = hknpConvexPolytopeShapeUtils::findBestFaceFromSingleVertex(
                    faces, count, m_indices.begin(), m_vertices.begin(), planes, ids[0], normal, face);
                break;
            }
        }
    }
    getFaceInfo(face, planeOut, minAngleOut);
    return face;
}
}   // namespace ns_hknpConvexPolytopeShape_getSupportingFace
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141655c40  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.cpp:657
namespace ns_hknpConvexPolytopeShape_calcMinAngleBetweenFaces {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern float real_3bc9d9b5;

struct FaceData
{
    uint8_t unknown000[0x10];
};

class PolytopeBase
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getType();
    virtual void calcSize();
    virtual void calcAabb();
    virtual void getMutationSignals();
    virtual void getNumberOfSupportVertices();
    virtual void getSupportVertices();
    virtual void getSupportingVertex();
    virtual void convertVertexIdsToVertices();
    virtual void getNumberOfFaces();
    virtual void getFaceInfo(int faceIndex, FaceData* faceData, uint32_t* angle) const;
};

class hknpConvexPolytopeShape : public PolytopeBase
{
public:
    uint8_t unknown008[0x3c];
    uint16_t faceCount;

    float calcMinAngleBetweenFaces() const;
};

float hknpConvexPolytopeShape::calcMinAngleBetweenFaces() const
{
    int minAngle = 0xff;
    int faceTotal = faceCount;
    int faceIndex = 0;

    for (; faceIndex < faceTotal; ++faceIndex)
    {
        FaceData plane;
        uint32_t angle;

        getFaceInfo(faceIndex, &plane, &angle);

        int angleValue = (int)angle;
        minAngle = (minAngle < angleValue) ? minAngle : angleValue;
    }

    return (float)(minAngle + minAngle) * real_3bc9d9b5;
}
}   // namespace ns_hknpConvexPolytopeShape_calcMinAngleBetweenFaces

// @f4 0x141655cd0  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.cpp:89
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConvexPolytopeShape_getSignedDistances {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getSignedDistances@hknpConvexPolytopeShape@@UEBAXAEBUSdfQuery@hknpShape@@PEAUSdfContactPoint@3@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Convex/Polytope/hknpConvexPolytopeShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkRelArray;
class hkcdDistancePointConvex;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpShape;
template<class T0> class hkRelArray
{
public:
	const T0* begin() const { return reinterpret_cast<const T0*>(reinterpret_cast<const char*>(this) + m_offset); }
	int getSize() const { return m_size; }
	unsigned short m_size;
	unsigned short m_offset;
};
class hknpShape : public hkReferencedObject
{
public:
	struct SdfContactPoint;
	struct SdfQuery;
	enum FlagsEnum {};
	struct SdfQuery
	{
		const hkVector4f* m_sphereCenters;
		int m_numSpheres;
		float m_spheresRadius;
		float m_maxDistance;
		int m_levelOfDetail;
	};
	struct SdfContactPoint
	{
		hkVector4f m_position;
		hkVector4f m_normal;
		float m_distance;
		unsigned short m_vertexId;
		unsigned int m_queryShapeKey;
		unsigned int m_shapeKey;
		unsigned short m_shapeTag;
	};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConvexShape : public hknpShape
{
public:
	hkRelArray<hkcdVertex> m_vertices;
	unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	struct Face;
	struct Face
	{
		unsigned short m_firstIndex;
		unsigned char m_numIndices;
		unsigned char m_minHalfAngle;
	};
	virtual void getSignedDistances(hknpShape::SdfQuery const & query, hknpShape::SdfContactPoint * contactsOut) const;
	hkRelArray<hkVector4f> m_planes;
	hkRelArray<hknpConvexPolytopeShape::Face> m_faces;
	hkRelArray<unsigned char> m_indices;
};
class hkcdDistancePointConvex
{
public:
private:
	friend void hknpConvexPolytopeShape::getSignedDistances(hknpShape::SdfQuery const & query, hknpShape::SdfContactPoint * contactsOut) const;
	static bool _hkcdPointConvex(hkVector4f const & point, hkVector4f const * __restrict planes, int numPlanes, hkSimdFloat32 const & maxDistanceSquared, int maxNumIterations, hkVector4f & pointOnSurface, hkVector4f & surfaceNormalOut, hkSimdFloat32 & signedDistanceOut, int & numIterationsOut);
public:
};

void hknpConvexPolytopeShape::getSignedDistances(hknpShape::SdfQuery const & query, hknpShape::SdfContactPoint * contactsOut) const
{
    for (int i = 0; i < query.m_numSpheres; i++)
    {
        const hkVector4f* planes = m_planes.begin();
        hknpShape::SdfContactPoint* __restrict cp = &contactsOut[i];
        hkVector4f pos;
        hkSimdFloat32 distance;
        int numIterations;
        hkcdDistancePointConvex::_hkcdPointConvex(query.m_sphereCenters[i], planes, m_faces.getSize(), hkSimdFloat32::getConstant<HK_QUADREAL_MAX>(), 1, pos, cp->m_normal, distance, numIterations);
        cp->m_vertexId = (unsigned short)i;
        hkSimdFloat32 radius; radius.setFromFloat(query.m_spheresRadius);
        hkSimdFloat32 convexRadius; convexRadius.setFromFloat(m_convexRadius);
        distance = distance - (convexRadius - radius);
        hkVector4f t;
        t.setMul(radius, cp->m_normal);
        cp->m_position.setAdd(t, pos);
        cp->m_shapeKey = 0xffffffff;
        cp->m_shapeTag = 0xffff;
        distance.store<1>(&cp->m_distance);
    }
}
}   // namespace ns_hknpConvexPolytopeShape_getSignedDistances
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141655e00  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.cpp:942
namespace ns_hknpConvexPolytopeShape_checkConsistency {
class hknpConvexPolytopeShape
{
public:
    virtual void checkConsistency() const;
};

// src: PC_PDB_2019 0x141655e00
void hknpConvexPolytopeShape::checkConsistency() const
{
}
}   // namespace ns_hknpConvexPolytopeShape_checkConsistency

// @f4 0x141655e10  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.cpp:824
static inline int align16(int value)
{
    return (value + 15) & ~15;
}

int hknpConvexPolytopeShape_calcConvexPolytopeShapeSize(int first, int second, int third, int fourth)
{
    return align16(
          align16(((second + 3) >> 2) * 64)
        + align16((first >> 2) * 64)
        + align16(second * 4)
        + align16(third)
        + align16(fourth));
}

// @f4 0x141656e30  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.cpp:168
namespace ns_checkForDegenerateTriangles {
class hkSimdFloat32
{
public:
    static hkSimdFloat32 convert(const float& x)
    {
        hkSimdFloat32 r;
        r.m_real = _mm_shuffle_ps(_mm_load_ss(&x), _mm_load_ss(&x), 0);
        return r;
    }
    __m128 m_real;
};

class hkgpConvexHull
{
public:
    struct Vertex;
    struct Triangle;
    Triangle* getFirstTriangle() const;
    Triangle* getNext(const Triangle* t) const;
    Vertex* getVertex(const Triangle* t, int i) const;
    hkVector4f getPosition(const Vertex* v) const;
};

namespace hkcdTriangleUtil
{
    unsigned int isDegenerate(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkSimdFloat32& tolerance);
}

namespace {
// src: PC_PDB_2019 0x141656e30
bool checkForDegenerateTriangles(const hkgpConvexHull* hull)
{
    float tolerance = 1e-7f;
    hkSimdFloat32 tol = hkSimdFloat32::convert(tolerance);
    for (hkgpConvexHull::Triangle* t = hull->getFirstTriangle(); t; t = hull->getNext(t))
    {
        const hkVector4f v[3] = {
            hull->getPosition(hull->getVertex(t, 0)),
            hull->getPosition(hull->getVertex(t, 1)),
            hull->getPosition(hull->getVertex(t, 2)) };
        if (hkcdTriangleUtil::isDegenerate(v[0], v[1], v[2], tol))
            return true;
    }
    return false;
}
}
}   // namespace ns_checkForDegenerateTriangles

// @f4 0x141657790  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_unsigned_char_64_hkContainerHeapAllocator_dtor {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkInplaceArray_unsigned_char_64_hkContainerHeapAllocator_dtor(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_unsigned_char_64_hkContainerHeapAllocator_dtor

// @f4 0x1416577f0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpShapeMassProperties_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpShapeMassProperties_dtor

// @f4 0x141657850  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkgpConvexHull_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkgpConvexHull_dtor

// @f4 0x1416578c0  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkgpConvexHull_operator_assign {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x1416578c0
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkgpConvexHull_operator_assign

// @f4 0x1416579a0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_unsigned_char_setSize_hknpConvexPolytopeShape {
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1416579a0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_unsigned_char_setSize_hknpConvexPolytopeShape

// @f4 0x141657a30  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.inl:24
namespace ns_hknpConvexPolytopeShape_allocateConvexPolytopeShape {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hknpConvexPolytopeShape_calcConvexPolytopeShapeSize(void);

void hknpConvexPolytopeShape_allocateConvexPolytopeShape(uint64_t numVertices,uint64_t numFaces,uint64_t numIndices,uint64_t sizeOfBaseClass,uint32_t * shapeSizeOut)
{
  uint32_t calcConvexPolytopeShapeSize;
  int64_t value2;

  calcConvexPolytopeShapeSize = (uint32_t)hknpConvexPolytopeShape_calcConvexPolytopeShapeSize();
  *shapeSizeOut = calcConvexPolytopeShapeSize;
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value2 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value2 + 0x58)), (uint64_t)(*shapeSizeOut));
  return;
}
}   // namespace ns_hknpConvexPolytopeShape_allocateConvexPolytopeShape

// @f4 0x141657b00  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.cpp:770
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConvexPolytopeShapeUtils_findBestFaceFromSingleVertex {
#define HK_DISABLE_MATH_CONSTRUCTORS


namespace hknpConvexPolytopeShapeUtils
{
    int findBestFaceFromSingleVertex(
        const hknpConvexPolytopeShape::Face* faceInfo,
        int numFaces,
        const unsigned char* indices,
        const hkVector4f* vertices,
        const hkVector4f* planes,
        int vertIndex,
        const hkVector4f& normal,
        int fallbackFaceId);
}

// src: PC_PDB_2019 0x141657b00
int hknpConvexPolytopeShapeUtils::findBestFaceFromSingleVertex(
    const hknpConvexPolytopeShape::Face* faceInfo,
    int numFaces,
    const unsigned char* indices,
    const hkVector4f* vertices,
    const hkVector4f* planes,
    int vertIndex,
    const hkVector4f& normal,
    int fallbackFaceId)
{
    hkSimdFloat32 bestFaceDot = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    hkSimdFloat32 bestEdgeDot = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    int bestFaceId = fallbackFaceId;

    for (int i = 0; i < numFaces; ++i)
    {
        const int numIndices = faceInfo[i].m_numIndices;
        int prevIdx = numIndices - 1;
        for (int j = 0; j < numIndices; prevIdx = j++)
        {
            hkVector4f edge;
            if (indices[prevIdx] == vertIndex)
            {
                edge.setSub(vertices[indices[prevIdx]], vertices[indices[j]]);
            }
            else if (indices[j] == vertIndex)
            {
                edge.setSub(vertices[indices[j]], vertices[indices[prevIdx]]);
            }
            else
            {
                continue;
            }

            edge.normalize<3, HK_ACC_FULL, HK_SQRT_SET_ZERO>();
            hkSimdFloat32 edgeDot = edge.dot<3>(normal);

            if (edgeDot.isEqual(bestEdgeDot))
            {
                hkSimdFloat32 faceDot = normal.dot<3>(planes[i]);
                if (faceDot.isGreater(bestFaceDot))
                {
                    bestFaceDot = faceDot;
                    bestFaceId = i;
                }
            }
            else if (edgeDot.isLess(bestEdgeDot))
            {
                bestEdgeDot = edgeDot;
                bestFaceDot = normal.dot<3>(planes[i]);
                bestFaceId = i;
            }
        }
        indices += numIndices;
    }

    return bestFaceId;
}
}   // namespace ns_hknpConvexPolytopeShapeUtils_findBestFaceFromSingleVertex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141657cd0  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.cpp:729
namespace ns_hknpConvexPolytopeShapeUtils_findBestFaceFromTwoVertices {

namespace hknpConvexPolytopeShapeUtils
{
// src: PC_PDB_2019 0x141657cd0
int findBestFaceFromTwoVertices(const hknpConvexPolytopeShape::Face* faceInfo, int numFaces,
                                const hkUint8* indices, const hkVector4f* vertices, const hkVector4f* planes,
                                int indexA, int indexB, const hkVector4f& normal, int fallbackFaceId)
{
    int foundPlanes[2];
    int numMatchingFaces = 0;
    for (int faceIndex = 0; faceIndex < numFaces; ++faceIndex) {
        bool containsA = false;
        bool containsB = false;
        for (int i = 0; i < faceInfo[faceIndex].m_numIndices; ++i) {
            const int vertex = *indices;
            if (vertex == indexA) {
                containsA = true;
            }
            if (vertex == indexB) {
                containsB = true;
            }
            ++indices;
        }
        if (containsA && containsB) {
            foundPlanes[numMatchingFaces++] = faceIndex;
            if (numMatchingFaces == 2) {
                break;
            }
        }
    }

    if (numMatchingFaces == 0) {
        return fallbackFaceId;
    }
    if (numMatchingFaces == 2 && planes[foundPlanes[1]].dot<3>(normal) > planes[foundPlanes[0]].dot<3>(normal)) {
        return foundPlanes[1];
    }
    return foundPlanes[0];
}
} // namespace hknpConvexPolytopeShapeUtils
}   // namespace ns_hknpConvexPolytopeShapeUtils_findBestFaceFromTwoVertices

// @f4 0x141657ee0  Havok/physics/physics/collide/shape/convex/polytope/hknpConvexPolytopeShape.cpp:838
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConvexPolytopeShapeEx_getSupportingFaceFromNormal {
#define HK_DISABLE_MATH_CONSTRUCTORS

// The HK_QUADINT_0123 row of Havok's g_intVectorConstants (what hkIntVector::getConstant<HK_QUADINT_0123>() reads);
// the shared map has no name for the table, so the row is declared by its address.
extern const hkIntVector g_intVectorConstants_5_0;   // the 0,1,2,3 row of the int-vector constant table (no map name)

class hkRefCountedProperties;

template <typename T>
class hkRelArray
{
public:
    const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

    int getSize() const
    {
        return m_size;
    }

private:
    hkUint16 m_size;
    hkUint16 m_offset;
};



class hknpConvexPolytopeShape : public hknpConvexShape
{
protected:
    hkRelArray<hkVector4f> planes;      // name is a guess: one plane per face
    hkRelArray<hkUint32> faces;         // name and element type are guesses; only the size is read
};

namespace
{
    class hknpConvexPolytopeShapeEx : public hknpConvexPolytopeShape
    {
    public:
        int getSupportingFaceFromNormal(hkVector4f const& normal) const;
    };

    // src: PC_PDB_2019 0x141657ee0
    int hknpConvexPolytopeShapeEx::getSupportingFaceFromNormal(hkVector4f const& normal) const
    {
        const hkVector4f* planeData = planes.begin();
        const int lastBlock = faces.getSize() - 4;

        hkVector4f negNormal;
        negNormal.setNeg<4>(normal);

        // The last four planes seed the search; the loop then scans the planes four at a time.
        hkIntVector indices = g_intVectorConstants_5_0;
        hkIntVector step;
        step.setAll(4);
        hkIntVector bestIndices;
        bestIndices.setAll(lastBlock);
        bestIndices.setAddS32(bestIndices, indices);

        hkVector4f bestDots;
        hkVector4UtilImpl<hkFloat32>::dot3_1vs4(negNormal, planeData[lastBlock], planeData[lastBlock + 1],
            planeData[lastBlock + 2], planeData[lastBlock + 3], bestDots);

        for (int i = 0; i < lastBlock; i += 4, planeData += 4)
        {
            hkVector4f dots;
            hkVector4UtilImpl<hkFloat32>::dot3_1vs4(negNormal, planeData[0], planeData[1], planeData[2], planeData[3], dots);
            const hkVector4fComparison isBetter = bestDots.less(dots);
            bestDots.setSelect(isBetter, dots, bestDots);
            bestIndices.setSelect(isBetter, indices, bestIndices);
            indices.setAddS32(indices, step);
        }

        return bestIndices.getFirstComponentAtVectorMax(bestDots);
    }
}
}   // namespace ns_hknpConvexPolytopeShapeEx_getSupportingFaceFromNormal
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416580c0  Havok/geometry/internal/algorithms/distance/hkcdDistancePointConvex.inl:32
struct Data16 {
    __m128 unk00;
};

struct Locals {
    Data16 output;
    Data16 data;
};

extern Data16 g_vectorfConstants_33_m128_f32_0;

extern void hkcdDistancePointConvex_hkcdPointConvex(void* first, void* second, void* third,
                          const Data16* data, int count,
                          void* fourth, void* fifth, void* sixth,
                          Data16* output);

void hkcdDistancePointConvex_hkcdPointConvexApprox(void* first, void* second, void* third, void* fourth,
                   void* fifth, void* sixth)
{
    Locals locals;
    locals.data.unk00 = g_vectorfConstants_33_m128_f32_0.unk00;
    hkcdDistancePointConvex_hkcdPointConvex(first, second, third, &locals.data, 1, fourth, fifth, sixth, &locals.output);
}

// @f4 0x141658170  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hknpShapeMassProperties_setAndDontIncrementRefCount {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141658170
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpShapeMassProperties_setAndDontIncrementRefCount

// @f4 0x1416581e0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkgpConvexHull_setAndDontIncrementRefCount {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1416581e0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkgpConvexHull_setAndDontIncrementRefCount

// @f4 0x141658250  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_setSize_hknpConvexPolytopeShape {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141658250
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_setSize_hknpConvexPolytopeShape
