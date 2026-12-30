// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include "types/hkgpConvexHull.h"
#include "types/hkGeometry.h"
#include "types/hkGeometryProcessing.h"

// @f4 0x1419474c0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:450
namespace ns_hkgpMesh_Location_Region_hasCommonSuperset {
// src: PC_PDB_2019 0x1419474c0

// An array whose initial buffer comes from the thread's stack allocator.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<T>(capacity, "hkLocalArray");
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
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

struct hkgpMeshBase
{
    typedef hkUlong Uid;

    struct Triangle
    {
        __forceinline Uid& link(int i) { return m_links[i]; }

        Triangle* m_next;      // 00
        Triangle* m_prev;      // 08
        void* m_vertices[3];   // 10
        Uid m_links[3];        // 28
    };

    // A triangle side: the triangle and the side index (0-2), packed in a Uid as pointer plus index.
    struct Edge
    {
        __forceinline Edge(Triangle* t, unsigned int i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(Uid uid)
        {
            m_index = static_cast<unsigned int>(uid & 3);
            m_triangle = reinterpret_cast<Triangle*>(uid & ~(Uid)3);
        }

        __forceinline static int prev(int i) { return (0x12 >> (i << 1)) & 3; }
        __forceinline Uid uid() const { return reinterpret_cast<Uid>(m_triangle) + m_index; }
        __forceinline Triangle* triangle() const { return m_triangle; }
        __forceinline bool isValid() const { return m_triangle != 0; }
        __forceinline bool operator!=(const Edge& e) const { return uid() != e.uid(); }
        __forceinline Edge prev() const { return Edge(m_triangle, prev(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }

        Triangle* m_triangle;   // 00
        unsigned int m_index;   // 08
    };
};

class hkgpMesh
{
public:
    struct Location
    {
        struct Region
        {
            enum eType
            {
                NONE,       // src: reasoned
                TRIANGLE,   // src: reasoned
                EDGE,       // src: reasoned
                VERTEX      // src: reasoned
            };

            static unsigned int hasCommonSuperset(const Region* const* regions, int numRegions);

            eType m_type;                  // 00
            hkgpMeshBase::Edge m_feature;  // 08
        };
    };
};

unsigned int hkgpMesh::Location::Region::hasCommonSuperset(const Region* const* regions, int numRegions)
{
    hkLocalArray<hkgpMeshBase::Triangle*> atoms(64);
    for (int i = 0; i < numRegions; ++i)
    {
        hkgpMeshBase::Edge edge = regions[i]->m_feature;
        switch (regions[i]->m_type)
        {
        case TRIANGLE:
            atoms.pushBack(edge.m_triangle);
            break;
        case EDGE:
            atoms.pushBack(edge.m_triangle);
            edge = edge.link();
            if (edge.isValid())
            {
                atoms.pushBack(edge.m_triangle);
            }
            break;
        case VERTEX:
            do
            {
                atoms.pushBack(edge.m_triangle);
                edge = edge.prev().link();
                if (!edge.isValid())
                {
                    break;
                }
            } while (edge != regions[i]->m_feature);
            break;
        }
    }
    for (int i = 0; i < numRegions; ++i)
    {
        if (atoms.indexOf(regions[i]->m_feature.triangle()) == -1)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_hkgpMesh_Location_Region_hasCommonSuperset

// @f4 0x141947820  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:484
namespace ns_hkgpMesh_ctor {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct hkgpMeshBase {
    struct Edge;
    struct Vertex;
    struct Triangle;
};

template <class Item>
struct hkgpMeshPool {
    struct Block;
    Block* m_blocks;
    Item* m_free;
    int m_numItems;

    hkgpMeshPool() : m_blocks(0), m_free(0), m_numItems(0) {}
};

template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh : public hkReferencedObject {
public:
    virtual void reset() = 0;

protected:
    hkgpMeshPool<Vertex> m_vertices;
    hkgpMeshPool<Triangle> m_triangles;
};


class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle,
                                        hkContainerHeapAllocator> {
public:
    class IConvexOverlap;

    hkgpMesh();
    virtual ~hkgpMesh();
    virtual void reset();

private:
    struct TriangleTree {
        struct Node {
            hkAabb m_bounds;
            unsigned char nodeLinks[32];
        };

        hkArray<Node> m_nodes;
        Node* m_root;
        Node* m_free;
        unsigned __int64 m_numLeaves;

        __forceinline TriangleTree() : m_root(0)
        {
            m_nodes._clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
            m_root = 0;
            m_numLeaves = 0;
            m_free = 0;
        }

        static void* operator new(hk_size_t size) throw()
        {
            hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            return router->heap().blockAlloc(static_cast<int>(size));
        }
    };

    const IConvexOverlap* m_iconvexoverlap;
    TriangleTree* m_trianglesTree;
    hkArray<hkVector4f> m_randSamples;
    hkArray<hkVector4f> m_planes;
    hkArray<hkgpMeshBase::Triangle*> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

extern const hkgpMesh::IConvexOverlap gIConvexOverlapImpl;

// src: PC_PDB_2019 0x141947820
hkgpMesh::hkgpMesh()
    : m_convexHull(0), m_epsMinEdgeSqLength(1.0e-10f), m_epsMinTwiceTriangleArea(8.660254e-11f)
{
    m_iconvexoverlap = &gIConvexOverlapImpl;
    m_trianglesTree = new TriangleTree;
    reset();
}
}   // namespace ns_hkgpMesh_ctor

// @f4 0x141948570  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:617
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkgpMesh_explodeParts {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h,
// Common/Internal/GeometryProcessing/Topology/hkgpTopology.h,
// Common/Internal/GeometryProcessing/hkGeometryProcessing.h (layouts and names only for the
// stand-ins below; their storage members are declared, the game defines them out of line)

namespace hkGeometryProcessing
{
	template <typename T, int PoolSize, typename ALLOCATOR = hkContainerHeapAllocator>
	struct PoolAllocator
	{
		void* m_firstPool;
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
		TRIANGLE* triangle() const { return m_triangle; }
		unsigned int index() const { return m_index; }

		TRIANGLE* m_triangle;
		unsigned int m_index;
	};
};

struct hkgpAbstractMeshDefinitions
{
	template <typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >
	struct List
	{
		struct Item : public BASE
		{
			T* next() const { return m_next; }
			T*& next() { return m_next; }
			T* prev() const { return m_prev; }
			T*& prev() { return m_prev; }

			T* m_next;
			T* m_prev;
		};

		List() : m_used(0), m_numUsed(0), m_uid(0) {}
		~List();

		T* allocate(const T& value);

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
	struct BaseVertex
	{
	};

	struct BaseTriangle
	{
	};

	struct Vertex;
	struct Triangle;
	struct Edge;

	struct Vertex : public hkgpAbstractMeshDefinitions::List<Vertex, BaseVertex, hkGeometryProcessing::PoolAllocator<Vertex, 32, hkContainerHeapAllocator> >::Item
	{
		typedef hkgpAbstractMeshDefinitions::List<Vertex, BaseVertex, hkGeometryProcessing::PoolAllocator<Vertex, 32, hkContainerHeapAllocator> >::Item tBase;

		int compare(const Vertex& v) const
		{
			for (int i = 0; i < 3; ++i)
			{
				if (m_position(i) < v.m_position(i)) return -1;
				if (m_position(i) > v.m_position(i)) return 1;
			}
			return 0;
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
		hkVector4f& position(int i) { return vertex(i)->m_position; }
		const hkVector4f& position(int i) const { return vertex(i)->m_position; }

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

		bool hasTetrahedralTopology() const;

		Edge link() const { return Edge(m_triangle->link(m_index)); }

		void bind(const Edge& other) const
		{
			m_triangle->link(m_index) = other.uid();
			other.m_triangle->link(other.m_index) = uid();
		}
	};
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
	typedef ALLOCATOR Allocator;
	typedef TRIANGLE Triangle;
	typedef VERTEX Vertex;
	typedef EDGE Edge;
	typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> VertexPoolAllocator;
	typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> TrianglePoolAllocator;
	typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
	typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

	virtual ~hkgpAbstractMesh();
	virtual void reset();

	VertexList m_vertices;
	TriangleList m_triangles;
};

class hkgpConvexHull;

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
	enum eHollows
	{
		HOLLOW_KEEP = 0,
		HOLLOW_MERGE = 1,
		HOLLOW_DISCARD = 2
	};

	struct TrianglePair
	{
		hkgpMeshBase::Triangle* m_a;
		hkgpMeshBase::Triangle* m_b;
	};

	struct SimplifyConfig
	{
		SimplifyConfig()
		{
			m_maxCosAngle.setFromFloat(0.9999f);
			m_minArea.setFromFloat(0.0001f);
		}

		hkSimdFloat32 m_maxCosAngle;
		hkSimdFloat32 m_minArea;
	};

	struct Location
	{
		struct Region
		{
			enum eType { NONE, TRIANGLE, EDGE, VERTEX };

			Region() : m_type(NONE), m_feature(hkgpMeshBase::Edge::invalid()) {}
			Region(eType type, hkgpMeshBase::Edge feature) : m_type(type), m_feature(feature) {}

			eType m_type;
			hkgpMeshBase::Edge m_feature;
		};

		Location()
		{
			m_normal.setZero();
			m_pseudoNormal.setZero();
			m_coordinates.setZero();
			m_squaredDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
			setInside();
		}

		void setInside() { m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>(); }
		bool isInside() const { return m_inside.isLessZero() != 0; }
		bool isOutside() const { return m_inside.isGreaterZero() != 0; }

		hkVector4f m_normal;
		hkVector4f m_pseudoNormal;
		hkVector4f m_coordinates;
		hkVector4f m_projection;
		hkSimdFloat32 m_squaredDistance;
		hkSimdFloat32 m_inside;
		Region m_region;
	};

	struct IConvexOverlap;

	hkgpMesh();
	virtual ~hkgpMesh();
	virtual void reset();

	int countParts() const;
	bool isClosedManifold() const;
	void assignVertexNormals();
	void rebuildTrianglesTree(float margin);
	void simplify(const SimplifyConfig& config);
	void locate(const hkVector4f& x, Location& location, hkBool useTree) const;
	bool rebuildConvexHull();
	hkSimdFloat32 getConvexHullVolume() const;
	void append(hkgpMesh* other);

	int explodeParts(hkArray<hkgpMesh*, hkContainerHeapAllocator>& sets, bool doSimplify, bool doConvexHulls, bool sort, eHollows hollowPolicy) const;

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

namespace hkcdDynamicTree
{
	struct DynamicStoragePtr
	{
		unsigned __int64 m_storage[3];
	};

	template <typename Storage>
	struct Tree
	{
	};
}

namespace hkcdTreeQueriesStacks
{
	struct Dynamic
	{
	};
}

template <typename STACKS, int StackDepth, int Mode>
struct hkcdTreeQueries
{
	template <typename TREE1, typename TREE2, typename COLLECTOR>
	static void allPairs(const TREE1& tree1, const TREE2& tree2, COLLECTOR& collector);
};

struct TrianglePairCollector
{
	TrianglePairCollector(hkArray<hkgpMesh::TrianglePair, hkContainerHeapAllocator>& pairs) : m_pairs(pairs) {}

	hkArray<hkgpMesh::TrianglePair, hkContainerHeapAllocator>& m_pairs;
};

unsigned int hkcdIntersectTriangleTriangle(const hkVector4f (&va)[3], const hkVector4f (&vb)[3]);

namespace hkgpMeshInternals
{
	struct CompareSetSize
	{
		bool operator()(hkgpMesh* const& a, hkgpMesh* const& b) const;
	};
}

namespace hkAlgorithm
{
	template <typename ElemType, typename COMPARE>
	void quickSortRecursive(ElemType* array, int first, int last, COMPARE compare);
}

// src: PC_PDB_2019 0x141948570
// src: PC_PDB_2019 0x141948570
int hkgpMesh::explodeParts(hkArray<hkgpMesh*, hkContainerHeapAllocator>& sets, bool doSimplify, bool doConvexHulls, bool sort, eHollows hollowPolicy) const
{
	int numParts = countParts();
	if (numParts == 0)
		return 0;

	hkgpMesh** parts = sets.expandBy(numParts);

	{
		hkArray<hkPointerMap<hkgpMeshBase::Vertex*, hkgpMeshBase::Vertex*, hkContainerHeapAllocator>*, hkContainerHeapAllocator> v_map;
		hkPointerMap<hkUlong, hkUlong, hkContainerHeapAllocator> e_map;
		e_map.reserve(m_triangles.getSize() * 3);

		v_map.setSize(numParts);
		for (int i = 0; i < numParts; ++i)
		{
			parts[i] = 0;
			v_map[i] = new hkPointerMap<hkgpMeshBase::Vertex*, hkgpMeshBase::Vertex*, hkContainerHeapAllocator>();
		}

		for (hkgpMeshBase::Triangle* t = m_triangles.getFirst(); t; t = t->next())
		{
			if (t->m_partId == -1)
				continue;

			hkgpMesh*& part = parts[t->m_partId];
			if (!part)
			{
				part = new hkgpMesh();
				part->m_iconvexoverlap = m_iconvexoverlap;
			}

			hkPointerMap<hkgpMeshBase::Vertex*, hkgpMeshBase::Vertex*, hkContainerHeapAllocator>& vmap = *v_map[t->m_partId];
			hkgpMeshBase::Triangle* nt = part->m_triangles.allocate(*t);

			for (int j = 0; j < 3; ++j)
			{
				hkgpMeshBase::Vertex* v = t->vertex(j);
				hkgpMeshBase::Vertex* nv = vmap.getWithDefault(v, 0);
				if (!nv)
				{
					nv = part->m_vertices.allocate(*v);
					vmap.insert(v, nv);
				}
				nt->vertex(j) = nv;
				nt->link(j) = 0;
			}

			for (int j = 0; j < 3; ++j)
			{
				hkgpMeshBase::Edge edge(t, j);
				hkgpMeshBase::Edge link = edge.link();
				if (link.triangle() && link.triangle()->m_partId == t->m_partId)
				{
					hkgpMeshBase::Edge other(e_map.getWithDefault(link.uid(), 0));
					if (other.triangle())
					{
						hkgpMeshBase::Edge(nt, j).bind(other);
						e_map.remove(link.uid());
					}
					else
					{
						e_map.insert(edge.uid(), hkgpMeshBase::Edge(nt, j).uid());
						nt->link(j) = link.uid();
					}
				}
			}
		}

		for (int i = 0; i < numParts; ++i)
		{
			if (v_map[i])
				delete v_map[i];
		}
	}

	if (hollowPolicy != HOLLOW_KEEP)
	{
		for (int i = 0; i < numParts; ++i)
		{
			parts[i]->assignVertexNormals();
			parts[i]->rebuildTrianglesTree(0.0f);
		}

		for (int i = 0; i < numParts; ++i)
		{
			hkgpMesh* mesh = parts[i];
			if (!mesh->isClosedManifold())
				continue;

			for (int j = 0; j < numParts; ++j)
			{
				// Q14: flag set before the other mesh is read (this order gives the original register seats)
				bool inside = true;
				hkgpMesh* other = parts[j];
				if (j == i || !other->isClosedManifold())
					continue;

				for (hkgpMeshBase::Vertex* v = mesh->m_vertices.getFirst(); v; v = v->next())
				{
					hkgpMesh::Location l;
					other->locate(v->m_position, l, true);
					if (l.isOutside())
					{
						inside = false;
						break;
					}
				}
				if (!inside)
					continue;

				for (hkgpMeshBase::Vertex* v = other->m_vertices.getFirst(); v; v = v->next())
				{
					hkgpMesh::Location l;
					mesh->locate(v->m_position, l, true);
					if (l.isOutside())
					{
						inside = false;
						break;
					}
				}
				if (!inside)
					continue;

				for (hkgpMeshBase::Triangle* t = mesh->m_triangles.getFirst(); t; t = t->next())
				{
					hkVector4f x;
					x.setAdd(t->position(0), t->position(1));
					x.add(t->position(2));
					x.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_3>());
					// Q14: the location lives in its own block after the centroid
					{
						hkgpMesh::Location l;
						other->locate(x, l, true);
						if (l.isOutside())
						{
							inside = false;
							break;
						}
					}
				}
				if (!inside)
					continue;

				{
					hkArray<hkgpMesh::TrianglePair, hkContainerHeapAllocator> pairs;
					TrianglePairCollector collector(pairs);
					hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::allPairs(
						*(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>*)mesh->m_trianglesTree,
						*(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>*)other->m_trianglesTree,
						collector);

					for (int k = 0; k < pairs.getSize(); ++k)
					{
						const hkgpMeshBase::Triangle* a = pairs[k].m_a;
						const hkgpMeshBase::Triangle* b = pairs[k].m_b;
						hkVector4f va[3] = { a->position(0), a->position(1), a->position(2) };
						hkVector4f vb[3] = { b->position(0), b->position(1), b->position(2) };
						if (hkcdIntersectTriangleTriangle(va, vb))
						{
							inside = false;
							break;
						}
					}
				}
				if (!inside)
					continue;

				if (hollowPolicy == HOLLOW_DISCARD)
				{
					other->rebuildConvexHull();
					mesh->rebuildConvexHull();
					if (mesh->getConvexHullVolume() > other->getConvexHullVolume())
						continue;
				}
				else if (hollowPolicy == HOLLOW_MERGE)
				{
					other->append(mesh);
					other->assignVertexNormals();
					other->rebuildTrianglesTree(0.0f);
				}

				delete mesh;
				// Q14: count lowered before the swap with the last part
				--numParts;
				hkMath::swap(parts[i], parts[numParts]);
				sets.removeAt(sets.getSize() - 1);
				i = 0;
				break;
			}
		}
	}

	if (sort && numParts > 1)
	{
		hkAlgorithm::quickSortRecursive(parts, 0, numParts - 1, hkgpMeshInternals::CompareSetSize());
	}

	for (int i = 0; i < numParts; ++i)
	{
		if (doSimplify)
		{
			SimplifyConfig config;
			parts[i]->simplify(config);
		}
		if (doConvexHulls)
			parts[i]->rebuildConvexHull();
	}

	return numParts;
}
}   // namespace ns_hkgpMesh_explodeParts
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141949910  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:919
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpMesh_simplify {
// The SSE constants are shared within this Havok unit.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

extern const hkSimdFloat32 g_vectorfConstants_35_m128_f32_0; // Float epsilon, broadcast to four lanes.

struct hkgpMeshBase
{
    struct MeshVertex
    {
        MeshVertex* m_next;
        MeshVertex* m_previous;
        char m_geometryPrefix[0x10];
        hkVector4f m_position;
        char m_attributes[0x24];
        int m_tag;
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        MeshVertex* m_vertices[3];
        // Each link packs the adjacent triangle pointer and its edge index in the low two bits.
        hkUlong m_links[3];
    };

    struct Edge;
};

namespace hkgpTopology
{
template<class MeshBase, class Vertex, class Triangle, class VertexHandle>
struct Edge
{
    typedef typename MeshBase::Edge MeshEdge;

    Edge() {}
    Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}
    explicit Edge(hkUlong packed)
    {
        m_index = int(packed) & 3;
        m_triangle = linkedTriangle(packed);
    }

    // Two bits per edge encode the cycles 1, 2, 0 and 2, 0, 1.
    static hkLong nextIndex(int index) { return (hkLong(9) >> (index * 2)) & 3; }
    static int nextLinkIndex(int index) { return (9 >> (index * 2)) & 3; }
    static int previousIndex(int index) { return (0x12 >> (index * 2)) & 3; }
    static Triangle* linkedTriangle(hkUlong link) { return reinterpret_cast<Triangle*>(link & ~hkUlong(3)); }

    VertexHandle start() const { return m_triangle->m_vertices[m_index]; }
    VertexHandle end() const { return m_triangle->m_vertices[nextIndex(m_index)]; }
    hkUlong link() const { return m_triangle->m_links[m_index]; }
    MeshEdge next() const { return MeshEdge(m_triangle, nextLinkIndex(m_index)); }
    MeshEdge previous() const { return MeshEdge(m_triangle, previousIndex(m_index)); }
    Triangle* adjacentTriangle() const { return linkedTriangle(link()); }
    bool isValid() const { return m_triangle != 0; }

    MeshEdge inverse() const { return MeshEdge(link()); }
    MeshEdge nextAroundStart() const { return previous().inverse(); }

    MeshEdge previousAroundStart() const
    {
        hkUlong neighbor = link();
        return MeshEdge(linkedTriangle(neighbor), nextLinkIndex(int(neighbor & 3)));
    }

    hkUlong key() const { return hkUint32(m_index) + reinterpret_cast<hkUlong>(m_triangle); }

    template<class Operation>
    __forceinline void applyFan(Operation& operation) const
    {
        const MeshEdge first(m_triangle, m_index);
        MeshEdge edge = first;
        do
        {
            operation(edge);
            const MeshEdge next = edge.nextAroundStart();
            edge = next;
            if (!next.isValid() || next.key() == first.key())
                break;
        } while (true);

        if (!edge.isValid())
        {
            for (edge = first.previousAroundStart(); edge.isValid(); edge = edge.previousAroundStart())
            {
                operation(edge);
            }
        }
    }

    Triangle* m_triangle;
    int m_index;
};
}

struct hkgpMeshBase::Edge : hkgpTopology::Edge<hkgpMeshBase, MeshVertex, Triangle, MeshVertex*>
{
    typedef hkgpTopology::Edge<hkgpMeshBase, MeshVertex, Triangle, MeshVertex*> Base;

    Edge() {}
    Edge(Triangle* triangle, int index) : Base(triangle, index) {}
    explicit Edge(hkUlong packed) : Base(packed) {}
};

class hkgpMesh : public hkReferencedObject
{
public:
    struct SimplifyConfig
    {
        hkSimdFloat32 m_minNormalDot;
        hkSimdFloat32 m_maxAreaChange;
    };

    void simplify(const SimplifyConfig& config);
    bool setPlane(const hkgpMeshBase::Triangle* triangle, hkVector4f& plane, bool normalize);
    void collapseEdge(hkgpMeshBase::Edge edge, bool updatePlanes);
    int removeOrphanVertices();
    void invalidateConvexHull();
    void setVerticesTag(int tag);

private:
    typedef hkgpMeshBase::Edge Edge;
    typedef hkgpMeshBase::Triangle Triangle;
    typedef hkgpMeshBase::MeshVertex Vertex;

    struct FanEdgeCollector
    {
        __forceinline void operator()(const Edge& edge)
        {
            m_edges.pushBack(edge);
        }

        __forceinline void setVerticesTag(int tag) const
        {
            for (int i = 0; i < m_edges.getSize(); ++i)
                m_edges[i].end()->m_tag = tag;
        }

        hkInplaceArray<Edge, 16> m_edges;
    };

    struct CollapseMetric
    {
        __forceinline void operator()(Edge edge)
        {
            Triangle* triangle = edge.m_triangle;
            m_oldArea.add(triangleArea2(triangle));
            hkVector4f oldPlane;
            m_mesh->setPlane(triangle, oldPlane, true);

            hkVector4f oldPosition = edge.start()->m_position;
            edge.start()->m_position = m_position;
            hkSimdFloat32 newArea = triangleArea2(triangle);
            hkVector4f newPlane;
            m_mesh->setPlane(triangle, newPlane, true);
            edge.start()->m_position = oldPosition;

            if (newArea.isGreater(g_vectorfConstants_35_m128_f32_0))
            {
                m_minNormalDot.setMin(m_minNormalDot, oldPlane.dot<3>(newPlane));
                m_newArea.add(newArea);
            }
        }

        static __forceinline hkSimdFloat32 triangleArea2(const Triangle* triangle)
        {
            hkVector4f sideA, sideB, normal;
            sideA.setSub(triangle->m_vertices[1]->m_position, triangle->m_vertices[0]->m_position);
            sideB.setSub(triangle->m_vertices[2]->m_position, triangle->m_vertices[0]->m_position);
            normal.setCross(sideA, sideB);
            return normal.length<3>();
        }

        hkgpMesh* m_mesh;
        hkVector4f m_position;
        hkSimdFloat32 m_minNormalDot;
        hkSimdFloat32 m_oldArea;
        hkSimdFloat32 m_newArea;
    };

    Vertex* m_lastVertex;
    Vertex* m_vertices;
    int m_vertexCount;
    Triangle* m_lastTriangle;
    Triangle* m_triangles;
};

static_assert(sizeof(hkgpMeshBase::Edge) == 0x10, "edge layout");
static_assert(offsetof(hkgpMeshBase::Triangle, m_links) == 0x28, "triangle link layout");
static_assert(offsetof(hkgpMeshBase::MeshVertex, m_position) == 0x20, "vertex position layout");
static_assert(offsetof(hkgpMeshBase::MeshVertex, m_tag) == 0x54, "vertex tag layout");
static_assert(sizeof(hkgpMesh::SimplifyConfig) == 0x20, "simplify configuration layout");

// src: PC_PDB_2019 0x141949910
void hkgpMesh::simplify(const SimplifyConfig& config)
{
    bool changed;
    do
    {
        Triangle* triangle = m_triangles;
        changed = false;
        while (triangle)
        {
            Triangle* nextTriangle = triangle->m_next;
            for (int i = 0; i < 3; ++i)
            {
                const Edge e(triangle, i);
                const Edge inverse = e.inverse();
                if (!e.adjacentTriangle())
                    continue;

                CollapseMetric metric;
                metric.m_mesh = this;
                metric.m_position = e.end()->m_position;
                metric.m_oldArea = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
                metric.m_newArea = metric.m_oldArea;
                metric.m_minNormalDot = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
                e.applyFan(metric);

                if (metric.m_minNormalDot.isLess(config.m_minNormalDot))
                    continue;
                hkSimdFloat32 areaChange;
                areaChange.setAbs(metric.m_oldArea - metric.m_newArea);
                if (areaChange.isGreater(config.m_maxAreaChange))
                    continue;

                // Keep boundary vertices intact: the start vertex must have a closed fan.
                FanEdgeCollector fanS;
                e.applyFan(fanS);
                bool closed = true;
                const int edgeCount = fanS.m_edges.getSize();
                for (hkLong j = 0; j < edgeCount; ++j)
                {
                    const Edge& spoke = fanS.m_edges.begin()[j];
                    if (!spoke.adjacentTriangle() || !spoke.next().adjacentTriangle())
                    {
                        closed = false;
                        break;
                    }
                }
                if (!closed)
                    continue;

                FanEdgeCollector fanE;
                inverse.applyFan(fanE);
                // A tag of three identifies a neighbor common to the two endpoint fans.
                fanS.setVerticesTag(0);
                fanE.setVerticesTag(0);
                for (int j = 0; j < fanS.m_edges.getSize(); ++j)
                    ++fanS.m_edges[j].end()->m_tag;
                for (int j = 0; j < fanE.m_edges.getSize(); ++j)
                    fanE.m_edges[j].end()->m_tag += 2;

                int sharedVertices = 0;
                const int startFanSize = fanS.m_edges.getSize();
                for (int j = 0; j < startFanSize; ++j)
                {
                    if (fanS.m_edges[j].end()->m_tag == 3)
                        ++sharedVertices;
                }
                if (sharedVertices == 2)
                {
                    // Both triangles incident to this edge are about to be removed.
                    if (nextTriangle == triangle || nextTriangle == inverse.m_triangle)
                        nextTriangle = e.next().adjacentTriangle();
                    collapseEdge(e, false);
                    changed = true;
                    break;
                }
            }
            triangle = nextTriangle;
        }
    } while (changed);

    removeOrphanVertices();
    invalidateConvexHull();
    setVerticesTag(-1);
}
}   // namespace ns_hkgpMesh_simplify
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14194a560  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:966
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpMesh_locate {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkgpMeshBase
{
	struct Triangle;

	struct Vertex
	{
		Vertex*		m_next;
		Vertex*		m_prev;
		void*		m_reserved[2];
		hkVector4f	m_position;
		hkVector4f	m_normal;
	};

	struct Edge
	{
		Edge() {}
		Edge(Triangle* t, int index) : m_triangle(t), m_index(index) {}

		Triangle*	m_triangle;
		int			m_index;
	};

	struct Triangle
	{
		Triangle*	next() const { return m_next; }
		Vertex*		vertex(int i) const { return m_vertices[i]; }
		Triangle*	link(int i) const { return (Triangle*)(m_links[i] & ~(hkUlong)3); }

		Triangle*	m_next;
		Triangle*	m_prev;
		Vertex*		m_vertices[3];
		hkUlong		m_links[3];
		hkVector4f	m_plane;
	};
};

// Function-local static Edge shared by the mesh queries (an invalid edge) and its init guard.
extern hkgpMeshBase::Edge hkgpTopology_Edge_e_hkgpMeshBase;
extern unsigned int hkgpTopology_Edge_local_static_guard_hkgpMeshBase;

struct NearestFeaturePolicy
{
	NearestFeaturePolicy() : m_triangle(0) { m_normal.setZero(); }

	hkVector4f					m_normal;
	hkVector4f					m_barycentric;
	hkgpMeshBase::Triangle*		m_triangle;
};

struct hkGeometryProcessing
{
	static hkSimdFloat32 __cdecl squaredDistanceFromPointToTriangle(const hkVector4f& x, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& normal, hkVector4f* barycentric);
};

// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::closest<hkcdDynamicTree::Tree<DynamicStoragePtr>,NearestFeaturePolicy>
hkSimdFloat32 hkcdTreeQueries_closest_hkcdDynamicTree(const void* tree, const hkVector4f& x, NearestFeaturePolicy& policy, const hkSimdFloat32& maxDistance);

class hkgpConvexHull;
class hkgpMesh
{
public:
	struct Location
	{
		struct Region
		{
			enum Type { NONE, TRIANGLE, EDGE, VERTEX };
			Region() {}
			Region(Type type, const hkgpMeshBase::Edge& feature) : m_type(type), m_feature(feature) {}
			Type				m_type;
			hkgpMeshBase::Edge	m_feature;
		};

		hkVector4f		m_normal;
		hkVector4f		m_pseudoNormal;
		hkVector4f		m_coordinates;
		hkVector4f		m_projection;
		hkSimdFloat32	m_squaredDistance;
		hkSimdFloat32	m_inside;
		Region			m_region;
	};

	void locate(const hkVector4f& x, Location& location, hkBool useTree) const;

	void*						m_reserved0[6];
	hkgpMeshBase::Triangle*		m_triangles;
	void*						m_reserved1;
	const void*					m_iconvexoverlap;
	void*						m_trianglesTree;
	hkArray<hkVector4f>			m_randSamples;
	hkArray<hkVector4f>			m_planes;
	hkArray<hkgpMeshBase::Triangle*>	m_planeRoots;
	hkgpConvexHull*						m_convexHull;
	bool						m_hasErrors;
	bool						m_hasPerVertexNormals;
	hkReal						m_epsMinEdgeSqLength;
	hkReal						m_epsMinTwiceTriangleArea;
};

static inline hkBool tryTree(const hkgpMesh* mesh, hkBool useTree, const hkVector4f& x, NearestFeaturePolicy& nfp, hkSimdFloat32& minDistance, const hkSimdFloat32& maxDist)
{
	if (useTree) { minDistance = hkcdTreeQueries_closest_hkcdDynamicTree(mesh->m_trianglesTree, x, nfp, maxDist); return true; }
	return false;
}

// src: PC_PDB_2019 0x14194a560
void hkgpMesh::locate(const hkVector4f& x, Location& location, hkBool useTree) const
{
	if (!m_hasPerVertexNormals)
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "assignVertexNormals not called";
		if (hkError::messageError(0x672b48d7, assertBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 969))
		{
			__debugbreak();
		}
	}

	// Q14: zero vector made first, compared against the coordinates below
	hkVector4f zero; zero.setZero();
	NearestFeaturePolicy nfp;
	hkSimdFloat32 minDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
	if (tryTree(this, useTree, x, nfp, minDistance, hkSimdFloat32::getConstant<HK_QUADREAL_MAX>()))
	{
	}
	else
	{
		for (hkgpMeshBase::Triangle* t = m_triangles; t; t = t->next())
		{
			hkVector4f normal, barycentric;
			const hkVector4f vertices[3] = { t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position };
			const hkSimdFloat32 distanceSquared = hkGeometryProcessing::squaredDistanceFromPointToTriangle(x, vertices[0], vertices[1], vertices[2], normal, &barycentric);
			if (distanceSquared.isLess(minDistance))
			{
				nfp.m_triangle = t;
				nfp.m_normal = normal;
				nfp.m_barycentric = barycentric;
				minDistance = distanceSquared;
			}
		}
	}

	hkSimdFloat32 absDistance; absDistance.setAbs(minDistance);
	const hkVector4fComparison isZero = absDistance.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	hkSimdFloat32 squaredDistance = minDistance;
	squaredDistance.zeroIfTrue(isZero);

	location.m_pseudoNormal.setZero();
	if (nfp.m_triangle)
	{
		hkgpMeshBase::Triangle* t = nfp.m_triangle;
		location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
		location.m_normal = nfp.m_normal;
		location.m_coordinates = nfp.m_barycentric;
		location.m_squaredDistance = squaredDistance;
		location.m_normal.normalizeIfNotZero<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();

		const hkgpMeshBase::Vertex* v0 = t->vertex(0);
		const hkgpMeshBase::Vertex* v1 = t->vertex(1);
		const hkgpMeshBase::Vertex* v2 = t->vertex(2);
		location.m_projection.setMul(t->vertex(0)->m_position, location.m_coordinates.getComponent<0>());
		location.m_projection.addMul(t->vertex(1)->m_position, location.m_coordinates.getComponent<1>());
		location.m_projection.addMul(t->vertex(2)->m_position, location.m_coordinates.getComponent<2>());
		// Q14: region mask taken after the projection
		const int mask = location.m_coordinates.notEqual(zero).getMask<hkVector4ComparisonMask::MASK_XYZ>();

		location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		location.m_pseudoNormal = t->m_plane;
		location.m_region = Location::Region(Location::Region::TRIANGLE, hkgpMeshBase::Edge(t, 0));

		switch (mask)
		{
		case hkVector4ComparisonMask::MASK_Z:
			location.m_pseudoNormal = v2->m_normal;
			location.m_region = Location::Region(Location::Region::VERTEX, hkgpMeshBase::Edge(t, 2));
			break;
		case hkVector4ComparisonMask::MASK_Y:
			location.m_pseudoNormal = v1->m_normal;
			location.m_region = Location::Region(Location::Region::VERTEX, hkgpMeshBase::Edge(t, 1));
			break;
		case hkVector4ComparisonMask::MASK_YZ:
			if (hkgpMeshBase::Triangle* n = t->link(1)) location.m_pseudoNormal.add(n->m_plane);
			location.m_region = Location::Region(Location::Region::EDGE, hkgpMeshBase::Edge(t, 1));
			break;
		case hkVector4ComparisonMask::MASK_X:
			location.m_pseudoNormal = v0->m_normal;
			location.m_region = Location::Region(Location::Region::VERTEX, hkgpMeshBase::Edge(t, 0));
			break;
		case hkVector4ComparisonMask::MASK_XZ:
			if (hkgpMeshBase::Triangle* n = t->link(2)) location.m_pseudoNormal.add(n->m_plane);
			location.m_region = Location::Region(Location::Region::EDGE, hkgpMeshBase::Edge(t, 2));
			break;
		case hkVector4ComparisonMask::MASK_XY:
			if (hkgpMeshBase::Triangle* n = t->link(0)) location.m_pseudoNormal.add(n->m_plane);
			location.m_region = Location::Region(Location::Region::EDGE, hkgpMeshBase::Edge(t, 0));
			break;
		case hkVector4ComparisonMask::MASK_XYZ:
			if (location.m_squaredDistance.isEqualZero()) location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
			break;
		default:
			break;
		}

		if (!location.m_normal.dot<3>(location.m_pseudoNormal).isGreaterZero())
		{
			location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
		}
	}
	else
	{
		location.m_normal.setZero();
		location.m_coordinates.setZero();
		location.m_squaredDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
		location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		location.m_region.m_type = Location::Region::NONE;
		if (!(hkgpTopology_Edge_local_static_guard_hkgpMeshBase & 1))
		{
			hkgpTopology_Edge_local_static_guard_hkgpMeshBase |= 1;
			hkgpTopology_Edge_e_hkgpMeshBase.m_triangle = 0;
			hkgpTopology_Edge_e_hkgpMeshBase.m_index = 0;
		}
		location.m_region.m_feature = hkgpTopology_Edge_e_hkgpMeshBase;
	}
}
}   // namespace ns_hkgpMesh_locate
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14194ab40  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1094
namespace ns_hkgpMesh_clone {
extern void *hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex(void *);
extern void *hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh(void *, void *);
namespace hkgpMeshBase {
struct VertexPool;
struct MeshVertex;
struct BaseVertex {
  hkVector4f m_source, m_position, m_normal, m_data;
  int m_refs, m_tag;
  BaseVertex &operator=(const BaseVertex &v) {
    v.m_source.store<4, HK_IO_BYTE_ALIGNED>(&m_source(0));
    v.m_position.store<4, HK_IO_BYTE_ALIGNED>(&m_position(0));
    v.m_normal.store<4, HK_IO_BYTE_ALIGNED>(&m_normal(0));
    v.m_data.store<4, HK_IO_BYTE_ALIGNED>(&m_data(0));
    m_refs = v.m_refs;
    m_tag = v.m_tag;
    return *this;
  }
};
struct ListNode {
  MeshVertex *next, *previous;
};
struct MeshVertex : ListNode {
  BaseVertex payload;
  VertexPool *owner;
};
struct VertexPool {
  char storage[0xe00];
  MeshVertex *freeList;
  void *next, *previous;
  int count;
};
struct VertexList {
  VertexPool *pool;
  MeshVertex *head;
  int size;
  __forceinline MeshVertex *allocate(const MeshVertex &v) {
    VertexPool *p = pool;
    if (!p || !p->freeList)
      p = static_cast<VertexPool *>(hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex(this));
    if (p) {
      MeshVertex *n = p->freeList;
      p->freeList = n->next;
      n->owner = p;
      ++p->count;
      n->payload = v.payload;
      n->previous = 0;
      n->next = head;
      if (head)
        head->previous = n;
      ++size;
      head = n;
      return n;
    }
    return 0;
  }
};
struct Triangle {
  Triangle *next, *previous;
  MeshVertex *vertices[3];
  hkUlong links[3];
};
struct Edge {
  Triangle *triangle;
  unsigned index;

  Edge(Triangle *t = 0, int i = 0) : triangle(t), index(i) {}
  explicit Edge(hkUlong tag) {
    index = unsigned(tag) & 3;
    triangle = reinterpret_cast<Triangle *>(tag & ~hkUlong(3));
  }
  bool isBound() const {
    return (triangle->links[int(index)] & ~hkUlong(3)) != 0;
  }
  hkUlong tag() const { return hkUlong(triangle) + unsigned(index); }
  void bind(const Edge &other) const {
    triangle->links[int(index)] = other.tag();
    if (other.triangle)
      other.triangle->links[int(other.index)] = tag();
  }
};
struct TriangleList {
  void *pool;
  Triangle *head;
  int size;
};
} // namespace hkgpMeshBase
using namespace hkgpMeshBase;
extern unsigned hkgpTopology_Edge_local_static_guard_hkgpMeshBase;
extern Edge hkgpTopology_Edge_e_hkgpMeshBase;
class hkgpMesh : public hkReferencedObject {
  VertexList m_vertices;
  TriangleList m_triangles;
  void *m_iconvexoverlap;
  char meshData[0x50];

public:
  static void *operator new(size_t n) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  hkgpMesh();
  hkgpMesh *clone() const;
};
// src: PC_PDB_2019 0x14194ab40
hkgpMesh *hkgpMesh::clone() const {
  hkgpMesh *copy = new hkgpMesh;
  hkPointerMap<MeshVertex *, MeshVertex *> vmap;
  copy->m_iconvexoverlap = m_iconvexoverlap;
  for (MeshVertex *v = m_vertices.head; v; v = v->next) {
    vmap.insert(v, copy->m_vertices.allocate(*v));
  }
  hkPointerMap<hkUlong, hkUlong> emap;
  for (Triangle *t = m_triangles.head; t; t = t->next) {
    Triangle *n = static_cast<Triangle *>(hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle_BaseVertex_hkgpMesh(&copy->m_triangles, t));
    for (int i = 0; i < 3; ++i)
      n->vertices[i] = vmap.getWithDefault(t->vertices[i], 0);
    for (int i = 0; i < 3; ++i) {
      Edge src(t, i), dst(n, i);
      if (!(t->links[int(src.index)] & ~hkUlong(3))) {
        if (!(hkgpTopology_Edge_local_static_guard_hkgpMeshBase & 1)) {
          hkgpTopology_Edge_local_static_guard_hkgpMeshBase |= 1;
          hkgpTopology_Edge_e_hkgpMeshBase.triangle = 0;
          hkgpTopology_Edge_e_hkgpMeshBase.index = 0;
        }
        dst.bind(hkgpTopology_Edge_e_hkgpMeshBase);
      } else {
        Edge other(t->links[int(src.index)]);
        Edge match(emap.getWithDefault(other.tag(), 0));
        if (match.triangle) {
          dst.bind(match);
          emap.remove(src.tag());
        } else
          emap.insert(src.tag(), dst.tag());
      }
    }
  }
  return copy;
}
}   // namespace ns_hkgpMesh_clone

// @f4 0x14194ae40  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1138
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpMesh_append {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

        struct Item
        {
            T m_data;
            Pool* m_pool;
        };

        struct Pool
        {
            Item m_items[PoolSize];
            Item* m_free;
            Pool* m_prev;
            Pool* m_next;
            int m_used;
        };

        T* allocate(const T& x)
        {
            Pool* pool = m_firstPool;
            if (!pool || !pool->m_free) pool = allocateNewPool();
            if (pool)
            {
                Item* item = pool->m_free;
                pool->m_free = *(Item**)item;
                item->m_pool = pool;
                pool->m_used++;
                new (&item->m_data) T(x);
                return &item->m_data;
            }
            return 0;
        }

    private:
        Pool* allocateNewPool();
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkUlong Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            T* next() const { return (m_next); }
            T* prev() const { return (m_prev); }

            Item() {}
            Item(const Item&) {}
            T* m_next;
            T* m_prev;
        };

        T* getFirst() const { return (m_used); }

        T* allocate(const T& x)
        {
            T* item = m_allocator.allocate(x);
            if (item)
            {
                item->m_prev = 0;
                item->m_next = m_used;
                if (m_used) m_used->m_prev = item;
                m_numUsed++;
                m_used = item;
            }
            return (item);
        }

    private:
        ListAlloc m_allocator;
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

        VERTEX& vertex(int i) { return (m_vertices[i]); }
        Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpMeshBase
{
    struct BaseVertex
    {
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

    struct BaseTriangle
    {
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkVector4 m_plane;
        int m_partId;
        int m_tag;      // src: reasoned (copied with the triangle; meaning not seen here)
        int m_marker;   // src: reasoned
        void* m_userData[2];  // src: reasoned (two pointer-sized fields at 0x60)
    };

    struct Edge
    {
        typedef Triangle tTriangle;
        typedef hkUlong Uid;
        Edge() {}
        Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        // Q14: the uid by value, index decoded first, as in the verified hkgpMesh Edge (0x141949820)
        Edge(Uid id) { m_index = (int)(id & 3); m_triangle = (Triangle*)(id & ~(hkUlong)3); }
        Edge link() const { return (Edge(m_triangle->link(m_index))); }
        Uid uid() const { return (hkUlong)m_triangle + (unsigned int)m_index; }
        Triangle* triangle() const { return (m_triangle); }
        bool isValid() const { return (triangle() != 0); }
        void bind(const Edge& edge) const
        {
            m_triangle->link(m_index) = edge.uid();
            if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
        }
    private:
        Triangle* m_triangle;
        int m_index;
    };
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle>
{
public:
    void append(hkgpMesh* other);
    void invalidateConvexHull();
};

// Q14: the game calls this instance's kept copy (0x1419657d0) while it inlines the vertex list's allocate;
// declared here, not defined, so it stays a call.
template <>
hkgpMeshBase::Triangle* hkgpMesh::TriangleList::allocate(const hkgpMeshBase::Triangle& x);

// src: PC_PDB_2019 0x14194ae40
void hkgpMesh::append(hkgpMesh* other)
{
    hkMap<hkUlong, hkUlong> vmap;
    hkMap<hkUlong, hkUlong> emap;
    for (Vertex* v = other->m_vertices.getFirst(); v; v = v->next())
    {
        vmap.insert((hkUlong)v, (hkUlong)m_vertices.allocate(*v));
    }
    for (Triangle* t = other->m_triangles.getFirst(); t; t = t->next())
    {
        Triangle* nt = m_triangles.allocate(*t);
        for (int i = 0; i < 3; ++i)
        {
            nt->vertex(i) = (Vertex*)vmap.getWithDefault((hkUlong)nt->vertex(i), 0);
        }
        for (int i = 0; i < 3; ++i)
        {
            Edge te(t, i);
            Edge ne(nt, i);
            // Q14: the link read through ne.link() at the test and again for the key (the game tests the raw link with
            // test reg,-4 and decodes it after); a named link Edge decodes it before the test.
            if (ne.link().isValid())
            {
                Edge le(emap.getWithDefault(ne.link().uid(), 0));
                if (le.isValid())
                {
                    emap.remove(te.uid());
                    ne.bind(le);
                }
                else
                {
                    emap.insert(te.uid(), ne.uid());
                }
            }
        }
    }
    invalidateConvexHull();
}
}   // namespace ns_hkgpMesh_append
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14194b100  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1180
namespace ns_hkgpMesh_rebuildConvexHull {
class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();

        hkUint16 m_flags;
        hkReal m_minCosAngle;
        bool m_allowLowerDimensions;
        bool m_buildIndices;
        bool m_buildMassProperties;
        bool m_useOriginalPositions;
        bool m_sortInputs;
        bool m_simplify;
        bool m_keepCollinearPoints;
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();
    int build(const hkVector4f* positions, int count, const BuildConfig& config);
    int getDimensions() const;

private:
    struct UserObject;

    class hkgpConvexHullImpl* m_impl;
    void* m_userData;
    UserObject* m_userObject;

public:
    void* operator new(hk_size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }

    void operator delete(void* memory, hk_size_t size)
    {
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};

class hkgpMesh : public hkReferencedObject
{
public:
    void invalidateConvexHull();
    int fetchPositions(hkArray<hkVector4f>& positions) const;
    bool rebuildConvexHull();

private:
    struct Vertex;
    struct Triangle;

    template <class Element>
    struct List
    {
        Element* m_first;
        Element* m_last;
        int m_size;
    };

    List<Vertex> m_vertices;
    List<Triangle> m_triangles;
    void* m_material;
    void* m_tree;
    hkArray<void*> m_auxiliaryData[3];
    hkgpConvexHull* m_convexHull;
};

// src: PC_PDB_2019 0x14194b100
bool hkgpMesh::rebuildConvexHull()
{
    invalidateConvexHull();
    if (m_vertices.m_size > 3) {
        hkgpConvexHull::BuildConfig config;
        config.m_buildIndices = true;
        config.m_buildMassProperties = true;
        m_convexHull = new hkgpConvexHull;

        hkArray<hkVector4f> points;
        fetchPositions(points);
        m_convexHull->build(points.begin(), points.getSize(), config);
        if (m_convexHull->getDimensions() != 3) {
            delete m_convexHull;
            m_convexHull = 0;
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkgpMesh_rebuildConvexHull

// @f4 0x14194b7a0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1235
namespace ns_hkgpMesh_appendToGeometry {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkgpMesh
{
public:
    struct Vertex
    {
        Vertex* m_next;
        uint64_t unk08;
        uint64_t m_vertices_m_allocator_m_firstPool;
        uint64_t unk18;
        hkVector4f m_position;
    };

    struct Triangle
    {
        Triangle* m_next;
        uint64_t unk08;
        Vertex* m_vertices[3];
        uint64_t m_triangles_m_allocator_m_firstPool;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        int m_material;
    };

    void appendToGeometry(hkGeometry& geom, bool flipOrientation) const; // src: PC_PDB_2019 0x14194b7a0

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_vertices_m_allocator_m_firstPool;
    Vertex* m_vertices;
    int m_numVertices;
    uint32_t m_vertices_m_uid;
    uint64_t m_triangles_m_allocator_m_firstPool;
    Triangle* m_triangles;
    int m_numTriangles;
};

// src: PC_PDB_2019 0x14194b7a0
void hkgpMesh::appendToGeometry(hkGeometry& geom, bool flipOrientation) const
{
    if (m_numTriangles > 0)
    {
        const int baseVertexIndex = geom.m_vertices.getSize();
        hkVector4f* vertices = geom.m_vertices.expandBy(m_numVertices);
        hkGeometry::Triangle* triangles = geom.m_triangles.expandBy(m_numTriangles);
        hkPointerMap<const Vertex*, int> indices;
        indices.reserve(m_numVertices + 1);
        for (const Vertex* v = m_vertices; v; v = v->m_next)
        {
            indices.insert(v, indices.getSize() + baseVertexIndex);
            *vertices++ = v->m_position;
        }
        for (const Triangle* t = m_triangles; t; t = t->m_next)
        {
            triangles->m_a = indices.getWithDefault(t->m_vertices[0], -1);
            triangles->m_b = indices.getWithDefault(t->m_vertices[1], -1);
            triangles->m_c = indices.getWithDefault(t->m_vertices[2], -1);
            triangles->m_material = t->m_material;
            if (flipOrientation)
            {
                int tmp = triangles->m_b;
                triangles->m_b = triangles->m_c;
                triangles->m_c = tmp;
            }
            ++triangles;
        }
    }
}
}   // namespace ns_hkgpMesh_appendToGeometry

// @f4 0x14194c850  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1400
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpMesh_appendFromGeometryRaw {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

extern void* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex(void* self);
extern void* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Triangle(void* self);

namespace hkgpMeshBase
{
template <class T> struct Pool
{
    T m_storage[32];
    T* m_free;
    Pool *m_next, *m_previous;
    int m_count;
};

struct Vertex;
struct VertexData
{
    Vertex *m_next, *m_prev;
    hkVector4f m_source, m_position, m_normal, m_data;
    int m_refs, m_tag;
    void init() { m_refs = m_tag = -1; }
};

struct Vertex : VertexData
{
    Pool<Vertex>* m_pool;
    static Pool<Vertex>* allocateNewPool(void* allocator)
    {
        return static_cast<Pool<Vertex>*>(hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Vertex(allocator));
    }
};

struct Triangle
{
    Triangle *m_next, *m_prev;
    Vertex* m_vertices[3];
    hkUlong m_links[3];
    hkVector4f m_plane;
    int m_winding, m_flags, m_material;
    hkUlong m_userData;
    hkUlong m_tag;
    Pool<Triangle>* m_pool;
    void init() {}

    static Pool<Triangle>* allocateNewPool(void* allocator)
    {
        return static_cast<Pool<Triangle>*>(hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMeshBase_Triangle(allocator));
    }
};

template <class T> struct List
{
    Pool<T>* m_pool;
    T* m_first;
    int m_size;

    __forceinline T* allocate()
    {
        Pool<T>* pool = m_pool;
        if (!pool || !pool->m_free)
            pool = T::allocateNewPool(this);
        if (pool)
        {
            T* item = pool->m_free;
            pool->m_free = item->m_next;
            item->m_pool = pool;
            ++pool->m_count;
            item->init();
            item->m_prev = 0;
            item->m_next = m_first;
            if (m_first)
                m_first->m_prev = item;
            ++m_size;
            m_first = item;
            return item;
        }
        return 0;
    }
};

struct Edge
{
    Triangle* m_triangle;
    unsigned m_index;

    Edge(Triangle* t = 0, int i = 0) : m_triangle(t), m_index(i) {}
    hkUlong encoded() const { return hkUlong(m_triangle) + m_index; }
    void bind(const Edge& other) const
    {
        m_triangle->m_links[int(m_index)] = other.encoded();
        if (other.m_triangle)
            other.m_triangle->m_links[int(other.m_index)] = encoded();
    }
    static const Edge& null();
};
}

using namespace hkgpMeshBase;
extern unsigned hkgpTopology_Edge_local_static_guard_hkgpMeshBase;
extern Edge hkgpTopology_Edge_e_hkgpMeshBase;

__forceinline const Edge& Edge::null()
{
    if (!(hkgpTopology_Edge_local_static_guard_hkgpMeshBase & 1))
    {
        hkgpTopology_Edge_local_static_guard_hkgpMeshBase |= 1;
        hkgpTopology_Edge_e_hkgpMeshBase.m_triangle = 0;
        hkgpTopology_Edge_e_hkgpMeshBase.m_index = 0;
    }
    return hkgpTopology_Edge_e_hkgpMeshBase;
}

struct hkGeometry : hkReferencedObject
{
    struct Triangle
    {
        int m_a, m_b, m_c, m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkgpMesh : public hkReferencedObject
{
    List<Vertex> m_vertices;
    List<Triangle> m_triangles;

  public:
    void invalidateConvexHull();
    void appendFromGeometryRaw(const hkGeometry& geometry, const hkMatrix4f& transform, bool flip);
};

extern void hkgpMesh_reportDuplicatedEdge(hkgpMesh* self, const hkVector4f& a, const hkVector4f& b);
extern void hkgpMesh_reportInvalidEdgeWinding(hkgpMesh* self, const hkVector4f& a, const hkVector4f& b);

struct EdgeRecord
{
    Vertex *m_a, *m_b;
    Edge m_edge;
    int m_count;

    EdgeRecord(Vertex* a = 0, Vertex* b = 0) : m_a(a), m_b(b), m_count(0) {}

    bool operator==(const EdgeRecord& other) const
    {
        return (other.m_a == m_a && other.m_b == m_b) || (other.m_a == m_b && other.m_b == m_a);
    }

    unsigned hash() const
    {
        int a = int(hkUlong(m_a)), b = int(hkUlong(m_b));
        if (a > b)
        {
            int temp = a;
            a = b;
            b = temp;
        }
        return int((a * 0x2b743e5u) ^ (b * 0x5b23451u)) % 0x54e9d7;
    }
};

struct EdgeTable
{
    typedef hkArray<EdgeRecord> Bucket;
    hkArray<Bucket> m_buckets;
    int m_size;
    EdgeTable() : m_size(0) {}
    __forceinline void reset(int capacity)
    {
        m_buckets.clear();
        m_size = 0;
        m_buckets.setSize(capacity);
        for (int i = 0; i < capacity; ++i)
            m_buckets[i].clear();
    }
    EdgeRecord* find(const EdgeRecord& key)
    {
        Bucket& bucket = m_buckets[key.hash() % m_buckets.getSize()];
        int i = bucket.indexOf(key);
        return i == -1 ? 0 : &bucket[i];
    }
    EdgeRecord* insert(const EdgeRecord& key)
    {
        Bucket& bucket = m_buckets[key.hash() % m_buckets.getSize()];
        ++m_size;
        bucket.expandOne() = key;
        return &bucket.back();
    }
};

// src: PC_PDB_2019 0x14194c850
void hkgpMesh::appendFromGeometryRaw(const hkGeometry& geom, const hkMatrix4f& xform, bool flipOrientation)
{
    const bool identity = xform.isApproximatelyEqual(hkMatrix4f::getIdentity(),
                                                         hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
    hkArray<Vertex*> v_map;
    EdgeTable edgemap;
    v_map.setSize(geom.m_vertices.getSize(), 0);
    edgemap.reset(8209);
    for (int i = 0; i < geom.m_triangles.getSize(); ++i)
    {
        const hkGeometry::Triangle& src = geom.m_triangles[i];
        int gi[3];
        gi[0] = src.m_a;
        if (flipOrientation)
        {
            gi[1] = src.m_c;
            gi[2] = src.m_b;
        }
        else
        {
            gi[1] = src.m_b;
            gi[2] = src.m_c;
        }
        Vertex* vertices[3] = {0, 0, 0};
        for (int j = 0; j < 3; ++j)
        {
            Vertex*& vertex = v_map[gi[j]];
            if (!vertex)
            {
                vertex = m_vertices.allocate();
                vertex->m_source = geom.m_vertices[gi[j]];
                vertex->m_data.setZero();
                if (identity)
                    vertex->m_position = vertex->m_source;
                else
                    xform.transformPosition(vertex->m_source, vertex->m_position);
                vertex->m_position.setW(vertex->m_source.getComponent<3>());
            }
            vertices[j] = vertex;
        }

        Vertex* first = vertices[0];
        hkVector4f ab, ac, plane;
        ab.setSub(vertices[1]->m_position, first->m_position);
        ac.setSub(vertices[2]->m_position, first->m_position);
        plane.setCross(ab, ac);
        if (!plane.normalizeIfNotZero<3>())
            continue;
        plane.setW(-first->m_position.dot<3>(plane));

        Triangle* triangle = m_triangles.allocate();
        triangle->m_winding = src.m_a < src.m_b;
        triangle->m_links[2] = triangle->m_links[1] = triangle->m_links[0] = 0;
        triangle->m_material = geom.m_triangles[i].m_material;
        triangle->m_userData = 0;
        triangle->m_plane = plane;
        triangle->m_vertices[0] = vertices[0];
        triangle->m_vertices[1] = vertices[1];
        triangle->m_vertices[2] = vertices[2];
        for (int j = 0, prev = 2; j < 3; prev = j++)
        {

            EdgeRecord se(triangle->m_vertices[prev], triangle->m_vertices[j]);
            EdgeRecord* record = edgemap.find(se);
            if (!record)
                record = edgemap.insert(se);
            Vertex *a = se.m_a, *b = se.m_b;
            switch (++record->m_count)
            {
            case 1:
                record->m_edge = Edge(triangle, prev);
                break;
            case 2:
                if (a == record->m_b && b == record->m_a)
                {
                    Edge(triangle, prev).bind(record->m_edge);
                    record->m_edge = Edge::null();
                }
                else
                    hkgpMesh_reportInvalidEdgeWinding(this, a->m_position, b->m_position);
                break;
            default:
                hkgpMesh_reportDuplicatedEdge(this, a->m_position, b->m_position);
            }
        }
    }
    invalidateConvexHull();
}
}   // namespace ns_hkgpMesh_appendFromGeometryRaw
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14194d250  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1483
namespace ns_hkgpMesh_appendFromConvexHull {
// src: Havok SDK (hkgpMesh::appendFromConvexHull): appends the triangles of a convex hull to the mesh by building its
// geometry into a temporary hkGeometry.

// src: Havok SDK
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;





extern const hkTransformf g_vectorfConstants_29_m128_f32_0;   // the identity transform


// src: RTTI (hkGeometry), Havok SDK
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;   // 10
    hkArray<Triangle> m_triangles;    // 20
};

// src: Havok SDK
class hkgpConvexHull
{
public:
    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES
    };

    void generateGeometry(Inputs source, hkGeometry& geometryOut, int material = -1, bool batchMode = true) const;
};

// src: Havok SDK
class hkgpMesh
{
public:
    void appendFromGeometry(const hkGeometry& geometry, const hkTransformf& transform, int material, bool flipOrientation,
                            bool weld);
    void appendFromConvexHull(const hkgpConvexHull* hull);
};

void hkgpMesh::appendFromConvexHull(const hkgpConvexHull* hull)
{
    hkGeometry geom;
    hull->generateGeometry(hkgpConvexHull::SOURCE_VERTICES, geom);
    appendFromGeometry(geom, g_vectorfConstants_29_m128_f32_0, -1, false, true);
}
}   // namespace ns_hkgpMesh_appendFromConvexHull

// @f4 0x14194d4c0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2373
namespace ns_hkgpMesh_removeButterflies {
extern const char str_Butterflies_found[];  // "Butterflies found: "
extern const char str_GeometryProcessing_Mesh_hkgpMesh_cpp[];  // source file name for the report

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_PTR>
struct Edge
{
    EDGE next() const { return EDGE(m_triangle, (9 >> (m_index << 1)) & 3); }
    EDGE prev() const { return EDGE(m_triangle, (18 >> (m_index << 1)) & 3); }
    EDGE link() const
    {
        return EDGE(m_triangle->m_links[m_index]);
    }
    EDGE turnCw() const { return link().next(); }
    EDGE turnCcw() const { return prev().link(); }
    VERTEX* start() const { return m_triangle->m_vertices[m_index]; }
    bool isValid() const { return m_triangle != 0; }
    hkUlong uid() const { return hkUlong(m_triangle) + unsigned(m_index); }
    bool operator!=(const Edge& other) const { return uid() != other.uid(); }

    template <typename T>
    __forceinline bool applyFan(T& functor) const
    {
        const EDGE root(m_triangle, m_index);
        EDGE e = root;
        do
        {
            if (!functor(e))
                return false;
            e = e.turnCcw();
        } while (e.isValid() && e != root);
        if (!e.isValid())
        {
            for (e = root.turnCw(); e.isValid(); e = e.turnCw())
            {
                if (!functor(e))
                    return false;
            }
        }
        return true;
    }

    TRIANGLE* m_triangle;
    int m_index;
};
}

namespace hkgpMeshBase
{
struct BaseVertex;
struct Vertex;
struct Triangle;

struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
{
    Edge() {}
    explicit Edge(hkUlong uid)
    {
        m_index = int(uid & 3);
        m_triangle = reinterpret_cast<Triangle*>(uid & ~hkUlong(3));
    }
    Edge(Triangle* triangle, int index)
    {
        m_triangle = triangle;
        m_index = index;
    }
};

struct Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
    hkVector4f m_position;
    hkVector4f m_normal;
    hkVector4f m_data;
    hkVector4f m_userVector;
    int m_refs;
    int m_tag;
};

struct Triangle
{
    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];
    hkUlong m_links[3];
};
}

namespace hkgpAbstractMeshDefinitions
{
template <typename T, typename BASE, typename ALLOCATOR>
struct List
{
    struct Item;

    T* allocate(const T& value);

    void* m_allocator;
    T* m_used;
    int m_numUsed;
};
}

namespace hkGeometryProcessing
{
template <typename T, int N, typename ALLOCATOR>
struct PoolAllocator;
}

class hkgpMesh
{
public:
    typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex, 32, hkContainerHeapAllocator> VertexPool;
    typedef hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex, hkgpMeshBase::BaseVertex, VertexPool> VertexBaseList;
    typedef hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex, VertexBaseList::Item, VertexPool> VertexList;

    struct FanEdgeCollector
    {
        bool operator()(const hkgpMeshBase::Edge& e)
        {
            m_edges.pushBack(e);
            return true;
        }

        hkInplaceArray<hkgpMeshBase::Edge, 16> m_edges;
    };

    int removeButterflies(int tag);

    void* m_edgeData[2];
    VertexList m_vertices;
    hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Triangle, void, void> m_triangles;
};

// src: PC_PDB_2019 0x14194d4c0
int hkgpMesh::removeButterflies(int tag)
{
    int numButterflies = 0;
    for (hkgpMeshBase::Vertex* v = m_vertices.m_used; v; v = v->m_next)
        v->m_refs = 0;
    for (hkgpMeshBase::Triangle* t = m_triangles.m_used; t; t = t->m_next)
    {
        t->m_vertices[0]->m_refs++;
        t->m_vertices[1]->m_refs++;
        t->m_vertices[2]->m_refs++;
    }
    for (hkgpMeshBase::Triangle* t = m_triangles.m_used; t; t = t->m_next)
    {
        for (int i = 0; i < 3; ++i)
        {
            hkgpMeshBase::Edge e(t, i);
            FanEdgeCollector fan;
            hkgpMeshBase::Vertex* v = e.m_triangle->m_vertices[e.m_index];
            e.applyFan(fan);
            if (fan.m_edges.getSize() < v->m_refs)
            {
                hkgpMeshBase::Vertex* nv = m_vertices.allocate(*v);
                v->m_refs -= fan.m_edges.getSize();
                v->m_tag = tag;
                nv->m_refs = fan.m_edges.getSize();
                nv->m_tag = tag;
                for (int j = 0; j < fan.m_edges.getSize(); ++j)
                    fan.m_edges[j].m_triangle->m_vertices[fan.m_edges[j].m_index] = nv;
                ++numButterflies;
            }
        }
    }
    if (numButterflies)
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << str_Butterflies_found << numButterflies;
        hkError::messageReport(-1, reportBuf, str_GeometryProcessing_Mesh_hkgpMesh_cpp, 2411);
    }
    return numButterflies;
}
}   // namespace ns_hkgpMesh_removeButterflies

// @f4 0x14194f000  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:1798
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpMesh_buildPlaneIndices {
#define g_vectorfConstants g_vectorfConstants_2

// src: RTTI hkgpMeshBase template arguments; triangle list and plane layouts from mesh routines.
class hkgpMeshBase
{
public:
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        struct Vertex* m_vertices[3];
        hkUlong m_links[3];
        hkVector4f m_plane;
        int m_partId;
        int m_planeIndex;
        int m_material;
    };

    struct Edge
    {
        Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        Triangle* m_triangle;
        int m_index;
    };
};

class hkgpMesh : public hkReferencedObject, public hkgpMeshBase
{
public:
    int buildPlaneIndices(float normalThreshold, float distanceThreshold, bool matchMaterials);
    void fetchAreaSortedTriangles(hkArray<Triangle*>& triangles, bool resetPlaneIndices) const;

private:
    char m_vertexList[0x18];
    struct
    {
        void* m_pool;
        Triangle* m_head;
        int m_size;
    } m_triangles;
    char m_meshState[0x20];
    hkArray<hkVector4f> m_planes;
    hkArray<Triangle*> m_planeTriangles;
};

// src: PC_PDB_2019 0x14194f000
int hkgpMesh::buildPlaneIndices(float minCosAngle, float minDistance, bool stopAtMaterialBoundaries)
{
    m_planes.clear();
    m_planeTriangles.clear();
    if (m_triangles.m_size == 0)
    {
        return 0;
    }

    hkArray<Triangle*> triangles;
    fetchAreaSortedTriangles(triangles, true);
    hkArray<Edge> stack;
    const hkSimdFloat32 minNormalDot = hkSimdFloat32::fromFloat(minCosAngle);
    const hkSimdFloat32 maxDistance = hkSimdFloat32::fromFloat(minDistance);

    for (int triangleIndex = 0; triangleIndex < triangles.getSize(); ++triangleIndex)
    {
        Triangle* triangle = triangles[triangleIndex];
        if (triangle->m_planeIndex >= 0)
        {
            continue;
        }
        if (triangle->m_plane.isNormalized<3>(1e-4f))
        {
            hkVector4f plane;
            plane.load<4>(&triangle->m_plane(0));
            triangle->m_planeIndex = m_planes.getSize();
            stack.clear();
            const Edge firstEdge(triangle, 0);
            stack.pushBack(firstEdge);
            stack.pushBack(Edge(triangle, 1));
            stack.pushBack(Edge(triangle, 2));
            m_planes.pushBack(plane);
            m_planeTriangles.pushBack(triangle);

            while (stack.getSize() != 0)
            {
                const Edge& edge = stack[stack.getSize() - 1];
                const hkUlong link = edge.m_triangle->m_links[edge.m_index];
                stack.popBack();
                const int neighborEdge = static_cast<int>(link & 3);
                Triangle* neighbor = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
                if (neighbor && neighbor->m_planeIndex == -1 &&
                    (!stopAtMaterialBoundaries || neighbor->m_material == triangle->m_material))
                {
                    if (plane.dot<3>(neighbor->m_plane).isGreaterEqual(minNormalDot))
                    {
                        hkSimdFloat32 distance;
                        distance.setAbs(plane.getComponent<3>() - neighbor->m_plane.getComponent<3>());
                        if (!distance.isGreater(maxDistance))
                        {
                            neighbor->m_planeIndex = triangle->m_planeIndex;
                            const int edgeShift = 2 * neighborEdge;
                            stack.pushBack(Edge(neighbor, (0x09 >> edgeShift) & 3));
                            stack.pushBack(Edge(neighbor, (0x12 >> edgeShift) & 3));
                        }
                    }
                }
            }
        }
    }
    return m_planes.getSize();
}
}   // namespace ns_hkgpMesh_buildPlaneIndices
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141951510  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2449
namespace ns_hkgpMesh_bindEdge {
// src: PC_PDB_2019 mesh types; reasoned names for the linked lists and tagged adjacency.
struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
    };

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;

        static int nextIndex(int index)
        {
            // Two bits per index encode the successor sequence 1, 2, 0.
            return static_cast<int>((hkLong(9) >> (index << 1)) & 3);
        }

        bool isNaked() const
        {
            return (m_triangle->m_links[m_index] & ~hkUlong(3)) == 0;
        }

        Vertex* start() const
        {
            return m_triangle->m_vertices[m_index];
        }

        Vertex* end() const
        {
            return m_triangle->m_vertices[nextIndex(m_index)];
        }

        void bind(const Edge& other) const
        {
            if (m_triangle)
            {
                m_triangle->m_links[m_index] =
                    reinterpret_cast<hkUlong>(other.m_triangle) + static_cast<hkUint32>(other.m_index);
            }
        }
    };
};

// src: PC_PDB_2019 mesh base; reasoned names for the pool-backed lists.
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh
{
protected:
    virtual ~hkgpAbstractMesh();

    template <class Item>
    struct List
    {
        struct Pool;
        Pool* m_pools;
        Item* m_freeItems;
        Item* m_head;
    };

    List<Vertex> m_vertices;
    List<Triangle> m_triangles;
};

// src: PC_PDB_2019
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                                      hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
    bool bindEdge(hkgpMeshBase::Edge edge, bool onlyToNaked, bool mustMatch);
};

// src: PC_PDB_2019 0x141951510
bool hkgpMesh::bindEdge(hkgpMeshBase::Edge edge, bool onlyToNaked, bool mustMatch)
{
    const int sourceIndex = edge.m_index;
    hkgpMeshBase::Triangle* const sourceTriangle = edge.m_triangle;
    const hkBool requireNaked(onlyToNaked);
    if ((sourceTriangle->m_links[sourceIndex] & ~hkUlong(3)) == 0)
    {
        hkgpMeshBase::Vertex* start = sourceTriangle->m_vertices[sourceIndex];
        hkgpMeshBase::Vertex* end = sourceTriangle->m_vertices[hkgpMeshBase::Edge::nextIndex(sourceIndex)];
        hkgpMeshBase::Triangle* triangle = m_triangles.m_head;
        if (triangle)
        {
            do
            {
                int index = 0;
                do
                {
                    const hkgpMeshBase::Edge opposite = {triangle, index};
                    if ((!requireNaked || opposite.isNaked()) && opposite.end() == start && opposite.start() == end)
                    {
                        opposite.bind(edge);
                        edge.bind(opposite);
                        return true;
                    }
                } while (++index < 3);
                triangle = triangle->m_next;
            } while (triangle);
        }
        if (mustMatch)
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Unmatched edge";
            if (hkError::messageError(0x1fb636c8, assertBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 2469))
            {
                __debugbreak();
            }
        }
        return false;
    }
    return true;
}
}   // namespace ns_hkgpMesh_bindEdge

// @f4 0x141953b00  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2855
namespace ns_hkgpMesh_fixBindings {
struct hkgpMeshBase {
  struct Vertex;
  struct Triangle;
  struct Edge;
};

struct hkgpMeshBase::Triangle {
  Triangle *m_prev;
  Triangle *m_next;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
};
struct hkgpMeshBase::Edge {
  Triangle *m_triangle;
  unsigned m_index;

