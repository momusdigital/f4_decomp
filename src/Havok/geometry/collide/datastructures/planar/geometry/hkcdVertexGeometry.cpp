// Functions of Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <xmmintrin.h>
#include <new>
#include <algorithm>
#include <intrin.h>
#include "shared/ConstructedObject.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/StackAlloc.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "shared/hkFixedArray.h"
#include "types/hkcdPlanarEntity.h"
#include "types/hkcdPlanarEntityDebugger.h"

// @f4 0x141fdd950  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:36
namespace ns_hkcdVertexGeometry_VPolygonCollectionBase_ctor {
extern uint8_t hkcdVertexGeometry_VPolygonCollectionBase_vftable[];
extern void hkcdPlanarGeometryPrimitives_Collection_28_clear(void);

uint64_t * hkcdVertexGeometry_VPolygonCollectionBase_ctor(uint64_t *self)
{
  *(uint32_t *)(self + 1) = 0xffff0001;
  *(uint32_t *)((int64_t)self + 0x1c) = 0x80000000;
  self[2] = 0;
  *(uint32_t *)(self + 3) = 0;
  *self = reinterpret_cast<uint64_t>(hkcdVertexGeometry_VPolygonCollectionBase_vftable);
  hkcdPlanarGeometryPrimitives_Collection_28_clear();
  return self;
}
}   // namespace ns_hkcdVertexGeometry_VPolygonCollectionBase_ctor

// @f4 0x141fdd990  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:45
extern uint8_t hkcdVertexGeometry_VPolygonCollectionBase_vftable[];
extern void hkcdPlanarGeometryPrimitives_Collection_28_copy(void);

uint64_t * hkcdVertexGeometry_VPolygonCollectionBase_ctor_2(uint64_t *self)
{
  *(uint32_t *)(self + 1) = 0xffff0001;
  *(uint32_t *)((int64_t)self + 0x1c) = 0x80000000;
  self[2] = 0;
  *(uint32_t *)(self + 3) = 0;
  *self = reinterpret_cast<uint64_t>(hkcdVertexGeometry_VPolygonCollectionBase_vftable);
  hkcdPlanarGeometryPrimitives_Collection_28_copy();
  return self;
}

// @f4 0x141fde1a0  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:1027
namespace ns_hkcdVertexGeometry_createFromPlanarGeometry {
class hkcdPlanarGeometry;
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct TempBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkcdPlanarGeometry_getAllPolygons(void* self, TempBuffer* buffer);
void* hkcdVertexGeometry_createFromPlanarGeometry_hkArray(void* self, TempBuffer* buffer);

void* hkcdVertexGeometry_createFromPlanarGeometry(void* srcGeom)
{
    TempBuffer allPolys;
    allPolys.data = 0;
    allPolys.unk08 = 0;
    allPolys.count = static_cast<int32_t>(0x80000000u);

    hkcdPlanarGeometry_getAllPolygons(srcGeom, &allPolys);
    void* result = hkcdVertexGeometry_createFromPlanarGeometry_hkArray(srcGeom, &allPolys);

    int32_t count = allPolys.count;
    allPolys.unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(allPolys.data, bytes);
    }
    return result;
}
}   // namespace ns_hkcdVertexGeometry_createFromPlanarGeometry

// @f4 0x141fe1d80  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:505
namespace ns_hkcdVertexGeometry_remapLines {
// hkcdVertexGeometry::remapLines(const hkArray<int, hkContainerHeapAllocator>& remapTable)
// src: PC_PDB_2019 0x141fe1d80 (Havok/Geometry/Collide/DataStructures/Planar/Geometry/hkcdVertexGeometry.cpp)
// Each edge stores its line index in component 2; replace it with remapTable[lineIndex].


template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};




class hkcdPlanarGeometryPlanesCollection;


class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    struct Vertex;
    struct Line;

    // src: PC_PDB_2019 (hkcdVertexGeometry::Edge)
    struct Edge : public hkIntVector
    {
    };

    void remapLines(const hkArray<int, hkContainerHeapAllocator>& remapTable);

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;  // 18
    hkArray<Vertex, hkContainerHeapAllocator> m_vertices;   // 20
    hkArray<Line, hkContainerHeapAllocator> m_lines;        // 30
    hkArray<Edge, hkContainerHeapAllocator> m_edges;        // 40
};

void hkcdVertexGeometry::remapLines(const hkArray<int, hkContainerHeapAllocator>& remapTable)
{
    for (int i = m_edges.m_size - 1; i >= 0; i--)
    {
        Edge& edge = m_edges.m_data[i];
        edge.setComponent<2>(remapTable.m_data[edge.getComponent<2>()]);
    }
}
}   // namespace ns_hkcdVertexGeometry_remapLines

// @f4 0x141fe1f70  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:905
namespace ns_hkcdVertexGeometry_getAllPolygonIds {
// Havok: collects the ids of every polygon of a vertex geometry.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;






class hkcdPlanarGeometryPlanesCollection;


// src: RTTI
class hkcdVertexGeometry : public hkcdPlanarEntity {
public:
    // Polygon storage: blocks of 32-bit words, each either a free block or a polygon.  src: RTTI
    class VPolygonCollectionBase : public hkReferencedObject {
    public:
        // src: PC_PDB_2019 (struct name)
        struct VPolygonIdDiscriminant {};

        typedef hkHandle<uint32_t, 0, VPolygonIdDiscriminant> VPolygonId;

        // src: reasoned name
        enum {
            FLAG_FREE_BLOCK = 0x80000000,  // src: reasoned name
            FLAG_END = 0x40000000          // src: reasoned name
        };

        // src: reasoned name
        VPolygonId getNextPolygonId(VPolygonId polyId) const
        {
            int id = polyId.value();
            const int maxId = m_storage.getSize() - 4;
            do {
                const uint32_t* block = &m_storage[id];
                if (!(block[0] & FLAG_FREE_BLOCK)) {
                    while (!(m_storage[id++] & FLAG_END)) {
                    }
                } else {
                    id += block[2];
                }
            } while ((uint32_t)id < (uint32_t)maxId && (m_storage[id] & FLAG_FREE_BLOCK));
            return VPolygonId((uint32_t)id < (uint32_t)maxId ? id : 0);
        }

        // src: reasoned name
        VPolygonId getFirstPolygonId() const { return getNextPolygonId(VPolygonId(0)); }

        hkArray<uint32_t> m_storage;  // src: reasoned name
    };

    // src: RTTI
    class VPolygonCollection : public VPolygonCollectionBase {
    };

    typedef VPolygonCollectionBase::VPolygonId VPolygonId;

    // src: PC_PDB_2019 0x141fe1f70
    void getAllPolygonIds(hkArray<VPolygonId>& polygonIdsOut);

