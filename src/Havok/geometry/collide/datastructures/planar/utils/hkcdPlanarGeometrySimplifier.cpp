// Functions of Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "shared/HashSlot.h"
#include "shared/HkReferencedObject.h"
#include "shared/StackAlloc.h"
#include "shared/ValueBuffer.h"
#include "havok_base.h"
#include "types/hkcdPlanarGeometry.h"

// @f4 0x141feebb0  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier.cpp:173
namespace ns_hkndPlanarSimplificationImpl_Simplifier_ctor {
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntityDebugger;
class hkcdVertexGeometry;
struct EdgePolyPair { char pad[16]; };
struct hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant; };
struct VPolygonIdDiscriminant;
template <typename T, T invalid, typename D> struct hkHandle { hkHandle() : m_value(invalid) {} T m_value; };

template <class T> struct hkRefPtr { T* m_pntr; };


class hkcdPlanarEntity
{
public:
    virtual ~hkcdPlanarEntity();
    char pad08[0x8];
    hkcdPlanarEntityDebugger* m_debugger;                       // 0x10
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;      // 0x18
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planes, int numPlanes, hkcdPlanarEntityDebugger* debugger) throw();
    char pad28[0x30 - 0x20];
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    hkcdPlanarSolid(const hkcdPlanarGeometryPlanesCollection* planes, int numPlanes, hkcdPlanarEntityDebugger* debugger) throw();
    char pad20[0x30 - 0x20];
};

class hkcdConvexCellsTree2D
{
public:
    hkcdConvexCellsTree2D(hkcdPlanarGeometry* geom, hkHandle<unsigned int, 0xfffffff, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> plane) throw();
    char pad00[0x30];
};

struct hkPseudoRandomGenerator
{
    hkPseudoRandomGenerator() : m_current(13), m_seed(13) {}
    int m_current;
    int m_seed;
};

namespace hkndPlanarSimplificationImpl
{
    class Simplifier
    {
    public:
        Simplifier(hkcdPlanarGeometry* planarGeom, const hkcdVertexGeometry* vertexGeom);

        hkcdPlanarGeometry& m_planarGeom;
        const hkcdVertexGeometry& m_vertexGeom;
        hkArray<EdgePolyPair, hkContainerHeapAllocator> m_edgePolyPairs;
        hkArray<hkHandle<unsigned int, 0, VPolygonIdDiscriminant>, hkContainerHeapAllocator> m_polyGroupIds;
        hkArray<hkHandle<unsigned int, 0xfffffff, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> m_boundaryPlanes;
        hkcdPlanarGeometry m_workingGeom;
        hkcdPlanarSolid m_workingSolid;
        hkcdConvexCellsTree2D m_workingRegions;
        hkPseudoRandomGenerator m_rng;
    };
}

// src: PC_PDB_2019 0x141feebb0
hkndPlanarSimplificationImpl::Simplifier::Simplifier(hkcdPlanarGeometry* planarGeom, const hkcdVertexGeometry* vertexGeom)
    : m_planarGeom(*planarGeom),
      m_vertexGeom(*vertexGeom),
      m_workingGeom(planarGeom->m_planes.m_pntr, 0, planarGeom->m_debugger),
      m_workingSolid(planarGeom->m_planes.m_pntr, 0, planarGeom->m_debugger),
      m_workingRegions(&m_workingGeom, hkHandle<unsigned int, 0xfffffff, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>())
{
}
}   // namespace ns_hkndPlanarSimplificationImpl_Simplifier_ctor

// @f4 0x141fefbd0  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier.cpp:361
namespace ns_hkndPlanarSimplificationImpl_Simplifier_collectBoundaryEdges {
class hkcdPlanarGeometry;

class hkcdPlanarGeometryPlanesCollection;
class hkcdVertexGeometry
{
public:
	struct EdgeIdDiscriminant
	{
	};
	struct LineIdDiscriminant
	{
	};
	typedef hkHandle<unsigned int, 4294967295, EdgeIdDiscriminant> EdgeId;
	typedef hkHandle<unsigned int, 4294967295, LineIdDiscriminant> LineId;

