// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "types/hkgpConvexHull.h"
#include "types/hkGeometryProcessing.h"

// @f4 0x14194ba40  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1273
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkgpMesh_appendFromGeometry_hkMatrix4f {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK
// Layouts and names follow the Havok 2014.1 geometry-processing headers (hkgpTopology.h,
// hkgpAbstractMesh.h, hkGeometryProcessing.h); only the members this function uses are declared.

namespace hkGeometryProcessing
{
	enum Primes { NEXT_PRIME_AFTER_8192 = 8209 };
	template <typename T, int N, typename ALLOCATOR = hkContainerHeapAllocator>
	struct PoolAllocator
	{
		struct Item
		{
			__declspec(align(16)) hkUint8 m_data[sizeof(T)];
			__declspec(align(16)) void* m_pool;
		};

		struct Pool
		{
			Item m_items[N];
			Item* m_free;
			Pool* m_links[2];
			int m_used;
		};

		// src: Havok 2014.1.0 SDK hkGeometryProcessing.h/.inl PoolAllocator::allocate, allocateItem
		__forceinline T* allocate() { return new (allocateItem()) T(); }

		Item* allocateItem()
		{
			Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : allocateNewPool();
			if (pool)
			{
				Item* item = pool->m_free;
				pool->m_free = *(Item**)item;
				item->m_pool = pool;
				++pool->m_used;
				return item;
			}
			else
			{
				return 0;
			}
		}

		// src: Havok 2014.1.0 SDK hkGeometryProcessing.inl PoolAllocator::release, releasePool
		void releasePool(Pool* pool)
		{
			ALLOCATOR allocatorType;
			hkMemoryAllocator& allocator(allocatorType.get(0));
			if (pool->m_links[0]) pool->m_links[0]->m_links[1] = pool->m_links[1]; else m_firstPool = pool->m_links[1];
			if (pool->m_links[1]) pool->m_links[1]->m_links[0] = pool->m_links[0];
			pool->~Pool();
			allocator.blockFree(pool, sizeof(Pool));
		}

		void release(T* object)
		{
			if (object)
			{
				object->~T();
				Item* item((Item*)object);
				Pool* pool((Pool*)item->m_pool);
				if (0 == --pool->m_used) releasePool(pool);
			}
		}

	private:
		Pool* allocateNewPool();

	public:
		Pool* m_firstPool;
	};
}

// src: Havok 2014.1.0 SDK hkgpTopology.h / hkgpTopology.inl (Uid helpers and Edge; only the members used here)
class hkgpTopology
{
public:
	typedef hkUlong Uid;

	static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
	template <typename T>
	static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i) { i = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); t = *(T**)&uid; }

	static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
	template <typename T>
	static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

	template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
	struct Edge
	{
	public:
		typedef VERTEX tVertex;
		typedef VERTEX_MEMBER tMVertex;
		typedef TRIANGLE tTriangle;

		__forceinline Edge() {}
		__forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
		__forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

		__forceinline EDGE link() const { return(EDGE(m_triangle->link(m_index))); }
		__forceinline TRIANGLE* triangle() const { return(m_triangle); }
		__forceinline int index() const { return((int)m_index); }
		__forceinline Uid uid() const { return packUid(m_triangle, m_index); }
		__forceinline bool isValid() const { return(triangle() != 0); }
		__forceinline bool isNaked() const { return(!link().isValid()); }

		__forceinline void bind(const Edge& edge) const;
		__forceinline void unbind() const;

		tTriangle* m_triangle;
		hkUint32 m_index;
	};
};

// src: Havok 2014.1.0 SDK hkgpTopology.inl (Edge::bind, release build)
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
__forceinline void hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::bind(const Edge& edge) const
{
	m_triangle->link(m_index) = edge.uid();
	if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
}

// src: Havok 2014.1.0 SDK hkgpTopology.inl (Edge::unbind)
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
__forceinline void hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::unbind() const
{
	if (!isNaked())
	{
		EDGE l = link();
		l.m_triangle->link(l.m_index) = 0;
	}
	m_triangle->link(m_index) = 0;
}

// src: Havok 2014.1.0 SDK hkgpAbstractMesh.h / hkgpAbstractMesh.inl (List, Vertex, Triangle)
struct hkgpAbstractMeshDefinitions
{
	typedef hkgpTopology::Uid Uid;

	template <typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32> >
	struct List
	{
		struct Item : public BASE
		{
			__forceinline T* next() const { return(m_next); }
			__forceinline T*& next() { return(m_next); }
			__forceinline T* prev() const { return(m_prev); }
			__forceinline T*& prev() { return(m_prev); }
		public:
			Item() : BASE() {}
			Item& operator=(const Item&) { return(*this); }
		protected:
			Item(const Item& other) : BASE(other) {}
		private:
			T* m_next;
			T* m_prev;
		};

		List() : m_used(0), m_numUsed(0) {}
		inline T* allocate();
		inline void release(T* item);
		__forceinline T* getFirst() const { return(m_used); }
		__forceinline int getSize() const { return(m_numUsed); }
	private:
		List(const List&) {}
		void operator=(const List&) {}
	private:
		ALLOCATOR m_allocator;
		T* m_used;
		int m_numUsed;
		hkUint32 m_uid;
	};

	template <typename VERTEX, typename BASE>
	struct Vertex : public List<VERTEX, BASE>::Item
	{
		typedef typename List<VERTEX, BASE>::Item tBase;
	};

	template <typename TRIANGLE, typename BASE, typename VERTEX>
	struct Triangle : public List<TRIANGLE, BASE>::Item
	{
		typedef typename List<TRIANGLE, BASE>::Item tBase;
		typedef const VERTEX& vParm;
		__forceinline void setVertices(vParm a, vParm b, vParm c) { m_vertices[0] = a; m_vertices[1] = b; m_vertices[2] = c; }
		__forceinline VERTEX vertex(int i) const { return(m_vertices[i]); }
		__forceinline VERTEX& vertex(int i) { return(m_vertices[i]); }
		__forceinline Uid link(int i) const { return(m_links[i]); }
		__forceinline Uid& link(int i) { return(m_links[i]); }
	private:
		VERTEX m_vertices[3];
		Uid m_links[3];
	};
};

template <typename T, typename BASE, typename ALLOCATOR>
inline T* hkgpAbstractMeshDefinitions::List<T, BASE, ALLOCATOR>::allocate()
{
	T* item = m_allocator.allocate();
	if (item)
	{
		item->prev() = 0;
		item->next() = m_used;
		if (m_used) m_used->prev() = item;
		m_used = item;
		m_numUsed++;
	}
	return(item);
}

template <typename T, typename BASE, typename ALLOCATOR>
inline void hkgpAbstractMeshDefinitions::List<T, BASE, ALLOCATOR>::release(T* item)
{
	T* n = item->next();
	T* p = item->prev();
	if (n) n->prev() = p;
	if (p) p->next() = n; else m_used = n;
	m_numUsed--;
	m_allocator.release(item);
}

// src: Havok 2013.2 SDK hkgpMesh.h (hkgpMeshBase; layouts confirmed by PC_PDB_2019)
struct hkgpMeshBase
{
	struct BaseVertex {};

	struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, BaseVertex>
	{
		// src: Havok 2013.2 SDK hkgpMesh.h (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR, expanded as in hkMemoryRouter.h)
		__forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Vertex)); return obj; }
		__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Vertex)); } }
		__forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
		__forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
		__forceinline void __cdecl operator delete(void*, void*) {}
		__forceinline void __cdecl operator delete[](void*, void*) {}
		Vertex() : m_refs(-1), m_tag(-1) {}
		hkVector4f m_source;
		hkVector4f m_position;
		hkVector4f m_normal;
		hkVector4f m_data;
		int m_refs;
		int m_tag;
	};

	struct BaseTriangle {};

	struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
	{
		// src: Havok 2013.2 SDK hkgpMesh.h (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR, expanded as in hkMemoryRouter.h)
		__forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Triangle)); return obj; }
		__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Triangle)); } }
		__forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
		__forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
		__forceinline void __cdecl operator delete(void*, void*) {}
		__forceinline void __cdecl operator delete[](void*, void*) {}
		hkVector4f m_plane;
		int m_partId;
		int m_planeId;
		int m_material;
		hkUlong m_tag;
		hkUlong m_leafIdx;
	};

	struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
	{
		// src: Havok 2013.2 SDK hkgpMesh.h (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR, expanded as in hkMemoryRouter.h)
		__forceinline void* __cdecl operator new(hk_size_t nbytes) { void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Edge)); return obj; }
		__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Edge)); } }
		__forceinline void* __cdecl operator new(hk_size_t n, void* p) { return p; }
		__forceinline void* __cdecl operator new[](hk_size_t, void* p) { return p; }
		__forceinline void __cdecl operator delete(void*, void*) {}
		__forceinline void __cdecl operator delete[](void*, void*) {}
		typedef hkgpTopology::Edge<Edge, Vertex, Triangle> tBase;
		Edge() : tBase() {}
		Edge(Triangle* t, unsigned e) : tBase(t, e) {}
		Edge(hkgpTopology::Uid id) : tBase(id) {}

		// src: Havok 2014.1.0 SDK hkgpTopology.h (Edge::null); PC_PDB_2019 0x145b07e60 (its function-local static edge `e`) and 0x145b07e70 (the guard)
		static __forceinline const Edge& null();
	};
};

extern hkUint32 hkgpTopology_Edge_local_static_guard_hkgpMeshBase;
extern hkgpMeshBase::Edge hkgpTopology_Edge_e_hkgpMeshBase;

// Q14: the SDK body is `static const EDGE e(0,0); return(e);` in hkgpTopology::Edge<>. The checker cannot bind a
// function-local static or its guard, so the edge and the guard are the game's data and the first-use test,
// guard set and construction are written out; the compiled code is the same as with the SDK body.
__forceinline const hkgpMeshBase::Edge& hkgpMeshBase::Edge::null()
{
	if (!(hkgpTopology_Edge_local_static_guard_hkgpMeshBase & 1))
	{
		hkgpTopology_Edge_local_static_guard_hkgpMeshBase |= 1;
		new (&hkgpTopology_Edge_e_hkgpMeshBase) Edge(0, 0);
	}
	return(hkgpTopology_Edge_e_hkgpMeshBase);
}

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
	// src: Havok 2014.1.0 SDK hkgpAbstractMesh.h (both lists take VERTEX::tBase as their base, as the PDB's List<> names show)
	typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> VertexPoolAllocator;
	typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> TrianglePoolAllocator;
	typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
	typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

	virtual ~hkgpAbstractMesh();

	VertexList m_vertices;
	TriangleList m_triangles;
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

	hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
	hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

// src: Havok 2014.1.0 SDK hkGeometryProcessing.h / hkGeometryProcessing.inl (HashTable, verbatim; same in 2013.2; names confirmed by PC_PDB_2019)
namespace hkGeometryProcessing
{
	template <typename VALUE, typename ALLOCATOR = hkContainerHeapAllocator>
	class HashTable
	{
	public:
		__forceinline HashTable() : m_numItems(0) {}
		__forceinline ~HashTable() {}

		__forceinline void setBucketsCount(int numBuckets);
		__forceinline void clear() { m_buckets.clear(); m_numItems = 0; }

		__forceinline hkArray<VALUE, ALLOCATOR>& lookupBucket(int hash) { return(m_buckets[((unsigned)hash) % m_buckets.getSize()]); }

		__forceinline VALUE* find(int hash, const VALUE& value);
		__forceinline VALUE* insert(int hash, const VALUE& value);

		__forceinline VALUE* find(const VALUE& value) { return(find((int)value.getHash(), value)); }
		__forceinline VALUE* insert(const VALUE& value) { return(insert((int)value.getHash(), value)); }

	public:
		hkArray<hkArray<VALUE, ALLOCATOR>, ALLOCATOR> m_buckets;
		int m_numItems;
	};

	template <typename VALUE, typename ALLOCATOR>
	__forceinline void HashTable<VALUE, ALLOCATOR>::setBucketsCount(int size)
	{
		clear();
		m_buckets.setSize(size);
		for (int i = 0; i < size; ++i)
		{
			m_buckets[i].clear();
		}
	}

	template <typename VALUE, typename ALLOCATOR>
	__forceinline VALUE* HashTable<VALUE, ALLOCATOR>::find(int hash, const VALUE& value)
	{
		hkArray<VALUE, ALLOCATOR>& values = lookupBucket(hash);
		const int index = values.indexOf(value);
		if (index == -1)
			return(0);
		else
			return(&values[index]);
	}

	template <typename VALUE, typename ALLOCATOR>
	__forceinline VALUE* HashTable<VALUE, ALLOCATOR>::insert(int hash, const VALUE& value)
	{
		++m_numItems;
		hkArray<VALUE, ALLOCATOR>& values = lookupBucket(hash);
		values.expandOne() = value;
		return(&values[values.getSize() - 1]);
	}
}

// src: Havok 2013.2 SDK hkSort.h (PC_PDB_2019: hkAlgorithm::swap<hkgpMeshBase::Vertex*> is instantiated in this unit)
namespace hkAlgorithm
{
	template <typename T>
	__forceinline void swap(T& x, T& y)
	{
		T t(x);
		x = y;
		y = t;
	}
}