    hkcdPlanarGeometryPlanesCollection* m_planes;  // src: reasoned name
    uint64_t m_vertices_m_data;
    uint64_t unk28;
    uint64_t m_lines_m_data;
    uint64_t unk38;
    uint64_t m_edges_m_data;
    uint64_t unk48;
    VPolygonCollection m_polys;  // src: reasoned name
};

// src: PC_PDB_2019 0x141fe1f70
void hkcdVertexGeometry::getAllPolygonIds(hkArray<VPolygonId>& vPolyIdsOut)
{
    for (VPolygonId polyId = m_polys.getFirstPolygonId(); polyId.isValid(); polyId = m_polys.getNextPolygonId(polyId)) {
        vPolyIdsOut.pushBack(polyId);
    }
}
}   // namespace ns_hkcdVertexGeometry_getAllPolygonIds

// @f4 0x141fe20b0  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:77
struct hkIntVectorData
{
    __m128i values;     // three integer coordinates
};

// Sort order of the integer lines in hkcdVertexGeometry::weldLines: by the third coordinate, then the second, then the first.
unsigned int hkcdVertexGeometryImpl_vecLess_XYZ(const hkIntVectorData& left, const hkIntVectorData& right)
{
    const __m128i leftValues = left.values;
    const __m128i rightValues = right.values;
    const int equalMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(rightValues, leftValues))) & 3;
    const int lessMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(rightValues, leftValues))) & 7;
    return (0xfaf8faf0u >> ((lessMask << 2) | equalMask)) & 1;     // the table holds the answer for every combination of the masks
}

// @f4 0x141fe20f0  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:89
struct WeldVertex
{
    __m128i values;     // three integer coordinates
};

// Sort order of hkcdVertexGeometry::weldIdenticalVertices: by the third coordinate, then the second, then the first.
unsigned int hkcdVertexGeometryImpl_vertexLess(const WeldVertex& left, const WeldVertex& right)
{
    const __m128i leftValues = left.values;
    const __m128i rightValues = right.values;
    const int equalMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(rightValues, leftValues))) & 3;
    const int lessMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(rightValues, leftValues))) & 7;
    return (0xfaf8faf0u >> ((lessMask << 2) | equalMask)) & 1;     // the table holds the answer for every combination of the masks
}

// @f4 0x141fe2130  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:97
namespace ns_hkcdVertexGeometryImpl_lineLess {
struct Line
{
    __m128i values;     // three integer coordinates
};

// Sort order of hkcdVertexGeometry::weldIdenticalLines: by the third coordinate, then the second, then the first.
unsigned int hkcdVertexGeometryImpl_lineLess(const Line& lA, const Line& lB)
{
    const __m128i leftValues = lA.values;
    const __m128i rightValues = lB.values;
    const int equalMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(rightValues, leftValues))) & 3;
    const int lessMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(rightValues, leftValues))) & 7;
    return (0xfaf8faf0u >> ((lessMask << 2) | equalMask)) & 1;     // the table holds the answer for every combination of the masks
}
}   // namespace ns_hkcdVertexGeometryImpl_lineLess

// @f4 0x141fe2170  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:105
namespace ns_hkcdVertexGeometryImpl_edgeLess {
struct Edge
{
    __m128i values;     // three integer coordinates
};

// Sort order of hkcdVertexGeometry::weldIdenticalEdges: by the third coordinate, then the second, then the first.
unsigned int hkcdVertexGeometryImpl_edgeLess(const Edge& eA, const Edge& eB)
{
    const __m128i leftValues = eA.values;
    const __m128i rightValues = eB.values;
    const int equalMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(rightValues, leftValues))) & 3;
    const int lessMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(rightValues, leftValues))) & 7;
    return (0xfaf8faf0u >> ((lessMask << 2) | equalMask)) & 1;     // the table holds the answer for every combination of the masks
}
}   // namespace ns_hkcdVertexGeometryImpl_edgeLess

// @f4 0x141fe21b0  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:113
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdVertexGeometryImpl_verticesCoincide {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.h and .inl
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPredicates::Orientation Orientation;
	typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;

	enum Bounds
	{
		BOUND_POS_X = 0,
		BOUND_NEG_X = 1,
		BOUND_POS_Y = 2,
		BOUND_NEG_Y = 3,
		BOUND_POS_Z = 4,
		BOUND_NEG_Z = 5,
		NUM_BOUNDS = 6,
	};

	__forceinline void getPlane(PlaneId planeId, Plane& planeOut) const;

protected:
	hkVector4f m_offsetAndScale;
	hkArray<Plane> m_planes;
	mutable OrientationCache* m_cache;
	mutable hkCriticalSection* m_criticalAccess;
};

__forceinline void hkcdPlanarGeometryPlanesCollection::getPlane(PlaneId planeId, Plane& planeOut) const
{
	const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
	const Plane& p = m_planes[idx];

	if ( planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG )
	{
		planeOut.setOpposite(p);
	}
	else
	{
		planeOut = p;
	}
}

namespace hkcdVertexGeometryImpl
{
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;

	// src: PDB 1.10.155 0x141fe21b0
	unsigned int verticesCoincide(const PlanesCollection* geomPlanes, const hkIntVector& planeIdsA, const hkIntVector& planeIdsB)
	{
		Plane planesA[3];
		geomPlanes->getPlane(PlaneId(planeIdsA.getComponent<0>()), planesA[0]);
		geomPlanes->getPlane(PlaneId(planeIdsA.getComponent<1>()), planesA[1]);
		geomPlanes->getPlane(PlaneId(planeIdsA.getComponent<2>()), planesA[2]);

		Plane planesB[3];
		geomPlanes->getPlane(PlaneId(planeIdsB.getComponent<0>()), planesB[0]);
		geomPlanes->getPlane(PlaneId(planeIdsB.getComponent<1>()), planesB[1]);
		geomPlanes->getPlane(PlaneId(planeIdsB.getComponent<2>()), planesB[2]);

		return hkcdPlanarGeometryPredicates::coplanar(planesA[0], planesA[1], planesA[2], planesB, 3);
	}
}
}   // namespace ns_hkcdVertexGeometryImpl_verticesCoincide
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fe2e30  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:161
namespace ns_hkcdVertexGeometryImpl_computePolygonsAabbs {
class hkcdPlanarGeometryPlanesCollection;
class hkcdVertexGeometry : public hkcdPlanarEntity {
public:
  typedef hkHandle<unsigned, 0xffffffffu, struct EdgeIdDiscriminant> EdgeId;
  typedef hkHandle<unsigned, 0, struct VPolygonIdDiscriminant> VPolygonId;
  enum { FLIPPED_EDGE_FLAG = 1 << 28, EDGE_ID_MASK = 0x1fffffff };
  struct VPolygon {
    unsigned m_materialId, m_userData;
    EdgeId getBoundaryEdgeId(int i) const {
      return EdgeId((&m_userData)[1 + i] & EDGE_ID_MASK);
    }
  };
  struct Edge {
    hkIntVector m_data;
  };
  struct VPolygonCollection : public hkReferencedObject {
    hkArray<unsigned> m_storage;

