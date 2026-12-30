// Functions of Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include "shared/HashSlot.h"
#include "shared/ValueBuffer.h"
#include "shared/Less.h"
#include "shared/AllocatorVtable.h"
#include "fields/hkgpCgoInternal.h"
#include "types/hkGeometry.h"

// @f4 0x1419ef240  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:1415
namespace ns_hkMath_quadCos_hkgpCgoInternals {
extern "C" __declspec(align(16)) const float hkMath_hkSse_sinCoeff0[4];
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" __declspec(align(16)) const float hkMath_hkSse_cosCoeff0[4];
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" __declspec(align(16)) const float hkMath_hkSse_floatHalf[4];
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

// src: PC_PDB_2019 0x1419ef240
__m128 quadCos(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(hkMath_hkSse_cosCoeff0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(hkMath_hkSse_floatHalf), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = _mm_load_ps(hkMath_hkSse_sinCoeff0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath
}   // namespace ns_hkMath_quadCos_hkgpCgoInternals

// @f4 0x1419ef370  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2124
namespace ns_hkMath_cos_hkgpCgoInternals {
extern "C" const __m128 hkMath_hkSse_sinCoeff0;
extern "C" const __m128 hkMath_hkSse_sinCoeff1;
extern "C" const __m128 hkMath_hkSse_sinCoeff2;
extern "C" const __m128 hkMath_hkSse_cosCoeff0;
extern "C" const __m128 hkMath_hkSse_cosCoeff1;
extern "C" const __m128 hkMath_hkSse_cosCoeff2;
extern "C" const __m128 hkMath_hkSse_signMask;
extern "C" const __m128 hkMath_hkSse_fourOverPi;
extern "C" const __m128 hkMath_hkSse_DP1;
extern "C" const __m128 hkMath_hkSse_DP2;
extern "C" const __m128 hkMath_hkSse_DP3;
extern "C" const __m128 hkMath_hkSse_floatOne;
extern "C" const __m128 hkMath_hkSse_floatHalf;
extern "C" const __m128i hkMath_hkSse_intOne;

namespace hkMath {

__forceinline __m128 quadCosInl(const __m128& inX) {
    __m128 x = _mm_andnot_ps(hkMath_hkSse_signMask, inX);
    __m128 y = _mm_mul_ps(x, hkMath_hkSse_fourOverPi);

    __m128i one = hkMath_hkSse_intOne;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, hkMath_hkSse_DP1);
    __m128 xmm2 = _mm_mul_ps(y, hkMath_hkSse_DP2);
    __m128 xmm3 = _mm_mul_ps(y, hkMath_hkSse_DP3);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = hkMath_hkSse_cosCoeff0;
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff1);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, hkMath_hkSse_cosCoeff2);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(z, hkMath_hkSse_floatHalf);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, hkMath_hkSse_floatOne);

    __m128 y2 = hkMath_hkSse_sinCoeff0;
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff1);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, hkMath_hkSse_sinCoeff2);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, hkMath_hkSse_floatOne);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath

// src: PC_PDB_2019 0x1419ef370
namespace hkMath {
float cos(float r) {
    __m128 rr = _mm_load_ss(&r);
    return _mm_cvtss_f32(hkMath::quadCosInl(rr));
}

}  // namespace hkMath
}   // namespace ns_hkMath_cos_hkgpCgoInternals

// @f4 0x1419ef9d0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:188
namespace ns_hkgpCgoInternal_reset {
// Private layouts for the Havok geometry optimizer; not in the shared headers yet.
template <typename K, typename V, typename I, int N> struct hkSortedTree {
    char data[0x30];
    void clear(I mode);
};

class hkGeometry;
struct hkgpCgoInternal {
    struct ICustomMetric {
        virtual void slot0();
        virtual void onReset(hkgpCgoInternal* owner);
    };
    struct VertexInfo {
        char data[0x40];
        ~VertexInfo();
    };
    struct EdgeInfo {
        char data[0x20];
    };
    template <typename T> struct Array {
        T* data;
        int size;
        int capacityAndFlags;
        void clear()
        {
            T* elems = data;
            for (int i = size - 1; i >= 0; --i) {
                elems[i].~T();
            }
            size = 0;
        }
    };
    struct TriangleInfo { char data[0x40]; };
    struct Topology {
        virtual void v0();
        virtual void v1();
        virtual void v2();
        virtual void v3();
        virtual void clear();
        char body[0x90 - 8];
    };

    char m_config[0x50];
    ICustomMetric* m_cstMetric;
    hkGeometry* m_geometry;
    Topology m_topology;
    Array<VertexInfo> m_vertices;
    Array<TriangleInfo> m_triangles;
    Array<EdgeInfo> m_edgesStorage;
    hkSortedTree<EdgeInfo*, EdgeInfo, int, 16> m_edgesTree;
    Array<EdgeInfo*> m_invalidEdges;

    void reset();
};

// src: PC_PDB_2019 0x1419ef9d0
void hkgpCgoInternal::reset()
{
    if (m_cstMetric) {
        m_cstMetric->onReset(this);
    }
    m_geometry = 0;
    m_topology.clear();
    m_vertices.clear();
    m_triangles.clear();
    m_invalidEdges.clear();
    m_edgesTree.clear(0);
    m_edgesStorage.clear();
}
}   // namespace ns_hkgpCgoInternal_reset

// @f4 0x1419f15a0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:506
namespace ns_hkgpCgoInternal_getBestEdge {
extern float real_7f7fffee;

struct hkgpCgoInternal
{
    struct EdgeInfo
    {
        char unk00[0x20];
        float m_error;
    };
    struct TreeNode
    {
        EdgeInfo* m_key;
        int m_left;
        int m_right;
        int m_parent;
        int m_pad;
    };
    struct SortedTree
    {
        TreeNode* m_nodes;
        char pad[0xc];
        int m_root;
    };

    char unk00[0x120];
    SortedTree m_edgesTree;

    // src: PC_PDB_2019 0x1419f15a0
    EdgeInfo* getBestEdge();
};

// src: PC_PDB_2019 0x1419f15a0
hkgpCgoInternal::EdgeInfo* hkgpCgoInternal::getBestEdge()
{
    SortedTree* tree = &m_edgesTree;
    if (m_edgesTree.m_root != 0)
    {
        int node = tree->m_root;
        while (node != 0)
        {
            int left = tree->m_nodes[node].m_left;
            if (left == 0)
                break;
            node = left;
        }
        EdgeInfo* best = m_edgesTree.m_nodes[node].m_key;
        if (real_7f7fffee > best->m_error)
            return best;
    }
    return 0;
}
}   // namespace ns_hkgpCgoInternal_getBestEdge

// @f4 0x1419f1600  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:521
namespace ns_hkgpCgoInternal_getErrors {
namespace hkAlgorithm {
    template <typename T>
    class less {
    public:
        bool operator()(const T& a, const T& b) const { return a < b; }
    };

    template <typename T, typename Cmp>
    void quickSortRecursive(T* pArr, int lo, int hi, Cmp cmp);

    template <typename T, typename Cmp>
    inline void quickSort(T* pArr, int iSize, Cmp cmpLess) {
        if (iSize > 1) {
            quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
        }
    }

    template <typename T>
    inline void quickSort(T* pArr, int iSize) {
        quickSort(pArr, iSize, less<T>());
    }
}

struct Item_9f1600 {
    char pad[0x20];
    float m_val;
};

struct Slot_9f1600 {
    Item_9f1600* m_ptr;
    int m_freeIdx;
    int m_pad0;
    hkUint64 m_pad1;
};

struct Obj_9f1600 {
    char pad[0x120];
    hkArray<Slot_9f1600> m_slots;
    int m_firstFree;
    int m_numActive;

    int getFirst() const {
        for (int i = 1; i < m_slots.getSize(); ++i) {
            if (m_slots[i].m_freeIdx != i) {
                return i;
            }
        }
        return 0;
    }

    int getNext(int idx) const {
        if (idx == 0) {
            return 0;
        }
        for (int i = idx + 1; i < m_slots.getSize(); ++i) {
            if (m_slots[i].m_freeIdx != i) {
                return i;
            }
        }
        return 0;
    }

    void collect(hkArray<float>& out) const;
};

void Obj_9f1600::collect(hkArray<float>& errors) const {
    errors.clear();
    if (m_numActive == 0) {
        return;
    }
    for (int i = getFirst(); i != 0; i = getNext(i)) {
        errors.pushBack(m_slots[i].m_ptr->m_val);
    }
    hkAlgorithm::quickSort(errors.begin(), errors.getSize());
}
}   // namespace ns_hkgpCgoInternal_getErrors