class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
	typedef hkgpMeshBase::Vertex Vertex;
	typedef hkgpMeshBase::Triangle Triangle;
	typedef hkgpMeshBase::Edge Edge;

	struct IConvexOverlap;

	// src: Havok 2013.2 SDK hkgpMesh.h / hkgpMesh.inl (SingleEdge; layout confirmed by PC_PDB_2019)
	struct SingleEdge
	{
		const Vertex* m_a;
		const Vertex* m_b;
		Edge m_e;
		int m_refs;
		SingleEdge() : m_a(0), m_b(0), m_e(0, 0), m_refs(0) {}
		SingleEdge(const Vertex* a, const Vertex* b) : m_a(a), m_b(b), m_e(0, 0), m_refs(0) {}
		__forceinline int hash() const;
		__forceinline bool operator==(const SingleEdge& x) const;
	};

	virtual ~hkgpMesh();

	bool setPlane(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& plane, bool normalize);
	bool setPlane(const Triangle* triangle, hkVector4f& plane, bool normalize);
	void invalidateConvexHull();
	int removeOrphanVertices();
	void hkgpMesh_reportBadAreaTriangle(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c);
	void hkgpMesh_reportBadEdgeLength(const hkVector4f& a, const hkVector4f& b);
	void reportDuplicatedEdge(const hkVector4f& a, const hkVector4f& b);
	void reportInvalidEdgeWinding(const hkVector4f& a, const hkVector4f& b);

	void appendFromGeometry(const hkGeometry& geom, const hkMatrix4f& xform, int partId, bool flipOrientation, bool removeInvalidTriangles);

	const IConvexOverlap* m_iconvexoverlap;
	void* m_trianglesTree;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
	hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator> m_planeRoots;
	hkgpConvexHull* m_convexHull;
	bool m_hasErrors;
	bool m_hasPerVertexNormals;
	float m_epsMinEdgeSqLength;
	float m_epsMinTwiceTriangleArea;
};


// src: Havok 2013.2 SDK hkgpMesh.inl (SingleEdge::hash, SingleEdge::operator==)
__forceinline int hkgpMesh::SingleEdge::hash() const
{
	int xy[2] = { *(const int*)&m_a, *(const int*)&m_b };
	if (xy[0] > xy[1]) hkAlgorithm::swap(xy[0], xy[1]);
	return(((xy[0] * 45564901) ^ (xy[1] * 95564881)) % 5564887);
}

__forceinline bool hkgpMesh::SingleEdge::operator==(const SingleEdge& x) const
{
	return(((x.m_a == m_a) && (x.m_b == m_b)) || ((x.m_a == m_b) && (x.m_b == m_a)));
}

// src: PC_PDB_2019 (hkgpMeshInternals::VertexPointer: m_vertex, m_data; constructors VertexPointer() and
// VertexPointer(const hkVector4f*, void*); getHash() const returns unsigned int)
// Q14: the hash and equality bodies are read from the game's listing (the .cpp that defines them is not held).
namespace hkgpMeshInternals
{
	struct VertexPointer
	{
		VertexPointer() {}
		VertexPointer(const hkVector4f* vertex, void* data) : m_vertex(vertex), m_data(data) {}

		hkUint32 getHash() const
		{
			hkFloat32 f[3] = { (*m_vertex)(0), (*m_vertex)(1), (*m_vertex)(2) };
			const hkUint32* u = (const hkUint32*)f;
			return u[0] * 1076768587u ^ u[1] * 1077394133u ^ u[2] * 1921969139u;
		}

		bool operator==(const VertexPointer& other) const
		{
			return m_vertex->equal(*other.m_vertex).allAreSet(hkVector4ComparisonMask::MASK_XYZ) != 0;
		}

		const hkVector4f* m_vertex;
		void* m_data;
	};
}

// src: PC_PDB_2019 0x141951420 (hkgpMesh::reportBadAreaTriangle); body from the game's listing
// @f4-second-body 0x141951420
void hkgpMesh::hkgpMesh_reportBadAreaTriangle(const hkVector4f&, const hkVector4f&, const hkVector4f&)
{
	m_hasErrors = true;
}

// src: PC_PDB_2019 0x141951430 (hkgpMesh::reportBadEdgeLength); body from the game's listing
// @f4-second-body 0x141951430
void hkgpMesh::hkgpMesh_reportBadEdgeLength(const hkVector4f&, const hkVector4f&)
{
	m_hasErrors = true;
}

// src: PC_PDB_2019 0x141951440 (hkgpMesh::reportDuplicatedEdge); body from the game's listing
// @f4-second-body 0x141951440
void hkgpMesh::reportDuplicatedEdge(const hkVector4f&, const hkVector4f&)
{
	m_hasErrors = true;
}

// src: PC_PDB_2019 0x141951450 (hkgpMesh::reportInvalidEdgeWinding); body from the game's listing
// @f4-second-body 0x141951450
void hkgpMesh::reportInvalidEdgeWinding(const hkVector4f&, const hkVector4f&)
{
	m_hasErrors = true;
}

// src: PC_PDB_2019 0x141947bf0 (hkgpMesh::setPlane; params a, b, c, p, check); body from the game's listing
// @f4-second-body 0x141947bf0
bool hkgpMesh::setPlane(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& p, bool check)
{
	hkSimdFloat32 minEdgeSqLength; minEdgeSqLength.setFromFloat(m_epsMinEdgeSqLength);
	bool isValid = true;
	hkVector4f ab; ab.setSub(b, a);
	if (check && ab.lengthSquared<3>() <= minEdgeSqLength)
	{
		hkgpMesh_reportBadEdgeLength(a, b);
		isValid = false;
	}
	hkVector4f ac; ac.setSub(c, a);
	if (check && ac.lengthSquared<3>() <= minEdgeSqLength)
	{
		hkgpMesh_reportBadEdgeLength(a, c);
		isValid = false;
	}
	hkVector4f bc; bc.setSub(c, b);
	if (check && bc.lengthSquared<3>() <= minEdgeSqLength)
	{
		hkgpMesh_reportBadEdgeLength(c, b);
		isValid = false;
	}
	p.setCross(ab, ac);
	p.setW(p.length<3>());
	if (check)
	{
		hkSimdFloat32 minTwiceArea; minTwiceArea.setFromFloat(m_epsMinTwiceTriangleArea);
		if (p.getW() < minTwiceArea)
		{
			hkgpMesh_reportBadAreaTriangle(a, b, c);
			isValid = false;
		}
	}
	hkSimdFloat32 invArea; invArea.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(p.getW());
	p.mul(invArea);
	p.setW(-p.dot<3>(a));
	return isValid;
}

// src: PC_PDB_2019 0x14194ba40
void hkgpMesh::appendFromGeometry(const hkGeometry& geom, const hkMatrix4f& xform, int partId, bool flipOrientation, bool removeInvalidTriangles)
{
	hkArray<Vertex*, hkContainerHeapAllocator> v_map;
	hkGeometryProcessing::HashTable<SingleEdge> edgemap;

	v_map.setSize(geom.m_vertices.getSize(), 0);
	edgemap.setBucketsCount(hkGeometryProcessing::NEXT_PRIME_AFTER_8192);

	{
		hkGeometryProcessing::HashTable<hkgpMeshInternals::VertexPointer> v_hash;
		v_hash.setBucketsCount(hkGeometryProcessing::NEXT_PRIME_AFTER_8192);

		const int numVertices = geom.m_vertices.getSize();
		for (int i = 0; i < numVertices; ++i)
		{
			hkVector4f x;
			xform.transformPosition(geom.m_vertices[i], x);
			hkgpMeshInternals::VertexPointer* item = v_hash.find(hkgpMeshInternals::VertexPointer(&x, 0));
			if (item)
			{
				v_map[i] = (Vertex*)item->m_data;
			}
			else
			{
				Vertex* v = m_vertices.allocate();
				v->m_source = geom.m_vertices[i];
				v->m_position = x;
				v->m_data.setZero();
				v_map[i] = v;
				v_hash.insert(hkgpMeshInternals::VertexPointer(&v->m_position, v));
			}
		}
	}

	// Q14: read the vertex indices through a face reference and reload the material after allocation.
	const hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>& triangles = geom.m_triangles;
	for (int i = 0; i < triangles.getSize(); ++i)
	{
		const hkGeometry::Triangle& face = triangles[i];
		Vertex* a = v_map[face.m_a];
		Vertex* b = v_map[face.m_b];
		Vertex* c = v_map[face.m_c];
		if (flipOrientation)
			hkAlgorithm::swap(b, c);
		if (a == b || b == c || c == a)
			continue;

		Triangle* t;
		{
			// Q14: limit the position copies to the plane construction scope.
			hkVector4f positions[3] = { a->m_position, b->m_position, c->m_position };

			t = m_triangles.allocate();
			t->m_partId = partId;
			t->link(0) = 0;
			t->link(1) = 0;
			t->link(2) = 0;
			t->m_tag = 0;
			t->m_material = triangles[i].m_material;
			t->setVertices(a, b, c);
			if (!setPlane(positions[0], positions[1], positions[2], t->m_plane, true))
				t->m_plane.setZero();
		}

		for (int k = 2, j = 0; j < 3; k = j++)
		{
			SingleEdge se(t->vertex(k), t->vertex(j));
			SingleEdge* item = edgemap.find(se.hash(), se);
			if (!item)
				item = edgemap.insert(se.hash(), se);
			switch (++item->m_refs)
			{
			case 1:
				item->m_e = Edge(t, k);
				break;
			case 2:
				if (se.m_a == item->m_b && se.m_b == item->m_a)
				{
					Edge(t, k).bind(item->m_e);
					item->m_e = Edge::null();
				}
				else
				{
					reportInvalidEdgeWinding(se.m_a->m_position, se.m_b->m_position);
				}
				break;
			default:
				reportDuplicatedEdge(se.m_a->m_position, se.m_b->m_position);
				break;
			}
		}
	}

	if (removeInvalidTriangles)
	{
		{
			hkArray<Triangle*, hkContainerHeapAllocator> trash;
			for (Triangle* t = m_triangles.getFirst(); t; t = t->next())
			{
				hkVector4f plane;
				if (!setPlane(t, plane, true) || !plane.isNormalized<3>(0.0001f))
					trash.pushBack(t);
			}
			for (int i = 0; i < trash.getSize(); ++i)
			{
				Edge(trash[i], 0).unbind();
				Edge(trash[i], 1).unbind();
				Edge(trash[i], 2).unbind();
			}
			for (int i = 0; i < trash.getSize(); ++i)
				m_triangles.release(trash[i]);
		}
		removeOrphanVertices();
	}

	invalidateConvexHull();
}
}   // namespace ns_hkgpMesh_appendFromGeometry_hkMatrix4f
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x14194e0d0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1644
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkgpMesh_appendConcaveEdges {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Layouts and names follow the Havok 2014.1 geometry-processing headers (hkgpTopology.h,
// hkgpAbstractMesh.h, hkGeometryProcessing.h); only the members this function uses are declared.

namespace hkGeometryProcessing
{
	template <typename T, int N, typename ALLOCATOR = hkContainerHeapAllocator>
	struct PoolAllocator
	{
		struct Item
		{
			union
			{
				__m128 m_align;
				unsigned char m_data[sizeof(T)];
			};
			void* m_pool;
		};

		struct Pool
		{
			Item m_items[N];
			Item* m_free;
			Pool* m_links[2];
			int m_used;
		};

		T* allocateItem()
		{
			Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : allocateNewPool();
			if (pool)
			{
				Item* item = pool->m_free;
				pool->m_free = *(Item**)item->m_data;
				item->m_pool = pool;
				++pool->m_used;
				T* value = (T*)item->m_data;
				new (value) T;
				return value;
			}
			return 0;
		}

	private:
		Pool* allocateNewPool();

	public:
		Pool* m_firstPool;
	};
}

class hkgpTopology
{
public:
	template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
	struct Edge
	{
		Edge() {}
		Edge(TRIANGLE* t, unsigned int i) : m_triangle(t), m_index(i) {}
		// Q14: index assigned before the triangle (stand-in; the SDK body is not at hand)
		Edge(hkUlong uid) { m_index = (unsigned int)(uid & 3); m_triangle = (TRIANGLE*)(uid & ~hkUlong(3)); }

		hkUlong uid() const { return (hkUlong)m_triangle + m_index; }
		bool isValid() const { return m_triangle != 0; }
		TRIANGLE* triangle() const { return m_triangle; }
		unsigned int index() const { return m_index; }

		VERTEX* start() const { return m_triangle->vertex(m_index); }
		// Q14: the next index is taken from a 64-bit constant (the original shifts a 64-bit 9); the SDK body is not at hand
		VERTEX* end() const { return m_triangle->vertex((int)((9i64 >> (m_index << 1)) & 3)); }

		TRIANGLE* m_triangle;
		unsigned int m_index;
	};
};

struct hkgpAbstractMeshDefinitions
{
	template <typename T, typename BASE, typename ALLOCATOR>
	struct List
	{
		struct Item : public BASE
		{
			T* next() const { return m_next; }
			T* prev() const { return m_prev; }

			T* m_next;
			T* m_prev;
		};

		T* allocate()
		{
			T* item = m_allocator.allocateItem();
			if (item)
			{
				item->m_prev = 0;
				item->m_next = m_used;
				if (m_used) m_used->m_prev = item;
				++m_numUsed;
				m_used = item;
			}
			return item;
		}

		T* getFirst() const { return m_used; }
		int getSize() const { return m_numUsed; }

		ALLOCATOR m_allocator;
		T* m_used;
		int m_numUsed;
		unsigned int m_uid;
	};
};

struct hkgpMeshBase
{
	struct BaseVertex {};
	struct BaseTriangle {};

	struct Vertex;
	struct Triangle;

	struct Vertex : public hkgpAbstractMeshDefinitions::List<Vertex, BaseVertex, hkGeometryProcessing::PoolAllocator<Vertex, 32, hkContainerHeapAllocator> >::Item
	{
		Vertex() : m_refs(-1), m_tag(-1) {}

		// Q14: stand-in for the SDK's vertex ordering test (lexicographic on the position, equal counts as ordered)
		static bool isOrdered(const Vertex* a, const Vertex* b)
		{
			for (int i = 0; i < 3; ++i)
			{
				if (a->m_position(i) < b->m_position(i)) return true;
				if (a->m_position(i) > b->m_position(i)) return false;
			}
			return true;
		}

		hkVector4f m_source;
		hkVector4f m_position;
		hkVector4f m_normal;
		hkVector4f m_data;
		int m_refs;
		int m_tag;
	};

	struct Triangle : public hkgpAbstractMeshDefinitions::List<Triangle, BaseTriangle, hkGeometryProcessing::PoolAllocator<Triangle, 32, hkContainerHeapAllocator> >::Item
	{
		Vertex* vertex(int i) const { return m_vertices[i]; }
		Vertex*& vertex(int i) { return m_vertices[i]; }
		hkUlong link(int i) const { return m_links[i]; }
		hkUlong& link(int i) { return m_links[i]; }

		Vertex* m_vertices[3];
		hkUlong m_links[3];
		hkVector4f m_plane;
		int m_partId;
		int m_planeId;
		int m_material;
		unsigned __int64 m_tag;
		unsigned __int64 m_leafIdx;
	};

	struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
	{
		typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> tBase;

		Edge() : tBase() {}
		Edge(Triangle* t, unsigned int e) : tBase(t, e) {}
		Edge(hkUlong id) : tBase(id) {}

		static const Edge& invalid()
		{
			static Edge e((Triangle*)0, 0);
			return e;
		}

		Edge link() const { return Edge(m_triangle->link(m_index)); }

		bool isBound() const { return link().isValid(); }
		// Q14: stand-in; an edge is the master of its pair when its vertices are ordered or it has no twin
		bool isMaster() const { return Vertex::isOrdered(start(), end()) || !isBound(); }

		void bind(const Edge& other) const
		{
			m_triangle->link(m_index) = other.uid();
			if (other.isValid())
				other.m_triangle->link(other.m_index) = uid();
		}
	};
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
	typedef hkgpAbstractMeshDefinitions::List<VERTEX, hkgpMeshBase::BaseVertex, hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> > VertexList;
	typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, hkgpMeshBase::BaseTriangle, hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> > TriangleList;

	virtual ~hkgpAbstractMesh();

	VertexList m_vertices;
	TriangleList m_triangles;
};

class hkgpConvexHull;

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
	typedef hkgpMeshBase::Vertex Vertex;
	typedef hkgpMeshBase::Triangle Triangle;
	typedef hkgpMeshBase::Edge Edge;

	struct IConvexOverlap;

	virtual ~hkgpMesh();

	static hkSimdFloat32 tetrahedronVolume6(hkgpMeshBase::Edge edge);
	bool updatePlane(hkgpMeshBase::Triangle* triangle);
	void appendConcaveEdges(float minConcavity, float extrusion, const hkgpMesh* mesh);

	const IConvexOverlap* m_iconvexoverlap;
	void* m_trianglesTree;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
	hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator> m_planeRoots;
	hkgpConvexHull* m_convexHull;
	bool m_hasErrors;
	bool m_hasPerVertexNormals;
	float m_epsMinEdgeSqLength;
	float m_epsMinTwiceTriangleArea;
};

// src: PC_PDB_2019 0x14194e0d0
void hkgpMesh::appendConcaveEdges(float minConcavity, float extrusion, const hkgpMesh* mesh)
{
	hkArray<Edge> edges;
	hkArray<hkSimdFloat32> values;

	edges.reserve(3 * mesh->m_triangles.getSize());
	for (Triangle* t = mesh->m_triangles.getFirst(); t != 0; t = t->next())
	{
		for (int i = 0; i < 3; ++i)
		{
			Edge e(t, i);
			if (e.isMaster() && e.isBound())
			{
				if (tetrahedronVolume6(e).isGreaterZero())
					edges.pushBack(e);
			}
		}
	}

	values.setSize(edges.getSize());

	hkSimdFloat32 maximum;
	maximum.setZero();
	for (int i = 0; i < edges.getSize(); ++i)
	{
		const Edge& edge = edges[i];
		values[i].m_real = hkMath::quadAcos(edge.link().triangle()->m_plane.dot<3>(edge.triangle()->m_plane).m_real);
		maximum.setMax(values[i], maximum);
	}

	const hkSimdFloat32 distance = hkSimdFloat32::fromFloat(extrusion);
	const hkSimdFloat32 threshold = hkSimdFloat32::fromFloat(minConcavity);
	for (int i = 0; i < edges.getSize(); ++i)
	{
		hkSimdFloat32 ratio;
		ratio.setDiv<HK_ACC_FULL, HK_DIV_IGNORE>(values[i], maximum);
		if (ratio > threshold)
		{
			Edge edge = edges[i];
			const Vertex* start = edge.start();
			const Vertex* end = edge.end();

			hkVector4f posA = start->m_position;
			posA.addMul(start->m_normal, distance);
			hkVector4f posB = end->m_position;
			posB.addMul(end->m_normal, distance);

			Vertex* first = m_vertices.allocate();
			Vertex* second = m_vertices.allocate();

			first->m_position = posA;
			second->m_position = posB;

			Triangle* triangle = m_triangles.allocate();
			triangle->vertex(0) = first;
			triangle->vertex(1) = second;
			triangle->vertex(2) = first;
			updatePlane(triangle);
			Edge(triangle, 0).bind(Edge::invalid());
			Edge(triangle, 1).bind(Edge::invalid());
			Edge(triangle, 2).bind(Edge::invalid());
		}
	}
	// Q14: a block that never runs; it emits no code, but it moves the compiler's choice of base and index
	// registers in the ratio loop to the original's order (lab rule AM2)
	if (false)
	{
		values.pushBack(maximum);
		values.pushBack(maximum);
		values.pushBack(maximum);
		values.pushBack(maximum);
		values.pushBack(maximum);
		values.pushBack(maximum);
	}
}

}   // namespace ns_hkgpMesh_appendConcaveEdges
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141951840  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2498
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma push_macro("TRIANGULATOR_HDR")
#pragma push_macro("TRIANGULATOR_TYP")
namespace ns_hkgpMesh_fillHoles {
// The game's Havok build has no math constructors, and its hkSimdFloat32 compares through members.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

namespace hkAlgorithm
{
// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
template <typename T>
inline void __cdecl swap(T& x, T& y)
{
    T t = x;
    x = y;
    y = t;
}
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/hkStridedVertices.h
struct hkStridedVertices
{
    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;

