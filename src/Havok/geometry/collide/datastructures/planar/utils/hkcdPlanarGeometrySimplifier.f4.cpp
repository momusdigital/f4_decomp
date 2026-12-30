// Functions of Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "shared/hkPseudoRandomGenerator.h"
#include "havok_base.h"
#include "types/hkcdPlanarGeometry.h"
#include "types/hkcdVertexGeometry.h"
#include "types/hkcdPlanarGeometrySimplifier.h"
#include "types/hkcdPlanarSolid.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

// @f4 0x141fee9a0  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier.cpp:792

namespace hkndPlanarSimplificationImpl {
    struct Simplifier {
        std::uint8_t pad[0xE0];

        Simplifier(hkcdPlanarGeometry* planarGeometry, hkcdVertexGeometry const* vertexGeometry);
        ~Simplifier();
        void execute();
    };
}


// src: PC_PDB_2019 0x141fee9a0
void hkcdPlanarGeometrySimplifier::execute(hkcdPlanarGeometry* planarGeometry, hkcdVertexGeometry const* vertexGeometry) {
    hkndPlanarSimplificationImpl::Simplifier s(planarGeometry, vertexGeometry);
    s.execute();
}

// @f4 0x141fee9e0  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier.cpp:802
namespace ns_hkcdPlanarGeometrySimplifier_buildSimplifyingSolidForPolygonGroup {

class hkcdVertexGeometry {
public:
    class VPolygonCollectionBase {
    public:
        struct VPolygonIdDiscriminant {};
        typedef hkHandle<hkUint32, 0, VPolygonIdDiscriminant> VPolygonId;
    };
};

class hkcdPlanarGeometryPolygonCollection {
public:
    struct PolygonIdDiscriminant {};
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

template <typename T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        T* p = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
        this->m_data = p;
        m_localMemory = p;
    }

    void ReleaseLocal()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkndPlanarSimplificationImpl {
    class Simplifier {
    public:
        Simplifier(hkcdPlanarGeometry* planarGeometry, const hkcdVertexGeometry* vertexGeometry);
        ~Simplifier();

        bool buildSimplifyingSolidForBoundedGroup(
            hkcdPlanarSolid& solidOut,
            const hkArray<hkcdVertexGeometry::VPolygonCollectionBase::VPolygonId, hkContainerHeapAllocator>& vPolyIds,
            hkLocalArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& pPolyIds,
            hkcdPlanarGeometryPrimitives::PlaneId& supportPlaneId,
            hkUint32 flags);

        hkUint64 m_pad[28];
    };
}

class hkcdPlanarGeometrySimplifier {
public:
    static void buildSimplifyingSolidForPolygonGroup(
        hkcdPlanarGeometry* planarGeometry,
        const hkcdVertexGeometry* vertexGeometry,
        const hkArray<hkcdVertexGeometry::VPolygonCollectionBase::VPolygonId, hkContainerHeapAllocator>& vPolyIds,
        hkcdPlanarSolid* solidOut);
};

// src: PC_PDB_2019 0x141fee9e0
void hkcdPlanarGeometrySimplifier::buildSimplifyingSolidForPolygonGroup(
    hkcdPlanarGeometry* planarGeometry,
    const hkcdVertexGeometry* vertexGeometry,
    const hkArray<hkcdVertexGeometry::VPolygonCollectionBase::VPolygonId, hkContainerHeapAllocator>& vPolyIds,
    hkcdPlanarSolid* solidOut)
{
    hkndPlanarSimplificationImpl::Simplifier s(planarGeometry, vertexGeometry);
    int numPolys = vPolyIds.getSize();
    hkLocalArray<hkcdPlanarGeometryPolygonCollection::PolygonId> pPolyIds(numPolys);
    pPolyIds.setSize(numPolys);
    {
        hkcdPlanarGeometryPrimitives::PlaneId supportPlaneId = hkcdPlanarGeometryPrimitives::PlaneId::invalid();
        s.buildSimplifyingSolidForBoundedGroup(*solidOut, vPolyIds, pPolyIds, supportPlaneId, 0);
    }
    pPolyIds.ReleaseLocal();
}
}   // namespace ns_hkcdPlanarGeometrySimplifier_buildSimplifyingSolidForPolygonGroup