    struct Block {
      unsigned previousBlock, nextBlock, size;
      bool isFree() const { return previousBlock >> 31; }
    };
    const Block *blockAt(unsigned address) const {
      return reinterpret_cast<const Block *>(&m_storage[int(address)]);
    }
    const VPolygon &accessPolygon(VPolygonId polygon) const {
      return *reinterpret_cast<const VPolygon *>(&m_storage[polygon.value()]);
    }
    VPolygonId getNextPolygonId(VPolygonId polygon) const {
      return VPolygonId(next(polygon.valueUnchecked()));
    }
    unsigned next(unsigned address) const {
      const unsigned limit = m_storage.getSize() - 4;
      do {
        const Block *block = blockAt(address);
        if (!block->isFree()) {
          while (!(m_storage[address++] & 0x40000000u)) {
          }
        } else {
          address += block->size;
        }
      } while (address < limit && blockAt(address)->isFree());
      return address < limit ? address : 0;
    }
    int numBoundaryEdges(VPolygonId id) const {
      const unsigned *edges = &m_storage[id.value() + 1];
      int count = 0;
      while (!(edges[count++] & 0x20000000u)) {
      }
      return count - 1;
    }
  };
  struct GeometryVertex {
    hkIntVector m_planes;
    hkIntVector m_pos;
  };
  struct Line;
  hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
  hkArray<GeometryVertex> m_vertices;
  hkArray<Line> m_lines;
  hkArray<Edge> m_edges;
  VPolygonCollection m_polys;
};

struct hk1AxisSweep {
  struct AabbInt : hkAabbUint32 {};
};
namespace hkcdVertexGeometryImpl {
typedef hk1AxisSweep::AabbInt PolygonAabb;
// src: PC_PDB_2019 0x141fe2e30
void computePolygonsAabbs(const hkcdVertexGeometry &geomIn,
                          hkArray<PolygonAabb> &polyAabbsOut) {
  typedef hkcdVertexGeometry::VPolygonId Id;
  const hkcdVertexGeometry::VPolygonCollection &polygons = geomIn.m_polys;
  for (Id id = polygons.getNextPolygonId(Id(0)); id.isValid();
       id = polygons.getNextPolygonId(id)) {
    const hkcdVertexGeometry::VPolygon &polygon = polygons.accessPolygon(id);
    const int numEdges = polygons.numBoundaryEdges(id);

    PolygonAabb bounds;
    hkIntVector &lo = *reinterpret_cast<hkIntVector *>(bounds.m_min),
                &hi = *reinterpret_cast<hkIntVector *>(bounds.m_max);
    lo.setAll(0x7fffffff);
    hkIntVector zero;
    zero.setZero();
    hi.setSubU32(zero, lo);
    for (int i = 0; i < numEdges; ++i) {
      int edgeId = polygon.getBoundaryEdgeId(i).value();
      const hkcdVertexGeometry::Edge &edge =
          geomIn.m_edges[edgeId & ~hkcdVertexGeometry::FLIPPED_EDGE_FLAG];
      int vertex = edge.m_data.getComponent((edgeId >> 28) & 1);
      const hkIntVector &p = geomIn.m_vertices[vertex].m_pos;
      lo.setMinS32(lo, p);
      hi.setMaxS32(hi, p);
    }
    hkIntVector one;
    one.setAll(1);
    lo.setSubU32(lo, one);
    hi.setAddU32(hi, one);
    lo.setComponent<3>(id.value());

    polyAabbsOut.pushBack(bounds);
  }
}
}
}   // namespace ns_hkcdVertexGeometryImpl_computePolygonsAabbs

// @f4 0x141fe5070  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkcdVertexGeometryImpl_VertexPlanePair {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141fe5070)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkcdVertexGeometryImpl_VertexPlanePair(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkcdVertexGeometryImpl_VertexPlanePair

// @f4 0x141fe50c0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkcdVertexGeometryImpl_VertexPlanePair {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141fe50c0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    uint64_t f0[2];
    int m_slabSize;
    int f14;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* ptr, int size);

