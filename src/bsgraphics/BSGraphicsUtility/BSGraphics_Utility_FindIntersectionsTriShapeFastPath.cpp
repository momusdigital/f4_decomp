#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#include "NiAVObject.h"
#include "NiTransform.h"
#include "NiPoint2.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSFixedString.h"
#include <emmintrin.h>
#include <string.h>
#include "types/NiProperty.h"
#include "types/NiNode.h"
#include "types/BSGeometry.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/ScrapHeap.h"

// The aliases, triangle and texture types, and unbound helper names are ours.
// The target uses the six recorded local names. Other local names are ours.
typedef unsigned char Byte;
typedef unsigned short Half;
typedef unsigned __int64 VertexDesc;
typedef __m128 Vector;

extern const Vector DirectX_g_XMMask3, DirectX_g_XMInfinity, DirectX_g_XMQNaN;
extern const Vector xmm_40000000400000004000000040000000, xmm_3f8000003f8000003f8000003f800000, xmm_437f0000437f0000437f0000437f0000, DirectX_g_XMOne;
#ifndef NDEBUG
#define NDEBUG
#endif
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
using DirectX::PackedVector::XMConvertHalfToFloat;

// Q14: Keep the point loads and stores in helpers. Copy the record coordinates one at a time.
static inline Vector loadPoint(const NiPoint3& point) {
    return DirectX::XMLoadFloat3(reinterpret_cast<const DirectX::XMFLOAT3 *>(&point));
}

static inline void storePoint(NiPoint3 &dest, const NiPoint3 &point) {
    dest.x = point.x;
    dest.y = point.y;
    dest.z = point.z;
}

static inline void storePoint(NiPoint3& r, Vector v) {
    DirectX::XMStoreFloat3(reinterpret_cast<DirectX::XMFLOAT3 *>(&r), v);
}

static inline void storePoint(DirectX::XMFLOAT2 &point, const Vector &v) {
    _mm_store_ss(&point.x, v);
    _mm_store_ss(&point.y, _mm_shuffle_ps(v, v, 0x55));
}

// Q14: Pass the forward rotation input by value and the inverse input by reference.
static inline NiPoint3 rotatePoint(const NiMatrix3 &rotation, NiPoint3 point) {
    return rotation * point;
}

static inline NiPoint3 inverseRotate(const NiMatrix3& rotation, const NiPoint3& v) {
    const NiPoint4* rows = rotation.m_pEntry;
    NiPoint3 result;
    result.x = rows[0].v.x * v.x + rows[0].v.y * v.y + rows[0].v.z * v.z;
    result.y = rows[1].v.x * v.x + rows[1].v.y * v.y + rows[1].v.z * v.z;
    result.z = rows[2].v.x * v.x + rows[2].v.y * v.y + rows[2].v.z * v.z;
    return result;
}

static inline unsigned vertexStream(VertexDesc desc, VertexDesc mask) {
    if (desc & mask)
        return 0;
    return (desc & (mask << 10)) ? 1u : ~0u;
}

class BSShaderProperty : public NiProperty {
public:
    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    // Q14: Test the masked flags with an unsigned greater-than comparison.
    bool doubleSided() const { return (ulFlags & 0x1000000000ULL) > 0; }
};
namespace BSSkin { class Instance; }

static inline Vector unpackNormal(unsigned packed, Vector scale, Vector bias) {
    const Byte* component = reinterpret_cast<const Byte*>(&packed);
    Vector values = DirectX::XMVectorSet(float(component[0]), float(component[1]),
                                         float(component[2]), float(component[3]));
    values = DirectX::XMVectorMultiply(values, scale);
    values = DirectX::XMVectorMultiply(values, xmm_40000000400000004000000040000000);
    return DirectX::XMVectorSubtract(values, bias);
}

// Q14: Write the two converted halves and two zeros through a float pointer.
struct HalfTexCoord {
    Half s, t;
    Vector load() const {
        Vector v;
        reinterpret_cast<float *>(&v)[0] = XMConvertHalfToFloat(s);
        reinterpret_cast<float *>(&v)[1] = XMConvertHalfToFloat(t);
        reinterpret_cast<float *>(&v)[2] = 0;
        reinterpret_cast<float *>(&v)[3] = 0;
        return v;
    }
};

