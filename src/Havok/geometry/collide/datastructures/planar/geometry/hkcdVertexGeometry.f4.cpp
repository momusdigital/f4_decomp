// Functions of Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

// @f4 0x141fdd9d0  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:24
namespace ns_hkcdVertexGeometry_ctor {
// src: PC_PDB_2019 0x141fdd9d0




// The plane collection a vertex geometry is built from.
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    virtual ~hkcdPlanarGeometryPlanesCollection();
};


// Havok's planar entity base: a reference to its debugger.
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntity(hkcdPlanarEntityDebugger* debugger)
        : m_debugger(debugger)
    {
    }

    virtual ~hkcdPlanarEntity();

    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;   // 0x10
};


// The polygon collection's base; its constructor is out of line.
class _hkcdVertexGeometry_VPolygonCollectionBase_ctor
{
public:
    _hkcdVertexGeometry_VPolygonCollectionBase_ctor();
    virtual ~_hkcdVertexGeometry_VPolygonCollectionBase_ctor();
};

// The vertex geometry: vertices, lines and edges plus the polygon collection.
class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    class VPolygonCollection : public _hkcdVertexGeometry_VPolygonCollectionBase_ctor
    {
    public:
        virtual ~VPolygonCollection();
    };

    struct Vertex
    {
        float m_coordinates[4];
    };

    struct Line
    {
        unsigned short m_start;
        unsigned short m_end;
    };

    struct Edge
    {
        unsigned short m_vertices[2];
        unsigned short m_faces[2];
    };

    hkcdVertexGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection,
                       hkcdPlanarEntityDebugger* debugger);

    virtual ~hkcdVertexGeometry();

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;        // 0x18
    hkArray<Vertex> m_vertices;                                   // 0x20
    hkArray<Line> m_lines;                                        // 0x30
    hkArray<Edge> m_edges;                                        // 0x40
    VPolygonCollection m_polys;                                   // 0x50
};

hkcdVertexGeometry::hkcdVertexGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection,
                                       hkcdPlanarEntityDebugger* debugger)
    : hkcdPlanarEntity(debugger)
    , m_planes(planesCollection)
    , m_vertices()
    , m_lines()
    , m_edges()
    , m_polys()
{
}
}   // namespace ns_hkcdVertexGeometry_ctor

// @f4 0x141fddac0  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:30
namespace ns_hkcdVertexGeometry_dtor {
// src: PC_PDB_2019 0x141fddac0


extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};




template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct Elem32 {
    uint8_t b[32];
};

struct Elem16 {
    uint8_t b[16];
};

class hkcdVertexGeometry : public hkReferencedObject {
public:
    virtual ~hkcdVertexGeometry();
    hkRefPtr<hkReferencedObject> m_unk10; // +0x10
    hkRefPtr<hkReferencedObject> m_unk18; // +0x18
    hkPodArray<Elem32> m_unk20;           // +0x20
    hkPodArray<Elem16> m_unk30;           // +0x30
    hkPodArray<Elem16> m_unk40;           // +0x40
    hkBaseObject m_sub50;                 // +0x50
    uint64_t unk58;                       // +0x58
    hkPodArray<uint32_t> m_unk60;         // +0x60
};

hkcdVertexGeometry::~hkcdVertexGeometry() {
}
}   // namespace ns_hkcdVertexGeometry_dtor

// @f4 0x141fde220  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:462
namespace ns_hkcdVertexGeometry_weldIdenticalVertices {
class hkcdPlanarGeometryPlanesCollection;
class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    struct Vertex
    {
        hkIntVector uiUnknown00; // meaning unknown
        hkIntVector uiUnknown10; // meaning unknown
    };
    void weldIdenticalVertices();
    void remapVertices(const hkArray<int>& remapTable);
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkArray<Vertex> m_vertices;
};
namespace hkAlgorithm
{
    template<class T, class Comparator>
    void quickSortRecursive(T*, int, int, Comparator);
}
extern unsigned hkcdVertexGeometryImpl_vertexLess(const hkcdVertexGeometry::Vertex&, const hkcdVertexGeometry::Vertex&);
extern const __m128 hkVector4fComparison_maskToComparison_28_hkcdVertexGeometry;

