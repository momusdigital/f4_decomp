// Functions of bshavok/hknpBackfaceCollisionModifier in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/Vector4.h"
#include "hknpCollisionTypes.h"
#include "shared/hkFixedInplaceArray.h"
#include "fields/hknpManifold.h"
#include "types/hknpBackfaceCollisionModifier.h"

// @f4 0x141dd7130  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpBackfaceCollisionModifier(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}

// @f4 0x141dd7160  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:691
// Clears the sign bit of each of the four lanes (absolute value of four floats held as integers).
__m128i hkMath_quadFabs_hknpBackfaceCollisionModifier(__m128i a_value)
{
	return _mm_srli_epi32(_mm_slli_epi32(a_value, 1), 1);
}

// @f4 0x141dd7180  bshavok/hknpBackfaceCollisionModifier.cpp:57
extern "C" void hkVector4f_setRotatedDir_hkMatrix3f(void* out, void* a, void* b);

extern "C" void* hknpBackfaceCollisionModifier_GetDotProductAgainstShape(void* out, void* a, void* b, void* c)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(a) + 0x40;
    uint16_t off = *reinterpret_cast<uint16_t*>(p + 2);
    void* src = p + off;
    __m128 tmp;
    hkVector4f_setRotatedDir_hkMatrix3f(&tmp, b, src);
    __m128 v = _mm_mul_ps(*reinterpret_cast<__m128*>(c), tmp);
    __m128 x = _mm_shuffle_ps(v, v, 0x00);
    __m128 y = _mm_shuffle_ps(v, v, 0x55);
    __m128 z = _mm_shuffle_ps(v, v, 0xAA);
    __m128 r = _mm_add_ps(_mm_add_ps(y, x), z);
    *reinterpret_cast<__m128*>(out) = r;
    return out;
}

// @f4 0x141dd71f0  bshavok/hknpBackfaceCollisionModifier.cpp:70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBackfaceCollisionModifier_CheckBackface {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int { TRIANGLE = 4 };
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk {
    struct Cache;
};
template <class T> class hkBlockStream {
  public:
    class Writer;
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
  public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    class hkRefCountedProperties *m_properties;
    hkUint64 m_padding;
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &, hkAabb &) const;
    virtual hknpShapeSignals *getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
    virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *, int, hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int, hkVector4f &, int &) const;
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
    virtual int getSupportingFace(hkVector4f const &, hkVector4f const &, hkcdGsk::Cache const *, bool,
                                  unsigned int, hkVector4f &, int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                                          hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *, int, struct hknpShapeCollector *) const;
    enum { IS_COMPOSITE = 4, IS_QUAD = 0x1000 };
};

template <class T> struct hkRelArray {
    hkUint16 m_size, m_offset;
    T *begin() { return reinterpret_cast<T *>(hkAddByteOffset(this, m_offset)); }
    const T *begin() const { return reinterpret_cast<const T *>(hkAddByteOffset(this, m_offset)); }
};
class hkcdVertex : public hkVector4f {};
class hknpConvexShape : public hknpShape {
  public:
    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_paddingVertices[3];
};
class hknpConvexPolytopeShape : public hknpConvexShape {
  public:
    hkRelArray<hkVector4f> m_planes;
    struct Face;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};
class hknpTriangleShape : public hknpConvexPolytopeShape {
  public:
    __forceinline void setVertices(const hkVector4f *vertices) {
        hkVector4f ab, ac, plane;
        ab.setSub(vertices[1], vertices[0]);
        ac.setSub(vertices[2], vertices[0]);
        plane.setCross(ab, ac);
        // Normalize all four plane coefficients by the length of the three-component normal.
        const hkSimdFloat32 invLength = plane.lengthInverse<3>();
        plane.setPlaneConstant(vertices[0]);
        plane.mul(invLength);
        hkcdVertex *verts = m_vertices.begin();
        hkVector4f *planes = m_planes.begin();
        for (int i = 0; i < 4; ++i)
            static_cast<hkVector4f &>(verts[i]) = vertices[i];
        for (int i = 0; i < 4; ++i)
            verts[i].setInt24W(i);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }
};
struct hknpInplaceTriangleShape {
    __declspec(align(16)) hkUint8 m_buffer[240];
};
struct hknpCdBodyBase {
    const hknpBody *m_body;
    const struct hknpBodyQuality *m_quality;
    const struct hknpMotion *m_motion;
    const hknpShape *m_rootShape;
    const class hknpMaterial *m_material;
    unsigned m_shapeKey;
};
struct hknpCdBody : hknpCdBodyBase {
    const hknpShape *m_leafShape;
    const hkTransformf *m_transform;
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    void reset() {
        m_key = ~0u;
        m_size = 0;
    }
};
struct hknpShapeTagPathEntry {
    hkUint16 m_shapeTag;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
};