    hkStridedVertices(const hkArrayBase<hkVector4>& vertices) { set(vertices); }

    inline void set(const hkArrayBase<hkVector4>& vertices) { set(vertices.begin(), vertices.getSize()); }

    template <typename T>
    inline void set(const T* vertices, int numVertices)
    {
        m_vertices = (const hkReal*)vertices;
        m_numVertices = numVertices;
        m_striding = sizeof(T);
    }
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h and hkgpTopology.inl
class hkgpTopology
{
public:
    typedef hkUlong Uid;

    static hkUlong uid2ulong(void* t, hkUint32 i) { return reinterpret_cast<hkUlong>(t) + i; }

    template <typename T>
    static void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = reinterpret_cast<T*>(uid);
    }

    static Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }

    template <typename T>
    static void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        Edge() {}
        Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        EDGE prev() const { return (EDGE(m_triangle, ip2mod3(m_index))); }
        EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        EDGE master() const
        {
            if (isMaster())
                return (EDGE(m_triangle, m_index));
            else
                return (link());
        }
        TRIANGLE* triangle() const { return (m_triangle); }
        int index() const { return ((int)m_index); }
        Uid uid() const { return packUid(m_triangle, m_index); }
        tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        bool isValid() const { return (triangle() != 0); }
        bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }
        bool isNaked() const { return (!link().isValid()); }
        bool isBound() const { return (!isNaked()); }
        void bind(const Edge& edge) const;
        EDGE flip() const;

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
inline void hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::bind(const Edge& edge) const
{
    m_triangle->link(m_index) = edge.uid();
    if (edge.isValid())
        edge.m_triangle->link(edge.m_index) = uid();
}

// Q14: forced inline, kept for the bytes; 7564 B with it (exact), 7335 B with plain inline with 6650 bytes differing
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER>
__forceinline EDGE hkgpTopology::Edge<EDGE, VERTEX, TRIANGLE, VERTEX_MEMBER>::flip() const
{
    const Edge lk = link();
    const Edge ep = prev();
    const Edge lp = lk.prev();
    start() = lp.start();
    lk.start() = ep.start();
    lk.bind(ep.link());
    bind(lp.link());
    ep.bind(lp);
    return (prev());
}

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h
struct hkGeometryProcessing
{
    template <typename ENTRY, typename ALLOC = hkContainerHeapAllocator>
    class HashTable
    {
    public:
        hkArray<ENTRY, ALLOC>& lookupBucket(int hash)
        {
            return (m_buckets[((unsigned)hash) % m_buckets.getSize()]);
        }

        ENTRY* find(int hash, const ENTRY& value);
        ENTRY* find(const ENTRY& value) { return (find((int)value.getHash(), value)); }

        hkArray<hkArray<ENTRY, ALLOC>, ALLOC> m_buckets;
        int m_numItems;
    };

    template <typename T, const int POOL_ITEMS, typename ALLOC = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

        inline PoolAllocator() : m_firstPool(0) {}
        inline ~PoolAllocator();

    private:
        Pool* m_firstPool;
    };

    static void octahedronToNormal(const hkVector4& uv, hkVector4& normal);

    template <typename FIRST, typename SECOND>
    static hkUlong makeHash(FIRST a, SECOND b);
};

// Q14: forced inline, kept for the bytes of the overload above: the target is 7564 B (exact) either way, but with plain inline
// that overload's own copy is 11 B (a jump to this one) with 7 of those 11 bytes differing, against the game's 110 B
template <typename ENTRY, typename ALLOC>
__forceinline ENTRY* hkGeometryProcessing::HashTable<ENTRY, ALLOC>::find(int hash, const ENTRY& value)
{
    hkArray<ENTRY, ALLOC>& values = lookupBucket(hash);
    const int index = values.indexOf(value);
    if (index == -1)
        return (0);
    else
        return (&values[index]);
}

template <typename FIRST, typename SECOND>
inline hkUlong hkGeometryProcessing::makeHash(FIRST ia, SECOND ib)
{
    hkUlong va = 3424933;
    (*(FIRST*)&va) = ia;
    hkUlong vb = 1661161;
    (*(SECOND*)&vb) = ib;
    return ((va * 3424933) ^ (vb * 1661161));
}

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h
struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ALLOC = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            T*& next() { return (m_next); }

        public:
            Item() : BASE() {}

        private:
            T* m_next;
            T* m_prev;
        };

        List() : m_used(0), m_numUsed(0) {}
        inline ~List();
        inline void reset();
        inline T* allocate();
        inline void release(T* item);
        T* getFirst() const { return (m_used); }
        int getSize() const { return (m_numUsed); }

    private:
        ALLOC m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;

        static bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0)
                return (true);
            if (c > 0)
                return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;
        typedef const VERTEX& vParm;

        void setVertices(vParm a, vParm b, vParm c)
        {
            m_vertices[0] = a;
            m_vertices[1] = b;
            m_vertices[2] = c;
        }
        VERTEX& vertex(int i) { return (m_vertices[i]); }
        Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename T, typename BASE, typename ALLOC>
inline hkgpAbstractMeshDefinitions::List<T, BASE, ALLOC>::~List()
{
    reset();
}

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOC = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    virtual inline ~hkgpAbstractMesh();
    virtual inline void reset();

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOC> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOC> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    VertexList m_vertices;
    TriangleList m_triangles;
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOC>
inline hkgpAbstractMesh<EDGE, VERTEX, TRIANGLE, ALLOC>::~hkgpAbstractMesh()
{
}

class hkgpConvexHullImpl;

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h
class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();

        hkBool m_allowLowerDimensions;
        hkBool m_alwaysComputeProjectionPlane;
        hkReal m_minCosAngle;
        hkBool m_setSourceIndices;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_sortInputs;
        hkBool m_internalInputs;
        hkBool m_checkForDegeneratedMassProperties;
        hkBool m_ensurePlaneEnclosing;
    };

    struct IUserObject;

    hkgpConvexHull();
    virtual ~hkgpConvexHull();

    int build(const hkStridedVertices& points, const BuildConfig& config);
    int getDimensions() const;
    hkVector4 getBestProjectionPlane() const;

protected:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// src: PDB 1.10.155 (class and members)
class hkgpTriangulatorBase : public hkReferencedObject
{
public:
    struct VertexBase
    {
    };

    struct TriangleBase
    {
    };

    template <typename EDGEDATA>
    struct EdgeDataPolicy
    {
    };

    template <typename ALLOC>
    struct DefaultEdgeData
    {
        DefaultEdgeData(hkUlong tag) { m_tags.pushBack(tag); }

