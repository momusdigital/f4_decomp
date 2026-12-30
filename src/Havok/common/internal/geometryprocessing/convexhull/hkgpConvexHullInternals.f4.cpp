// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <new.h>
#include "hkPlanarPrelude.h"

// @f4 0x141982370  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:642
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS 1

class hkFourTransposedPointsf
{
public:
	hkVector4f m_vertices[3];
};

class hkgpConvexHull
{
public:
	struct Vertex {};
	struct Triangle {};
	struct BuildConfig
	{
		hkBool m_allowLowerDimensions;
		hkBool m_alwaysComputeProjectionPlane;
		float m_minCosAngle;
		hkBool m_setSourceIndices;
		hkBool m_buildIndices;
		hkBool m_buildMassProperties;
		hkBool m_sortInputs;
		hkBool m_internalInputs;
		hkBool m_checkForDegeneratedMassProperties;
		hkBool m_ensurePlaneEnclosing;
	};
};

extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];

namespace hkGeometryProcessing
{
template <class T, int Count, class Allocator>
class PoolAllocator
{
public:
	struct Item
	{
		unsigned char m_data[sizeof(T)];
		__declspec(align(16)) void* m_pool;
	};
	struct Pool
	{
		Item m_items[Count];
		Item* m_free;
		Pool* m_links[2];
		int m_used;
	};

	Pool* m_firstPool;
	PoolAllocator() : m_firstPool(0) {}
	Item* allocateItem()
	{
		Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : allocateNewPool();
		if (pool)
		{
			Item* item = pool->m_free;
			pool->m_free = *reinterpret_cast<Item**>(item);
			item->m_pool = pool;
			++pool->m_used;
			return item;
		}
		return 0;
	}
	T* allocate()
	{
		Item* item = allocateItem();
		if (item)
		{
			return new (item) T();
		}
		return 0;
	}

private:
	Pool* allocateNewPool();
};
} // namespace hkGeometryProcessing

namespace hkgpTopology
{
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_PTR>
struct Edge
{
	Edge() : m_triangle(0), m_index(0) {}
	Edge(TRIANGLE* triangle, unsigned int index) : m_triangle(triangle), m_index(index) {}
	Edge(unsigned __int64 uid) : m_triangle(reinterpret_cast<TRIANGLE*>(uid & ~3ULL)), m_index(static_cast<unsigned int>(uid & 3)) {}
	static int ip1mod3(int i) { return (9 >> (i + i)) & 3; }
	TRIANGLE* triangle() const { return m_triangle; }
	int index() const { return static_cast<int>(m_index); }
	unsigned __int64 uid() const { return reinterpret_cast<unsigned __int64>(triangle()) + m_index; }
	EDGE next() const { return EDGE(triangle(), ip1mod3(index())); }
	EDGE link() const { return EDGE(triangle()->m_links[index()]); }
	bool operator==(const Edge& other) const { return uid() == other.uid(); }
	bool operator!=(const Edge& other) const { return uid() != other.uid(); }
	bool isValid() const { return triangle() != 0; }
	bool isBound() const { return (triangle()->m_links[index()] & ~3ULL) != 0; }
	VERTEX_PTR& start() const { return triangle()->vertex(index()); }
	VERTEX_PTR& end() const { return triangle()->vertex(ip1mod3(index())); }
	void bind(const Edge& other) const
	{
		triangle()->m_links[index()] = other.uid();
		if (other.isValid())
		{
			other.triangle()->m_links[other.index()] = uid();
		}
	}

	TRIANGLE* m_triangle;
	unsigned int m_index;
};
} // namespace hkgpTopology

struct hkgpAbstractMeshDefinitions
{
	template <typename T, typename BASE, typename ALLOCATOR>
	struct List
	{
		struct Item : public BASE
		{
			T* m_next;
			T* m_prev;
			Item& operator=(const Item&) { return *this; }
			Item() {}
		protected:
			Item(const Item&) {}
		};

		ALLOCATOR m_allocator;
		T* m_used;
		int m_numUsed;
		unsigned int m_uid;
		T* allocate()
		{
			T* item = m_allocator.allocate();
			if (item)
			{
				item->m_prev = 0;
				item->m_next = m_used;
				if (m_used)
				{
					m_used->m_prev = item;
				}
				++m_numUsed;
				m_used = item;
			}
			return item;
		}
	};
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
	hkgpAbstractMeshDefinitions::List<VERTEX, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> > m_vertices;
	hkgpAbstractMeshDefinitions::List<TRIANGLE, hkgpConvexHull::Triangle, hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> > m_triangles;
};

class hkgpConvexHullImpl
{
public:
	struct Vertex;
	struct Triangle;