  Edge() {}

  Edge(Triangle *t, int i) : m_triangle(t), m_index(i) {}
  Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
  bool canBind(const Edge& b) const {
    return !b.m_triangle || (start() == b.m_triangle->m_vertices[(hkLong(9) >> (b.m_index*2)) & 3] &&
      m_triangle->m_vertices[(hkLong(9) >> (m_index*2)) & 3] == b.start());
  }
  Edge link() const {
    const hkUlong packed = m_triangle->m_links[int(m_index)];
    Edge result;
    result.m_index = unsigned(packed) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    return result;
  }
};
class hkgpMesh : public hkgpMeshBase {
  char m_vertexStorage[48];
  Triangle* m_triangles;
  char m_meshState[81];
  bool m_hasPerVertexNormals;
public:
  void fixBindings();
};
// src: PC_PDB_2019 0x141953b00
void hkgpMesh::fixBindings() {
  hkArray<Edge> nakedEdges;
  int numFixed = 0;
  nakedEdges.reserve(1024);
  for (Triangle* tri = m_triangles; tri; tri = tri->m_prev) {
    for (int i = 0; i < 3; ++i) {
      if (!Edge(tri,i).link().m_triangle) nakedEdges.pushBack(Edge(tri,i));
    }
  }
  int count = nakedEdges.getSize();
  for (int i = 0; i < nakedEdges.getSize(); ++i) {
    for (int j = i + 1; j < nakedEdges.getSize(); ++j) {
      Edge& a = nakedEdges[i];
      Edge& b = nakedEdges[j];
      if (a.canBind(b)) {
        a.m_triangle->m_links[int(a.m_index)] = hkUlong(b.m_triangle) + b.m_index;
        if (b.m_triangle) b.m_triangle->m_links[int(b.m_index)] = hkUlong(a.m_triangle) + a.m_index;
        nakedEdges.removeAt(j);
        ++numFixed;
        --i;
        break;
      }
    }
  }
  if (count) {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "Naked edges found: " << count << " fixed:" << (numFixed * 2);
    hkError::messageReport(-1,reportBuf,"GeometryProcessing\\Mesh\\hkgpMesh.cpp",2881);
  }
  m_hasPerVertexNormals = false;
}
}   // namespace ns_hkgpMesh_fixBindings

// @f4 0x141954350  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:2970
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpMesh_retriangulateFromPlanes {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK
struct hkStridedVertices
{
    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;

    int getSize() const { return m_numVertices; }

    hkStridedVertices(const hkArrayBase<hkVector4>& vertices) { set(vertices); }

    void set(const hkArrayBase<hkVector4>& vertices)
    {
        set(vertices.begin(), vertices.getSize());
    }

    template <typename T>
    void set(const T* vertices, int count)
    {
        m_vertices = reinterpret_cast<const hkReal*>(vertices);
        m_numVertices = count;
        m_striding = sizeof(T);
    }
};

// src: Havok 2014.1.0 SDK
struct hkGeometryProcessing
{
    template <typename T, int N, typename ALLOCATOR>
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

        PoolAllocator() : m_firstPool(0) {}
        ~PoolAllocator() { clear(); }

        T* allocate() { return new (allocateItem()) T(); }

        void release(T* object)
        {
            if (object)
            {
                object->~T();
                Item* item((Item*)object);
                Pool* pool((Pool*)item->m_pool);
                if (0 == --pool->m_used)
                    releasePool(pool);
            }
        }

        bool needRelease() const { return false; }

        void clear()
        {
            while (m_firstPool)
                releasePool(m_firstPool);
        }

    private:
        Pool* allocateNewPool();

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

        void releasePool(Pool* pool)
        {
            ALLOCATOR allocatorType;
            hkMemoryAllocator& allocator(allocatorType.get(0));
            if (pool->m_links[0]) pool->m_links[0]->m_links[1] = pool->m_links[1]; else m_firstPool = pool->m_links[1];
            if (pool->m_links[1]) pool->m_links[1]->m_links[0] = pool->m_links[0];
            pool->~Pool();
            allocator.blockFree(pool, sizeof(Pool));
        }

        Pool* m_firstPool;
    };
};

// src: Havok 2014.1.0 SDK
struct hkgpAbstractMeshDefinitions
{
    template <typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >
    struct List
    {
        struct Item : BASE
        {
            T* m_next;
            T* m_prev;
            Item() : BASE() {}
            T*& next() { return m_next; }
            T*& prev() { return m_prev; }
        };