void hkDeallocateStack_hkcdVertexGeometryImpl_VertexPlanePair(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkcdVertexGeometryImpl_VertexPlanePair

// @f4 0x141fe51b0  Havok/common/base/algorithm/sort/hkSort.inl:143
extern void hkAlgorithm_quickSortRecursive_hkcdVertexGeometryImpl(uint64_t, uint64_t, uint32_t, uint64_t);

void hkAlgorithm_quickSort_hkcdVertexGeometryImpl(uint64_t pArr,int iSize,uint64_t *cmpLess)
{
  uint64_t frame28[3];

  if (1 < iSize) {
    frame28[0] = *cmpLess;
    frame28[1] = cmpLess[1];
    frame28[2] = cmpLess[2];
    hkAlgorithm_quickSortRecursive_hkcdVertexGeometryImpl((uint64_t)(pArr), (uint64_t)(0), (uint32_t)(iSize + -1), (uint64_t)(frame28));
  }
  return;
}

// @f4 0x141fe51f0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_Edge {
// src: PDB 1.10.155

struct __declspec(align(16)) Geom { __m128i v; };

void quickSortRecursive(
    Geom* pArr,
    int d,
    int h,
    uint32_t (*cmpLess)(const Geom&, const Geom&))
{
    int i, j;
    __declspec(align(16)) Geom str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Geom zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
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
}   // namespace ns_hkAlgorithm_quickSortRecursive_Edge

// @f4 0x141fe53b0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_Line {
// src: PDB 1.10.155

struct __declspec(align(16)) Geom { __m128i v; };

void quickSortRecursive(
    Geom* pArr,
    int d,
    int h,
    uint32_t (*cmpLess)(const Geom&, const Geom&))
{
    int i, j;
    __declspec(align(16)) Geom str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Geom zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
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
}   // namespace ns_hkAlgorithm_quickSortRecursive_Line

// @f4 0x141fe5570  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkcdVertexGeometry_Vertex {
// src: PDB 1.10.155

struct __declspec(align(16)) Vert { __m128 a; __m128 b; };

template <class T>
static __forceinline void hkSwapB(T& a, T& b) {
    __declspec(align(16)) T t = b;
    b = a;
    a = t;
}

void quickSortRecursive(
    Vert* pArr,
    int d,
    int h,
    uint32_t (*cmpLess)(const Vert&, const Vert&))
{
    int i, j;
    __declspec(align(16)) Vert str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Vert& a = pArr[i];
                Vert& b = pArr[j];
                __declspec(align(16)) Vert t = a;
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
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkcdVertexGeometry_Vertex

// @f4 0x141fe5740  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_VertexLinePair {
// src: PC_PDB_2019 0x141fe5740




struct hkcdVertexGeometry { struct LineIdDiscriminant {}; };
namespace hkcdVertexGeometryImpl { struct VertexLinePair { int m_vtxId; hkHandle<uint32_t, 4294967295U, hkcdVertexGeometry::LineIdDiscriminant> m_lineId; }; }
typedef bool (*CmpFn)(const hkcdVertexGeometryImpl::VertexLinePair&, const hkcdVertexGeometryImpl::VertexLinePair&);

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

template <>
void quickSortRecursive<hkcdVertexGeometryImpl::VertexLinePair, CmpFn>(hkcdVertexGeometryImpl::VertexLinePair* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkcdVertexGeometryImpl::VertexLinePair str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkcdVertexGeometryImpl::VertexLinePair zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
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

} // namespace hkAlgorithm
}   // namespace ns_hkAlgorithm_quickSortRecursive_VertexLinePair

// @f4 0x141fe58f0  Havok/common/base/algorithm/sort/hkSort.inl:92
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkAlgorithm_quickSortRecursive_VertexPlanePair {
// src: PC_PDB_2019 0x141fe58f0
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdPlanarGeometryPredicates[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

    hkVector4f m_offsetAndScale;
    hkArray<Plane, hkContainerHeapAllocator> m_planes;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
    hkCriticalSection* m_criticalAccess;

    __forceinline void getPlane(PlaneId planeId, Plane& planeOut) const {
        const Plane& src = m_planes[planeId.value() & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG];
        if (planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG) {
            planeOut.setOpposite(src);
        } else {
            planeOut = src;
        }
    }
};

namespace hkcdVertexGeometryImpl {
struct VertexPlanePair {
    hkcdPlanarGeometryPrimitives::PlaneId m_planeId;
    int m_vertexIdx;
};
}

namespace hkcdVertexGeometryImpl {
struct VertexPlanePairLess {
    const hkcdPlanarGeometryPrimitives::Plane& m_edgePlane0;
    const hkcdPlanarGeometryPrimitives::Plane& m_edgePlane1;
    const hkcdPlanarGeometryPlanesCollection* m_geomPlanes;
    __forceinline VertexPlanePairLess(const VertexPlanePairLess& o)
        : m_edgePlane0(o.m_edgePlane0), m_edgePlane1(o.m_edgePlane1), m_geomPlanes(o.m_geomPlanes) {}

    __forceinline hkBool32 operator()(const VertexPlanePair& pairA, const VertexPlanePair& pairB) const {
        hkcdPlanarGeometryPrimitives::Plane planeA;
        m_geomPlanes->getPlane(pairA.m_planeId, planeA);
        hkcdPlanarGeometryPrimitives::Plane planeB;
        m_geomPlanes->getPlane(pairB.m_planeId, planeB);
        return (hkcdPlanarGeometryPredicates::orientation(m_edgePlane0, m_edgePlane1, planeA, planeB) &
                hkcdPlanarGeometryPredicates::ORIENTATION_MASK) == hkcdPlanarGeometryPredicates::BEHIND;
    }
};
}

namespace hkAlgorithm {
template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}

template <>
void hkAlgorithm::quickSortRecursive<hkcdVertexGeometryImpl::VertexPlanePair, hkcdVertexGeometryImpl::VertexPlanePairLess>(
    hkcdVertexGeometryImpl::VertexPlanePair* pArr, int d, int h, hkcdVertexGeometryImpl::VertexPlanePairLess cmpLess) {
    int i, j;
    hkcdVertexGeometryImpl::VertexPlanePair str, zal;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_VertexPlanePair
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141fe62b0  Havok/common/base/algorithm/sort/hkSort.h:251
namespace ns_hkAlgorithm_removeDuplicatesFromSortedList_hkcdVertexGeometryImpl {
namespace hkcdVertexGeometry
{
    struct LineIdDiscriminant;
}


namespace hkcdVertexGeometryImpl
{
    struct VertexLinePair
    {
        int m_vtxId;
        hkHandle<unsigned int, 0xFFFFFFFF, hkcdVertexGeometry::LineIdDiscriminant> m_lineId;
    };
}

namespace hkAlgorithm
{
    // Keeps the first of each run of equal elements; returns the new count.
    // src: PC_PDB_2019 0x141fe62b0
    template<typename T, typename EQUAL>
    int removeDuplicatesFromSortedList(T* __restrict elements, int numElements, EQUAL eq)
    {
        if (numElements == 0)
        {
            return 0;
        }
        int unique = 0;
        for (int i = 1; i < numElements; i++)
        {
            if (!eq(elements[unique], elements[i]))
            {
                unique++;
                elements[unique] = elements[i];
            }
        }
        return unique + 1;
    }

    typedef hkcdVertexGeometryImpl::VertexLinePair VertexLinePair;
    template int removeDuplicatesFromSortedList<VertexLinePair, bool (*)(const VertexLinePair&, const VertexLinePair&)>(
        VertexLinePair* __restrict elements, int numElements, bool (*equal)(const VertexLinePair&, const VertexLinePair&));
}
}   // namespace ns_hkAlgorithm_removeDuplicatesFromSortedList_hkcdVertexGeometryImpl

// @f4 0x141fe65e0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkcdVertexGeometryImpl_VertexPlanePair_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;                          // hkMemoryRouter TLS index

class hkLifoAllocator
{
protected:
    void* allocateFromNewSlab(int size) throw();

public:
    char pad00[0x10];
    int m_slabSize;             // 0x10
    char* m_cur;                // 0x18
    char* m_end;                // 0x20

    void* fastBlockAlloc(int numBytes) throw()
    {
        numBytes = (numBytes + 0x7f) & ~0x7f;
        char* p = m_cur;
        char* next = p + numBytes;
        if (numBytes <= m_slabSize && next <= m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
};

inline hkLifoAllocator& getLifoAllocator()
{
    return *(hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
}

namespace hkcdVertexGeometryImpl { struct VertexPlanePair { uint32_t a; uint32_t b; }; }


template <class T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

// src: PC_PDB_2019 0x141fe65e0
template <class T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    int bytes = capacity * (int)sizeof(T);
    this->m_data = (T*)getLifoAllocator().fastBlockAlloc(bytes);
    this->m_size = capacity;
}

template hkLocalBuffer<hkcdVertexGeometryImpl::VertexPlanePair>::hkLocalBuffer(int, const char*);
}   // namespace ns_hkLocalBuffer_hkcdVertexGeometryImpl_VertexPlanePair_ctor

// @f4 0x141fe6650
namespace ns_hkcdVertexGeometry_VPolygonCollection_ctor {
// Base constructor of the object.
void hkcdVertexGeometry_VPolygonCollectionBase_ctor(ConstructedObject* object);

extern const char hkcdVertexGeometry_VPolygonCollection_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hkcdVertexGeometry_VPolygonCollection_ctor(ConstructedObject* object)
{
    hkcdVertexGeometry_VPolygonCollectionBase_ctor(object);
    object->vtable = &hkcdVertexGeometry_VPolygonCollection_vftable;
    return object;
}
}   // namespace ns_hkcdVertexGeometry_VPolygonCollection_ctor

// @f4 0x141fe66d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_EdgeIdDiscriminant {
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
void hkArray_dtor_hkcdVertexGeometry(ValueBuffer* buffer)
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
}   // namespace ns_hkArray_dtor_EdgeIdDiscriminant

// @f4 0x141fe6730  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe6730)


extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_dtor

// @f4 0x141fe6790  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe6790)


extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_dtor

// @f4 0x141fe67f0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkcdVertexGeometry_Vertex_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe67f0)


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
}   // namespace ns_hkArray_hkcdVertexGeometry_Vertex_hkContainerHeapAllocator_dtor

// @f4 0x141fe6850  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkcdVertexGeometryImpl {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe6850)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_dtor_hkcdVertexGeometryImpl

// @f4 0x141fe68b0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkKeyPair_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe68b0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_hkKeyPair_hkContainerHeapAllocator_dtor

// @f4 0x141fe6910  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkcdIntAabb_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe6910)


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
}   // namespace ns_hkArray_hkcdIntAabb_hkContainerHeapAllocator_dtor

// @f4 0x141fe69e0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkcdVertexGeometryImpl_VertexPlanePair_dtor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141fe69e0
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[8];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem>;
}   // namespace ns_hkLocalBuffer_hkcdVertexGeometryImpl_VertexPlanePair_dtor