	struct Edge
	{
		__forceinline LineId getLineId() const { return LineId(m_data.getComponent<2>()); }
		hkIntVector m_data;
	};
	struct Line
	{
		hkIntVector m_data;
	};
	struct Vertex
	{
		hkIntVector m_planes;
		hkIntVector m_pos;
	};
	struct VPolygon
	{
		inline EdgeId getBoundaryEdgeId(int i) const { return EdgeId((&m_userData)[1 + i] & 0x1fffffff); }
		unsigned int m_materialId;
		unsigned int m_userData;
	};
	class VPolygonCollectionBase
	{
	public:
		struct VPolygonIdDiscriminant
		{
		};
		typedef hkHandle<unsigned int, 0, VPolygonIdDiscriminant> VPolygonId;
		char m_gap0x00[0x10];
		hkArray<int, hkContainerHeapAllocator> m_storage;
	};
	struct VPolygonCollection : public VPolygonCollectionBase
	{
		__forceinline const VPolygon& getPolygon(VPolygonId polyId) const { return *reinterpret_cast<const VPolygon*>(&m_storage[polyId.value()]); }
		__forceinline int getNumBoundaryEdges(VPolygonId polyId) const
		{
			const int* planes = &m_storage[polyId.value() + 1];
			int count = 0;
			while ( !(planes[count++] & 0x20000000) ) {}
			return count - 1;
		}
	};
	typedef VPolygonCollectionBase::VPolygonId VPolygonId;

	__forceinline const VPolygonCollection& getPolygons() const { return m_polys; }
	__forceinline const Edge& getEdge(EdgeId edgeId) const { return m_edges[edgeId.value() & (~0x10000000)]; }

	char m_gap0x00[0x18];
	hkcdPlanarGeometryPlanesCollection* m_planes;
	hkArray<Vertex, hkContainerHeapAllocator> m_vertices;
	hkArray<Line, hkContainerHeapAllocator> m_lines;
	hkArray<Edge, hkContainerHeapAllocator> m_edges;
	VPolygonCollection m_polys;
};

namespace hkAlgorithm
{
	template <typename T, typename L>
	void __cdecl quickSortRecursive(T* pArr, int d, int h, L cmpLess);

	// src: Havok 2013.2.0 SDK, hkSort.inl
	template <typename T, typename L>
	__forceinline void __cdecl quickSort(T* pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			int low = 0;
			int high = iSize - 1;
			quickSortRecursive(pArr, low, high, cmpLess);
		}
	}
}

namespace hkndPlanarSimplificationImpl
{
	struct EdgePolyPair
	{
		static bool edgeEqual(const EdgePolyPair& pairA, const EdgePolyPair& pairB)
		{
			return (pairA.m_edgeId.valueUnchecked() & (~0x10000000)) == (pairB.m_edgeId.valueUnchecked() & (~0x10000000));
		}
		hkcdVertexGeometry::EdgeId m_edgeId;
		unsigned int m_vPolyIdx;
	};

	class Simplifier
	{
	public:
		void collectBoundaryEdges(const hkArray<hkcdVertexGeometry::VPolygonId, hkContainerHeapAllocator>& vPolyIds, hkArray<EdgePolyPair, hkContainerHeapAllocator>& boundaryEdgesOut);
		hkcdPlanarGeometry& m_planarGeom;
		const hkcdVertexGeometry& m_vertexGeom;
	};
}

bool __cdecl hkndPlanarSimplificationImpl_EdgePolyPair_edgeLess(const hkndPlanarSimplificationImpl::EdgePolyPair& pairA, const hkndPlanarSimplificationImpl::EdgePolyPair& pairB); // hkndPlanarSimplificationImpl::EdgePolyPair::edgeLess

using namespace hkndPlanarSimplificationImpl;