        ALLOCATOR m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;

        List() : m_used(0), m_numUsed(0) {}
        ~List()
        {
            reset();
        }
        void reset()
        {
            if (m_allocator.needRelease())
            {
                while (m_used) release(m_used);
            }
            else
            {
                m_allocator.clear();
                m_used = 0;
                m_numUsed = 0;
            }
        }
        void release(T* item)
        {
            T* n = item->next();
            T* p = item->prev();
            if (n) n->prev() = p;
            if (p) p->next() = n; else m_used = n;
            m_numUsed--;
            m_allocator.release(item);
        }
        T* getFirst() const { return m_used; }
        T* allocate()
        {
            T* item = m_allocator.allocate();
            if (item)
            {
                item->prev() = 0;
                item->next() = m_used;
                if (m_used)
                    m_used->prev() = item;
                m_used = item;
                m_numUsed++;
            }
            return item;
        }
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : List<TRIANGLE, BASE>::Item
    {
        VERTEX m_vertices[3];
        hkUlong m_links[3];
        VERTEX& vertex(int i) { return m_vertices[i]; }
        hkUlong link(int i) const { return m_links[i]; }
        void setVertices(const VERTEX& a, const VERTEX& b, const VERTEX& c)
        {
            m_vertices[0] = a;
            m_vertices[1] = b;
            m_vertices[2] = c;
        }
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef VERTEX Vertex;
    typedef TRIANGLE Triangle;
    typedef EDGE Edge;
    hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase,
        hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> > m_vertices;
    hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase,
        hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> > m_triangles;
    virtual ~hkgpAbstractMesh() {}
};

// src: Havok 2014.1.0 SDK
struct hkgpTopology
{
    // src: Havok 2014.1.0 SDK hkgpTopology.h (packed Uid: HKGP_TOPOLOGY_UNPACKED_UID 0)
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i) { i = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); t = *(T**)&uid; }
    typedef hkUlong Uid;
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }
    template <typename EDGE, typename TRIANGLE, typename VERTEX>
    struct Edge
    {
        TRIANGLE* m_triangle;
        hkUint32 m_index;