	struct Vertex : public hkgpAbstractMeshDefinitions::List<Vertex, hkgpConvexHull::Vertex, hkGeometryProcessing::PoolAllocator<Vertex, 32, hkContainerHeapAllocator> >::Item
	{
		hkVector4f m_source;
		int m_x[3];
		float m_scratch;
		int m_refs;
		int m_index;
		int operator[](int i) const { return m_x[i]; }
		Vertex() : m_scratch(0.0f), m_index(-1) {}
		__forceinline void coordinateAsVector4(hkVector4f& r) const
		{
			hkIntVector iv;
			iv.loadNotAligned<3>(reinterpret_cast<const hkUint32*>(m_x));
			iv.convertS32ToF32(r);
		}
	};

	struct Plane
	{
		int m_c[3];
		__int64 m_d;
		int m_index;
		Plane() : m_index(-1) {}
	};

	struct Triangle : public hkgpAbstractMeshDefinitions::List<Triangle, hkgpConvexHull::Triangle, hkGeometryProcessing::PoolAllocator<Triangle, 32, hkContainerHeapAllocator> >::Item
	{
		Vertex* m_vertices[3];
		unsigned __int64 m_links[3];
		Plane m_plane;
		int m_pid;
		int m_index;
		Triangle() : m_index(-1) {}
		Vertex*& vertex(int i) { return m_vertices[i]; }
		void setVertices(Vertex* a, Vertex* b, Vertex* c)
		{
			m_vertices[0] = a;
			m_vertices[1] = b;
			m_vertices[2] = c;
		}
	};

	struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
	{
		typedef hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*> Base;
		Edge() {}
		Edge(Triangle* triangle, unsigned int index) : Base(triangle, index) {}
		Edge(unsigned __int64 uid) : Base(uid) {}
	};

	typedef hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> Mesh;

	void clearHorizon(const Vertex& vertex, const Edge& root, Edge& horizon);
	bool flushPending();

	hkgpConvexHull::BuildConfig m_config;
	hkgpConvexHull* m_hull;
	Mesh m_mesh;
	hkArray<Vertex, hkContainerHeapAllocator> m_pendings;
	hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
	hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> m_supportCache;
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
	unsigned int m_uid;
	bool m_hasMassProperties;
	bool m_degeneratedMassProperties;
	bool m_hasIndexing;

	static __forceinline hkInt64 distanceToPlane(const Vertex& v, const Plane& p)
	{
		return static_cast<hkInt64>(v[0]) * p.m_c[0] +
			   static_cast<hkInt64>(v[1]) * p.m_c[1] +
			   static_cast<hkInt64>(v[2]) * p.m_c[2] +
			   p.m_d;
	}

	static __forceinline void makeVertex(const Vertex& s, Vertex* v)
	{
		*v = s;
		v->m_refs = 0;
	}

	static __forceinline bool makePlane(const Vertex& a, const Vertex& b, const Vertex& c, Plane& p)
	{
		const int u[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] };
		const int v[3] = { c[0] - a[0], c[1] - a[1], c[2] - a[2] };
		p.m_c[0] = u[1] * v[2] - u[2] * v[1];
		p.m_c[1] = u[2] * v[0] - u[0] * v[2];
		p.m_c[2] = u[0] * v[1] - u[1] * v[0];
		p.m_d = 0;
		if ((p.m_c[0] | p.m_c[1] | p.m_c[2]) != 0)
		{
			p.m_d = -(static_cast<hkInt64>(a[0]) * p.m_c[0] + static_cast<hkInt64>(a[1]) * p.m_c[1] + static_cast<hkInt64>(a[2]) * p.m_c[2]);
			return true;
		}
		return false;
	}

	static __forceinline bool makeTriangle(Vertex* a, Vertex* b, Vertex* c, Triangle* t)
	{
		t->setVertices(a, b, c);
		t->m_pid = 0;
		t->m_index = -1;
		++a->m_refs;
		++b->m_refs;
		++c->m_refs;
		return makePlane(*a, *b, *c, t->m_plane);
	}

	static __forceinline void link(Triangle* a, int i, Triangle* b, int j)
	{
		Edge(a, i).bind(Edge(b, j));
	}

	__forceinline hkVector4f transform(const Vertex& v) const
	{
		hkVector4f r;
		v.coordinateAsVector4(r);
		r.zeroComponent<3>();
		r.mul(m_scaleInv);
		r.add(m_origin);
		return r;
	}

	static __forceinline hkVector4f planeFromTriangle(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
	{
		hkVector4f e0; e0.setSub(b, a);
		hkVector4f e1; e1.setSub(c, a);
		hkVector4f n; n.setCross(e0, e1);
		hkVector4f p; p.setMul(n, n.lengthInverse<3>());
		p.setPlaneConstant(a);
		return p;
	}

	__forceinline Triangle* locateBoundaryExhaustive(const Vertex& v) const
	{
		for (Triangle* t = m_mesh.m_triangles.m_used; t; t = t->m_next)
		{
			const hkInt64 dist = distanceToPlane(v, t->m_plane);
			if (dist > 0)
			{
				return t;
			}
		}
		return 0;
	}

	static __forceinline Edge nextHorizon(const Edge& e)
	{
		Edge ne = e.next();
		while (ne.isBound())
		{
			ne = ne.link().next();
		}
		return ne;
	}

	__forceinline bool insert(const Vertex& v)
	{
		Triangle* t = locateBoundaryExhaustive(v);
		if (t)
		{
			Vertex* nv = m_mesh.m_vertices.allocate();
			Edge horizon;
			makeVertex(v, nv);
			++m_pid;
			clearHorizon(*nv, Edge(t, 0), horizon);
			while (horizon.isBound())
			{
				horizon = horizon.next();
			}
			const Edge end = horizon;
			Triangle* first = 0;
			Triangle* prev = 0;
			while (end != (horizon = nextHorizon(horizon)))
			{
				Triangle* nt = m_mesh.m_triangles.allocate();
				makeTriangle(nv, horizon.end(), horizon.start(), nt);
				horizon.bind(Edge(nt, 1));
				if (prev)
				{
					link(prev, 0, nt, 2);
				}
				else
				{
					first = nt;
				}
				prev = nt;
			}
			Triangle* lt = m_mesh.m_triangles.allocate();
			makeTriangle(nv, horizon.end(), horizon.start(), lt);
			horizon.bind(Edge(lt, 1));
			link(prev, 0, lt, 2);
			link(lt, 0, first, 2);
			return true;
		}
		return false;
	}
};