// @f4 0x1419f2100  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:822
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpCgoInternal_updatePlane {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

struct hkgpIndexedMeshDefinitions
{
    struct IndexedVertex
    {
        unsigned char m_links[0x10];
        int m_index;
    };

    struct Triangle
    {
        unsigned char m_links[0x10];
        IndexedVertex* m_vertices[3];
        unsigned char m_topology[0x18];
        hkUint64 m_index;
        int m_set;
        int m_material;
        int m_flags;
        int m_lidx;
    };
};

class hkGeometry : public hkReferencedObject
{
public:
    hkArray<hkVector4f> m_vertices;
};

class hkgpCgoInternal
{
public:
    void updatePlane(const hkgpIndexedMeshDefinitions::Triangle* triangle);

private:

    struct TriangleInfo
    {
        hkVector4f m_plane;
        unsigned char m_simplificationData[0x30];
    };

    unsigned char m_configuration[0x2c];
    hkBool m_flipPlanes;
    unsigned char m_meshConfiguration[0x2b];
    hkGeometry* m_geometry;
    unsigned char m_simplifierData[0xa0];
    hkArray<TriangleInfo> m_triangles;
};

// src: PC_PDB_2019 0x1419f2100
void hkgpCgoInternal::updatePlane(const hkgpIndexedMeshDefinitions::Triangle* triangle)
{
    const hkVector4f* positions = m_geometry->m_vertices.begin();
    const hkVector4f& first = positions[triangle->m_vertices[0]->m_index];
    TriangleInfo& triangleInfo = m_triangles[static_cast<int>(triangle->m_index)];
    const bool flipPlane = m_flipPlanes;
    hkVector4f edge1;
    hkVector4f edge2;
    edge1.setSub(positions[triangle->m_vertices[1]->m_index], first);
    edge2.setSub(positions[triangle->m_vertices[2]->m_index], first);
    const int rotateXYZ = _MM_SHUFFLE(3, 0, 2, 1);
    const hkQuadFloat32 a = edge1.getQuad();
    const hkQuadFloat32 b = edge2.getQuad();
    const hkQuadFloat32 cross = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(b, b, rotateXYZ), a),
                                          _mm_mul_ps(_mm_shuffle_ps(a, a, rotateXYZ), b));
    hkVector4f plane(_mm_shuffle_ps(cross, cross, rotateXYZ));
    plane.normalize<3>();
    plane.setPlaneConstant(first);
    triangleInfo.m_plane = plane;
    if (flipPlane)
        triangleInfo.m_plane.setNeg<4>(plane);
}
}   // namespace ns_hkgpCgoInternal_updatePlane
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419f2230  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:831
namespace ns_hkgpCgoInternal_computeError {
class hkgpCgoInternal
{
public:
	void computeError(const hkArray<hkVector4f, hkContainerHeapAllocator>& planes, const hkVector4f& vertex, hkSimdFloat32& value) const;
};

// src: PC_PDB_2019 0x1419f2230
void hkgpCgoInternal::computeError(const hkArray<hkVector4f, hkContainerHeapAllocator>& planes, const hkVector4f& vertex, hkSimdFloat32& value) const
{
	hkVector4f x; x.setXYZ_W(vertex, hkVector4f::getConstant<HK_QUADREAL_1>());
	hkVector4f maxDistances; maxDistances.setZero();
	const int numPlanes = planes.getSize();
	int i = 0;
	for (; i < numPlanes - 3; i += 4)
	{
		hkVector4f distances;
		hkVector4UtilImpl<hkFloat32>::dot4_4vs4(planes[i + 0], x, planes[i + 1], x, planes[i + 2], x, planes[i + 3], x, distances);
		distances.mul(distances);
		maxDistances.setMax(maxDistances, distances);
	}
	hkSimdFloat32 maxDistance = maxDistances.horizontalMax<4>();
	for (; i < numPlanes; ++i)
	{
		const hkSimdFloat32 distance = planes[i].dot<4>(x);
		maxDistance.setMax(maxDistance, distance * distance);
	}
	value = maxDistance.sqrt();
}
}   // namespace ns_hkgpCgoInternal_computeError

// @f4 0x1419f2380  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:856
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpCgoInternal_projectVertex {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkgpCgo {
public:
    struct Tracker;
    struct Config {
        int m_semantic, m_combinator;
        float m_maxDistance, m_maxShrink, m_maxAngle, m_minEdgeRatio, m_maxAngleDrift;
        float m_weldDistance, m_updateThreshold, m_degenerateTolerance;
        int m_maxVertices;
        hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass, m_multiThreaded;
        hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries, m_decimateComponents;
        Tracker* m_tracker;
        int m_solverAccuracy;
        float m_minDistance, m_minConvergence;
        hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
    };
};
struct hkgpCgoInternal : hkgpCgo {
    Config m_config;
    bool projectVertex(const hkArray<hkVector4f>& planes, hkVector4f& vertex) const;
};
// src: PC_PDB_2019 0x1419f2380
bool hkgpCgoInternal::projectVertex(const hkArray<hkVector4f>& planes, hkVector4f& vertex) const {
    hkSimdFloat32 previousMovement = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    hkSimdFloat32 minimumDistance; minimumDistance.setFromFloat(m_config.m_minDistance);
    int iterations = planes.getSize();
    for (int iteration = 0; iteration < iterations; ++iteration) {
        hkVector4f projected = vertex;
        hkVector4fComparison changed; changed.set<hkVector4ComparisonMask::MASK_NONE>();
        for (int i = 0; i < planes.getSize(); ++i) {
            const hkVector4f& plane = planes[i];
            hkSimdFloat32 distance = plane.dot4xyz1(projected);
            hkVector4fComparison below = distance.less(minimumDistance);
            hkVector4f candidate; candidate.setSubMul(projected, plane, distance);
            projected.setSelect(below, candidate, projected);
            changed.setOr(changed, below);
        }
        if (!changed.anyIsSet()) return true;
        hkVector4f displacement; displacement.setSub(vertex, projected);
        hkSimdFloat32 movement = displacement.lengthSquared<3>();
        if (movement.isGreater(previousMovement)) return false;
        previousMovement = movement;
        vertex = projected;
    }
    return false;
}
}   // namespace ns_hkgpCgoInternal_projectVertex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419f24b0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:887
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkgpCgoInternal_processVertex {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

struct hkgpCgo {
  struct Config {
    int m_semantic, m_combinator;
    float m_maxDistance, m_maxShrink, m_maxAngle, m_minEdgeRatio, m_maxAngleDrift;
    float m_weldDistance, m_updateThreshold, m_degenerateTolerance;
    int m_maxVertices;
    hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass, m_multiThreaded;
    hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries, m_decimateComponents;
    void *m_tracker;
    int m_solverAccuracy;
    float m_minDistance, m_minConvergence;
    hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
  };
};
struct hkgpCgoInternal : hkgpCgo {
  Config m_config;
  struct ProcessConfig {
    hkArray<int> m_ring;
    hkArray<hkVector4f> m_planes;
    hkSimdFloat32 m_vtxError, m_vertexW;
    int m_edgeIndices[2];
    hkVector4f m_edgeVertices[2];
    int m_action;
    hkSimdFloat32 m_maxError;
    hkVector4f m_vertex;
  };
  struct ProcessedVertex {
    hkVector4f m_vertex;
    hkSimdFloat32 m_error;
    bool m_valid;
  };
  bool checkInside(const hkArray<hkVector4f> &, const hkVector4f &) const;
  void computeError(const hkArray<hkVector4f> &, const hkVector4f &, hkSimdFloat32 &) const;
  bool processVertex(const ProcessConfig &, const hkVector4f &, ProcessedVertex &) const;
};

inline hkSimdFloat32 hkcdPointSegmentDistanceSquared(const hkVector4f &point, const hkVector4f &lineStart,
                                                     const hkVector4f &lineEnd, hkVector4f *projectionOut) {
  hkVector4f delta, origin;
  delta.setSub(lineStart, lineEnd);
  origin.setSub(lineStart, point);
  hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
  fraction.setClampedZeroOne(fraction);
  hkVector4f &projection = origin;
  projection.subMul(delta, fraction);
  hkSimdFloat32 distanceSq = projection.lengthSquared<3>();
  if (projectionOut) {
    hkVector4f onLine;
    onLine.setAdd(point, projection);
    projectionOut->setXYZ_W(onLine, fraction);
  }
  return distanceSq;
}
// src: PC_PDB_2019 0x1419f24b0
bool hkgpCgoInternal::processVertex(const ProcessConfig &pcfg, const hkVector4f &vertexIn,
                                    ProcessedVertex &vertexOut) const {
  const hkSimdFloat32 maxShrink = hkSimdFloat32::fromFloat(m_config.m_maxShrink);
  const hkSimdFloat32 minDistance = hkSimdFloat32::fromFloat(m_config.m_minDistance);
  const hkSimdFloat32 maxDistance = hkSimdFloat32::fromFloat(m_config.m_maxDistance);
  hkVector4f &vertex = vertexOut.m_vertex;
  vertexOut.m_error = pcfg.m_maxError;
  vertexOut.m_vertex = vertexIn;
  vertexOut.m_valid = false;
  if (m_config.m_project && !checkInside(pcfg.m_planes, vertexIn))
    return false;
  if (!m_config.m_proportionalShrinking && !maxShrink.isEqualZero()) {
    hkVector4f projection;
    hkcdPointSegmentDistanceSquared(vertexOut.m_vertex, pcfg.m_edgeVertices[0], pcfg.m_edgeVertices[1],
                                    &projection);
    vertex.setInterpolate(vertex, projection, maxShrink);
  }
  hkSimdFloat32 error;
  computeError(pcfg.m_planes, vertexOut.m_vertex, error);
  if (m_config.m_useAccumulatedError)
    error.add(pcfg.m_vtxError);
  hkSimdFloat32 limit = pcfg.m_maxError;
  switch (m_config.m_semantic) {
  case 1:
    limit.setInterpolate(minDistance, maxDistance, pcfg.m_vertexW);
    break;
  case 2:
    limit = pcfg.m_vertexW;
    break;
  case 3:
    error.mul(pcfg.m_vertexW);
    break;
  case 4:
    error.add(pcfg.m_vertexW);
    break;
  }
  limit.setMin(limit, pcfg.m_maxError);
  if (error < limit) {
    vertexOut.m_error = error;
    vertexOut.m_valid = true;
    if (m_config.m_proportionalShrinking && !maxShrink.isEqualZero()) {
      hkSimdFloat32 amount = (error / limit) * maxShrink;
      amount.setClampedZeroOne(amount);
      hkVector4f projection;
      hkcdPointSegmentDistanceSquared(vertexOut.m_vertex, pcfg.m_edgeVertices[0], pcfg.m_edgeVertices[1],
                                      &projection);
      vertex.setInterpolate(vertex, projection, amount);
    }
  }
  return vertexOut.m_valid;
}
}   // namespace ns_hkgpCgoInternal_processVertex
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1419f2dd0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:1012
namespace ns_hkgpCgoInternal_checkInside {
extern const __m128 g_vectorfConstants_3_m128_f32_0;

namespace hkgpCgo { struct Config { unsigned char m_reserved[0x44]; hkReal m_minDistance; }; }
struct hkgpCgoInternal
{
    hkgpCgo::Config m_config;
    bool checkInside(const hkArray<hkVector4f, hkContainerHeapAllocator>& planes,
                     const hkVector4f& vertex) const;
};

// src: PC_PDB_2019 0x1419f2dd0
bool hkgpCgoInternal::checkInside(const hkArray<hkVector4f, hkContainerHeapAllocator>& planes,
                                  const hkVector4f& vertex) const
{
    hkSimdFloat32 minSimd; minSimd.m_real = _mm_load_ps1(&m_config.m_minDistance);
    hkVector4f point;
    point.m_quad = _mm_shuffle_ps(vertex.m_quad, _mm_unpackhi_ps(vertex.m_quad, g_vectorfConstants_3_m128_f32_0), 0xc4);
    hkVector4f minv; minv.setAll(minSimd);
    const int numPlanes = planes.getSize();
    int planeIndex = 0;
    for (hkInt64 i = 0; i < numPlanes - 3; i += 4)
    {
        hkVector4f distances;
        hkVector4Util::dot4_1vs4(point, planes[planeIndex], planes[planeIndex+1],
                                 planes[planeIndex+2], planes[planeIndex+3], distances);
        if (distances.less(minv).anyIsSet()) return false;
        planeIndex += 4;
    }
    for (; planeIndex < numPlanes; ++planeIndex)
    {
        hkSimdFloat32 dot = planes[planeIndex].dot4(point);
        if (dot < minv.getComponent<0>()) return false;
    }
    return true;
}
}   // namespace ns_hkgpCgoInternal_checkInside