        Edge() {}
        Edge(TRIANGLE* t, unsigned i) : m_triangle(t), m_index(i) {}
        Edge(const hkgpTopology::Uid& id) { hkgpTopology::unpackUid(id, m_triangle, m_index); }
        static unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }
        TRIANGLE* triangle() const { return m_triangle; }
        // src: Havok 2014.1.0 SDK hkgpTopology.h
        bool isValid() const { return (triangle() != 0); }
        bool isNaked() const { return (!link().isValid()); }
        int index() const { return (int)m_index; }
        VERTEX& start() const { return m_triangle->vertex(m_index); }
        VERTEX& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
    };
};

// src: Havok 2014.1.0 SDK
namespace __hkMatrix4UtilAlgo
{
    hkResult setInverse(const hkMatrix4f& m, hkMatrix4f& out, hkSimdFloat32Parameter epsilon);
}

// src: Havok 2014.1.0 SDK
struct hkgpTriangulatorBase
{
    struct VertexBase {};
    struct TriangleBase {};

    template <typename ALLOCATOR>
    struct DefaultEdgeData
    {
        hkInplaceArray<hkUlong, 2, ALLOCATOR> m_tags;
        explicit DefaultEdgeData(hkUlong tag) { m_tags.pushBack(tag); }
    };