// src: PC_PDB_2019 0x141fde220
void hkcdVertexGeometry::weldIdenticalVertices()
{
    const int count = m_vertices.getSize();
    if (count > 1)
        hkAlgorithm::quickSortRecursive(m_vertices.begin(), 0, count - 1, hkcdVertexGeometryImpl_vertexLess);

    hkArray<int> remapTable;
    remapTable.setSize(count);
    if (count)
    {
        int last = 0;
        remapTable[m_vertices[0].uiUnknown00.getComponent<3>()] = 0;
        const __m128 mask = hkVector4fComparison_maskToComparison_28_hkcdVertexGeometry;
        for (int i = 1; i < count; ++i)
        {
            const hkVector4fComparison equal = m_vertices[last].uiUnknown00.compareEqualS32(m_vertices[i].uiUnknown00);
            if (_mm_movemask_ps(_mm_andnot_ps(equal.m_mask, mask)))
                m_vertices[++last] = m_vertices[i];
            remapTable[m_vertices[i].uiUnknown00.getComponent<3>()] = last;
        }
        m_vertices.setSize(last + 1);
    }
    remapVertices(remapTable);
    for (int i = m_vertices.getSize() - 1; i >= 0; --i)
        m_vertices[i].uiUnknown00.setComponent<3>(i);
}
}   // namespace ns_hkcdVertexGeometry_weldIdenticalVertices

// @f4 0x141fe0fb0  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:916
namespace ns_hkcdVertexGeometry_weldIdenticalEdges {
extern const hkVector4fComparison hkVector4fComparison_maskToComparison_28_hkcdVertexGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdVertexGeometry : public hkcdPlanarEntity {
public:
    struct Vertex;
    struct Line;
    struct Edge {
        hkIntVector m_data;
        int getId() const { return m_data.getComponent<3>(); }
        bool hasSameConnectivity(const Edge& other,const hkVector4fComparison& xyzMask) const {
            hkVector4fComparison different;
            different.setAndNot(xyzMask,m_data.compareEqualS32(other.m_data));
            return !different.anyIsSet();
        }
    };
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkArray<Vertex, hkContainerHeapAllocator> m_vertices;
    hkArray<Line, hkContainerHeapAllocator> m_lines;
    hkArray<Edge, hkContainerHeapAllocator> m_edges;
    void weldIdenticalEdges();
    void remapEdges(const hkArray<int, hkContainerHeapAllocator>& remapTable);
};
extern unsigned int hkcdVertexGeometryImpl_edgeLess(const hkcdVertexGeometry::Edge&,const hkcdVertexGeometry::Edge&);
namespace hkAlgorithm {
    template<class T, class Predicate> void quickSortRecursive(T* data,int first,int last,Predicate predicate);
}
// src: PC_PDB_2019 0x141fe0fb0
void hkcdVertexGeometry::weldIdenticalEdges() {
    const int numEdges=m_edges.getSize();
    if (numEdges>1)
        hkAlgorithm::quickSortRecursive(m_edges.begin(),0,numEdges-1,hkcdVertexGeometryImpl_edgeLess);
    hkArray<int, hkContainerHeapAllocator> remapTable;
    remapTable.setSize(numEdges);
    if (numEdges) {
        int lastUnique=0;
        remapTable[m_edges[0].getId()]=0;
        const hkVector4fComparison xyzMask=hkVector4fComparison_maskToComparison_28_hkcdVertexGeometry;
        for (int edgeIndex=1;edgeIndex<numEdges;++edgeIndex) {
            if (!m_edges[lastUnique].hasSameConnectivity(m_edges[edgeIndex],xyzMask))
                m_edges[++lastUnique]=m_edges[edgeIndex];
            remapTable[m_edges[edgeIndex].getId()]=lastUnique;
        }
        m_edges.setSize(lastUnique+1);
    }
    remapEdges(remapTable);
    for (int edgeIndex=m_edges.getSize()-1;edgeIndex>=0;--edgeIndex)
        m_edges[edgeIndex].m_data.setComponent<3>(edgeIndex);
}

}   // namespace ns_hkcdVertexGeometry_weldIdenticalEdges