// @f4 0x1419f2ef0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:535
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpCgoInternal_solveVertex {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkgpCgoInternal
{
public:
	struct HTriangle;

	struct Action
	{
		hkUint32 m_collapse : 1;
		hkUint32 m_solved : 1;
	};

	struct ProcessConfig
	{
		hkArray<HTriangle> m_ring;
		hkArray<hkVector4f> m_planes;
		hkSimdFloat32 m_vtxError;
		hkSimdFloat32 m_vertexW;
		int m_edgeIndices[2];
		hkUint8 m_pad48[0x50 - 0x48];
		hkVector4f m_edgeVertices[2];
		Action m_action;
		hkUint8 m_pad74[0x80 - 0x74];
		hkSimdFloat32 m_maxError;
		hkVector4f m_vertex;
	};

	struct ProcessedVertex
	{
		hkVector4f m_x;
		hkSimdFloat32 m_error;
		hkVector4f m_extra;
	};

	bool projectVertex(const hkArray<hkVector4f>& planes, hkVector4f& vertex) const;
	bool processVertex(const ProcessConfig& pcfg, const hkVector4f& vertex, ProcessedVertex& pv) const;
	bool solveVertex(ProcessConfig& pcfg, bool project, const hkVector4f& vertex) const;
};

// src: PC_PDB_2019 0x1419f2ef0
bool hkgpCgoInternal::solveVertex(ProcessConfig& pcfg, bool project, const hkVector4f& vertex) const
{
	hkVector4f position = vertex;
	if (!project || projectVertex(pcfg.m_planes, position))
	{
		ProcessedVertex pv;
		if (processVertex(pcfg, position, pv))
		{
			Action action;
			action.m_collapse = 0;
			action.m_solved = 1;
			pcfg.m_action = action;
			pcfg.m_vertex = pv.m_x;
			pcfg.m_maxError = pv.m_error;
			return true;
		}
	}
	return false;
}
}   // namespace ns_hkgpCgoInternal_solveVertex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419f3af0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:1170
int64_t hkgpCgoInternal_getEdgeInfo(int64_t self,int64_t *edge)
{
  int64_t value1;
  int64_t value2;
  uint64_t value3;
  int64_t value4;

  value1 = *edge;
  value4 = (int64_t)(int)edge[1];
  value2 = *(int64_t *)
           (*(int64_t *)&((fields::hkgpCgoInternal *)self)->m_triangles_m_data + 0x10 +
           (value4 + (int64_t)*(int *)(value1 + 0x40) * 8) * 8);
  if ((value2 == 0) &&
     (value3 = *(uint64_t *)(value1 + 0x28 + value4 * 8) & 0xfffffffffffffffc, value3 != 0)) {
    value2 = *(int64_t *)
             (*(int64_t *)&((fields::hkgpCgoInternal *)self)->m_triangles_m_data + 0x10 +
             ((uint64_t)(*(uint32_t *)(value1 + 0x28 + value4 * 8) & 3) +
             (int64_t)*(int *)(value3 + 0x40) * 8) * 8);
  }
  return value2;
}

// @f4 0x1419f3b40  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:1178
namespace ns_hkgpCgoInternal_setEdgeInfo {
struct Edge
{
    void* m0;
    int m8;
    int m_c;
};

struct EdgeInfo
{
    void* m0;
    void* m8;
};

struct MeshThing
{
    uint8_t pad0[0x40];
    int m40;
};

struct hkgpCgoInternal
{
    uint8_t pad0[0x100];
    void* m_triangles_m_data;
    void setEdgeInfo(Edge* apArg2, EdgeInfo* apArg3);
};

void hkgpCgoInternal::setEdgeInfo(Edge* edge, EdgeInfo* edgeInfo)
{
    if (edgeInfo != 0)
    {
        *edgeInfo = *(EdgeInfo*)edge;
    }
    __int64 m40 = *(int*)((uint8_t*)edge->m0 + 0x40);
    __int64 m8 = edge->m8;
    __int64 index = m40 * 8 + m8;
    ((void**)((uint8_t*)m_triangles_m_data + 0x10))[index] = edgeInfo;

    void* element = (uint8_t*)edge->m0 + (__int64)edge->m8 * 8;
    unsigned __int64 qword = *(unsigned __int64*)((uint8_t*)element + 0x28);
    if ((qword & 0xfffffffffffffffc) != 0)
    {
        MeshThing* ptr = (MeshThing*)(qword & 0xfffffffffffffffc);
        int flags = *(int*)((uint8_t*)element + 0x28) & 3;
        ((void**)((uint8_t*)m_triangles_m_data + 0x10))[ptr->m40 * 8 + flags] = 0;
    }
}
}   // namespace ns_hkgpCgoInternal_setEdgeInfo

// @f4 0x1419f3bb0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:1191
namespace ns_hkgpCgoInternal_invalidateEdgeInfo {
struct LocalPtrArray;

struct EdgeInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int32_t unk28;
    int32_t unk2c;
};

struct PtrArray {
    EdgeInfo** items;
    int32_t size;
    uint32_t sizeAndFlags;
};

struct Pool {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct hkgpCgoInternal {
    uint8_t unk000[0x120];
    Pool m_edgesTree;
    uint8_t unk150pad[0x150 - 0x120 - 0x20];
    PtrArray m_invalidEdges;
    uint32_t unk158;
    void invalidateEdgeInfo(EdgeInfo* entry);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,LocalPtrArray*,int32_t);
void hkSortedTree_removeNode_hkgpCgoInternal(Pool* pool, int32_t index);

void hkgpCgoInternal::invalidateEdgeInfo(EdgeInfo* edgeInfo)
{
    if (edgeInfo == 0)
        return;

    if (edgeInfo->unk2c != -1)
        return;

    edgeInfo->unk2c = m_invalidEdges.size;

    PtrArray* array = &m_invalidEdges;
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (LocalPtrArray*)array, 8);

    array->items[array->size] = edgeInfo;
    ++array->size;

    int32_t index = edgeInfo->unk28;
    if (index != 0)
    {
        Pool* pool = &m_edgesTree;
        hkSortedTree_removeNode_hkgpCgoInternal(pool, index);
        uint32_t freeHead = pool->unk18;
        uint64_t* slot = (uint64_t*)pool->unk00;
        *(uint32_t*)((uint8_t*)slot + index * 24 + 0x10) = freeHead;
        --pool->unk10;
        pool->unk18 = index;
        edgeInfo->unk28 = 0;
    }
}
}   // namespace ns_hkgpCgoInternal_invalidateEdgeInfo

// @f4 0x1419f3c80  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:1206
namespace ns_hkgpCgoInternal_removeEdgeInfoFromInvalidQueue {
template <class T>
inline void copyElements(T* dst, const T* src, int count)
{
    int n = count; while (n > 0) { *dst++ = *src++; --n; }
}


struct hkgpCgoInternal
{
    struct EdgeInfo
    {
        uint64_t m_edge[2];
        float m_vertex[4];
        float m_error;
        int m_action;
        int m_nodeIndex;
        int m_invalidIndex;
    };

    uint8_t m_config[80];
    void* m_cstMetric;
    hkGeometry* m_geometry;
    uint8_t m_topology[144];
    hkArrayBase<void*> m_vertices;
    hkArrayBase<void*> m_triangles;
    hkArrayBase<void*> m_edgesStorage;
    uint8_t m_edgesTree[48];
    hkArrayBase<EdgeInfo*> m_invalidEdges;

    void removeEdgeInfoFromInvalidQueue(EdgeInfo* edgeInfo);
};

// src: PC_PDB_2019 0x1419f3c80
void hkgpCgoInternal::removeEdgeInfoFromInvalidQueue(EdgeInfo* edgeInfo)
{
    if (edgeInfo->m_invalidIndex != -1)
    {
        m_invalidEdges.back()->m_invalidIndex = edgeInfo->m_invalidIndex;
        m_invalidEdges.removeAt(edgeInfo->m_invalidIndex);
        edgeInfo->m_invalidIndex = -1;
    }
}
}   // namespace ns_hkgpCgoInternal_removeEdgeInfoFromInvalidQueue

// @f4 0x1419f3ce0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:1217
namespace ns_hkgpCgoInternal_getRing {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkgpCgoInternal;
struct VertexInfo;

struct hkgpCgoInternal
{
    void getRing(int v0, int v1, void* ring) const;
    uint8_t pad0[0xf0];
    VertexInfo* m_vertices_m_data; // +0xf0
};

struct VertexInfo
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void computeUnionOfSortedArray_hkgpCgoInternal_HTriangle(void*, void*, void*);

// src: PC_PDB_2019 0x1419f3ce0
void hkgpCgoInternal::getRing(int v0, int v1, void* ring) const
{
    computeUnionOfSortedArray_hkgpCgoInternal_HTriangle((uint8_t*)&this->m_vertices_m_data->m10 + ((__int64)v0 << 6), (uint8_t*)&this->m_vertices_m_data->m10 + ((__int64)v1 << 6), ring);
}
}   // namespace ns_hkgpCgoInternal_getRing