// src: Havok 2013.2.0 SDK, hkcdPlanarGeometrySimplifier.cpp
void Simplifier::collectBoundaryEdges(const hkArray<hkcdVertexGeometry::VPolygonId, hkContainerHeapAllocator>& vPolyIds, hkArray<EdgePolyPair, hkContainerHeapAllocator>& boundaryEdgesOut)
{
	const hkcdVertexGeometry::VPolygonCollection& vPolys = m_vertexGeom.getPolygons();

	for (int k = vPolyIds.getSize() - 1; k >= 0; k--)
	{
		const hkcdVertexGeometry::VPolygonId vPolyId = vPolyIds[k];
		const hkcdVertexGeometry::VPolygon& vPoly = vPolys.getPolygon(vPolyId);
		const int numBounds = vPolys.getNumBoundaryEdges(vPolyId);

		hkcdVertexGeometry::LineId prevLineId = hkcdVertexGeometry::LineId::invalid();
		bool isDegenerate = true;
		for (int bi = numBounds - 1; bi >= 0; bi--)
		{
			const hkcdVertexGeometry::EdgeId edgeId = vPoly.getBoundaryEdgeId(bi);
			const hkcdVertexGeometry::Edge& edge = m_vertexGeom.getEdge(edgeId);
			EdgePolyPair& epPair = boundaryEdgesOut.expandOne();

			if ( !prevLineId.isValid() ) { prevLineId = edge.getLineId(); }
			else if ( prevLineId != edge.getLineId() ) { isDegenerate = false; }

			epPair.m_edgeId = edgeId;
			epPair.m_vPolyIdx = vPolyId.value();
		}

		if ( isDegenerate )
		{
			boundaryEdgesOut.popBack(numBounds);
		}
	}

	const int numEdgePairs = boundaryEdgesOut.getSize();
	hkAlgorithm::quickSort(boundaryEdgesOut.begin(), numEdgePairs, hkndPlanarSimplificationImpl_EdgePolyPair_edgeLess);

	EdgePolyPair prevEdge;
	{
		prevEdge.m_edgeId = hkcdVertexGeometry::EdgeId::invalid();
		prevEdge.m_vPolyIdx = (hkUint32)-1;
		boundaryEdgesOut.pushBack(prevEdge);
	}

	{
		int prevGroupStartIdx = 0;
		int wi = 0;

		for (int k = 0; k <= numEdgePairs; k++)
		{
			const EdgePolyPair& crtPair = boundaryEdgesOut[k];
			if ( !EdgePolyPair::edgeEqual(prevEdge, crtPair) )
			{
				switch ( k - prevGroupStartIdx )
				{
				case 0:
				case 2:
					break;
				case 1:
					{
						boundaryEdgesOut[wi++] = boundaryEdgesOut[prevGroupStartIdx];
					}
					break;
				default:
					break;
				}

				prevGroupStartIdx = k;
				prevEdge.m_edgeId = crtPair.m_edgeId;
			}
		}

		boundaryEdgesOut.setSize(wi);
	}
}
}   // namespace ns_hkndPlanarSimplificationImpl_Simplifier_collectBoundaryEdges

// @f4 0x141fefeb0  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier.cpp:449
namespace ns_hkndPlanarSimplificationImpl_Simplifier_extractBoundaryPlanes {
// src: PC_PDB_2019 0x141fefeb0
// hkndPlanarSimplificationImpl::Simplifier::extractBoundaryPlanes
// (Havok/Geometry/Collide/DataStructures/Planar/Utils/hkcdPlanarGeometrySimplifier.cpp): for every boundary
// edge, looks up the edge's polygon and outputs the polygon plane that is not the support plane (flip bit cleared).

class hkMemoryAllocator;



extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc




struct PlaneIdDiscriminant;


namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
    enum
    {
        FLIPPED_PLANE_FLAG = 0x10000000,
    };
}

typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

// src: PC_PDB_2019 (hkcdVertexGeometry, reduced): edges and polygons as 4-int vectors
class hkcdVertexGeometry
{
public:
    char unk00[0x30];
    hkArray<hkIntVector, hkContainerHeapAllocator> m_polys;   // 30: plane ids of the polygon's two sides in x, y
    hkArray<hkIntVector, hkContainerHeapAllocator> m_edges;   // 40: polygon id in z
};


namespace hkndPlanarSimplificationImpl
{
    // src: PC_PDB_2019 (EdgePolyPair, reduced)
    struct EdgePolyPair
    {
        int m_edgeId;   // 00
        int m_polyId;   // 04
    };

    // src: PC_PDB_2019 (Simplifier, reduced)
    class Simplifier
    {
    public:
        void extractBoundaryPlanes(PlaneId supportPlaneId, const hkArray<EdgePolyPair, hkContainerHeapAllocator>& boundaryEdgesIn, hkArray<PlaneId, hkContainerHeapAllocator>& planeIdsOut);

        hkcdPlanarGeometry& m_planarGeom;          // 00
        const hkcdVertexGeometry& m_vertexGeom;    // 08
    };
}

