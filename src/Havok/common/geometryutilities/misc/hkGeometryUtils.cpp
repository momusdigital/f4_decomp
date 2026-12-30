// Functions of Havok/common/geometryutilities/misc/hkGeometryUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include "shared/HashSlot.h"
#include "shared/ValueBuffer.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "havok_base.h"
#include "shared/hkSignal.h"
#include "types/hkGeometryUtils.h"
#include "types/triInfo.h"

// @f4 0x14182f830  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1831
// src: hkMath_quadAsin_hkGeometryUtils (248 B, weak-key family 6068755f4a10a7ec, 5 open members; members differ only in the
// six polynomial constants, which sit in one 96-byte table per function).
//
// A four-lane evaluation: clamp the input against a shared limit, pick between the delta and the squared
// term with two comparison masks, evaluate a degree-six polynomial in Horner form, blend against sqrt, and
// put the sign lanes back.

extern "C"
{
    extern const __m128 hkMath_hkSse_signMask;   // sign mask
    extern const __m128 hkMath_hkSse_piOver2;   // offset added after the polynomial
    extern const __m128 hkMath_hkSse_floatOne;   // clamp limit
    extern const __m128 hkMath_hkSse_floatHalf;   // delta scale

    extern const __m128 linearLimit_hkGeometryUtils;   // c0, the first threshold
    extern const __m128 coeff4_hkGeometryUtils;   // c1
    extern const __m128 coeff3_hkGeometryUtils;   // c2
    extern const __m128 coeff2_hkGeometryUtils;   // c3
    extern const __m128 coeff1_hkGeometryUtils;   // c4
    extern const __m128 coeff0_hkGeometryUtils;   // c5
}

extern "C" __m128 hkMath_quadAsin_hkGeometryUtils(const __m128* apIn)
{
    const __m128 vSign = _mm_and_ps(*apIn, hkMath_hkSse_signMask);
    const __m128 vClamped = _mm_min_ps(hkMath_hkSse_floatOne, _mm_andnot_ps(hkMath_hkSse_signMask, *apIn));
    const __m128 vBelow = _mm_cmplt_ps(vClamped, linearLimit_hkGeometryUtils);
    const __m128 vDelta = _mm_mul_ps(_mm_sub_ps(hkMath_hkSse_floatOne, vClamped), hkMath_hkSse_floatHalf);
    const __m128 vOver = _mm_cmplt_ps(hkMath_hkSse_floatHalf, vClamped);
    const __m128 vRoot = _mm_or_ps(_mm_and_ps(_mm_sqrt_ps(vDelta), vOver),
                                   _mm_andnot_ps(vOver, vClamped));
    const __m128 vTerm = _mm_or_ps(_mm_and_ps(vOver, vDelta),
                                   _mm_andnot_ps(vOver, _mm_mul_ps(vClamped, vClamped)));

    __m128 vPoly = _mm_mul_ps(coeff4_hkGeometryUtils, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff3_hkGeometryUtils);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff2_hkGeometryUtils);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff1_hkGeometryUtils);
    vPoly = _mm_mul_ps(vPoly, vTerm);
    vPoly = _mm_add_ps(vPoly, coeff0_hkGeometryUtils);
    vPoly = _mm_mul_ps(vPoly, vTerm);

    vPoly = _mm_mul_ps(vPoly, vRoot);
    vPoly = _mm_add_ps(vPoly, vRoot);

    const __m128 vBlended = _mm_or_ps(_mm_and_ps(vOver, _mm_sub_ps(hkMath_hkSse_piOver2, _mm_add_ps(vPoly, vPoly))),
                                      _mm_andnot_ps(vOver, vPoly));
    const __m128 vResult = _mm_or_ps(_mm_and_ps(vBelow, vClamped),
                                     _mm_andnot_ps(vBelow, vBlended));

    return _mm_xor_ps(vResult, vSign);
}

// @f4 0x14182f9b0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:35
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryUtils_createGrid {
// src: rebuilt from the listing and PDB layouts (hkGeometryUtils.cpp is not in the SDK)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkGeometry;
class hkGeometryUtils;
class hkGeometryUtils
{
public:
    struct GridInput;
    struct GridInput
    {
        int m_numVertsX;   // 0x0
        int m_numVertsY;   // 0x4
        hkVector4f m_origin;   // 0x10
        hkVector4f m_stepX;   // 0x20
        hkVector4f m_stepY;   // 0x30
    };
    static void createGrid(hkGeometryUtils::GridInput const & input, hkGeometry * out, int defaultMaterial);   // the target
};
struct hkGeometry : public hkReferencedObject
{
    struct Triangle;
    struct Triangle
    {
        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
    };
    hkArray<hkVector4f,hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle,hkContainerHeapAllocator> m_triangles;   // 0x20
};


void hkGeometryUtils::createGrid(const hkGeometryUtils::GridInput& input, hkGeometry* out, int defaultMaterial)
{
    hkVector4f posX = input.m_origin;
    const int baseVertex = out->m_vertices.getSize();
    out->m_vertices.reserve(baseVertex + input.m_numVertsX * input.m_numVertsY);
    out->m_triangles.reserve(out->m_triangles.getSize() + 2 * (input.m_numVertsY - 1) * (input.m_numVertsX - 1));

    for (int x = 0; x < input.m_numVertsX; x++)
    {
        hkVector4f pos = posX;
        for (int y = 0; y < input.m_numVertsY; y++)
        {
            *out->m_vertices.expandByUnchecked(1) = pos;
            if (x > 0 && y > 0)
            {
                const int numY = input.m_numVertsY;
                const int idx = baseVertex + x * numY + y;
                hkGeometry::Triangle* t0 = out->m_triangles.expandByUnchecked(1);
                t0->m_material = defaultMaterial; t0->m_a = idx; t0->m_b = idx - 1;
                const int prev = idx - numY;
                t0->m_c = prev - 1;
                hkGeometry::Triangle* t1 = out->m_triangles.expandByUnchecked(1);
                t1->m_a = prev - 1; t1->m_b = prev; t1->m_c = idx; t1->m_material = defaultMaterial;
            }
            pos.add(input.m_stepY);
        }
        posX.add(input.m_stepX);
    }
}
}   // namespace ns_hkGeometryUtils_createGrid
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141831810  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:1509
struct hkGeometry : hkReferencedObject
{
    hkArray<hkVector4f> m_vertices;
};


// src: PC_PDB_2019 0x141831810
void hkGeometryUtils::quantize(hkGeometry& mesh, int resolution)
{
    hkAabb bounds;
    bounds.setEmpty();
    for (int i = 0; i < mesh.m_vertices.getSize(); ++i)
        bounds.includePoint(mesh.m_vertices[i]);
    bounds.expandBy(hkSimdFloat32::fromFloat(0.01f));

    hkVector4f extent, lastIndex, cellSize, scale;
    bounds.getExtents(extent);
    lastIndex.setAll(hkSimdFloat32::fromInt32(resolution - 1));
    cellSize.setDiv(extent, lastIndex);
    scale.setDiv(lastIndex, extent);

    for (int i = 0; i < mesh.m_vertices.getSize(); ++i)
    {
        hkVector4f position;
        position.setSub(mesh.m_vertices[i], bounds.m_min);
        position.mul(scale);
        hkIntVector index;
        index.setConvertF32toU32(position);
        index.convertU32ToF32(position);
        position.setClamped(position, hkVector4f::getZero(), lastIndex);
        mesh.m_vertices[i].setAddMul(bounds.m_min, position, cellSize);
    }
}

