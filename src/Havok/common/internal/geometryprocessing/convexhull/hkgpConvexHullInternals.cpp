// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>

// @f4 0x141980d80  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_Vertex {
// src: PC_PDB_2019 0x141980d80
// hkAlgorithm::quickSort<hkgpConvexHullImpl::Vertex, hkAlgorithm::less<hkgpConvexHullImpl::Vertex>>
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

class hkgpConvexHullImpl
{
public:
	struct Vertex
	{
	};
};

template void hkAlgorithm::quickSort<hkgpConvexHullImpl::Vertex, hkAlgorithm::less<hkgpConvexHullImpl::Vertex>>(hkgpConvexHullImpl::Vertex* pArr, int iSize, hkAlgorithm::less<hkgpConvexHullImpl::Vertex> cmpLess);
}   // namespace ns_hkAlgorithm_quickSort_Vertex

// @f4 0x141980da0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkgpConvexHullImpl_Vertex {
// src: PC_PDB_2019 0x141980da0

namespace hkgpConvexHullImpl {
struct HullVertexNodeBase {
    void* m_next;
    void* m_prev;
    __forceinline void operator=(const HullVertexNodeBase&) {}
};

struct HullVertex : public HullVertexNodeBase {
    hkVector4f m_source;
    int m_x[3];
    float m_scratch;
    int m_refs;
    int m_index;

    __forceinline int operator<(const HullVertex& o) const {
        for (int k = 0; k < 3; ++k) {
            if (m_x[k] < o.m_x[k]) return 1;
            if (m_x[k] > o.m_x[k]) return 0;
        }
        return 0;
    }
};
}

namespace hkAlgorithm {
template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};
template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}

typedef hkAlgorithm::less<hkgpConvexHullImpl::HullVertex> CmpFn_t;

template <>
void hkAlgorithm::quickSortRecursive<hkgpConvexHullImpl::HullVertex, CmpFn_t>(
    hkgpConvexHullImpl::HullVertex* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hkgpConvexHullImpl::HullVertex str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hkgpConvexHullImpl::HullVertex* pi = pArr + i;
                hkgpConvexHullImpl::HullVertex* pj = pArr + j;
                __declspec(align(16)) hkgpConvexHullImpl::HullVertex zal;
                zal = *pi;
                *pi = *pj;
                *pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkgpConvexHullImpl_Vertex

// @f4 0x1419810d0  Havok/common/base/container/array/hkarray.inl:583
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkArray_operator_assign_hkgpConvexHullImpl {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x1419810d0); algorithm per Havok 2014.1 SDK Common/Base/Container/Array/hkArray.inl:576 (hkArray::operator=(const hkArray&); PDB line map 583-586) calling copyFromArray TypeIsClass (hkArray.inl:136). Real name hkArray<hkgpConvexHullImpl::Vertex,hkContainerHeapAllocator>::operator=; written as FUN_ because the shared symbol map has no name for 0x1419810d0.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkgpConvexHullImpl
{
    struct Item
    {
        Item* m_next;     // 0x0
        Item* m_prev;     // 0x8
        Item() {}
        Item(const Item&) {}
        Item& operator=(const Item&) { return *this; }
    };
    struct Vertex : public Item
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];         // 0x20
        float m_scratch;    // 0x2c
        int m_refs;         // 0x30
        int m_index;        // 0x34
    };
};

typedef hkArray<hkgpConvexHullImpl::Vertex, hkContainerHeapAllocator> VertexArray;
VertexArray& hkArray_operator_assign_hkgpConvexHullImpl(VertexArray& self, const VertexArray& a) { self = a; return self; }

}   // namespace ns_hkArray_operator_assign_hkgpConvexHullImpl
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419815f0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:50
// src: PC_PDB_2019 0x1419815f0 (declaration types; members are read and written at byte offsets)

uint8_t* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Triangle(uint8_t*);