// @f4 0x1419f4270  Havok/geometry/internal/algorithms/distance/hkcddistancepointline.inl:37
// Same point-segment projection as the verified Havok twin.
hkSimdFloat32 hkcdPointSegmentDistanceSquared_hkgpCgoInternals(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}

// @f4 0x1419f43f0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:64
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

// src: PC_PDB_2019 0x1419f43f0
void computePlaneSafe(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                      bool invert, hkVector4f& plane)
{
    hkVector4f edgeAB;
    edgeAB.setSub(b, a);
    hkVector4f edgeAC;
    edgeAC.setSub(c, a);

    hkVector4f normal;
    normal.setCross(edgeAB, edgeAC);
    normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
    plane.setXYZ_W(normal, -a.dot<3>(normal));
    if (invert)
        plane.setNeg<4>(plane);
}
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419f45e0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:86
extern __m128 g_vectorfConstants_2_m128_f32_0;

struct Vector4List
{
    __m128* data;
    int32_t count;
};

void projectOnPlanes(Vector4List* list, const __m128* input, __m128* output)
{
    __m128 acc = *input;
    int64_t count = list->count;
    if (count > 0)
    {
        __m128* data = list->data;
        __m128 limit = g_vectorfConstants_2_m128_f32_0;
        do
        {
            __m128 v = *data;
            data++;

            __m128 product = _mm_mul_ps(v, acc);
            __m128 swapped = _mm_unpackhi_ps(product, v);
            product = _mm_shuffle_ps(product, swapped, 0xc4);

            __m128 half = _mm_shuffle_ps(product, product, 0x4e);
            half = _mm_add_ps(half, product);
            __m128 quarter = _mm_shuffle_ps(half, half, 0xb1);
            quarter = _mm_add_ps(quarter, half);

            __m128 clamped = _mm_min_ps(limit, quarter);
            acc = _mm_sub_ps(acc, _mm_mul_ps(clamped, v));

            --count;
        } while (count != 0);
    }
    *output = acc;
}

// @f4 0x1419f4650  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:856
int hkMath_min2_int_int_hkgpCgoInternals(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}

// @f4 0x1419f4660  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:46
namespace ns_computeUnionOfSortedArray_hkgpCgoInternal_HTriangle {
// src: PC_PDB_2019 0x1419f4660


class hkMemoryAllocator {
public:
    int m_unused;
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& allocator, void* data, int capacity, int alignment);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

namespace hkgpCgoInternal {

struct HTriangle {
    int m_data[4];
};

struct SortedArray {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ArrayCollector {
    SortedArray* m_output;

    ArrayCollector(SortedArray& output) : m_output(&output) {}
};

} // namespace hkgpCgoInternal

using hkgpCgoInternal::SortedArray;
using hkgpCgoInternal::ArrayCollector;

void computeUnionOfSortedArray_hkgpCgoInternal_HTriangle_ArrayCollector(const SortedArray& a, const SortedArray& b, ArrayCollector& collector);

void computeUnionOfSortedArray_hkgpCgoInternal_HTriangle(const SortedArray& a, const SortedArray& b, SortedArray& output)
{
    int capacity = output.m_capacityAndFlags & 0x3fffffff;
    output.m_size = 0;
    int total = a.m_size + b.m_size;
    if (capacity < total) {
        int newCapacity = total;
        int grown = capacity + capacity;
        if (newCapacity < grown) {
            newCapacity = grown;
        }
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, &output.m_data, newCapacity, 8);
    }
    computeUnionOfSortedArray_hkgpCgoInternal_HTriangle_ArrayCollector(a, b, ArrayCollector(output));
}
}   // namespace ns_computeUnionOfSortedArray_hkgpCgoInternal_HTriangle

// @f4 0x1419f46f0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:46
namespace ns_computeUnionOfSortedArray_int {
struct HashSlot;
struct HashTable;

struct Counter
{
    int unk00;
    int unk04;
    int value;
};

struct Table
{
    int unk00;
    int unk04;
    int unk08;
    int count;
};

struct Slot
{
    Table* table;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);
void* computeUnionOfSortedArray_int_hkgpCgoInternal_ArrayCollector_int(Counter* first, Counter* second, Slot* slot);

void* computeUnionOfSortedArray_int(Counter* first, Counter* b, Table* output)
{
    int count = output->count;
    output->unk08 = 0;
    int capacity = first->value + b->value;
    count &= 0x3fffffff;

    Slot slot;
    if (count < capacity)
    {
        int doubled = count + count;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)&slot, &hkContainerHeapAllocator_s_alloc, (HashTable*)output, capacity, 4);
    }

    slot.table = output;
    return computeUnionOfSortedArray_int_hkgpCgoInternal_ArrayCollector_int(first, b, &slot);
}
}   // namespace ns_computeUnionOfSortedArray_int

// @f4 0x1419f4780  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:27
namespace ns_computeUnionOfSortedArray {
namespace hkgpIndexedMeshDefinitions {
struct Triangle {
  char topology[64];
  hkUlong m_index;
};
} // namespace hkgpIndexedMeshDefinitions
namespace hkgpCgoInternal {
struct HTriangle {
  hkgpIndexedMeshDefinitions::Triangle *m_triangle;
};
template <class T> struct ArrayCollector {
  hkArray<T> &m_items;
  void operator()(const T &item) const { m_items.pushBack(item); }
};
} // namespace hkgpCgoInternal
using namespace hkgpCgoInternal;
template <class T, class C>
void computeUnionOfSortedArray(const hkArray<T> &a, const hkArray<T> &b,
                               C &collector);
// src: PC_PDB_2019 0x1419f4780
template <>
void computeUnionOfSortedArray(const hkArray<HTriangle> &a,
                               const hkArray<HTriangle> &b,
                               ArrayCollector<HTriangle> &collector) {
  int i = 0, j = 0;
  const int nb = b.getSize();
  const int na = a.getSize();
  while (i < na && j < nb) {
    const HTriangle &lhs = a[i];
    const HTriangle &rhs = b[j];
    const hkUlong aIndex = lhs.m_triangle->m_index;
    const hkUlong bIndex = rhs.m_triangle->m_index;
    if (aIndex < bIndex) {
      collector(lhs);
      ++i;
    } else if (bIndex < aIndex) {
      collector(rhs);
      ++j;
    } else {
      collector(lhs);
      ++i;
      ++j;
    }
  }
  while (i < na)
    collector(a[i++]);
  while (j < nb)
    collector(b[j++]);
}
}   // namespace ns_computeUnionOfSortedArray

// @f4 0x1419f49e0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.cpp:27
namespace ns_computeUnionOfSortedArray_int_hkgpCgoInternal_ArrayCollector_int {
namespace hkgpCgoInternal
{
template <typename T>
struct ArrayCollector
{
    hkArray<T>* m_array;

    __forceinline void operator()(const T& value)
    {
        m_array->pushBack(value);
    }
};
}

template <typename T, typename Collector>
void computeUnionOfSortedArray(const hkArray<T>& a, const hkArray<T>& b, Collector& collector);

// src: PC_PDB_2019 0x1419f49e0
template <>
void computeUnionOfSortedArray<int, hkgpCgoInternal::ArrayCollector<int> >(
    const hkArray<int>& a, const hkArray<int>& b, hkgpCgoInternal::ArrayCollector<int>& collector)
{
    const int aSize = a.getSize();
    const int bSize = b.getSize();
    int i = 0;
    int j = 0;
    while (i < aSize && j < bSize)
    {
        if (a[i] < b[j])
        {
            collector(a[i]);
            ++i;
        }
        else if (b[j] < a[i])
        {
            collector(b[j]);
            ++j;
        }
        else
        {
            collector(a[i]);
            ++i;
            ++j;
        }
    }

    for (; i < aSize; ++i)
        collector(a[i]);
    for (; j < bSize; ++j)
        collector(b[j]);
}
}   // namespace ns_computeUnionOfSortedArray_int_hkgpCgoInternal_ArrayCollector_int

// @f4 0x1419f4de0  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_int_hkAlgorithm_less_int {
namespace hkAlgorithm
{
    template <class T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) const { return a < b; }
    };

    template <class T, class L>
    void quickSort(T* pArr, int iSize, L cmpLess);
}

// The float instantiation of the recursive sort (shares its code with the int one).
void hkAlgorithm_quickSortRecursive_int_hkAlgorithm_less_int(float* pArr, int lo, int hi, hkAlgorithm::less<float> cmpLess);

// src: PC_PDB_2019 0x1419f4de0
template <>
void hkAlgorithm::quickSort<float, hkAlgorithm::less<float> >(float* pArr, int iSize, hkAlgorithm::less<float> cmpLess)
{
    if (iSize > 1)
    {
        hkAlgorithm_quickSortRecursive_int_hkAlgorithm_less_int(pArr, 0, iSize - 1, cmpLess);
    }
}
}   // namespace ns_hkAlgorithm_quickSort_int_hkAlgorithm_less_int