// @f4 0x1418335c0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:1253
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkGeometryUtils_createCylinderGeometry {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        int m_a;
        int m_b;
        int m_c;
        int m_material;

        void set(int a, int b, int c, int material = -1)
        {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = material;
        }
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkGeometryUtils
{
public:
    static void createCylinderGeometry(const hkVector4f& end, const hkVector4f& start, float radius,
                                       int radialSegments, int heightSegments, hkGeometry& geometry);
};

// src: PC_PDB_2019
void hkGeometryUtils::createCylinderGeometry(const hkVector4f& top, const hkVector4f& bottom, float radius,
                                             int numSides, int numHeightSegments, hkGeometry& geometryOut)
{
    {
        hkVector4f step;
        step.setSub(top, bottom);
        step.mul(hkSimdFloat32::fromFloat(1.0f / float(numHeightSegments)));

        hkQuaternionf currQuat;
        hkVector4f radiusVec;
        hkVector4f modRadius;
        hkQuaternionf stepQuat;
        {
            hkVector4f unitAxis = step;
            unitAxis.normalize<3>();
            hkVector4f basis;
            if (hkMath::fabs(unitAxis(0)) > 0.5f) {
                basis.setConstant<HK_QUADREAL_0100>();
            } else if (hkMath::fabs(unitAxis(1)) > 0.5f) {
                basis.setConstant<HK_QUADREAL_0010>();
            } else {
                basis.setConstant<HK_QUADREAL_1000>();
            }

            radiusVec.setCross(unitAxis, basis);
            radiusVec.normalize<3>();
            radiusVec.mul(hkSimdFloat32::fromFloat(radius));

            stepQuat.setAxisAngle(unitAxis, 6.28318530717958647692f / float(numSides));
            currQuat.setAxisAngle(unitAxis, 0.0f);
        }

        *geometryOut.m_vertices.expandBy(1) = bottom;
        hkVector4f endCenter;
        endCenter.setAddMul(bottom, step, hkSimdFloat32::fromFloat(float(numHeightSegments)));
        *geometryOut.m_vertices.expandBy(1) = endCenter;

        for (int radial = 0; radial < numSides; ++radial) {
            modRadius.setRotatedDir(currQuat, radiusVec);
            hkVector4f vertex;
            vertex.setAdd(modRadius, bottom);
            for (int height = 0; height < numHeightSegments; ++height) {
                *geometryOut.m_vertices.expandBy(1) = vertex;
                vertex.add(step);
            }
            *geometryOut.m_vertices.expandBy(1) = vertex;
            hkQuaternionf turned;
            turned.setMul(currQuat, stepQuat);
            currQuat = turned;
        }
    }

    const int stride = numHeightSegments + 1;
    const int firstRim = 2;
    const int rimEnd = firstRim + stride * numSides;
    int a = firstRim;
    int b = firstRim + stride;
    int c = firstRim + 1;
    int d = firstRim + stride + 1;
    for (int radial = 0; radial < numSides; ++radial) {
        for (int height = 0; height < numHeightSegments; ++height) {
            geometryOut.m_triangles.expandBy(1)->set(a, b, c);
            geometryOut.m_triangles.expandBy(1)->set(c, b, d);
            ++a;
            ++b;
            ++c;
            ++d;
        }
        ++d;
        ++a;
        ++b;
        ++c;
        if (d >= rimEnd) {
            b += firstRim - rimEnd;
            d += firstRim - rimEnd;
        }
    }

    for (int cap = 0; cap < 2; ++cap) {
        int rim = firstRim + (cap ? numHeightSegments : 0);
        for (int radial = 0; radial < numSides; ++radial) {
            int next = rim + stride;
            if (next >= rimEnd) {
                next += firstRim - rimEnd;
            }
            if (cap) {
                geometryOut.m_triangles.expandBy(1)->set(cap, rim, next);
            } else {
                geometryOut.m_triangles.expandBy(1)->set(cap, next, rim);
            }
            rim = next;
        }
    }
}
}   // namespace ns_hkGeometryUtils_createCylinderGeometry
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141833c70  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:1393
namespace ns_hkGeometryUtils_createPlaneGeometry {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;

        __forceinline void set(int a, int b, int c, int m = -1) {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = m;
        }
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

void createPlaneGeometry(const hkVector4f& normal, const hkVector4f& perpToNormal, const hkVector4f& center, const hkVector4f& extents, hkGeometry& geometryOut) {
    geometryOut.m_vertices.setSize(5);
    geometryOut.m_triangles.setSize(4);

    hkVector4f side;
    side.setCross(normal, perpToNormal);
    side.mul(extents);

    hkVector4f fwd;
    fwd.setMul(extents, perpToNormal);

    geometryOut.m_vertices[0].setAdd(center, side);
    geometryOut.m_vertices[0].add(fwd);
    geometryOut.m_vertices[1].setAdd(center, side);
    geometryOut.m_vertices[1].sub(fwd);
    geometryOut.m_vertices[2].setSub(center, side);
    geometryOut.m_vertices[2].setAdd(geometryOut.m_vertices[2], fwd);
    geometryOut.m_vertices[3].setSub(center, side);
    geometryOut.m_vertices[3].sub(fwd);
    geometryOut.m_vertices[4] = center;

    geometryOut.m_triangles[0].set(2, 4, 3);
    geometryOut.m_triangles[1].set(0, 4, 2);
    geometryOut.m_triangles[2].set(1, 4, 0);
    geometryOut.m_triangles[3].set(3, 4, 1);
}
}   // namespace ns_hkGeometryUtils_createPlaneGeometry

// @f4 0x141833ec0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:1492
namespace ns_hkGeometryUtils_appendGeometry {
// Appending one geometry to another: the vertices are appended, then the triangles, with their vertex indices
// shifted past the vertices that were already there.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f, ContainerHeap> m_vertices;
    hkArray<Triangle, ContainerHeap> m_triangles;
};

class hkGeometryUtils
{
public:
    static void appendGeometry(const hkGeometry& input, hkGeometry& geomInOut);
};

// src: PC_PDB_2019 0x141833ec0
void hkGeometryUtils::appendGeometry(const hkGeometry& input, hkGeometry& geomInOut)
{
    const int vertexOffset = geomInOut.m_vertices.getSize();
    geomInOut.m_vertices.append(input.m_vertices.begin(), input.m_vertices.getSize());

    hkGeometry::Triangle* tris = geomInOut.m_triangles.expandBy(input.m_triangles.getSize());
    const int numTriangles = input.m_triangles.getSize();
    for (int i = 0; i < numTriangles; i++)
    {
        hkGeometry::Triangle& t = tris[i];
        t = input.m_triangles[i];
        t.m_a += vertexOffset;
        t.m_b += vertexOffset;
        t.m_c += vertexOffset;
    }
}
}   // namespace ns_hkGeometryUtils_appendGeometry

// @f4 0x141833fb0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:1553
namespace ns_hkGeometryUtils_getGeometryInsideAabb {
class Allocator;
extern uint8_t hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

void hkGeometryUtils_getGeometryInsideAabb_hkArray(void* obj, void* arg2, void* arg3, void* arg4, ValueBuffer* buffer, uint32_t value);

void* hkGeometryUtils_getGeometryInsideAabb(void* obj, void* geometryIn, void* geometryOut, void* aabb, uint32_t mode)
{
    ValueBuffer vertexRemap;
    vertexRemap.data = 0;
    vertexRemap.unk08 = 0;
    vertexRemap.count = static_cast<int32_t>(0x80000000u);

    hkGeometryUtils_getGeometryInsideAabb_hkArray(obj, geometryIn, geometryOut, aabb, &vertexRemap, mode);

    int32_t count = vertexRemap.count;
    vertexRemap.unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<Allocator*>(hkContainerHeapAllocator_s_alloc));
        allocator->bufFree(vertexRemap.data, bytes);
    }
    return obj;
}
}   // namespace ns_hkGeometryUtils_getGeometryInsideAabb