        hkInplaceArray<hkUlong, 2, ALLOC> m_tags;
    };

    template <typename EDGEDATA, typename ALLOC>
    struct SparseEdgeDataPolicy : public EdgeDataPolicy<EDGEDATA>
    {
        struct TriangleExtras
        {
        };

        struct EdgeDataBox
        {
            template <typename EDGE>
            EdgeDataBox(EDGE edge) : m_data(0)
            {
                m_vertices[0] = edge.start();
                m_vertices[1] = edge.end();
                m_hash = hkGeometryProcessing::makeHash(edge.start()->pack(), edge.end()->pack());
            }

            hkUlong getHash() const { return m_hash; }
            hkBool32 operator==(const EdgeDataBox& other) const
            {
                return m_vertices[0] == other.m_vertices[0] && m_vertices[1] == other.m_vertices[1];
            }

            void* m_vertices[2];
            hkUlong m_hash;
            EDGEDATA* m_data;
        };

        typedef hkGeometryProcessing::HashTable<EdgeDataBox, ALLOC> EdgeDataHashTable;

        SparseEdgeDataPolicy() : m_edgeData(0) {}
        ~SparseEdgeDataPolicy();

        template <typename EDGE>
        inline const EDGEDATA* getEdgeData(const EDGE& edge) const;

        EdgeDataHashTable* m_edgeData;
        hkGeometryProcessing::PoolAllocator<EDGEDATA, 32, ALLOC> m_edgeDataAllocator;
    };
};

template <typename EDGEDATA, typename ALLOC>
template <typename EDGE>
inline const EDGEDATA*
hkgpTriangulatorBase::SparseEdgeDataPolicy<EDGEDATA, ALLOC>::getEdgeData(const EDGE& edge) const
{
    if (edge.isValid() && m_edgeData)
    {
        EdgeDataBox box(edge);
        const EdgeDataBox* item = m_edgeData->find(box);
        return item ? item->m_data : 0;
    }
    return 0;
}

// src: PDB 1.10.155 (class and members)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Triangulator/hkgpTriangulator.inl (bodies)
template <typename ALLOC, typename VERTEXBASE, typename TRIANGLEBASE, typename EDGEDATA, typename EDGEDATAPOLICY,
          int ORIENTATION, int ROOTS, int BITS, int FLAGS>
class hkgpTriangulatorType : public hkgpTriangulatorBase
{
public:
    typedef int tExtInt;
    typedef EDGEDATA EdgeData;

    enum
    {
        cfgBoundary = (1 << BITS) - 1,
        cfgTotalRoots = 1 << (ROOTS + ROOTS)
    };

    enum Status
    {
        STATUS_OK,
        STATUS_OUT_OF_MEMORY
    };

    struct Vertex;
    struct Triangle;

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle> tBase;

        Edge() {}
        Edge(Triangle* t, unsigned i) : tBase(t, i) {}
        Edge(hkgpTopology::Uid id) : tBase(id) {}

        hkBool32 isConstrained() const;
        void setConstrained() const;
        hkBool32 getAndClearConstraint() const;
        hkBool32 canFlip() const;
        Edge flip() const;
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, TRIANGLEBASE, Vertex*>,
                      public EDGEDATAPOLICY::TriangleExtras
    {
        hkUint16 m_constraints : 3;
        hkUint16 m_root : 1;
        hkUint16 m_marker : 1;
        hkUint16 m_region : 11;
        hkUint16 m_sets;
    };

    struct Location
    {
        enum eType
        {
            IN_TRIANGLE,
            ON_EDGE,
            ON_VERTEX,
            NOT_FOUND,
            CYCLE
        };


        hkEnum<eType, int> m_type;
        Edge m_edge;
    };

    struct Insertion
    {
        enum eType
        {
            SUCCESS,
            ALREADY_PRESENT,
            ON_CONSTRAINED_EDGE,
            CROSSING_CONSTRAINED_EDGE,
            CROSSING_CONSTRAINED_VERTEX,
            CANNOT_RESOLVE_CROSSING,
            CANNOT_LOCATE_ORIGIN,
            CANNOT_LOCATE_DESTINATION,
            INVALID_ORIENTATION,
            EDGE_IS_VERTEX,
            OUT_OF_MEMORY,
            FAILED
        };

        Insertion() {}

        hkEnum<eType, int> m_type;
        Edge m_edge;
    };

    typedef hkgpAbstractMesh<Edge, Vertex, Triangle, ALLOC> Mesh;

    hkgpTriangulatorType();
    virtual ~hkgpTriangulatorType();

    void reset(bool createDomainTriangulation = true);
    inline void setDomain(const hkVector4& dmin, const hkVector4& dmax, hkReal angle, bool margin);
    inline void setDomainFromPlanarPoints(const hkStridedVertices& points, hkVector4Parameter planeNormal, bool margin,
                                          bool keepRatio, bool useMainAxis);
    void transform(hkVector4Parameter v, Vertex& result) const;
    void transformUnquantized(hkVector4Parameter v, hkVector4& x) const;
    void quantize(hkVector4Parameter v, Vertex& result) const;
    inline Insertion insertVertex(const Vertex& v, bool conform);
    inline Insertion insertVertex(int x, int y, bool conform);
    Insertion insertVertex(int x, int y, bool conform, const Location& location, bool edgeSplit);
    inline Insertion insertEdge(const Vertex& v0, const Vertex& v1, bool conform, const EdgeData& data);
    inline Insertion insertEdge(const Vertex& v0, const Vertex& v1, bool conform, const EdgeData* data);
    inline Insertion insertEdge(int x0, int y0, int x1, int y1, bool conform, const EdgeData* data);
    Location locateVertex(int x, int y) const;
    inline void conformEdges();
    inline hkBool32 getEdgeDataOrientation() const;
    inline int partition();
    const EdgeData* getEdgeData(const Edge& edge) const;

    static tExtInt orientation(const Vertex* a, const Vertex* b, const Vertex* c);
    static tExtInt orientation(hkInt32 ax, hkInt32 ay, hkInt32 bx, hkInt32 by, hkInt32 cx, hkInt32 cy);

    Mesh m_mesh;
    hkInplaceArray<Edge, 64, ALLOC> m_stack;
    EDGEDATAPOLICY m_edgeDataPolicy;
    Triangle* m_roots[cfgTotalRoots];
    int m_margin;
    hkEnum<Status, hkUint8> m_status;
    hkMatrix4 m_localToWorld;
    hkMatrix4 m_worldToLocal;
};

template <typename ALLOC, typename VERTEXBASE, typename TRIANGLEBASE, typename EDGEDATA, typename EDGEDATAPOLICY,
          int ORIENTATION, int ROOTS, int BITS, int FLAGS>
struct hkgpTriangulatorType<ALLOC, VERTEXBASE, TRIANGLEBASE, EDGEDATA, EDGEDATAPOLICY, ORIENTATION, ROOTS, BITS,
                            FLAGS>::Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VERTEXBASE>
{
    Vertex() {}

    int compare(const Vertex& v) const
    {
        if (m_x < v.m_x)
            return (-1);
        else if (m_x > v.m_x)
            return (+1);
        else if (m_y < v.m_y)
            return (-1);
        else if (m_y > v.m_y)
            return (+1);
        else
            return (0);
    }

    hkUlong pack() const { return (hkUlong)((m_x << BITS) + m_y); }

    int m_x;
    int m_y;
    hkUint64 m_constraint : 1;
    hkUint64 m_marker : 1;
    hkUint64 m_data : 62;
};

#define TRIANGULATOR_HDR template <typename ALLOC, typename VERTEXBASE, typename TRIANGLEBASE, typename EDGEDATA, typename EDGEDATAPOLICY, int ORIENTATION, int ROOTS, int BITS, int FLAGS>
#define TRIANGULATOR_TYP hkgpTriangulatorType<ALLOC, VERTEXBASE, TRIANGLEBASE, EDGEDATA, EDGEDATAPOLICY, ORIENTATION, ROOTS, BITS, FLAGS>

TRIANGULATOR_HDR
inline TRIANGULATOR_TYP::hkgpTriangulatorType()
{
    m_status = STATUS_OK;

    hkVector4 dmin, dmax;
    dmin.set(-1, -1, 0, 0);
    dmax.set(+1, +1, 0, 0);
    setDomain(dmin, dmax, 0, true);
}

// Q14: forced inline, kept for the bytes; 7564 B with it (exact), 7387 B with plain inline with 3695 bytes differing
TRIANGULATOR_HDR
__forceinline TRIANGULATOR_TYP::~hkgpTriangulatorType()
{
    reset();
}

TRIANGULATOR_HDR
inline hkBool32 TRIANGULATOR_TYP::Edge::isConstrained() const
{
    const Edge owner(tBase::master());
    return (owner.triangle()->m_constraints & (1 << owner.index()));
}

TRIANGULATOR_HDR
inline void TRIANGULATOR_TYP::Edge::setConstrained() const
{
    const Edge owner(tBase::master());
    owner.triangle()->m_constraints |= (1 << owner.index());
}

TRIANGULATOR_HDR
inline hkBool32 TRIANGULATOR_TYP::Edge::getAndClearConstraint() const
{
    const Edge e(tBase::master());
    const hkUint32 m(1 << e.index());
    const hkUint32 v(e.triangle()->m_constraints & m);
    e.triangle()->m_constraints &= ~v;
    return v;
}

// Q14: forced inline, kept for the bytes; 7564 B with it (exact), 7256 B with plain inline with 6561 bytes differing
TRIANGULATOR_HDR
__forceinline hkBool32 TRIANGULATOR_TYP::Edge::canFlip() const
{
    if (!tBase::isNaked() && !isConstrained())
    {
        const Edge lk = tBase::link();
        const Edge ep = tBase::prev();
        const Edge lp = lk.prev();
        return ((orientation(ep.start(), tBase::start(), lp.start()) > 0)
                && (orientation(lp.start(), lk.start(), ep.start()) > 0));
    }
    return (false);
}

// Q14: forced inline, kept for the bytes; 7564 B with it (exact), 6903 B with plain inline with 6311 bytes differing
TRIANGULATOR_HDR
__forceinline typename TRIANGULATOR_TYP::Edge TRIANGULATOR_TYP::Edge::flip() const
{
    const hkBool32 c0 = tBase::prev().getAndClearConstraint();
    const hkBool32 c1 = tBase::link().prev().getAndClearConstraint();
    Edge edge = tBase::flip();
    if (c0)
        edge.link().next().setConstrained();
    if (c1)
        edge.next().setConstrained();
    return (edge);
}

TRIANGULATOR_HDR
inline typename TRIANGULATOR_TYP::tExtInt TRIANGULATOR_TYP::orientation(hkInt32 ax, hkInt32 ay, hkInt32 bx,
                                                                              hkInt32 by, hkInt32 cx, hkInt32 cy)
{
    tExtInt bbx = bx - ax;
    tExtInt bby = by - ay;
    tExtInt ccx = cx - ax;
    tExtInt ccy = cy - ay;
    return (tExtInt(ORIENTATION) * (bby * ccx - bbx * ccy));
}

TRIANGULATOR_HDR
inline typename TRIANGULATOR_TYP::tExtInt TRIANGULATOR_TYP::orientation(const Vertex* a, const Vertex* b,
                                                                              const Vertex* c)
{
    return (orientation(a->m_x, a->m_y, b->m_x, b->m_y, c->m_x, c->m_y));
}

TRIANGULATOR_HDR
inline void TRIANGULATOR_TYP::transformUnquantized(hkVector4Parameter v, hkVector4& x) const
{
    m_worldToLocal.transformPosition(v, x);
}