// src: PC_PDB_2019 0x141982370
bool hkgpConvexHullImpl::flushPending()
{
	const int numPendings = m_pendings.getSize();
	bool found = false;
	if (numPendings < 4)
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, 512);
		ostr << "Internal error";
		if (hkError::messageError(0x642cf968, assertBuf, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 647))
		{
			__debugbreak();
		}
	}
	m_projectionPlane.setZero();
	for (int i = 0; i < numPendings; ++i)
	{
		const Vertex vi = m_pendings[i];
		for (int j = i + 1; j < numPendings; ++j)
		{
			const Vertex& vj = m_pendings[j];
			for (int k = j + 1; k < numPendings; ++k)
			{
				const Vertex& vk = m_pendings[k];
				Plane plane;
				if (makePlane(vi, vj, vk, plane))
				{
					if (m_config.m_allowLowerDimensions)
					{
						const hkVector4f p = planeFromTriangle(transform(vi), transform(vj), transform(vk));
						if (p.lengthSquared<3>() > m_projectionPlane.lengthSquared<3>())
						{
							m_projectionPlane = p;
						}
					}
					for (int l = k + 1; l < numPendings; ++l)
					{
						const hkInt64 dist = distanceToPlane(m_pendings[l], plane);
						if (dist != 0)
						{
							Vertex* v[4];
							v[0] = m_mesh.m_vertices.allocate();
							v[1] = m_mesh.m_vertices.allocate();
							v[2] = m_mesh.m_vertices.allocate();
							v[3] = m_mesh.m_vertices.allocate();
							makeVertex(m_pendings[i], v[0]);
							makeVertex(m_pendings[j], v[1]);
							makeVertex(m_pendings[k], v[2]);
							makeVertex(m_pendings[l], v[3]);
							if (dist > 0)
							{
								Vertex* tmp = v[0];
								v[0] = v[1];
								v[1] = tmp;
							}
							Triangle* t[4];
							t[0] = m_mesh.m_triangles.allocate();
							t[1] = m_mesh.m_triangles.allocate();
							t[2] = m_mesh.m_triangles.allocate();
							t[3] = m_mesh.m_triangles.allocate();
							makeTriangle(v[0], v[1], v[2], t[0]);
							makeTriangle(v[0], v[3], v[1], t[1]);
							makeTriangle(v[0], v[2], v[3], t[2]);
							makeTriangle(v[1], v[3], v[2], t[3]);
							const Edge e00(t[0], 0);
							const Edge e12(t[1], 2);
							e00.bind(e12);
							const Edge e01(t[0], 1);
							const Edge e32(t[3], 2);
							e01.bind(e32);
							const Edge e02(t[0], 2);
							const Edge e20(t[2], 0);
							e02.bind(e20);
							const Edge e10(t[1], 0);
							const Edge e22(t[2], 2);
							e10.bind(e22);
							const Edge e21(t[2], 1);
							const Edge e31(t[3], 1);
							e21.bind(e31);
							const Edge e30(t[3], 0);
							const Edge e11(t[1], 1);
							e30.bind(e11);
							m_pendings.removeAt(l);
							m_pendings.removeAt(k);
							m_pendings.removeAt(j);
							m_pendings.removeAt(i);
							i = j = k = l = numPendings;
							found = true;
						}
					}
					if (!found)
					{
						return false;
					}
				}
			}
		}
	}
	if (found)
	{
		while (m_pendings.getSize() > 0)
		{
			insert(m_pendings.back());
			m_pendings.popBack();
		}
		m_pendings.clearAndDeallocate();
	}
	return found;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