    template <typename EDGEDATA, typename ALLOCATOR>
    struct SparseEdgeDataPolicy
    {
        struct EdgeDataHashTable;
        EdgeDataHashTable* m_edgeData;
        hkGeometryProcessing::PoolAllocator<EDGEDATA, 32, ALLOCATOR> m_edgeDataAllocator;
        SparseEdgeDataPolicy() : m_edgeData(0) {}
        ~SparseEdgeDataPolicy();
    };
};

template <typename ALLOCATOR, typename VERTEXBASE, typename TRIANGLEBASE,
          typename EDGEDATA, typename EDGEDATAPOLICY, int ORIENTATION, int ROOT_BITS, int BITS, int SETS>
class hkgpTriangulatorType : public hkReferencedObject
{
public:
    struct Vertex;

    // The low bit of the region determines whether a face is inside.
    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle, TRIANGLEBASE, Vertex*>
    {
        hkUint16 m_sets;
        hkUint16 m_constraints : 3;
        hkUint16 m_root : 1;
        hkUint16 m_marker : 1;
        hkUint16 m_region : 11;
    };

    struct Edge : hkgpTopology::Edge<Edge, Triangle, Vertex*> {};

    struct Location
    {
        int m_type;
        Edge m_edge;
    };

    struct Insertion
    {
        enum Type { SUCCESS = 0 };
        Type m_type;
        Edge m_edge;
    };

    typedef hkgpAbstractMesh<Edge, Vertex, Triangle, ALLOCATOR> Mesh;
    Mesh m_mesh;
    hkInplaceArray<Edge, 64, ALLOCATOR> m_stack;
    EDGEDATAPOLICY m_edgeDataPolicy;
    Triangle* m_roots[1 << (2 * ROOT_BITS)];
    int m_margin;
    hkUint8 m_status;
    hkMatrix4 m_localToWorld;
    hkMatrix4 m_worldToLocal;

    hkgpTriangulatorType()
    {
        m_status = 0;
        hkVector4 dmin, dmax;
        dmin.set(-1, -1, 0, 0);
        dmax.set(1, 1, 0, 0);
        setDomain(dmin, dmax, 0, true);
    }
    virtual ~hkgpTriangulatorType() { reset(); }

    enum { cfgBoundary = (1 << BITS) - 1 };

    // src: Havok 2014.1.0 SDK
    void setDomain(const hkVector4& dmin, const hkVector4& dmax, hkReal angle, bool margin)
    {
        m_margin = margin ? 1 : 0;
        hkSimdReal invExt;
        invExt.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(hkSimdReal::fromInt32(cfgBoundary - m_margin * 2));
        hkVector4 scl;
        hkSimdReal s, c;
        hkVector4Util::sinCos(hkSimdReal::fromFloat(angle), s, c);
        scl.setSub(dmax, dmin);
        scl.mul(invExt);

        hkSimdReal zero;
        zero.setZero();
        m_localToWorld.setIdentity();

        m_localToWorld.getColumn(0).set(c * scl.getComponent<0>(), -s * scl.getComponent<0>(), zero, zero);
        m_localToWorld.getColumn(1).set(s * scl.getComponent<1>(), c * scl.getComponent<1>(), zero, zero);
        hkVector4& column = m_localToWorld.getColumn(3);
        column.setSelect<hkVector4ComparisonMask::MASK_XY>(dmin, hkVector4::getConstant<HK_QUADREAL_0001>());

        __hkMatrix4UtilAlgo::setInverse(m_localToWorld, m_worldToLocal, zero);
        reset();
    }

    void setDomainFromPoints(const hkStridedVertices& points, const hkMatrix4& worldToXYPlane, bool margin, bool keepRatio)
    {
        /* Calculate domain bounds */
        hkVector4 dmin;
        dmin.setConstant<HK_QUADREAL_MAX>();
        hkVector4 dmax;
        dmax.setConstant<HK_QUADREAL_MINUS_MAX>();
        for (int i = 0, ni = points.getSize(); i < ni; ++i)
        {
            hkVector4 tp;
            hkVector4 vt;
            vt.load<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffsetConst(points.m_vertices, i * points.m_striding));
            vt.zeroComponent<3>(); // avoid calc with NaNs
            worldToXYPlane.transformPosition(vt, tp);
            dmin.setMin(dmin, tp);
            dmax.setMax(dmax, tp);
        }
        /* Fixup zero bounds */
        {
            const hkSimdReal minExtend = hkSimdReal::getConstant<HK_QUADREAL_EPS>() * hkSimdReal::fromFloat(100.0f);
            hkVector4 diff;
            diff.setSub(dmax, dmin);
            hkVector4 minExtendV;
            minExtendV.setAll(minExtend);
            const hkVector4Comparison diffLTminExtend = diff.less(minExtendV);
            hkVector4 minSub;
            minSub.setSub(dmin, minExtend);
            hkVector4 maxAdd;
            maxAdd.setAdd(dmax, minExtend);
            dmin.setSelect(diffLTminExtend, minSub, dmin);
            dmax.setSelect(diffLTminExtend, maxAdd, dmax);
        }
        /* Keep ratio */
        hkVector4 extents;
        extents.setSub(dmax, dmin);
        if (keepRatio)
        {
            if (extents.getComponent<0>().isGreater(extents.getComponent<1>()))
            {
                const hkSimdReal half = (extents.getComponent<0>() - extents.getComponent<1>()) * hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
                dmin.setComponent<1>(dmin.getComponent<1>() - half);
                dmax.setComponent<1>(dmax.getComponent<1>() + half);
                extents.broadcast<0>();
            }
            else
            {
                const hkSimdReal half = (extents.getComponent<1>() - extents.getComponent<0>()) * hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
                dmin.setComponent<0>(dmin.getComponent<0>() - half);
                dmax.setComponent<0>(dmax.getComponent<0>() + half);
                extents.broadcast<1>();
            }
        }
        /* Evaluate transforms */
        m_margin = margin ? 1 : 0;
        hkVector4 ext;
        ext.setAll(hkSimdReal::fromInt32(cfgBoundary - m_margin * 2));
        ext.div<HK_ACC_MID, HK_DIV_SET_ZERO>(extents);
        ext.setComponent<2>(hkSimdReal::getConstant<HK_QUADREAL_1>());
        ext.setComponent<3>(hkSimdReal::getConstant<HK_QUADREAL_1>());
        hkMatrix4 trs;
        trs.setDiagonal(ext);
        hkVector4 offDiag;
        offDiag.setAll(hkSimdReal::fromInt32(m_margin));
        offDiag.subMul(dmin, ext);
        hkVector4 col3;
        col3.setSelect<hkVector4ComparisonMask::MASK_XY>(offDiag, trs.getColumn<3>());
        trs.setColumn<3>(col3);
        m_worldToLocal.setMul(trs, worldToXYPlane);
        __hkMatrix4UtilAlgo::setInverse(m_worldToLocal, m_localToWorld, hkSimdReal::getConstant<HK_QUADREAL_0>());
        reset();
    }

    void setDomainFromPlanarPoints(const hkStridedVertices& points, hkVector4Parameter planeNormal, bool margin, bool keepRatio, bool useMainAxis)
    {
        hkMatrix4 mat;
        mat.setIdentity();
        if (useMainAxis)
        {
            int majorAxis = planeNormal.getIndexOfMaxAbsComponent<3>();
            hkVector4 t = mat.getColumn<2>();
            mat.setColumn<2>(mat.getColumn(majorAxis));
            mat.setColumn(majorAxis, t);
            if (majorAxis < 2 && planeNormal.getComponent(majorAxis).isGreaterZero())
            {
                hkVector4 c0;
                c0.setNeg<4>(mat.getColumn<0>());
                hkVector4 c1;
                c1.setNeg<4>(mat.getColumn<1>());
                mat.setColumn<0>(c0);
                mat.setColumn<1>(c1);
            }
            else if (majorAxis == 2 && planeNormal.getComponent(majorAxis).isLessZero())
            {
                hkVector4 c0;
                c0.setNeg<4>(mat.getColumn<0>());
                mat.setColumn<0>(c0);
            }
        }
        else
        {
            const hkVector4& xyPlane = hkVector4::getConstant<HK_QUADREAL_0010>();
            hkQuaternion rot;
            hkQuaternionUtil::_computeShortestRotation(planeNormal, xyPlane, rot);
            hkTransform trs;
            trs.setRotation(rot);
            trs.setTranslation(hkVector4::getZero());
            mat.set(trs);
        }

        setDomainFromPoints(points, mat, margin, keepRatio);
    }

    void reset(bool createDomainTriangulation = true);
    Location locateVertex(int, int) const;
    Insertion insertVertex(int, int, bool, const Location&, bool);
    Insertion insertEdge(int, int, int, int, bool, const EDGEDATA*);
    Insertion insertEdge(const Vertex& v0, const Vertex& v1, bool conform, const EDGEDATA* data)
    {
        return insertEdge(v0.m_x, v0.m_y, v1.m_x, v1.m_y, conform, data);
    }

    Insertion insertEdge(const Vertex& v0, const Vertex& v1, bool conform, const EDGEDATA& data)
    {
        return insertEdge(v0, v1, conform, &data);
    }

    int partition();
    void conformEdges();

    void quantize(hkVector4Parameter v, Vertex& result) const
    {
        const int bmi = m_margin;
        const int bmx = cfgBoundary - m_margin;
        hkVector4 negRound, posRound, rounded;
        negRound.setSub(v, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
        posRound.setAdd(v, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
        rounded.setSelect(v.lessZero(), negRound, posRound);
        hkIntVector roundedInt;
        roundedInt.setConvertF32toS32(rounded);
        result.m_x = hkMath::clamp(int(roundedInt.getU32<0>()), bmi, bmx);
        result.m_y = hkMath::clamp(int(roundedInt.getU32<1>()), bmi, bmx);
    }

    void transformUnquantized(hkVector4Parameter v, hkVector4& x) const
    {
        m_worldToLocal.transformPosition(v, x);
    }

    void transform(hkVector4Parameter v, Vertex& result) const
    {
        hkVector4 x;
        transformUnquantized(v, x);
        quantize(x, result);
    }

    Insertion insertVertex(int x, int y, bool conform)
    {
        const Location location(locateVertex(x, y));
        return insertVertex(x, y, conform, location, false);
    }

    Insertion insertVertex(const Vertex& v, bool conform)
    {
        return insertVertex(v.m_x, v.m_y, conform);
    }
};

template <typename ALLOCATOR, typename VERTEXBASE, typename TRIANGLEBASE,
          typename EDGEDATA, typename EDGEDATAPOLICY, int ORIENTATION, int ROOT_BITS, int BITS, int SETS>
struct hkgpTriangulatorType<ALLOCATOR, VERTEXBASE, TRIANGLEBASE, EDGEDATA, EDGEDATAPOLICY,
                            ORIENTATION, ROOT_BITS, BITS, SETS>::Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex, VERTEXBASE>
{
    int m_x, m_y;
    hkUlong m_constraint : 1;
    hkUlong m_marker : 1;
    hkUlong m_data : 62;
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> EdgeData;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase,
    hkgpTriangulatorBase::TriangleBase, EdgeData,
    hkgpTriangulatorBase::SparseEdgeDataPolicy<EdgeData, hkContainerHeapAllocator>,
    -1, 4, 15, 0> Triangulator;

// src: PC_PDB_2019 0x141954350
// Vertex and triangle fields inferred from mesh access and pool allocation.
struct hkgpMeshBase
{
    struct VertexBase {};
    struct TriangleBase {};

    struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        int m_index;
        hkVector4 m_position;
    };
    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBase, Vertex*>
    {
        // src: Havok 2013.2 SDK hkgpMesh.h
        hkVector4& position(int i) { return (vertex(i)->m_position); }

        hkVector4 m_plane;
        int m_index;
        int m_planeIndex;
        int m_material;
        hkUlong m_data;
    };
    struct Edge : hkgpTopology::Edge<Edge, Triangle, Vertex*>
    {
        Edge(Triangle* t, unsigned i) : hkgpTopology::Edge<Edge, Triangle, Vertex*>(t, i) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Triangle, Vertex*>(id) {}
    };
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle>
{
public:
    struct IConvexOverlap;
    const IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4> m_randSamples;
    hkArray<hkVector4> m_planes;
    hkArray<Triangle*> m_planeRoots;
    class hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;

    void remapPlaneIndex(int, int);
    void removePlaneTriangles(int);
    int removeOrphanVertices();
    void rebuildTrianglesTree(float);
    void retriangulateFromPlanes();
};

// src: PC_PDB_2019 0x141954350
void hkgpMesh::retriangulateFromPlanes()
{
    // Move superseded triangles to a single unused plane index for removal.
    const int retiredPlane = m_planes.getSize();
    if (!retiredPlane)
        return;

    hkArray<hkArray<Edge> > planesBoundaries;
    hkArray<int> planesMaterials;
    planesBoundaries.setSize(m_planes.getSize());
    planesMaterials.setSize(m_planes.getSize(), -1);

    // Keep only edges with no neighbor on the same plane.
    for (Triangle* t = m_triangles.getFirst(); t; t = t->next())
    {
        const int plane = t->m_planeIndex;
        if (plane < 0)
            continue;
        planesMaterials[plane] = t->m_material;
        for (int i = 0; i < 3; ++i)
        {
            Edge e(t, i);
            if (e.isNaked() || e.link().triangle()->m_planeIndex != plane)
                planesBoundaries[plane].pushBack(e);
        }
    }

    for (int plane = 0; plane < planesBoundaries.getSize(); ++plane)
    {
        const hkArray<Edge>& boundary = planesBoundaries[plane];
        hkArray<hkVector4> allVertices;
        allVertices.setSize(boundary.getSize());
        for (int i = 0; i < boundary.getSize(); ++i)
            allVertices[i] = boundary[i].triangle()->position(boundary[i].index());

        Triangulator triangulator;
        triangulator.setDomainFromPlanarPoints(allVertices, m_planes[plane], true, true, false);
        for (int i = 0; i < allVertices.getSize(); ++i)
        {
            Triangulator::Vertex v;
            triangulator.transform(allVertices[i], v);
            Triangulator::Insertion ins = triangulator.insertVertex(v, true);
            if (ins.m_type == Triangulator::Insertion::SUCCESS)
                ins.m_edge.start()->m_data = i;
        }

        for (int i = 0; i < boundary.getSize(); ++i)
        {
            Triangulator::Vertex a, b;
            triangulator.transform(boundary[i].triangle()->position(boundary[i].index()), a);
            triangulator.transform(boundary[i].end()->m_position, b);
            EdgeData data(reinterpret_cast<hkUlong>(&boundary[i]));
            triangulator.insertEdge(a, b, true, data);
        }

        if (triangulator.partition() > 1)
        {
            triangulator.conformEdges();
            remapPlaneIndex(plane, retiredPlane);
            for (Triangulator::Triangle* t = triangulator.m_mesh.m_triangles.getFirst(); t; t = t->next())
            {
                if (!(t->m_region & 1))
                    continue;

                Vertex* a = boundary[int(t->vertex(0)->m_data)].start();
                Vertex* b = boundary[int(t->vertex(1)->m_data)].start();
                Vertex* c = boundary[int(t->vertex(2)->m_data)].start();
                Triangle* replacement = m_triangles.allocate();
                replacement->m_index = -1;
                for (int j = 0; j < 3; ++j)
                    replacement->m_links[j] = 0;
                replacement->m_plane = m_planes[plane];
                replacement->m_planeIndex = plane;
                replacement->m_material = planesMaterials[plane];
                replacement->setVertices(a, b, c);
            }
        }
    }

    removePlaneTriangles(retiredPlane);
    removeOrphanVertices();
    rebuildTrianglesTree(0.0f);
    m_hasPerVertexNormals = false;
}
}   // namespace ns_hkgpMesh_retriangulateFromPlanes
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141955010  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:3064
namespace ns_hkgpMesh_enumerateTriangleOverlaps {
namespace hkAabbUtil
{
void calcAabb(const hkVector4f* points, int count, hkAabb& bounds);
}

hkUint32 hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

struct hkgpMeshBase
{
    struct MeshVertex
    {
        unsigned char m_vertexLinks[0x20];
        hkVector4f m_position;
    };

    struct Triangle
    {
        unsigned char m_triangleLinks[0x10];
        MeshVertex* m_vertices[3];
    };
};

namespace hkgpMeshInternals
{
struct SimpleCollector : hkArray<hkgpMeshBase::Triangle*>
{
};
}

namespace hkcdDynamicTree
{
struct DynamicStoragePtr;
template <typename Storage> struct Tree;
}

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        T* buffer = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_data = buffer;
        m_localData = buffer;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localData == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localData, m_initialCapacity);
    }