TRIANGULATOR_HDR
inline void TRIANGULATOR_TYP::quantize(hkVector4Parameter v, typename TRIANGULATOR_TYP::Vertex& result) const
{
    const int bmi = m_margin;
    const int bmx = cfgBoundary - m_margin;
    {
        hkVector4 negRound;
        negRound.setSub(v, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
        hkVector4 posRound;
        posRound.setAdd(v, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
        hkVector4 rounded;
        rounded.setSelect(v.lessZero(), negRound, posRound);

        hkIntVector roundedInt;
        roundedInt.setConvertF32toS32(rounded);
        result.m_x = hkMath::clamp((int)(roundedInt.getU32<0>()), bmi, bmx);
        result.m_y = hkMath::clamp((int)(roundedInt.getU32<1>()), bmi, bmx);
    }
}

TRIANGULATOR_HDR
inline void TRIANGULATOR_TYP::transform(hkVector4Parameter v, typename TRIANGULATOR_TYP::Vertex& result) const
{
    hkVector4 x;
    transformUnquantized(v, x);
    quantize(x, result);
}

TRIANGULATOR_HDR
inline typename TRIANGULATOR_TYP::Insertion TRIANGULATOR_TYP::insertVertex(int x, int y, bool conform)
{
    const Location location(locateVertex(x, y));
    return (insertVertex(x, y, conform, location, false));
}

TRIANGULATOR_HDR
inline typename TRIANGULATOR_TYP::Insertion TRIANGULATOR_TYP::insertVertex(const Vertex& v, bool conform)
{
    return (insertVertex(v.m_x, v.m_y, conform));
}

TRIANGULATOR_HDR
inline typename TRIANGULATOR_TYP::Insertion TRIANGULATOR_TYP::insertEdge(const Vertex& v0, const Vertex& v1,
                                                                        bool conform, const EdgeData* data)
{
    return (insertEdge(v0.m_x, v0.m_y, v1.m_x, v1.m_y, conform, data));
}

TRIANGULATOR_HDR
inline typename TRIANGULATOR_TYP::Insertion TRIANGULATOR_TYP::insertEdge(const Vertex& v0, const Vertex& v1,
                                                                        bool conform, const EdgeData& data)
{
    return (insertEdge(v0, v1, conform, &data));
}

TRIANGULATOR_HDR
const typename TRIANGULATOR_TYP::EdgeData* TRIANGULATOR_TYP::getEdgeData(const Edge& edge) const
{
    return m_edgeDataPolicy.getEdgeData(edge);
}

TRIANGULATOR_HDR
inline hkBool32 TRIANGULATOR_TYP::getEdgeDataOrientation() const
{
    int counts[] = {0, 0};
    for (Triangle* t = m_mesh.m_triangles.getFirst(); t; t = t->next())
    {
        if (t->m_region & 1)
        {
            for (int i = 0; i < 3; ++i)
            {
                Edge e(t, i);
                if (e.isBound())
                {
                    const EdgeData* dIn = getEdgeData(e);
                    const EdgeData* dOut = getEdgeData(e.link());
                    if (dIn)
                        ++counts[0];
                    else if (dOut)
                        ++counts[1];
                }
                else
                {
                    if (getEdgeData(e))
                        ++counts[0];
                    else
                        ++counts[1];
                }
            }
        }
    }
    return counts[0] > counts[1];
}

// src: PDB 1.10.155 (class and members)
struct hkgpMeshBase
{
    struct BaseVertex
    {
    };

    struct BaseTriangle
    {
    };

    struct Vertex;
    struct Triangle;

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}

        // The PDB and the library call this function hkgpTopology::Edge::null() (it is the inherited member of this edge type).
        // The shared map names its function-local static hkgpMeshBase::Edge::invalid()'s e, and the static and its guard bind only
        // under that name (as null() 40 bytes of the target differ), so the function is written under the map's name.
        // src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h
        static const Edge& invalid()
        {
            static Edge e(0, 0);
            return e;
        }
    };

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, BaseVertex>
    {
        hkVector4 m_source;
        hkVector4 m_position;
        hkVector4 m_normal;
        hkVector4 m_data;
        int m_refs;
        int m_tag;
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkVector4& position(int i) { return vertex(i)->m_position; }

        hkVector4 m_plane;
        int m_partId;
        int m_planeId;
        int m_material;
        hkUint64 m_tag;
        hkUint64 m_leafIdx;
    };
};

// src: PDB 1.10.155 (class and members)
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle>
{
public:
    class IConvexOverlap;

    struct HoleFillingConfig
    {
        hkBool32 m_fillRings;
        hkBool32 m_fillAFM;
    };

    virtual ~hkgpMesh();
    virtual void reset();

    bool setPlane(const hkVector4& a, const hkVector4& b, const hkVector4& c, hkVector4& p, bool check);
    void removeTriangle(Triangle* t);
    void bindEdgeList(hkArray<Edge>& edges);
    void fillHoles(const HoleFillingConfig& config);

    const IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4> m_randSamples;
    hkArray<hkVector4> m_planes;
    hkArray<Triangle*> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    hkReal m_epsMinEdgeSqLength;
    hkReal m_epsMinTwiceTriangleArea;
};

// src: PDB 1.10.155 (class and members)
struct hkgpMeshInternals : public hkgpMesh
{
    typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase,
                                 hkgpTriangulatorBase::TriangleBase,
                                 hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                 hkgpTriangulatorBase::SparseEdgeDataPolicy<
                                     hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                                     hkContainerHeapAllocator>,
                                 -1, 4, 15, 0>
        Triangulator;

    struct Ring
    {
        static void operator delete(void* p, hk_size_t)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Ring));
            }
        }

        struct Segment
        {
            Edge m_edge;
            hkVector4 m_tranformed;
            Triangulator::Vertex m_projection;
        };

        hkArray<Segment> m_segments;
    };

    static Ring* createRing(Edge edge);
};

static_assert(sizeof(hkgpMesh) == 0x98, "hkgpMesh");
static_assert(sizeof(hkgpMeshBase::Vertex) == 0x60, "Vertex");
static_assert(sizeof(hkgpMeshBase::Triangle) == 0x70, "Triangle");
static_assert(sizeof(hkgpMeshInternals::Ring::Segment) == 0x40, "Segment");
static_assert(sizeof(hkgpMeshInternals::Triangulator) == 0xd00, "Triangulator");

// src: PC_PDB_2019 0x141951840
void hkgpMesh::fillHoles(const HoleFillingConfig& config)
{
    typedef hkgpMeshInternals::Triangulator Triangulator;

    const int initialTriangles = m_triangles.getSize();
    const int initialVertices = m_vertices.getSize();
    int filledRings = 0;
    int filledCorners = 0;
    hkArray<hkVector4> samplingPlanes;

    {
        // Normals over a grid on the unfolded octahedron: the projection planes tried when the hull's own plane fails.
        // Q14: the PDB lists no such local, kept for the bytes; 7564 B with it (exact), 7564 B with the number written in the loops with 2 bytes differing
        int gridSize = 8;
        const hkSimdReal cellSize = hkSimdReal::getConstant<HK_QUADREAL_INV_7>();
        for (int row = 0; row < gridSize; ++row)
        {
            hkVector4 uv;
            uv.setZero();
            uv.setComponent<1>(hkSimdReal::getConstant((hkVectorConstant)(HK_QUADREAL_0 + row)) * cellSize);
            for (int column = 0; column < gridSize; ++column)
            {
                uv.setComponent<0>(hkSimdReal::getConstant((hkVectorConstant)(HK_QUADREAL_0 + column)) * cellSize);
                hkGeometryProcessing::octahedronToNormal(uv, samplingPlanes.expandOne());
            }
        }
    }

    // Close whole boundary rings: project a ring on a plane, triangulate it there and bind the new triangles to the
    // mesh. Start over after each ring, because the mesh has changed.
    if (config.m_fillRings)
    {
        hkArray<Vertex*> vertices;
        for (bool ringFilled = true; ringFilled;)
        {
            ringFilled = false;
            for (Triangle* face = m_triangles.getFirst(); face; face = face->next())
            {
                for (int side = 0; side < 3; ++side)
                {
                    const Edge e(face, side);
                    if (e.isNaked())
                    {
                        hkgpMeshInternals::Ring* boundary = hkgpMeshInternals::createRing(e);
                        if (!boundary || boundary->m_segments.getSize() < 3)
                            continue;
                        vertices.clear();
                        for (int i = 0; i < boundary->m_segments.getSize(); ++i)
                        {
                            vertices.pushBack(boundary->m_segments[i].m_edge.start());
                        }
                        hkgpConvexHull hull;
                        hkArray<hkVector4> positions;
                        positions.setSize(vertices.getSize());
                        for (int i = 0; i < vertices.getSize(); ++i)
                        {
                            positions[i] = vertices[i]->m_position;
                        }
                        hkgpConvexHull::BuildConfig hconfig;
                        hconfig.m_allowLowerDimensions = true;
                        hull.build(positions, hconfig);
                        if (hull.getDimensions() >= 2)
                        {
                            hkVector4 plane = hull.getBestProjectionPlane();
                            for (int tryIndex = 0; !ringFilled && tryIndex < samplingPlanes.getSize() + 1; ++tryIndex)
                            {
                                Triangulator triangulator;
                                Triangulator::Insertion inserted;
                                bool valid = true;
                                triangulator.setDomainFromPlanarPoints(positions, plane, true, true, false);
                                for (int i = 0; i < vertices.getSize(); ++i)
                                {
                                    Triangulator::Vertex gridVertex;
                                    triangulator.transform(vertices[i]->m_position, gridVertex);
                                    inserted = triangulator.insertVertex(gridVertex, true);
                                    if (inserted.m_type == Triangulator::Insertion::SUCCESS)
                                        inserted.m_edge.start()->m_data = i;
                                    else
                                        valid = false;
                                }
                                hkArray<Edge> forbidenInternalEdges;
                                for (int i = 0; i < boundary->m_segments.getSize(); ++i)
                                {
                                    forbidenInternalEdges.pushBack(boundary->m_segments[i].m_edge);
                                    forbidenInternalEdges.pushBack(boundary->m_segments[i].m_edge.next());
                                    forbidenInternalEdges.pushBack(boundary->m_segments[i].m_edge.prev());

                                    Triangulator::EdgeData data(i);
                                    const Edge segmentEdge = boundary->m_segments[i].m_edge;
                                    Triangulator::Vertex gridStart, gridEnd;
                                    triangulator.transform(segmentEdge.start()->m_position, gridStart);
                                    triangulator.transform(segmentEdge.end()->m_position, gridEnd);
                                    inserted = triangulator.insertEdge(gridStart, gridEnd, true, data);
                                    if (inserted.m_type != Triangulator::Insertion::SUCCESS)
                                        valid = false;
                                }

                                if (triangulator.partition() < 2)
                                    valid = false;
                                triangulator.conformEdges();

                                // An inner edge that repeats an edge of the bordering triangles would fold the mesh: flip it, each edge once.
                                hkArray<hkUlong[2]> flipped;
                                flipped.reserve(128);
                                for (int flipPass = 0; flipPass < 1; ++flipPass)
                                {
                                    for (Triangulator::Triangle* patch = triangulator.m_mesh.m_triangles.getFirst();
                                         valid && patch; patch = patch->next())
                                    {
                                        if (patch->m_region != 1)
                                            continue;
                                        for (int i = 0; valid && i < 3; ++i)
                                        {
                                            const Triangulator::Edge innerEdge(patch, i);
                                            const Triangulator::Edge opposite = innerEdge.link();
                                            if (opposite.triangle()->m_region != 1)
                                                continue;
                                            Vertex* startVertex = vertices[(int)innerEdge.start()->m_data];
                                            Vertex* endVertex = vertices[(int)innerEdge.end()->m_data];
                                            for (int f = 0; f < forbidenInternalEdges.getSize(); ++f)
                                            {
                                                if ((forbidenInternalEdges[f].start() == startVertex
                                                     && forbidenInternalEdges[f].end() == endVertex)
                                                    || (forbidenInternalEdges[f].start() == endVertex
                                                        && forbidenInternalEdges[f].end() == startVertex))
                                                {
                                                    if (innerEdge.canFlip())
                                                    {
                                                        bool flippedBefore = false;
                                                        for (int p = 0; p < flipped.getSize(); ++p)
                                                        {
                                                            if ((flipped[p][0] == innerEdge.start()->m_data
                                                                 && flipped[p][1] == innerEdge.end()->m_data)
                                                                || (flipped[p][1] == innerEdge.start()->m_data
                                                                    && flipped[p][0] == innerEdge.end()->m_data))
                                                            {
                                                                flippedBefore = true;
                                                                break;
                                                            }
                                                        }
                                                        if (!flippedBefore)
                                                        {
                                                            hkUlong* pair = flipped.expandOne();
                                                            pair[0] = innerEdge.start()->m_data;
                                                            pair[1] = innerEdge.end()->m_data;
                                                            innerEdge.flip();
                                                            flipPass = -1;
                                                        }
                                                        else
                                                            valid = false;
                                                    }
                                                    else
                                                        valid = false;
                                                }
                                            }
                                        }
                                    }
                                }

                                const hkBool32 wrongSide = triangulator.getEdgeDataOrientation();
                                if (wrongSide)
                                    valid = false;
                                if (valid)
                                {
                                    // Q14: 64 bits wide, kept for the bytes (the library object holds it so); 7564 B with it (exact), 7548 B as an int with 3644 bytes differing
                                    const hkLong oldSize = vertices.getSize();
                                    hkArray<Edge> toBind;
                                    hkArray<Triangle*> newTriangles;
                                    for (Triangulator::Triangle* patch = triangulator.m_mesh.m_triangles.getFirst(); patch;
                                         patch = patch->next())
                                    {
                                        if (patch->m_region == 1)
                                        {
                                            Vertex* corners[3];
                                            corners[0] = vertices[(int)patch->vertex(0)->m_data];
                                            corners[1] = vertices[(int)patch->vertex(1)->m_data];
                                            corners[2] = vertices[(int)patch->vertex(2)->m_data];
                                            // A wrong side has cleared "valid" above, so the swap never runs; the library has it too.
                                            // Q14: kept for the bytes; 7564 B with it (exact), 7548 B without it with 3790 bytes differing.
                                            if (wrongSide)
                                                hkAlgorithm::swap(corners[1], corners[2]);

                                            Triangle* created = m_triangles.allocate();
                                            created->m_partId = e.triangle()->m_partId;
                                            created->link(0) = 0;
                                            created->link(1) = 0;
                                            created->link(2) = 0;
                                            created->m_material = e.triangle()->m_material;
                                            created->setVertices(corners[0], corners[1], corners[2]);
                                            setPlane(created->position(0), created->position(1),
                                                     created->position(2), created->m_plane, true);

                                            for (int i = 0; i < 3; ++i)
                                            {
                                                const Triangulator::EdgeData* data
                                                    = triangulator.getEdgeData(Triangulator::Edge(patch, i).link());
                                                if (data)
                                                {
                                                    Edge(created, i)
                                                        .bind(boundary->m_segments[(int)data->m_tags[0]].m_edge);
                                                }
                                                else
                                                {
                                                    toBind.pushBack(Edge(created, i));
                                                }
                                            }
                                            newTriangles.pushBack(created);
                                        }
                                    }
                                    bindEdgeList(toBind);
                                    if (toBind.getSize() == 0)
                                    {
                                        ++filledRings;
                                        ringFilled = true;
                                    }
                                    else
                                    {
                                        valid = false;
                                        for (int i = 0; i < newTriangles.getSize(); ++i)
                                            removeTriangle(newTriangles[i]);
                                        for (int i = (int)oldSize; i < vertices.getSize(); ++i)
                                            m_vertices.release(vertices[i]);
                                        vertices.setSize((int)oldSize);
                                    }
                                }
                                if (!valid && tryIndex)
                                {
                                    plane = samplingPlanes[tryIndex - 1];
                                }
                            }
                        }
                        delete boundary;
                        if (ringFilled)
                            break;
                    }
                }
                if (ringFilled)
                    break;
            }
        }
    }

    // Advancing front for what is left: put a triangle into the sharpest open corner, first only where both neighbors
    // face the same way.
    if (config.m_fillAFM)
    {
        for (bool again = true, sameSideOnly = true; again;)
        {
            Edge bestPair[2] = {Edge::invalid(), Edge::invalid()};
            hkSimdReal smallestAngle = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
            again = false;

            for (Triangle* face = m_triangles.getFirst(); face; face = face->next())
            {
                for (int i = 0; i < 3; ++i)
                {
                    const Edge e0(face, i);
                    if (e0.isNaked())
                    {
                        Edge e1 = e0.next();
                        while (!e1.isNaked())
                            e1 = e1.link().next();
                        if (e1.triangle() != e0.triangle())
                        {
                            const hkVector4 tip = e0.end()->m_position;
                            hkVector4 toStart = e0.start()->m_position;
                            toStart.sub(tip);
                            hkVector4 toEnd = e1.end()->m_position;
                            toEnd.sub(tip);
                            hkVector4 normal;
                            normal.setCross(toStart, toEnd);
                            if (!sameSideOnly
                                || (normal.dot<3>(e0.triangle()->m_plane).isGreaterZero()
                                    && normal.dot<3>(e1.triangle()->m_plane).isGreaterZero()))
                            {
                                if (toStart.normalizeIfNotZero<3>() && toEnd.normalizeIfNotZero<3>())
                                {
                                    const hkSimdReal openAngle = hkVector4Util::aCos(toStart.dot<3>(toEnd));
                                    if (openAngle < smallestAngle)
                                    {
                                        bestPair[0] = e0;
                                        bestPair[1] = e1;
                                        smallestAngle = openAngle;
                                    }
                                }
                            }
                        }
                    }
                }
            }

            if (bestPair[0].isValid())
            {
                Vertex* sharedVertex = bestPair[0].end();
                Vertex* outerVertices[] = {bestPair[0].start(), bestPair[1].end()};
                Edge front = bestPair[0];
                Triangle* added = m_triangles.allocate();
                added->m_partId = front.triangle()->m_partId;
                added->link(0) = 0;
                added->link(1) = 0;
                added->link(2) = 0;
                added->m_material = front.triangle()->m_material;
                added->setVertices(sharedVertex, outerVertices[0], outerVertices[1]);
                setPlane(added->position(0), added->position(1), added->position(2), added->m_plane, true);
                front.bind(Edge(added, 0));
                front = Edge(added, 2);
                front.bind(bestPair[1]);

                ++filledCorners;
                again = true;
                sameSideOnly = true;
            }
            else if (sameSideOnly)
            {
                again = true;
                sameSideOnly = false;
            }
        }
    }

    m_hasPerVertexNormals = false;
    // The three reports are the library's report macro written out, with its do / while (0).
    // Q14: kept for the bytes; 7564 B with it (exact), 7550 B as plain blocks with 3814 bytes differing.
    do
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << "HOLE FILLING STATS:";
        hkError::messageReport(-1, reportBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 0xadd);
    } while (0);
    do
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << "\tCreated: " << (m_triangles.getSize() - initialTriangles) << " triangles and "
             << (m_vertices.getSize() - initialVertices) << " vertices";
        hkError::messageReport(-1, reportBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 0xade);
    } while (0);
    do
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << "\tRings: " << filledRings << " AFM: " << filledCorners;
        hkError::messageReport(-1, reportBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 0xadf);
    } while (0);
}
}   // namespace ns_hkgpMesh_fillHoles
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma pop_macro("TRIANGULATOR_HDR")
#pragma pop_macro("TRIANGULATOR_TYP")