void hkndPlanarSimplificationImpl::Simplifier::extractBoundaryPlanes(PlaneId supportPlaneId, const hkArray<EdgePolyPair, hkContainerHeapAllocator>& boundaryEdgesIn, hkArray<PlaneId, hkContainerHeapAllocator>& planeIdsOut)
{
    const int numEdges = boundaryEdgesIn.getSize();
    planeIdsOut.setSize(numEdges);

    for (int k = numEdges - 1; k >= 0; k--) {
        const int edgeId = boundaryEdgesIn[k].m_edgeId & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG;
        const hkIntVector& edge = m_vertexGeom.m_edges[edgeId];
        const hkIntVector& poly = m_vertexGeom.m_polys[edge.getComponent<2>()];

        PlaneId planeId;
        planeId.m_value = poly.getComponent<0>();
        if (((planeId.m_value ^ supportPlaneId.value()) & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG) == 0)
            planeId.m_value = poly.getComponent<1>();
        planeIdsOut[k].m_value = planeId.m_value & ~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG;
    }
}
}   // namespace ns_hkndPlanarSimplificationImpl_Simplifier_extractBoundaryPlanes

// @f4 0x141ff0020  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_PolygonIdDiscriminant {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141ff0020)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkcdPlanarGeometryPolygonCollection(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_PolygonIdDiscriminant

// @f4 0x141ff0070  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_PolygonIdDiscriminant {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141ff0070)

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

void hkDeallocateStack_PolygonIdDiscriminant(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_PolygonIdDiscriminant

// @f4 0x141ff0120  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_EdgePolyPair {
// src: PC_PDB_2019 0x141ff0120




struct hkcdVertexGeometry { struct EdgeIdDiscriminant {}; };
namespace hkndPlanarSimplificationImpl { struct EdgePolyPair { hkHandle<uint32_t, 4294967295U, hkcdVertexGeometry::EdgeIdDiscriminant> m_edgeId; uint32_t m_vPolyIdx; }; }
typedef bool (*CmpFn)(const hkndPlanarSimplificationImpl::EdgePolyPair&, const hkndPlanarSimplificationImpl::EdgePolyPair&);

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
void quickSortRecursive<hkndPlanarSimplificationImpl::EdgePolyPair, CmpFn>(hkndPlanarSimplificationImpl::EdgePolyPair* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkndPlanarSimplificationImpl::EdgePolyPair str;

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
                hkndPlanarSimplificationImpl::EdgePolyPair zal;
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
}   // namespace ns_hkAlgorithm_quickSortRecursive_EdgePolyPair

// @f4 0x141ff02d0  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_PolyMtlPair {
// src: PC_PDB_2019 0x141ff02d0




struct hkcdVertexGeometry { struct VPolygonCollectionBase { struct VPolygonIdDiscriminant {}; }; };
namespace hkndPlanarSimplificationImpl { struct PolyMtlPair { uint32_t m_materialId; hkHandle<uint32_t, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> m_vPolyId; }; }
typedef bool (*CmpFn)(const hkndPlanarSimplificationImpl::PolyMtlPair&, const hkndPlanarSimplificationImpl::PolyMtlPair&);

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
void quickSortRecursive<hkndPlanarSimplificationImpl::PolyMtlPair, CmpFn>(hkndPlanarSimplificationImpl::PolyMtlPair* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkndPlanarSimplificationImpl::PolyMtlPair str;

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
                hkndPlanarSimplificationImpl::PolyMtlPair zal;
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
}   // namespace ns_hkAlgorithm_quickSortRecursive_PolyMtlPair

// @f4 0x141ff0520  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_ctor_hkcdPlanarGeometryPolygonCollection {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray {
    uint32_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint32_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x141ff0520
hkLocalArray::hkLocalArray(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint32_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint32_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint32_t*>(cur);
        } else {
            mem = static_cast<uint32_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkLocalArray_ctor_hkcdPlanarGeometryPolygonCollection

// @f4 0x141ff05d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_EdgePolyPair {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff05d0)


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
}   // namespace ns_hkArray_dtor_EdgePolyPair

// @f4 0x141ff0630  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_PolyMtlPair {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff0630)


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
}   // namespace ns_hkArray_dtor_PolyMtlPair