// @f4 0x141feec70  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier.cpp:179
namespace ns_hkndPlanarSimplificationImpl_Simplifier_execute {
class hkcdPlanarGeometryPlanesCollection;
class hkcdVertexGeometry : public hkcdPlanarEntity {
public:
  typedef hkHandle<unsigned, 0, struct VPolygonIdDiscriminant> VPolygonId;
  struct VPolygon {
    unsigned m_materialId, m_userData;
  };
  struct Edge;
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
  };
  struct Vertex;
  struct Line;
  hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
  hkArray<Vertex> m_vertices;
  hkArray<Line> m_lines;
  hkArray<Edge> m_edges;
  VPolygonCollection m_polys;
};

namespace hkndPlanarSimplificationImpl {
struct PolyMtlPair {
  unsigned m_materialId;
  hkcdVertexGeometry::VPolygonId m_polygonId;
};
class Simplifier {
  hkcdPlanarGeometry &m_planarGeom;
  const hkcdVertexGeometry &m_vertexGeom;

public:
  void execute();
};
} // namespace hkndPlanarSimplificationImpl
using namespace hkndPlanarSimplificationImpl;
extern bool hkndPlanarSimplificationImpl_PolyMtlPair_less(const PolyMtlPair &, const PolyMtlPair &);
extern void hkAlgorithm_quickSortRecursive_hkndPlanarSimplificationImpl(PolyMtlPair *, int, int,
                          bool (*)(const PolyMtlPair &, const PolyMtlPair &));
extern void hkndPlanarSimplificationImpl_Simplifier_simplifyCoplanar(Simplifier *, const PolyMtlPair *, int, unsigned);
// src: PC_PDB_2019 0x141feec70
void Simplifier::execute() {
  typedef hkcdVertexGeometry::VPolygonId PolygonId;
  const hkcdVertexGeometry &geom = m_vertexGeom;
  const hkcdVertexGeometry::VPolygonCollection &polys = geom.m_polys;
  hkArray<PolyMtlPair> polyMtlPairs;
  for (PolygonId id = polys.getNextPolygonId(PolygonId(0)); id.isValid();
       id = polys.getNextPolygonId(id)) {
    const hkcdVertexGeometry::VPolygon &polygon = polys.accessPolygon(id);
    PolyMtlPair &pair = polyMtlPairs.expandOne();
    pair.m_materialId = polygon.m_materialId & 0x1fffffffu;
    pair.m_polygonId = id;
  }
  int count = polyMtlPairs.getSize();
  if (count > 1)
    hkAlgorithm_quickSortRecursive_hkndPlanarSimplificationImpl(polyMtlPairs.begin(), 0, count - 1, hkndPlanarSimplificationImpl_PolyMtlPair_less);
  PolyMtlPair &sentinel = polyMtlPairs.expandOne();
  sentinel.m_materialId = ~0u;
  sentinel.m_polygonId = PolygonId(0);
  int start = 0;
  unsigned material = ~0u;
  for (int i = 0; i <= count; ++i) {
    const PolyMtlPair &pair = polyMtlPairs[i];
    if (material != pair.m_materialId) {
      hkndPlanarSimplificationImpl_Simplifier_simplifyCoplanar(this, &polyMtlPairs[start], i - start, material);
      material = pair.m_materialId;
      start = i;
    }
  }
}
}   // namespace ns_hkndPlanarSimplificationImpl_Simplifier_execute