private:
    T* m_localData;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks
{
    template <int MinCapacity, typename T>
    struct Dynamic : hkLocalArray<T>
    {
        explicit __forceinline Dynamic(int capacity)
            : hkLocalArray<T>(capacity > MinCapacity ? capacity : MinCapacity)
        {
        }

        __forceinline ~Dynamic() {}
    };
}

template <template <int, typename> class StackPolicy, int StackCapacity, int Options>
struct hkcdTreeQueries
{
    template <typename Collector>
    struct AabbOverlapsWithEarlyExitWrapper
    {
        __forceinline AabbOverlapsWithEarlyExitWrapper(const hkAabb& aabb, Collector& collector)
        {
            m_aabb = aabb;
            m_collector = &collector;
            m_continue = 1;
        }

        Collector* m_collector;
        hkBool32 m_continue;
        hkAabb m_aabb;
    };

    template <typename Tree, typename Stack, typename Visitor>
    static void unary(const Tree& tree, Stack& stack, Visitor& visitor);

    template <typename Tree, typename Collector>
    static __forceinline void aabbOverlapsWithEarlyExit(const Tree& tree, const hkAabb& aabb, Collector& collector)
    {
        AabbOverlapsWithEarlyExitWrapper<Collector> visitor(aabb, collector);
        StackPolicy<StackCapacity, hkUint64> stack(StackCapacity);
        unary(tree, stack, visitor);
    }
};

class hkgpMesh
{
public:
    void enumerateTriangleOverlaps(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                                   hkArray<hkgpMeshBase::Triangle*>& overlaps) const;

private:
    unsigned char m_meshBase[0x48];
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>* m_trianglesTree;
};

static inline void copyPosition(const hkVector4f& source, hkVector4f& destination)
{
    const hkQuadFloat32 value = _mm_load_ps(source.getQuad().m128_f32);
    _mm_store_si128(reinterpret_cast<__m128i*>(&destination.getQuad()), _mm_castps_si128(value));
}

// src: PC_PDB_2019 0x141955010
void hkgpMesh::enumerateTriangleOverlaps(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                                       hkArray<hkgpMeshBase::Triangle*>& triangles) const
{
    hkVector4f triangle[3];
    copyPosition(a, triangle[0]);
    copyPosition(b, triangle[1]);
    copyPosition(c, triangle[2]);
    hkAabb aabb;
    hkgpMeshInternals::SimpleCollector collector;
    hkAabbUtil::calcAabb(triangle, 3, aabb);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsWithEarlyExit(*m_trianglesTree, aabb,
                                                                                  collector);

    for (int i = 0; i < collector.getSize(); ++i) {
        hkVector4f triangle2[3];
        copyPosition(collector[i]->m_vertices[0]->m_position, triangle2[0]);
        copyPosition(collector[i]->m_vertices[1]->m_position, triangle2[1]);
        copyPosition(collector[i]->m_vertices[2]->m_position, triangle2[2]);
        if (hkcdIntersectTriangleTriangle(triangle, triangle2)) {
            triangles.pushBack(collector[i]);
        }
    }
}
}   // namespace ns_hkgpMesh_enumerateTriangleOverlaps

// @f4 0x1419552b0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:3081
namespace ns_hkgpMesh_checkTriangleOverlap {
// hkLocalArray: an hkArray whose first buffer comes from the memory router's
// stack allocator.  // src: PDB 1.10.155
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->clear();
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkgpMeshInternals
{
    // Tests whether a triangle overlaps the mesh's triangle tree.
    struct TriangleOverlap
    {
        int m_found;
        hkVector4f m_vertices[3];
    };
}

// Wraps a query functor so the tree walk stops at the first hit.
template <typename Query>
struct AabbOverlapsWithEarlyExitWrapper
{
    Query* m_query;
    hkBool32 m_continue;
    hkAabb m_aabb;
};

namespace hkAabbUtil
{
    void calcAabb(const hkVector4f* vertices, int numVertices, hkAabb& aabb);
}

extern "C" void hkcdTreeQueries_unary_TriangleOverlap(const void* tree, void* stack, void* query);

class hkgpMesh
{
public:
    unsigned int checkTriangleOverlap(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c) const;

private:
    unsigned char m_baseClass[0x48];
    const void* m_trianglesTree;   // 0x48
};

// src: PC_PDB_2019 0x1419552b0
unsigned int hkgpMesh::checkTriangleOverlap(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c) const
{
    hkgpMeshInternals::TriangleOverlap overlap;
    hkAabb aabb;
    AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::TriangleOverlap> query;

    overlap.m_found = 0;
    overlap.m_vertices[0] = a;
    overlap.m_vertices[1] = b;
    overlap.m_vertices[2] = c;
    hkAabbUtil::calcAabb(overlap.m_vertices, 3, aabb);

    query.m_aabb = aabb;
    query.m_query = &overlap;
    query.m_continue = 1;

    const void* trianglesTree = m_trianglesTree;

    {
        hkLocalArray<unsigned __int64> stackInstance(64);
        hkcdTreeQueries_unary_TriangleOverlap(trianglesTree, &stackInstance, &query);
    }

    return overlap.m_found;
}
}   // namespace ns_hkgpMesh_checkTriangleOverlap

// @f4 0x141955940  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:3244
namespace ns_hkgpMesh_countFanPlanes {
namespace hkgpTopology
{
    template <typename EdgeType, typename Vertex, typename Triangle, typename Link>
    struct Edge
    {
        Edge() {}
        Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        bool isValid() const { return m_triangle != 0; }

        Link getPackedLink() const
        {
            return reinterpret_cast<Link>(reinterpret_cast<hkUlong>(m_triangle) + static_cast<hkUint32>(m_index));
        }

        bool operator==(const EdgeType& other) const
        {
            return getPackedLink() == other.getPackedLink();
        }

        EdgeType getPrev() const { return EdgeType(m_triangle, (0x12 >> (2 * m_index)) & 3); }
        EdgeType getNext() const { return EdgeType(m_triangle, (0x09 >> (2 * m_index)) & 3); }

        EdgeType getLink() const
        {
            const hkUlong link = reinterpret_cast<hkUlong>(m_triangle->m_links[m_index]);
            EdgeType result;
            result.m_index = static_cast<int>(link) & 3;
            result.m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
            return result;
        }

        template <typename Policy>
        __forceinline bool applyFan(Policy& policy) const
        {
            const EdgeType start(m_triangle, m_index);
            EdgeType current(start);
            for (;;) {
                if (!policy(current)) {
                    return false;
                }
                current = current.getPrev().getLink();
                if (!current.isValid()) {
                    break;
                }
                if (current == start) {
                    return true;
                }
            }

            for (current = start.getLink().getNext(); current.isValid(); current = current.getLink().getNext()) {
                if (!policy(current)) {
                    return false;
                }
            }
            return true;
        }

        Triangle* m_triangle;
        int m_index;
    };
}

struct hkgpMeshBase
{
    struct Vertex;
    struct Triangle;

    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Triangle*>
    {
        Edge() {}
        Edge(Triangle* triangle, int index) : hkgpTopology::Edge<Edge, Vertex, Triangle, Triangle*>(triangle, index) {}
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        Triangle* m_links[3];
        char m_planeData[0x14];
        int m_planeIndex;
    };
};

class hkgpMesh
{
public:
    struct FanEdgeCollector
    {
        bool operator()(const hkgpMeshBase::Edge& edge)
        {
            m_edges.pushBack(edge);
            return true;
        }

        __forceinline int countPlanes() const
        {
            hkPointerMap<hkUlong, int> planes;
            planes.reserve(16);
            for (int i = 0; i < m_edges.getSize(); ++i) {
                if (!planes.getWithDefault(m_edges[i].m_triangle->m_planeIndex, 0)) {
                    planes.insert(m_edges[i].m_triangle->m_planeIndex, 1);
                }
            }
            return planes.getSize();
        }

        hkInplaceArray<hkgpMeshBase::Edge, 16> m_edges;
    };

    int countFanPlanes(hkgpMeshBase::Edge edge) const;
};

// src: shared mesh symbols (reasoned from the fan collector and plane remapping)
int hkgpMesh::countFanPlanes(hkgpMeshBase::Edge edge) const
{
    FanEdgeCollector fan;
    edge.applyFan(fan);
    return fan.countPlanes();
}
}   // namespace ns_hkgpMesh_countFanPlanes

// @f4 0x141955d50  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:3274
namespace ns_hkgpMesh_checkEdgeCollapseConvex {
struct hkgpMeshBase {
  struct Vertex;
  struct Triangle;
  struct Edge;
};

struct hkgpMeshBase::Triangle {
  Triangle *m_prev;
  Triangle *m_next;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
};
struct hkgpMeshBase::Edge {
  Triangle *m_triangle;
  unsigned m_index;

  Edge() {}

  Edge(Triangle *t, int i) : m_triangle(t), m_index(i) {}
  Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
  Edge next() const { return Edge(m_triangle, (9 >> (m_index * 2)) & 3); }
  Edge prev() const { return Edge(m_triangle, (18 >> (m_index * 2)) & 3); }
  Edge link() const {
    const hkUlong packed = m_triangle->m_links[int(m_index)];
    Edge result;
    result.m_index = unsigned(packed) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    return result;
  }
  bool operator!=(const Edge &other) const {
    return hkUlong(m_triangle) + unsigned(m_index) !=
           hkUlong(other.m_triangle) + unsigned(other.m_index);
  }
};
class hkgpMesh : public hkgpMeshBase {
public:
  struct FanEdgeCollector {
    hkInplaceArray<Edge, 16> m_edges;
    bool operator()(const Edge &edge) {
      m_edges.pushBack(edge);
      return true;
    }
  };
  hkBool checkEdgeCollapseConvex(const FanEdgeCollector& fan, Edge edge) const;
  hkBool checkEdgeCollapseConvex(Edge edge) const;
};
// src: PC_PDB_2019 0x141955d50
hkBool hkgpMesh::checkEdgeCollapseConvex(Edge edge) const {
  FanEdgeCollector fan;
    Edge start(edge.m_triangle, edge.m_index);
    Edge cursor = start;
    do {
      fan(cursor);
      cursor = cursor.prev().link();
    } while (cursor.m_triangle && cursor != start);
    if (!cursor.m_triangle) {
      cursor = start.link().next();
      while (cursor.m_triangle) {
        fan(cursor);
        cursor = cursor.link().next();
      }
    }
  return checkEdgeCollapseConvex(fan, edge);
}
}   // namespace ns_hkgpMesh_checkEdgeCollapseConvex

// @f4 0x1419566e0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:3290
namespace ns_hkgpMesh_computeQEM {
struct hkgpMeshBase {
  struct Vertex;
  struct Triangle;
  struct Edge;
};

struct hkgpMeshBase::Vertex {
  Vertex *m_prev;
  Vertex *m_next;
  hkVector4f m_source, m_position, m_normal, m_data;
  int m_refs, m_tag;
};
struct hkgpMeshBase::Triangle {
  Triangle *m_prev;
  Triangle *m_next;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
};
struct hkgpMeshBase::Edge {
  Triangle *m_triangle;
  unsigned m_index;

  Edge() {}

  Edge(Triangle *t, int i) : m_triangle(t), m_index(i) {}
  Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
  Vertex *end() const { return m_triangle->m_vertices[(hkLong(9) >> (m_index * 2)) & 3]; }
  Vertex *apex() const { return m_triangle->m_vertices[(hkLong(18) >> (m_index * 2)) & 3]; }
  Edge next() const { return Edge(m_triangle, (9 >> (m_index * 2)) & 3); }
  Edge prev() const { return Edge(m_triangle, (18 >> (m_index * 2)) & 3); }
  Edge link() const {
    const hkUlong packed = m_triangle->m_links[int(m_index)];
    Edge result;
    result.m_index = unsigned(packed) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    return result;
  }
  template <class Collector>
  __forceinline bool applyFan(Collector &collector) const {
    Edge start(m_triangle, m_index);
    Edge cursor = start;
    do {
      if (!collector(cursor))
        return false;
      cursor = cursor.prev().link();
    } while (cursor.m_triangle && cursor != start);
    if (!cursor.m_triangle) {
      cursor = start.link().next();
      while (cursor.m_triangle) {
        if (!collector(cursor))
          return false;
        cursor = cursor.link().next();
      }
    }
    return true;
  }
  bool operator!=(const Edge &other) const {
    return hkUlong(m_triangle) + unsigned(m_index) !=
           hkUlong(other.m_triangle) + unsigned(other.m_index);
  }
};
class hkgpMesh : public hkgpMeshBase {
public:
  struct FanEdgeCollector {
    hkInplaceArray<Edge, 16> m_edges;
    bool operator()(const Edge &edge) {
      m_edges.pushBack(edge);
      return true;
    }
  };
  void computeQEM(Edge e);
};

// src: PC_PDB_2019 0x1419566e0
void hkgpMesh::computeQEM(Edge e) {
  hkSimdFloat32 area, error;
  error.setZero();
  area.setZero();
  FanEdgeCollector fan;
  e.applyFan(fan);
  const auto& edges = fan.m_edges;
  for (int i = 0; i < edges.getSize(); ++i) {
    Edge edge = edges[i];
    const Triangle &tri = *edge.m_triangle;
    hkVector4f a, b, normal;
    a.setSub(tri.m_vertices[1]->m_position, tri.m_vertices[0]->m_position);
    b.setSub(tri.m_vertices[2]->m_position, tri.m_vertices[0]->m_position);
    normal.setCross(a, b);
    area.add(normal.length<3>());
    const hkUlong packed = tri.m_links[int(edge.m_index)];
    if (packed >> 2) {
      const hkVector4f pivot = edge.start()->m_position;
      const hkVector4f coords[2] = {edge.end()->m_position, edge.apex()->m_position};
      hkMatrix3f matrix;
      const Edge neighbor = edge.link();
      const hkVector4f oppositePosition = neighbor.apex()->m_position;
      matrix.getColumn(0).setSub(coords[0], pivot);
      matrix.getColumn(1).setSub(coords[1], pivot);
      matrix.getColumn(2).setSub(oppositePosition, pivot);
      const hkSimdFloat32 vol = hkMatrix3f(matrix).getDeterminant();
      error.addMul(vol, vol);
    }
  }
  e.start()->m_data.setComponent<0>(error / area);
}
}   // namespace ns_hkgpMesh_computeQEM

// @f4 0x1419572c0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:3093
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_getLoopSurfaceArea {
// getLoopSurfaceArea: getLoopSurfaceArea  // src: Havok 2014.1.0 SDK, hkInternal.lib (hkgpMesh.obj; its symbol and variable
// records). File-static in the original unit; the shared map does not name it, so it goes under its placeholder with
// external linkage.
// Written after the Havok 2014.1.0 SDK (Common/Internal/GeometryProcessing/Topology/hkgpTopology.h and .inl).
// Surface area measure of a loop of mesh edges: collects the start and end vertex of every edge, takes the bounding box
// of those points and returns the sum of its three extents (zero for an empty loop).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PDB 1.10.155 (class, struct and member names, layouts; gaps named by their offset); private stand-ins until
// include/ has the classes
struct hkgpMeshBase
{
    struct Vertex
    {
        unsigned char unknown000[0x20];
        hkVector4f m_position;
        unsigned char unknown030[0x30];
    };

    struct Triangle
    {
        unsigned char unknown000[0x10];
        Vertex* m_vertices[3];
        unsigned char unknown028[0x48];

        Vertex& vertex(int i) const { return *m_vertices[i]; }
    };

    // src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h (hkgpTopology::Edge)
    struct Edge
    {
        static unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }

        Vertex& start() const { return m_triangle->vertex(m_index); }
        Vertex& end() const { return m_triangle->vertex(ip1mod3(m_index)); }

        Triangle* m_triangle;
        unsigned int m_index;
    };
};

namespace hkAabbUtil
{
    void calcAabb(const hkVector4f* vertices, int numVertices, hkAabb& aabbOut);
}