// @f4 0x141ff0770
namespace ns_hkcdConvexCellsTree_dtor_hkcdPlanarGeometryPolygonCollection {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char hkBaseObject_vftable[];

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkcdConvexCellsTree_dtor_hkcdPlanarGeometryPolygonCollection(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    (&apArg1->m20)[0] = 0;
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    (&apArg1->m18)[0] = 0;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkcdConvexCellsTree_dtor_hkcdPlanarGeometryPolygonCollection

// @f4 0x141ff0870
namespace ns_hkndPlanarSimplificationImpl_Simplifier_dtor {
struct Simplifier;
struct hkMemoryAllocator;

struct Simplifier
{
    uint8_t pad0[0x10];
    void* m_edgePolyPairs_m_data; // +0x10
    int m_edgePolyPairs_m_size; // +0x18
    int m_edgePolyPairs_m_capacityAndFlags; // +0x1c
    void* m_polyGroupIds_m_data; // +0x20
    int m_polyGroupIds_m_size; // +0x28
    int m_polyGroupIds_m_capacityAndFlags; // +0x2c
    void* m_boundaryPlanes_m_data; // +0x30
    int m_boundaryPlanes_m_size; // +0x38
    int m_boundaryPlanes_m_capacityAndFlags; // +0x3c
    unsigned char m40; // +0x40
    uint8_t pad41[0x2f];
    unsigned char m70; // +0x70
    uint8_t pad71[0x2f];
    unsigned char ma0; // +0xa0
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkcdPlanarGeometry_dtor(void*);
void* hkcdPlanarSolid_dtor(void*);
void* hkcdConvexCellsTree_dtor_hkcdPlanarGeometryPolygonCollection(void*);

void hkndPlanarSimplificationImpl_Simplifier_dtor(Simplifier* apArg1)
{
    hkcdConvexCellsTree_dtor_hkcdPlanarGeometryPolygonCollection(&apArg1->ma0);
    hkcdPlanarSolid_dtor(&apArg1->m70);
    hkcdPlanarGeometry_dtor(&apArg1->m40);
    int value4 = apArg1->m_boundaryPlanes_m_capacityAndFlags;
    apArg1->m_boundaryPlanes_m_size = 0;
    if (value4 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_boundaryPlanes_m_data, (value4 & 0x3fffffff) * 4);
    }
    apArg1->m_boundaryPlanes_m_data = 0;
    apArg1->m_boundaryPlanes_m_capacityAndFlags = 0x80000000;
    int value6 = (&apArg1->m_polyGroupIds_m_capacityAndFlags)[0];
    apArg1->m_polyGroupIds_m_size = 0;
    if (value6 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_polyGroupIds_m_data, (value6 & 0x3fffffff) * 4);
    }
    apArg1->m_polyGroupIds_m_data = 0;
    (&apArg1->m_polyGroupIds_m_capacityAndFlags)[0] = 0x80000000;
    int value8 = apArg1->m_edgePolyPairs_m_capacityAndFlags;
    apArg1->m_edgePolyPairs_m_size = 0;
    if (value8 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_edgePolyPairs_m_data, (value8 & 0x3fffffff) * 8);
    }
    apArg1->m_edgePolyPairs_m_capacityAndFlags = 0x80000000;
    (&apArg1->m_edgePolyPairs_m_data)[0] = 0;
}
}   // namespace ns_hkndPlanarSimplificationImpl_Simplifier_dtor

// @f4 0x141ff09e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_clearAndDeallocate {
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

void hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_clearAndDeallocate

// @f4 0x141ff0a40  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_PolyMtlPair_clearAndDeallocate {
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

void hkArrayBase_hkndPlanarSimplificationImpl_PolyMtlPair_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_PolyMtlPair_clearAndDeallocate

// @f4 0x141ff0aa0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_expandOne {
// src: PC_PDB_2019 0x141ff0aa0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkndPlanarSimplificationImpl
{
	struct EdgePolyPair
	{
		char m_pad[8];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ff0aa0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>;
}   // namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_expandOne

// @f4 0x141ff0af0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_PolyMtlPair_expandOne {
// src: PC_PDB_2019 0x141ff0af0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkndPlanarSimplificationImpl
{
	struct PolyMtlPair
	{
		char m_pad[8];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ff0af0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>;
}   // namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_PolyMtlPair_expandOne

// @f4 0x141ff0b40  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_pushBack {
struct QwordArray;

struct PtrArray {
    void** items;
    int32_t size;
    uint32_t sizeAndFlags;
};
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_pushBack(PtrArray* array, void* alloc, void** t)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (QwordArray*)array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *t;
    ++array->size;
}
}   // namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_pushBack