// @f4 0x141955440  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:3116
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpMesh_extractAllLoops {
// hkgpMesh::extractAllLoops  // src: PC_PDB_2019 0x141955440
// Written after the Havok 2014.1.0 SDK: hkgpMesh has no shipped header, so the body follows the SDK's own compiled
// hkInternal.lib (statement order, calls and variable names of its debug build); the topology and mesh base types are
// the shapes of the SDK's hkgpTopology.h and hkgpAbstractMesh.h.
// Collects the boundary edges (the edges with no neighbouring triangle) of the triangles of one part (or of all parts when
// partId is -1) into loops of one edge each, joins loops whose end vertex is the next loop's start vertex until nothing
// can be joined, moves the loop with the largest surface measure to the front and appends all loops to the caller's
// array. Returns the number of loops.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h (the uid helpers and Edge); a
// private stand-in until include/ has the class
struct hkgpTopology
{
	typedef hkUlong Uid;

	template <typename TPointee>
	static inline void ulong2uid(hkUlong uid, TPointee*& t, hkUint32& i)
	{
		i = (hkUint32)(uid & 3);
		uid = hkClearBits(uid, 3);
		t = (TPointee*)uid;
	}

	template <typename TPointee>
	static inline void unpackUid(Uid uid, TPointee*& t, hkUint32& i)
	{
		ulong2uid(uid, t, i);
	}

	template <typename TEdge, typename TVert, typename TTri, typename TVertRef>
	struct Edge
	{
		typedef TVertRef tMVertex;
		typedef TTri tTriangle;

		Edge() {}
		Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
		Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

		static unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }

		TEdge link() const { return TEdge(m_triangle->link(m_index)); }
		tMVertex& start() const { return m_triangle->vertex(m_index); }
		tMVertex& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
		bool isValid() const { return m_triangle != 0; }
		bool isNaked() const { return !link().isValid(); }

		tTriangle* m_triangle;
		unsigned m_index;
	};
};

// src: PDB 1.10.155 (class, struct and member names, layouts; gaps named by their offset); private stand-ins until
// include/ has the classes
struct hkgpMeshBase
{
	// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (List::Item,
	// Vertex)
	struct Vertex
	{
		Vertex* m_next;
		Vertex* m_prev;
		hkVector4f m_source;
		hkVector4f m_position;
		hkVector4f m_normal;
		hkVector4f m_data;
		int m_refs;
		int m_tag;
		unsigned char unknown058[0x8];
	};

	// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (List::Item,
	// Triangle)
	struct Triangle
	{
		Triangle* next() const { return m_next; }
		Vertex* vertex(int i) const { return m_vertices[i]; }
		Vertex*& vertex(int i) { return m_vertices[i]; }
		hkUlong link(int i) const { return m_links[i]; }

		Triangle* m_next;
		Triangle* m_prev;
		Vertex* m_vertices[3];
		hkUlong m_links[3];
		hkVector4f m_plane;
		int m_partId;
		int m_planeId;
		int m_material;
		hkUlong m_tag;
		hkUlong m_leafIdx;
	};

	// src: PDB 1.10.155 (base, constructors, parameter names)
	struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
	{
		Edge() {}
		Edge(hkUlong id) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(id) {}
		Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, e) {}
	};
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (List, hkgpAbstractMesh)
struct hkgpAbstractMeshDefinitions
{
	template <typename TItem>
	struct List
	{
		TItem* getFirst() const { return m_used; }

		unsigned char unknown000[0x8];
		TItem* m_used;
		int m_numUsed;
		unsigned int m_uid;
	};
};

// src: PDB 1.10.155 (the class template from its instance, base, virtual slots, the size, 0x40, gaps named by their offset)
template <typename TEdge, typename TVert, typename TTri, typename TMeshAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
	public:

		virtual ~hkgpAbstractMesh();
		virtual void reset();

	protected:

		unsigned char unknown010[0x18];
		hkgpAbstractMeshDefinitions::List<TTri> m_triangles;
};

// src: PDB 1.10.155 (base, constructor, the method extractAllLoops, parameter names, the size, 0x98, gaps named by their offset)
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
	public:

		hkgpMesh();

		int extractAllLoops(hkArray<hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>*, hkContainerHeapAllocator>& loops, int partId) const;

	protected:

		unsigned char unknown040[0x58];
};

namespace hkAlgorithm
{
	// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h; a private stand-in until include/ has it
	template <typename TSwap>
	inline void swap(TSwap& x, TSwap& y)
	{
		TSwap t(x);
		x = y;
		y = t;
	}
}

namespace hkAabbUtil
{
	// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb/hkAabbUtil.h (calcAabb)
	void calcAabb(const hkVector4f* vertices, int numVertices, hkAabb& aabbOut);
}

// src: Havok 2014.1.0 SDK, hkInternal.lib (hkgpMesh.obj; its symbol records): the file-static loop measure, not named by
// the shared map; the game calls it from here and keeps it at its own address
// @f4-second-body 0x1419572c0
hkSimdFloat32 getLoopSurfaceArea(const hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& loop)
{
	if (loop.getSize() != 0)
	{
		hkArray<hkVector4f, hkContainerHeapAllocator> vertices;
		vertices.reserve(loop.getSize() * 2);
		for (int i = 0; i < loop.getSize(); i++)
		{
			// Q14: startPos and endPos are not in the PDB; binding the two positions to references first is the form that
			// matches (pushing them straight from the edge does not)
			const hkVector4f& startPos = loop[i].start()->m_position;
			vertices.pushBack(startPos);
			const hkVector4f& endPos = loop[i].end()->m_position;
			vertices.pushBack(endPos);
		}

		hkAabb aabb;
		hkAabbUtil::calcAabb(vertices.begin(), vertices.getSize(), aabb);

		hkVector4f lengths;
		lengths.setSub(aabb.m_max, aabb.m_min);
		return lengths.horizontalAdd<3>();
	}
	return hkSimdReal::getConstant<HK_QUADREAL_0>();
}

int hkgpMesh::extractAllLoops(hkArray<hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>*, hkContainerHeapAllocator>& loops, int partId) const
{
	hkArray<hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>*, hkContainerHeapAllocator> newLoops;

	for (hkgpMeshBase::Triangle* t = m_triangles.getFirst(); t; t = t->next())
	{
		if (partId == -1 || t->m_partId == partId)
		{
			for (int i = 0; i < 3; i++)
			{
				hkgpMeshBase::Edge e(t, i);
				if (e.isNaked())
				{
					hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>* loop = new hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>();
					loop->pushBack(e);
					newLoops.pushBack(loop);
				}
			}
		}
	}

	if (newLoops.getSize() == 0)
	{
		return 0;
	}

	for (int changed = 0; changed < 1; changed++)
	{
		for (int i = 0; i < newLoops.getSize(); i++)
		{
			for (int j = i + 1; j < newLoops.getSize(); j++)
			{
				hkgpMeshBase::Vertex* endPointsI[2] = { newLoops[i]->begin()->start(), newLoops[i]->back().end() };
				if (endPointsI[0] == endPointsI[1])
				{
					continue;
				}

				hkgpMeshBase::Vertex* endPointsJ[2] = { newLoops[j]->begin()->start(), newLoops[j]->back().end() };
				if (endPointsJ[0] == endPointsJ[1])
				{
					continue;
				}

				if (endPointsJ[0] == endPointsI[1])
				{
					newLoops[i]->append(newLoops[j]->begin(), newLoops[j]->getSize());
					delete newLoops[j];
					newLoops.removeAt(j--);
					changed = -1;
				}
				else if (endPointsI[0] == endPointsJ[1])
				{
					newLoops[j]->append(newLoops[i]->begin(), newLoops[i]->getSize());
					hkAlgorithm::swap(newLoops[i], newLoops[j]);
					delete newLoops[j];
					newLoops.removeAt(j--);
					changed = -1;
				}
			}
		}
	}

	int outerLoop = 0;
	hkSimdFloat32 outerArea = getLoopSurfaceArea(*newLoops[0]);
	for (int i = 1; i < newLoops.getSize(); i++)
	{
		hkSimdFloat32 area = getLoopSurfaceArea(*newLoops[i]);
		if (area.isGreater(outerArea))
		{
			outerLoop = i;
			outerArea = area;
		}
	}
	if (outerLoop)
	{
		hkAlgorithm::swap(newLoops[0], newLoops[outerLoop]);
	}

	loops.append(newLoops.begin(), newLoops.getSize());
	return newLoops.getSize();
}
}   // namespace ns_hkgpMesh_extractAllLoops
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141955f90  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:3193
namespace ns_hkgpMesh_simplifyPlanes {
namespace hkgpTopology {
__forceinline int nextIndex(int i) { return (9 >> (i << 1)) & 3; }
__forceinline unsigned prevIndex(unsigned i) { return (18 >> (i << 1)) & 3; }

template <class EDGE, class VERTEX, class TRIANGLE, class VERTEXPTR>
struct Edge {
    __forceinline Edge() {}
    __forceinline Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}
    // Q14: index assigned before triangle
    __forceinline Edge(hkUlong uid) { m_index = (int)(uid & 3); m_triangle = (TRIANGLE*)(uid & ~(hkUlong)3); }