hkSimdReal getLoopSurfaceArea(const hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& loop)
{
    if (loop.getSize() != 0)
    {
        hkArray<hkVector4f, hkContainerHeapAllocator> vertices;
        vertices.reserve(loop.getSize() * 2);
        for (int i = 0; i < loop.getSize(); i++)
        {
            // Q14: startPos and endPos are not in the PDB; binding the two positions to references first is the form that
            // matches (pushing them straight from the edge does not)
            const hkVector4f& startPos = loop[i].start().m_position;
            vertices.pushBack(startPos);
            const hkVector4f& endPos = loop[i].end().m_position;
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
}   // namespace ns_getLoopSurfaceArea
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419579c0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:457
namespace ns_hkcdTreeQueries_allPairs_Tree {
namespace hkcdDynamicTree
{
struct DynamicStoragePtr;

template <class Storage>
struct Tree
{
    struct Node;
    struct NodeContext;
    typedef Node* Slot;
};
}

struct TrianglePairCollector;

template <class Element>
class hkLocalArray : public hkArray<Element>
{
public:
    explicit hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<Element>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

private:
    Element* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks
{
template <int Capacity, class Slot>
struct Dynamic : hkLocalArray<Slot>
{
    explicit Dynamic(int depth = 0)
        : hkLocalArray<Slot>(hkMath::max2(depth, Capacity))
    {
    }

    __forceinline ~Dynamic() {}
};
}

template <template <int, class> class Stack, int Capacity, int Flags>
struct hkcdTreeQueries
{
    template <class TreeA, class TreeB>
    struct SlotPair
    {
        typename TreeA::Slot m_first;
        typename TreeB::Slot m_second;
    };

    template <class Collector>
    struct AllPairsWrapper
    {
        Collector& m_collector;
    };

    template <class TreeA, class TreeB, class StackType, class Query>
    static void binary(bool selfQuery, const TreeA& first, const TreeB& second, StackType& stack, Query& query,
                       const typename TreeA::NodeContext* firstContext, const typename TreeB::NodeContext* secondContext);

    template <class TreeA, class TreeB, class Collector>
    static void allPairs(const TreeA& first, const TreeB& second, Collector& collector);
};

// src: PC_PDB_2019 0x1419579c0
template <template <int, class> class Stack, int Capacity, int Flags>
template <class TreeA, class TreeB, class Collector>
void hkcdTreeQueries<Stack, Capacity, Flags>::allPairs(const TreeA& treeA, const TreeB& treeB, Collector& collector)
{
    AllPairsWrapper<Collector> wrapper = {collector};
    Stack<Capacity, SlotPair<TreeA, TreeB> > stack;
    binary(false, treeA, treeB, stack, wrapper, 0, 0);
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> Tree;

template void Queries::allPairs<Tree, Tree, TrianglePairCollector>(
    const Tree&, const Tree&, TrianglePairCollector&);
}   // namespace ns_hkcdTreeQueries_allPairs_Tree

// @f4 0x141959630  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:420
namespace ns_hkcdTreeQueries_closest_Tree_DynamicStoragePtr {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int elemSize);
};


struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};
    __forceinline hkMemoryAllocator& get() const;
};

extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get() const
{
    return hkContainerHeapAllocator_s_alloc;
}


template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() : hkArrayBase<T>() {}
    __forceinline ~hkArray()
    {
        int capFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if (capFlags >= 0) {
            Allocator().get().bufFree(this->m_data, (capFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
    }
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;

    __forceinline explicit hkLocalArray(int capacity)
        : hkArray<T, hkContainerHeapAllocator>(), m_initialCapacity(capacity)
    {
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(alloc->fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        alloc->fastBlockFree(localMem, bytes);
    }
};




namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
}

namespace hkcdDynamicTree { struct DynamicStoragePtr {}; template <class S> struct Tree { typedef uint64_t NodeHandle; }; }
struct NearestFeaturePolicy {};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct ClosestFromPointWrapper {
        QUERY* m_query;
        hkVector4f m_point;
        hkSimdFloat32 m_bestDistanceSquared;
        uint32_t m_hasHit;

        __forceinline ClosestFromPointWrapper(const hkVector4f& point, QUERY& query, const hkSimdFloat32& initDistSq)
            : m_query(&query), m_hasHit(0)
        {
            m_point = point;
            m_bestDistanceSquared = initDistSq;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper);

    template <class TREE, class WRAPPER>
    static __forceinline void unary(const TREE& tree, WRAPPER& wrapper)
    {
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }

    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(
        const TREE& tree,
        const hkVector4f& point,
        QUERY& query,
        const hkSimdFloat32& initialDistanceSquared);
};

// src: PC_PDB_2019 0x141959630
template <>
template <>
hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,
    NearestFeaturePolicy >(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>& tree,
    const hkVector4f& point,
    NearestFeaturePolicy& query,
    const hkSimdFloat32& initialDistanceSquared)
{
    ClosestFromPointWrapper<NearestFeaturePolicy > masterQuery(point, query, initialDistanceSquared);
    unary(tree, masterQuery);
    return masterQuery.m_bestDistanceSquared;
}
}   // namespace ns_hkcdTreeQueries_closest_Tree_DynamicStoragePtr

// @f4 0x14195d460  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_CollideShapeTriangle {
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<..,0>::processLeaf<Tree<DynamicStoragePtr>, Dynamic<64,hkUint64>,
// AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>> (hkgpMesh.cpp): the unary tree walk hands a leaf to the
// early-exit wrapper, which runs the convex-shape/triangle overlap policy on it while the query has not asked to stop.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkgpMeshBase
{
    struct Vertex
    {
        void* m_links[4];
        hkVector4f m_position;
    };

    struct Triangle
    {
        void* m_links[2];
        Vertex* m_vertices[3];
        hkUint8 m_pad28[0x18];
        hkVector4f m_plane;
    };
};

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        hkAabb m_aabb;
        hkUint64 m_parent;
        hkUint64 m_children[2];

        __forceinline hkUint64 getData() const { return m_children[1]; }
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef CodecRawUlong Node;
        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUlong* m_node;
            hkUint64 m_index;
        };
    };
};

struct hkgpMesh : public hkgpMeshBase
{
    struct IConvexOverlap
    {
        struct IConvexShape
        {
            virtual ~IConvexShape() {}
            virtual int getMaxIndex() const = 0;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const = 0;
        };

        virtual ~IConvexOverlap() {}
        virtual hkReal distance(const IConvexShape* shapeA, const IConvexShape* shapeB, bool allowPenetration) const = 0;
    };

    struct TriangleShape : public IConvexOverlap::IConvexShape
    {
        __forceinline TriangleShape(const Triangle* triangle) : m_triangle(triangle) {}
        int getMaxIndex() const;
        void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const;

        const Triangle* m_triangle;
    };
};

struct CollideShapeTriangle
{
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
    {
        hkgpMeshBase::Triangle* t = (hkgpMeshBase::Triangle*)leaf.m_node->getData();
        const hkVector4f plane = t->m_plane;
        hkVector4f negPlane; negPlane.setNeg<4>(t->m_plane);
        hkSimdFloat32 margin; margin.setMax(hkSimdFloat32::fromFloat(1e-6f), -m_minDist);
        hkVector4f support;
        m_shape->getSupportingVertex(plane, support);
        if (t->m_plane.dot4xyz1(support) < margin) return 1;
        m_shape->getSupportingVertex(negPlane, support);
        if (t->m_plane.dot4xyz1(support) > -margin) return 1;
        hkgpMesh::TriangleShape triShape(t);
        const hkSimdFloat32 d = hkSimdFloat32::fromFloat(m_ioverlap->distance(m_shape, &triShape, m_allowPenetration));
        if (d > m_minDist) return 1;
        m_overlapping = true;
        if (m_triangles)
        {
            m_triangles->pushBack(t);
            return 1;
        }
        return 0;
    }

    hkSimdFloat32 m_minDist;
    const hkgpMesh::IConvexOverlap* m_ioverlap;
    hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
    bool m_overlapping;
    bool m_allowPenetration;
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsWithEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            m_continue = m_continue && this->m_query->processLeaf(leaf);
        }

        hkUint32 m_continue;
        hkAabb m_aabb;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename STACK, typename QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query, const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195d460
template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 0>::processLeaf<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, hkcdTreeQueriesStacks::Dynamic<64, hkUint64>,
    hkcdDynamicQueries64::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle> >(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>& tree, hkcdTreeQueriesStacks::Dynamic<64, hkUint64>& stack,
    hkcdDynamicQueries64::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>& query,
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_CollideShapeTriangle
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195d7e0  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:539
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_CollideShapeTriangle {
// hkcdTreeQueries<Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>::processLeaf<NodeContext> (hkgpMesh.cpp):
// runs the convex-shape/triangle overlap policy on a leaf while the query has not asked to stop.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkgpMeshBase
{
    struct Vertex
    {
        void* m_links[4];
        hkVector4f m_position;
    };

    struct Triangle
    {
        void* m_links[2];
        Vertex* m_vertices[3];
        hkUint8 m_pad28[0x18];
        hkVector4f m_plane;
    };
};

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        hkAabb m_aabb;
        hkUint64 m_parent;
        hkUint64 m_children[2];

        __forceinline hkUint64 getData() const { return m_children[1]; }
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef CodecRawUlong Node;
        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUlong* m_node;
            hkUint64 m_index;
        };
    };
};

struct hkgpMesh : public hkgpMeshBase
{
    struct IConvexOverlap
    {
        struct IConvexShape
        {
            virtual ~IConvexShape() {}
            virtual int getMaxIndex() const = 0;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const = 0;
        };

        virtual ~IConvexOverlap() {}
        virtual hkReal distance(const IConvexShape* shapeA, const IConvexShape* shapeB, bool allowPenetration) const = 0;
    };

    struct TriangleShape : public IConvexOverlap::IConvexShape
    {
        __forceinline TriangleShape(const Triangle* triangle) : m_triangle(triangle) {}
        int getMaxIndex() const;
        void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const;

        const Triangle* m_triangle;
    };
};

struct CollideShapeTriangle
{
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
    {
        hkgpMeshBase::Triangle* t = (hkgpMeshBase::Triangle*)leaf.m_node->getData();
        const hkVector4f plane = t->m_plane;
        hkVector4f negPlane; negPlane.setNeg<4>(t->m_plane);
        hkSimdFloat32 margin; margin.setMax(hkSimdFloat32::fromFloat(1e-6f), -m_minDist);
        hkVector4f support;
        m_shape->getSupportingVertex(plane, support);
        if (t->m_plane.dot4xyz1(support) < margin) return 1;
        m_shape->getSupportingVertex(negPlane, support);
        if (t->m_plane.dot4xyz1(support) > -margin) return 1;
        hkgpMesh::TriangleShape triShape(t);
        const hkSimdFloat32 d = hkSimdFloat32::fromFloat(m_ioverlap->distance(m_shape, &triShape, m_allowPenetration));
        if (d > m_minDist) return 1;
        m_overlapping = true;
        if (m_triangles)
        {
            m_triangles->pushBack(t);
            return 1;
        }
        return 0;
    }

    hkSimdFloat32 m_minDist;
    const hkgpMesh::IConvexOverlap* m_ioverlap;
    hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
    bool m_overlapping;
    bool m_allowPenetration;
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsWithEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);

        hkUint32 m_continue;
        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195d7e0
template <>
template <>
template <>
void hkcdDynamicQueries64::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>::processLeaf<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    m_continue = m_continue && this->m_query->processLeaf(leaf);
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_CollideShapeTriangle
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195ec70  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_uint64_CollideShapeTriangle {
// src: PC_PDB_2019 0x14195ec70
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*&m_nodes[(int)idx] = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *&m_nodes[(int)node];
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& c0, const Codec3Axis& c1, hkAabb& aabb0, hkAabb& aabb1)
		{
			static __declspec(align(16)) const hkFloat32 s_inv226[4] = { 1.0f / 226.0f, 1.0f / 226.0f, 1.0f / 226.0f, 1.0f / 226.0f };
			static __declspec(align(16)) const hkUint32 s_mask[4] = { 15, 15, 15, 0 };

			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(*reinterpret_cast<const hkVector4f*>(s_inv226));

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(s_mask);

			hkIntVector raw0; raw0.load<1>((const hkUint32*)c0.m_xyz);
			hkIntVector unpacked0; unpacked0.setSplit8To32(raw0);
			hkIntVector raw1; raw1.load<1>((const hkUint32*)c1.m_xyz);
			hkIntVector unpacked1; unpacked1.setSplit8To32(raw1);

			hkIntVector hi0; hi0.setShiftRight32(unpacked0, 4);
			hkIntVector lo0; lo0.setAnd(unpacked0, mask);
			hkIntVector hi1; hi1.setShiftRight32(unpacked1, 4);
			hkIntVector lo1; lo1.setAnd(unpacked1, mask);

			hkVector4f fMin0, fMax0, fMin1, fMax1;
			hi0.convertS32ToF32(fMin0);
			lo0.convertS32ToF32(fMax0);
			hi1.convertS32ToF32(fMin1);
			lo1.convertS32ToF32(fMax1);

			fMin0.mul(fMin0); fMin0.mul(scale); fMin0.add(parent.m_min); aabb0.m_min = fMin0;
			fMax0.mul(fMax0); fMax0.mul(scale); aabb0.m_max.setSub(parent.m_max, fMax0);
			fMin1.mul(fMin1); fMin1.mul(scale); fMin1.add(parent.m_min); aabb1.m_min = fMin1;
			fMax1.mul(fMax1); fMax1.mul(scale); aabb1.m_max.setSub(parent.m_max, fMax1);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			hkVector4fComparison r = x.m_max.greaterEqual(y.m_min);
			r.setAnd(r, y.m_max.greaterEqual(x.m_min));
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <typename TREE>
struct HkcdUnaryLeafDispatch
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const TREE& tree, STACK& stackInstance, QUERY& query, const typename TREE::NodeContext& context)
	{
		tree.processLeaf(context, query);
	}
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					const hkUint32 mask = query.processChildren(children);
					if (mask)
					{
						switch (mask)
						{
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int first = query.select();
								tree.setSlotFromContext(children[1 - first], stackInstance.push());
								context = children[first];
								continue;
							}
						default:
							break;
						}
					}
				}
				else
				{
					tree.processLeaf(context, query);
				}
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}


namespace hkgpIndexedMeshDefinitions
{
	struct Triangle
	{
		hkUint8 m_pad0[0x40];
		hkUlong m_index;
		int m_set;
		int m_material;
		int m_flags;
		int m_lidx;
	};
	struct Edge
	{
		Triangle* m_triangle;
		hkUint32 m_index;
	};
}

namespace hkgpMeshBase
{
	struct Vertex
	{
		hkUint8 m_pad0[0x10];
		hkVector4f m_source;
		hkVector4f m_position;
		hkVector4f m_normal;
		hkVector4f m_data;
		int m_refs;
		int m_tag;
	};
	struct Triangle
	{
		hkUint8 m_pad0[0x10];
		Vertex* m_vertices[3];
		hkUlong m_links[3];
		hkVector4f m_plane;
		int m_partId;
		int m_planeId;
		int m_material;
		hkUlong m_tag;
		hkUlong m_leafIdx;
	};
}


namespace hkGeometryProcessingInternals
{
	struct TJunctionsQuery
	{
		bool m_found;
		hkSimdFloat32 m_distanceSq;
		hkGeometry& m_geometry;
		hkgpIndexedMeshDefinitions::Edge m_edge;
		int m_verticesIndex[3];
		hkVector4f m_verticesPosition[3];

		bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context);
	};

	struct NearestFeaturePolicy
	{
		const hkcdDynamicTree::CodecRawUlong* m_leaf;
		__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
		{
			hkVector4f center;
			context.m_aabb.getCenter(center);
			const hkSimdFloat32 dSq = point.distanceToSquared3(center);
			if (dSq < maxDistanceSquaredInOut)
			{
				maxDistanceSquaredInOut = dSq;
				m_leaf = context.m_node;
			}
			return 1;
		}
	};
}

struct NearestFeaturePolicy
{
	hkVector4f m_normal;
	hkVector4f m_coordinates;
	hkgpMeshBase::Triangle* m_nearestTriangle;

	__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkgpMeshBase::Triangle* tri = reinterpret_cast<hkgpMeshBase::Triangle*>(context.m_node->getData());
		hkVector4f v0 = tri->m_vertices[0]->m_position;
		hkVector4f v1 = tri->m_vertices[1]->m_position;
		hkVector4f v2 = tri->m_vertices[2]->m_position;
		hkVector4f normal;
		hkVector4f coords;
		const hkSimdFloat32 distSq = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v0, v1, v2, normal, &coords);
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_normal = normal;
			m_coordinates = coords;
			m_nearestTriangle = tri;
		}
		return 1;
	}
};

namespace hkgpMesh
{
	class IConvexOverlap
	{
	public:
		class IConvexShape
		{
		public:
			virtual ~IConvexShape() {}
			virtual int getMaxIndex() const { return 0; }
			virtual void getSupportingVertex(const hkVector4f& dir, hkVector4f& vertexOut) const = 0;
			virtual hkAabb getBoundingBox() const = 0;
		};
		virtual ~IConvexOverlap() {}
		virtual hkFloat32 distance(const IConvexShape* a, const IConvexShape* b, bool allowPenetration) const = 0;
		virtual bool checkOverlap(const IConvexShape* a, const IConvexShape* b, hkFloat32 minDist) const = 0;
	};

	struct TriangleShape : IConvexOverlap::IConvexShape
	{
		__forceinline TriangleShape(hkgpMeshBase::Triangle* tri) : m_triangle(tri) {}
		virtual ~TriangleShape() {}
		virtual void getSupportingVertex(const hkVector4f& dir, hkVector4f& vertexOut) const { (void)dir; (void)vertexOut; }
		virtual hkAabb getBoundingBox() const { hkAabb a; return a; }
		hkgpMeshBase::Triangle* m_triangle;
	};
}

struct CollideShapeTriangle
{
	hkSimdFloat32 m_minDist;
	const hkgpMesh::IConvexOverlap* m_ioverlap;
	hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
	hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
	bool m_overlapping;
	bool m_allowPenetration;

	__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context)
	{
		hkgpMeshBase::Triangle* tri = reinterpret_cast<hkgpMeshBase::Triangle*>(context.m_node->getData());
		const hkVector4f& plane = tri->m_plane;
		hkVector4f planeCopy = plane;
		hkVector4f negPlane; negPlane.setNeg<4>(plane);
		hkSimdFloat32 zero; zero.setZero();
		hkSimdFloat32 eps; eps.setFromFloat(1e-6f);
		hkSimdFloat32 thresh; thresh.setMax(eps, zero - m_minDist);
		hkVector4f sup;
		m_shape->getSupportingVertex(planeCopy, sup);
		if (plane.dot4xyz1(sup) < thresh)
		{
			return 1;
		}
		m_shape->getSupportingVertex(negPlane, sup);
		if (plane.dot4xyz1(sup) > zero - thresh)
		{
			return 1;
		}
		hkgpMesh::TriangleShape triShape(tri);
		const hkFloat32 dist = m_ioverlap->distance(m_shape, &triShape, m_allowPenetration);
		if (hkSimdFloat32::fromFloat(dist) > m_minDist)
		{
			return 1;
		}
		m_overlapping = true;
		if (m_triangles != 0)
		{
			m_triangles->pushBack(tri);
			return 1;
		}
		return 0;
	}
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,
    hkcdTreeQueriesStacks::Dynamic<64, hkUlong>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>
>(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>&,
    hkcdTreeQueriesStacks::Dynamic<64, hkUlong>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>&
);
}   // namespace ns_hkcdTreeQueries_unary_uint64_CollideShapeTriangle
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195f8e0  Havok/common/internal/geometryprocessing/hkGeometryProcessing.h:98
namespace ns_hkGeometryProcessing_HashTable_ctor_hkgpTriangulatorBase {
struct Elem32 {
    char pad[32];
};

struct BucketTable {
    hkArray<hkArray<Elem32>> m_buckets;
    int m_count;

    BucketTable(int numBuckets);
};

BucketTable::BucketTable(int numBuckets) : m_count(0) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace ns_hkGeometryProcessing_HashTable_ctor_hkgpTriangulatorBase

// @f4 0x141960220  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkgpMeshBase_Triangle_ctor {
// Havok array with an initial buffer taken from the thread's stack allocator: construction takes room for
// the requested capacity from the stack allocator (none for a capacity of zero).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Takes room for n elements from the thread's stack allocator.
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(stack.fastBlockAlloc((sizeof(T) * n + 127) & ~127));
}

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkgpMeshBase
{
public:
    struct Triangle;
};

// src: PC_PDB_2019 0x141960220
template <>
hkLocalArray<hkgpMeshBase::Triangle*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<hkgpMeshBase::Triangle*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkgpMeshBase_Triangle_ctor

// @f4 0x141961dd0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkgpMeshBase_Triangle_dtor {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkgpMeshBase
{
public:
    struct Triangle;
};

// src: PC_PDB_2019 0x141961dd0
template <>
hkLocalArray<hkgpMeshBase::Triangle*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkgpMeshBase_Triangle_dtor

// @f4 0x1419620a0  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:28
namespace ns_hkgpTriangulatorType_dtor {
// Havok geometry processing: triangulator destructor.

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





namespace hkGeometryProcessing
{
    // src: Havok (class name)
    template <class T, int N, class Allocator>
    struct PoolAllocator {
        // src: PC_PDB_2019 (member of hkGeometryProcessing::PoolAllocator)
        ~PoolAllocator();