// src: PC_PDB_2019. Results includes the inherited array fields.
class NiPick {
public:
    class Record {
    public:
        NiPointer<NiAVObject> m_spObject;
        NiPoint3 m_intersect, m_normal;
        float m_fDistance;
        NiPoint2 m_texture;
        NiPointer<NiNode> m_spProxyParent;
        unsigned short m_usTriangleIndex;
    };
    class Results {
    public:
        void *vtable;
        Record **m_pBase;
        unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
        unsigned m_uiValidResults;
        Record *AddNew(NiAVObject *);
    };
    unsigned m_ePickType, m_eSortType, m_eIntersectType, m_eCoordinateType;
    bool m_bFrontOnly, m_bObserveAppCullFlag;
    NiPointer<NiAVObject> m_spRoot;
    Results m_pickResults;
    Record *m_pLastAddedRecord;
    bool m_bReturnTexture, m_bReturnNormal, m_bReturnSmoothNormal, m_bReturnColor;
};

namespace BSGraphics {
class DynamicTriShape;
class TriShapeDataAccess {
public:
    void *pQuery, *pBuffer, *pVB, *pIB;
    unsigned uiVBSize;
    Byte *pData;
    Half *pIndices;
    const Half *indexData() const {
        return pQuery ? reinterpret_cast<const Half *>(pData + uiVBSize) : pIndices;
    }
};
class Renderer {
public:
    TriShapeDataAccess *GetTriShapeDataAccess(void *, bool); // Static shape access
    TriShapeDataAccess *GetDynamicTriShapeStaticDataAccess(DynamicTriShape *, bool);
    void ReleaseTriShapeDataAccess(TriShapeDataAccess *);
};
extern Renderer gRenderer;
}

extern NiPoint2 NiPoint2_ZERO;

// Q14: Name the XYZ mask and both products. Reuse the first shuffles for the second pair.
static inline Vector cross3(Vector a, Vector b) {
    Vector xyzMask = DirectX_g_XMMask3;
    Vector ayzx = _mm_shuffle_ps(a, a, 0xc9), bzxy = _mm_shuffle_ps(b, b, 0xd2);
    Vector first = DirectX::XMVectorMultiply(ayzx, bzxy);
    Vector azxy = _mm_shuffle_ps(ayzx, ayzx, 0xc9), byzx = _mm_shuffle_ps(bzxy, bzxy, 0xd2);
    Vector second = DirectX::XMVectorMultiply(azxy, byzx);
    return _mm_and_ps(_mm_sub_ps(first, second), xyzMask);
}

// Q14: Wrap the dot product. Square with SSE, add X, Z, Y and splat before the square root.
static inline Vector dot3(Vector a, Vector b) {
    return DirectX::XMVector3Dot(a, b);
}

static inline Vector length3(Vector a) {
    Vector p = _mm_mul_ps(a, a), zy = _mm_shuffle_ps(p, p, 0x66);
    p = _mm_add_ss(p, zy);
    zy = _mm_shuffle_ps(zy, zy, 0x55);
    p = _mm_add_ss(p, zy);
    return DirectX::XMVectorSqrt(DirectX::XMVectorSplatX(p));
}

// Q14: Use separate square and length arguments, then mask zero and select for infinity.
static inline Vector unit3(const Vector &v, const Vector &square, const Vector &length) {
    Vector finite = DirectX::XMVectorNotEqual(square, DirectX_g_XMInfinity);
    Vector mask = DirectX::XMVectorNotEqual(DirectX::XMVectorZero(), length);
    Vector result = DirectX::XMVectorDivide(v, length);
    result = DirectX::XMVectorAndInt(result, mask);
    return DirectX::XMVectorSelect(DirectX_g_XMQNaN, result, finite);
}

static inline Vector normalize3(const Vector &v) {
    Vector square = dot3(v, v);
    Vector length = _mm_sqrt_ps(square);
    return unit3(v, square, length);
}