// @f4 0x141fe19f0  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:419
namespace ns_hkcdVertexGeometry_remapVertices {
struct hkBitFieldStorage {
    hkArray<unsigned> m_words;
    int m_numBits;
    explicit __forceinline hkBitFieldStorage(int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits) {
        m_words.setSize((numBits + 31) >> 5);
    }
};
class hkBitField : public hkBitFieldStorage {
public:
    explicit __forceinline hkBitField(int numBits) : hkBitFieldStorage(numBits) {
        hkString::memSet4(m_words.begin(), 0, m_words.getSize());
    }
    void set(int i) { m_words[i >> 5] |= 1u << (i & 31); }
    int get(int i) const { return (m_words[i >> 5] >> (i & 31)) & 1; }
};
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
        void setBoundaryEdgeId(int i, EdgeId edge) {
            unsigned& entry = (&m_userData)[1 + i];
            entry = (entry & 0xe0000000u) | (edge.valueUnchecked() & EDGE_ID_MASK);
        }
    };
    struct Edge {
        hkIntVector m_data;
        void set(int start, int end, int line, int id) {
            hkIntVector value;
            value.set(start, end, line, id);
            m_data.setSortS32<2, HK_SORT_ASCENDING>(value);
        }
    };
    struct VPolygonCollection : public hkReferencedObject {
        hkArray<unsigned> m_storage;

        struct Block {
            unsigned previousBlock, nextBlock, size;
            bool isFree() const { return previousBlock >> 31; }
        };
        const Block* blockAt(unsigned address) const {
            return reinterpret_cast<const Block*>(&m_storage[int(address)]);
        }
        VPolygon& accessPolygon(VPolygonId polygon) {
            return *reinterpret_cast<VPolygon*>(&m_storage[polygon.value()]);
        }
        VPolygonId getNextPolygonId(VPolygonId polygon) const { return VPolygonId(next(polygon.valueUnchecked())); }
        unsigned next(unsigned address) const {
            const unsigned limit = m_storage.getSize() - 4;
            do {
                const Block* block = blockAt(address);
                if (!block->isFree()) {
                    while (!(m_storage[address++] & 0x40000000u)) {}
                } else {
                    address += block->size;
                }
            } while (address < limit && blockAt(address)->isFree());
            return address < limit ? address : 0;
        }
        int numBoundaryEdges(VPolygonId id) const {
            const unsigned* edges = &m_storage[id.value() + 1];
            int count = 0;
            while (!(edges[count++] & 0x20000000u)) {}
            return count - 1;
        }
    };
    struct Vertex;
    struct Line;
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
    hkArray<Vertex> m_vertices;
    hkArray<Line> m_lines;
    hkArray<Edge> m_edges;
    VPolygonCollection m_polys;
    void remapVertices(const hkArray<int>& remapTable);
};

// src: PC_PDB_2019 0x141fe19f0
void hkcdVertexGeometry::remapVertices(const hkArray<int>& remapTable)
{
    const int numEdges = m_edges.getSize();
    hkBitField flippedEdges(numEdges);
    for (int i = numEdges - 1; i >= 0; --i) {
        Edge& edge = m_edges[i];
        int start = remapTable[edge.m_data.getComponent<0>()];
        int end = remapTable[edge.m_data.getComponent<1>()];
        edge.set(start, end, edge.m_data.getComponent<2>(), i);
        if (edge.m_data.getComponent<0>() != start) flippedEdges.set(i);
    }
    for (VPolygonId id = m_polys.getNextPolygonId(VPolygonId(0)); id.isValid(); id = m_polys.getNextPolygonId(id)) {
        VPolygon& poly = m_polys.accessPolygon(id);
        for (int i = m_polys.numBoundaryEdges(id) - 1; i >= 0; --i) {
            EdgeId edgeId = poly.getBoundaryEdgeId(i);
            unsigned edge = edgeId.value();
            int index = edgeId.valueUnchecked() & ~FLIPPED_EDGE_FLAG;
            if (flippedEdges.get(index)) {
                unsigned flipped = index | (~edge & FLIPPED_EDGE_FLAG);
                poly.setBoundaryEdgeId(i, EdgeId(flipped));
            }
        }
    }
}
}   // namespace ns_hkcdVertexGeometry_remapVertices