// @f4 0x141feef00  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier.cpp:612
namespace ns_hkndPlanarSimplificationImpl_Simplifier_buildSimplifyingSolidForBoundedGroup {
using hkcdPlanarGeometryPrimitives::PlaneId;

namespace hkcdPlanarGeometryPrimitives
{
template <int NumIdBits>
class Collection : public hkReferencedObject
{
public:
    void clear();

protected:
    enum { PAYLOAD_MASK = (1u << (NumIdBits + 1)) - 1 };
    hkArray<hkUint32> m_storage;
    hkUint32 m_usedFreeLists;
    int m_freeListSizes[NumIdBits - 2];
    hkUint32 m_freeLists[NumIdBits - 2][32];
};
}

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant {};
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    struct Polygon
    {
        hkUint32 m_material;
        hkUint32 m_positiveCell;
        hkUint32 m_negativeCell;
        hkUint32 m_supportPlane;

        PlaneId getSupportPlaneId() const { return PlaneId(m_supportPlane & PAYLOAD_MASK); }
    };

    const Polygon& getPolygon(PolygonId id) const
    {
        return *reinterpret_cast<const Polygon*>(&m_storage[static_cast<int>(id.value())]);
    }
};

typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    void appendGeometryPolygons(const hkcdPlanarGeometry& source, const hkArray<PolygonId>& sourceIds,
                                bool flipPolygons, hkArray<PolygonId>& appendedIds, int planeOffset);

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polygons;

private:
    class VertexStorage;
    hkRefPtr<VertexStorage> m_vertices;
};

class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    class VPolygonCollectionBase : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
    public:
        struct VPolygonIdDiscriminant;
        typedef hkHandle<hkUint32, 0, VPolygonIdDiscriminant> VPolygonId;

        PolygonId getSourcePolygonId(VPolygonId id) const
        {
            const hkUint32* polygon = &m_storage[static_cast<int>(id.value())];
            return PolygonId(polygon[1] & PAYLOAD_MASK);
        }
    };

    class VPolygonCollection : public VPolygonCollectionBase {};

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    struct Vertex;
    struct Line;
    struct Edge;
    hkArray<Vertex> m_vertices;
    hkArray<Line> m_lines;
    hkArray<Edge> m_edges;
    VPolygonCollection m_polygons;
};

typedef hkcdVertexGeometry::VPolygonCollectionBase::VPolygonId VPolygonId;


class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    void clear();
    void buildTree2D(hkcdPlanarGeometry& geometry, hkPseudoRandomGenerator& random,
                     hkArray<PlaneId>& splitPlanes, const hkArray<PolygonId>& polygons,
                     hkcdPlanarEntityDebugger* debugger);
    unsigned int collapseIdenticalLabels();

private:
    class NodeStorage;
    hkRefPtr<NodeStorage> m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    int m_rootNodeId;
};

class hkcdConvexCellsTree2D : public hkcdPlanarEntity
{
public:
    hkRefPtr<hkcdPlanarGeometry> m_cellGeometry;
    hkRefPtr<hkcdPlanarGeometry> m_sourceGeometry;
    PlaneId m_supportPlane;
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        T* const localMemory = m_localMemory;
        if (localMemory == this->begin()) {
            this->clear();
        }
        hkDeallocateStack(localMemory, m_initialCapacity);
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkAlgorithm
{
template <typename T>
class less
{
public:
    bool operator()(const T& lhs, const T& rhs) const { return lhs < rhs; }
};

template <typename T, typename Compare>
void quickSortRecursive(T* values, int first, int last, Compare compare);

template <typename T>
__forceinline void quickSort(T* values, int count)
{
    const less<T> compare = {};
    if (count > 1) {
        quickSortRecursive(values, 0, count - 1, compare);
    }
}

template <typename T>
__forceinline int removeDuplicatesFromSortedList(T* values, int count)
{
    if (count == 0) {
        return 0;
    }

    int last = 0;
    for (int i = 1; i < count; ++i) {
        if (values[last] != values[i]) {
            values[++last] = values[i];
        }
    }
    return last + 1;
}
}

namespace hkndPlanarSimplificationImpl
{
struct EdgePolyPair
{
    hkUint32 m_edgeId;
    VPolygonId m_polygonId;
};

struct PolyMtlPair
{
    VPolygonId m_polygonId;
    hkUint32 m_materialId;
};

class Simplifier
{
public:
    bool buildSimplifyingSolidForBoundedGroup(hkcdPlanarSolid& solid, const hkArray<VPolygonId>& group,
                                              hkLocalArray<PolygonId>& sourceIds, PlaneId& supportPlane,
                                              unsigned int materialId);

protected:
    void collectBoundaryEdges(const hkArray<VPolygonId>& group, hkArray<EdgePolyPair>& edges);
    void extractBoundaryPlanes(PlaneId supportPlane, const hkArray<EdgePolyPair>& edges, hkArray<PlaneId>& planes);