// @f4 0x1419f4e20  Havok/common/base/algorithm/sort/hkSort.inl:143
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive_float_hkAlgorithm_less_float(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x1419f4e20
void hkAlgorithm_quickSort_float_hkAlgorithm_less_float(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive_float_hkAlgorithm_less_float(apData, 0, count - 1, less);
}

// @f4 0x1419f4e60  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_hkgpCgo {
// src: PC_PDB_2019 0x1419f4e60

// The element the sort orders.
struct HTriangle;


// The engine's recursive sorter, called by its original address.
extern void hkAlgorithm_quickSortRecursive_hkgpCgo(HTriangle* pArr, int lo, int hi, Less cmpLess);

// Sorts the array through the recursive sorter.
void hkAlgorithm_quickSort_hkgpCgo(HTriangle* pArr, int iSize, Less cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_hkgpCgo(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_hkgpCgo

// @f4 0x1419f4ea0  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_HTriangle {
// src: PC_PDB_2019 0x1419f4ea0

class HTriangle {
public:
    void* m_triangle;
};


extern void hkAlgorithm_quickSortRecursive_hkgpCgoInternal(HTriangle* pArr, int iFirst, int iLast, Less cmpLess);

void hkAlgorithm_quickSort_hkgpCgoInternal(HTriangle* pArr, int iSize, Less cmpLess) {
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_hkgpCgoInternal(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_HTriangle

// @f4 0x1419f4ec0  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_Set {
// src: PC_PDB_2019 0x1419f4ec0
// hkAlgorithm::quickSort<hkgpCgoInternal::Set, hkAlgorithm::greater<hkgpCgoInternal::Set>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T>
class greater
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

class hkgpCgoInternal
{
public:
	struct Set
	{
	};
};

template void hkAlgorithm::quickSort<hkgpCgoInternal::Set, hkAlgorithm::greater<hkgpCgoInternal::Set>>(hkgpCgoInternal::Set* pArr, int iSize, hkAlgorithm::greater<hkgpCgoInternal::Set> cmpLess);
}   // namespace ns_hkAlgorithm_quickSort_Set

// @f4 0x1419f4ee0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_int_hkAlgorithm_less_int {
namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x1419f4ee0
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<int, less<int> >(int* pArr, int d, int h, less<int> cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_int_hkAlgorithm_less_int

// @f4 0x1419f51c0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_HTriangle {
namespace hkgpCgoInternal {

struct Triangle {
    uint64_t uiPad00[8];
    uint64_t uiKey;
};

struct HTriangle {
    Triangle* pTriangle;
};

}

namespace hkAlgorithm {

template <typename T>
struct less {
    bool operator()(const T& arA, const T& arB) const {
        return arA.pTriangle->uiKey < arB.pTriangle->uiKey;
    }
};

void quickSortRecursive(
    hkgpCgoInternal::HTriangle* pArr,
    int d,
    int h,
    less<hkgpCgoInternal::HTriangle> cmpLess)
{
    begin:
    int i = h;
    int j = d;
    hkgpCgoInternal::HTriangle str = pArr[(d + h) >> 1];

    do
    {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j)
        {
            if (i != j)
            {
                hkgpCgoInternal::HTriangle zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i)
    {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h)
    {
        d = j;
        goto begin;
    }
}

}
}   // namespace ns_hkAlgorithm_quickSortRecursive_HTriangle

// @f4 0x1419f53a0  Havok/common/base/container/tree/hksortedtree.inl:224
namespace ns_hkSortedTree_traverseMinMax {
extern const float real_7f7fffee;

namespace hkgpCgoInternal
{
    // src: PDB 1.10.155
    struct EdgeInfo
    {
        char m_edge[0x10];       // hkgpIndexedMeshDefinitions::Edge
        hkVector4f m_vertex;     // midpoint of the edge
        float m_error;           // collapse error
    };

    // src: PDB 1.10.155
    struct ErrorCollector
    {
        hkArray<float, hkContainerHeapAllocator> m_values;
    };
}

// src: PDB 1.10.155
template <typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
    struct Node
    {
        T m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
    int m_size;
    INDEX m_root;
};

typedef hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkgpCgoInternal::EdgeInfo, int, 16> Tree;

void hkSortedTree_traverseMinMax(const Tree* tree, hkgpCgoInternal::ErrorCollector* functor, int root)
{
    const float maxError = real_7f7fffee;

    for (;;)
    {
        if (root == 0)
            root = tree->m_root;

        if (root == 0)
            return;

        const Tree::Node& node = tree->m_nodes[root];

        if (node.m_children[0] != 0)
            hkSortedTree_traverseMinMax(tree, functor, node.m_children[0]);

        if (node.m_value->m_error < maxError)
            functor->m_values.pushBack(node.m_value->m_error);

        if (node.m_children[1] == 0)
            return;

        root = node.m_children[1];
    }
}
}   // namespace ns_hkSortedTree_traverseMinMax

// @f4 0x1419f5660  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_float_128_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_float_128_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_float_128_hkContainerHeapAllocator_dtor

// @f4 0x1419f56d0
namespace ns_hkgpCgoInternal_ErrorCollector_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419f56d0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkgpCgoInternal_ErrorCollector_dtor

// @f4 0x1419f5740
namespace ns_hkgpCgoInternal_ProcessConfig_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];


struct hkVector4f_9f5740
{
    uint8_t data[16];
};

struct HTriangle
{
    uint8_t data[8];
};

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

enum hkgpCgoInternal_Action;

namespace hkgpCgoInternal
{

struct ProcessConfig
{
    hkArray<HTriangle> m_ring;
    hkArray<hkVector4f_9f5740> m_planes;
    hkSimdFloat32* m_vtxError;
    hkSimdFloat32* m_vertexW;
    uint8_t pad40[0x60];
    hkgpCgoInternal_Action* m_action;
    hkSimdFloat32* m_maxError;
    hkVector4f_9f5740* m_vertex;

    ~ProcessConfig();
};

// src: PC_PDB_2019 0x1419f5740
ProcessConfig::~ProcessConfig()
{
    m_planes.clearAndDeallocate();
    m_ring.clearAndDeallocate();
}

}
}   // namespace ns_hkgpCgoInternal_ProcessConfig_dtor

// @f4 0x1419f57d0  Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue.h:55
namespace ns_hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x58));
  return;
}
}   // namespace ns_hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_operator_new

// @f4 0x1419f5800  Havok/common/internal/geometryprocessing/jobqueue/hkgpJobQueue.h:55
namespace ns_hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_operator_delete {
// hkgpIndexedMesh::EdgeBarrier::operator delete  // src: PC_PDB_2019 0x1419f5800

extern unsigned hkMemoryRouter_s_memoryRouter;               // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);


// Allocator object (vtable pointer + implementation data)
struct Allocator
{
    AllocatorVtable* vtable;
};

namespace hkgpIndexedMesh
{
    struct EdgeBarrier
    {
        static void operator delete(void* p, unsigned __int64 nbytes);
    };
}

void hkgpIndexedMesh::EdgeBarrier::operator delete(void* p, unsigned __int64 nbytes) // src: PC_PDB_2019 0x1419f5800
{
    if (p != nullptr)
    {
        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, p, 88);
    }
}
}   // namespace ns_hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_operator_delete

// @f4 0x1419f5840  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.h:122
namespace ns_hkgpIndexedMesh_EdgeBarrier_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkgpIndexedMesh_EdgeBarrier_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkgpIndexedMesh_EdgeBarrier_operator_delete

// @f4 0x1419f5880  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.h:133
namespace ns_hkgpCgoInternal_ICollapse_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkgpCgoInternal_ICollapse_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkgpCgoInternal_ICollapse_operator_delete

// @f4 0x1419f5a40  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.h:194
namespace ns_hkgpCgoInternal_ArrayCollector_int_operator_call {
struct LocalPtrArray;

void hkArrayUtil_reserveMore(void*,LocalPtrArray*,int32_t);
extern uint8_t hkContainerHeapAllocator_s_alloc;

struct IntArray
{
    int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
inline void constructWithCopy(T* p, int n, const T& value)
{
    for (int i = 0; i < n; ++i)
    {
        p[i] = value;
    }
}

namespace hkgpCgoInternal
{
    // src: PC_PDB_2019 0x1419f5a40
    template <typename T>
    struct ArrayCollector
    {
        void operator()(const T& item);

        IntArray& m_items;
    };
}

// src: PC_PDB_2019 0x1419f5a40
template <>
void hkgpCgoInternal::ArrayCollector<int>::operator()(const int& item)
{
    IntArray& items = m_items;
    if (items.m_size == (items.m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (LocalPtrArray*)&items, sizeof(int));
    }
    constructWithCopy(items.m_data + items.m_size, 1, item);
    items.m_size++;
}
}   // namespace ns_hkgpCgoInternal_ArrayCollector_int_operator_call

// @f4 0x1419f5a90  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.h:194
namespace ns_hkgpCgoInternal_ArrayCollector_hkgpCgoInternal_HTriangle_operator_call {
struct LocalPtrArray;

struct PtrArray {
    uint64_t* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

struct PtrArrayOwner {
    PtrArray* array;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,LocalPtrArray*,int32_t);

void hkgpCgoInternal_ArrayCollector_hkgpCgoInternal_HTriangle_operator_call(PtrArrayOwner* owner, const uint64_t* item)
{
    PtrArray* array = owner->array;

    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (LocalPtrArray*)array, 8);

    uint64_t* slot = &array->data[array->size];
    if (slot != 0)
        *slot = *item;
    ++array->size;
}
}   // namespace ns_hkgpCgoInternal_ArrayCollector_hkgpCgoInternal_HTriangle_operator_call

// @f4 0x1419f5b50  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.h:181
namespace ns_hkgpCgoInternal_ErrorCollector_operator_call {
struct LocalPtrArray;

struct IntArray {
    int32_t* data;
    uint32_t size;
    uint32_t capacity;
};

struct FloatHolder {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t value;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
extern float real_7f7fffee;
void hkArrayUtil_reserveMore(void*,LocalPtrArray*,int32_t);

void hkgpCgoInternal_ErrorCollector_operator_call(IntArray* array, uint32_t index, FloatHolder* ei)
{
    if (real_7f7fffee > *(float*)&ei->value)
    {
        if (array->size == (array->capacity & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (LocalPtrArray*)array, 4);

        array->data[(int64_t)(int32_t)array->size] = ei->value;
        array->size++;
    }
}
}   // namespace ns_hkgpCgoInternal_ErrorCollector_operator_call

// @f4 0x1419f5bc0
namespace ns_hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkgpJobQueue_IJob_dtor(void* self);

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
    hkgpJobQueue_IJob_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x58);
    }
    return self;
}
}   // namespace ns_hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_scalar_deleting_dtor

// @f4 0x1419f5c10
namespace ns_hkgpIndexedMesh_EdgeBarrier_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkgpIndexedMesh_EdgeBarrier_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpIndexedMesh_EdgeBarrier_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpIndexedMesh_EdgeBarrier_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkgpIndexedMesh_EdgeBarrier_scalar_deleting_dtor

// @f4 0x1419f5c50
namespace ns_hkgpCgoInternal_ICollapse_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkgpIndexedMesh_IVertexRemoval_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkgpCgoInternal_ICollapse_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkgpIndexedMesh_IVertexRemoval_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace ns_hkgpCgoInternal_ICollapse_scalar_deleting_dtor