// Q14: Expose the packed half conversion through the four-lane load helper.
static inline Vector loadHalf4(const Half *p) {
    return DirectX::PackedVector::XMLoadHalf4(reinterpret_cast<const DirectX::PackedVector::XMHALF4 *>(p));
}

static inline Vector packXYZ(Vector x, Vector y, Vector z) {
    return _mm_shuffle_ps(_mm_unpacklo_ps(x, y), _mm_unpacklo_ps(z, _mm_setzero_ps()), 0x44);
}

static inline bool firstLaneSet(__m128 mask) {
    return _mm_cvtsi128_si32(_mm_castps_si128(mask)) != 0;
}

static inline __m128 either(__m128 a, __m128 b) {
    return DirectX::XMVectorOrInt(a, b);
}

// Q14: Inline the triangle test. Keep the lane and mask helpers and broadcast the scaled distance.
static __forceinline bool intersectTriangle(const __m128 &origin, const __m128 &direction,
                                              const __m128 &v0, const __m128 &v1, const __m128 &v2,
                                              bool cullBackFaces, __m128 &hit, float &distance,
                                              float &baryU, float &baryV) {
    __m128 edge1 = DirectX::XMVectorSubtract(v1, v0);
    __m128 edge2 = DirectX::XMVectorSubtract(v2, v0);
    __m128 p = cross3(direction, edge2);
    __m128 det = dot3(edge1, p);
    __m128 zero = _mm_setzero_ps();
    __m128 u, v, t;
    if (DirectX::XMVectorGetX(det) >= 0.00001f) {
        __m128 s = DirectX::XMVectorSubtract(origin, v0);
        u = dot3(s, p);
        if (firstLaneSet(either(DirectX::XMVectorLess(u, zero), DirectX::XMVectorLess(det, u))))
            return false;
        __m128 q = cross3(s, edge1);
        v = dot3(direction, q);
        if (firstLaneSet(either(DirectX::XMVectorLess(v, zero), DirectX::XMVectorGreater(DirectX::XMVectorAdd(u, v), det))))
            return false;
        t = dot3(edge2, q);
        if (firstLaneSet(DirectX::XMVectorLess(t, zero)))
            return false;
    } else if (!(DirectX::XMVectorGetX(det) > -0.00001f) && !cullBackFaces) {
        __m128 s = DirectX::XMVectorSubtract(origin, v0);
        u = dot3(s, p);
        if (firstLaneSet(either(DirectX::XMVectorGreater(u, zero), DirectX::XMVectorGreater(det, u))))
            return false;
        __m128 q = cross3(s, edge1);
        v = dot3(direction, q);
        if (firstLaneSet(either(DirectX::XMVectorGreater(v, zero), DirectX::XMVectorLess(DirectX::XMVectorAdd(u, v), det))))
            return false;
        t = dot3(edge2, q);
        if (firstLaneSet(DirectX::XMVectorGreater(t, zero)))
            return false;
    } else {
        return false;
    }
    __m128 inverse = DirectX::XMVectorDivide(DirectX_g_XMOne, det);
    t = DirectX::XMVectorMultiply(t, inverse);
    baryU = _mm_cvtss_f32(DirectX::XMVectorMultiply(u, inverse));
    baryV = _mm_cvtss_f32(DirectX::XMVectorMultiply(v, inverse));
    distance = DirectX::XMVectorGetX(t);
    hit = DirectX::XMVectorAdd(DirectX::XMVectorMultiply(direction, _mm_shuffle_ps(t, t, 0)), origin);
    return true;
}

// Q14: Normalize all three decoded vectors together with reference outputs.
static inline void normalizeNormals(const Vector &na, const Vector &nb, const Vector &nc,
                                    Vector &naUnit, Vector &nbUnit, Vector &ncUnit) {
    Vector aa = dot3(na, na);
    Vector lenA = _mm_sqrt_ps(aa);
    naUnit = unit3(na, aa, lenA);
    Vector bb = dot3(nb, nb);
    Vector lenB = _mm_sqrt_ps(bb);
    nbUnit = unit3(nb, bb, lenB);
    Vector cc = dot3(nc, nc);
    Vector lenC = _mm_sqrt_ps(cc);
    ncUnit = unit3(nc, cc, lenC);
}