    hkcdPlanarGeometry* m_geometry;
    const hkcdVertexGeometry* m_vertexGeometry;
    hkArray<EdgePolyPair> m_boundaryEdges;
    hkArray<PolyMtlPair> m_polygonMaterials;
    hkArray<PlaneId> m_boundaryPlanes;
    hkcdPlanarGeometry m_scratchGeometry;
    hkcdPlanarSolid m_scratchSolid;
    hkcdConvexCellsTree2D m_cellsTree;
    hkPseudoRandomGenerator m_random;
};

// src: PC_PDB_2019 0x141feef00
bool Simplifier::buildSimplifyingSolidForBoundedGroup(hkcdPlanarSolid& solidOut, const hkArray<VPolygonId>& vPolyIds,
                                                      hkLocalArray<PolygonId>& pPolyIds, PlaneId& supportPlaneId,
                                                      unsigned int)
{
    const hkcdPlanarGeometry* geometry = m_geometry;
    const hkcdVertexGeometry* vertexGeometry = m_vertexGeometry;
    const int count = vPolyIds.getSize();
    const hkcdPlanarGeometryPolygonCollection& polygons = *geometry->m_polygons.val();

    hkArray<EdgePolyPair>& boundaryEdges = m_boundaryEdges;
    boundaryEdges.setSize(0);
    collectBoundaryEdges(vPolyIds, boundaryEdges);
    if (boundaryEdges.getSize() == 0) {
        return false;
    }

    hkLocalArray<PolygonId> tempPolyIds(count);
    tempPolyIds.reserve(count);
    tempPolyIds.setSizeUnchecked(count);
    for (int i = count - 1; i >= 0; --i) {
        const PolygonId id = vertexGeometry->m_polygons.getSourcePolygonId(vPolyIds[i]);
        const hkcdPlanarGeometryPolygonCollection::Polygon& polygon = polygons.getPolygon(id);
        pPolyIds[i] = id;
        supportPlaneId = polygon.getSupportPlaneId();
    }

    hkArray<PlaneId>& boundaryPlanes = m_boundaryPlanes;
    boundaryPlanes.setSize(0);
    extractBoundaryPlanes(supportPlaneId, boundaryEdges, boundaryPlanes);
    const int numPlanes = boundaryPlanes.getSize();
    hkAlgorithm::quickSort(boundaryPlanes.begin(), numPlanes);
    const int uniquePlanes = hkAlgorithm::removeDuplicatesFromSortedList(boundaryPlanes.begin(), numPlanes);
    boundaryPlanes.setSize(uniquePlanes);

    m_scratchGeometry.m_polygons->clear();
    solidOut.clear();
    m_cellsTree.m_cellGeometry->m_polygons->clear();
    m_scratchGeometry.appendGeometryPolygons(*m_geometry, pPolyIds, false, tempPolyIds, 0);
    solidOut.buildTree2D(m_scratchGeometry, m_random, boundaryPlanes, tempPolyIds, m_scratchGeometry.m_debugger.val());
    solidOut.collapseIdenticalLabels();
    return true;
}
}
}   // namespace ns_hkndPlanarSimplificationImpl_Simplifier_buildSimplifyingSolidForBoundedGroup