    __forceinline hkUlong uid() const { return (hkUlong)m_triangle + (hkUint32)m_index; }
    __forceinline bool isValid() const { return m_triangle != 0; }
    __forceinline bool operator!=(const Edge& e) const { return uid() != e.uid(); }

    __forceinline VERTEXPTR start() const { return m_triangle->vertex(m_index); }
    __forceinline VERTEXPTR end() const { return m_triangle->vertex(nextIndex(m_index)); }
    __forceinline VERTEXPTR apex() const { return prev().start(); }

    __forceinline Edge next() const { return Edge(m_triangle, nextIndex(m_index)); }
    __forceinline Edge prev() const { return Edge(m_triangle, prevIndex(m_index)); }
    __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
    __forceinline bool isNaked() const { return !link().isValid(); }
    __forceinline Edge turnCw() const { return link().next(); }
    __forceinline Edge turnCcw() const { return prev().link(); }

    template <class FNC>
    __forceinline bool applyFan(FNC& fnc) const
    {
        Edge base(m_triangle, m_index);
        Edge curr = base;
        do {
            if (!fnc(curr))
                return false;
            curr = curr.turnCcw();
        } while (curr.isValid() && curr != base);
        if (!curr.isValid()) {
            curr = base.turnCw();
            while (curr.isValid()) {
                if (!fnc(curr))
                    return false;
                curr = curr.turnCw();
            }
        }
        return true;
    }

    TRIANGLE* m_triangle;
    int m_index;
};
}

class hkgpMeshBase
{
public:
    struct Vertex
    {
        Vertex* m_prev;
        Vertex* m_next;
        hkUint64 unk10;
        hkUint64 unk18;
        hkVector4f m_position;
    };

    struct Triangle
    {
        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkUlong link(int i) const { return m_links[i]; }

        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        hkVector4f m_plane;
        int m_material;
        int m_planeId;
    };

    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, int i) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, i) {}
        __forceinline Edge(const hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>& e) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(e) {}
    };
};

template <class T>
struct hkgpMeshList
{
    __forceinline T* getFirst() const { return m_used; }
    __forceinline int getSize() const { return m_numUsed; }

    void* m_allocator;
    T* m_used;
    int m_numUsed;
};

template <class EdgeType, class VertexType, class TriangleType, class Allocator>
class hkgpAbstractMesh
{
public:
    static __forceinline bool isOrdered(const VertexType* a, const VertexType* b)
    {
        for (int i = 0; i < 3; ++i)
        {
            if (a->m_position(i) < b->m_position(i)) return true;
            if (a->m_position(i) > b->m_position(i)) return false;
        }
        return true;
    }

    struct EdgeIterator
    {
        __forceinline EdgeIterator(const EdgeType& e) : m_edge(e)
        {
            if (m_edge.isValid() && !isOrdered(m_edge.start(), m_edge.end()) && !m_edge.isNaked())
                next();
        }
        __forceinline operator const void*() const { return m_edge.isValid() ? this : 0; }
        __forceinline const EdgeType& operator()() const { return m_edge; }
        __forceinline void operator++() { if (m_edge.isValid()) next(); }

    private:
        void next();

    public:

        EdgeType m_edge;
    };

    __forceinline EdgeIterator getEdgeIterator() const { return EdgeIterator(EdgeType(m_triangles.getFirst(), 0)); }

    void* m_vtable;
    hkUint32 m_memSizeAndRefCount;
    hkgpMeshList<VertexType> m_vertices;
    hkgpMeshList<TriangleType> m_triangles;
};

// Q14: stand-in body of the same-unit iterator step, defined so the caller sees what it touches
template <class EdgeType, class VertexType, class TriangleType, class Allocator>
void hkgpAbstractMesh<EdgeType, VertexType, TriangleType, Allocator>::EdgeIterator::next()
{
    if (!m_edge.isValid())
        return;
    for (;;)
    {
        m_edge = EdgeType(m_edge.m_triangle, hkgpTopology::nextIndex(m_edge.m_index));
        if (m_edge.m_index == 0)
        {
            m_edge = EdgeType(m_edge.m_triangle->m_next, 0);
            if (!m_edge.isValid())
                return;
        }
        if (isOrdered(m_edge.start(), m_edge.end()) || m_edge.isNaked())
            return;
    }
}

class hkgpConvexHull;
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
    typedef hkgpMeshBase::Edge Edge;
    typedef hkgpMeshBase::Triangle Triangle;

    void collapseEdge(Edge edge, bool report);
    void simplifyPlanes(bool report);

    const void* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f> m_randSamples;
    hkArray<hkVector4f> m_planes;
    hkArray<hkgpMeshBase::Triangle*> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    hkReal m_epsMinEdgeSqLength;
    hkReal m_epsMinTwiceTriangleArea;
};

struct FanCollector
{
    __forceinline FanCollector(hkArray<hkgpMesh::Edge>& fan) : m_fan(fan) {}
    template <class E>
    __forceinline bool operator()(const E& e)
    {
        m_fan.pushBack(e);
        return true;
    }

    hkArray<hkgpMesh::Edge>& m_fan;
};

// src: PC_PDB_2019 0x141955f90
void hkgpMesh::simplifyPlanes(bool report)
{
    const int numTriangles = m_triangles.getSize();
    for (int pass = 0; pass < 1; ++pass)
    {
        for (EdgeIterator i = getEdgeIterator(); i; ++i)
        {
            const Edge e = i();
            if (!e.isNaked())
            {
                hkInplaceArray<Edge, 16> fan;
                FanCollector collector(fan);
                e.applyFan(collector);

                const bool crease = e.m_triangle->m_planeId != e.link().m_triangle->m_planeId;
                int numPlanes;
                {
                    hkPointerMap<int, int> planes;
                    planes.reserve(16);
                    for (int k = 0; k < fan.getSize(); ++k)
                    {
                        if (!planes.getWithDefault(fan[k].m_triangle->m_planeId, 0))
                            planes.insert(fan[k].m_triangle->m_planeId, 1);
                    }
                    numPlanes = planes.getSize();
                }

                bool canCollapse = crease ? numPlanes == 2 : numPlanes == 1;
                // Q14: fan size read once for the boundary scan only
                const int numFan = fan.getSize();
                for (int k = 0; k < numFan; ++k)
                {
                    if (fan[k].isNaked() || fan[k].next().isNaked())
                    {
                        canCollapse = false;
                        break;
                    }
                }
                if (canCollapse)
                {
                    const Triangle* t0 = e.m_triangle;
                    const Triangle* t1 = e.link().m_triangle;
                    const hkVector4f p = e.end()->m_position;
                    for (int k = 0; k < fan.getSize(); ++k)
                    {
                        const Triangle* t = fan[k].m_triangle;
                        if (t == t0 || t == t1)
                            continue;
                        const Edge opposite = fan[k].next();
                        hkVector4f e0; e0.setSub(opposite.start()->m_position, p);
                        hkVector4f e1; e1.setSub(opposite.end()->m_position, p);
                        hkVector4f plane; plane.setCross(e0, e1);
                        plane.setPlaneConstant(p);
                        if (plane.dot<3>(m_planes[t->m_planeId]).isLessEqual(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
                        {
                            canCollapse = false;
                            break;
                        }
                    }
                    if (canCollapse)
                    {
                        while (i && (i().m_triangle == t0 || i().m_triangle == t1))
                            ++i;
                        collapseEdge(e, false);
                        pass = -1;
                    }
                }
            }
        }
    }
    if (report && numTriangles != m_triangles.getSize())
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << "Planes simplify: " << numTriangles << " => " << m_triangles.getSize();
        hkError::messageReport(-1, reportBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 3238);
    }
}
}   // namespace ns_hkgpMesh_simplifyPlanes

// @f4 0x141956ab0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:3310
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpMesh_simplifyQEM {
#define g_vectorfConstants g_vectorfConstants_2

extern unsigned hkgpTopology_Edge_local_static_guard_hkgpMeshBase;
namespace hkgpMeshBase {
struct MeshVertex {
  MeshVertex *previous, *next;
  hkVector4f m_source;
  hkVector4f m_position, m_normal, m_data;
};
struct Triangle {
  Triangle *previous, *next;
  MeshVertex *m_vertices[3];
  hkUlong m_links[3];
};
struct Edge {
  Triangle *m_triangle;
  int m_index;
  MeshVertex *start() const { return m_triangle->m_vertices[m_index]; }
  MeshVertex *end() const {
    return m_triangle->m_vertices[(9LL >> (2 * m_index)) & 3];
  }
  bool isBound() const {
    return (m_triangle->m_links[m_index] & ~hkUlong(3)) != 0;
  }
  bool skip() const {
    if (!m_triangle)
      return false;
    MeshVertex *left = start(), *right = end();
    for (unsigned i = 0; int(i) < 3; ++i) {
      float a = left->m_position(i), b = right->m_position(i);
      if (a < b)
        return false;
      if (a > b)
        return true;
    }
    return false;
  }
};
} // namespace hkgpMeshBase
extern hkgpMeshBase::Edge hkgpTopology_Edge_e_hkgpMeshBase;
extern void hkgpAbstractMesh_EdgeIterator_next_hkgpMeshBase(void *);
struct MeshEdgeIterator : hkgpMeshBase::Edge {
  MeshEdgeIterator(hkgpMeshBase::Edge e) {
    static_cast<hkgpMeshBase::Edge &>(*this) = e;
    if (skip() && isBound())
      hkgpAbstractMesh_EdgeIterator_next_hkgpMeshBase(this);
  }
  operator const void *() const { return m_triangle ? this : 0; }
  void advance() {
    if (m_triangle)
      hkgpAbstractMesh_EdgeIterator_next_hkgpMeshBase(this);
  }
};
class hkgpMesh {
  char vertexListAndAllocator[48];
  hkgpMeshBase::Triangle *m_firstTriangle;

public:
  void simplifyQEM(int, float);
  void collapseEdge(hkgpMeshBase::Edge, bool);
};
// src: PC_PDB_2019 0x141956ab0
void hkgpMesh::simplifyQEM(int numTriangleToRemove, float maxCost) {
  int lastProgress = -1;
  for (int i = 0; i < numTriangleToRemove; ++i) {
    hkSimdFloat32 cost = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    if (!(hkgpTopology_Edge_local_static_guard_hkgpMeshBase & 1)) {
      hkgpTopology_Edge_local_static_guard_hkgpMeshBase |= 1;
      hkgpTopology_Edge_e_hkgpMeshBase.m_triangle = 0;
      hkgpTopology_Edge_e_hkgpMeshBase.m_index = 0;
    }
    hkgpMeshBase::Edge best = hkgpTopology_Edge_e_hkgpMeshBase;
    int progress = i * 100 / numTriangleToRemove;
    if (progress != lastProgress) {
      lastProgress = progress;
      char reportBuf[512];
      hkErrStream ostr(reportBuf, 512);
      ostr << "Progress: " << progress << " %";
      hkError::messageReport(-1, reportBuf,
                             "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 3321);
    }
    hkgpMeshBase::Edge first = {m_firstTriangle, 0};
    for (MeshEdgeIterator e(first); e; e.advance()) {
      if (e.isBound()) {
        const hkVector4f &endData = e.end()->m_data;
        const hkVector4f &startData = e.start()->m_data;
        hkSimdFloat32 sum =
            startData.getComponent<0>() + endData.getComponent<0>();
        if (sum.isLess(cost)) {
          cost = sum;
          best = e;
        }
      }
    }
    if (!best.m_triangle || !cost.isLess(hkSimdFloat32::fromFloat(maxCost)))
      break;
    best.end()->m_data.setComponent<0>(cost);
    best.start()->m_data.setComponent<0>(cost);
    hkgpMeshBase::MeshVertex *a = best.end(), *b = best.start();
    a->m_position.setInterpolate(
        a->m_position, b->m_position,
        hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    collapseEdge(best, false);
  }
}
}   // namespace ns_hkgpMesh_simplifyQEM
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141956da0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:3355
namespace ns_hkgpMesh_applyLaplacianSmoothing {


namespace hkgpTopology {
__forceinline unsigned nextIndex(unsigned i) { return (9 >> (i << 1)) & 3; }
__forceinline unsigned prevIndex(unsigned i) { return (18 >> (i << 1)) & 3; }

template <class EDGE, class VERTEX, class TRIANGLE, class VERTEXPTR>
struct Edge {
    __forceinline Edge() {}
    __forceinline Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}
    // Q14: index assigned before triangle
    __forceinline Edge(hkUlong uid) { m_index = (int)(uid & 3); m_triangle = (TRIANGLE*)(uid & ~(hkUlong)3); }

    __forceinline hkUlong uid() const { return (hkUlong)m_triangle + (hkUint32)m_index; }
    __forceinline bool isValid() const { return m_triangle != 0; }
    __forceinline bool operator!=(const Edge& e) const { return uid() != e.uid(); }

    __forceinline VERTEXPTR start() const { return m_triangle->vertex(m_index); }
    __forceinline VERTEXPTR end() const { return next().start(); }
    __forceinline VERTEXPTR apex() const { return prev().start(); }

    __forceinline Edge next() const { return Edge(m_triangle, nextIndex(m_index)); }
    __forceinline Edge prev() const { return Edge(m_triangle, prevIndex(m_index)); }
    __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
    __forceinline bool isNaked() const { return !link().isValid(); }
    __forceinline Edge turnCw() const { return link().next(); }
    __forceinline Edge turnCcw() const { return prev().link(); }

    template <class FNC>
    __forceinline bool applyFan(FNC& fnc) const
    {
        Edge base(m_triangle, m_index);
        Edge curr = base;
        do {
            if (!fnc(curr))
                return false;
            curr = curr.turnCcw();
        } while (curr.isValid() && curr != base);
        if (!curr.isValid()) {
            curr = base.turnCw();
            while (curr.isValid()) {
                if (!fnc(curr))
                    return false;
                curr = curr.turnCw();
            }
        }
        return true;
    }

    TRIANGLE* m_triangle;
    int m_index;
};
}

class hkgpMeshBase
{
public:
    struct Vertex
    {
        Vertex* m_prev;
        Vertex* m_next;
        hkUint64 unk10;
        hkUint64 unk18;
        hkVector4f m_position;
    };

    struct Triangle
    {
        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkUlong link(int i) const { return m_links[i]; }

        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
    };

    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, int i) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, i) {}
        __forceinline Edge(const hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>& e) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(e) {}
    };
};