uint8_t* hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullImpl_Triangle_hkgpConvexHullInternals(uint8_t* self)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* triangle;
    uint8_t* triangle2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x1000) == (uint64_t)0)) {
            triangle = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Triangle(self);
            v0 = triangle;
        } else {
            v0 = (uint8_t*)t0;
        }
        v1 = v0;
    } else {
        triangle2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Triangle(self);
        v1 = triangle2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = *(uint64_t*)(v1 + 0x1000);
        *(uint64_t*)(v1 + 0x1000) = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x70) = (uint64_t)v1;
        *(uint32_t*)(v1 + 0x1018) = (*(uint32_t*)(v1 + 0x1018) + 1);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x58) = 0xffffffffu;
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x64) = 0xffffffffu;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = *(uint64_t*)(self + 0x8);
        t4 = *(uint64_t*)(self + 0x8);
        if ((t4 != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = t3;
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
        *(uint64_t*)(self + 0x8) = t3;
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}

// @f4 0x141981670  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:50
int64_t hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Vertex(void);

void Help_1(int64_t * pl1, int64_t * a1)
{
    *pl1 = *(a1 + 1);
    if (a1[1]) {
        *(int64_t **)(a1[1] + 8) = pl1;
    }
    ++*(uint32_t *)((((uint8_t *)a1)) + 0x10);
    *(a1 + 1) = (int64_t)pl1;
}

int64_t * hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullImpl_hkgpConvexHull_hkgpConvexHullInternals(int64_t *self)
{
    int64_t * __restrict ret_p2;

    {
      int64_t l2;

      l2 = *self;
      if ((l2 == 0) || (*(int64_t *)(0xa00 + l2) == 0)) {
          l2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Vertex();
      }
      if (l2 != 0) {
          int64_t *pl1;
          pl1 = *(int64_t **)(0xa00 + l2);
          *(int64_t *)(l2 + 0xa00) = *pl1;
          pl1[8] = l2;
          ++*(uint32_t *)(l2 + 0xa18);
          *(uint32_t *)((bool *)pl1 + 0x2c) = 0;
          *(uint32_t *)((char *)pl1 + 0x34) = 0xffffffff;
          (&*(1 + pl1))[0] = 0;
          Help_1(pl1, self);
          { ret_p2 = pl1; goto exit_p2; }
      }
    }
    ret_p2 = (int64_t *)0x0;
    exit_p2:
    return ret_p2;
}

// @f4 0x1419816f0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:178
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullImpl_Triangle_hkgpConvexHullInternals {
struct Node
{
    Node* next;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    int32_t unk58;
    int32_t unk5c;
    int32_t unk60;
    int32_t unk64;
    int32_t unk68;
    int32_t unk6c;
    void* owner;
};

struct PoolBlock
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

struct Pool
{
    PoolBlock block000;
    PoolBlock block080;
    PoolBlock block100;
    PoolBlock block180;
    PoolBlock block200;
    PoolBlock block280;
    PoolBlock block300;
    PoolBlock block380;
    PoolBlock block400;
    PoolBlock block480;
    PoolBlock block500;
    PoolBlock block580;
    PoolBlock block600;
    PoolBlock block680;
    PoolBlock block700;
    PoolBlock block780;
    PoolBlock block800;
    PoolBlock block880;
    PoolBlock block900;
    PoolBlock block980;
    PoolBlock blocka00;
    PoolBlock blocka80;
    PoolBlock blockb00;
    PoolBlock blockb80;
    PoolBlock blockc00;
    PoolBlock blockc80;
    PoolBlock blockd00;
    PoolBlock blockd80;
    PoolBlock blocke00;
    PoolBlock blocke80;
    PoolBlock blockf00;
    PoolBlock blockf80;
    Node* head;
    uint64_t unk1008;
    uint64_t unk1010;
    uint32_t count;
};

struct Owner
{
    Pool* pool;
};

Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Triangle(Owner* owner);

Node* hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullImpl_Triangle(Owner* owner)
{
    Pool* pool = owner->pool;
    if (!pool || !pool->head)
        pool = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Triangle(owner);
    if (pool)
    {
        Node* node = pool->head;
        pool->head = node->next;
        node->owner = pool;
        ++pool->count;
        node->unk58 = -1;
        node->unk64 = -1;
        return node;
    }
    return 0;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullImpl_Triangle_hkgpConvexHullInternals

// @f4 0x141981750  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:178
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullImpl_Vertex_hkgpConvexHullInternals {
struct Manager;

struct Node
{
    Node* next;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    Manager* owner;
};

struct Manager
{
    uint8_t unk00[0xa00];
    Node* freeList;
    uint8_t unkA08[0x10];
    uint32_t count;
};

struct Holder
{
    Manager* manager;
};

Manager* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Vertex();

Node* hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullInternals(Holder* holder)
{
    Manager* manager = holder->manager;

    if (manager == 0 || manager->freeList == 0)
        manager = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHullImpl_Vertex();

    if (manager != 0)
    {
        Node* node = manager->freeList;
        manager->freeList = node->next;
        node->owner = manager;
        ++manager->count;
        node->unk2c = 0;
        node->unk34 = 0xffffffff;
        return node;
    }
    return 0;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullImpl_Vertex_hkgpConvexHullInternals

// @f4 0x1419817b0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:784
namespace ns_hkgpConvexHullImpl_clearHorizon {
class hkgpConvexHull;
class hkgpConvexHullImpl {
public:
  struct Vertex;
  struct Triangle;
  template <class T, int N> struct Pool {
    char m_blocks[N];
    void *m_free;
    Pool *m_prev, *m_next;
    int m_used;
  };
  typedef Pool<Vertex, 0xa00> VertexPool;
  typedef Pool<Triangle, 0x1000> TrianglePool;
  template <class T, class P> struct Storage {
    struct Item {
      __declspec(align(16)) char m_object[(sizeof(T) + 15) & ~15];
      P *m_pool;
    };
    P *m_pool;
    T *m_first;
    int m_count;
    __forceinline void release(T *p) {
      T *next = p->m_next, *previous = p->m_prev;
      if (next)
        next->m_prev = previous;
      if (previous)
        previous->m_next = next;
      else
        m_first = next;
      --m_count;
      P *pool = reinterpret_cast<Item *>(p)->m_pool;
      if (!--pool->m_used) {
        if (pool->m_prev)
          pool->m_prev->m_next = pool->m_next;
        else
          m_pool = pool->m_next;
        if (pool->m_next)
          pool->m_next->m_prev = pool->m_prev;
        hkContainerHeapAllocator().get(this).blockFree(pool, sizeof(P));
      }
    }
  };
  struct Edge;
  char m_config[16];
  hkgpConvexHull* m_hull;
  struct Mesh {
    void *vtable;
    hkUint32 referenceInfo[2];
    Storage<Vertex, VertexPool> vertices;
    Storage<Triangle, TrianglePool> triangles;
  } m_mesh;
  char m_geometryProperties[0x1e0 - 0x58];
  int m_dimensions, m_pid;
  void clearHorizon(const Vertex &, const Edge &, Edge &);
};
struct hkgpConvexHullImpl::Vertex {
  Vertex *m_next, *m_prev;
  hkVector4f m_source;
  int m_x[3];
  float m_scratch;
  int m_refs, m_index;
};
struct hkgpConvexHullImpl::Triangle {
  Triangle *m_next, *m_prev;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
  struct HullPlane {
    int m_c[3];
    hkInt64 m_d;
    int m_index;
    hkInt64 distance(const Vertex &v) const {
      return hkInt64(m_c[0]) * v.m_x[0] + hkInt64(m_c[1]) * v.m_x[1] +
             hkInt64(m_c[2]) * v.m_x[2] + m_d;
    }
  } m_plane;
  int m_pid, m_index;
};
struct hkgpConvexHullImpl::Edge {
  Triangle *m_triangle;
  int m_index;
  Edge Next() const {
    Edge e;
    e.m_triangle = m_triangle;
    e.m_index = (9 >> (m_index * 2)) & 3;
    return e;
  }
  Edge Prev() const {
    Edge e;
    e.m_triangle = m_triangle;
    e.m_index = (18 >> (m_index * 2)) & 3;
    return e;
  }
  Edge Adjacent() const {
    hkUlong p = m_triangle->m_links[m_index];
    Edge e;
    e.m_index = int(p) & 3;
    e.m_triangle = reinterpret_cast<Triangle *>(p & ~hkUlong(3));
    return e;
  }
  void Unlink() const {
    if (m_triangle->m_links[m_index] & ~hkUlong(3)) {
      Edge other = Adjacent();
      other.m_triangle->m_links[other.m_index] = 0;
    }
    m_triangle->m_links[m_index] = 0;
  }
};

// src: PC_PDB_2019 0x1419817b0
void hkgpConvexHullImpl::clearHorizon(const Vertex &vertex, const Edge &root,
                                      Edge &horizon) {
  if (!root.m_triangle || root.m_triangle->m_pid == m_pid)
    return;
  root.m_triangle->m_pid = m_pid;
  if (root.m_triangle->m_plane.distance(vertex) >= 0) {
    clearHorizon(vertex, root.Adjacent(), horizon);
    clearHorizon(vertex, root.Next().Adjacent(), horizon);
    clearHorizon(vertex, root.Prev().Adjacent(), horizon);
    root.Unlink();
    root.Next().Unlink();
    root.Prev().Unlink();
    Triangle *face = root.m_triangle;
    for (int i = 0; i < 3; ++i) {
      const int &references = face->m_vertices[i]->m_refs;
      --face->m_vertices[i]->m_refs;
      if (!references)
        m_mesh.vertices.release(face->m_vertices[i]);
    }
    m_mesh.triangles.release(face);
  } else
    horizon = root;
}
}   // namespace ns_hkgpConvexHullImpl_clearHorizon

// @f4 0x141981ad0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:601
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpConvexHullImpl_computeProjectionPlane {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkgpConvexHullImpl
{
public:
    void computeProjectionPlane(const hkVector4f* points, int numPoints, hkVector4f& plane);
};

// src: PC_PDB_2019 0x141981ad0
void hkgpConvexHullImpl::computeProjectionPlane(const hkVector4f* points, int numPoints, hkVector4f& planeOut)
{
    hkSimdFloat32 areaSquaredThreshold;
    areaSquaredThreshold.setFromFloat(1.0e-5f);
    planeOut.setZero();
    hkSimdFloat32 bestAreaSquared;
    bestAreaSquared.setZero();

    for (int i = 0; i < numPoints; ++i) {
        const hkVector4f origin = points[i];
        for (int j = i + 1; j < numPoints; ++j) {
            hkVector4f edgeAB;
            edgeAB.setSub(points[j], origin);
            for (int k = j + 1; k < numPoints; ++k) {
                hkVector4f edgeAC;
                edgeAC.setSub(points[k], origin);
                hkVector4f normal;
                normal.setCross(edgeAB, edgeAC);
                const hkSimdFloat32 areaSquared = normal.lengthSquared<3>();
                if (areaSquared.isGreater(bestAreaSquared)) {
                    planeOut = normal;
                    bestAreaSquared = areaSquared;
                    if (areaSquared.isGreater(areaSquaredThreshold)) {
                        i = j = k = numPoints;
                    }
                }
            }
        }
    }

    if (!planeOut.normalizeIfNotZero<3>()) {
        planeOut = hkVector4f::getConstant<HK_QUADREAL_1000>();
    }
    planeOut.setW(-planeOut.dot<3>(points[0]));
}
}   // namespace ns_hkgpConvexHullImpl_computeProjectionPlane
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141981cf0  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_copy {

class hkgpConvexHull
{
public:
    struct Vertex
    {
    };
};

struct hkgpAbstractMeshDefinitions
{
    // List item: the links belong to the owning list and are not copied by assignment.
    template<typename T, typename BASE>
    struct Vertex : public BASE
    {
        Vertex& operator=(const Vertex&) { return *this; }

        T* m_prev;
        T* m_next;
    };
};

class hkgpConvexHullImpl
{
public:
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
};

template<typename T>
class hkArrayBase
{
public:
    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x141981cf0
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpConvexHullImpl::Vertex>::copy(hkgpConvexHullImpl::Vertex* dst, const hkgpConvexHullImpl::Vertex* src, int n);
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_copy

// @f4 0x141983840  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:732
namespace ns_hkgpConvexHullImpl_insert {
namespace hkGeometryProcessing
{
    template<class T, int N, class Alloc>
    struct PoolAllocator
    {
        struct Item
        {
            __declspec(align(16)) unsigned char m_data[sizeof(T)];
            __declspec(align(16)) void* m_pool;
        };
        struct Pool
        {
            Item m_items[N];
            Item* m_free;
            Pool* m_links[2];
            int m_used;
        };
        Pool* m_firstPool;

        inline T* allocate()
        {
            Pool* p = m_firstPool;
            if (!p || !p->m_free)
                p = allocateNewPool();
            if (p)
            {
                Item* item = p->m_free;
                p->m_free = *reinterpret_cast<Item**>(item->m_data);
                item->m_pool = p;
                ++p->m_used;
                return new (item->m_data) T();
            }
            return 0;
        }
    private:
        Pool* allocateNewPool();
    };
}

namespace hkgpAbstractMeshDefinitions
{
    template<class T, class Base, class Pool = hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >
    struct List
    {
        struct Item : Base
        {
            T* m_next;
            T* m_prev;
            inline void operator=(const Item&) {}
        };
        Pool m_allocator;
        T* m_used;
        int m_numUsed;
        unsigned m_uid;

        T* allocate();
        inline T* allocateInline()
        {
            T* t = m_allocator.allocate();
            if (t)
            {
                t->m_prev = 0;
                t->m_next = m_used;
                if (m_used) m_used->m_prev = t;
                ++m_numUsed;
                m_used = t;
            }
            return t;
        }
    };

    template<class V, class B>
    struct Vertex : List<V, B>::Item {};

    template<class T, class B, class P>
    struct Triangle : List<T, B>::Item
    {
        P m_vertices[3];
        hkUint64 m_links[3];
    };
}

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        bool m_allowLowerDimensions;
        bool m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        bool m_setSourceIndices;
        bool m_buildIndices;
        bool m_buildMassProperties;
        bool m_sortInputs;
        bool m_internalInputs;
        bool m_checkForDegeneratedMassProperties;
        bool m_ensurePlaneEnclosing;
    };
    struct Vertex {};
    struct Triangle {};
};

template<class E, class V, class T, class Alloc>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef typename hkgpAbstractMeshDefinitions::List<V, hkgpConvexHull::Vertex>::Item Item;
    hkgpAbstractMeshDefinitions::List<V, Item> m_vertices;
    hkgpAbstractMeshDefinitions::List<T, Item> m_triangles;
};

namespace hkgpTopology
{
    template<class E, class V, class T, class P>
    struct Edge
    {
        T* m_triangle;
        unsigned m_index;
    };
}

class hkFourTransposedPointsf;

class hkgpConvexHullImpl
{
public:
    struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;

        Vertex() : m_scratch(0.0f), m_index(-1) {}
    };

    struct Plane
    {
        int m_c[3];
        hkInt64 m_d;
        int m_index;

        Plane() : m_index(-1) {}

        hkInt64 evaluate(const Vertex& x) const
        {
            return hkInt64(m_c[1]) * x.m_x[1] + hkInt64(m_c[2]) * x.m_x[2]
                 + hkInt64(m_c[0]) * x.m_x[0] + m_d;
        }

        __forceinline void set(const Vertex& o, const Vertex& a, const Vertex& b)
        {
            const int ox = o.m_x[0];
            const int oy = o.m_x[1];
            const int oz = o.m_x[2];
            const int ax = a.m_x[0] - ox;
            const int ay = a.m_x[1] - oy;
            const int az = a.m_x[2] - oz;
            const int bx = b.m_x[0] - ox;
            const int by = b.m_x[1] - oy;
            const int bz = b.m_x[2] - oz;
            m_c[0] = bz * ay - by * az;
            m_c[1] = bx * az - bz * ax;
            m_c[2] = by * ax - bx * ay;
            m_d = 0;
            if (m_c[0] | m_c[1] | m_c[2])
            {
                m_d = -(hkInt64(m_c[0]) * o.m_x[0]
                      + hkInt64(m_c[1]) * o.m_x[1]
                      + hkInt64(m_c[2]) * o.m_x[2]);
            }
        }
    };

    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        Plane m_plane;
        int m_pid;
        int m_index;

        Triangle() : m_index(-1) {}

        __forceinline void set(Vertex* v, Vertex* a, Vertex* b)
        {
            m_vertices[0] = v;
            m_vertices[1] = a;
            m_vertices[2] = b;
            m_pid = 0;
            m_index = -1;
            ++v->m_refs;
            ++a->m_refs;
            ++b->m_refs;
            m_plane.set(*v, *a, *b);
        }
    };

    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        Edge(Triangle* t = 0, unsigned side = 0)
        {
            m_triangle = t;
            m_index = side;
        }

        int index() const { return int(m_index); }
        int nextIndex() const { return (9 >> (index() * 2)) & 3; }
        Edge next() const { return Edge(m_triangle, nextIndex()); }
        hkUint64 tag() const { return hkUlong(m_triangle) + m_index; }
        bool linked() const { return (m_triangle->m_links[index()] & ~hkUlong(3)) != 0; }

        Edge opposite() const
        {
            const hkUint64 link = m_triangle->m_links[index()];
            return Edge(reinterpret_cast<Triangle*>(link & ~hkUlong(3)), unsigned(link & 3));
        }

        void nextBoundary()
        {
            Edge e = next();
            while (e.linked())
            {
                e = e.opposite().next();
            }
            *this = e;
        }

        Vertex* start() const { return m_triangle->m_vertices[index()]; }
        Vertex* end() const { return m_triangle->m_vertices[nextIndex()]; }

        void bind(const Edge& other) const
        {
            m_triangle->m_links[index()] = other.tag();
            if (other.m_triangle)
            {
                other.m_triangle->m_links[other.index()] = tag();
            }
        }
    };

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4f> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume;
    hkSimdFloat32 m_surface;
    int m_dimensions;
    int m_pid;
    unsigned m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;

    __forceinline void initFace(Triangle* face, Vertex* v, const Edge& horizon)
    {
        face->set(v, horizon.end(), horizon.start());
        horizon.bind(Edge(face, 1));
    }

    void clearHorizon(const Vertex& vertex, const Edge& root, Edge& horizon);
    bool insert(const Vertex& x);
};

// src: PC_PDB_2019 0x141983840
bool hkgpConvexHullImpl::insert(const Vertex& x)
{
    Triangle* t = m_mesh.m_triangles.m_used;
    for (; t; t = t->m_next)
    {
        if (t->m_plane.evaluate(x) > 0)
            break;
    }
    if (!t)
        return false;

    Vertex* v = m_mesh.m_vertices.allocate();
    Edge horizon;
    *v = x;
    v->m_refs = 0;
    ++m_pid;

    clearHorizon(*v, Edge(t, 0), horizon);
    while (horizon.linked())
    {
        horizon = horizon.next();
    }

    Triangle* first = 0;
    Triangle* last = 0;
    const hkUint64 start = horizon.tag();
    for (;;)
    {
        horizon.nextBoundary();
        if (start == horizon.tag())
            break;

        Triangle* face = m_mesh.m_triangles.allocateInline();
        initFace(face, v, horizon);
        if (last)
            Edge(last, 0).bind(Edge(face, 2));
        else
            first = face;
        last = face;
    }

    Triangle* face = m_mesh.m_triangles.allocate();
    initFace(face, v, horizon);
    Edge(last, 0).bind(Edge(face, 2));
    Edge(face, 0).bind(Edge(first, 2));
    return true;
}
}   // namespace ns_hkgpConvexHullImpl_insert

// @f4 0x141983d70  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:426
namespace ns_hkgpConvexHullImpl_makeTriangle {
struct hkgpConvexHullImpl
{
    struct Vertex;
    struct Plane;
    struct Triangle;

    static bool makeTriangle(Vertex* a, Vertex* b, Vertex* c, Triangle* t);
};

struct hkgpConvexHullImpl::Vertex
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    int m_x[3];             // pdb: int[12B] m_x (integer coordinates)
    float m_scratch;
    int m_refs;
    int m_index;
};

struct hkgpConvexHullImpl::Plane
{
    int m_n[3];             // guessed name: integer normal x, y, z
    int iUnknown0C;         // meaning unknown
    int64_t m_d;            // guessed name: plane offset
    uint64_t uiUnknown18;   // meaning unknown
};

struct hkgpConvexHullImpl::Triangle
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    Vertex* m_vertices[3];  // guessed name: corner vertices (base class field)
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    Plane m_plane;
    int m_pid;
    int m_index;
};