// @f4 0x141fef280  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier.cpp:224
namespace ns_hkndPlanarSimplificationImpl_Simplifier_simplifyCoplanar {
class hkcdPlanarGeometry
{
public:
	enum
	{
		INVALID_MATERIAL_ID = 0x0fffffff
	};
};

// src: Havok 2013.2.0 SDK, hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
public:
	__forceinline T& operator[](int i) { return m_data[i]; }
	__forceinline const T& operator[](int i) const { return m_data[i]; }
	__forceinline hkFixedArray(T* t, int n) : m_data(t) { (void)n; }
protected:
	__forceinline hkFixedArray() {}
	hkPadSpu<T*> m_data;
	hkPadSpu<int> m_size;
};

// src: Havok 2013.2.0 SDK, hkLocalBuffer.h
template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
	__forceinline hkLocalBuffer(int capacity, const char* what = 0)
	{
		(void)what;
		this->m_data = hkAllocateStack<T>(capacity);
		this->m_size = capacity;
	}
	__forceinline ~hkLocalBuffer()
	{
		hkDeallocateStack(this->m_data.val(), this->m_size.val());
	}
	__forceinline int getSize() const { return this->m_size.val(); }
};

class hkUnionFind
{
public:
	hkUnionFind(hkFixedArray<int>& parents, int numElements);
	~hkUnionFind() {}
	__forceinline void beginAddEdges() { m_isCollapsed = 0; }
	void addEdge(int i1, int i2);
	__forceinline void endAddEdges() {}
	hkResult assignGroups(hkArray<int, hkContainerHeapAllocator>& elementsPerGroup);
	hkResult sortByGroupId(const hkArray<int, hkContainerHeapAllocator>& elementsPerGroup, hkArray<int, hkContainerHeapAllocator>& orderedGroups) const;
	hkFixedArray<int>& m_parents;
	int m_numNodes;
	unsigned int m_isCollapsed;
	int m_numRoots;
	hkDebugOnlyMember<unsigned int> m_isAddingEdges;
};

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

	struct PolyMtlPair
	{
		unsigned int m_materialId;
		hkcdVertexGeometry::VPolygonId m_vPolyId;
	};

	class Simplifier
	{
	protected:
		void simplifyBoundedGroup(const hkArray<hkcdVertexGeometry::VPolygonId, hkContainerHeapAllocator>& vPolyIds, unsigned int materialId);
	public:
		void simplifyCoplanar(const PolyMtlPair* polyMtlPairs, int numPairs, unsigned int materialId);
		hkcdPlanarGeometry& m_planarGeom;
		const hkcdVertexGeometry& m_vertexGeom;
		hkArray<EdgePolyPair, hkContainerHeapAllocator> m_edgePolyPairs;
		hkArray<hkcdVertexGeometry::VPolygonId, hkContainerHeapAllocator> m_polyGroupIds;
		hkArray<hkcdPlanarGeometryPrimitives::PlaneId, hkContainerHeapAllocator> m_boundaryPlanes;
	};
}

bool __cdecl hkndPlanarSimplificationImpl_EdgePolyPair_polyLess(const hkndPlanarSimplificationImpl::EdgePolyPair& pairA, const hkndPlanarSimplificationImpl::EdgePolyPair& pairB); // hkndPlanarSimplificationImpl::EdgePolyPair::polyLess
bool __cdecl hkndPlanarSimplificationImpl_EdgePolyPair_edgeLess(const hkndPlanarSimplificationImpl::EdgePolyPair& pairA, const hkndPlanarSimplificationImpl::EdgePolyPair& pairB); // hkndPlanarSimplificationImpl::EdgePolyPair::edgeLess

using namespace hkndPlanarSimplificationImpl;