// @f4 0x141fe6a50
namespace ns_hkcdVertexGeometry_VPolygonCollection_dtor {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct VPolygonCollection {
    const void* const* vtable;
    uint64_t unk08;
    void* m_storage_m_data;
    uint32_t m_storage_m_size;
    int32_t m_storage_m_capacityAndFlags;
};

void hkcdVertexGeometry_VPolygonCollection_dtor(VPolygonCollection* buffer)
{
    int32_t count = buffer->m_storage_m_capacityAndFlags;
    buffer->m_storage_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_storage_m_data, bytes);
    }
    buffer->m_storage_m_data = 0;
    buffer->m_storage_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkcdVertexGeometry_VPolygonCollection_dtor

// @f4 0x141fe6ab0
namespace ns_hkcdVertexGeometry_VPolygonCollectionBase_dtor {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct VPolygonCollectionBase {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkcdVertexGeometry_VPolygonCollectionBase_dtor(VPolygonCollectionBase* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkcdVertexGeometry_VPolygonCollectionBase_dtor

// @f4 0x141fe6b10  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.h:21
namespace ns_hkcdVertexGeometry_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkcdVertexGeometry_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkcdVertexGeometry_operator_new

// @f4 0x141fe6b40  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.h:191
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdVertexGeometry_VPolygonCollection_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141fe6b90  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.h:133
namespace ns_hkcdVertexGeometry_VPolygonCollectionBase_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
namespace hkcdPlanarGeometryPrimitives { template <int N> class Collection : public hkReferencedObject {}; }
namespace hkcdVertexGeometry {
class VPolygonCollectionBase : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    static void operator delete(void* p, size_t nbytes);
};
}

// src: PC_PDB_2019 0x141fe6b90 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkcdVertexGeometry::VPolygonCollectionBase::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace ns_hkcdVertexGeometry_VPolygonCollectionBase_operator_delete

// @f4 0x141fe6be0  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.h:21
namespace ns_hkcdVertexGeometry_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdVertexGeometry_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkcdVertexGeometry_operator_delete

// @f4 0x141fe6d80  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:315
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkcdVertexGeometryImpl_VertexPlanePairLess_operator_call {
// src: PC_PDB_2019 0x141fe6d80
extern "C" { extern __declspec(align(16)) const int hkVector4fComparison_maskToComparison_hkcdPlanarGeometryPredicates[16 * 4]; }
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

    hkVector4f m_offsetAndScale;
    hkArray<Plane, hkContainerHeapAllocator> m_planes;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
    hkCriticalSection* m_criticalAccess;

    __forceinline void getPlane(PlaneId planeId, Plane& planeOut) const {
        const int id = planeId.value();
        const Plane& src = m_planes[id & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG];
        if (id & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG) {
            planeOut.setOpposite(src);
        } else {
            planeOut = src;
        }
    }
};

namespace hkcdVertexGeometryImpl {
struct VertexPlanePair {
    hkcdPlanarGeometryPrimitives::PlaneId m_planeId;
    int m_vertexIdx;
};
}

namespace hkcdVertexGeometryImpl {
struct VertexPlanePairLess {
    const hkcdPlanarGeometryPrimitives::Plane& m_edgePlane0;
    const hkcdPlanarGeometryPrimitives::Plane& m_edgePlane1;
    const hkcdPlanarGeometryPlanesCollection* m_geomPlanes;