// @f4 0x1419f5c90  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkgpCgoInternal_TriangleInfo_expandOne {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one uninitialized element and returns it.
    // src: PC_PDB_2019 0x1419f5c90
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkgpCgoInternal {
struct TriangleInfo
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};
}

template hkgpCgoInternal::TriangleInfo& hkArrayBase<hkgpCgoInternal::TriangleInfo>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkgpCgoInternal_TriangleInfo_expandOne

// @f4 0x1419f5ce0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_pushBack {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkgpCgoInternal { struct EdgeInfo; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1419f5ce0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpCgoInternal::EdgeInfo*>::_pushBack(hkMemoryAllocator& alloc, hkgpCgoInternal::EdgeInfo* const& t);
}   // namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_pushBack

// @f4 0x1419f5d30  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkgpCgoInternal_HTriangle_pushBack {
struct LocalPtrArray {
    void** items;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayUtil_reserveMore(void* lock, LocalPtrArray* array, int32_t itemSize);

void hkArrayBase_hkgpCgoInternal_HTriangle_pushBack(LocalPtrArray* array, void* alloc, void** t)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *t;
    ++array->size;
}
}   // namespace ns_hkArrayBase_hkgpCgoInternal_HTriangle_pushBack

// @f4 0x1419f5d90  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_reserve_hkgpCgoInternals {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkgpCgoInternal_EdgeInfo_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_reserve_hkgpCgoInternals

// @f4 0x1419f5de0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Edge_reserve {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419f5de0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkgpIndexedMeshDefinitions_Edge_reserve

// @f4 0x1419f5e30  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_reserve_hkgpCgoInternals_2 {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419f5e30
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_reserve_hkgpCgoInternals_2

// @f4 0x1419f5e80  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkgpCgoInternal_HTriangle_reserve {
struct HashSlot;
struct HashTable;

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
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkgpCgoInternal_HTriangle_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpCgoInternal_HTriangle_reserve

// @f4 0x1419f5ed0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkgpCgoInternal_Set_reserve {
struct HashSlot;
struct HashTable;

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
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkgpCgoInternal_Set_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkgpCgoInternal_Set_reserve

// @f4 0x1419f5f20  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkgpCgoInternal_TriangleInfo_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419f5f20
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkgpCgoInternal_TriangleInfo_reserve

// @f4 0x1419f5f70  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkgpCgoInternal_VertexInfo_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419f5f70
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkgpCgoInternal_VertexInfo_reserve

// @f4 0x1419f5fc0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkAabb_reserve {
struct HashSlot;
struct HashTable;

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
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkAabb_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkAabb_reserve

// @f4 0x1419f6010  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_setSize_hkgpCgoInternals {
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419f6010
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
}   // namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_setSize_hkgpCgoInternals

// @f4 0x1419f6070  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_setSize_hkgpCgoInternals_2 {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1419f6070
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}


namespace hkgpCgoInternal
{
    // A 48-byte edge record; construction clears its two flag bits.
    struct EdgeInfo
    {
        EdgeInfo()
        {
            m_flagA = 0;
            m_flagB = 0;
        }

        uint64_t     unk00;
        uint64_t     unk08;
        uint64_t     unk10;
        uint64_t     unk18;
        unsigned int unk20;
        unsigned int m_flagA : 1;
        unsigned int m_flagB : 1;
        unsigned int m_bits : 30;
        uint64_t     unk28;
    };
}

template void hkArrayBase<hkgpCgoInternal::EdgeInfo>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkgpCgoInternal_EdgeInfo_setSize_hkgpCgoInternals_2

// @f4 0x1419f6100  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkgpCgoInternal_Set_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419f6100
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
}   // namespace ns_hkArrayBase_hkgpCgoInternal_Set_setSize

// @f4 0x1419f6160  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkgpCgoInternal_TriangleInfo_setSize {
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419f6160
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
}   // namespace ns_hkArrayBase_hkgpCgoInternal_TriangleInfo_setSize

// @f4 0x1419f61c0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkgpCgoInternal_VertexInfo_setSize {

struct hkResult {
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
    int m_enum;
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i) {
            ::new ((t + i)) T();
        }
    }

    template <typename T>
    static void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i) {
            t[i].~T();
        }
    }
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
        return hkResult(0);
    }

    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    _reserve(alloc, n);
    hkArrayUtil::destruct(m_data + n, m_size - n);
    hkArrayUtil::construct(m_data + m_size, n - m_size);
    m_size = n;
}

namespace hkgpCgoInternal {
struct VertexInfo {
    ~VertexInfo();

    hkArrayBase<int> m_a;
    hkArrayBase<int> m_b;
    hkArrayBase<int> m_c;
    char m_pad30[0x10];
};
}

// src: PC_PDB_2019 0x1419f61c0
template void hkArrayBase<hkgpCgoInternal::VertexInfo>::_setSize(hkMemoryAllocator&, int);
}   // namespace ns_hkArrayBase_hkgpCgoInternal_VertexInfo_setSize

// @f4 0x1419f62b0  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkAabb_setSize {



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copy-constructs n elements from tcopy (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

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

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x1419f62b0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};




template void hkArrayBase<hkAabb>::_setSize(hkMemoryAllocator& alloc, int n, hkAabb const& fill);
}   // namespace ns_hkArrayBase_hkAabb_setSize

// @f4 0x1419f63e0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkgpCgoInternal_TriangleInfo_hkContainerHeapAllocator_expandOne {

class hkgpCgoInternal
{
public:
    struct EdgeInfo;
    struct TriangleInfo
    {
        hkVector4f m_plane;
        EdgeInfo* m_edges[3];
        int m_planes[3];
        int m_cid;
        bool m_removed;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1419f63e0
template <>
hkgpCgoInternal::TriangleInfo& hkArray<hkgpCgoInternal::TriangleInfo, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkgpCgoInternal::TriangleInfo));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkgpCgoInternal_TriangleInfo_hkContainerHeapAllocator_expandOne

// @f4 0x1419f65c0  Havok/common/base/container/tree/hksortedtree.inl:60
void hkSortedTree_preAllocateNodes_hkgpCgoInternal(int64_t *a1,int a2);
void hkSortedTree_insertNode(int64_t *a1,int a2);

int32_t hkSortedTree_insert(int64_t *self,int64_t *value)
{
  if ((int32_t)self[3] == 0) {
    hkSortedTree_preAllocateNodes_hkgpCgoInternal(self,0x10);
  }
  int32_t i1 = (int32_t)self[3];
  int64_t nodes = self[0];
  uint32_t freeIndex = *(uint32_t*)(nodes + ((int64_t)(int32_t)self[3] + (int64_t)(int32_t)self[3] * 2) * 8 + 0x10);
  *(int32_t*)((uint8_t*)self + 0x18) = (int32_t)freeIndex;
  *(int64_t*)(nodes + ((int64_t)i1 + (int64_t)i1 * 2) * 8) = *value;
  hkSortedTree_insertNode(self,i1);
  ++*(int32_t*)((uint8_t*)self + 0x10);
  return i1;
}

// @f4 0x1419f6720  Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh.h:125
namespace ns_hkgpIndexedMesh_EdgeBarrier_isBlocked {
// src: PC_PDB_2019 0x1419f6720 - only the declarations this function needs.
namespace hkgpIndexedMeshDefinitions {

struct Edge {
    uint64_t data[2];  // size 0x10
};

} // namespace hkgpIndexedMeshDefinitions

namespace hkgpIndexedMesh {

// src: PC_PDB_2019 0x1419f6720 - barrier interface, virtual function slot 1.
struct EdgeBarrier {
    virtual bool isBlocked(hkgpIndexedMeshDefinitions::Edge e) const;
};

} // namespace hkgpIndexedMesh

bool hkgpIndexedMesh::EdgeBarrier::isBlocked(hkgpIndexedMeshDefinitions::Edge e) const // src: PC_PDB_2019 0x1419f6720
{
    return false;
}
}   // namespace ns_hkgpIndexedMesh_EdgeBarrier_isBlocked

// @f4 0x1419f6730  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.h:75
namespace ns_hkgpCgoInternal_Action_isLocked {
// src: PC_PDB_2019 0x1419f6730
//
// hkgpCgoInternal::Action::isLocked: an action counts as locked while it is
// neither flipped nor collapsed.


namespace hkgpCgoInternal
{
	class Action
	{
	public:
		hkBool isLocked() const;

	private:
		unsigned int m_flip     : 1;   // +0x00 bit 0
		unsigned int m_collapse : 1;   // +0x00 bit 1
	};
}

hkBool hkgpCgoInternal::Action::isLocked() const
{
	return hkBool((m_flip | m_collapse) == 0);
}
}   // namespace ns_hkgpCgoInternal_Action_isLocked

// @f4 0x1419f6750  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkgpCgoInternal_EdgeInfo_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkgpCgoInternal_EdgeInfo_hkContainerHeapAllocator_pushBack

// @f4 0x1419f67b0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkgpCgoInternal_HTriangle_hkContainerHeapAllocator_pushBack {
struct PtrArray;

struct EntryArray {
    uint64_t* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PtrArray*,int32_t);

void hkArray_hkgpCgoInternal_HTriangle_hkContainerHeapAllocator_pushBack(EntryArray* array, const uint64_t* e)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PtrArray*)array, 8);

    uint64_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *e;
    ++array->size;
}
}   // namespace ns_hkArray_hkgpCgoInternal_HTriangle_hkContainerHeapAllocator_pushBack

// @f4 0x1419f6810  Havok/common/base/container/tree/hksortedtree.inl:98
namespace ns_hkSortedTree_remove_hkgpCgoInternal {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
    uint8_t pad14[0x4];
    int m18; // +0x18
};

void hkSortedTree_removeNode_hkgpCgoInternal(void*, int);

void hkSortedTree_remove_hkgpCgoInternal(Object* apArg1, int nodeIndex)
{
    hkSortedTree_removeNode_hkgpCgoInternal(apArg1, nodeIndex);
    (*(int*)((uint8_t*)apArg1->m0 + (3 * (__int64)nodeIndex) * 8 + 0x10)) = apArg1->m18;
    int value2;
    value2 = apArg1->m18;
    apArg1->m18 = nodeIndex;
    --apArg1->m10;
}
}   // namespace ns_hkSortedTree_remove_hkgpCgoInternal