// @f4 0x1418343c0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:1434
namespace ns_hkGeometryUtils_computeVolume {
struct Triangle
{
    int m_a;
    int m_b;
    int m_c;
    int m_padding;
};

struct hkGeometry
{
    void* m_vtable;
    unsigned __int64 m_referenceCount;
    hkVector4f* m_vertices;
    int m_vertexCount;
    int m_vertexCapacity;
    Triangle* m_triangles;
    int m_triangleCount;
    int m_triangleCapacity;
};

extern const hkQuadFloat32 g_vectorfConstants_22_m128_f32_0;

struct hkGeometryUtils
{
    static void computeVolume(const hkGeometry& geometry, hkSimdFloat32& volume);
};

void hkGeometryUtils::computeVolume(const hkGeometry& geometry, hkSimdFloat32& volume) // src: PC_PDB_2019 0x1418343c0
{
    int triangleIndex = 0;
    volume.m_real = _mm_setzero_ps();
    if (geometry.m_triangleCount > 0)
    {
        do
        {
            const Triangle& triangle = geometry.m_triangles[triangleIndex];
            const __int64 c = triangle.m_c;
            const __int64 b = triangle.m_b;
            __m128 cross = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(geometry.m_vertices[c].m_quad, geometry.m_vertices[c].m_quad, 0xC9),
                                                 geometry.m_vertices[b].m_quad),
                                      _mm_mul_ps(_mm_shuffle_ps(geometry.m_vertices[b].m_quad, geometry.m_vertices[b].m_quad, 0xC9),
                                                 geometry.m_vertices[c].m_quad));
            cross = _mm_shuffle_ps(cross, cross, 0xC9);
            const __int64 a = triangle.m_a;
            const __m128 scaled = _mm_mul_ps(cross, geometry.m_vertices[a].m_quad);
            const __m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(scaled, scaled, 0x55),
                                                                _mm_shuffle_ps(scaled, scaled, 0x00)),
                                                    _mm_shuffle_ps(scaled, scaled, 0xAA)),
                                          volume.m_real);
            volume.m_real = sum;
            ++triangleIndex;
        } while (triangleIndex < geometry.m_triangleCount);
    }
    const hkQuadFloat32 total = volume.m_real;
    volume.m_real = _mm_mul_ps(total, g_vectorfConstants_22_m128_f32_0);
}
}   // namespace ns_hkGeometryUtils_computeVolume

// @f4 0x141834560  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:118
namespace ns_hkGeometryUtils_Node_ctor_uint {
// src: PC_PDB_2019 0x141834560 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkArray_hkGeometryUtils_Node_Edge_hkContainerHea_d564
{
    hkArray_hkGeometryUtils_Node_Edge_hkContainerHea_d564() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

namespace hkGeometryUtils {
class Node
{
public:
    Node(unsigned int);

    unsigned int m_vertexIndex;   // 00
    hkArray_hkGeometryUtils_Node_Edge_hkContainerHea_d564 m_edges;   // 08 hkArray<hkGeometryUtils::Node::Edge,hkContainerHeapAllocator>
};
}


hkGeometryUtils::Node::Node(unsigned int vertexIndex)
    : m_vertexIndex((unsigned int)vertexIndex), m_edges()
{
}
}   // namespace ns_hkGeometryUtils_Node_ctor_uint

// @f4 0x1418348f0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:111
struct SortTriple
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

SortTriple* hkGeometryUtils_Node_Triangle_ctor(SortTriple* state, uint32_t a, uint32_t b, uint32_t c)
{
    state->unk00 = a;
    state->unk0c = a;
    state->unk04 = b;
    state->unk10 = b;
    state->unk08 = c;
    state->unk14 = c;

    if (b < a)
    {
        state->unk10 = a;
        state->unk0c = b;
    }

    uint32_t middle = state->unk10;
    if (c < middle)
    {
        state->unk14 = middle;
        state->unk10 = c;
    }

    if (state->unk10 < state->unk0c)
    {
        uint32_t temp = state->unk10;
        state->unk10 = state->unk0c;
        state->unk0c = temp;
    }

    return state;
}

// @f4 0x141834940  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:142
namespace ns_hkGeometryUtils_Node_Edge_ctor_uint {
// src: PC_PDB_2019 0x141834940

extern char hkContainerHeapAllocator_s_alloc[];
extern void hkArrayUtil_reserveMore(char* allocator, void* arrayBase, int elementSize);

template <class T>
class LocalArray {
public:
    LocalArray() : m_capacityAndFlags(0x80000000), m_data(0), m_size(0) {}

    __forceinline void pushBack(T const& value) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int>(sizeof(T)));
        T* destination = m_data + m_size;
        if (destination != 0)
            *destination = value;
        ++m_size;
    }

private:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class IntArray {
public:
    IntArray() : m_capacityAndFlags(0x80000000), m_data(0), m_size(0) {}

    __forceinline void pushBack(unsigned int value) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, static_cast<int>(sizeof(unsigned int)));
        m_data[m_size] = value;
        ++m_size;
    }

private:
    unsigned int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryUtils {
    class Node {
    public:
        struct Triangle {
            unsigned int m_indices[3];
            unsigned int m_sortedIndices[3];
        };

        class Edge {
        public:
            Edge(unsigned int endpointIndex, Triangle const& triangle, unsigned int triangleIndex);

        private:
            unsigned int m_endpointIndex;
            LocalArray<Triangle> m_triangles;
            IntArray m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
}

hkGeometryUtils::Node::Edge::Edge(unsigned int endpointIndex,
    hkGeometryUtils::Node::Triangle const& triangle, unsigned int triangleIndex)
    : m_endpointIndex(endpointIndex), m_triangles(), m_triangleIndices(), m_numIncoming(0),
      m_numOutgoing(0), m_nonManifold(false), m_inconsistentWinding(false), m_processed(false) {
    m_triangles.pushBack(triangle);
    m_triangleIndices.pushBack(triangleIndex);
}
}   // namespace ns_hkGeometryUtils_Node_Edge_ctor_uint

// @f4 0x141834a50  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:160
namespace ns_hkGeometryUtils_Node_Edge_operator_assign {
// An edge of a geometry node graph: its endpoint, the triangles that use it, their indices, the in/out counts and
// the manifold/winding flags. Assignment copies every member.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            Edge& operator=(const Edge& other);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, ContainerHeap> m_triangles;
            hkArray<hkUint32, ContainerHeap> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
};

// src: PC_PDB_2019 0x141834a50
hkGeometryUtils::Node::Edge& hkGeometryUtils::Node::Edge::operator=(const Edge& other)
{
    m_endpointIndex = other.m_endpointIndex;
    m_triangles = other.m_triangles;
    m_triangleIndices = other.m_triangleIndices;
    m_numIncoming = other.m_numIncoming;
    m_numOutgoing = other.m_numOutgoing;
    m_nonManifold = other.m_nonManifold;
    m_inconsistentWinding = other.m_inconsistentWinding;
    m_processed = other.m_processed;
    return *this;
}
}   // namespace ns_hkGeometryUtils_Node_Edge_operator_assign

// @f4 0x141834c30  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:148
namespace ns_hkGeometryUtils_Node_Edge_ctor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


template <typename T>
T* hkMemHeapBufAlloc(hkMemoryAllocator& alloc, int& numElemsInOut)
{
    int numBytes = numElemsInOut * int(sizeof(T));
    T* p = static_cast<T*>(alloc.bufAlloc(numBytes));
    numElemsInOut = numBytes / int(sizeof(T));
    return p;
}