    hkBool32 operator()(const VertexPlanePair& pairA, const VertexPlanePair& pairB) const;
};

hkBool32 VertexPlanePairLess::operator()(const VertexPlanePair& pairA, const VertexPlanePair& pairB) const {
    hkcdPlanarGeometryPrimitives::Plane planeA;
    m_geomPlanes->getPlane(pairA.m_planeId, planeA);
    hkcdPlanarGeometryPrimitives::Plane planeB;
    m_geomPlanes->getPlane(pairB.m_planeId, planeB);
    return (hkcdPlanarGeometryPredicates::orientation(m_edgePlane0, m_edgePlane1, planeA, planeB) &
            hkcdPlanarGeometryPredicates::ORIENTATION_MASK) == hkcdPlanarGeometryPredicates::BEHIND;
}
}
}   // namespace ns_hkcdVertexGeometryImpl_VertexPlanePairLess_operator_call
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141fe71c0
namespace ns_hkcdVertexGeometry_VPolygonCollection_scalar_deleting_dtor {
// src: placeholder name hkcdVertexGeometry_VPolygonCollection_scalar_deleting_dtor (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkMemoryAllocator { virtual void v0(); virtual void blockAlloc(); virtual void blockFree(void *p, int numBytes); };
struct hkRouterStub { char pad[0x58]; hkMemoryAllocator *heap; };
class hkBaseObject { public: virtual ~hkBaseObject() {} };
struct VPolygonCollection {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_storage_m_data; int m_size; int m_capacityAndFlags;
};
void *hkcdVertexGeometry_VPolygonCollection_scalar_deleting_dtor(VPolygonCollection *self, unsigned int flags)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(self->m_storage_m_data, (self->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(int));
    ::new (self) hkBaseObject();
    self->m_storage_m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    if (flags & 1) {
        int size = self->memSizeAndFlags == 0xffff ? 0xd90 : self->memSizeAndFlags;
        ((hkRouterStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkcdVertexGeometry_VPolygonCollection_scalar_deleting_dtor

// @f4 0x141fe7260
namespace ns_hkcdVertexGeometry_VPolygonCollectionBase_scalar_deleting_dtor {
// src: placeholder name hkcdVertexGeometry_VPolygonCollectionBase_scalar_deleting_dtor (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkMemoryAllocator { virtual void v0(); virtual void blockAlloc(); virtual void blockFree(void *p, int numBytes); };
struct hkRouterStub { char pad[0x58]; hkMemoryAllocator *heap; };
class hkBaseObject { public: virtual ~hkBaseObject() {} };
struct VPolygonCollectionBase {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_data; int m_size; int m_capacityAndFlags;
};
void *hkcdVertexGeometry_VPolygonCollectionBase_scalar_deleting_dtor(VPolygonCollectionBase *self, unsigned int flags)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(int));
    ::new (self) hkBaseObject();
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    if (flags & 1) {
        int size = self->memSizeAndFlags == 0xffff ? 0xd90 : self->memSizeAndFlags;
        ((hkRouterStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkcdVertexGeometry_VPolygonCollectionBase_scalar_deleting_dtor

// @f4 0x141fe7300
namespace ns_hkcdVertexGeometry_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdVertexGeometry_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkcdVertexGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xde0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkcdVertexGeometry_scalar_deleting_dtor

// @f4 0x141fe7360  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_EdgeIdDiscriminant {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fe7360)


struct Elem {
    uint32_t f;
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
}   // namespace ns_hkArrayBase_clearAndDeallocate_EdgeIdDiscriminant

// @f4 0x141fe73c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fe73c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_clearAndDeallocate

// @f4 0x141fe7420  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkcdVertexGeometry_Line_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fe7420)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Line_clearAndDeallocate

// @f4 0x141fe7480  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_clearAndDeallocate {
// src: PC_PDB_2019 0x141fe7480

// The planar vertex geometry array and the allocator interface it frees through are not part of
// the shared headers, so the shapes this function needs are declared here.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkcdVertexGeometry
{

// A vertex of the planar vertex geometry; this function only needs its size.
struct Vertex
{
    unsigned char m_data[32];
};

}  // namespace hkcdVertexGeometry

template <typename T>
class hkArrayBase
{
public:
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;               // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkcdVertexGeometry::Vertex>;
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_clearAndDeallocate

// @f4 0x141fe74e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_clearAndDeallocate

// @f4 0x141fe7540  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkKeyPair_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkKeyPair_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkKeyPair_clearAndDeallocate

// @f4 0x141fe75a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkcdIntAabb_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141fe75a0)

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
}   // namespace ns_hkArrayBase_hkcdIntAabb_clearAndDeallocate

// @f4 0x141fe7600  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_expandBy {
struct Edge { char b[16]; };
struct hkArr { Edge* m_data; int m_size; int m_capAndFlags; };
Edge* hkArrayBase_hkcdVertexGeometry_Edge_expandBy(hkArr* self, hkMemoryAllocator& alloc, int n)
{
  int oldSize = self->m_size;
  int need = oldSize + n;
  int cap = self->m_capAndFlags & 0x3fffffff;
  if (cap < need) {
    int c = cap * 2;
    hkArrayUtil::_reserve(alloc, self, (need < c) ? c : need, 16);
  }
  self->m_size += n;
  return self->m_data + oldSize;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_expandBy

// @f4 0x141fe7670  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkcdVertexGeometry_Line_expandBy {
struct Line { char b[16]; };
struct hkArr { Line* m_data; int m_size; int m_capAndFlags; };
Line* hkArrayBase_hkcdVertexGeometry_Line_expandBy(hkArr* self, hkMemoryAllocator& alloc, int n)
{
  int oldSize = self->m_size;
  int need = oldSize + n;
  int cap = self->m_capAndFlags & 0x3fffffff;
  if (cap < need) {
    int c = cap * 2;
    hkArrayUtil::_reserve(alloc, self, (need < c) ? c : need, 16);
  }
  self->m_size += n;
  return self->m_data + oldSize;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Line_expandBy

// @f4 0x141fe76e0  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_expandBy {
struct Vertex { char b[32]; };
struct hkArr { Vertex* m_data; int m_size; int m_capAndFlags; };
Vertex* hkArrayBase_hkcdVertexGeometry_Vertex_expandBy(hkArr* self, hkMemoryAllocator& alloc, int n)
{
  int oldSize = self->m_size;
  int need = oldSize + n;
  int cap = self->m_capAndFlags & 0x3fffffff;
  if (cap < need) {
    int c = cap * 2;
    hkArrayUtil::_reserve(alloc, self, (need < c) ? c : need, 32);
  }
  self->m_size += n;
  return self->m_data + oldSize;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_expandBy

// @f4 0x141fe7750  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_expandBy {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_expandBy(Buffer* object, void* alloc, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, alloc, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_expandBy

// @f4 0x141fe77c0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_VPolygonCollectionBase {
// src: PC_PDB_2019 0x141fe77c0
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdVertexGeometry { public: class VPolygonCollectionBase { public: class VPolygonIdDiscriminant; }; };

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};


template<>
void hkArrayBase<hkHandle<unsigned int, 0u, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::_pushBack(hkMemoryAllocator& alloc, const hkHandle<unsigned int, 0u, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkHandle<unsigned int, 0u, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>));
    }
    std::copy_n(&t, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArrayBase_pushBack_VPolygonCollectionBase

// @f4 0x141fe7810  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_EdgeIdDiscriminant {
class hkMemoryAllocator;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    template <typename T>
    static void constructWithCopy(T* p, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            p[i] = tcopy;
    }
};

namespace hkcdVertexGeometry
{
    struct EdgeIdDiscriminant;
}

template <typename T, T invalid, typename D>
struct hkHandle
{
    T m_value;
};

template <typename T>
class hkArrayBase
{
public:
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

// src: PC_PDB_2019 0x141fe7810
template <>
void hkArrayBase<hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant> >::_pushBack(
    hkMemoryAllocator& alloc, const hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(alloc, this, sizeof(t));
    hkArrayUtil::constructWithCopy(m_data + m_size, 1, t);
    ++m_size;
}
}   // namespace ns_hkArrayBase_pushBack_EdgeIdDiscriminant

// @f4 0x141fe7860  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x14175a050 (the real name: void hkArrayBase<class hknpCollisionCacheRange>::_pushBack(class hkMemoryAllocator &,class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x14175a050); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpCollisionCacheRange>::_pushBack(hkMemoryAllocator& alloc, const hknpCollisionCacheRange& t);
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_pushBack

// @f4 0x141fe78c0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkcdVertexGeometry_Line_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x14175a050 (the real name: void hkArrayBase<class hknpCollisionCacheRange>::_pushBack(class hkMemoryAllocator &,class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x14175a050); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpCollisionCacheRange>::_pushBack(hkMemoryAllocator& alloc, const hknpCollisionCacheRange& t);
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Line_pushBack

// @f4 0x141fe7920  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkcdIntAabb_pushBack {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow


struct hkArrayUtilBase {};

struct hkcdIntAabb
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    hkcdIntAabb* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_hkcdIntAabb_pushBack(EntryArray* array, hkMemoryAllocator& alloc, const hkcdIntAabb* t)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(alloc, array, 0x20);

    hkcdIntAabb* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = t->unk00;
        slot->unk10 = t->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkcdIntAabb_pushBack

// @f4 0x141fe7980  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_EdgeIdDiscriminant {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_reserve_hkcdVertexGeometry(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_EdgeIdDiscriminant

// @f4 0x141fe79d0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_reserve {
class hkMemoryAllocator {};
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

// src: PC_PDB_2019 0x141fe79d0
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
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_reserve

// @f4 0x141fe7a20  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkcdVertexGeometry_Line_reserve {
class hkMemoryAllocator {};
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

// src: PC_PDB_2019 0x141fe7a20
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
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Line_reserve

// @f4 0x141fe7a70  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_reserve {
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

LocalHashSlot* hkArrayBase_hkcdVertexGeometry_Vertex_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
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
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_reserve

// @f4 0x141fe7ac0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_reserve {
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

LocalHashSlot* hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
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
}   // namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_reserve

// @f4 0x141fe7b10  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_EdgeIdDiscriminant {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7b10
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
}   // namespace ns_hkArrayBase_setSize_EdgeIdDiscriminant

// @f4 0x141fe7b70  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_setSize {
class hkMemoryAllocator {};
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
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7b70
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
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Edge_setSize

// @f4 0x141fe7bd0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkcdVertexGeometry_Line_setSize {
class hkMemoryAllocator;

struct hkResult {
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

namespace hkcdVertexGeometry {
struct Line {
    uint64_t m_data[2];
};
} // namespace hkcdVertexGeometry

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getCapacity() const {
        return m_capacityAndFlags & CAPACITY_MASK;
    }

    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7bd0
template <>
void hkArrayBase<hkcdVertexGeometry::Line>::_setSize(hkMemoryAllocator& alloc, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int cap2 = 2 * capacity;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(hkcdVertexGeometry::Line)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Line_setSize

// @f4 0x141fe7c30  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_setSize {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fe7c30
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
}   // namespace ns_hkArrayBase_hkcdVertexGeometry_Vertex_setSize

// @f4 0x141fe7c90  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_setSize {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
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

// src: PC_PDB_2019 0x141fe7c90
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
}   // namespace ns_hkArrayBase_hkcdVertexGeometryImpl_VertexLinePair_setSize

// @f4 0x141fe7e90  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_EdgeIdDiscriminant {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe7e90)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_EdgeIdDiscriminant

// @f4 0x141fe7ef0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometry_Edge {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe7ef0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometry_Edge

// @f4 0x141fe7f50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_Line {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe7f50)


extern "C" void* hkContainerHeapAllocator_s_alloc;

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
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_Line

// @f4 0x141fe7fb0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometry_Vertex {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe7fb0)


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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometry_Vertex

// @f4 0x141fe8010  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometryImpl {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe8010)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdVertexGeometryImpl

// @f4 0x141fe8070  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkKeyPair_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe8070)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_hkKeyPair_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141fe80d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkcdIntAabb_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141fe80d0)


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
}   // namespace ns_hkArray_hkcdIntAabb_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141fe81b0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_expandBy {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdVertexGeometry {
struct Edge
{
    uint64_t unk00;
    uint64_t unk08;
};
}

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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141fe81b0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdVertexGeometry::Edge* hkArray<hkcdVertexGeometry::Edge, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_expandBy

// @f4 0x141fe8220  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_expandBy {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdVertexGeometry {
struct Line
{
    uint64_t unk00;
    uint64_t unk08;
};
}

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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141fe8220
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdVertexGeometry::Line* hkArray<hkcdVertexGeometry::Line, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_expandBy

// @f4 0x141fe8290  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkcdVertexGeometry_Vertex_hkContainerHeapAllocator_expandBy {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdVertexGeometry {
struct Vertex
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
}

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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141fe8290
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdVertexGeometry::Vertex* hkArray<hkcdVertexGeometry::Vertex, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkcdVertexGeometry_Vertex_hkContainerHeapAllocator_expandBy

// @f4 0x141fe8300  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_expandBy_hkcdVertexGeometryImpl {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdVertexGeometryImpl {
struct VertexLinePair
{
    uint64_t unk00;
};
}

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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141fe8300
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdVertexGeometryImpl::VertexLinePair* hkArray<hkcdVertexGeometryImpl::VertexLinePair, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_expandBy_hkcdVertexGeometryImpl

// @f4 0x141fe8790  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:150
namespace ns_hkcdVertexGeometryImpl_VertexLinePair_less {
struct VertexLinePair { unsigned char unknown[4]; unsigned key; };

bool hkcdVertexGeometryImpl_VertexLinePair_less(const VertexLinePair* vA, const VertexLinePair* vB)
{
    return vA->key < vB->key;
}
}   // namespace ns_hkcdVertexGeometryImpl_VertexLinePair_less

// @f4 0x141fe87a0  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:134
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectordConstants")
namespace ns_hkcdVertexGeometryImpl_linesCoincide {
// src: PC_PDB_2019 0x141fe87a0 (names, params geomPlanes/edgeA/edgeB, locals planesA/planesB)
// src: Havok 2013.2 source (hkcdVertexGeometry.cpp:130-137, hkcdVertexGeometryImpl::linesCoincide)
// src: Havok 2014.1.0 (hkcdPlanarGeometryPlanesCollection.h:21, .inl:12-25)
#define g_vectordConstants g_vectordConstants_2
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 hkcdPlanarGeometryPlanesCollection.h:21, .inl:12-25
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;