// @f4 0x1419f6930  Havok/common/base/container/tree/hksortedtree.inl:287
namespace ns_hkSortedTree_removeNode_hkgpCgoInternal {
// src: PC_PDB_2019 0x1419f6930

struct  hkSortedTreeBase
{
	 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkSortedTreeBase)); ; return obj; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { ; ; hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkSortedTreeBase)); } } __forceinline void* __cdecl operator new(hk_size_t n, void* p){ ; return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { }  class MustEndWithSemiColon;

	struct CompareValues
	{
		template <typename T>
		static __forceinline int	compare(const T& a, const T& b) { return a < b ? -1 : (b < a ? 1 : 0); }
	};


	struct ComparePointers
	{
		template <typename T>
		static __forceinline int	compare(const T& a, const T& b) { return (*a) < (*b) ? -1 : ((*b) < (*a) ? 1 : 0); }
	};


	struct Prng
	{

		__forceinline				Prng() { reset(); }
		__forceinline void		reset()	{ m_x=123456789; m_y=234567891; m_z=345678912; m_w=456789123; m_c=0; }
		__forceinline hkUint32	nextUint32();
		__forceinline hkInt32		nextInt32() { return hkInt32(nextUint32() >> 1); }

		hkUint32	m_x, m_y, m_z, m_w, m_c;
	};
};


template <typename T, typename COMP = hkSortedTreeBase::CompareValues, typename INDEX = int, int GROWTH = 16>
struct	hkSortedTree : hkSortedTreeBase
{
	 __forceinline void* __cdecl operator new(hk_size_t nbytes) { ; void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkSortedTree)); ; return obj; } __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { ; ; hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkSortedTree)); } } __forceinline void* __cdecl operator new(hk_size_t n, void* p){ ; return p; } __forceinline void* __cdecl operator new[](hk_size_t, void* p){ return p; } __forceinline void __cdecl operator delete(void*, void*) { } __forceinline void __cdecl operator delete[](void*, void*) { }  class MustEndWithSemiColon;


	struct Node
	{
		T		m_value;
		INDEX	m_children[2];
		INDEX	m_parent;
	};


								hkSortedTree(int numNodes = 0) { clear(numNodes); }


	__forceinline void					clear(int numNodes = 0);


	__forceinline int			getSize() const { return m_size; }


	__forceinline void					preAllocateNodes(int count);


	__forceinline INDEX				insert(const T& value);


	__forceinline void					update(INDEX nodeIndex);


	__forceinline void					update(INDEX nodeIndex, const T& newValue);


	__forceinline void					remove(INDEX nodeIndex);

	__forceinline void					optimize(int count = 0, int iterations = 1);


	__forceinline INDEX				find(const T& value) const;


	__forceinline INDEX				find(const T& value, INDEX& closest, int& iterations) const;


	__forceinline INDEX		getRoot() const { return m_root; }


	__forceinline	const Node&	getNode(INDEX index) const { return m_nodes[index]; }


	__forceinline	const T&	getValue(INDEX index) const { return getNode(index).m_value; }


	__forceinline	T&			getValue(INDEX index) { return m_nodes[index].m_value; }


	__forceinline INDEX				getMin() const;


	__forceinline INDEX				getMax() const;


	__forceinline INDEX				getFirst() const;


	__forceinline INDEX				getNext(INDEX nodeIndex) const;


	template <typename FUNCTOR>
	__forceinline void					traverseMinMax(FUNCTOR& functor, INDEX root = 0) const;


	template <typename FUNCTOR>
	__forceinline void					traverseMaxMin(FUNCTOR& functor, INDEX root = 0) const;

	__forceinline void					insertNode(INDEX nodeIndex);


	__forceinline void					removeNode(INDEX nodeIndex);


	__forceinline bool					checkIntegrity() const;

	hkArray<Node>	m_nodes;
	int				m_size;
	INDEX			m_root;
	INDEX			m_free;
	Prng			m_prng;
};