template <typename T>
void hkMemHeapBufFree(hkMemoryAllocator& alloc, T* p, int numElems)
{
    alloc.bufFree(p, numElems * int(sizeof(T)));
}

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElems, int sizeElem);

    template <typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    template <typename T>
    static void constructWithArray(T* dst, int n, const T* src)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    __forceinline void _copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTypeIsPod)
    {
        if (getCapacity() < a.getSize())
        {
            if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
                hkMemHeapBufFree<T>(alloc, m_data, getCapacity());
            int n = a.getSize();
            m_data = hkMemHeapBufAlloc<T>(alloc, n);
            m_capacityAndFlags = n;
        }
        m_size = a.getSize();
        hkArrayUtil::copy<T>(m_data, a.m_data, m_size);
    }

    __forceinline void _copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTypeIsClass)
    {
        const int size = a.m_size;
        const int n = (size > m_size) ? m_size : size;
        _reserve(alloc, size);
        hkArrayUtil::copy<T>(m_data, a.m_data, n);
        hkArrayUtil::constructWithArray<T>(m_data + n, size - n, a.m_data + n);
        m_size = size;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator, typename Kind>
class hkArray : public hkArrayBase<T>
{
public:
    __forceinline hkArray& operator=(const hkArray& a)
    {
        this->_copyFromArray(Allocator::get(), a, Kind());
        return *this;
    }
};

// src: PC_PDB_2019 0x141834c30
struct hkGeometryUtils
{
    struct Node
    {
        struct Triangle
        {
            unsigned int m_indices[3];
            unsigned int m_edgeIndices[3];
        };

        struct Edge
        {
            Edge(const Edge& other);

            unsigned int m_endpointIndex;
            hkArray<Triangle, hkContainerHeapAllocator, hkTypeIsClass> m_triangles;
            hkArray<unsigned int, hkContainerHeapAllocator, hkTypeIsPod> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
};

hkGeometryUtils::Node::Edge::Edge(const Edge& other)
{
    m_endpointIndex = other.m_endpointIndex;
    m_triangles = other.m_triangles;
    m_triangleIndices = other.m_triangleIndices;
    m_numIncoming = other.m_numIncoming;
    m_numOutgoing = other.m_numOutgoing;
    m_nonManifold = other.m_nonManifold;
    m_inconsistentWinding = other.m_inconsistentWinding;
    m_processed = other.m_processed;
}
}   // namespace ns_hkGeometryUtils_Node_Edge_ctor

// @f4 0x141834e50  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:173
namespace ns_hkGeometryUtils_Node_Edge_hasTriangleSameWinding {
namespace hkGeometryUtils {
struct Node {
    struct Triangle { int m_a, m_b, m_c, m_d, m_e, m_f; };
    struct Edge {
        bool hasTriangleSameWinding(const Triangle& triangle, int& triIndex);
        uint64_t m_key;                     // 00
        hkArray<Triangle> m_triangles;      // 08
        hkArray<int> m_triangleIndices;     // 18
    };
};
}

// src: PC_PDB_2019 0x141834e50
bool hkGeometryUtils::Node::Edge::hasTriangleSameWinding(const Triangle& triangle, int& triIndex) {
    triIndex = -1;
    for (int i = 0; i < m_triangles.getSize(); i++) {
        const Triangle& t = m_triangles[i];
        if (triangle.m_a == t.m_a && triangle.m_b == t.m_b && triangle.m_c == t.m_c) {
            triIndex = m_triangleIndices[i];
            return true;
        }
    }
    return false;
}
}   // namespace ns_hkGeometryUtils_Node_Edge_hasTriangleSameWinding

// @f4 0x141834ed0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:189
namespace ns_hkGeometryUtils_Node_Edge_hasTriangleIgnoreWinding {
typedef uint32_t hkUint32;



namespace hkGeometryUtils
{
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            bool hasTriangleIgnoreWinding(const Triangle& triangle, int& triIndex);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
            hkArray<hkUint32, hkContainerHeapAllocator> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
}

// Finds a triangle on this edge with the same vertices in any winding; triIndex gets its index (or -1).
// src: PC_PDB_2019 0x141834ed0
bool hkGeometryUtils::Node::Edge::hasTriangleIgnoreWinding(const Triangle& triangle, int& triIndex)
{
    triIndex = -1;
    for (int i = 0; i < m_triangles.getSize(); i++)
    {
        const Triangle& t = m_triangles[i];
        if (triangle.m_sortedIndices[0] == t.m_sortedIndices[0] && triangle.m_sortedIndices[1] == t.m_sortedIndices[1] &&
            triangle.m_sortedIndices[2] == t.m_sortedIndices[2])
        {
            triIndex = m_triangleIndices[i];
            return true;
        }
    }
    return false;
}
}   // namespace ns_hkGeometryUtils_Node_Edge_hasTriangleIgnoreWinding

// @f4 0x141835140  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:205
namespace ns_hkGeometryUtils_Node_findEdge {
struct Edge {
    int32_t key;
    uint8_t unk04[0x34];
};

struct Node {
    uint8_t unk00[8];
    Edge* items;
    int32_t count;
    Edge* findEdge(unsigned int key);
};

Edge* Node::findEdge(unsigned int endpointIndex)
{
    int64_t count = this->count;
    int32_t index = 0;
    int64_t i = 0;
    if (count > 0) {
        Edge* item = items;
        do {
            if (item->key == endpointIndex)
                return &items[index];
            ++i;
            ++index;
            item = (Edge*)((uint8_t*)item + 0x38);
        } while (i < count);
    }
    return 0;
}
}   // namespace ns_hkGeometryUtils_Node_findEdge

// @f4 0x141835180  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:240
namespace ns_hkGeometryUtils_Node_checkForNonManifoldGeometry {
struct Edge
{
    char unk00[0x30];
    uint8_t flag;
    char unk31[7];
};

struct Node
{
    char unk00[8];
    Edge* entries;
    int count;
    bool checkForNonManifoldGeometry();
};

bool Node::checkForNonManifoldGeometry()
{
    int64_t count = this->count;
    int64_t index = 0;
    if (count > 0) {
        Edge* entry = entries;
        do {
            if (entry->flag != 0)
                return false;
            ++index;
            ++entry;
        } while (index < count);
    }
    return true;
}
}   // namespace ns_hkGeometryUtils_Node_checkForNonManifoldGeometry

// @f4 0x1418351b0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:250
extern uint8_t str_empty_2[];
extern uint8_t str_empty_14[];
extern uint8_t str_and[];
extern void hkError_messageWarning(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkErrStream_ctor(uint64_t, uint64_t, uint64_t);
extern void hkErrStream_dtor(uint64_t);
extern uint64_t hkOstream_operator_shl_char_2(uint64_t, uint64_t);
extern uint64_t hkOstream_operator_shl_uint(uint64_t, uint64_t);

void hkGeometryUtils_Node_warnAboutInconsistentWinding(uint32_t *self,int e)
{
  uint32_t *value1;
  uint64_t value2;
  uint32_t *value3;
  uint8_t buffer228 [32];
  uint8_t buffer208 [512];

  value3 = (uint32_t *)((int64_t)e * 0x38 + *(int64_t *)(self + 2));
  if ((*(char *)((int64_t)value3 + 0x31) != '\0') && (1 < (int)value3[4])) {
    hkErrStream_ctor((uint64_t)(buffer228), (uint64_t)(buffer208), (uint64_t)(0x200));
    value1 = *(uint32_t **)(value3 + 6);
    value2 = hkOstream_operator_shl_char_2((uint64_t)(buffer228), (uint64_t)("Edge ("));
    value2 = hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(*value3));
    value2 = hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)(str_empty_14));
    value2 = hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(*self));
    value2 = hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)(") has inconsistent winding in triangles "));
    value2 = hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(*value1));
    value2 = hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)(str_and));
    value2 = hkOstream_operator_shl_uint((uint64_t)(value2), (uint64_t)(value1[1]));
    hkOstream_operator_shl_char_2((uint64_t)(value2), (uint64_t)(str_empty_2));
    hkError_messageWarning((uint64_t)(0xabba1daf), (uint64_t)(buffer208), (uint64_t)("Misc\\hkGeometryUtils.cpp"), (uint64_t)(0xfe));
    hkErrStream_dtor((uint64_t)(buffer228));
  }
  return;
}