// @f4 0x141fe3f10  Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry.cpp:329
namespace ns_hkcdVertexGeometryImpl_sortColinearVertices {
// src: Havok 2014.1.0 SDK, hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
public:
	__forceinline T& operator[] (int i) { return m_data[i]; }
	__forceinline const T& operator[] (int i) const { return m_data[i]; }
	__forceinline T* begin() { return m_data; }
	__forceinline const T* begin() const { return m_data; }
protected:
	hkPadSpu<T*> m_data;
	hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
	__forceinline hkLocalBuffer(int n)
	{
		this->m_data = hkAllocateStack<T>(n);
		this->m_size = n;
	}
	__forceinline ~hkLocalBuffer()
	{
		hkDeallocateStack<T>(this->m_data.val(), this->m_size);
	}
};

// src: Havok 2014.1.0 SDK, hkSort.h
namespace hkAlgorithm
{
	template <typename T, typename L>
	void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

	template <typename T, typename L>
	__forceinline void quickSort(T* pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
		}
	}
}

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	// src: Havok 2014.1.0 SDK, hkcdPlanarGeometryPlanesCollection.inl
	__forceinline void getPlane(PlaneId planeId, Plane& planeOut) const
	{
		const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
		const Plane& p = m_planes[idx];
		if (planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)
		{
			planeOut.setOpposite(p);
		}
		else
		{
			planeOut = p;
		}
	}

	hkVector4 m_offsetAndScale;
	hkArray<Plane, hkContainerHeapAllocator> m_planes;
};

class hkcdPlanarEntity : public hkReferencedObject
{
public:
	hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
	struct LineIdDiscriminant {};
	typedef hkHandle<hkUint32, 0xFFFFFFFFU, LineIdDiscriminant> LineId;

	struct Vertex
	{
		__forceinline const hkIntVector& getPlanes() const { return m_planes; }
		hkIntVector m_planes;
		hkIntVector m_pos;
	};

	struct Line
	{
		__forceinline const hkIntVector& getPlanes() const { return m_data; }
		hkIntVector m_data;
	};

	struct Edge
	{
		hkIntVector m_data;
	};

	__forceinline const hkcdPlanarGeometryPlanesCollection* getPlanesCollection() const { return m_planes; }
	__forceinline const hkArray<Vertex, hkContainerHeapAllocator>& getVertices() const { return m_vertices; }
	__forceinline const Line& getLine(LineId lineId) const { return m_lines[lineId.value()]; }

	hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
	hkArray<Vertex, hkContainerHeapAllocator> m_vertices;
	hkArray<Line, hkContainerHeapAllocator> m_lines;
	hkArray<Edge, hkContainerHeapAllocator> m_edges;
};

namespace hkcdVertexGeometryImpl
{
	typedef hkcdPlanarGeometryPrimitives::Plane Plane;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
	typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
	typedef hkcdVertexGeometry::Vertex Vertex;
	typedef hkcdVertexGeometry::Line Line;
	typedef hkcdVertexGeometry::LineId LineId;

	struct VertexLinePair
	{
		int m_vtxId;
		LineId m_lineId;
	};

	struct VertexPlanePair
	{
		PlaneId m_planeId;
		int m_vertexIdx;
	};

	struct VertexPlanePairLess
	{
		VertexPlanePairLess(const Plane& edgePlane0, const Plane& edgePlane1, const PlanesCollection* geomPlanes)
			: m_edgePlane0(edgePlane0), m_edgePlane1(edgePlane1), m_geomPlanes(geomPlanes)
		{
		}
		VertexPlanePairLess(const VertexPlanePairLess& other)
			: m_edgePlane0(other.m_edgePlane0), m_edgePlane1(other.m_edgePlane1), m_geomPlanes(other.m_geomPlanes)
		{
		}
		__forceinline hkBool32 operator()(const VertexPlanePair& pairA, const VertexPlanePair& pairB) const
		{
			Plane planeA; m_geomPlanes->getPlane(pairA.m_planeId, planeA);
			Plane planeB; m_geomPlanes->getPlane(pairB.m_planeId, planeB);
			return (hkcdPlanarGeometryPredicates::orientation(m_edgePlane0, m_edgePlane1, planeA, planeB) & hkcdPlanarGeometryPredicates::ORIENTATION_MASK) == hkcdPlanarGeometryPredicates::BEHIND;
		}