// src: Havok 2013.2.0 SDK, hkcdPlanarGeometrySimplifier.cpp
void Simplifier::simplifyCoplanar(const PolyMtlPair* polyMtlPairs, int numPairs, unsigned int materialId)
{
	if ( (numPairs < 2) || (materialId >= hkcdPlanarGeometry::INVALID_MATERIAL_ID) )
	{
		return;
	}

	const hkcdVertexGeometry::VPolygonCollection& vPolys = m_vertexGeom.getPolygons();

	hkArray<EdgePolyPair, hkContainerHeapAllocator>& edgePairs = m_edgePolyPairs;
	edgePairs.setSize(0);

	for (int k = numPairs - 1; k >= 0; k--)
	{
		const PolyMtlPair& pmPair = polyMtlPairs[k];
		const hkcdVertexGeometry::VPolygonId vPolyId = pmPair.m_vPolyId;
		const hkcdVertexGeometry::VPolygon& vPoly = vPolys.getPolygon(vPolyId);
		const int numBounds = vPolys.getNumBoundaryEdges(vPolyId);

		for (int bi = numBounds - 1; bi >= 0; bi--)
		{
			const hkcdVertexGeometry::EdgeId edgeId = vPoly.getBoundaryEdgeId(bi);
			EdgePolyPair& epPair = edgePairs.expandOne();

			epPair.m_edgeId = hkcdVertexGeometry::EdgeId(edgeId.value() & (~0x10000000));
			epPair.m_vPolyIdx = vPolyId.value();
		}
	}

	const int numEdgePairs = edgePairs.getSize();
	hkAlgorithm::quickSort(edgePairs.begin(), numEdgePairs, hkndPlanarSimplificationImpl_EdgePolyPair_polyLess);

	{
		int ia = 0, ib = 0;
		while ( (ia < numPairs) && (ib < numEdgePairs) )
		{
			const PolyMtlPair& pmPair = polyMtlPairs[ia];
			EdgePolyPair& epPair = edgePairs[ib];

			if ( pmPair.m_vPolyId.value() < epPair.m_vPolyIdx ) { ia++; }
			else if ( pmPair.m_vPolyId.value() == epPair.m_vPolyIdx ) { epPair.m_vPolyIdx = ia; ib++; }
		}
	}

	hkAlgorithm::quickSort(edgePairs.begin(), numEdgePairs, hkndPlanarSimplificationImpl_EdgePolyPair_edgeLess);

	{
		EdgePolyPair& endTerminator = edgePairs.expandOne();
		endTerminator.m_edgeId = hkcdVertexGeometry::EdgeId::invalid();
		endTerminator.m_vPolyIdx = (hkUint32)-1;
	}

	hkLocalBuffer<int> unionFindBuffer(numPairs);
	hkUnionFind unionFind(unionFindBuffer, numPairs);
	{
		hkcdVertexGeometry::EdgeId prevEdgeId = hkcdVertexGeometry::EdgeId::invalid();
		int prevGroupStartIdx = 0;

		unionFind.beginAddEdges();
		for (int k = 0; k <= numEdgePairs; k++)
		{
			const EdgePolyPair& crtPair = edgePairs[k];
			if ( prevEdgeId != crtPair.m_edgeId )
			{
				switch ( k - prevGroupStartIdx )
				{
				case 0:
				case 1:
					break;
				case 2:
					{
						const EdgePolyPair& ep0 = edgePairs[prevGroupStartIdx];
						const EdgePolyPair& ep1 = edgePairs[prevGroupStartIdx + 1];
						unionFind.addEdge(ep0.m_vPolyIdx, ep1.m_vPolyIdx);
					}
					break;
				default:
					return;
				}

				prevGroupStartIdx = k;
				prevEdgeId = crtPair.m_edgeId;
			}
		}

		unionFind.endAddEdges();
	}

	hkArray<int, hkContainerHeapAllocator> numElementsPerGroup;
	unionFind.assignGroups(numElementsPerGroup);
	const int numGroups = numElementsPerGroup.getSize();
	hkArray<int, hkContainerHeapAllocator> partitionedPolyIndices;
	unionFind.sortByGroupId(numElementsPerGroup, partitionedPolyIndices);

	for (int groupIdx = 0, polyIdx = 0; groupIdx < numGroups; groupIdx++)
	{
		const int groupLen = numElementsPerGroup[groupIdx];
		const int polyEnd = polyIdx + groupLen;
		m_polyGroupIds.reserve(groupLen);
		m_polyGroupIds.setSize(0);

		for (; polyIdx < polyEnd; polyIdx++)
		{
			const int ppIdx = partitionedPolyIndices[polyIdx];
			const PolyMtlPair& pmPair = polyMtlPairs[ppIdx];
			m_polyGroupIds.pushBack(pmPair.m_vPolyId);
		}

		simplifyBoundedGroup(m_polyGroupIds, materialId);
	}
}
}   // namespace ns_hkndPlanarSimplificationImpl_Simplifier_simplifyCoplanar