// The in-place constructor receives the triangle buffer and convex radius.
extern void hknpInplaceTriangleShape_ctor(hknpInplaceTriangleShape *self, float convexRadius);
extern bool hkMatrix3f_isApproximatelyEqualSimd(hkMatrix3f const *self, const hkMatrix3f &t, const hkSimdFloat32 &sZ);
extern void hkVector4f_setRotatedDir_hkMatrix3f(hkVector4f *self, const hkMatrix3f &a, const hkVector4f &b);

struct hknpShapeCollector {
    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    unsigned m_flags;
    const hknpShape *m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape *m_triangleShapePrototype;
    const hknpShape *m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10], m_trianglesFlags[10];
    float m_convexRadius;
    __declspec(align(16)) hkUint8 m_shapeBuffer[2048];
    int m_debugNumShapesStored;
    enum { TRANSFORM_IDENTITY = 1, ROTATION_IDENTITY = 4, SCALE_IDENTITY = 8, HAS_TRIANGLES = 16 };

    __forceinline void reset(const hkTransformf &transform) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_parentShapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_shapeTagPath.m_size = 0;
        m_flags = SCALE_IDENTITY;
        if (hkMatrix3f_isApproximatelyEqualSimd(&transform.getRotation(), hkMatrix3f::getIdentity(),
                          hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags |= ROTATION_IDENTITY;
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(),
                                                       hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
                m_flags |= TRANSFORM_IDENTITY;
        }
        for (int i = 0; i < 10; ++i)
            m_shapeTags[i] = 0xffff;
    }
    __forceinline const hknpShape *getShape() {
        if ((m_flags & HAS_TRIANGLES) && !m_shapeOut) {
            hknpTriangleShape *triangle = m_triangleShapePrototype;
            const hkUint16 flags = m_trianglesFlags[0];
            triangle->setVertices(m_vertices);
            triangle->m_flags = flags;
            triangle->m_convexRadius = m_convexRadius;
            triangle->m_userData = m_parentShape->m_userData;
            if (!(flags & hknpShape::IS_QUAD)) {
                // A triangle closes on its first vertex in the fourth slot.
                hkcdVertex *verts = triangle->m_vertices.begin();
                verts[3] = verts[0];
            }
            m_shapeOut = triangle;
            m_shapeTagOut = m_shapeTags[0];
        }
        return m_shapeOut;
    }
};
class hknpBackfaceCollisionModifier {
  public:
    static unsigned CheckBackface(const hknpCdBody *, const hkVector4f &, bool);
};