// @f4 0x1418352c0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:346
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkWeldVertices {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkRadixSort
{
public:
    struct SortData32;
};
class hk1AxisSweep
{
public:
    // src: reasoned (Havok hk1AxisSweep: sweep key at +0xC after the min bounds; copy is two inline quads)
    struct __declspec(align(16)) AabbInt
    {
        hkUint32 m_min[3];
        hkUint32 m_key;
        hkUint32 m_max[3];
        hkUint32 m_padding;
        void set(const hkAabb& aabb, int key);
        void operator=(const AabbInt& other) { hkString::memCpy16NonEmpty(this, &other, 2); }
    };
    static void sortAabbs(AabbInt* aabbs, int count, hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<AabbInt>& tempAabbs);
};
namespace
{
// src: PC_PDB_2019 0x1418352c0
void hkWeldVertices(const hkArray<hkVector4f>& vertsIn, hkArray<hkVector4f>& uniqueVerts,
    hkArray<int>& remap, hkArrayBase<hk1AxisSweep::AabbInt>& vertAabbs,
    hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<hk1AxisSweep::AabbInt>& tempAabbs, float tol)
{
    const int count = vertsIn.getSize();
    const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(tol);
    remap.setSize(count);
    hkVector4f halfTolerance;
    halfTolerance.setAll(tolerance);
    halfTolerance.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    vertAabbs.setSizeUnchecked(count + 4);
    for (int i = 0; i < count; ++i)
    {
        hkAabb aabb;
        aabb.m_min.setSub(vertsIn[i], halfTolerance);
        aabb.m_max.setAdd(vertsIn[i], halfTolerance);
        vertAabbs[i].set(aabb, i);
    }
    hk1AxisSweep::AabbInt terminator;
    // Only the leading bound is inspected on an end marker.
    terminator.m_min[0] = ~0u;
    hk1AxisSweep::AabbInt* end = vertAabbs.begin() + count;
    end[0] = terminator;
    end[1] = terminator;
    end[2] = terminator;
    end[3] = terminator;
    hk1AxisSweep::sortAabbs(vertAabbs.begin(), count, sortData, tempAabbs);
    const hkSimdFloat32 toleranceSquared = tolerance * tolerance;
    for (int i = 0; i < count; ++i)
    {
        const hkUint32 root = vertAabbs[i].m_key;
        if (root != hkUint32(-1))
        {
            const hkVector4f& vertex = vertsIn[root];
            remap[root] = uniqueVerts.getSize();
            uniqueVerts.pushBack(vertex);
            for (int j = i + 1; j < count; ++j)
            {
                if (vertAabbs[j].m_min[0] > vertAabbs[i].m_max[0])
                    break;
                const hkUint32 other = vertAabbs[j].m_key;
                if (other != hkUint32(-1))
                {
                    hkVector4f delta;
                    delta.setSub(vertex, vertsIn[other]);
                    if (delta.lengthSquared<3>().isLessEqual(toleranceSquared))
                    {
                        remap[other] = remap[root];
                        vertAabbs[j].m_key = hkUint32(-1);
                    }
                }
            }
        }
    }
}
}
}   // namespace ns_hkWeldVertices
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141835570  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:415
namespace ns_hkTriangle_isDegenerate {
class hkGeometry
{
public:
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };
};

namespace
{
    // A triangle is degenerate when any two of its vertex indices are the same.
    // src: PC_PDB_2019 0x141835570
    bool hkTriangle_isDegenerate(const hkGeometry::Triangle& a)
    {
        return a.m_a == a.m_b || a.m_a == a.m_c || a.m_b == a.m_c;
    }
}
}   // namespace ns_hkTriangle_isDegenerate

// @f4 0x1418355a0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:447
namespace ns_sameTriangleConsideringWinding {
struct Object {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

bool sameTriangleConsideringWinding(const Object* triA, const Object* triB)
{
    uint32_t lhsA = triA->a;
    uint32_t rhsA = triB->a;
    bool result;

    if (lhsA == rhsA
        && triA->b == triB->b
        && triA->c == triB->c)
    {
        result = true;
    }
    else
    {
        uint32_t rhsB = triB->b;
        if (lhsA == rhsB
            && triA->b == triB->c
            && triA->c == rhsA)
        {
            result = true;
        }
        else if (lhsA == triB->c
            && triA->b == rhsA
            && triA->c == rhsB)
        {
            result = true;
        }
        else
        {
            result = false;
        }
    }

    return result;
}
}   // namespace ns_sameTriangleConsideringWinding

// @f4 0x1418355f0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:469
namespace ns_hashTriangle {
namespace hkGeometry {
struct Triangle {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};
}

// src: PC_PDB_2019 0x1418355f0
unsigned __int64 hashTriangle(const hkGeometry::Triangle& t1)
{
    return (((unsigned __int64)(t1.a & 0x1fffff) << 21) | (t1.b & 0x1fffff)) << 21 | (t1.c & 0x1fffff);
}
}   // namespace ns_hashTriangle

// @f4 0x141835620  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:1427
namespace ns_determinant3x3 {
struct Object
{
    __m128 v;
};

__m128* determinant3x3(__m128* output, const Object* col0, const Object* col1, const Object* col2)
{
    __m128* result = output;
    __m128 x = col1->v;
    __m128 y = col2->v;
    __m128 s = _mm_mul_ps(_mm_shuffle_ps(x, x, 0xc9), y);
    y = _mm_mul_ps(_mm_shuffle_ps(y, y, 0xc9), x);
    __m128 d = _mm_shuffle_ps(_mm_sub_ps(y, s), _mm_sub_ps(y, s), 0xc9);
    d = _mm_mul_ps(d, col0->v);
    __m128 r = _mm_shuffle_ps(d, d, 0x55);
    r = _mm_add_ps(r, _mm_shuffle_ps(d, d, 0));
    r = _mm_add_ps(r, _mm_shuffle_ps(d, d, 0xaa));
    *result = r;
    return result;
}
}   // namespace ns_determinant3x3

// @f4 0x141835670  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hk1AxisSweep_AabbInt {
struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* value);
};

void* hkMemoryAllocator_bufAlloc_hk1AxisSweep_AabbInt(hkMemoryAllocator* object, uint32_t& reqNumInOut)
{
    int scaled = reqNumInOut << 5;
    void* result = object->bufAlloc(&scaled);
    reqNumInOut = scaled / 32;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hk1AxisSweep_AabbInt

// @f4 0x1418356b0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkRadixSort_SortData32 {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkRadixSort_SortData32(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->allocate(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkRadixSort_SortData32

// @f4 0x1418356f0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_weldVerticesVirtualNs_VertexRef {
struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* value);
};

void* hkMemoryAllocator_bufAlloc_weldVerticesVirtualNs_VertexRef(hkMemoryAllocator* object, uint32_t& reqNumInOut)
{
    int scaled = reqNumInOut << 5;
    void* result = object->bufAlloc(&scaled);
    reqNumInOut = scaled / 32;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_weldVerticesVirtualNs_VertexRef

// @f4 0x141835730  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_triInfo {
// src: PC_PDB_2019 0x141835730
// The 2019 PDB name for this address is hkMemoryAllocator::_bufAlloc<hkSphere>.

// The sphere the allocation is made for.
struct hkSphere
{
    float m_values[4]; // 0x00
};

// The engine's allocator, whose vtable entry takes a size request.
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* Alloc(int* pBytes); // slot 3
};