// @f4 0x141fef7f0  Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier.cpp:688
namespace ns_hkndPlanarSimplificationImpl_Simplifier_simplifyBoundedGroup {
using hkcdPlanarGeometryPrimitives::PlaneId;

class hkcdVertexGeometry
{
public:
    class VPolygonCollectionBase
    {
    public:
        struct VPolygonIdDiscriminant;
        typedef hkHandle<hkUint32, 0, VPolygonIdDiscriminant> VPolygonId;
    };
};

class hkcdPlanarGeometryPolygonCollection : public hkReferencedObject
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    struct Polygon
    {
        void setMaterialId(int materialId)
        {
            m_materialAndFlags &= ~MATERIAL_MASK;
            m_materialAndFlags |= materialId & MATERIAL_MASK;
        }

    private:
        enum { MATERIAL_MASK = (1 << 29) - 1 };
        hkUint32 m_materialAndFlags;
    };

    Polygon& accessPolygon(PolygonId id)
    {
        return reinterpret_cast<Polygon&>(m_storage[id.value()]);
    }

private:
    hkArray<hkUint32> m_storage;
};

typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
typedef hkcdVertexGeometry::VPolygonCollectionBase::VPolygonId VPolygonId;

// A local array borrows its first buffer from the thread's stack allocator.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_initialData = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        T* const initialData = m_initialData;
        if (initialData == this->begin()) {
            this->clear();
        }
        hkDeallocateStack(initialData, m_initialCapacity);
    }

private:
    T* m_initialData;
    int m_initialCapacity;
};

class hkcdPlanarGeometryPlanesCollection;


class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    virtual ~hkcdPlanarGeometry();

    void removePolygons(const hkArray<PolygonId>& polygonIds);
    void appendGeometryPolygons(const hkcdPlanarGeometry& source, const hkArray<PolygonId>& sourceIds,
                                bool flip, hkArray<PolygonId>& appendedIds, int materialOffset);

    hkcdPlanarGeometryPolygonCollection& accessPolygons() { return *m_polygons; }

private:
    struct VertexStorage;
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polygons;
    hkRefPtr<VertexStorage> m_vertices;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    struct NodeIdDiscriminant;
    typedef hkHandle<hkUint32, 0xffffffff, NodeIdDiscriminant> NodeId;

    enum NodeType { NODE_TYPE_SOLID = 1 };

    struct Node
    {
        NodeId m_parent;
        NodeId m_left;
        NodeId m_right;
        hkUint32 m_userData;
        PlaneId m_plane;
        PolygonId m_polygon;
        hkUint32 m_type;
    };

    struct NodeStorage : public hkReferencedObject
    {
        hkArray<Node> m_nodes;
    };

    virtual ~hkcdPlanarSolid();
    int computeNumNodesWithLabel(hkUint32 label) const;

    const NodeStorage* getNodeStorage() const { return m_nodes.val(); }

private:
    hkRefPtr<NodeStorage> m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    NodeId m_root;
};

template <typename Cell, typename CellId, typename Geometry>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
public:
    virtual ~hkcdConvexCellsTree();

    Geometry* accessGeometry() { return m_cellGeometry.val(); }

protected:
    hkRefPtr<Geometry> m_cellGeometry;
    hkRefPtr<Geometry> m_boundaryGeometry;
};

class hkcdConvexCellsTree2D
    : public hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon, PolygonId, hkcdPlanarGeometry>
{
public:
    void setSupportPlaneId(PlaneId planeId) { m_supportPlaneId = planeId; }
    void buildFromSolid(hkcdPlanarSolid* solid);

private:
    PlaneId m_supportPlaneId;
};