// src: PC_PDB_2019 0x141dd71f0
unsigned hknpBackfaceCollisionModifier::CheckBackface(const hknpCdBody *apCdBody,
                                                      const hkVector4f &arContactNorm, bool abFlip) {
    if (apCdBody) {
        const hknpShape *leafShape = apCdBody->m_leafShape;
        const hkTransformf *transform = apCdBody->m_transform;
        hknpShapeCollector leafShapeCollector;
        hknpInplaceTriangleShape prototype;
        leafShapeCollector.m_triangleShapePrototype =
            reinterpret_cast<hknpTriangleShape *>(prototype.m_buffer);
        leafShapeCollector.m_parentShapeKeyPath.reset();
        leafShapeCollector.m_shapeTagPath.m_size = 0;
        hknpInplaceTriangleShape_ctor(&prototype, 0.01f);
        if (!apCdBody->m_leafShape && apCdBody->m_rootShape &&
            (apCdBody->m_rootShape->m_flags & hknpShape::IS_COMPOSITE) && apCdBody->m_shapeKey != ~0u &&
            apCdBody->m_body) {
            leafShapeCollector.reset(apCdBody->m_body->m_transform);
            apCdBody->m_rootShape->getLeafShapes(&apCdBody->m_shapeKey, 1, &leafShapeCollector);
            leafShape = leafShapeCollector.getShape();
            transform = &leafShapeCollector.m_transformOut;
        }
        if (leafShape && leafShape->getType() == hknpShapeType::TRIANGLE && transform) {
            const hknpTriangleShape *triangle = static_cast<const hknpTriangleShape *>(leafShape);
            hkVector4f normal;
            hkVector4f_setRotatedDir_hkMatrix3f(&normal, transform->getRotation(), triangle->m_planes.begin()[0]);
            const hkSimdFloat32 dot = normal.dot<3>(arContactNorm);
            if (abFlip)
                return dot.isGreaterZero();
            return dot.isLessZero();
        }
    }
    return 0;
}
}   // namespace ns_hknpBackfaceCollisionModifier_CheckBackface
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dd75f0  bshavok/hknpBackfaceCollisionModifier.cpp:50
// src: PC_PDB_2019 0x141dd75f0



int hknpBackfaceCollisionModifier::getEnabledFunctions()
{
    return 2;
}

// @f4 0x141dd7600  bshavok/hknpBackfaceCollisionModifier.cpp:24
extern __m128 xmm_477fff00477fff00477fff00477fff00;
uint32_t hknpBackfaceCollisionModifier_CheckBackface(uint8_t *, uint8_t *, bool);

void hknpBackfaceCollisionModifier_manifoldProcessCallback(uint8_t *self,uint8_t *a1, uint8_t *sharedData,uint8_t *cdBodyA,uint8_t *cdBodyB, uint8_t *manifold)
{
    uint32_t *v1;
    int64_t collisionCache;
    uint32_t v3;
    int v4;
    __m128 v5;
    __m128 v6;

    if (((*(int64_t *)(cdBodyA + 0x20) == 0) || (*(char *)(*(int64_t *)(cdBodyA + 0x20) + 0x10) == '\0')) && ((*(int64_t *)(cdBodyB + 0x20) == 0 || (*(char *)(*(int64_t *)(cdBodyB + 0x20) + 0x10) == '\0')))) {
        v3 = hknpBackfaceCollisionModifier_CheckBackface(cdBodyA,(uint8_t *)(manifold + 0x10),true);
        if ((v3 == 0) && (v3 = hknpBackfaceCollisionModifier_CheckBackface(cdBodyB,(uint8_t *)(manifold + 0x10),false), v3 == 0)) {
            *(uint32_t *)(*(int64_t *)&((fields::hknpManifold *)manifold)->m_collisionCache + 0x24) = *(uint32_t *)(*(int64_t *)&((fields::hknpManifold *)manifold)->m_collisionCache + 0x24) & 0xfffffdff;
        }
        else {
            collisionCache = *(int64_t *)&((fields::hknpManifold *)manifold)->m_collisionCache;
            v6 = _mm_shuffle_ps(_mm_load_ss((float *)(manifold + 4)), _mm_load_ss((float *)(manifold + 4)), 0);
            v1 = (uint32_t *)(collisionCache + 0x24);
            *v1 = *v1 | 0x200;
            v5 = _mm_cmplt_ps(_mm_setzero_ps(), v6);
            v4 = _mm_movemask_ps(v5);
            if (v4 != 0) {
                v5 = _mm_mul_ps(*(__m128 *)(*(int64_t *)(sharedData + 0x18) + 0x60), v6);
                v5 = _mm_max_ps(v5, _mm_setzero_ps());
                v5 = _mm_min_ps(v5, xmm_477fff00477fff00477fff00477fff00);
                v5 = _mm_castsi128_ps(_mm_cvttps_epi32(v5));
                *(short *)(collisionCache + 0xc) = v5.m128_u16[0];
            }
        }
    }
    return;
}