        uint64_t unk00;
        uint64_t unk08;
    };
}

namespace hkgpAbstractMeshDefinitions
{
    // src: Havok (class name)
    template <class T, class Base, class Allocator>
    struct List {
        // src: Havok (class name)
        struct Item : Base {
            T* m_prev;  // src: reasoned name
            T* m_next;  // src: reasoned name
        };

        ~List() { reset(); }

        // src: PC_PDB_2019 (member of hkgpAbstractMeshDefinitions::List)
        void reset();

        Allocator m_allocator;  // src: reasoned name
        T* m_used;              // src: reasoned name
    };
}

// src: Havok (class name)
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh : public hkReferencedObject {
public:
    virtual ~hkgpAbstractMesh() {}

    typename Vertex::List m_vertices;     // src: Havok
    typename Triangle::List m_triangles;  // src: Havok
};

// src: Havok (class name)
struct hkgpTriangulatorBase {
    // src: Havok (class name)
    struct VertexBase {
        uint64_t unk00;
    };

    // src: Havok (class name)
    struct TriangleBase {
        uint64_t unk00;
    };

    // src: Havok (class name)
    template <class Allocator>
    struct DefaultEdgeData {
        uint32_t unk00;
    };

    // src: Havok (class name)
    template <class EdgeData, class Allocator>
    struct SparseEdgeDataPolicy {
        // src: PC_PDB_2019 (member of hkgpTriangulatorBase::SparseEdgeDataPolicy)
        ~SparseEdgeDataPolicy();

        uint64_t unk00;
    };
};

// src: reasoned name (16-byte entry of the triangulator's work array)
struct hkgpTriangulatorEntry {
    uint64_t unk00;
    uint64_t unk08;
};

// src: Havok (class name)
template <class Allocator, class VertexBase, class TriangleBase, class EdgeData, class EdgeDataPolicy, int A, int B, int C, int D>
class hkgpTriangulatorType : public hkReferencedObject {
public:
    struct Vertex;
    struct Triangle;

    // src: Havok (class name)
    struct Edge {
        Triangle* m_triangle;  // src: reasoned name
        uint32_t m_index;      // src: reasoned name
    };

    typedef hkgpAbstractMeshDefinitions::List<Vertex, VertexBase, hkGeometryProcessing::PoolAllocator<Vertex, 32, Allocator> > VertexItemList;  // src: reasoned name
    typedef typename VertexItemList::Item ItemBase;  // src: reasoned name

    // src: Havok (class name)
    struct Vertex : ItemBase {
        typedef hkgpAbstractMeshDefinitions::List<Vertex, ItemBase, hkGeometryProcessing::PoolAllocator<Vertex, 32, Allocator> > List;  // src: reasoned name
    };

    // src: Havok (class name)
    struct Triangle : TriangleBase {
        typedef hkgpAbstractMeshDefinitions::List<Triangle, ItemBase, hkGeometryProcessing::PoolAllocator<Triangle, 32, Allocator> > List;  // src: reasoned name
    };

    virtual ~hkgpTriangulatorType();

    // src: PC_PDB_2019 (member of hkgpTriangulatorType)
    void reset(bool full);

    hkgpAbstractMesh<Edge, Vertex, Triangle, Allocator> m_mesh;  // src: Havok
    hkArray<hkgpTriangulatorEntry, Allocator> unk50;
    struct
    {
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0a0;
        uint64_t unk0a8;
        uint64_t unk0b0;
        uint64_t unk0b8;
        uint64_t unk0c0;
        uint64_t unk0c8;
        uint64_t unk0d0;
        uint64_t unk0d8;
        uint64_t unk0e0;
        uint64_t unk0e8;
        uint64_t unk0f0;
        uint64_t unk0f8;
        uint64_t unk100;
        uint64_t unk108;
        uint64_t unk110;
        uint64_t unk118;
        uint64_t unk120;
        uint64_t unk128;
        uint64_t unk130;
        uint64_t unk138;
        uint64_t unk140;
        uint64_t unk148;
        uint64_t unk150;
        uint64_t unk158;
        uint64_t unk160;
        uint64_t unk168;
        uint64_t unk170;
        uint64_t unk178;
        uint64_t unk180;
        uint64_t unk188;
        uint64_t unk190;
        uint64_t unk198;
        uint64_t unk1a0;
        uint64_t unk1a8;
        uint64_t unk1b0;
        uint64_t unk1b8;
        uint64_t unk1c0;
        uint64_t unk1c8;
        uint64_t unk1d0;
        uint64_t unk1d8;
        uint64_t unk1e0;
        uint64_t unk1e8;
        uint64_t unk1f0;
        uint64_t unk1f8;
        uint64_t unk200;
        uint64_t unk208;
        uint64_t unk210;
        uint64_t unk218;
        uint64_t unk220;
        uint64_t unk228;
        uint64_t unk230;
        uint64_t unk238;
        uint64_t unk240;
        uint64_t unk248;
        uint64_t unk250;
        uint64_t unk258;
        uint64_t unk260;
        uint64_t unk268;
        uint64_t unk270;
        uint64_t unk278;
        uint64_t unk280;
        uint64_t unk288;
        uint64_t unk290;
        uint64_t unk298;
        uint64_t unk2a0;
        uint64_t unk2a8;
        uint64_t unk2b0;
        uint64_t unk2b8;
        uint64_t unk2c0;
        uint64_t unk2c8;
        uint64_t unk2d0;
        uint64_t unk2d8;
        uint64_t unk2e0;
        uint64_t unk2e8;
        uint64_t unk2f0;
        uint64_t unk2f8;
        uint64_t unk300;
        uint64_t unk308;
        uint64_t unk310;
        uint64_t unk318;
        uint64_t unk320;
        uint64_t unk328;
        uint64_t unk330;
        uint64_t unk338;
        uint64_t unk340;
        uint64_t unk348;
        uint64_t unk350;
        uint64_t unk358;
        uint64_t unk360;
        uint64_t unk368;
        uint64_t unk370;
        uint64_t unk378;
        uint64_t unk380;
        uint64_t unk388;
        uint64_t unk390;
        uint64_t unk398;
        uint64_t unk3a0;
        uint64_t unk3a8;
        uint64_t unk3b0;
        uint64_t unk3b8;
        uint64_t unk3c0;
        uint64_t unk3c8;
        uint64_t unk3d0;
        uint64_t unk3d8;
        uint64_t unk3e0;
        uint64_t unk3e8;
        uint64_t unk3f0;
        uint64_t unk3f8;
        uint64_t unk400;
        uint64_t unk408;
        uint64_t unk410;
        uint64_t unk418;
        uint64_t unk420;
        uint64_t unk428;
        uint64_t unk430;
        uint64_t unk438;
        uint64_t unk440;
        uint64_t unk448;
        uint64_t unk450;
        uint64_t unk458;
    } unk60;
    EdgeDataPolicy m_edgeDataPolicy;  // src: reasoned name
};

typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase,
                             hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>,
                             hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>,
                             -1, 4, 15, 0>
    hkgpDefaultTriangulator;

// src: PC_PDB_2019 0x1419620a0
template <>
hkgpDefaultTriangulator::~hkgpTriangulatorType()
{
    reset(true);
}
}   // namespace ns_hkgpTriangulatorType_dtor

// @f4 0x141962150
namespace ns_hkgpMeshInternals_ConcaveEdgeJob_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
class hkgpMesh;
namespace hkgpMeshInternals {
struct Segment {
    hkVector4f m_data[9];
};
struct ConcaveEdgeJob {
    ~ConcaveEdgeJob();
    const hkgpMesh* m_mesh;                                         // 00
    hkArray<Segment, hkContainerHeapAllocator> m_segments;          // 08
    hkArray<hkVector4f, hkContainerHeapAllocator> m_edges;          // 18
};
}

// src: PC_PDB_2019 0x141962150
hkgpMeshInternals::ConcaveEdgeJob::~ConcaveEdgeJob() {
}
}   // namespace ns_hkgpMeshInternals_ConcaveEdgeJob_dtor

// @f4 0x1419621e0
namespace ns_hkgpTriangulatorBase_EdgeDataPolicy_EdgeDataState_dtor {
// src: PC_PDB_2019 0x1419621e0

class hkMemoryAllocator;
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



class hkgpTriangulatorBase {
public:
    template <typename Allocator = hkContainerHeapAllocator>
    struct DefaultEdgeData {
        hkArray<uint64_t, Allocator> m_data;
        char pad[16];
    };

    template <typename TEDGE>
    struct EdgeDataPolicy {
        struct EdgeDataValue {
            uint64_t m_valid;
            TEDGE m_value;
        };

        struct EdgeDataState {
            EdgeDataValue m_values[2];
            ~EdgeDataState();
        };
    };
};

// src: PC_PDB_2019 0x1419621e0
hkgpTriangulatorBase::EdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> >::EdgeDataState::~EdgeDataState() {
}
}   // namespace ns_hkgpTriangulatorBase_EdgeDataPolicy_EdgeDataState_dtor

// @f4 0x1419638e0
namespace ns_hkgpAbstractMesh_scalar_deleting_dtor_hkgpMeshBase {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index






struct hkgpMeshBase
{
    struct Edge;
    struct Vertex;
    struct Triangle;
    struct BaseVertex;
};

namespace hkGeometryProcessing
{
    template <class T, int N, class A>
    struct PoolAllocator
    {
        ~PoolAllocator();
        char m_data[16];
    };
}

namespace hkgpAbstractMeshDefinitions
{
    template <class T, class Base, class Alloc>
    struct List : public Alloc
    {
        struct Item {};
        ~List() { reset(); }
        void reset();
        void* m_first;
    };
}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex, 32, hkContainerHeapAllocator> VertexPool;
typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle, 32, hkContainerHeapAllocator> TrianglePool;
typedef hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex, hkgpMeshBase::BaseVertex, VertexPool> VertexBaseList;

template <class E, class V, class T, class A>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    virtual ~hkgpAbstractMesh() {}
    void* hkgpAbstractMesh_scalar_deleting_dtor_hkgpMeshBase(uint32_t flags);

    hkgpAbstractMeshDefinitions::List<V, typename VertexBaseList::Item, VertexPool> m_vertices;   // 0x10
    hkgpAbstractMeshDefinitions::List<T, typename VertexBaseList::Item, TrianglePool> m_triangles; // 0x28
};

template <class E, class V, class T, class A>
void* hkgpAbstractMesh<E, V, T, A>::hkgpAbstractMesh_scalar_deleting_dtor_hkgpMeshBase(uint32_t flags)
{
    this->hkgpAbstractMesh::~hkgpAbstractMesh();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}

template class hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>;
}   // namespace ns_hkgpAbstractMesh_scalar_deleting_dtor_hkgpMeshBase

// @f4 0x1419668f0  Havok/common/internal/geometryprocessing/abstractmesh/hkgpabstractmesh.inl:148
namespace ns_hkgpAbstractMesh_checkTopology {
struct hkgpAbstractMeshDefinitions
{
    enum Error
    {
        TOPOLOGY_OK,
        UNUSED_VERTEX,
        VERTEX_NOT_IN_MESH,
        TRIANGLE_NOT_IN_MESH,
        DUPLICATE_TRIANGLE,
        EDGE_VERTEX_MISMATCH,
        SELF_LINKED_TRIANGLE,
        DEGENERATE_EDGE
    };

    template <typename T>
    struct List
    {
        struct Pool;
        Pool* m_pool;
        T* m_first;
        int m_size;

        bool contains(const T* item) const
        {
            for (const T* current = m_first; current; current = current->m_next) {
                if (current == item) {
                    return true;
                }
            }
            return false;
        }
    };
};

struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
    };

    struct Edge
    {
        Edge(const Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        explicit Edge(hkUlong packed)
        {
            m_index = static_cast<int>(packed) & 3;
            m_triangle = reinterpret_cast<const Triangle*>(packed & ~hkUlong(3));
        }

        Edge link() const { return Edge(m_triangle->m_links[m_index]); }

        const Vertex* start() const { return m_triangle->m_vertices[m_index]; }
        // Each two-bit field selects a triangle corner for the given edge.
        const Vertex* end() const
        {
            const hkUlong shift = static_cast<unsigned>(m_index) << 1;
            return m_triangle->m_vertices[(hkLong(0x09) >> shift) & 3];
        }

        const Vertex* apex() const
        {
            const hkUlong shift = static_cast<unsigned>(m_index) << 1;
            return m_triangle->m_vertices[(hkLong(0x12) >> shift) & 3];
        }

        const Triangle* m_triangle;
        int m_index;
    };
};

struct hkgpMeshBase::Vertex
{
    Vertex* m_next;
    Vertex* m_prev;
};

template <typename E, typename V, typename T, typename Allocator>
class hkgpAbstractMesh : public hkReferencedObject, public hkgpAbstractMeshDefinitions
{
public:
    Error checkTopology(bool checkUnusedVertices) const;

private:
    List<V> m_vertices;
    List<T> m_triangles;
};

// src: PC_PDB_2019 0x1419668f0
template <>
hkgpAbstractMeshDefinitions::Error
hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>::checkTopology(
    bool checkForOrphanVertices) const
{
    typedef hkgpMeshBase::Edge E;
    typedef hkgpMeshBase::Vertex V;
    typedef hkgpMeshBase::Triangle T;
    const T* triangle = m_triangles.m_first;
    hkPointerMap<const V*, const V*, hkContainerHeapAllocator> vmap;
    hkPointerMap<const T*, const T*, hkContainerHeapAllocator> tmap;
    for (; triangle; triangle = triangle->m_next) {
        for (int i = 0; i < 3; ++i) {
            const E edge(triangle, i);
            const E linked = edge.link();
            if (!vmap.hasKey(edge.start())) {
                const V* vertex = edge.start();
                const V* current = m_vertices.m_first;
                while (current && vertex != current) {
                    current = current->m_next;
                }
                if (!current) {
                    return VERTEX_NOT_IN_MESH;
                }
                vmap.insert(vertex, vertex);
            }
            if (edge.start() == edge.end()) {
                return DEGENERATE_EDGE;
            }
            if (linked.m_triangle) {
                if (triangle == linked.m_triangle) {
                    return SELF_LINKED_TRIANGLE;
                }
                if (!tmap.hasKey(linked.m_triangle)) {
                    if (!m_triangles.contains(linked.m_triangle)) {
                        return TRIANGLE_NOT_IN_MESH;
                    }
                    tmap.insert(linked.m_triangle, linked.m_triangle);
                }
                if (edge.start() != linked.end() || linked.start() != edge.end()) {
                    return EDGE_VERTEX_MISMATCH;
                }
                if (edge.apex() == linked.apex()) {
                    return DUPLICATE_TRIANGLE;
                }
            }
        }
    }
    if (checkForOrphanVertices && vmap.getSize() != m_vertices.m_size) {
        return UNUSED_VERTEX;
    }
    return TOPOLOGY_OK;
}
}   // namespace ns_hkgpAbstractMesh_checkTopology

// @f4 0x1419685a0  Havok/common/internal/geometryprocessing/triangulator/hkgptriangulator.inl:2345
namespace ns_hkgpTriangulatorBase_SparseEdgeDataPolicy_createEdgeDataHashTable {
struct Elem32 {
    char pad[0x20];
};

struct BucketTable {
    hkArray<hkArray<Elem32> > m_buckets;
    int m_count;

    static void* operator new(hk_size_t sz) {
        return hkContainerHeapAllocator().get(0).blockAlloc((int)sz);
    }

    __forceinline BucketTable(int n) : m_count(0) {
        m_buckets.clear();
        m_count = 0;
        m_buckets.setSize(n);
        for (int i = 0; i < n; ++i) {
            m_buckets[i].clear();
        }
    }
};

struct Holder {
    BucketTable* m_table;
    void hkgpTriangulatorBase_SparseEdgeDataPolicy_createEdgeDataHashTable();
};

void Holder::hkgpTriangulatorBase_SparseEdgeDataPolicy_createEdgeDataHashTable() {
    m_table = new BucketTable(0x407);
}
}   // namespace ns_hkgpTriangulatorBase_SparseEdgeDataPolicy_createEdgeDataHashTable

// @f4 0x1419743e0  Havok/common/internal/geometryprocessing/mesh/hkgpMesh.cpp:65
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_CollideShapeTriangle_processLeaf {
// CollideShapeTriangle::processLeaf (hkgpMesh.cpp): tests one mesh triangle of the dynamic tree against a convex shape
// (support points on both sides of the triangle plane, then the full overlap distance) and collects the overlapping ones.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkgpMeshBase
{
    struct Vertex
    {
        void* m_links[4];
        hkVector4f m_position;
    };

    struct Triangle
    {
        void* m_links[2];
        Vertex* m_vertices[3];
        hkUint8 m_pad28[0x18];
        hkVector4f m_plane;
    };
};

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        hkAabb m_aabb;
        hkUint64 m_parent;
        hkUint64 m_children[2];

        __forceinline hkUint64 getData() const { return m_children[1]; }
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef CodecRawUlong Node;
        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUlong* m_node;
            hkUint64 m_index;
        };
    };
};

struct hkgpMesh : public hkgpMeshBase
{
    struct IConvexOverlap
    {
        struct IConvexShape
        {
            virtual ~IConvexShape() {}
            virtual int getMaxIndex() const = 0;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const = 0;
        };

        virtual ~IConvexOverlap() {}
        virtual hkReal distance(const IConvexShape* shapeA, const IConvexShape* shapeB, bool allowPenetration) const = 0;
    };

    struct TriangleShape : public IConvexOverlap::IConvexShape
    {
        __forceinline TriangleShape(const Triangle* triangle) : m_triangle(triangle) {}
        int getMaxIndex() const;
        void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const;

        const Triangle* m_triangle;
    };
};

struct CollideShapeTriangle
{
    hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf);

    hkSimdFloat32 m_minDist;
    const hkgpMesh::IConvexOverlap* m_ioverlap;
    hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
    bool m_overlapping;
    bool m_allowPenetration;
};

// src: PC_PDB_2019 0x1419743e0
hkUint32 CollideShapeTriangle::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    hkgpMeshBase::Triangle* t = (hkgpMeshBase::Triangle*)leaf.m_node->getData();
    const hkVector4f normalPos = t->m_plane;
    hkVector4f normalNeg; normalNeg.setNeg<4>(t->m_plane);
    hkSimdFloat32 margin; margin.setMax(hkSimdFloat32::fromFloat(1e-6f), -m_minDist);
    hkVector4f sv;
    m_shape->getSupportingVertex(normalPos, sv);
    if (t->m_plane.dot4xyz1(sv) < margin) return 1;
    m_shape->getSupportingVertex(normalNeg, sv);
    if (t->m_plane.dot4xyz1(sv) > -margin) return 1;
    hkgpMesh::TriangleShape tshape(t);
    const hkSimdFloat32 d = hkSimdFloat32::fromFloat(m_ioverlap->distance(m_shape, &tshape, m_allowPenetration));
    if (d > m_minDist) return 1;
    m_overlapping = true;
    if (m_triangles)
    {
        m_triangles->pushBack(t);
        return 1;
    }
    return 0;
}
}   // namespace ns_CollideShapeTriangle_processLeaf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