		const Plane& m_edgePlane0;
		const Plane& m_edgePlane1;
		const PlanesCollection* m_geomPlanes;
	};

}

// src: PDB 1.10.155 0x141fe3f10
void hkcdVertexGeometryImpl_sortColinearVertices(const hkcdVertexGeometry* geomIn, hkcdVertexGeometryImpl::VertexLinePair* colinearVerts, int numColinearVerts)
{
	using namespace hkcdVertexGeometryImpl;
		if (numColinearVerts == 2)
		{
			return;
		}

		hkLocalBuffer<VertexPlanePair> vtxPlanePairs(numColinearVerts);
		const PlanesCollection* geomPlanes = geomIn->getPlanesCollection();
		const hkArray<Vertex>& verticesIn = geomIn->getVertices();

		const LineId lineId = colinearVerts[0].m_lineId;
		const hkIntVector& edge = geomIn->getLine(lineId).getPlanes();
		Plane edgePlane0; geomPlanes->getPlane(PlaneId(edge.getComponent<0>()), edgePlane0);
		Plane edgePlane1; geomPlanes->getPlane(PlaneId(edge.getComponent<1>()), edgePlane1);

		hkInt64Vector4 iNrm0; edgePlane0.getExactNormal(iNrm0);
		hkInt64Vector4 iNrm1; edgePlane1.getExactNormal(iNrm1);
		hkInt128Vector4 vEdgeDir; vEdgeDir.setCross(iNrm0, iNrm1);

		for (int k = 0; k < numColinearVerts; k++)
		{
			const int vtxIdx = colinearVerts[k].m_vtxId;
			const hkIntVector planeIds = verticesIn[vtxIdx].getPlanes();
			PlaneId vtxPlaneId;

			hkSimdInt<256> dir;
			{
				hkInt64Vector4 iVtxPlaneNrm;
				Plane vtxPlane;

				vtxPlaneId = PlaneId(planeIds.getComponent<0>());
				geomPlanes->getPlane(vtxPlaneId, vtxPlane);
				vtxPlane.getExactNormal(iVtxPlaneNrm);
				dir = vEdgeDir.dot<3>(iVtxPlaneNrm);

				if (dir.equalZero().anyIsSet())
				{
					vtxPlaneId = PlaneId(planeIds.getComponent<1>());
					geomPlanes->getPlane(vtxPlaneId, vtxPlane);
					vtxPlane.getExactNormal(iVtxPlaneNrm);
					dir = vEdgeDir.dot<3>(iVtxPlaneNrm);

					if (dir.equalZero().anyIsSet())
					{
						vtxPlaneId = PlaneId(planeIds.getComponent<2>());
						geomPlanes->getPlane(vtxPlaneId, vtxPlane);
						vtxPlane.getExactNormal(iVtxPlaneNrm);
						dir = vEdgeDir.dot<3>(iVtxPlaneNrm);
					}
				}
			}

			vtxPlanePairs[k].m_vertexIdx = vtxIdx;
			PlaneId outPlaneId; // Q14: the selected plane id, kept for the bytes (the PDB lists no such local); 3813 B with it (exact), 3813 B as a direct conditional store but the first candidate-plane expansion allocates different registers (about 300 instructions differ)
			if (dir.lessZero().anyIsSet())
			{
				outPlaneId = hkcdPlanarGeometryPrimitives::getOppositePlaneId(vtxPlaneId);
			}
			else
			{
				outPlaneId = vtxPlaneId;
			}
			vtxPlanePairs[k].m_planeId = outPlaneId;
		}

		{
			VertexPlanePairLess f(edgePlane0, edgePlane1, geomPlanes);
			hkAlgorithm::quickSort(vtxPlanePairs.begin(), numColinearVerts, f);
		}

		for (int k = 0; k < numColinearVerts; k++)
		{
			colinearVerts[k].m_vtxId = (int)vtxPlanePairs[k].m_vertexIdx;
		}
	}
}   // namespace ns_hkcdVertexGeometryImpl_sortColinearVertices