// @f4 0x141ff0ba0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_VPolygonCollectionBase {
namespace hkcdVertexGeometry {
class VPolygonCollectionBase {
public:
    struct VPolygonIdDiscriminant;
};
}


struct hkResult {
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    Enum m_enum;
    ~hkResult() {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);
};


template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

template <>
// src: PC_PDB_2019 0x141ff0ba0
hkResult hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> >::_reserve(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int newCapacity = n;
        if (n < capacity * 2) {
            newCapacity = capacity * 2;
        }
        return hkArrayUtil::_reserve(alloc, this, newCapacity, 4);
    }
    hkResult result;
    result.m_enum = hkResult::HK_SUCCESS;
    return result;
}
}   // namespace ns_hkArrayBase_reserve_VPolygonCollectionBase

// @f4 0x141ff0bf0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_reserve {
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

LocalHashSlot* hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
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
}   // namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_reserve

// @f4 0x141ff0c40  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_VPolygonCollectionBase {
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

// src: PC_PDB_2019 0x141ff0c40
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
}   // namespace ns_hkArrayBase_setSize_VPolygonCollectionBase

// @f4 0x141ff0ca0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_setSize {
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

// src: PC_PDB_2019 0x141ff0ca0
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
}   // namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_setSize

// @f4 0x141ff0d40  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_EdgePolyPair {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff0d40)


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
}   // namespace ns_hkArray_clearAndDeallocate_EdgePolyPair

// @f4 0x141ff0da0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_PolyMtlPair {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff0da0)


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
}   // namespace ns_hkArray_clearAndDeallocate_PolyMtlPair

// @f4 0x141ff0e10  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier.cpp:81
bool hkndPlanarSimplificationImpl_EdgePolyPair_edgeLess(const unsigned* left, const unsigned* right)
{
    return (*left & ~(1u << 28)) < (*right & ~(1u << 28));
}

// @f4 0x141ff0e30  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_EdgePolyPair {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_expandOne_EdgePolyPair(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_EdgePolyPair

// @f4 0x141ff0e80  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_PolyMtlPair {
struct QwordArray;

struct LocalQwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

uint64_t* hkArray_expandOne_PolyMtlPair(LocalQwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_PolyMtlPair

// @f4 0x141ff0f50  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier.cpp:57
namespace ns_hkndPlanarSimplificationImpl_PolyMtlPair_less {
struct PolyMtlPair { unsigned key, index; };

bool hkndPlanarSimplificationImpl_PolyMtlPair_less(const PolyMtlPair* pairA, const PolyMtlPair* pairB)
{
    return pairA->key < pairB->key || (pairA->key == pairB->key && pairA->index < pairB->index);
}
}   // namespace ns_hkndPlanarSimplificationImpl_PolyMtlPair_less

// @f4 0x141ff0f70  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier.cpp:75
namespace ns_hkndPlanarSimplificationImpl_EdgePolyPair_polyLess {
struct EdgePolyPair { unsigned char unknown[4]; unsigned key; };

bool hkndPlanarSimplificationImpl_EdgePolyPair_polyLess(const EdgePolyPair* pairA, const EdgePolyPair* pairB)
{
    return pairA->key < pairB->key;
}
}   // namespace ns_hkndPlanarSimplificationImpl_EdgePolyPair_polyLess

// @f4 0x141ff0f90  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkndPlanarSimplificationImpl {
struct QwordArray;

struct EntryArray {
    uint64_t* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void hkArray_pushBack_hkndPlanarSimplificationImpl(EntryArray* array, const uint64_t* e)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 8);

    uint64_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *e;
    ++array->size;
}
}   // namespace ns_hkArray_pushBack_hkndPlanarSimplificationImpl

// @f4 0x141ff0ff0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_hkcdVertexGeometry {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArray_reserve_hkcdVertexGeometry(HashTable* table, HashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, &hkContainerHeapAllocator_s_alloc, (LocalHashTable*)table, size, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hkcdVertexGeometry

// @f4 0x141ff1050  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_VPolygonCollectionBase {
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

// src: PC_PDB_2019 0x141ff1050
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
}   // namespace ns_hkArray_setSize_VPolygonCollectionBase

// @f4 0x141ff10b0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hkndPlanarSimplificationImpl {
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

// src: PC_PDB_2019 0x141ff10b0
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
}   // namespace ns_hkArray_setSize_hkndPlanarSimplificationImpl