// Allocates room for count spheres and corrects count to the number of
// spheres the allocator actually granted.
hkSphere* hkMemoryAllocator_bufAlloc_triInfo(hkMemoryAllocator& alloc, int& reqNumInOut)
{
    int bytes = reqNumInOut * static_cast<int>(sizeof(hkSphere));
    void* pBuffer = alloc.Alloc(&bytes);
    reqNumInOut = bytes / static_cast<int>(sizeof(hkSphere));
    return static_cast<hkSphere*>(pBuffer);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_triInfo

// @f4 0x141835870  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkGeometryUtils_Node_Edge {
void hkGeometryUtils_Node_Edge_ctor(void* item, void* arg);

struct Edge
{
    uint8_t unk00[0x38];
};

void hkArrayUtil_constructWithCopy_hkGeometryUtils_Node_Edge(Edge* t, int n, void* tcopy)
{
    Edge* item = t;
    for (int i = 0; i < n; ++i) {
        if (item != 0) {
            hkGeometryUtils_Node_Edge_ctor(item, tcopy);
        }
        ++item;
    }
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkGeometryUtils_Node_Edge

// @f4 0x1418358c0  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkGeometryUtils_Node {
extern void hkGeometryUtils_Node_ctor(uint64_t, uint64_t);

void hkArrayUtil_constructWithCopy_hkGeometryUtils_Node(int64_t t,uint32_t n,uint64_t tcopy)
{
  uint64_t value1;

  if (0 < (int)n) {
    value1 = (uint64_t)n;
    do {
      if (t != 0) {
        hkGeometryUtils_Node_ctor((uint64_t)(t), (uint64_t)(tcopy));
      }
      t = t + 0x18;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkGeometryUtils_Node

// @f4 0x1418359a0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkGeometryUtils_Node_Edge {
// src: PC_PDB_2019 0x1418359a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Inner24
{
	char m_pad[24];
};

class ArrInner
{
public:
	Inner24* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInner() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(Inner24));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

class ArrInt
{
public:
	int* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInt() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(int));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem
{
	char m_pad0[8];
	ArrInner m_inner;
	ArrInt m_ints;
	char m_pad1[0x10];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x1418359a0
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkGeometryUtils_Node_Edge

// @f4 0x141835a60  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkGeometryUtils_Node {
void hkGeometryUtils_Node_dtor(void* entry);

struct Object {
    char unk00[0x18];
};

struct Node {
    Object entries[1];
};

void hkArrayUtil_destruct_hkGeometryUtils_Node(Node* t, int n)
{
    for (int index = n - 1; index >= 0; --index)
    {
        hkGeometryUtils_Node_dtor(&t->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkGeometryUtils_Node

// @f4 0x141835b30  Havok/common/base/algorithm/sort/hkSort.inl:143
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive_weldVerticesVirtualNs(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x141835b30
void hkAlgorithm_quickSort_weldVerticesVirtualNs(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive_weldVerticesVirtualNs(apData, 0, count - 1, less);
}

// @f4 0x141835b50  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_triInfo_sortByIndex {
// src: PC_PDB_2019 0x141835b50


struct sortByIndex
{
};

namespace hkAlgorithm
{

template<class T, class Cmp>
void quickSortRecursive(T *pArr, int iLow, int iHigh, Cmp cmpLess);

template<class T, class Cmp>
void quickSort(T *pArr, int iSize, Cmp cmpLess)
{
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}

template void quickSort<triInfo, sortByIndex>(triInfo *pArr, int iSize, sortByIndex cmpLess);

}   // namespace hkAlgorithm
}   // namespace ns_hkAlgorithm_quickSort_triInfo_sortByIndex

// @f4 0x141835b70  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_triInfo_sortByKey {
// src: PC_PDB_2019 0x141835b70
// hkAlgorithm::quickSort<triInfo, sortByKey>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

struct triInfo
{
};

struct sortByKey
{
};

template void hkAlgorithm::quickSort<triInfo, sortByKey>(triInfo* pArr, int iSize, sortByKey cmpLess);
}   // namespace ns_hkAlgorithm_quickSort_triInfo_sortByKey

// @f4 0x141835b90  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_weldVerticesVirtualNs {
// src: PDB 1.10.155

struct __declspec(align(16)) VertexRef {
    __m128 pos;
    uint32_t idx;
    __forceinline VertexRef() {}
    __forceinline VertexRef(const VertexRef& o) : pos(o.pos), idx(o.idx) {}
    __forceinline VertexRef& operator=(const VertexRef& o) { pos = o.pos; idx = o.idx; return *this; }
};
struct LessVRef {
    __forceinline bool operator()(const VertexRef& a, const VertexRef& b) const {
        return _mm_ucomilt_ss(a.pos, b.pos) != 0;
    }
};

void quickSortRecursive(
    VertexRef* pArr,
    int d,
    int h,
    LessVRef cmpLess)
{
    int i, j;
    __declspec(align(16)) VertexRef str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                VertexRef& a = pArr[i];
                VertexRef& b = pArr[j];
                __declspec(align(16)) VertexRef t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_weldVerticesVirtualNs

// @f4 0x141835cc0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_triInfo_sortByIndex {
// src: PDB 1.10.155

struct sortByIndex {
    __forceinline bool operator()(const triInfo& a, const triInfo& b) const {
        return a.m_index < b.m_index;
    }
};

void quickSortRecursive(
    triInfo* pArr,
    int d,
    int h,
    sortByIndex cmpLess)
{
    int i, j;
    __declspec(align(16)) triInfo str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                triInfo& a = pArr[i];
                triInfo& b = pArr[j];
                __declspec(align(16)) triInfo t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_triInfo_sortByIndex

// @f4 0x141835de0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_triInfo_sortByKey {
// src: PDB 1.10.155

struct sortByKey {
    __forceinline bool operator()(const triInfo& a, const triInfo& b) const {
        return (a.m_key < b.m_key) || (a.m_key == b.m_key && a.m_index < b.m_index);
    }
};

void quickSortRecursive(
    triInfo* pArr,
    int d,
    int h,
    sortByKey cmpLess)
{
    int i, j;
    __declspec(align(16)) triInfo str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                triInfo& a = pArr[i];
                triInfo& b = pArr[j];
                __declspec(align(16)) triInfo t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_triInfo_sortByKey

// @f4 0x141835f10  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerHeapAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct AabbInt {
    char bytes[0x20];
};

struct Array {
    AabbInt* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141835f10 (hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>::hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_hk1AxisSweep_AabbInt_hkContainerHeapAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    AabbInt* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(AabbInt);
        data = (AabbInt*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(AabbInt);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerHeapAllocator_ctor

// @f4 0x141836070  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_weldVerticesVirtualNs_VertexRef_hkContainerHeapAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct VertexRef {
    char bytes[0x20];
};

struct Array {
    VertexRef* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141836070 (hkArray<weldVerticesVirtualNs::VertexRef,hkContainerHeapAllocator>::hkArray<weldVerticesVirtualNs::VertexRef,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_weldVerticesVirtualNs_VertexRef_hkContainerHeapAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    VertexRef* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(VertexRef);
        data = (VertexRef*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(VertexRef);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_weldVerticesVirtualNs_VertexRef_hkContainerHeapAllocator_ctor

// @f4 0x1418360f0  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_triInfo_hkContainerTempAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerTempAllocator_s_alloc;
}


struct Array {
    triInfo* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x1418360f0 (hkArray<triInfo,hkContainerTempAllocator>::hkArray<triInfo,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_triInfo_hkContainerTempAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    triInfo* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(triInfo);
        data = (triInfo*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(triInfo);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_triInfo_hkContainerTempAllocator_ctor

// @f4 0x141836230  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141836230)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerHeapAllocator_dtor

// @f4 0x141836290  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkGeometryUtils_Node_Edge_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141836290
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Inner24
{
	char m_pad[24];
};

class ArrInner
{
public:
	Inner24* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInner() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(Inner24));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

class ArrInt
{
public:
	int* m_data;
	int m_size;
	int m_capacityAndFlags;

	~ArrInt() throw()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(int));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem
{
	char m_pad0[8];
	ArrInner m_inner;
	ArrInt m_ints;
	char m_pad1[0x10];
};


template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141836290
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkGeometryUtils_Node_Edge_hkContainerHeapAllocator_dtor

// @f4 0x141836390  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_dtor {
// hkArray<hkGeometryUtils::Node, hkContainerTempAllocator>::~hkArray
// src: PDB 1.10.155


namespace hkGeometryUtils
{
    struct Node
    {
        float m_position[4];
        uint32_t m_flags;
        uint32_t m_index;

        ~Node();
    };
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

class hkArray
{
public:
    hkGeometryUtils::Node* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_dtor(hkArray* array)
{
    hkGeometryUtils::Node* data = array->m_data;

    for (int i = array->m_size - 1; i >= 0; --i)
    {
        data[i].~Node();
    }

    array->m_size = 0;

    if (array->m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = hkContainerTempAllocator_s_alloc;
        allocator.bufFree(array->m_data, (array->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkGeometryUtils::Node));
    }

    array->m_data = 0;
    array->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_dtor

// @f4 0x141836410  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkGeometryUtils_Node_Triangle_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141836410)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkGeometryUtils_Node_Triangle_hkContainerHeapAllocator_dtor

// @f4 0x141836470  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_weldVerticesVirtualNs_VertexRef_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141836470)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_weldVerticesVirtualNs_VertexRef_hkContainerHeapAllocator_dtor

// @f4 0x1418364d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_triInfo_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418364d0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_triInfo_hkContainerTempAllocator_dtor

// @f4 0x141836590
namespace ns_hkGeometryUtils_Node_Edge_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];


template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkGeometryUtils
{

namespace Node
{

struct Triangle
{
    uint8_t data[24];
};

struct Edge
{
    unsigned int m_endpointIndex;
    uint8_t pad04[4];
    hkArray<Triangle> m_triangles;
    hkArray<unsigned int> m_triangleIndices;
    int m_numIncoming;
    int m_numOutgoing;
    bool m_nonManifold;
    bool m_inconsistentWinding;
    bool m_processed;

    ~Edge();
};

// src: PC_PDB_2019 0x141836590
Edge::~Edge()
{
    m_triangleIndices.clearAndDeallocate();
    m_triangles.clearAndDeallocate();
}

}

}
}   // namespace ns_hkGeometryUtils_Node_Edge_dtor

// @f4 0x141836620
namespace ns_hkGeometryUtils_Node_dtor {
// src: PC_PDB_2019 0x141836620
//
// Destroys a geometry node: every edge's two arrays are released in reverse
// element order through the global heap allocator, then the edge block itself.

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int);
    virtual void blockFree(void*,int);
    virtual void* bufAlloc(int&);
    virtual void bufFree(void*,int);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };

template <class T>
class hkArray {
public:
    T* m_data;              // +0x00
    int m_size;             // +0x08
    int m_capacityAndFlags; // +0x0C

    void clearAndDeallocate(hkMemoryAllocator& allocator) {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            allocator.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkGeometryUtils {
    struct EdgeRef {
        unsigned __int64 m_value0;   // +0x00
        unsigned __int64 m_value1;   // +0x08
        unsigned __int64 m_value2;   // +0x10
    };

    struct Edge {
        unsigned __int64 m_unknown00;        // +0x00  not touched by the destructor
        hkArray<EdgeRef> m_references;       // +0x08  destroyed second
        hkArray<unsigned int> m_indices;     // +0x18  destroyed first
        unsigned __int64 m_unknown28;        // +0x28  not touched by the destructor
        unsigned __int64 m_unknown30;        // +0x30  not touched by the destructor

        void clear() {
            m_indices.clearAndDeallocate(hkContainerHeapAllocator::get());
            m_references.clearAndDeallocate(hkContainerHeapAllocator::get());
        }
    };

    struct Node {
        unsigned int m_vertexIndex;   // +0x00
        unsigned int m_pad04;         // +0x04
        hkArray<Edge> m_edges;        // +0x08

        ~Node();
    };
}

hkGeometryUtils::Node::~Node()
{
    Edge* edges = m_edges.m_data;
    for (int i = m_edges.m_size - 1; i >= 0; --i)
        edges[i].clear();
    m_edges.clearAndDeallocate(hkContainerHeapAllocator::get());
}
}   // namespace ns_hkGeometryUtils_Node_dtor

// @f4 0x141836730  Havok/common/geometryutilities/misc/hkGeometryUtils.h:156
namespace ns_hkGeometryUtils_Node_Edge_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkGeometryUtils_Node_Edge_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(0x38));
  }
  return;
}
}   // namespace ns_hkGeometryUtils_Node_Edge_operator_delete

// @f4 0x141836770  Havok/common/geometryutilities/misc/hkGeometryUtils.h:138
namespace ns_hkGeometryUtils_Node_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkGeometryUtils_Node_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkGeometryUtils_Node_operator_delete

// @f4 0x141836940  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_operator_assign_Triangle {
class hkMemoryAllocator;


class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

namespace hkGeometryUtils
{
struct Node
{
    struct Triangle
    {
        int m_indices[3];
        int m_edgeIds[3];
    };
};
}

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

namespace hkArrayUtilHelpers
{
template <typename T>
inline void copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i)
    {
        dst[i] = src[i];
    }
}

template <typename T>
inline void constructWithArray(T* t, int n, const T* tcopy)
{
    for (int i = 0; i < n; ++i)
    {
        new (t + i) T(tcopy[i]);
    }
}
}

typedef hkArray<hkGeometryUtils::Node::Triangle, hkContainerHeapAllocator> TriangleArray;

// src: PC_PDB_2019 0x141836940
template <>
TriangleArray& TriangleArray::operator=(const TriangleArray& a)
{
    const int newSize = a.getSize();
    const int copiedSize = (newSize > m_size) ? m_size : newSize;

    _reserve(hkContainerHeapAllocator::get(), newSize);

    hkArrayUtilHelpers::copy(m_data, a.m_data, copiedSize);
    hkArrayUtilHelpers::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);

    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArray_operator_assign_Triangle

// @f4 0x141836b40
namespace ns_hkGeometryUtils_Node_Edge_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkGeometryUtils_Node_Edge_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkGeometryUtils_Node_Edge_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x38);
    }
    return self;
}
}   // namespace ns_hkGeometryUtils_Node_Edge_scalar_deleting_dtor

// @f4 0x141836b90
namespace ns_hkGeometryUtils_Node_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkGeometryUtils_Node_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkGeometryUtils_Node_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkGeometryUtils_Node_scalar_deleting_dtor

// @f4 0x141836be0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hk1AxisSweep_AabbInt_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141836be0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hk1AxisSweep_AabbInt_clearAndDeallocate

// @f4 0x141836d40  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkGeometryUtils_Node_clearAndDeallocate {
// src: PC_PDB_2019 0x141836d40
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};



namespace hkGeometryUtils
{
	class Node
	{
	public:
		~Node();

		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141836d40
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkGeometryUtils::Node>;
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_clearAndDeallocate

// @f4 0x141836dd0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_clearAndDeallocate {
// src: PC_PDB_2019 0x141836dd0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_clearAndDeallocate

// @f4 0x141836e20  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_weldVerticesVirtualNs_VertexRef_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141836e20)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_weldVerticesVirtualNs_VertexRef_clearAndDeallocate

// @f4 0x141836e80  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_triInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x141836e80


class hkMemoryAllocator
{
public:
    virtual void vtable00() = 0;
    virtual void vtable08() = 0;
    virtual void vtable10() = 0;
    virtual void vtable18() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template <typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;

    if (m_capacityAndFlags >= 0)
    {
        alloc.blockFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    }

    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template class hkArrayBase<triInfo>;
}   // namespace ns_hkArrayBase_triInfo_clearAndDeallocate

// @f4 0x141836ee0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_pushBack {
struct LocalItemArray;

struct Edge
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct ItemArray
{
    Edge* data;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,LocalItemArray*,int);
void hkGeometryUtils_Node_Edge_ctor(void*,void*);

void hkArrayBase_hkGeometryUtils_Node_Edge_pushBack(ItemArray* array, void* alloc, const Edge* t)
{
    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if (array->size == (int32_t)capacity)
        hkArrayUtil_reserveMore(alloc, (LocalItemArray*)array, 0x38);

    Edge* slot = array->data + array->size;
    if (slot != 0)
        hkGeometryUtils_Node_Edge_ctor(slot, (void*)t);

    array->size++;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_pushBack

// @f4 0x141836f40  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkGeometryUtils_Node_pushBack {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

void* hkArrayUtil_reserveMore(void*, Object*, int);
void* hkGeometryUtils_Node_ctor(void*, void*);

void hkArrayBase_hkGeometryUtils_Node_pushBack(Object* apArg1, void* alloc, void* t)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        hkGeometryUtils_Node_ctor((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24, t);
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_pushBack

// @f4 0x141836fa0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_pushBack {
struct Object;
struct Triangle;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Triangle
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_hkGeometryUtils_Node_Triangle_pushBack(Object* apArg1, void* alloc, Triangle* t)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24);
        sub->m0 = t->m0;
        sub->m4 = t->m4;
        sub->m8 = t->m8;
        sub->mc = t->mc;
        sub->m10 = t->m10;
        sub->m14 = t->m14;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_pushBack

// @f4 0x141837020  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkGeometry_Triangle_pushBack {
namespace hkGeometry
{
// One triangle: four 32-bit indices/ids. // src: PDB 1.10.155
struct Triangle
{
    int m_a;
    int m_b;
    int m_c;
    int m_material;
};
}


// hkArrayUtil::_reserveMore // src: PDB 1.10.155
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, const void** data, int elementSize);

template <typename T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _pushBack(hkMemoryAllocator& alloc, const T& t);
};

// hkArrayBase<hkGeometry::Triangle>::_pushBack  // src: PC_PDB_2019 0x141837020
template <>
void hkArrayBase<hkGeometry::Triangle>::_pushBack(hkMemoryAllocator& alloc, const hkGeometry::Triangle& t)
{
    if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil_reserveMore(alloc, (const void**)&m_data, sizeof(hkGeometry::Triangle));

    hkGeometry::Triangle* slot = &m_data[m_size];
    slot->m_a = t.m_a;
    slot->m_b = t.m_b;
    slot->m_c = t.m_c;
    slot->m_material = t.m_material;
    ++m_size;
}
}   // namespace ns_hkArrayBase_hkGeometry_Triangle_pushBack

// @f4 0x141837080  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_reserve {
struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(LocalHashSlot* slot, void* key, LocalHashTable* table, int capacity, int mode);

LocalHashSlot* hkArrayBase_hkGeometryUtils_Node_Edge_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 0x38);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_reserve

// @f4 0x1418370d0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_reserve {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_hkGeometryUtils_Node_Triangle_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_reserve

// @f4 0x141837390  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkGeometryUtils_Node_clear {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h, hkArray.inl, hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x141837390 (hkArrayBase<hkGeometryUtils::Node>::clear), 0x141836620 (Node's destructor)
// src: PDB 1.10.155 (the layout of hkArrayBase)
namespace hkGeometryUtils
{
    struct Node
    {
        ~Node();

        uint8_t unknown000[0x18];
    };
}

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, hkTrait::TypeIsClass());
        m_size = 0;
    }

    T* m_data;
    int m_size;
};

template void hkArrayBase<hkGeometryUtils::Node>::clear();
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_clear

// @f4 0x141837410  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141837410)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hk1AxisSweep_AabbInt_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141837470  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkGeometryUtils_Edge {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



template <typename T, typename A>
struct hkArray : hkArrayBase<T>
{
    ~hkArray() throw()
    {
        this->m_size = 0;
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(this->m_data, (this->m_capacityAndFlags & hkArrayBase<T>::CAPACITY_MASK) * sizeof(T));
        }
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    void clearAndDeallocate();
};

namespace hkGeometryUtils {
struct Node {
    struct Edge {
        char data[8];
        hkArray<char[24], hkContainerHeapAllocator> first;
        hkArray<int, hkContainerHeapAllocator> second;
        char tail[16];
    };
};
}

// src: PC_PDB_2019 0x141837470
template <>
void hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>::clearAndDeallocate()
{
    hkGeometryUtils::Node::Edge* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~Edge();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkGeometryUtils::Node::Edge));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryUtils_Edge

// @f4 0x141837570  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_clearAndDeallocate {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray {
public:
    void clearAndDeallocate();
    void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
namespace hkGeometryUtils { struct Node { ~Node(); uint64_t m_a, m_b, m_c; }; }

// src: PC_PDB_2019 0x141837570
template <>
void hkArray<hkGeometryUtils::Node, hkContainerTempAllocator>::clearAndDeallocate() {
    clear();
    releaseMemory();
}
}   // namespace ns_hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1418375f0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkGeometryUtils_Triangle {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418375f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkGeometryUtils_Triangle

// @f4 0x141837650  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_weldVerticesVirtualNs {
// src: PC_PDB_2019 0x140060630 (twin 0x141837650)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_weldVerticesVirtualNs

// @f4 0x1418376b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_triInfo_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1418376b0)


extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_triInfo_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x141837710  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_copy {
// addr: 0x141837710
// src: reasoned from callee symbol (element copy-assignment loop)

struct Edge
{
    uint8_t unk00[0x38];
};

void hkGeometryUtils_Node_Edge_operator_assign(Edge* dst, const Edge* src);

void hkArrayBase_hkGeometryUtils_Node_Edge_copy(Edge* dst, const Edge* src, int n)
{
    for (int i = 0; i < n; i++)
    {
        hkGeometryUtils_Node_Edge_operator_assign(&dst[i], &src[i]);
    }
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_copy

// @f4 0x141837930  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_copyFromArray {




namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

struct hkGeometryUtils {
    struct Node {
        struct Triangle {
            uint32_t unk00;
            uint32_t unk04;
            uint32_t unk08;
            uint32_t unk0c;
            uint32_t unk10;
            uint32_t unk14;
        };
    };
};

// src: PC_PDB_2019 0x141837930
template <>
hkArrayBase<hkGeometryUtils::Node::Triangle>&
hkArrayBase<hkGeometryUtils::Node::Triangle>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkGeometryUtils::Node::Triangle>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkGeometryUtils::Node::Triangle));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Triangle_copyFromArray

// @f4 0x141837b90  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkGeometryUtils_Node_Edge_hkContainerHeapAllocator_pushBack {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);
void hkGeometryUtils_Node_Edge_ctor(void*, void*);

void hkArray_hkGeometryUtils_Node_Edge_hkContainerHeapAllocator_pushBack(Object* apArg1, void* e)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, apArg1, 0x38);
    }
    if (((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x38)) != 0)
    {
        hkGeometryUtils_Node_Edge_ctor((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x38), e);
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArray_hkGeometryUtils_Node_Edge_hkContainerHeapAllocator_pushBack

// @f4 0x141837bf0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_pushBack {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, Object*, int);
void hkGeometryUtils_Node_ctor(void*, void*);

void hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_pushBack(Object* apArg1, void* e)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerTempAllocator_s_alloc, apArg1, 0x18);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24) != 0)
    {
        hkGeometryUtils_Node_ctor((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 24, e);
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArray_hkGeometryUtils_Node_hkContainerTempAllocator_pushBack

// @f4 0x141837c50  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkGeometryUtils_Node_Triangle_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void pushBack(const T& e) {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        ::new (this->m_data + this->m_size) T(e);
        this->m_size++;
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace hkGeometryUtils { struct Node { struct Triangle { int m_a, m_b, m_c, m_d, m_e, m_f; }; }; }
typedef hkGeometryUtils::Node::Triangle GTri;

// src: PC_PDB_2019 0x141837c50
template void hkArray<GTri, hkContainerHeapAllocator>::pushBack(const GTri& e);
}   // namespace ns_hkArray_hkGeometryUtils_Node_Triangle_hkContainerHeapAllocator_pushBack

// @f4 0x141837cd0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_pushBack {
struct Triangle
{
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    uint32_t m_material;
};

struct ItemArray
{
    Triangle* data;
    int32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, ItemArray*, int);

void hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_pushBack(ItemArray* array, const Triangle* e)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x10);

    Triangle* slot = array->data + array->size;
    slot->m_a = e->m_a;
    slot->m_b = e->m_b;
    slot->m_c = e->m_c;
    slot->m_material = e->m_material;

    ++array->size;
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_pushBack

// @f4 0x141837dd0  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *self;
  *self = *a;
  *a = value2;
  value1 = *(uint32_t *)(self + 1);
  *(uint32_t *)(self + 1) = *(uint32_t *)(a + 1);
  *(uint32_t *)(a + 1) = value1;
  value1 = *(uint32_t *)((int64_t)self + 0xc);
  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)((int64_t)a + 0xc);
  *(uint32_t *)((int64_t)a + 0xc) = value1;
  return;
}

// @f4 0x141837e00  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkVector4f_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *self;
  *self = *a;
  *a = value2;
  value1 = *(uint32_t *)(self + 1);
  *(uint32_t *)(self + 1) = *(uint32_t *)(a + 1);
  *(uint32_t *)(a + 1) = value1;
  value1 = *(uint32_t *)((int64_t)self + 0xc);
  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)((int64_t)a + 0xc);
  *(uint32_t *)((int64_t)a + 0xc) = value1;
  return;
}