__forceinline hkUint32	hkSortedTreeBase::Prng::nextUint32()
{
	m_y ^= (m_y<<5);
	m_y ^= (m_y>>7);
	m_y ^= (m_y<<22);
	const hkInt32 t = (hkInt32) (m_z + m_w + m_c);
	m_z =	m_w;
	m_c =	t < 0 ? 1 : 0;
	m_w =	(hkUint32) (t & 2147483647);
	m_x +=	1411392427;

	return m_x + m_y + m_w;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void					hkSortedTree<T,COMP,INDEX,GROWTH>::clear(int numNodes)
{
	m_root = 0;
	m_free = 0;
	m_size = 0;
	m_prng.reset();
	m_nodes.clearAndDeallocate();
	m_nodes.expandOne();
	preAllocateNodes(numNodes);
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void	hkSortedTree<T,COMP,INDEX,GROWTH>::preAllocateNodes(int count)
{
	if(count)
	{
		const int	first = m_nodes.getSize();
		const int	last = first + count-1;
		m_nodes.expandBy(count);
		for(int i=first; i< last; ++i)
		{
			m_nodes[i].m_parent			=	i+1;
			m_nodes[i].m_children[0]	=	(INDEX)i;
		}
		m_nodes[last].m_parent		= m_free;
		m_nodes[last].m_children[0]	= (INDEX)last;
		m_free = first;
	}
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::insert(const T& value)
{
	if(!m_free) preAllocateNodes(GROWTH);

	INDEX	nodeIndex = m_free; m_free = m_nodes[m_free].m_parent;

	m_nodes[nodeIndex].m_value = value;

	insertNode(nodeIndex);

	++m_size;

	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void		hkSortedTree<T,COMP,INDEX,GROWTH>::update(INDEX nodeIndex)
{
	;

	removeNode(nodeIndex);
	insertNode(nodeIndex);
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void		hkSortedTree<T,COMP,INDEX,GROWTH>::update(INDEX nodeIndex, const T& newValue)
{
	;

	removeNode(nodeIndex);
	m_nodes[nodeIndex].m_value = newValue;
	insertNode(nodeIndex);
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void		hkSortedTree<T,COMP,INDEX,GROWTH>::remove(INDEX nodeIndex)
{
	;

	removeNode(nodeIndex);

	m_nodes[nodeIndex].m_parent	=	m_free;
	m_free						=	nodeIndex;
	--m_size;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void		hkSortedTree<T,COMP,INDEX,GROWTH>::optimize(int count, int iterations)
{
	if(count <= 0) count = getSize();

	hkArray<INDEX>	nodes; nodes.reserve(count);
	for(int iteration = 0; iteration < iterations; ++iteration)
	{
		for(int i=0; i<count && m_root; ++i)
		{
			const hkUint32	path = m_prng.nextUint32();
			INDEX			nodeIndex = m_root;
			for(hkUint32 j=0; ;++j)
			{
				const int	side = (path >> (j&31)) & 1;
				const INDEX	next = m_nodes[nodeIndex].m_children[side];
				if(next)
					nodeIndex = next;
				else
					break;
			}
			nodes.pushBackUnchecked(nodeIndex);
			removeNode(nodeIndex);
		}

		while(nodes.getSize())
		{
			const int j = m_prng.nextInt32() % nodes.getSize();
			insertNode(nodes[j]);
			nodes.removeAt(j);
		}
	}
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::find(const T& value) const
{
	INDEX	nodeIndex = m_root;
	while(nodeIndex)
	{
		const Node&	node = m_nodes[nodeIndex];
		const int	comp = COMP::compare(value, node.m_value);

		if(comp == 0)		break;
		else if(comp < 0)	nodeIndex = node.m_children[0];
		else				nodeIndex = node.m_children[1];

	}
	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::find(const T& value, INDEX& closest, int& iterations) const
{
	INDEX	nodeIndex = m_root;
	closest		=	nodeIndex;
	iterations	=	0;
	while(nodeIndex)
	{
		++iterations;

		const Node&	node = m_nodes[nodeIndex];
		const int	comp = COMP::compare(value, node.m_value);

		if(comp == 0)		break;
		else if(comp < 0)	closest = nodeIndex , nodeIndex = node.m_children[0];
		else				closest = nodeIndex , nodeIndex = node.m_children[1];

	}
	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::getMin() const
{
	INDEX	nodeIndex = m_root;
	while(nodeIndex && m_nodes[nodeIndex].m_children[0]) nodeIndex = m_nodes[nodeIndex].m_children[0];
	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX	hkSortedTree<T,COMP,INDEX,GROWTH>::getMax() const
{
	INDEX	nodeIndex = m_root;
	while(nodeIndex && m_nodes[nodeIndex].m_children[1]) nodeIndex = m_nodes[nodeIndex].m_children[1];
	return nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX		hkSortedTree<T,COMP,INDEX,GROWTH>::getFirst() const
{
	for(int i=1; i<m_nodes.getSize(); ++i) if(m_nodes[i].m_children[0] != (INDEX)i) return (INDEX)i;
	return 0;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX		hkSortedTree<T,COMP,INDEX,GROWTH>::getNext(INDEX nodeIndex) const
{
	if(nodeIndex)
	{
		for(int i=nodeIndex+1; i<m_nodes.getSize(); ++i) if(m_nodes[i].m_children[0] != (INDEX)i) return (INDEX)i;
	}
	return 0;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
template <typename FUNCTOR>
__forceinline void			hkSortedTree<T,COMP,INDEX,GROWTH>::traverseMinMax(FUNCTOR& functor, INDEX root) const
{
	if(!root) root = m_root;
	if(root)
	{
		const Node& node = m_nodes[root];
		if(node.m_children[0]) traverseMinMax(functor, node.m_children[0]);
		functor(root, node.m_value);
		if(node.m_children[1]) traverseMinMax(functor, node.m_children[1]);
	}
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
template <typename FUNCTOR>
__forceinline void			hkSortedTree<T,COMP,INDEX,GROWTH>::traverseMaxMin(FUNCTOR& functor, INDEX root) const
{
	if(!root) root = m_root;
	if(root)
	{
		const Node& node = m_nodes[root];
		if(node.m_children[1]) traverseMaxMin(functor, node.m_children[1]);
		functor(root, node.m_value);
		if(node.m_children[0]) traverseMaxMin(functor, node.m_children[0]);
	}
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void	hkSortedTree<T,COMP,INDEX,GROWTH>::insertNode(INDEX nodeIndex)
{
	Node&	node = m_nodes[nodeIndex];
	if(m_root)
	{
		INDEX	parentIndex = m_root;
		for(;;)
		{
			Node&		parent = m_nodes[parentIndex];
			const int	side = COMP::compare(node.m_value, parent.m_value) < 0 ? 0 : 1;

			if(parent.m_children[side])
			{
				parentIndex = parent.m_children[side];
			}
			else
			{
				parent.m_children[side]	=	nodeIndex;
				node.m_parent			=	parentIndex;
				break;
			}
		}
	}
	else
	{
		m_root			=	nodeIndex;
		node.m_parent	=	0;
	}
	node.m_children[0] =
	node.m_children[1] = 0;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline void	hkSortedTree<T,COMP,INDEX,GROWTH>::removeNode(INDEX nodeIndex)
{
	Node&	node = m_nodes[nodeIndex];
	INDEX	parentIndex = node.m_parent;
	INDEX&	parentRef = parentIndex ? (m_nodes[parentIndex].m_children[0] == nodeIndex ? m_nodes[parentIndex].m_children[0] : m_nodes[parentIndex].m_children[1]) : m_root;

	if(node.m_children[0])
	{
		if(node.m_children[1])
		{
			const int	side = m_prng.nextInt32() & 1;
			const int	opp = 1 - side;

			INDEX		sideIndex = node.m_children[side];
			while(m_nodes[sideIndex].m_children[opp]) sideIndex = m_nodes[sideIndex].m_children[opp];

			m_nodes[sideIndex].m_children[opp]		=	node.m_children[opp];
			m_nodes[node.m_children[opp]].m_parent	=	sideIndex;

			parentRef					=	node.m_children[side];
			m_nodes[parentRef].m_parent	=	parentIndex;
		}
		else
		{
			parentRef					=	node.m_children[0];
			m_nodes[parentRef].m_parent	=	parentIndex;
		}
	}
	else
	{
		if(node.m_children[1])
		{
			parentRef					=	node.m_children[1];
			m_nodes[parentRef].m_parent	=	parentIndex;
		}
		else
		{
			parentRef	=	0;
		}
	}

	node.m_parent		= 0;
	node.m_children[0]	= nodeIndex;
}


template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline bool			hkSortedTree<T,COMP,INDEX,GROWTH>::checkIntegrity() const
{
	INDEX		minValue = getFirst();
	INDEX		maxValue = getFirst();
	const char*	error = 0;

	for(INDEX i=getFirst(); i && !error; i=getNext(i))
	{
		const Node&	node = m_nodes[i];

		if(COMP::compare(node.m_value,m_nodes[minValue].m_value) < 0) minValue = i;
		if(COMP::compare(node.m_value,m_nodes[maxValue].m_value) > 0) maxValue = i;

		if(COMP::compare(m_nodes[find(node.m_value)].m_value , node.m_value) != 0)
			{ error = "Failed to lookup by value."; goto catchError; };

		if(node.m_children[0])
		{
			const Node&	c0 = m_nodes[node.m_children[0]];
			if(c0.m_parent != i)
				{ error = "Invalid link with left child."; goto catchError; };
			if(COMP::compare(node.m_value, c0.m_value) < 0)
				{ error = "Invalid left value wrt. parent."; goto catchError; };
		}
		if(node.m_children[1])
		{
			const Node&	c1 = m_nodes[node.m_children[1]];
			if(c1.m_parent != i)
				{ error = "Invalid link with right child."; goto catchError; };
			if(COMP::compare(node.m_value, c1.m_value) > 0)
				{ error = "Invalid right child value wrt. parent."; goto catchError; };
		}
	}

	if(minValue && maxValue)
	{
		if(COMP::compare(getValue(minValue) , getValue(getMin())) != 0)
			{ error = "Invalid min-bound."; goto catchError; };
		if(COMP::compare(getValue(maxValue) , getValue(getMax())) != 0)
			{ error = "Invalid max-bound."; goto catchError; };
	}

	return true;


	catchError: {}

	;

	return false;
}

namespace hkgpCgoInternal { struct EdgeInfo { unsigned long long x; }; }
void (hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkSortedTreeBase::CompareValues, int, 10>::* g_rm)(int) = &hkSortedTree<hkgpCgoInternal::EdgeInfo*, hkSortedTreeBase::CompareValues, int, 10>::removeNode;
}   // namespace ns_hkSortedTree_removeNode_hkgpCgoInternal

// @f4 0x1419f6af0  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.h:138
namespace ns_hkgpCgoInternal_ICollapse_removeVertex {
namespace hkgpIndexedMeshDefinitions {
struct Vertex;
}

namespace hkgpCgoInternal {

class ICollapse {
public:
    virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex* vertex);
};

} // namespace hkgpCgoInternal

// src: PC_PDB_2019 0x1419f6af0
void hkgpCgoInternal::ICollapse::removeVertex(hkgpIndexedMeshDefinitions::Vertex* vertex) {}
}   // namespace ns_hkgpCgoInternal_ICollapse_removeVertex

// @f4 0x1419f6b00  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkgpCgoInternal_EdgeInfo_hkContainerHeapAllocator_reserve {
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
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int size);
    hkResult reserveImpl(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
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
namespace hkgpCgoInternal { struct EdgeInfo; }

// src: PC_PDB_2019 0x1419f6b00
template <>
hkResult hkArray<hkgpCgoInternal::EdgeInfo*, hkContainerHeapAllocator>::reserve(int size) {
    return reserveImpl(size);
}
}   // namespace ns_hkArray_hkgpCgoInternal_EdgeInfo_hkContainerHeapAllocator_reserve

// @f4 0x1419f6b60  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkgpIndexedMeshDefinitions_Edge_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1419f6b60
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkgpIndexedMeshDefinitions_Edge_hkContainerHeapAllocator_reserve

// @f4 0x1419f6bc0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkgpCgoInternal_HTriangle_hkContainerHeapAllocator_reserve {
struct LocalHashSlot;
struct LocalHashTable;
struct HashSlot;
struct HashTable;

struct HashSlotCopy
{
    uint32_t value;
};

struct HashTableCopy
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*, void*, LocalHashTable*, int, int);

HashSlotCopy* hkArray_hkgpCgoInternal_HTriangle_hkContainerHeapAllocator_reserve(HashTableCopy* table, HashSlotCopy* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve(reinterpret_cast<LocalHashSlot*>((HashSlot*)slot), &hkContainerHeapAllocator_s_alloc, reinterpret_cast<LocalHashTable*>((HashTable*)table), size, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_hkgpCgoInternal_HTriangle_hkContainerHeapAllocator_reserve

// @f4 0x1419f6e70  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkgpCgoInternal_EdgeInfo_hkContainerHeapAllocator_setSize_hkgpCgoInternals {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1419f6e70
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
}   // namespace ns_hkArray_hkgpCgoInternal_EdgeInfo_hkContainerHeapAllocator_setSize_hkgpCgoInternals

// @f4 0x1419f6f60  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkgpCgoInternal_Set_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1419f6f60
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
}   // namespace ns_hkArray_hkgpCgoInternal_Set_hkContainerHeapAllocator_setSize

// @f4 0x1419f6fc0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkgpCgoInternal_TriangleInfo_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1419f6fc0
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
}   // namespace ns_hkArray_hkgpCgoInternal_TriangleInfo_hkContainerHeapAllocator_setSize

// @f4 0x1419f7020  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkgpCgoInternal_VertexInfo_hkContainerHeapAllocator_setSize {
// src: PC_PDB_2019 0x1419f7020 (hkArray<hkgpCgoInternal::VertexInfo,hkContainerHeapAllocator>::setSize)

class hkMemoryAllocator;

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc


// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArrayUtil)
namespace hkArrayUtil
{
    template <class T>
    inline void destruct(T* p, int numElements)
    {
        for (int i = numElements - 1; i >= 0; i--)
            p[i].~T();
    }

    template <class T>
    inline void construct(T* p, int numElements)
    {
        for (int i = 0; i < numElements; i++)
            new (p + i) T;
    }
}

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    struct Allocator
    {
        static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
    };
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
        }
        hkArrayUtil::destruct<T>(m_data + n, m_size - n);
        hkArrayUtil::construct<T>(m_data + m_size, n - m_size);
        m_size = n;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size);
};

template <class T, class Allocator>
void hkArray<T, Allocator>::setSize(int size)
{
    this->_setSize(Allocator::Allocator::get(this), size);
}

namespace hkgpCgoInternal
{
    // src: PC_PDB_2019 (hkgpCgoInternal::VertexInfo); member names are reasoned
    struct VertexInfo
    {
        ~VertexInfo();

        hkArrayBase<int> m_triangles;   // 00
        hkArrayBase<int> m_edges;       // 10
        hkArrayBase<int> m_vertices;    // 20
        float m_cost[4];                // 30
    };
}

template void hkArray<hkgpCgoInternal::VertexInfo, hkContainerHeapAllocator>::setSize(int size);
}   // namespace ns_hkArray_hkgpCgoInternal_VertexInfo_hkContainerHeapAllocator_setSize

// @f4 0x1419f71b0  Havok/common/base/container/array/hkarray.inl:590
void hkArray_int_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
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

// @f4 0x1419f71e0  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkgpCgoInternal_HTriangle_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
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

// @f4 0x1419f7210  Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals.h:46
namespace ns_hkgpCgoInternal_HTriangle_triangle {
namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;
}

namespace hkgpCgoInternal
{
    struct HTriangle
    {
        hkgpIndexedMeshDefinitions::Triangle* m_triangle;

        hkgpIndexedMeshDefinitions::Triangle* triangle() const;
    };

    // src: PC_PDB_2019 0x1419f7210
    hkgpIndexedMeshDefinitions::Triangle* HTriangle::triangle() const
    {
        return m_triangle;
    }
}
}   // namespace ns_hkgpCgoInternal_HTriangle_triangle