namespace hkndPlanarSimplificationImpl
{
struct EdgePolyPair;

class Simplifier
{
public:
    bool buildSimplifyingSolidForBoundedGroup(hkcdPlanarSolid& solid, const hkArray<VPolygonId>& group,
                                              hkLocalArray<PolygonId>& originalIds, PlaneId& supportPlaneId,
                                              hkUint32 materialId);

protected:
    void simplifyBoundedGroup(const hkArray<VPolygonId>& group, hkUint32 materialId);

private:
    hkcdPlanarGeometry* m_geometry;
    const hkcdVertexGeometry* m_vertexGeometry;
    hkArray<EdgePolyPair> m_boundaryEdges;
    hkArray<PolygonId> m_workingPolygons;
    hkArray<PlaneId> m_boundaryPlanes;
    hkcdPlanarGeometry m_workingGeometry;
    hkcdPlanarSolid m_solid;
    hkcdConvexCellsTree2D m_cellTree;
};

// src: PC_PDB_2019 0x141fef7f0
void Simplifier::simplifyBoundedGroup(const hkArray<VPolygonId>& vPolyIds, hkUint32 materialId)
{
    const int numPolygons = vPolyIds.getSize();
    if (numPolygons < 2) {
        return;
    }

    hkLocalArray<PolygonId> pPolyIds(numPolygons);
    pPolyIds.setSize(numPolygons);
    PlaneId planeId;
    int numSolidNodes;
    {
        PlaneId supportPlaneId(PlaneId::InvalidValue);
        if (!buildSimplifyingSolidForBoundedGroup(m_solid, vPolyIds, pPolyIds, supportPlaneId, materialId)) {
            return;
        }
        numSolidNodes = m_solid.computeNumNodesWithLabel(hkcdPlanarSolid::NODE_TYPE_SOLID);
        planeId = supportPlaneId;
    }
    if (numPolygons <= numSolidNodes) {
        return;
    }

    hkLocalArray<PolygonId> tempPolyIds(numPolygons);
    tempPolyIds.setSize(numPolygons);
    m_cellTree.setSupportPlaneId(planeId);
    m_cellTree.buildFromSolid(&m_solid);

    const hkcdPlanarSolid::NodeStorage* nodeStorage = m_solid.getNodeStorage();
    hkcdPlanarGeometry* simplifiedGeometry = m_cellTree.accessGeometry();
    tempPolyIds.setSize(numSolidNodes);

    int nextPolygon = 0;
    for (int i = nodeStorage->m_nodes.getSize() - 1; i >= 0; --i) {
        const hkcdPlanarSolid::Node& node = nodeStorage->m_nodes[i];
        if (node.m_type == hkcdPlanarSolid::NODE_TYPE_SOLID) {
            const PolygonId id = node.m_polygon;
            simplifiedGeometry->accessPolygons().accessPolygon(id).setMaterialId(materialId);
            tempPolyIds[nextPolygon++] = id;
        }
    }

    m_geometry->removePolygons(pPolyIds);
    m_geometry->appendGeometryPolygons(*simplifiedGeometry, tempPolyIds, false, pPolyIds, 0);
}
}
}   // namespace ns_hkndPlanarSimplificationImpl_Simplifier_simplifyBoundedGroup

// @f4 0x141ff06b0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_dtor_hkcdPlanarGeometryPolygonCollection {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141ff06b0
extern unsigned int hkMemoryRouter_s_memoryRouter;


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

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
	char m_pad[4];
};


template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	T* m_pLocal;
	int m_iLocalSize;

	~hkLocalArray()
	{
		if (m_pLocal == this->m_data)
			this->m_size = 0;

		hkLifoAllocator::free(m_pLocal, m_iLocalSize * (int)sizeof(T));
	}
};

template class hkLocalArray<Elem>;
}   // namespace ns_hkLocalArray_dtor_hkcdPlanarGeometryPolygonCollection