	__forceinline void getPlane(PlaneId planeId, Plane& planeOut) const
	{
		const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
		const Plane& p = m_planes[idx];

		if ( planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG )
		{
			planeOut.setOpposite(p);
		}
		else
		{
			planeOut = p;
		}
	}

	hkVector4f m_offsetAndScale;
	hkArray<Plane> m_planes;
	mutable OrientationCache* m_cache;
	class hkCriticalSection* m_criticalAccess;
};

namespace hkcdVertexGeometryImpl
{
	typedef hkcdPlanarGeometryPrimitives::Plane		Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId	PlaneId;
	typedef hkcdPlanarGeometryPlanesCollection		PlanesCollection;

	//
	//	Returns true if two lines coincide

	hkBool32 __cdecl linesCoincide(const PlanesCollection* geomPlanes, const hkIntVector& edgeA, const hkIntVector& edgeB)
	{
		Plane planesA[2];	geomPlanes->getPlane(PlaneId(edgeA.getComponent<0>()), planesA[0]);		geomPlanes->getPlane(PlaneId(edgeA.getComponent<1>()), planesA[1]);
		Plane planesB[2];	geomPlanes->getPlane(PlaneId(edgeB.getComponent<0>()), planesB[0]);		geomPlanes->getPlane(PlaneId(edgeB.getComponent<1>()), planesB[1]);

		return	hkcdPlanarGeometryPredicates::edgeOnPlane(planesA[0], planesA[1], planesB[0]) &&
				hkcdPlanarGeometryPredicates::edgeOnPlane(planesA[0], planesA[1], planesB[1]);
	}
}
}   // namespace ns_hkcdVertexGeometryImpl_linesCoincide
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectordConstants")

// @f4 0x141fe9010  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_VPolygonCollectionBase {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
    template <typename T>
    static void constructWithCopy(T* p, int n, const T& t)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
};