// Q14: Inline the blend, load bias before scale, and accumulate the three broadcasts in place.
static __forceinline Vector smoothNormal(const Byte *normals, unsigned normalStride,
                                         unsigned ia, unsigned ib, unsigned ic,
                                         float weightB, float weightC) {
    Vector naUnit, nbUnit, ncUnit;
    Vector bias = xmm_3f8000003f8000003f8000003f800000;
    Vector byteScale = DirectX::XMVectorDivide(DirectX_g_XMOne, xmm_437f0000437f0000437f0000437f0000);
    unsigned packedA = *reinterpret_cast<const unsigned*>(normals + ia * normalStride);
    Vector na = unpackNormal(packedA, byteScale, bias);
    unsigned packedB = *reinterpret_cast<const unsigned*>(normals + ib * normalStride);
    Vector nb = unpackNormal(packedB, byteScale, bias);
    unsigned packedC = *reinterpret_cast<const unsigned*>(normals + ic * normalStride);
    Vector nc = unpackNormal(packedC, byteScale, bias);
    normalizeNormals(na, nb, nc, naUnit, nbUnit, ncUnit);
    Vector n = _mm_mul_ps(naUnit, _mm_set1_ps(1.f - (weightB + weightC)));
    n = _mm_add_ps(n, _mm_mul_ps(nbUnit, _mm_set1_ps(weightB)));
    n = _mm_add_ps(n, _mm_mul_ps(ncUnit, _mm_set1_ps(weightC)));
    return normalize3(n);
}

// Q14: Name both face edges and split the face dot product from the square root.
static inline Vector normalizeSquared(const Vector &v, const Vector &square) {
    Vector length = _mm_sqrt_ps(square);
    return unit3(v, square, length);
}

static inline Vector normalizeFace(const Vector &n) {
    return normalizeSquared(n, dot3(n, n));
}
struct TriangleFace {
    Vector a, b, c;
    Vector normal() const {
        Vector ab = DirectX::XMVectorSubtract(b, a);
        Vector ac = DirectX::XMVectorSubtract(c, a);
        return normalizeFace(cross3(ab, ac));
    }
};