// src: PC_PDB_2019 0x141983d70
bool hkgpConvexHullImpl::makeTriangle(Vertex* a, Vertex* b, Vertex* c, Triangle* t)
{
    t->m_vertices[0] = a;
    t->m_vertices[1] = b;
    t->m_vertices[2] = c;
    t->m_pid = 0;
    t->m_index = -1;

    Plane& p = t->m_plane;
    a->m_refs++;
    b->m_refs++;
    c->m_refs++;

    const int ab[3] = { b->m_x[0] - a->m_x[0], b->m_x[1] - a->m_x[1], b->m_x[2] - a->m_x[2] };
    const int ac[3] = { c->m_x[0] - a->m_x[0], c->m_x[1] - a->m_x[1], c->m_x[2] - a->m_x[2] };

    p.m_n[0] = ab[1] * ac[2] - ab[2] * ac[1];
    p.m_n[1] = ab[2] * ac[0] - ab[0] * ac[2];
    p.m_n[2] = ab[0] * ac[1] - ab[1] * ac[0];
    p.m_d = 0;
    if (p.m_n[0] | p.m_n[1] | p.m_n[2])
    {
        p.m_d = -((int64_t)p.m_n[0] * a->m_x[0] + (int64_t)p.m_n[1] * a->m_x[1] + (int64_t)p.m_n[2] * a->m_x[2]);
        return true;
    }
    return false;
}
}   // namespace ns_hkgpConvexHullImpl_makeTriangle