template <typename T, T N, typename D>
struct hkHandle
{
    T m_value;
};

namespace hkcdVertexGeometry
{
    struct VPolygonCollectionBase
    {
        struct VPolygonIdDiscriminant;
    };
}

template <typename T, typename Allocator>
struct hkArray
{
    void pushBack(const T& t);
    void pushBackUnchecked(const T& t)
    {
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

typedef hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> VPolygonId;

// src: PC_PDB_2019 0x141fe9010
template <>
void hkArray<VPolygonId, hkContainerHeapAllocator>::pushBack(const VPolygonId& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(VPolygonId));
    pushBackUnchecked(e);
}
}   // namespace ns_hkArray_pushBack_VPolygonCollectionBase

// @f4 0x141fe9060  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_EdgeIdDiscriminant {
// src: PC_PDB_2019 0x141fe9060
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdVertexGeometry { public: struct EdgeIdDiscriminant; };

struct hkContainerTempAllocator;


template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>));
    }
    std::copy_n(&e, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_EdgeIdDiscriminant

// @f4 0x141fe90b0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x14175a880 (the real name: void hkArray<class hknpCollisionCacheRange,struct hkContainerHeapAllocator>::pushBack(class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x14175a880); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::pushBack(const hknpCollisionCacheRange& e);
}   // namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_pushBack

// @f4 0x141fe9110  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x14175a880 (the real name: void hkArray<class hknpCollisionCacheRange,struct hkContainerHeapAllocator>::pushBack(class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x14175a880); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::pushBack(const hknpCollisionCacheRange& e);
}   // namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_pushBack

// @f4 0x141fe9170  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkcdIntAabb_hkContainerHeapAllocator_pushBack {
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
    void pushBack(const T& e);
    void pushBackImpl(const T& e) {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        ::new ((this->m_data + this->m_size)) T(e);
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
struct hkcdIntAabb { hkIntVector m_min; hkIntVector m_max; };

// src: PC_PDB_2019 0x141fe9170
template <>
void hkArray<hkcdIntAabb, hkContainerHeapAllocator>::pushBack(const hkcdIntAabb& e) {
    pushBackImpl(e);
}
}   // namespace ns_hkArray_hkcdIntAabb_hkContainerHeapAllocator_pushBack

// @f4 0x141fe9220  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_reserve {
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

// src: PC_PDB_2019 0x141fe9220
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
}   // namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_reserve

// @f4 0x141fe94b0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_EdgeIdDiscriminant {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141fe94b0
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
}   // namespace ns_hkArray_setSize_EdgeIdDiscriminant

// @f4 0x141fe9510  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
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
    void setSize(int n);
};

// src: PC_PDB_2019 0x141fe9510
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
}   // namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_setSize

// @f4 0x141fe9570  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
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
    void setSize(int n);
};

// src: PC_PDB_2019 0x141fe9570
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
}   // namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_setSize

// @f4 0x141fe95d0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkcdVertexGeometry_Vertex_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141fe95d0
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
}   // namespace ns_hkArray_hkcdVertexGeometry_Vertex_hkContainerHeapAllocator_setSize

// @f4 0x141fe9630  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hkcdVertexGeometryImpl {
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

// src: PC_PDB_2019 0x141fe9630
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
}   // namespace ns_hkArray_setSize_hkcdVertexGeometryImpl

// @f4 0x141fe96b0  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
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

// @f4 0x141fe96e0  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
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

// @f4 0x141fe9710  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkcdVertexGeometry_Vertex_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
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

// @f4 0x141fe9740  Havok/common/base/types/hkBaseTypes.h:868
struct Obj
{
    void* f;
    void* hkPadSpu_hkcdVertexGeometryImpl_VertexPlanePair_val();
};

void* Obj::hkPadSpu_hkcdVertexGeometryImpl_VertexPlanePair_val()
{
    return f;
}

// @f4 0x141fe9750  Havok/common/base/types/hkhandle.h:67
// hkHandle_value_VPolygonCollectionBase: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_value_VPolygonCollectionBase(int* self)
{
    return *self;
}

// @f4 0x141fe9760  Havok/common/base/types/hkhandle.h:67
// hkHandle_value_EdgeIdDiscriminant: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_value_EdgeIdDiscriminant(int* self)
{
    return *self;
}

// @f4 0x141fe9770  Havok/common/base/types/hkhandle.h:67
// hkHandle_value_LineIdDiscriminant: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_value_LineIdDiscriminant(int* self)
{
    return *self;
}

// @f4 0x141fe9780  Havok/common/base/types/hkhandle.h:69
// hkHandle_valueUnchecked_VPolygonCollectionBase: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_valueUnchecked_VPolygonCollectionBase(int* self)
{
    return *self;
}

// @f4 0x141fe9790  Havok/common/base/types/hkhandle.h:69
// hkHandle_valueUnchecked_EdgeIdDiscriminant: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_valueUnchecked_EdgeIdDiscriminant(int* self)
{
    return *self;
}

// @f4 0x141fe97a0  Havok/common/base/types/hkhandle.h:69
// hkHandle_valueUnchecked_LineIdDiscriminant: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_valueUnchecked_LineIdDiscriminant(int* self)
{
    return *self;
}