namespace BSGraphics {
namespace Utility {
// src: PC_PDB_2019 0x141d28ca0
bool FindIntersectionsTriShapeFastPath(const NiPoint3 &aOrigin, const NiPoint3 &aDir,
                                       NiPick &aPick, BSTriShape *apTriShape) {
    bool found = false;
    if (apTriShape->pRendererData) {
        VertexDesc desc = apTriShape->GetVertexDesc();
        const VertexDesc precisionMask = 0x40100000000000ULL;
        // Q14: Keep the masked precision and the integer choice before the full-width test.
        VertexDesc precision = desc & precisionMask;
        int positionSource;
        if (precision == precisionMask || precision == 0)
            positionSource = 1;
        else
            positionSource = 0;
        bool full = positionSource == 1;
        unsigned componentSize = full ? 4 : 2;
        const Half *halves = 0;
        const float *floats = 0;
        // Q14: Read the stored descriptor once here and keep the static stride apart from the normal stride.
        const VertexDesc attributes = apTriShape->uiVertexDesc;
        unsigned normalOff = unsigned(attributes >> 14) & 60;
        unsigned normalStream = vertexStream(desc, 0x800000000000ULL);
        unsigned uvOff = unsigned(attributes >> 6) & 60;
        unsigned uvStream = vertexStream(desc, 0x200000000000ULL);
        unsigned normalStride = unsigned(attributes << 2) & 60;
        unsigned vertexBytes = normalStride;
        const Byte *normals;
        const Byte *uvs = 0;
        const Half *indices = 0;
        unsigned stride;
        TriShapeDataAccess *view;
        BSDynamicTriShape *dynamic = 0;
        if (apTriShape->ucType == 4) {
            dynamic = static_cast<BSDynamicTriShape *>(apTriShape);
            DynamicTriShape *renderer = static_cast<DynamicTriShape *>(dynamic->pRendererData);
            size_t bytes = dynamic->uiDynamicDataSize;
            Byte *copy = static_cast<Byte *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(bytes, 8));
            if (full) {
                floats = reinterpret_cast<const float *>(copy);
                memcpy_s(copy, bytes, dynamic->LockDynamicDataForRead(), bytes);
            } else {
                halves = reinterpret_cast<const Half *>(copy);
                memcpy_s(copy, bytes, dynamic->LockDynamicDataForRead(), bytes);
            }
            dynamic->UnlockDynamicData();
            stride = (unsigned(apTriShape->uiVertexDesc >> 2) & 60) / componentSize;
            view = gRenderer.GetDynamicTriShapeStaticDataAccess(renderer, true);
            if (normalStream == 0)
                normals = view->pData + normalOff;
            else if (normalStream == 1) {
                normals = copy + normalOff;
                normalStride = unsigned(apTriShape->uiVertexDesc >> 2) & 60;
            } else
                normals = 0;
            indices = view->indexData();
        } else {
            view = gRenderer.GetTriShapeDataAccess(apTriShape->pRendererData, true);
            // Q14: Name the static vertex base before selecting streams.
            const Byte *vertices = view->pData;
            if (full)
                floats = reinterpret_cast<const float *>(vertices);
            else
                halves = reinterpret_cast<const Half *>(vertices);
            normals = normalStream != ~0u ? vertices + normalOff : 0;
            indices = view->indexData();
            uvs = uvStream != ~0u ? vertices + uvOff : 0;
            stride = (unsigned(apTriShape->uiVertexDesc << 2) & 60) / componentSize;
        }
        if ((halves || floats) && indices) {
            const NiTransform &world = apTriShape->m_kWorld;
            // Q14: Copy the origin, subtract by component, then compute the reciprocal and scale in place.
            const NiMatrix3 &rotation = world.m_Rotate;
            NiPoint3 delta = aOrigin;
            delta.x -= world.m_Translate.x;
            delta.y -= world.m_Translate.y;
            delta.z -= world.m_Translate.z;
            float inverseScale = 1.f / world.m_fScale;
            NiPoint3 kModelOrigin = inverseRotate(rotation, delta);
            kModelOrigin *= inverseScale;
            NiPoint3 kModelDir = inverseRotate(rotation, aDir);
            kModelDir *= inverseScale;
            Vector start = loadPoint(kModelOrigin);
            Vector ray = loadPoint(kModelDir);
            unsigned count = apTriShape->TriangleCount;
            for (unsigned tri = 0; tri < count; ++tri) {
                unsigned ia = indices[3 * tri], ib = indices[3 * tri + 1],
                         ic = indices[3 * tri + 2];
                // Q14: Bind all three vertex references before the precision branch.
                TriangleFace face;
                Vector &a = face.a;
                Vector &b = face.b;
                Vector &c = face.c;
                if (full) {
                    a = _mm_loadu_ps(floats + ia * stride);
                    b = _mm_loadu_ps(floats + ib * stride);
                    c = _mm_loadu_ps(floats + ic * stride);
                } else {
                    a = loadHalf4(halves + ia * stride);
                    b = loadHalf4(halves + ib * stride);
                    c = loadHalf4(halves + ic * stride);
                }
                // Q14: Name the property before the downcast.
                NiProperty *property = apTriShape->spProperties[1];
                BSShaderProperty *shader = static_cast<BSShaderProperty *>(property);
                bool cull = (!shader || !shader->doubleSided()) && aPick.m_bFrontOnly;
                Vector hit;
                float distance, weightB, weightC;
                if (!intersectTriangle(start, ray, a, b, c, cull, hit, distance, weightB, weightC))
                    continue;
                found = true;
                NiPick::Record *record = aPick.m_pickResults.AddNew(apTriShape);
                NiPoint3 kIntersect;
                storePoint(kIntersect, hit);
                if (aPick.m_eCoordinateType == 1) {
                    // Q14: Scale the rotation result in place before adding translation.
                    NiPoint3 rotated = rotatePoint(rotation, kIntersect);
                    rotated *= world.m_fScale;
                    kIntersect = rotated + world.m_Translate;
                }
                storePoint(record->m_intersect, kIntersect);
                record->m_usTriangleIndex = static_cast<Half>(tri);
                record->m_fDistance = distance;
                if (aPick.m_bReturnNormal) {
                    NiPoint3 kNormal;
                    if (aPick.m_bReturnSmoothNormal && normals) {
                        Vector n = smoothNormal(normals, normalStride, ia, ib, ic, weightB, weightC);
                        storePoint(kNormal, n);
                    } else
                        storePoint(kNormal, face.normal());
                    if (aPick.m_eCoordinateType == 1) {
                        kNormal = rotatePoint(rotation, kNormal);
                    }
                    storePoint(record->m_normal, kNormal);
                } else {
                    record->m_normal.x = NiPoint3::ZERO.x;
                    record->m_normal.y = NiPoint3::ZERO.y;
                    record->m_normal.z = NiPoint3::ZERO.z;
                }
                if (aPick.m_bReturnTexture && uvs) {
                    Vector fromB = DirectX::XMVectorSubtract(a, b), fromC = DirectX::XMVectorSubtract(a, c);
                    Vector ap = DirectX::XMVectorSubtract(a, hit), bp = DirectX::XMVectorSubtract(b, hit),
                           cp = DirectX::XMVectorSubtract(c, hit);
                    Vector total = cross3(fromB, fromC);
                    Vector x = cross3(bp, cp), y = cross3(cp, ap), z = cross3(ap, bp);
                    Vector invArea = DirectX::XMVectorDivide(DirectX_g_XMOne, length3(total));
                    // Q14: Evaluate lengths and signs in Y, X, Z order and pack both in X, Y, Z order.
                    Vector areaY = length3(y);
                    Vector areaX = length3(x);
                    Vector areaZ = length3(z);
                    Vector areas = packXYZ(areaX, areaY, areaZ);
                    Vector signY = dot3(y, total);
                    Vector signX = dot3(x, total);
                    Vector signZ = dot3(z, total);
                    Vector signedArea = packXYZ(signX, signY, signZ);
                    Vector orientation = DirectX::XMVectorDivide(
                        signedArea, DirectX::XMVectorMax(
                            DirectX::XMVectorSubtract(_mm_setzero_ps(), signedArea), signedArea));
                    // Q14: Use SSE for the weights and the nested texture sum after the vector division.
                    Vector weights = _mm_mul_ps(_mm_mul_ps(areas, invArea), orientation);
                    Vector
                        ta = reinterpret_cast<const HalfTexCoord *>(uvs + ia * vertexBytes)->load(),
                        tb = reinterpret_cast<const HalfTexCoord *>(uvs + ib * vertexBytes)->load(),
                        tc = reinterpret_cast<const HalfTexCoord *>(uvs + ic * vertexBytes)->load();
                    Vector tex = _mm_add_ps(
                        _mm_add_ps(_mm_mul_ps(ta, _mm_shuffle_ps(weights, weights, 0)),
                                   _mm_mul_ps(tb, _mm_shuffle_ps(weights, weights, 0x55))),
                        _mm_mul_ps(tc, _mm_shuffle_ps(weights, weights, 0xaa)));
                    // Q14: Use two scalar stores via a const vector reference, then construct the texture point.
                    DirectX::XMFLOAT2 fuv;
                    storePoint(fuv, tex);
                    NiPoint2 kuv(fuv.x, fuv.y);
                    record->m_texture = kuv;
                } else
                    record->m_texture = NiPoint2_ZERO;
                if (aPick.m_ePickType == 1 && aPick.m_eSortType == 1) {
                    if (dynamic)
                        dynamic->UnlockDynamicData();
                    gRenderer.ReleaseTriShapeDataAccess(view);
                    return true;
                }
            }
        }
        gRenderer.ReleaseTriShapeDataAccess(view);
        if (apTriShape->ucType == 4) {
            if (halves)
                MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(const_cast<Half *>(halves));
            else if (floats)
                MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(const_cast<float *>(floats));
        }
    }
    return found;
}
}
}