// @f4 0x141983ee0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:774
namespace ns_hkgpConvexHullImpl_nextHorizon {
class hkgpConvexHullImpl {
public:
    struct Triangle {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uintptr_t m_links[3];
    };

    struct Edge {
        Triangle* m_triangle;
        int m_index;

        Edge() {}
        Edge(Triangle* t, int i) : m_triangle(t), m_index(i) {}

        static int ip1mod3(int i) {
            return (9 >> (i + i)) & 3;
        }

        Edge next() const {
            return Edge(m_triangle, ip1mod3(m_index));
        }

        Edge link() const {
            uintptr_t raw = m_triangle->m_links[m_index];
            return Edge(reinterpret_cast<Triangle*>(raw & ~uintptr_t(3)), static_cast<int>(raw & 3));
        }

        bool isBound() const {
            return (m_triangle->m_links[m_index] & ~uintptr_t(3)) != 0;
        }
    };

    static Edge nextHorizon(const Edge& horizon);
};

// src: PC_PDB_2019 0x141983ee0
hkgpConvexHullImpl::Edge hkgpConvexHullImpl::nextHorizon(const Edge& horizon) {
    Edge e;
    e.m_triangle = horizon.m_triangle;
    e.m_index = Edge::ip1mod3(horizon.m_index);
    while (e.isBound()) {
        e = e.link().next();
    }
    return e;
}
}   // namespace ns_hkgpConvexHullImpl_nextHorizon