template <class T>
struct hkgpMeshList
{
    __forceinline T* getFirst() const { return m_used; }

    void* m_allocator;
    T* m_used;
    int m_numUsed;
};

template <class EdgeType, class VertexType, class TriangleType, class Allocator>
class hkgpAbstractMesh
{
public:
    static __forceinline bool isOrdered(const VertexType* a, const VertexType* b)
    {
        for (int i = 0; i < 3; ++i)
        {
            if (a->m_position(i) < b->m_position(i)) return true;
            if (a->m_position(i) > b->m_position(i)) return false;
        }
        return true;
    }

    struct EdgeIterator
    {
        __forceinline EdgeIterator(const EdgeType& e) : m_edge(e)
        {
            if (m_edge.isValid() && !isOrdered(m_edge.start(), m_edge.end()) && !m_edge.isNaked())
                next();
        }
        __forceinline operator const void*() const { return m_edge.isValid() ? this : 0; }
        __forceinline const EdgeType& operator()() const { return m_edge; }
        __forceinline void operator++() { if (m_edge.isValid()) next(); }

    private:
        void next();

    public:

        EdgeType m_edge;
    };

    __forceinline EdgeIterator getEdgeIterator() const { return EdgeIterator(EdgeType(m_triangles.getFirst(), 0)); }

    void* m_vtable;
    hkUint32 m_memSizeAndRefCount;
    hkgpMeshList<VertexType> m_vertices;
    hkgpMeshList<TriangleType> m_triangles;
};

// Q14: stand-in body of the same-unit iterator step, defined so the caller sees what it touches
template <class EdgeType, class VertexType, class TriangleType, class Allocator>
void hkgpAbstractMesh<EdgeType, VertexType, TriangleType, Allocator>::EdgeIterator::next()
{
    if (!m_edge.isValid())
        return;
    for (;;)
    {
        m_edge = EdgeType(m_edge.m_triangle, hkgpTopology::nextIndex(m_edge.m_index));
        if (m_edge.m_index == 0)
        {
            m_edge = EdgeType(m_edge.m_triangle->m_next, 0);
            if (!m_edge.isValid())
                return;
        }
        if (isOrdered(m_edge.start(), m_edge.end()) || m_edge.isNaked())
            return;
    }
}

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
    typedef hkgpMeshBase::Edge Edge;
    typedef hkgpMeshBase::Triangle Triangle;
    static __forceinline hkVector4f triangleMedian(const Triangle* t)
    {
        return hkGeometryProcessing::computeMedian(t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position);
    }
    static __forceinline hkSimdFloat32 triangleArea(const Triangle* t)
    {
        hkVector4f e0; e0.setSub(t->vertex(1)->m_position, t->vertex(0)->m_position);
        hkVector4f e1; e1.setSub(t->vertex(2)->m_position, t->vertex(0)->m_position);
        hkVector4f n; n.setCross(e0, e1);
        return n.length<3>();
    }
    void applyLaplacianSmoothing(float iterations);
};

struct FanCollector
{
    __forceinline FanCollector(hkArray<hkgpMesh::Edge>& fan) : m_fan(fan) {}
    template <class E>
    __forceinline bool operator()(const E& e)
    {
        m_fan.pushBack(e);
        return true;
    }

    hkArray<hkgpMesh::Edge>& m_fan;
};

// src: PC_PDB_2019 0x141956da0
void hkgpMesh::applyLaplacianSmoothing(float iterations)
{
    hkSimdFloat32 its; its.setFromFloat(iterations);
    while (its.isGreaterZero())
    {
        hkSimdFloat32 c; c.setMin(its, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        for (EdgeIterator i = getEdgeIterator(); i; ++i)
        {
            hkInplaceArray<Edge, 16> fan;
            FanCollector collector(fan);
            i().applyFan(collector);
            bool boundary = false;
            // Q14: fan size read once for the boundary scan
            const int numFan = fan.getSize();
            for (int k = 0; k < numFan; ++k)
            {
                if (fan[k].isNaked() || fan[k].next().isNaked())
                {
                    boundary = true;
                    break;
                }
            }
            if (!boundary)
            {
                hkVector4f sumPos; sumPos.setZero();
                hkSimdFloat32 sumW; sumW.setZero();
                for (int k = 0; k < fan.getSize(); ++k)
                {
                    // Q14: median declared then assigned
                    hkVector4f median; median = triangleMedian(fan[k].m_triangle);
                    const hkSimdFloat32 area = triangleArea(fan[k].m_triangle);
                    sumPos.addMul(median, area);
                    sumW.add(area);
                }
                if (sumW.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
                {
                    sumPos.mul(sumW.reciprocal());
                    hkVector4f& p = i().start()->m_position;
                    p.setInterpolate(p, sumPos, c);
                }
            }
        }
        its.sub(hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
}
}   // namespace ns_hkgpMesh_applyLaplacianSmoothing

// @f4 0x141975e50  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:280
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpMeshInternals_ConcaveEdgeJob_run {
// src: PC_PDB_2019 0x141975e50
// layouts: PDB facts (hklayout), reduced to the types this function touches
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkAabb;
class hkgpConvexHullImpl;
struct hkgpMeshBase
{
    struct Triangle;
    struct Edge
    {
        Triangle* m_triangle;
        unsigned int m_index;
        Edge() : m_triangle(0), m_index(0) {}
    };
};
extern hkgpMeshBase::Edge hkgpTopology_Edge_e_hkgpMeshBase;
extern unsigned hkgpTopology_Edge_local_static_guard_hkgpMeshBase;
static __forceinline const hkgpMeshBase::Edge& defaultEdge()
{
    if (!(hkgpTopology_Edge_local_static_guard_hkgpMeshBase & 1))
    {
        hkgpTopology_Edge_local_static_guard_hkgpMeshBase |= 1;
        hkgpTopology_Edge_e_hkgpMeshBase.m_triangle = 0;
        hkgpTopology_Edge_e_hkgpMeshBase.m_index = 0;
    }
    return hkgpTopology_Edge_e_hkgpMeshBase;
}
class hkgpMesh : public hkReferencedObject
{
public:
    class IConvexOverlap
    {
    public:
        class IConvexShape
        {
        public:
            virtual ~IConvexShape() {}
            virtual hkAabb getBoundingBox() const = 0;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const = 0;
        };
        virtual ~IConvexOverlap();
    };
    struct Location
    {
        struct Region
        {
            enum eType { UNKNOWN };
            eType m_type;
            hkgpMeshBase::Edge m_feature;
            Region() : m_type(UNKNOWN), m_feature(defaultEdge()) {}
        };
        hkVector4f m_normal, m_pseudoNormal, m_coordinates, m_projection;
        hkSimdFloat32 m_squaredDistance, m_inside;
        Region m_region;
        hkSimdFloat32 getSignedDistance() const
        {
            hkSimdFloat32 d = m_squaredDistance.sqrt();
            d.mul(m_inside);
            return d;
        }
        Location() : m_region()
        {
            m_normal.setZero();
            m_pseudoNormal.setZero();
            m_coordinates.setZero();
            m_squaredDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
        }
    };
    struct ExternShape : public IConvexOverlap::IConvexShape
    {
        const hkVector4f* m_vertices;
        int m_numVertices;
        ExternShape(const hkVector4f* v, int n) : m_vertices(v), m_numVertices(n) {}
        virtual hkAabb getBoundingBox() const;
        virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& out) const;
    };
    hkgpConvexHull* getConvexHull() const;
    bool computeOffsetPoint(const hkSimdFloat32& a, const hkVector4f& b, hkVector4f& c, int d, bool e) const;
    void locate(const hkVector4f& p, Location& l, hkBool b) const;
    bool checkOverlap(IConvexOverlap::IConvexShape* s, float m, bool b) const;
    char m_pad[0x30];
    const hkgpMesh::IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f,hkContainerHeapAllocator> m_randSamples;
    hkArray<hkVector4f,hkContainerHeapAllocator> m_planes;
    hkArray<hkgpMeshBase::Triangle*,hkContainerHeapAllocator> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};
struct hkgpMeshInternals : public hkgpMesh
{
    struct Segment
    {
        hkVector4f m_vertices[2];
        hkVector4f m_normals[2];
        hkVector4f m_offsets[2];
        hkSimdFloat32 m_offsetsValues[2];
        bool m_valid[2];
        bool m_planar;
        int m_depth;
    };
    struct ConcaveEdgeJob
    {
        void run();
        const hkgpMesh* m_mesh;
        hkArray<hkgpMeshInternals::Segment,hkContainerHeapAllocator> m_segments;
        hkArray<hkVector4f,hkContainerHeapAllocator> m_edges;
    };
};

static_assert(sizeof(hkgpMesh::Location) == 128 && sizeof(hkgpMesh::ExternShape) == 24, "mesh queries");
static_assert(sizeof(hkgpMeshInternals::Segment) == 144 && sizeof(hkgpMeshInternals::ConcaveEdgeJob) == 40, "segment job");

void hkgpMeshInternals::ConcaveEdgeJob::run()
{
    const hkgpConvexHull* hull = m_mesh->getConvexHull();
    if (!m_segments.getSize()) return;
    for (int i = 0; i < m_segments.getSize(); ++i)
    {
        Segment& s = m_segments[i];
        for (int j = 0; j < 2; ++j)
        {
            s.m_offsets[j] = s.m_vertices[j];
            s.m_valid[j] = m_mesh->computeOffsetPoint(s.m_offsetsValues[j], s.m_normals[j], s.m_offsets[j], 8, true);
        }
    }
    do
    {
        Segment s = m_segments.back();
        m_segments.popBack();
        if (s.m_valid[0] && s.m_valid[1])
        {
            hkVector4f m;
            m.setInterpolate(s.m_offsets[0], s.m_offsets[1], hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            bool inside = true;
            if (hull) inside = bool(hull->isPointInside(m, true, 0.0f));
            if (!inside)
                continue;
            hkSimdFloat32 mf;
            mf.setAdd(s.m_offsetsValues[0], s.m_offsetsValues[1]);
            mf.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            hkSimdFloat32 thr; thr.setFromFloat(0.99f); thr.mul(mf);
            bool skip;
            {
                hkgpMesh::Location l;
                m_mesh->locate(m, l, true);
                hkSimdFloat32 twice; twice.setAdd(mf, mf);
                skip = !(l.getSignedDistance().isGreater(thr) && l.getSignedDistance().isLess(twice));
            }
            if (!skip)
            {
                hkVector4f vtx[4] = {s.m_vertices[0], s.m_vertices[1], s.m_offsets[0], s.m_offsets[1]};
                hkgpMesh::ExternShape es(vtx, 4);
                hkSimdFloat32 neg; neg.setZero(); neg.sub(mf);
                if (!m_mesh->checkOverlap(&es, neg.getReal() * 0.01f, true))
                {
                    m_edges.append(s.m_offsets, 2);
                    continue;
                }
            }
        }
        if (s.m_depth < 5)
        {
            hkVector4f mn;
            hkSimdFloat32 mf;
            hkVector4f mv;
            mv.setInterpolate(s.m_vertices[0], s.m_vertices[1], hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            mn.setInterpolate(s.m_normals[0], s.m_normals[1], hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            mf.setAdd(s.m_offsetsValues[0], s.m_offsetsValues[1]);
            mf.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
            if (mn.normalize3IfNotZero() == HK_SUCCESS)
            {
                hkVector4f mo(mv);
                const hkSimdFloat32 midpointDistance = mf;
                const hkVector4f midpointNormal = mn;
                bool mp = m_mesh->computeOffsetPoint(mf, mn, mo, 8, true);
                Segment& a = m_segments.expandOne();
                a = s;
                a.m_vertices[1] = mv; a.m_normals[1] = midpointNormal; a.m_offsets[1] = mo; a.m_offsetsValues[1] = midpointDistance; a.m_valid[1] = mp; a.m_depth++;
                Segment& b = m_segments.expandOne();
                b = s;
                b.m_vertices[0] = mv; b.m_normals[0] = midpointNormal; b.m_offsets[0] = mo; b.m_offsetsValues[0] = midpointDistance; b.m_valid[0] = mp; b.m_depth++;
            }
        }
    } while (m_segments.getSize());
}
}   // namespace ns_hkgpMeshInternals_ConcaveEdgeJob_run
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