// @f4 0x1419840c0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:439
class hkgpConvexHullImpl;
class hkgpConvexHullImpl {
public:
    struct Triangle;
public:
    void removeTriangle(hkgpConvexHullImpl::Triangle * t);
};

extern uint8_t * hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x1419840c0
void hkgpConvexHullImpl::removeTriangle(hkgpConvexHullImpl::Triangle * t)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)t;
    int *v1;
    int64_t v2;
    int64_t *v3;
    int64_t *v4;
    struct { uint8_t *v; } w_v5;
    int64_t v6;

    w_v5.v = a1 + 0x10;
    v6 = 3;
    do {
        v2 = *(int64_t *)w_v5.v;
        v1 = (int *)(v2 + 0x30);
        *v1 = *v1 + -1;
        if (*(int *)(v2 + 0x30) == 0) {
            v3 = *(int64_t **)w_v5.v;
            v2 = *v3;
            v4 = (int64_t *)v3[1];
            if (v2 != 0) {
                *(int64_t **)(v2 + 8) = v4;
            }
            if (v4 != (int64_t *)0x0) {
                *v4 = v2;
            }
            else {
                *(int64_t *)(self + 0x30) = v2;
            }
            *(int *)(self + 0x38) = *(int *)(self + 0x38) + -1;
            v2 = v3[8];
            v1 = (int *)(v2 + 0xa18);
            *v1 = *v1 + -1;
            if (*v1 == 0) {
                if (*(int64_t *)(v2 + 0xa08) != 0) {
                    *(uint64_t *)(*(int64_t *)(v2 + 0xa08) + 0xa10) = *(uint64_t *)(v2 + 0xa10);
                }
                else {
                    *(uint64_t *)(self + 0x28) = *(uint64_t *)(v2 + 0xa10);
                }
                if (*(int64_t *)(v2 + 0xa10) != 0) {
                    *(uint64_t *)(*(int64_t *)(v2 + 0xa10) + 0xa08) = *(uint64_t *)(v2 + 0xa08);
                }
                (*(void (**)(uint8_t * *, int64_t, uint64_t))(hkContainerHeapAllocator_s_alloc + 0x10))(&hkContainerHeapAllocator_s_alloc,v2,0xa20);
            }
        }
        w_v5.v = w_v5.v + 8;
        v6 = v6 + -1;
    } while (v6 != 0);
    v6 = *(int64_t *)a1;
    v3 = *(int64_t **)(a1 + 8);
    if (v6 != 0) {
        *(int64_t **)(v6 + 8) = v3;
    }
    if (v3 != (int64_t *)0x0) {
        *v3 = v6;
    }
    else {
        *(int64_t *)(self + 0x48) = v6;
    }
    *(int *)(self + 0x50) = *(int *)(self + 0x50) + -1;
    v6 = *(int64_t *)(a1 + 0x70);
    v1 = (int *)(v6 + 0x1018);
    *v1 = *v1 + -1;
    if (*v1 == 0) {
        if (*(int64_t *)(v6 + 0x1008) != 0) {
            *(uint64_t *)(*(int64_t *)(v6 + 0x1008) + 0x1010) = *(uint64_t *)(v6 + 0x1010);
        }
        else {
            *(uint64_t *)(self + 0x40) = *(uint64_t *)(v6 + 0x1010);
        }
        if (*(int64_t *)(v6 + 0x1010) != 0) {
            *(uint64_t *)(*(int64_t *)(v6 + 0x1010) + 0x1008) = *(uint64_t *)(v6 + 0x1008);
        }
        (*(void (**)(uint8_t * *, int64_t, uint64_t))(hkContainerHeapAllocator_s_alloc + 0x10))(&hkContainerHeapAllocator_s_alloc,v6,0x1020);
    }
    return;
}

// @f4 0x141984230  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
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

// @f4 0x141984260  Havok/common/internal/geometryprocessing/topology/hkgpTopology.inl:76
namespace ns_hkgpTopology_Edge_unbind {
namespace hkgpConvexHullImpl {
struct Edge;
struct Vertex;
struct Triangle {
    Triangle* previous;
    Triangle* next;
    Vertex* vertices[3];
    uintptr_t links[3];
};
}

namespace hkgpTopology {
template<class E, class V, class T, class P> class Edge {
public:
    T* triangle;
    int index;

    Edge opposite() const {
        uintptr_t link = triangle->links[index];
        Edge other;
        other.index = static_cast<int>(link) & 3;
        other.triangle = reinterpret_cast<T*>(link & ~uintptr_t(3));
        return other;
    }
    void clear() const { triangle->links[index] = 0; }
    void unbind() const;
};
using namespace hkgpConvexHullImpl;
// src: PC_PDB_2019 0x141984260
template<> void Edge<hkgpConvexHullImpl::Edge, Vertex, Triangle, Vertex*>::unbind() const {
    if (opposite().triangle)
        opposite().clear();
    clear();
}
}
}   // namespace ns_hkgpTopology_Edge_unbind
