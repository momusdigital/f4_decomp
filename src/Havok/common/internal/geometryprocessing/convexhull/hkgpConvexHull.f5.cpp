// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <new.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141812ea0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:604
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkgpConvexHull_collapseEdges {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1

// src: Havok 2014.1.0 SDK, hkLocalBuffer.h
template <typename ElementType>
class hkFixedArray
{
public:
	__forceinline ElementType& operator[](int position) { return m_data.val()[position]; }
	__forceinline const ElementType& operator[](int position) const { return m_data.val()[position]; }
	__forceinline ElementType* begin() { return m_data.val(); }
	__forceinline const ElementType* begin() const { return m_data.val(); }

protected:
	__forceinline hkFixedArray() {}

	hkPadSpu<ElementType*> m_data;
	hkPadSpu<int> m_size;
};

// src: Havok 2014.1.0 SDK, hkLocalBuffer.h
template <typename ElementType>
class hkLocalBuffer : public hkFixedArray<ElementType>
{
public:
	__forceinline hkLocalBuffer(int itemTotal)
	{
		this->m_data = hkAllocateStack<ElementType>(itemTotal);
		this->m_size = itemTotal;
	}

	__forceinline ~hkLocalBuffer()
	{
		hkDeallocateStack(this->m_data.val(), this->m_size.val());
	}
};

// src: Havok 2014.1.0 SDK, hkStridedVertices.h
struct hkStridedVertices
{
	const hkReal* m_vertices;
	int m_numVertices;
	int m_striding;

	hkStridedVertices(const hkArrayBase<hkVector4f>& points) { set(points.begin(), points.getSize()); }

	template <typename PointType>
	inline void set(const PointType* points, int pointTotal)
	{
		m_vertices = (const hkReal*)points;
		m_numVertices = pointTotal;
		m_striding = sizeof(PointType);
	}
};

// src: Havok 2014.1.0 SDK, hkBitField.h
struct hkBitFieldValue
{
	enum Initialized
	{
		ZERO = 0,
		ONE = 1
	};
};

// src: Havok 2014.1.0 SDK, hkBitField.h
template <class WordStorage>
struct hkBitFieldStorage
{
	__forceinline hkBitFieldStorage(int firstBit, int bitTotal)
		: m_words((bitTotal + 31) >> 5)
		, m_numBits(bitTotal)
	{
		m_words.setSize((bitTotal + 31) >> 5);
	}

	__forceinline int getOffset() const { return 0; }
	__forceinline int getSize() const { return m_numBits; }

	WordStorage m_words;
	int m_numBits;
};

typedef hkBitFieldStorage<hkArray<hkUint32> > hkBitFieldArrayStorage;

// src: Havok 2014.1.0 SDK, hkBitField.h and hkBitField.inl
template <class WordStorage>
class hkBitFieldBase
{
public:
	__forceinline hkBitFieldBase(int bitTotal, hkBitFieldValue::Initialized initialFill)
		: m_storage(0, bitTotal)
	{
		assignAll(initialFill);
	}

	inline ~hkBitFieldBase() {}

	__forceinline void assignAll(int fillValue)
	{
		hkString::memSet4(m_storage.m_words.begin(), -fillValue, m_storage.m_words.getSize());
	}

	__forceinline int getSize() const { return m_storage.getSize(); }

	__forceinline int get(int position) const
	{
		const int wordIdx = (position >> 5) - m_storage.getOffset();
		return ((m_storage.m_words[wordIdx] >> (position & 31)) & 1);
	}

	__forceinline void clear(int position)
	{
		const int wordIdx = (position >> 5) - m_storage.getOffset();
		hkUint32& word = m_storage.m_words[wordIdx];
		word &= ~(1 << (position & 31));
	}

	__forceinline void set(int position)
	{
		const int wordIdx = (position >> 5) - m_storage.getOffset();
		hkUint32& word = m_storage.m_words[wordIdx];
		word |= (1 << (position & 31));
	}

	__forceinline int bitCount() const
	{
		int setTotal = 0;
		const hkUint32* wordArray = m_storage.m_words.begin();
		const int wordTotal = m_storage.m_words.getSize();
		const int lastBit = getSize() - 1;
		hkUint32 lastMask = (~(-1 << (lastBit & 31)) << 1) | 1;

		for (int wordPosition = wordTotal - 1; wordPosition >= 0; wordPosition--, lastMask = (hkUint32)-1)
		{
			setTotal += hkMath::countBitsSet(wordArray[wordPosition] & lastMask);
		}

		return setTotal;
	}

	WordStorage m_storage;
};

// src: Havok 2014.1.0 SDK, hkBitField.h
class hkBitField : public hkBitFieldBase<hkBitFieldArrayStorage>
{
public:
	typedef hkBitFieldBase<hkBitFieldArrayStorage> Base;

	__forceinline hkBitField(int bitTotal, hkBitFieldValue::Initialized initialFill) : Base(bitTotal, initialFill) {}

	~hkBitField();
};

class hkgpConvexHullImpl;

// src: PC_PDB_2019 hkgpConvexHull
class hkgpConvexHull : public hkReferencedObject
{
public:
	struct Vertex {};
	struct Triangle {};
	struct IUserObject;

	// src: Havok 2014.1.0 SDK, hkgpConvexHull.h
	struct BuildConfig
	{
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

	float collapseEdges(const float tolerance, int maxNumVertices);

	int build(const hkVector4f* points, int numPoints, const BuildConfig& config);
	int build(const hkStridedVertices& points, const BuildConfig& config);

	BuildConfig& getConfiguration();

	hkBool isPointInside(const hkVector4f& point, hkBool usePlanes, float planeThickness) const;

	int getNumVertices() const;
	int getNumTriangles() const;

	Vertex* getFirstVertex() const;
	Vertex* getNext(const Vertex* vertex) const;

	Triangle* getFirstTriangle() const;
	Triangle* getNext(const Triangle* triangle) const;

	hkVector4f getPlaneEquation(const Triangle* triangle) const;
	Vertex* getVertex(const Triangle* triangle, int index) const;

	const hkVector4f& getSourcePosition(const Vertex* vertex) const;

	int getIndex(const Vertex* vertex) const;
	int getPlaneIndex(const Triangle* triangle) const;

	hkSimdFloat32 getMaxWidth() const;
	void getWidthBounds(hkSimdFloat32& minWidth, hkSimdFloat32& maxWidth) const;

	hkgpConvexHullImpl* m_data;
	void* m_userData;
	IUserObject* m_userObject;
};

extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];

class hkFourTransposedPointsf
{
public:
	hkVector4f m_vertices[3];
};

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
			pool->m_free = *item;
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
	EDGE next() const
	{
		EDGE e;
		e.m_triangle = m_triangle;
		e.m_index = ip1mod3(m_index);
		return e;
	}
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

	int build(const hkVector4f* points, int numPoints, bool internalInputs, const hkVector4f* projectionPlane);
	bool isPointInside(const hkVector4f& point, bool usePlanes, float planeThickness) const;

	__forceinline void checkIndexing() const
	{
		if (!m_hasIndexing)
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, 512);
			ostr << "No index available (" << m_uid << ") hkgpConvexHull::buildIndices need to be called before this operation.";
			if (hkError::messageError(0x79f9d886, assertBuf, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 358))
			{
				__debugbreak();
			}
		}
	}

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

	static __forceinline hkVector4f planeFromTriangle(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c)
	{
		hkVector4f e0; e0.setSub(b, a);
		hkVector4f e1; e1.setSub(c, a);
		hkVector4f n; n.setCross(e0, e1);
		hkVector4f p; p.setMul(n, n.lengthInverse<3>());
		p.setPlaneConstant(a);
		return p;
	}
};

namespace
{
// src: PC_PDB_2019 EdgeCollapseData
struct EdgeCollapseData
{
	hkVector4f m_collapsedVertex;
	hkSimdFloat32 m_cost;

	static __forceinline bool checkMatrixInversion(const hkMatrix4f& m, const hkMatrix4f& mInv, const hkSimdFloat32& epsilon)
	{
		hkMatrix4f check1; check1.setMul(m, mInv);
		hkMatrix4f check2; check2.setMul(mInv, m);
		hkMatrix4f id; id.setIdentity();
		check1.sub(id);
		check2.sub(id);

		hkMxVector<4> mx1; mx1.moveLoad(&check1.getColumn<0>());
		hkMxVector<4> mx2; mx2.moveLoad(&check2.getColumn<0>());
		mx1.setAbs(mx1);
		mx2.setAbs(mx2);
		mx1.setMax(mx1, mx2);

		hkVector4f maxErr;
		mx1.horizontalMax<4>(maxErr);
		return maxErr.horizontalMax<4>() < epsilon;
	}

	__forceinline void updateCost(const hkMxVector<4>& metrics)
	{
		hkMxVector<4> tmp = metrics;
		hkMxSingle<4> v; v.setVector(m_collapsedVertex);
		tmp.mul(v);
		hkVector4f costVec;
		tmp.horizontalAdd<4>(costVec);
		hkSimdFloat32 cost = costVec.dot<4>(m_collapsedVertex);
		m_cost.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), cost);
	}

	__forceinline void setFromErrorMetrics(hkgpConvexHull* hull, unsigned int edge, const hkVector4f* verts, hkMxVector<4>* qems, const hkSimdFloat32& tol, const hkSimdFloat32& eps)
	{
		const int i0 = edge >> 16;
		const int i1 = edge & 0xFFFF;
		const hkVector4f v0 = verts[i0];
		const hkVector4f v1 = verts[i1];

		hkMxVector<4> q; q.setAdd(qems[i0], qems[i1]);
		hkMatrix4f m;
		{
			hkVector4f lastRow;
			lastRow.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			hkMxVector<4> mat = q;
			mat.setVector<3>(lastRow);
			mat.storeTransposed4(m);
		}
		hkMatrix4f mInv;
		hkResult inversionResult = mInv.setInverse(m, eps);
		if (inversionResult == HK_SUCCESS && checkMatrixInversion(m, mInv, eps))
		{
			m_collapsedVertex.setXYZ_W(mInv.getColumn<3>(), hkSimdFloat32::getConstant<HK_QUADREAL_1>());
			if (hull->isPointInside(m_collapsedVertex, true, tol.getReal()))
			{
				updateCost(q);
				return;
			}
		}
		m_collapsedVertex.setAdd(v1, v0);
		m_collapsedVertex.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
		updateCost(q);
	}
};

// src: PC_PDB_2019 0x14181be60
template <int EDGE_INDEX>
static __forceinline void _addUniqueEdge(const hkgpConvexHull* hull, hkgpConvexHull::Triangle* triangle, hkArray<hkUint32, hkContainerTempAllocator>& edgesOut)
{
	const hkgpConvexHullImpl::Edge edge(static_cast<hkgpConvexHullImpl::Triangle*>(triangle), EDGE_INDEX);
	const hkgpConvexHullImpl::Edge link = edge.link();
	const int neighbourPlane = hull->getPlaneIndex(link.triangle());
	if (hull->getPlaneIndex(triangle) != neighbourPlane)
	{
		const hkUint32 firstIndex = hull->getIndex(edge.start());
		const hkUint32 secondIndex = hull->getIndex(edge.next().start());
		hkUint32 key;
		if (firstIndex < secondIndex)
		{
			key = (firstIndex << 16) | (hkUint16)secondIndex;
		}
		else
		{
			key = (secondIndex << 16) | (hkUint16)firstIndex;
		}

		if (edgesOut.indexOf(key) == -1)
		{
			edgesOut.pushBackUnchecked(key);
		}
	}
}
}

// src: PC_PDB_2019 0x141812ea0
float hkgpConvexHull::collapseEdges(const float tolerance, int maxNumVertices)
{
	if (tolerance < 0.0f)
	{
		return 0.0f;
	}

	hkSimdFloat32 maxError = getMaxWidth() * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
	maxError.setMin(hkSimdFloat32::fromFloat(tolerance), maxError);

	const int numVertices = getNumVertices();
	const int numTriangles = getNumTriangles();

	const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>().sqrt();

	hkLocalBuffer<hkVector4f> sourcePositions(numVertices);

	hkArray<hkVector4f, hkContainerTempAllocator> positions(numVertices);

	for (Vertex* vertex = getFirstVertex(); vertex; vertex = getNext(vertex))
	{
		const int index = getIndex(vertex);

		const hkVector4f position = getSourcePosition(vertex);

		sourcePositions[index] = position;
		positions[index] = position;
	}

	hkLocalBuffer<hkMxVector<4> > qems(numVertices);

	hkString::memClear16(qems.begin(), (numVertices * sizeof(hkMxVector<4>)) / 16);

	hkArray<hkUint32, hkContainerTempAllocator> edges;

	edges.reserve(numTriangles * 3);

	{
		hkArray<hkArray<hkVector4f> > vertexPlanes(numVertices);

		for (Triangle* triangle = getFirstTriangle(); triangle; triangle = getNext(triangle))
		{
			_addUniqueEdge<0>(this, triangle, edges);
			_addUniqueEdge<1>(this, triangle, edges);
			_addUniqueEdge<2>(this, triangle, edges);

			const hkVector4f plane = getPlaneEquation(triangle);

			for (int k = 0; k < 3; ++k)
			{
				const int index = getIndex(getVertex(triangle, k));

				bool isNewPlane = true;

				for (int j = 0; j < vertexPlanes[index].getSize(); ++j)
				{
					if (vertexPlanes[index][j].allEqual<3>(plane, eps))
					{
						isNewPlane = false;
						break;
					}
				}

				vertexPlanes[index].pushBack(plane);

				if (isNewPlane)
				{
					hkMxVector<4> q;
					q.setAsBroadcast(plane);
					hkMxSingle<4> planeSingle;
					planeSingle.setVector(plane);
					q.mul(planeSingle);
					qems[index].add(q);
				}
			}
		}
	}

	hkBitField orphanedVertexIndices(numVertices, hkBitFieldValue::ONE);

	hkArray<EdgeCollapseData, hkContainerTempAllocator> collapsedEdges(edges.getSize());

	hkSimdFloat32 minError = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
	int best = -1;

	for (int i = 0; i < edges.getSize(); ++i)
	{
		EdgeCollapseData& data = collapsedEdges[i];
		data.setFromErrorMetrics(this, edges[i], positions.begin(), qems.begin(), maxError, eps);

		if (data.m_cost < minError)
		{
			minError = data.m_cost;
			best = i;
		}

		orphanedVertexIndices.clear(edges[i] >> 16);
		orphanedVertexIndices.clear(edges[i] & 0xffff);
	}

	int numLeft = numVertices - orphanedVertexIndices.bitCount();

	const hkSimdFloat32 maxErrorSquared = maxError * maxError;

	for (; numLeft > maxNumVertices || (minError < maxErrorSquared && edges.getSize() > 6); --numLeft)
	{
		const int firstVertex = edges[best] >> 16;
		const int secondVertex = edges[best] & 0xffff;

		positions[firstVertex] = collapsedEdges[best].m_collapsedVertex;

		orphanedVertexIndices.set(secondVertex);

		qems[firstVertex].add(qems[secondVertex]);

		edges.removeAt(best);
		collapsedEdges.removeAt(best);

		int i;
		for (i = edges.getSize() - 1; i >= 0; --i)
		{
			int firstIndex = edges[i] >> 16;
			int secondIndex = edges[i] & 0xffff;

			if (firstIndex != firstVertex && secondIndex != firstVertex)
			{
				if (firstIndex == secondVertex)
				{
					firstIndex = firstVertex;
				}
				else if (secondIndex == secondVertex)
				{
					secondIndex = firstVertex;
				}
				else
				{
					continue;
				}
			}

			if (firstIndex > secondIndex)
			{
				hkMath::swap(firstIndex, secondIndex);
			}

			const hkUint32 newKey = (firstIndex << 16) | (secondIndex & 0xffff);

			edges[i] = newKey;

			if (edges.lastIndexOf(newKey) == i)
			{
				collapsedEdges[i].setFromErrorMetrics(this, newKey, positions.begin(), qems.begin(), maxError, eps);
			}
			else
			{
				edges.removeAt(i);
				collapsedEdges.removeAt(i);
			}
		}

		best = 0;

		minError = collapsedEdges[best].m_cost;

		for (i = 1; i < edges.getSize(); ++i)
		{
			const hkSimdFloat32& cost = collapsedEdges[i].m_cost;
			if (cost < minError)
			{
				minError = cost;
				best = i;
			}
		}
	}

	for (int i = numVertices - 1; i >= 0; --i)
	{
		if (orphanedVertexIndices.get(i))
		{
			positions.removeAt(i);
		}
	}

	if (positions.getSize() < numVertices)
	{
		if (numLeft < 3 || build(hkStridedVertices(positions), getConfiguration()) < 2)
		{
			build(sourcePositions.begin(), numVertices, getConfiguration());
			return 0.0f;
		}

		return maxError.getReal();
	}
	else
	{
		return 0.0f;
	}
}

// @f4-second-body 0x141811b40
int hkgpConvexHull::build(const hkVector4f* points, int numPoints, const BuildConfig& config)
{
	m_data->m_config = config;
	return m_data->build(points, numPoints, false, 0);
}

// @f4-second-body 0x141818d90
hkBool hkgpConvexHull::isPointInside(const hkVector4f& point, hkBool usePlanes, float planeThickness) const
{
	return m_data->isPointInside(point, usePlanes, planeThickness);
}

// @f4-second-body 0x141818f50
hkgpConvexHull::BuildConfig& hkgpConvexHull::getConfiguration()
{
	return m_data->m_config;
}

// @f4-second-body 0x141819440
int hkgpConvexHull::getNumVertices() const
{
	return m_data->m_mesh.m_vertices.m_numUsed;
}

// @f4-second-body 0x141819450
hkgpConvexHull::Vertex* hkgpConvexHull::getFirstVertex() const
{
	return m_data->m_mesh.m_vertices.m_used;
}

// @f4-second-body 0x141819460
int hkgpConvexHull::getIndex(const Vertex* vertex) const
{
	m_data->checkIndexing();
	return static_cast<const hkgpConvexHullImpl::Vertex*>(vertex)->m_index;
}

// @f4-second-body 0x141819520
hkgpConvexHull::Vertex* hkgpConvexHull::getNext(const Vertex* vertex) const
{
	return static_cast<const hkgpConvexHullImpl::Vertex*>(vertex)->m_next;
}

// @f4-second-body 0x141819590
const hkVector4f& hkgpConvexHull::getSourcePosition(const Vertex* vertex) const
{
	return static_cast<const hkgpConvexHullImpl::Vertex*>(vertex)->m_source;
}

// @f4-second-body 0x1418195a0
int hkgpConvexHull::getNumTriangles() const
{
	return m_data->m_mesh.m_triangles.m_numUsed;
}

// @f4-second-body 0x1418195b0
hkgpConvexHull::Triangle* hkgpConvexHull::getFirstTriangle() const
{
	return m_data->m_mesh.m_triangles.m_used;
}

// @f4-second-body 0x141819680
hkgpConvexHull::Triangle* hkgpConvexHull::getNext(const Triangle* triangle) const
{
	return static_cast<const hkgpConvexHullImpl::Triangle*>(triangle)->m_next;
}

// @f4-second-body 0x141819690
int hkgpConvexHull::getPlaneIndex(const Triangle* triangle) const
{
	m_data->checkIndexing();
	return static_cast<const hkgpConvexHullImpl::Triangle*>(triangle)->m_plane.m_index;
}

// @f4-second-body 0x141819750
hkVector4f hkgpConvexHull::getPlaneEquation(const Triangle* triangle) const
{
	const hkVector4f a = getSourcePosition(getVertex(triangle, 0));
	const hkVector4f b = getSourcePosition(getVertex(triangle, 1));
	const hkVector4f c = getSourcePosition(getVertex(triangle, 2));
	return hkgpConvexHullImpl::planeFromTriangle(a, b, c);
}

// @f4-second-body 0x1418198a0
hkgpConvexHull::Vertex* hkgpConvexHull::getVertex(const Triangle* triangle, int index) const
{
	return static_cast<const hkgpConvexHullImpl::Triangle*>(triangle)->m_vertices[index];
}

// @f4-second-body 0x141819940
hkSimdFloat32 hkgpConvexHull::getMaxWidth() const
{
	hkSimdFloat32 minWidth;
	hkSimdFloat32 maxWidth;
	getWidthBounds(minWidth, maxWidth);
	return minWidth;
}
}   // namespace ns_hkgpConvexHull_collapseEdges
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141814820  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:943
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma push_macro("hkVAR_UNROLL")
namespace ns_hkgpConvexHull_mergePlanes {
// The game's Havok build has no math constructors and no implicit SIMD to float conversions, and its hkSimdFloat32
// compares through members.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkBaseTypes.h
#define hkVAR_UNROLL(x, c) do { { const int hkI = 0 % (x); if (0 < (x)) { c; } } { const int hkI = 1 % (x); if (1 < (x)) { c; } } { const int hkI = 2 % (x); if (2 < (x)) { c; } } { const int hkI = 3 % (x); if (3 < (x)) { c; } } } while (0)

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb/hkAabbUtil.h
namespace hkAabbUtil
{
void calcAabb(const hkVector4f* points, int numPoints, hkAabb& aabbOut);
}

namespace hkAlgorithm
{
// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
template <typename T>
class less
{
public:
    hkBool32 operator()(const T& a, const T& b) { return (a < b); }
};

template <typename T, typename L>
void __cdecl explicitStackQuickSort(T* pArr, int iSize, L cmpLess);

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
template <typename T>
// Q14: forced inline, kept for the bytes; 5778 B with it (exact), 5762 B without it with 3521 bytes differing
__forceinline void __cdecl explicitStackQuickSort(T* pArr, int iSize)
{
    explicitStackQuickSort(pArr, iSize, less<T>());
}
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    T* begin() { return m_data; }
    const T* begin() const { return m_data; }

protected:
    hkFixedArray() {}

    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalBuffer.h
template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what = 0)
    {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_size = capacity;
    }

    // Q14: forced inline, kept for the bytes; 5778 B with it (exact), 5778 B without it with 316 bytes differing
    __forceinline ~hkLocalBuffer() { hkDeallocateStack(this->m_data.val(), this->m_size); }

    int getSize() const { return this->m_size; }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
template <class Storage>
struct hkBitFieldStorage
{
    // Q14: forced inline, kept for the bytes; 5778 B with it (exact), 5618 B without it with 4680 bytes differing
    __forceinline hkBitFieldStorage(int startBit, int numBits)
        : m_words((numBits + 31) >> 5)
        , m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
    }

    int getOffset() const { return 0; }

    Storage m_words;
    int m_numBits;
};

typedef hkBitFieldStorage<hkArray<hkUint32> > hkBitFieldArrayStorage;

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
struct hkBitFieldValue
{
    enum Initialized
    {
        ZERO = 0,
        ONE = 1
    };
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h and hkBitField.inl
template <class Storage>
class hkBitFieldBase
{
public:
    // Q14: forced inline, kept for the bytes; 5778 B with it (exact), 5586 B without it with 4672 bytes differing
    __forceinline hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue)
        : m_storage(0, numBits)
    {
        assignAll(initialValue);
    }

    inline ~hkBitFieldBase() {}

    void assignAll(int bitVal)
    {
        hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
    }

    int get(int index) const
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
    }

    void set(int index)
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        m_storage.m_words[wordIdx] |= (1 << (index & 31));
    }

protected:
    Storage m_storage;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
class hkBitField : public hkBitFieldBase<hkBitFieldArrayStorage>
{
public:
    typedef hkBitFieldBase<hkBitFieldArrayStorage> Base;

    // Q14: forced inline, kept for the bytes; 5778 B with it (exact), 5586 B without it with 4672 bytes differing
    __forceinline hkBitField(int numBits, hkBitFieldValue::Initialized initialValue) : Base(numBits, initialValue) {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Sphere/hkSphere.h
class hkSphere
{
public:
    hkSphere() {}

    inline void setPosition(const hkVector4& newPos) { m_pos.setXYZ(newPos); }
    inline void setRadius(hkSimdRealParameter newRadius) { m_pos.setW(newRadius); }

protected:
    hkVector4 m_pos;
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h
class hkgpTopology
{
public:
    typedef hkUlong Uid;

    template <typename T>
    static void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = reinterpret_cast<T*>(uid);
    }

    template <typename T>
    static void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef TRIANGLE tTriangle;

        Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        TRIANGLE* triangle() const { return (m_triangle); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

namespace hkGeometryProcessing
{
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h
template <typename T, const int POOL_SIZE, typename ALLOC = hkContainerHeapAllocator>
struct PoolAllocator
{
    struct Pool;

private:
    Pool* m_firstPool;
};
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
        public:
            T* next() const { return (m_next); }

        private:
            T* m_next;
            T* m_prev;
        };

        T* getFirst() const { return (m_used); }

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
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        VERTEX vertex(int i) const { return (m_vertices[i]); }
        Uid link(int i) const { return (m_links[i]); }
        Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOC = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    virtual ~hkgpAbstractMesh();
    virtual void reset();

    hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase> m_vertices;
    hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase> m_triangles;
};

class hkgpConvexHullImpl;
class hkFourTransposedPointsf;

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h
class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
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

    struct Vertex
    {
    };

    struct Triangle
    {
    };

    virtual ~hkgpConvexHull();

    int build(const hkVector4* points, int numPoints, const BuildConfig& config);
    int buildFromDiscs(const hkVector4* planes, hkSphere* boundingSpheres, int numPlanes, const BuildConfig& config);
    hkReal mergePlanes(const hkReal tolerance);
    hkResult buildMassProperties();
    hkBool hasMassProperties() const;
    BuildConfig& getConfiguration();
    int getDimensions() const;
    int getNumPlanes() const;
    const hkVector4& getPlane(int index) const;
    int getNumVertices() const;
    int getNumTriangles() const;
    int getIndex(const Vertex* vertex) const;
    const hkVector4& getSourcePosition(const Vertex* vertex) const;
    Triangle* getFirstTriangle() const;
    Triangle* getNext(const Triangle* triangle) const;
    int getPlaneIndex(const Triangle* triangle) const;
    Vertex* getVertex(const Triangle* triangle, int index) const;
    // hkgpConvexHull::getMinWidth (PDB 1.10.155); the shared map names this address getMaxWidth.
    hkSimdReal getMinWidth() const;
    hkSimdReal getSphericity() const;

protected:
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// src: PDB 1.10.155 (class and members)
class hkgpConvexHullImpl
{
public:
    struct Vertex;
    struct Triangle;

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle> tBase;
        Edge(Triangle* t, int i) : tBase(t, i) {}
        Edge(hkgpTopology::Uid id) : tBase(id) {}
    };

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        hkVector4 m_source;
        int m_x[3];
        hkReal m_scratch;
        int m_refs;
        int m_index;
    };

    struct Plane
    {
        int m_c[3];
        hkInt64 m_d;
        int m_index;
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        Plane m_plane;
        int m_pid;
        int m_index;
    };

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    hkgpAbstractMesh<Edge, Vertex, Triangle> m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4 m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4 m_projectionAxis;
    hkVector4 m_projectionPlane;
    hkVector4 m_origin;
    hkVector4 m_scale;
    hkVector4 m_scaleInv;
    hkTransform m_localTransform;
    hkVector4 m_inertia;
    hkMatrix3 m_inertiaMatrix;
    hkSimdReal m_volume;
    hkSimdReal m_surface;
    int m_dimensions;
    int m_pid;
    hkUint32 m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};
static_assert(sizeof(hkgpConvexHullImpl) == 0x1f0, "hkgpConvexHullImpl");
static_assert(sizeof(hkgpConvexHullImpl::Vertex) == 0x40, "Vertex");
static_assert(sizeof(hkgpConvexHullImpl::Triangle) == 0x68, "Triangle");

namespace
{
// src: PDB 1.10.155 (class and members)
struct EdgeData
{
    EdgeData()
    {
        m_dist.setZero();
        m_cost = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
    }

    void addNeighboringVertex(const hkgpConvexHull* hull, const hkVector4& plane, const hkVector4& pt)
    {
        m_dist.setMax(m_dist, -plane.dot4xyz1(pt));
    }

    void computeCost(const hkgpConvexHull* hull, const hkVector4* planes, hkUint32 edge, const hkSimdReal& tol)
    {
        if (m_dist.isGreater(tol))
        {
            m_cost = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
        }
        else
        {
            const int firstPlane = edge >> 16;
            const int secondPlane = edge & 0xffff;

            hkVector4 first = planes[firstPlane];
            hkVector4 second = planes[secondPlane];

            const hkSimdReal cosAngle = first.dot<3>(second);
            if (cosAngle.isGreater(hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
            {
                m_cost.setReciprocal(cosAngle);
                m_cost.mul(m_dist);
            }
            else
            {
                m_cost = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
            }
        }
    }

    hkSimdReal m_dist;
    hkSimdReal m_cost;
};

// src: PDB 1.10.155 (name and parameters)
template <int INDEX>
inline void _insertUniqueFaceEdge(const hkgpConvexHull* hull, hkgpConvexHull::Triangle* triangle,
                                  const hkVector4* vertices, const hkUint32* faceVertices,
                                  const int* faceVerticesOffset, hkArray<hkUint32>::Temp& edgesOut,
                                  hkArray<EdgeData>::Temp& edgeDataOut, hkArray<hkSphere>::Temp& boundingSpheres,
                                  hkArray<hkVector4>::Temp& boundingPlanes)
{
    const hkgpConvexHullImpl::Edge side(static_cast<hkgpConvexHullImpl::Triangle*>(triangle), INDEX);
    hkgpConvexHullImpl::Triangle* adjacent = side.link().triangle();

    if (hull->getPlaneIndex(triangle) != hull->getPlaneIndex(adjacent))
    {
        hkUint32 firstPlane = hull->getPlaneIndex(triangle);
        hkUint32 secondPlane = hull->getPlaneIndex(adjacent);
        hkUint32 packedEdge = (firstPlane << 16) | (secondPlane & 0xffff);
        if (edgesOut.indexOf(packedEdge) == -1)
        {
            edgesOut.pushBackUnchecked(packedEdge);
            EdgeData& data = edgeDataOut.expandOne();
            for (int i = faceVerticesOffset[firstPlane]; i < faceVerticesOffset[firstPlane + 1]; ++i)
            {
                data.addNeighboringVertex(hull, hull->getPlane(secondPlane), vertices[faceVertices[i] & 0xffff]);
            }
        }
    }
}
}

// src: PC_PDB_2019 0x141814820
hkReal hkgpConvexHull::mergePlanes(const hkReal tolerance)
{
    if (tolerance < 0.0f || getDimensions() != 3)
    {
        return 0.0f;
    }

    if (!hasMassProperties())
    {
        buildMassProperties();
    }

    hkSimdReal maxDistance;
    maxDistance = getMinWidth() * getSphericity();
    hkSimdReal maxCost;
    maxCost.setMin(hkSimdReal::fromFloat(tolerance) * hkSimdReal::getConstant<HK_QUADREAL_2>(), maxDistance);

    const int numPlanes = getNumPlanes();
    const int numTriangles = getNumTriangles();
    const int numVertices = getNumVertices();

    hkLocalBuffer<hkVector4> hullPlanes(numPlanes);
    for (int i = 0; i < numPlanes; ++i)
    {
        hullPlanes[i] = getPlane(i);
    }

    hkBitField orphanedPlanes(numPlanes, hkBitFieldValue::ZERO);

    hkArray<hkSphere>::Temp boundingSpheres;
    boundingSpheres.reserve(numPlanes);
    hkArray<hkVector4>::Temp boundingPlanes;
    boundingPlanes.reserve(numPlanes);

    hkArray<hkUint32>::Temp edges;
    edges.reserve(numTriangles * 3);
    hkArray<EdgeData>::Temp edgeData;
    edgeData.reserve(numTriangles * 3);
    hkLocalBuffer<hkVector4> positions(numVertices);

    {
        hkArray<hkUint32>::Temp faceVertices;
        faceVertices.reserve(numPlanes * 4);
        hkArray<int>::Temp faceStarts(numPlanes + 1, 0);

        for (Triangle* triangle = getFirstTriangle(); triangle; triangle = getNext(triangle))
        {
            const hkUint32 faceIndex = getPlaneIndex(triangle);
            const hkUint32 planeKey = faceIndex << 16;
            hkVAR_UNROLL(3, {
                const Vertex* corner = getVertex(triangle, hkI);
                const int cornerIndex = getIndex(corner);
                const int faceVertex = (cornerIndex & 0xffff) | planeKey;
                if (faceVertices.indexOf(faceVertex) == -1)
                {
                    positions[cornerIndex] = getSourcePosition(corner);
                    faceVertices.pushBack(faceVertex);
                    faceStarts[faceIndex + 1]++;
                }
            });
        }

        hkAlgorithm::explicitStackQuickSort(faceVertices.begin(), faceVertices.getSize());

        for (int i = 1; i < numPlanes; ++i)
        {
            faceStarts[i + 1] += faceStarts[i];
        }

        for (Triangle* triangle = getFirstTriangle(); triangle; triangle = getNext(triangle))
        {
            hkVAR_UNROLL(3, (_insertUniqueFaceEdge<hkI>(this, triangle, positions.begin(), faceVertices.begin(),
                                                        faceStarts.begin(), edges, edgeData, boundingSpheres,
                                                        boundingPlanes)));
        }
    }

    int bestEdge = -1;
    hkSimdReal bestCost = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
    for (int i = 0; i < edges.getSize(); ++i)
    {
        edgeData[i].computeCost(this, hullPlanes.begin(), edges[i], maxDistance);
        if (edgeData[i].m_cost < bestCost)
        {
            bestEdge = i;
            bestCost = edgeData[i].m_cost;
        }
    }

    if (bestCost >= maxCost)
    {
        return 0.0f;
    }

    while (bestCost < maxCost)
    {
        const hkUint32 mergedPair = edges[bestEdge];
        const int keptPlane = mergedPair >> 16;
        const int orphanedPlane = mergedPair & 0xffff;

        const hkUint32 oppositePair = (orphanedPlane << 16) | (keptPlane & 0xffff);
        const int oppositeIndex = edges.indexOf(oppositePair);

        {
            hkSimdReal inverseSum;
            inverseSum.setAdd(edgeData[oppositeIndex].m_dist, edgeData[bestEdge].m_dist);
            inverseSum.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverseSum);
            hkSimdReal keptWeight;
            keptWeight.setMul(edgeData[bestEdge].m_dist, inverseSum);
            hkSimdReal orphanedWeight;
            orphanedWeight.setSub(hkSimdReal::getConstant<HK_QUADREAL_1>(), keptWeight);

            hkVector4& mergedPlane = hullPlanes[keptPlane];
            mergedPlane.mul(keptWeight);
            mergedPlane.addMul(hullPlanes[orphanedPlane], orphanedWeight);
            mergedPlane.normalize<3>();

            hkSimdReal distance = -hkSimdReal::getConstant<HK_QUADREAL_MAX>();
            for (int i = 0; i < numVertices; ++i)
            {
                distance.setMax(distance, mergedPlane.dot<3>(positions[i]));
            }
            distance.setMin(distance, -mergedPlane.getW());
            mergedPlane.setW(-distance);
        }

        orphanedPlanes.set(orphanedPlane);
        edgeData[bestEdge].m_dist = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
        edgeData[oppositeIndex].m_dist = hkSimdReal::getConstant<HK_QUADREAL_MAX>();

        for (int i = edges.getSize() - 1; i >= 0; --i)
        {
            const int firstPlane = edges[i] >> 16;
            const int secondPlane = edges[i] & 0xffff;

            if (firstPlane == keptPlane || secondPlane == keptPlane)
            {
                // Already an edge of the merged plane: only its cost changes.
            }
            else if (firstPlane == orphanedPlane)
            {
                edges[i] = (keptPlane << 16) | (secondPlane & 0xffff);
            }
            else if (secondPlane == orphanedPlane)
            {
                edges[i] = (firstPlane << 16) | (keptPlane & 0xffff);
            }
            else
            {
                continue;
            }

            if (edges.lastIndexOf(edges[i]) == i)
            {
                edgeData[i].m_dist.add(bestCost);
                edgeData[i].computeCost(this, hullPlanes.begin(), edges[i], maxDistance);
            }
            else
            {
                edges.removeAt(i);
                edgeData.removeAt(i);
            }
        }

        bestEdge = 0;
        bestCost = edgeData[0].m_cost;
        for (int i = 1; i < edges.getSize(); ++i)
        {
            if (edgeData[i].m_cost < bestCost)
            {
                bestCost = edgeData[i].m_cost;
                bestEdge = i;
            }
        }
    }

    {
        hkSimdReal diagonal;
        hkAabb invalidBox;
        invalidBox.setEmpty();
        hkArray<hkAabb>::Temp faceBoxes(numPlanes, invalidBox);
        for (Triangle* triangle = getFirstTriangle(); triangle; triangle = getNext(triangle))
        {
            const int faceIndex = getPlaneIndex(triangle);
            hkVAR_UNROLL(3, faceBoxes[faceIndex].includePoint(getSourcePosition(getVertex(triangle, hkI))));
        }

        {
            hkVector4 boxSize;
            hkAabb aabb;
            aabb.setEmpty();
            hkAabbUtil::calcAabb(positions.begin(), positions.getSize(), aabb);
            aabb.getExtents(boxSize);
            diagonal = boxSize.length<3>();
        }

        for (int i = 0; i < numPlanes; ++i)
        {
            if (!orphanedPlanes.get(i) && faceBoxes[i].isValid())
            {
                const hkVector4& plane = hullPlanes[i];
                boundingPlanes.pushBack(plane);

                hkSphere& disc = boundingSpheres.expandOne();
                hkVector4 boxCenter;
                faceBoxes[i].getCenter(boxCenter);
                const hkSimdReal distance = plane.dot4xyz1(boxCenter);
                boxCenter.setAddMul(boxCenter, plane, -distance);
                disc.setPosition(boxCenter);
                disc.setRadius(diagonal);
            }
        }
    }

    const int numKept = boundingPlanes.getSize();
    if (numKept >= 4
        && buildFromDiscs(boundingPlanes.begin(), boundingSpheres.begin(), numKept, getConfiguration()) >= 2)
    {
        return maxCost.getReal();
    }
    else
    {
        build(positions.begin(), positions.getSize(), getConfiguration());
        return 0.0f;
    }
}

// @f4-second-body
// src: PC_PDB_2019 0x141818f50
hkgpConvexHull::BuildConfig& hkgpConvexHull::getConfiguration()
{
    return m_data->m_config;
}

// @f4-second-body
// src: PC_PDB_2019 0x141819590
const hkVector4& hkgpConvexHull::getSourcePosition(const Vertex* vertex) const
{
    return static_cast<const hkgpConvexHullImpl::Vertex*>(vertex)->m_source;
}

// @f4-second-body
// src: PC_PDB_2019 0x1418195b0
hkgpConvexHull::Triangle* hkgpConvexHull::getFirstTriangle() const
{
    return m_data->m_mesh.m_triangles.getFirst();
}

// @f4-second-body
// src: PC_PDB_2019 0x141819680
hkgpConvexHull::Triangle* hkgpConvexHull::getNext(const Triangle* triangle) const
{
    return static_cast<const hkgpConvexHullImpl::Triangle*>(triangle)->next();
}

// @f4-second-body
// src: PC_PDB_2019 0x1418198a0
hkgpConvexHull::Vertex* hkgpConvexHull::getVertex(const Triangle* triangle, int index) const
{
    return static_cast<const hkgpConvexHullImpl::Triangle*>(triangle)->vertex(index);
}
}   // namespace ns_hkgpConvexHull_mergePlanes
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma pop_macro("hkVAR_UNROLL")

// @f4 0x141815ec0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1202
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHull_expandByPlanarMargin {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok hkStridedVertices (vertex stream view)
struct hkStridedVertices
{
    hkStridedVertices() {}
    hkStridedVertices(const hkArrayBase<hkVector4f>& vertices) { set(vertices.begin(), vertices.getSize()); }

    void set(const hkVector4f* vertices, int numVertices)
    {
        m_vertices = reinterpret_cast<const float*>(vertices);
        m_numVertices = numVertices;
        m_striding = sizeof(hkVector4f);
    }

    const float* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHullImpl;

// src: PC_PDB_2019 (class, base, members and size)
class hkgpConvexHull : public hkReferencedObject
{
public:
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

    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES
    };

    struct Vertex;
    struct Triangle;
    struct IUserObject;

    int build(const hkStridedVertices& points, const BuildConfig& config);
    // Q14: inline array overload; its scoped strided view lets every case share one stack slot
    inline int build(const hkArrayBase<hkVector4f>& points, const BuildConfig& config)
    {
        hkStridedVertices stridedPoints;
        stridedPoints.set(points.begin(), points.getSize());
        return build(stridedPoints, config);
    }
    void buildIndices(float weldTolerance, hkBool keepPositions);
    hkResult buildMassProperties();
    int getDimensions() const;
    const hkVector4f& getProjectionPlane() const;
    int getNumVertices() const;
    Vertex* getFirstVertex() const;
    Vertex* getNext(const Vertex* vertex) const;
    const hkVector4f& getSourcePosition(const Vertex* vertex) const;
    int getNumTriangles() const;
    Triangle* getFirstTriangle() const;
    Triangle* getNext(const Triangle* triangle) const;
    hkVector4f getPlaneEquation(const Triangle* triangle) const;
    Vertex* getVertex(const Triangle* triangle, int index) const;
    const hkVector4f& getCentroid() const;
    void fetchPositions(Inputs inputs, hkArray<hkVector4f, hkContainerHeapAllocator>& positionsOut) const;
    hkBool expandByPlanarMargin(float margin);

    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// Stand-in for the hull implementation: the vertex list head and the cached state flags.
struct hkgpConvexHullImplVertex
{
    hkgpConvexHullImplVertex* m_prev;
    hkgpConvexHullImplVertex* m_next;
    hkVector4f m_source;
};

struct hkgpConvexHullImplList
{
    void* m_allocator;
    hkgpConvexHullImplVertex* m_used;
    int m_numUsed;
    unsigned int m_uid;
};

struct hkgpConvexHullImplMesh : public hkReferencedObject
{
    hkgpConvexHullImplList m_vertices;
    hkgpConvexHullImplList m_triangles;
};

class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};

class hkgpConvexHullImpl
{
public:
    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    hkgpConvexHullImplMesh m_mesh;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_pendings;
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
    hkInt32 m_dimensions;
    hkInt32 m_pid;
    hkUint32 m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};

static_assert(sizeof(hkgpConvexHull::BuildConfig) == 16, "BuildConfig layout");
static_assert(sizeof(hkgpConvexHull) == 40, "hkgpConvexHull layout");
static_assert(offsetof(hkgpConvexHullImpl, m_mesh) == 0x18, "impl mesh");
static_assert(offsetof(hkgpConvexHullImpl, m_dimensions) == 0x1e0, "impl dimensions");
static_assert(offsetof(hkgpConvexHullImpl, m_hasMassProperties) == 0x1ec, "impl mass flag");
static_assert(offsetof(hkgpConvexHullImpl, m_hasIndexing) == 0x1ee, "impl indexing flag");

// Q14: same-unit accessor bodies (each equal to the game's own 8-11 byte accessor); knowing they only read lets the
// caller keep the fresh array's capacity and the impl pointer across the calls
int hkgpConvexHull::getDimensions() const
{
    return m_data->m_dimensions;
}

int hkgpConvexHull::getNumVertices() const
{
    return m_data->m_mesh.m_vertices.m_numUsed;
}

int hkgpConvexHull::getNumTriangles() const
{
    return m_data->m_mesh.m_triangles.m_numUsed;
}

// src: PC_PDB_2019 0x141815ec0
hkBool hkgpConvexHull::expandByPlanarMargin(float margin)
{
    // Q14: the cached state goes through a named impl pointer; the single-point case reads m_data again
    hkgpConvexHullImpl* data = m_data;
    const BuildConfig config = data->m_config;
    const bool hasIndexing = data->m_hasIndexing;
    const bool hasMassProperties = data->m_hasMassProperties;
    const hkSimdFloat32 halfMargin = hkSimdFloat32::fromFloat(margin) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    switch (getDimensions())
    {
    case 0:
        {
            hkArray<hkVector4f> vertices;
            const hkVector4f center = m_data->m_mesh.m_vertices.m_used->m_source;
            vertices.setSize(6);
            vertices[0].setAddMul(center, hkVector4f::getConstant<HK_QUADREAL_1000>(), halfMargin);
            vertices[1].setAddMul(center, hkVector4f::getConstant<HK_QUADREAL_1000>(), -halfMargin);
            vertices[2].setAddMul(center, hkVector4f::getConstant<HK_QUADREAL_0100>(), halfMargin);
            vertices[3].setAddMul(center, hkVector4f::getConstant<HK_QUADREAL_0100>(), -halfMargin);
            vertices[4].setAddMul(center, hkVector4f::getConstant<HK_QUADREAL_0010>(), halfMargin);
            vertices[5].setAddMul(center, hkVector4f::getConstant<HK_QUADREAL_0010>(), -halfMargin);
            build(vertices, config);
        }
        break;
    case 1:
        {
            hkArray<hkVector4f> vertices;
            vertices.reserve(10);
            fetchPositions(SOURCE_VERTICES, vertices);
            hkVector4f a = vertices[0];
            hkVector4f b = vertices[1];
            hkVector4f axis; axis.setSub(b, a);
            hkVector4f p0; hkVector4Util::calculatePerpendicularVector(axis, p0);
            hkVector4f p1; p1.setCross(axis, p0);
            p0.normalize<3>();
            p0.mul(halfMargin);
            p1.normalize<3>();
            p1.mul(halfMargin);
            vertices.expandOne().setAdd(a, p0);
            vertices.expandOne().setSub(a, p0);
            vertices.expandOne().setAdd(a, p1);
            vertices.expandOne().setSub(a, p1);
            vertices.expandOne().setAdd(b, p0);
            vertices.expandOne().setSub(b, p0);
            vertices.expandOne().setAdd(b, p1);
            vertices.expandOne().setSub(b, p1);
            build(vertices, config);
        }
        break;
    case 2:
        {
            hkArray<hkVector4f> vertices;
            const hkVector4f centroid = getCentroid();
            const hkVector4f plane = getProjectionPlane();
            vertices.reserve(getNumVertices() * 3);
            fetchPositions(SOURCE_VERTICES, vertices);
            const hkSimdFloat32 sMargin = hkSimdFloat32::fromFloat(margin);
            for (const Vertex* vertex = getFirstVertex(); vertex; vertex = getNext(vertex))
            {
                const hkVector4f& position = getSourcePosition(vertex);
                vertices.expandOne().setAddMul(position, plane, sMargin);
                vertices.expandOne().setAddMul(position, plane, -sMargin);
            }
            if (build(vertices, config) != 3)
            {
                vertices.clear();
                vertices.pushBack(centroid);
                build(vertices, config);
                return expandByPlanarMargin(margin);
            }
        }
        break;
    case 3:
        {
            hkArray<hkVector4f> vertices;
            vertices.reserve(getNumTriangles() * 3 * 2);
            fetchPositions(SOURCE_VERTICES, vertices);
            const hkSimdFloat32 sMargin = hkSimdFloat32::fromFloat(margin);
            for (const Triangle* triangle = getFirstTriangle(); triangle; triangle = getNext(triangle))
            {
                const hkVector4f plane = getPlaneEquation(triangle);
                if (plane.isNormalized<3>())
                {
                    const hkVector4f& trianglePlane = plane;
                    const hkSimdFloat32& marginStep = sMargin;
                    hkVector4f offset; offset.setMul(trianglePlane, marginStep);
                    for (int i = 0; i < 3; ++i)
                    {
                        const hkVector4f& position = getSourcePosition(getVertex(triangle, i));
                        vertices.expandOne().setAdd(offset, position);
                    }
                }
            }
            build(vertices, config);
        }
        break;
    default:
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Invalid dimemsions for that operation";
            if (hkError::messageError(0x172cdf48, assertBuf, "GeometryProcessing\\ConvexHull\\hkgpConvexHull.cpp", 1304))
            {
                __debugbreak();
            }
        }
    }

    if (getDimensions() == 3)
    {
        if (hasIndexing)
        {
            buildIndices(0.99999f, false);
        }
        if (hasMassProperties)
        {
            buildMassProperties();
        }
        return true;
    }
    return false;
}
}   // namespace ns_hkgpConvexHull_expandByPlanarMargin
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141816980  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull.cpp:1416
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma push_macro("g_intVectorConstants")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkVAR_UNROLL")
namespace ns_hkgpConvexHull_absoluteScale {
// The Havok 2014.1.0 build of the game disables the math constructors, the old vector interface and the implicit
// SIMD to float conversions for this unit.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define g_vectorfConstants g_vectorfConstants_2
#define g_intVectorConstants g_intVectorConstants_2
#undef g_vectorfConstants
#undef g_intVectorConstants

extern "C" const char str_No_index_available[];
extern "C" const char str_hkgpConvexHull_buildIndices_need_to_be_c[];
extern "C" const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkBaseTypes.h
#define hkVAR_UNROLL(x, c) do { { const int hkI = 0 % (x); if (0 < (x)) { c; } } { const int hkI = 1 % (x); if (1 < (x)) { c; } } { const int hkI = 2 % (x); if (2 < (x)) { c; } } { const int hkI = 3 % (x); if (3 < (x)) { c; } } } while (0)

namespace hkAabbUtil
{
void calcAabb(const hkVector4f* points, int numPoints, hkAabb& aabbOut);
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    // Q14: forced inline; without it the target is 8690 B, 4204 differing bytes.
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    // Q14: forced inline; without it the target is 8386 B, 7537 differing bytes.
    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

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

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Sphere/hkSphere.h
class hkSphere
{
public:
    hkSphere() {}

    inline void setPosition(const hkVector4& newPos) { m_pos.setXYZ(newPos); }
    inline void setRadius(hkSimdRealParameter newRadius) { m_pos.setW(newRadius); }

protected:
    hkVector4 m_pos;
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h
class hkgpTopology
{
public:
    typedef hkUlong Uid;

    template <typename T>
    static void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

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

    public:
        Edge() {}
        Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        TRIANGLE* triangle() const { return (m_triangle); }
        tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h
namespace hkGeometryProcessing
{
template <typename T, const int N, typename ALLOCATOR = hkContainerHeapAllocator>
struct PoolAllocator
{
    struct Pool;

private:
    Pool* m_firstPool;
};
}

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h
struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
        public:
            T* next() const { return (m_next); }

            Item() : BASE() {}

        private:
            T* m_next;
            T* m_prev;
        };

        T* getFirst() const { return (m_used); }
        int getSize() const { return (m_numUsed); }

    private:
        ALLOCATOR m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        VERTEX vertex(int i) const { return (m_vertices[i]); }
        VERTEX& vertex(int i) { return (m_vertices[i]); }
        Uid link(int i) const { return (m_links[i]); }
        Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    virtual ~hkgpAbstractMesh();
    virtual void reset();

    hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase> m_vertices;
    hkgpAbstractMeshDefinitions::List<TRIANGLE, typename TRIANGLE::tBase> m_triangles;
};

class hkgpConvexHullImpl;
class hkFourTransposedPointsf;

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h
class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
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

    struct AbsoluteScaleConfig
    {
        enum Method
        {
            SKM_VERTICES,
            SKM_PLANES,
            SKM_CLAMPED_PLANES,
            NUM_METHODS
        };

        Method m_method;
        hkReal m_minComDistance;
        hkReal m_featurePreservationFactor;
    };

    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES
    };

    struct IUserObject;

    struct Vertex
    {
    };

    struct Triangle
    {
    };

    virtual ~hkgpConvexHull();

    int build(const hkVector4* points, int numPoints, const BuildConfig& config);
    int buildPlanar(const hkVector4* points, int numPoints, const hkVector4& plane, const BuildConfig& config);
    int buildFromPlanes(const hkVector4* planes, int numPlanes, const BuildConfig& config);
    int buildFromPlanes(const hkVector4* planes, int numPlanes, const hkVector4& projectionPlane, const BuildConfig& config);
    int buildFromDiscs(const hkVector4* planes, hkSphere* boundingSpheres, int numPlanes, const BuildConfig& config);
    hkReal absoluteScale(const hkReal offset, const AbsoluteScaleConfig& config);
    void buildIndices(hkReal minCosAngle, hkBool forceRebuild);
    hkResult buildMassProperties();
    int getNumPlanes() const;
    const hkVector4& getPlane(int index) const;
    int getIndex(const Vertex* vertex) const;
    Triangle* getNext(const Triangle* triangle) const;
    int getPlaneIndex(const Triangle* triangle) const;
    Vertex* getVertex(const Triangle* triangle, int index) const;
    hkSimdReal getMinimumDistanceFromPlane(const hkVector4& plane) const;
    const hkVector4& getCentroid() const;
    const hkVector4& getCenterOfMass() const;
    void fetchPositions(Inputs inputs, hkArray<hkVector4>& positions) const;

    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
};

// The members of hkgpConvexHull that this file carries as second bodies, under their addresses.
int hkgpConvexHull_build_hkStridedVertices(hkgpConvexHull* self, const hkStridedVertices& points, const hkgpConvexHull::BuildConfig& config); // build
int hkgpConvexHull_buildPlanar_hkStridedVertices(hkgpConvexHull* self, const hkStridedVertices& points, const hkVector4& plane, const hkgpConvexHull::BuildConfig& config); // buildPlanar
hkgpConvexHull::BuildConfig& hkgpConvexHull_getConfiguration(hkgpConvexHull* self); // getConfiguration
int hkgpConvexHull_getDimensions(const hkgpConvexHull* self); // getDimensions
const hkVector4& hkgpConvexHull_getProjectionPlane(const hkgpConvexHull* self); // getProjectionPlane
int hkgpConvexHull_getNumVertices(const hkgpConvexHull* self); // getNumVertices
hkgpConvexHull::Vertex* hkgpConvexHull_getFirstVertex(const hkgpConvexHull* self); // getFirstVertex
hkgpConvexHull::Vertex* hkgpConvexHull_getNext_Vertex(const hkgpConvexHull* self, const hkgpConvexHull::Vertex* vertex); // getNext
const hkVector4& hkgpConvexHull_getSourcePosition(const hkgpConvexHull* self, const hkgpConvexHull::Vertex* vertex); // getSourcePosition
hkgpConvexHull::Triangle* hkgpConvexHull_getFirstTriangle(const hkgpConvexHull* self); // getFirstTriangle

// src: PDB 1.10.155 (class and members)
class hkgpConvexHullImpl
{
public:
    struct Vertex;
    struct Triangle;

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        typedef hkgpTopology::Edge<Edge, Vertex, Triangle> tBase;
        Edge() {}
        Edge(Triangle* t, int i) : tBase(t, i) {}
        Edge(hkgpTopology::Uid id) : tBase(id) {}
    };

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        typedef hkgpConvexHull::Vertex tBase;
        hkVector4 m_source;
        int m_x[3];
        hkReal m_scratch;
        int m_refs;
        int m_index;
    };

    struct Plane
    {
        int m_c[3];
        hkInt64 m_d;
        int m_index;
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        typedef hkgpConvexHull::Triangle tBase;
        Plane m_plane;
        int m_pid;
        int m_index;
    };

    // Q14: forced inline; without it the target is 8706 B, 8327 differing bytes.
    __forceinline void mustHaveIndex() const
    {
        if (!m_hasIndexing)
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << str_No_index_available << m_uid << str_hkgpConvexHull_buildIndices_need_to_be_c;
            if (hkError::messageError(0x79f9d886, assertBuf, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 358))
                __debugbreak();
        }
    }

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    hkgpAbstractMesh<Edge, Vertex, Triangle> m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4 m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4 m_projectionAxis;
    hkVector4 m_projectionPlane;
    hkVector4 m_origin;
    hkVector4 m_scale;
    hkVector4 m_scaleInv;
    hkTransform m_localTransform;
    hkVector4 m_inertia;
    hkMatrix3 m_inertiaMatrix;
    hkSimdReal m_volume;
    hkSimdReal m_surface;
    int m_dimensions;
    int m_pid;
    hkUint32 m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};
static_assert(offsetof(hkgpConvexHullImpl, m_projectionPlane) == 0x100, "m_projectionPlane");
static_assert(offsetof(hkgpConvexHullImpl, m_dimensions) == 0x1e0, "m_dimensions");
static_assert(offsetof(hkgpConvexHullImpl, m_hasIndexing) == 0x1ee, "m_hasIndexing");
static_assert(sizeof(hkgpConvexHullImpl) == 0x1f0, "hkgpConvexHullImpl");
static_assert(sizeof(hkgpConvexHullImpl::Vertex) == 0x40, "Vertex");
static_assert(sizeof(hkgpConvexHullImpl::Triangle) == 0x68, "Triangle");

namespace
{
// src: PDB 1.10.155 (class and members)
struct VertexInfo
{
    VertexInfo()
        : m_numPlanes(0)
        , m_determinant(hkSimdReal::getConstant<HK_QUADREAL_0>())
    {
    }

    // Q14: forced inline; without it the target is 8082 B, 6672 differing bytes.
    __forceinline void calculateDeterminant(const hkgpConvexHull* __restrict hull)
    {
        hkVector4 cross;
        cross.setCross(hull->getPlane(m_planeIndices[0]), hull->getPlane(m_planeIndices[1]));
        m_determinant = cross.dot<3>(hull->getPlane(m_planeIndices[2]));
        m_absDeterminant.setAbs(m_determinant);
    }

    // Q14: forced inline; without it the target is 7058 B, 6664 differing bytes.
    template <int INDEX>
    __forceinline void tryMaximizeDeterminant(const hkgpConvexHull* __restrict hull, const int planeIndex)
    {
        VertexInfo variantInfo = *this;
        variantInfo.m_planeIndices[INDEX] = planeIndex;
        variantInfo.calculateDeterminant(hull);
        if (variantInfo.m_absDeterminant > m_absDeterminant)
        {
            *this = variantInfo;
        }
    }

    int m_numPlanes;
    int m_planeIndices[3];
    hkSimdReal m_determinant;
    hkSimdReal m_absDeterminant;
};

// Q14: forced inline; without it the target is 6059 B, 5705 differing bytes.
// Q14: grows a box given its two corners; the helper and its name are ours. With hkAabb::includePoint the maximum is
// loaded before the minimum is stored.
inline void _includePoint(hkVector4& minimum, hkVector4& maximum, const hkVector4& point)
{
    minimum.setMin(minimum, point);
    maximum.setMax(maximum, point);
}

template <int I, int N>
__forceinline void _calcSideInfo(const hkgpConvexHull* __restrict hull, hkgpConvexHull::Triangle* __restrict triangle,
                                 hkMxVector<N>& sides, hkVector4& edgeMask, VertexInfo* __restrict vertexInfos)
{
    const hkgpConvexHullImpl::Edge halfEdge(static_cast<hkgpConvexHullImpl::Triangle*>(triangle), I);

    hkVector4 span;
    span.setSub(hkgpConvexHull_getSourcePosition(hull, halfEdge.end()), hkgpConvexHull_getSourcePosition(hull, halfEdge.start()));
    sides.template setVector<I>(span);

    const hkgpConvexHull::Triangle* adjacent = halfEdge.link().triangle();
    const int facePlane = hull->getPlaneIndex(triangle);
    const int startIndex = halfEdge.start()->m_index;

    const int adjacentPlane = hull->getPlaneIndex(adjacent);
    if (adjacentPlane != facePlane)
    {
        edgeMask.template setComponent<I>(hkSimdReal::getConstant<HK_QUADREAL_1>());
    }

    VertexInfo& startInfo = vertexInfos[startIndex];
    switch (startInfo.m_numPlanes)
    {
    case 2:
        if (startInfo.m_planeIndices[0] == facePlane || startInfo.m_planeIndices[1] == facePlane)
        {
            break;
        }
        startInfo.m_planeIndices[startInfo.m_numPlanes++] = facePlane;
        startInfo.calculateDeterminant(hull);
        break;

    case 1:
        if (startInfo.m_planeIndices[0] == facePlane)
        {
            break;
        }
        // fall through
    case 0:
        startInfo.m_planeIndices[startInfo.m_numPlanes++] = facePlane;
        break;

    default:
        if (startInfo.m_planeIndices[0] == facePlane || startInfo.m_planeIndices[1] == facePlane
            || startInfo.m_planeIndices[2] == facePlane)
        {
            break;
        }
        hkVAR_UNROLL(3, startInfo.tryMaximizeDeterminant<hkI>(hull, facePlane));
        break;
    }
}
}

// src: PC_PDB_2019 0x141811b90 (hkgpConvexHull::build)
// @f4-second-body 0x141811b90
int hkgpConvexHull_build_hkStridedVertices(hkgpConvexHull* self, const hkStridedVertices& points, const hkgpConvexHull::BuildConfig& config)
{
    const bool isStridingReal = points.m_striding == sizeof(hkVector4);
    const bool isAlignedReal = (hkUlong(points.m_vertices) & 15) == 0;
    if (isStridingReal && isAlignedReal)
    {
        return self->build((const hkVector4*)points.m_vertices, points.m_numVertices, config);
    }
    else
    {
        const hkReal* pointer = points.m_vertices;
        hkArray<hkVector4> set;
        set.setSize(points.m_numVertices);
        for (int i = 0; i < points.m_numVertices; ++i, pointer = hkAddByteOffsetConst(pointer, points.m_striding))
        {
            set[i].load<3, HK_IO_NATIVE_ALIGNED>(pointer);
            set[i].zeroComponent<3>();
        }
        return self->build(set.getSize() ? &set[0] : 0, set.getSize(), config);
    }
}

// src: PC_PDB_2019 0x141811d50 (hkgpConvexHull::buildPlanar)
// @f4-second-body 0x141811d50
int hkgpConvexHull_buildPlanar_hkStridedVertices(hkgpConvexHull* self, const hkStridedVertices& points, const hkVector4& plane, const hkgpConvexHull::BuildConfig& config)
{
    if (points.m_striding == sizeof(hkVector4))
    {
        return self->buildPlanar((const hkVector4*)points.m_vertices, points.m_numVertices, plane, config);
    }
    else
    {
        const hkReal* pointer = points.m_vertices;
        hkArray<hkVector4> set;
        set.setSize(points.m_numVertices);
        for (int i = 0; i < points.m_numVertices; ++i, pointer = hkAddByteOffsetConst(pointer, points.m_striding))
        {
            set[i].load<3, HK_IO_NATIVE_ALIGNED>(pointer);
            set[i].zeroComponent<3>();
        }
        return self->buildPlanar(set.getSize() ? &set[0] : 0, set.getSize(), plane, config);
    }
}

// src: PC_PDB_2019 0x141816980
hkReal hkgpConvexHull::absoluteScale(const hkReal offset, const AbsoluteScaleConfig& config)
{
    m_data->mustHaveIndex();

    const hkVector4 center = m_data->m_hasMassProperties ? getCenterOfMass() : getCentroid();
    const hkSimdReal minDistance = hkSimdReal::fromFloat(config.m_minComDistance);
    hkSimdReal margin;
    margin.setZero();
    hkSimdReal scale;
    scale.setFromFloat(offset);

    hkArray<hkVector4> originalVertices;
    fetchPositions(INTERNAL_VERTICES, originalVertices);
    hkAabb originalAabb;
    hkAabbUtil::calcAabb(originalVertices.begin(), originalVertices.getSize(), originalAabb);

    switch (config.m_method)
    {
    case AbsoluteScaleConfig::SKM_VERTICES:
    {
        if (scale.isLessZero())
        {
            for (Vertex* vertex = hkgpConvexHull_getFirstVertex(this); vertex; vertex = hkgpConvexHull_getNext_Vertex(this, vertex))
            {
                const hkSimdReal distance = hkgpConvexHull_getSourcePosition(this, vertex).distanceTo(center);
                if (distance.isLess(-scale))
                {
                    scale = -distance;
                }
            }
        }

        hkArray<hkVector4> newVertices;
        newVertices.reserveExactly(hkgpConvexHull_getNumVertices(this));
        for (Vertex* vertex = hkgpConvexHull_getFirstVertex(this); vertex; vertex = hkgpConvexHull_getNext_Vertex(this, vertex))
        {
            hkVector4 direction;
            direction.setSub(hkgpConvexHull_getSourcePosition(this, vertex), center);
            const hkSimdReal length = direction.length<3>();
            if (length.isGreater(minDistance))
            {
                hkSimdReal newLength = length + scale;
                if (newLength.isLess(minDistance))
                {
                    newLength = minDistance;
                }
                hkSimdReal ratio;
                ratio.setDiv<HK_ACC_FULL, HK_DIV_IGNORE>(newLength, length);
                direction.mul(ratio);
                direction.add(center);
                newVertices.pushBack(direction);
            }
            else
            {
                newVertices.pushBack(hkgpConvexHull_getSourcePosition(this, vertex));
            }
        }
        if (hkgpConvexHull_getDimensions(this) == 2)
        {
            hkgpConvexHull_buildPlanar_hkStridedVertices(this, newVertices, hkgpConvexHull_getProjectionPlane(this), hkgpConvexHull_getConfiguration(this));
        }
        else
        {
            hkgpConvexHull_build_hkStridedVertices(this, newVertices, hkgpConvexHull_getConfiguration(this));
        }
    }
    break;

    case AbsoluteScaleConfig::SKM_CLAMPED_PLANES:
    {
        margin = minDistance;

        hkSimdReal preservation;
        preservation.setClampedZeroOne(hkSimdReal::fromFloat(config.m_featurePreservationFactor));

        hkSimdReal planeDepth = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
        if (scale.isLessZero())
        {
            for (int i = 0, n = getNumPlanes(); i < n; ++i)
            {
                const hkSimdReal depth = -getMinimumDistanceFromPlane(getPlane(i));
                planeDepth.setMin(planeDepth, depth);
            }
            planeDepth.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_4>());
        }

        const hkBool32 limitByEdges = scale.isLess(-planeDepth);
        const hkBool32 limitByVertices = preservation.isGreaterZero();
        if (limitByEdges || limitByVertices)
        {
            const hkSimdReal minArea = hkSimdReal::fromFloat(hkReal(1e-5f));
            hkVector4 maxVector;
            maxVector.setAll(hkSimdReal::getConstant<HK_QUADREAL_MAX>());
            const int vertexCount = hkgpConvexHull_getNumVertices(this);

            hkLocalArray<VertexInfo> vertexInfos(vertexCount);
            vertexInfos.setSize(vertexCount);

            hkSimdReal edgeLimit;
            edgeLimit.setAbs(scale);
            for (Triangle* triangle = hkgpConvexHull_getFirstTriangle(this); triangle; triangle = getNext(triangle))
            {
                hkMxVector<4> edgeVectors;
                edgeVectors.setZero();
                hkVector4 boundaryMask;
                boundaryMask.setZero();
                hkVAR_UNROLL(3, (_calcSideInfo<hkI, 4>(this, triangle, edgeVectors, boundaryMask, &vertexInfos[0])));

                if (limitByEdges)
                {
                    const int boundaryCount = int(boundaryMask.horizontalAdd<3>().getReal());
                    if (boundaryCount)
                    {
                        hkMxReal<4> lengths;
                        edgeVectors.length<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>(lengths);
                        hkVector4 sideLengths = hkVector4::getZero();
                        hkVAR_UNROLL(3, sideLengths.setComponent<hkI>(lengths.getReal<hkI>()));

                        hkSimdReal semiperimeter;
                        semiperimeter.setMul(sideLengths.horizontalAdd<3>(), hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
                        hkSimdReal triangleArea;
                        {
                            hkVector4 remainder;
                            remainder.setAll(semiperimeter);
                            remainder.sub(sideLengths);
                            triangleArea = remainder.horizontalMul<4>();
                            triangleArea = triangleArea.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
                        }
                        if (triangleArea.isLess(minArea))
                        {
                            continue;
                        }

                        const hkVector4Comparison isBoundary = boundaryMask.greaterZero();
                        switch (boundaryCount)
                        {
                        case 3:
                        {
                            hkSimdReal discRadius;
                            discRadius.setDiv(triangleArea, semiperimeter);
                            edgeLimit.setMin(edgeLimit, discRadius);
                            break;
                        }
                        case 2:
                        {
                            sideLengths.zeroIfFalse(isBoundary);
                            hkSimdReal altitude;
                            altitude.setDiv(triangleArea, sideLengths.horizontalMax<3>());
                            edgeLimit.setMin(edgeLimit, altitude);
                            break;
                        }
                        case 1:
                        {
                            sideLengths.setSelect(isBoundary, sideLengths, maxVector);
                            const hkSimdReal shortest = sideLengths.horizontalMin<3>();
                            edgeLimit.setMin(edgeLimit, shortest);
                            break;
                        }
                        }
                    }
                }
            }

            if (limitByEdges)
            {
                const hkVector4Comparison isDeeper = planeDepth.greater(edgeLimit);
                scale.setSelect(isDeeper, -planeDepth, -edgeLimit);
            }

            if (limitByVertices)
            {
                hkSimdReal vertexLimit = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
                for (Vertex* vertex = hkgpConvexHull_getFirstVertex(this); vertex; vertex = hkgpConvexHull_getNext_Vertex(this, vertex))
                {
                    const int index = getIndex(vertex);
                    const VertexInfo vertexInfo = vertexInfos[index];
                    if (vertexInfo.m_numPlanes < 3)
                    {
                        continue;
                    }

                    hkMxVector<3> planes;
                    hkVAR_UNROLL(3, planes.setVector<hkI>(getPlane(vertexInfo.m_planeIndices[hkI])));
                    if (vertexInfo.m_absDeterminant.isGreater(hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
                    {
                        hkVector4 position;
                        position.setXYZ_W(hkgpConvexHull_getSourcePosition(this, vertex), hkSimdReal::getConstant<HK_QUADREAL_1>());

                        hkMxVector<3> crosses;
                        {
                            hkMxVector<3> next;
                            next.setVectorPermutation<hkMxVectorPermutation::SHIFT_LEFT_CYCLIC>(planes);
                            hkMxVector<3> previous;
                            previous.setVectorPermutation<hkMxVectorPermutation::SHIFT_RIGHT_CYCLIC>(planes);
                            crosses.setCross(next, previous);
                        }

                        hkVector4 direction;
                        {
                            hkMxVector<3> weighted;
                            {
                                hkVector4 offsets;
                                offsets.setZero();
                                hkVAR_UNROLL(3, offsets.setComponent<hkI>(planes.getVector<hkI>().getW()));
                                weighted.setAsBroadcast(offsets);
                                weighted.mul(crosses);
                            }
                            hkVector4 crossSum;
                            crosses.reduceAdd(crossSum);
                            hkVector4 weightedSum;
                            weighted.reduceAdd(weightedSum);
                            hkVector4 scaledPosition;
                            scaledPosition.setMul(position, vertexInfo.m_determinant);
                            weightedSum.add(scaledPosition);
                            direction.setSub(crossSum, weightedSum);
                        }

                        {
                            hkSimdReal factor = direction.lengthSquared<3>();
                            factor.setMul(factor.sqrtInverse(), hkSimdReal::fromFloat(offset));
                            direction.mul(factor);
                            direction.add(position);
                            direction.setW(hkSimdReal::getConstant<HK_QUADREAL_1>());
                        }
                        hkSimdReal distance;
                        distance = direction.dot<4>(planes.getVector<0>());
                        distance.setAbs(distance);
                        vertexLimit.setMin(vertexLimit, distance);
                    }
                }

                hkSimdReal magnitude;
                magnitude.setAbs(scale);
                vertexLimit.setInterpolate(magnitude, vertexLimit, preservation);
                const hkVector4Comparison isSmaller = vertexLimit.less(magnitude);
                vertexLimit.setFlipSign(vertexLimit, scale);
                scale.setSelect(isSmaller, vertexLimit, scale);
            }

            if (scale.isEqualZero())
            {
                return 0.0f;
            }
        }
    }
    // fall through
    case AbsoluteScaleConfig::SKM_PLANES:
    {
        if (scale.isLessZero())
        {
            for (int i = 0; i < getNumPlanes(); ++i)
            {
                const hkVector4 facet = getPlane(i);
                const hkSimdReal distance = margin + facet.dot4xyz1(center);
                scale.setMax(distance, scale);
            }
            if (scale.isGreaterEqualZero())
            {
                return 0.0f;
            }
        }

        hkLocalArray<hkVector4> newPlanes(getNumPlanes());
        for (int i = 0, n = getNumPlanes(); i < n; ++i)
        {
            hkVector4 facet = getPlane(i);
            const hkSimdReal distance = minDistance + facet.dot4xyz1(center);
            hkSimdReal planeOffset;
            planeOffset.setMax(scale, distance);
            facet.setW(facet.getW() - planeOffset);
            newPlanes.pushBack(facet);
        }

        if (hkgpConvexHull_getDimensions(this) == 2)
        {
            buildFromPlanes(&newPlanes[0], newPlanes.getSize(), hkgpConvexHull_getProjectionPlane(this), hkgpConvexHull_getConfiguration(this));
        }
        else
        {
            const int shiftedCount = newPlanes.getSize();
            if (shiftedCount > 16 && scale.isLessZero())
            {
                hkAabb noBounds;
                noBounds.setEmpty();
                hkArray<hkAabb>::Temp faceBounds(shiftedCount, noBounds);
                for (Triangle* triangle = hkgpConvexHull_getFirstTriangle(this); triangle; triangle = getNext(triangle))
                {
                    const int facePlane = getPlaneIndex(triangle);
                    // Q14: the three named points and the box reference below fix operand orders (compiler symbol numbering).
                    const hkVector4& point0 = hkgpConvexHull_getSourcePosition(this, getVertex(triangle, 0));
                    _includePoint(faceBounds[facePlane].m_min, faceBounds[facePlane].m_max, point0);
                    const hkVector4& point1 = hkgpConvexHull_getSourcePosition(this, getVertex(triangle, 1));
                    _includePoint(faceBounds[facePlane].m_min, faceBounds[facePlane].m_max, point1);
                    const hkVector4& point2 = hkgpConvexHull_getSourcePosition(this, getVertex(triangle, 2));
                    _includePoint(faceBounds[facePlane].m_min, faceBounds[facePlane].m_max, point2);
                }

                hkArray<hkSphere>::Temp discs(shiftedCount);
                for (int i = 0; i < shiftedCount; ++i)
                {
                    hkVector4 faceCenter;
                    const hkAabb& bounds = faceBounds[i];
                    bounds.getCenter(faceCenter);
                    const hkSimdReal distance = newPlanes[i].dot4xyz1(faceCenter);
                    faceCenter.setAddMul(faceCenter, newPlanes[i], -distance);
                    discs[i].setPosition(faceCenter);
                    hkVector4 halfSize;
                    bounds.getHalfExtents(halfSize);
                    const hkSimdReal discRadius = halfSize.length<3>();
                    discs[i].setRadius(discRadius + hkSimdReal::getConstant<HK_QUADREAL_EPS>());
                }
                buildFromDiscs(&newPlanes[0], &discs[0], shiftedCount, hkgpConvexHull_getConfiguration(this));
            }
            else
            {
                buildFromPlanes(&newPlanes[0], shiftedCount, hkgpConvexHull_getConfiguration(this));
            }
        }
    }
    break;
    }

    bool isOutside = false;
    if (scale.isLessZero())
    {
        hkArray<hkVector4> newVertices;
        fetchPositions(INTERNAL_VERTICES, newVertices);
        for (int i = 0; i < newVertices.getSize(); ++i)
        {
            if (!originalAabb.containsPoint(newVertices[i]))
            {
                isOutside = true;
                break;
            }
        }
        if (isOutside)
        {
            hkgpConvexHull_build_hkStridedVertices(this, originalVertices, hkgpConvexHull_getConfiguration(this));
        }
        if (hkgpConvexHull_getNumVertices(this) == 0)
        {
            hkgpConvexHull_build_hkStridedVertices(this, originalVertices, hkgpConvexHull_getConfiguration(this));
        }
    }

    if (!isOutside && scale.isLessZero() && hkgpConvexHull_getNumVertices(this) > originalVertices.getSize())
    {
        hkArray<hkVector4> newVertices;
        fetchPositions(INTERNAL_VERTICES, newVertices);
        const hkIntVector increment = hkIntVector::getConstant<HK_QUADINT_1>();
        hkArray<int>::Temp validVertexIndices;
        for (int i = 0; i < originalVertices.getSize(); ++i)
        {
            hkSimdReal bestDistance = hkSimdReal::getConstant<HK_QUADREAL_MAX>();
            hkIntVector bestIndex;
            bestIndex.splatImmediate32<-1>();
            hkIntVector candidate;
            candidate.setZero();
            int vertexIndex = -1;
            for (int j = 0; j < newVertices.getSize(); ++j)
            {
                hkVector4 difference;
                difference.setSub(originalVertices[i], newVertices[j]);
                const hkSimdReal distance = difference.lengthSquared<3>();
                const hkVector4Comparison isCloser = distance.less(bestDistance);
                bestDistance.setSelect(isCloser, distance, bestDistance);
                bestIndex.setSelect(isCloser, candidate, bestIndex);
                candidate.setAddS32(candidate, increment);
            }
            bestIndex.store<1, HK_IO_NATIVE_ALIGNED>((hkUint32*)&vertexIndex);
            if (validVertexIndices.indexOf(vertexIndex) == -1)
            {
                validVertexIndices.pushBack(vertexIndex);
            }
        }
        {
            hkArray<hkVector4>::Temp validVertices(validVertexIndices.getSize());
            for (int i = 0; i < validVertexIndices.getSize(); ++i)
            {
                validVertices[i] = newVertices[validVertexIndices[i]];
            }
            hkgpConvexHull_build_hkStridedVertices(this, validVertices, hkgpConvexHull_getConfiguration(this));
        }
    }

    buildMassProperties();
    buildIndices(0.99999f, false);
    return scale.getReal();
}

// src: PC_PDB_2019 0x141818f50 (hkgpConvexHull::getConfiguration)
// @f4-second-body 0x141818f50
hkgpConvexHull::BuildConfig& hkgpConvexHull_getConfiguration(hkgpConvexHull* self)
{
    return self->m_data->m_config;
}

// src: PC_PDB_2019 0x141818f60 (hkgpConvexHull::getDimensions)
// @f4-second-body 0x141818f60
int hkgpConvexHull_getDimensions(const hkgpConvexHull* self)
{
    return self->m_data->m_dimensions;
}

// src: PC_PDB_2019 0x141819290 (hkgpConvexHull::getProjectionPlane)
// @f4-second-body 0x141819290
const hkVector4& hkgpConvexHull_getProjectionPlane(const hkgpConvexHull* self)
{
    return self->m_data->m_projectionPlane;
}

// src: PC_PDB_2019 0x141819440 (hkgpConvexHull::getNumVertices)
// @f4-second-body 0x141819440
int hkgpConvexHull_getNumVertices(const hkgpConvexHull* self)
{
    return self->m_data->m_mesh.m_vertices.getSize();
}

// src: PC_PDB_2019 0x141819450 (hkgpConvexHull::getFirstVertex)
// @f4-second-body 0x141819450
hkgpConvexHull::Vertex* hkgpConvexHull_getFirstVertex(const hkgpConvexHull* self)
{
    return self->m_data->m_mesh.m_vertices.getFirst();
}

// src: PC_PDB_2019 0x141819520 (hkgpConvexHull::getNext)
// @f4-second-body 0x141819520
hkgpConvexHull::Vertex* hkgpConvexHull_getNext_Vertex(const hkgpConvexHull* self, const hkgpConvexHull::Vertex* vertex)
{
    return static_cast<const hkgpConvexHullImpl::Vertex*>(vertex)->next();
}

// src: PC_PDB_2019 0x141819590 (hkgpConvexHull::getSourcePosition)
// @f4-second-body 0x141819590
const hkVector4& hkgpConvexHull_getSourcePosition(const hkgpConvexHull* self, const hkgpConvexHull::Vertex* vertex)
{
    return static_cast<const hkgpConvexHullImpl::Vertex*>(vertex)->m_source;
}

// src: PC_PDB_2019 0x1418195b0 (hkgpConvexHull::getFirstTriangle)
// @f4-second-body 0x1418195b0
hkgpConvexHull::Triangle* hkgpConvexHull_getFirstTriangle(const hkgpConvexHull* self)
{
    return self->m_data->m_mesh.m_triangles.getFirst();
}
}   // namespace ns_hkgpConvexHull_absoluteScale
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
#pragma pop_macro("g_intVectorConstants")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkVAR_UNROLL")

// @f4 0x141822730  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:2297
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpConvexHullImpl_splitByPlane_hkgpConvexHullImpl_PositionAsSource {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

extern const char str_Current_dimension_not_implemented_for_th[];
extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];

class hkgpConvexHullImpl;
class hkgpConvexHull : public hkReferencedObject {
public:
    enum Side { ON_PLANE, POSITIVE, NEGATIVE, CROSSING, INVALID };
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs;
        hkBool m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    };
    struct IUserObject;
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
    hkgpConvexHull();
    virtual ~hkgpConvexHull();
};

class hkgpConvexHullImpl {
public:
    struct PositionAsSource {};
    struct Vertex {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct Triangle {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUint64 m_links[3];
    };
    template<class T> struct List {
        void* m_allocator;
        T* m_used;
        int m_numUsed;
        unsigned m_uid;
    };
    struct Mesh : hkReferencedObject {
        List<Vertex> m_vertices;
        List<Triangle> m_triangles;
    };

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    Mesh m_mesh;
    char padBeforeProjectionPlane[168];
    hkVector4f m_projectionPlane;
    char padBeforeDimensions[208];
    int m_dimensions;

    int build(const hkVector4f* points, int numPoints, bool forcePlanar, const hkgpConvexHullImpl* domain);
    template<class Source>
    hkgpConvexHull::Side splitByPlane(const hkVector4f& plane, hkgpConvexHull** pos,
                                     hkgpConvexHull** neg, float thickness) const;
};

// src: PC_PDB_2019 0x141822730
template<>
hkgpConvexHull::Side hkgpConvexHullImpl::splitByPlane<hkgpConvexHullImpl::PositionAsSource>(
    const hkVector4f& plane, hkgpConvexHull** pos, hkgpConvexHull** neg, float thickness) const
{
    if (pos) *pos = 0;
    if (neg) *neg = 0;

    switch (m_dimensions) {
    case 2: {
        int numNeg = 0, numPos = 0;
        for (Vertex* v = m_mesh.m_vertices.m_used; v; v = v->m_next) {
            const hkSimdFloat32 distance = plane.dot4xyz1(v->m_source);
            distance.store<1>(&v->m_scratch);
            hkSimdFloat32 magnitude;
            magnitude.setAbs(distance);
            if (magnitude.isLessEqual(hkSimdFloat32::fromFloat(thickness)))
                v->m_scratch = 0;
            else if (v->m_scratch < 0)
                ++numNeg;
            else
                ++numPos;
        }
        if (!numNeg) {
            if (!numPos) return hkgpConvexHull::ON_PLANE;
            return hkgpConvexHull::POSITIVE;
        }
        if (!numPos)
            return hkgpConvexHull::NEGATIVE;

        hkArray<hkVector4f> sides[2];
        // Start with the closing edge of the polygon.
        Vertex* prev = m_mesh.m_vertices.m_used;
        if (prev) {
            while (prev->m_next)
                prev = prev->m_next;
            for (Vertex* v = m_mesh.m_vertices.m_used; v; prev = v, v = v->m_next) {
                const hkVector4f point = v->m_source;
                if (prev->m_scratch * v->m_scratch < 0) {
                    hkSimdFloat32 alpha;
                    alpha.setFromFloat(prev->m_scratch / (prev->m_scratch - v->m_scratch));
                    hkVector4f split;
                    split.setInterpolate(prev->m_source, point, alpha);
                    sides[0].pushBack(split);
                    sides[1].pushBack(split);
                }
                if (v->m_scratch <= 0) sides[0].pushBack(point);
                if (v->m_scratch >= 0) sides[1].pushBack(point);
            }
        }
        if (neg) {
            *neg = new hkgpConvexHull;
            (*neg)->m_data->m_config = m_config;
            (*neg)->m_data->m_projectionPlane = m_projectionPlane;
            if ((*neg)->m_data->build(sides[0].begin(), sides[0].getSize(), true, this) != m_dimensions) {
                delete *neg;
                *neg = 0;
            }
        }
        if (pos) {
            *pos = new hkgpConvexHull;
            (*pos)->m_data->m_config = m_config;
            (*pos)->m_data->m_projectionPlane = m_projectionPlane;
            if ((*pos)->m_data->build(sides[1].begin(), sides[1].getSize(), true, this) != m_dimensions) {
                delete *pos;
                *pos = 0;
            }
        }
        return hkgpConvexHull::CROSSING;
    }
    case 3: {
        hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(thickness);
        hkSimdFloat32 low;
        low.setZero();
        hkSimdFloat32 high = hkSimdFloat32::convert(_mm_setzero_ps());
        int numNeg = 0, numPos = 0;
        for (Vertex* v = m_mesh.m_vertices.m_used; v; v = v->m_next) {
            const hkSimdFloat32 distance = plane.dot4xyz1(v->m_source);
            if (!v->m_prev) {
                low = distance;
                high = distance;
            } else {
                low.setMin(distance, low);
                high.setMax(distance, high);
            }
            hkSimdFloat32 magnitude;
            magnitude.setAbs(distance);
            if (magnitude.isLess(tolerance)) {
                v->m_scratch = 0;
            } else {
                v->m_scratch = distance.getReal();
                if (distance.isGreaterZero())
                    ++numPos;
                else
                    ++numNeg;
            }
        }
        if (numPos && numNeg) {
            hkArray<hkVector4f> posv, negv;
            hkSimdFloat32 loAbs, hiAbs, nearest;
            loAbs.setAbs(low);
            hiAbs.setAbs(high);
            nearest.setMin(loAbs, hiAbs);
            if (nearest.isLessEqual(tolerance) | (high - low).isLessEqual(tolerance)) {
                const hkSimdFloat32 mid = (low + high) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
                return mid.isLessZero() ? hkgpConvexHull::NEGATIVE : hkgpConvexHull::POSITIVE;
            }
            posv.reserve(numPos + m_mesh.m_vertices.m_numUsed / 4);
            negv.reserve(numNeg + m_mesh.m_vertices.m_numUsed / 4);
            for (Vertex* v = m_mesh.m_vertices.m_used; v; v = v->m_next) {
                if (v->m_scratch == 0) {
                    posv.pushBack(v->m_source);
                    negv.pushBack(v->m_source);
                } else if (v->m_scratch > 0) {
                    posv.pushBack(v->m_source);
                } else {
                    negv.pushBack(v->m_source);
                }
            }
            // Traverse each crossing edge from its positive endpoint.
            for (Triangle* t = m_mesh.m_triangles.m_used; t; t = t->m_next) {
                for (int i = 0; i < 3; ++i) {
                    Vertex* a = t->m_vertices[i];
                    if (a->m_scratch > 0) {
                        // Two bits per corner select the next vertex in cyclic order.
                        Vertex* b = t->m_vertices[(9LL >> (i << 1)) & 3];
                        if (b->m_scratch * a->m_scratch < 0) {
                            const hkVector4f start = a->m_source;
                            const hkVector4f end = b->m_source;
                            hkSimdFloat32 alpha;
                            alpha.setFromFloat(a->m_scratch / (a->m_scratch - b->m_scratch));
                            hkVector4f split;
                            split.setInterpolate(start, end, alpha);
                            posv.pushBack(split);
                            negv.pushBack(split);
                        }
                    }
                }
            }
            if (pos) {
                *pos = new hkgpConvexHull;
                (*pos)->m_data->m_config = m_config;
            }
            if (neg) {
                *neg = new hkgpConvexHull;
                (*neg)->m_data->m_config = m_config;
            }
            const bool posOK = pos &&
                (*pos)->m_data->build(posv.begin(), posv.getSize(), false, this) == m_dimensions;
            const bool negOK = neg &&
                (*neg)->m_data->build(negv.begin(), negv.getSize(), false, this) == m_dimensions;
            if (!posOK && pos) {
                delete *pos;
                *pos = 0;
            }
            if (!negOK && neg) {
                delete *neg;
                *neg = 0;
            }
            return hkgpConvexHull::CROSSING;
        }
        if (numNeg > numPos)
            return hkgpConvexHull::NEGATIVE;
        if (numPos) return hkgpConvexHull::POSITIVE;
        return hkgpConvexHull::ON_PLANE;
    }
    default: {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << str_Current_dimension_not_implemented_for_th;
        if (hkError::messageError(0x3a86e3ef, assertBuf, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 2426))
            __debugbreak();
        return hkgpConvexHull::INVALID;
    }
    }
}
}   // namespace ns_hkgpConvexHullImpl_splitByPlane_hkgpConvexHullImpl_PositionAsSource
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141828550  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:1572
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_decimateVertices {
// F4Decomp nm_cc60df91a5b24dd39f02, rechecked on 2026-12-12.2.
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const char str_The_number_of_vertices_requested[], str_is_less_than_4[], str_is_less_than_3[];
extern const char str_Y_NightlyJobs_06_23_Mon_05_Source_Common[]; // source file name used by the warnings
int __cdecl hkError_messageWarning(int id, const char *description, const char *file, int line);

namespace hkAlgorithm
{
template <typename T> class less
{
  public:
    __forceinline hkBool32 operator()(const T &a, const T &b) const { return a < b; }
};
template <typename T, typename L> void quickSortRecursive(T *pArr, int d, int h, L cmpLess);
template <typename T, typename L> inline void quickSort(T *pArr, int numElements, L cmpLess)
{
    if (numElements > 1)
    {
        quickSortRecursive(pArr, 0, numElements - 1, cmpLess);
    }
}
template <typename T> inline void quickSort(T *pArr, int numElements) { quickSort(pArr, numElements, less<T>()); }
} // namespace hkAlgorithm

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a, m_b, m_c, m_material;
    };
    __forceinline hkGeometry() {}
    virtual ~hkGeometry();
    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

struct hkStridedVertices
{
    __forceinline hkStridedVertices(const hkArray<hkVector4f, hkContainerHeapAllocator> &v)
    {
        m_vertices = reinterpret_cast<const float *>(v.begin());
        m_numVertices = v.getSize();
        m_striding = sizeof(hkVector4f);
    }
    const float *m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHull
{
  public:
    enum Inputs
    {
        INTERNAL_VERTICES = 0
    };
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
    int getDimensions() const;
    int getNumVertices() const;
    BuildConfig &getConfiguration();
    const hkVector4f &getProjectionPlane() const;
    void generateGeometry(Inputs inputs, hkGeometry &geometry, int materialBase, bool b) const;
    int build(const hkStridedVertices &vertices, const BuildConfig &config);
    int buildPlanar(const hkStridedVertices &vertices, const hkVector4f &plane, const BuildConfig &config);
};

extern const __m128 xmm_0000000040490fdb000000007f7fffee;
extern const float real_33d6bf95, real_b8d1b717, real_3727c5ac, real_7f7fffee, real_3f800000;
struct hkgpCgo
{
    struct Tracker;
    struct IProgress;
    struct ClusterData;
    struct Config
    {
        __forceinline Config()
        {
            m_semantic = 0;
            m_combinator = 0;
            _mm_store_ps(&m_maxAngle, xmm_0000000040490fdb000000007f7fffee);
            m_updateThreshold = 0;
            m_degenerateTolerance = real_33d6bf95;
            m_inverseOrientation = false;
            m_proportionalShrinking = false;
            m_multiPass = false;
            m_multiThreaded = true;
            m_protectNakedBoundaries = false;
            m_protectMaterialBoundaries = false;
            m_decimateComponents = false;
            m_tracker = nullptr;
            m_minDistance = real_b8d1b717;
            m_minConvergence = real_3727c5ac;
            m_maxDistance = real_7f7fffee;
            m_project = true;
            m_buildClusters = true;
            m_useAccumulatedError = false;
            m_useLegacySolver = false;
        }
        int m_semantic;
        int m_combinator;
        float m_maxDistance;
        float m_maxShrink;
        __declspec(align(16)) float m_maxAngle;
        float m_minEdgeRatio, m_maxAngleDrift, m_weldDistance;
        float m_updateThreshold;
        float m_degenerateTolerance;
        int m_maxVertices;
        hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass, m_multiThreaded;
        hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries, m_decimateComponents;
        Tracker *m_tracker;
        int m_solverAccuracy;
        float m_minDistance;
        float m_minConvergence;
        hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
    };
    static_assert(sizeof(Config) == 80, "optimizer config");
    static void optimize(const Config &config, hkGeometry &geometry, IProgress *progress,
                         hkArray<ClusterData, hkContainerHeapAllocator> *clusters);
};

class hkgpConvexHullImpl
{
  public:
    struct PositionAsTransform
    {
    };
    struct WorldPosition;

    struct Vertex;
    struct VertexBlock;

    struct Vertex
    {
        Vertex *m_next;
        Vertex *m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
    static_assert(sizeof(Vertex) == 64, "hull vertex");
    struct PooledVertex : Vertex
    {
        VertexBlock *m_block;
    };

    struct VertexBlock
    {
        char m_items[0xa08];
        VertexBlock *m_prev;
        VertexBlock *m_next;
        int m_used;
    };

    struct Plane
    {
        int m_c[3];
        __int64 m_d;
        int m_index;
    };
    struct Triangle
    {
        Triangle *m_next;
        Triangle *m_prev;
        Vertex *m_vertices[3];
        hkUlong m_links[3];
        Plane m_plane;
        int m_pid;
        int m_index;
    };
    static_assert(sizeof(Triangle) == 104, "hull face");

    struct Edge
    {
        __forceinline Edge() {}
        __forceinline Edge(Triangle *t, int i) : m_triangle(t), m_index(i) {}
        __forceinline Vertex *start() const { return m_triangle->m_vertices[m_index]; }
        __forceinline Vertex *end() const { return m_triangle->m_vertices[(9 >> (unsigned(m_index) * 2)) & 3]; }
        __forceinline Vertex *apex() const { return m_triangle->m_vertices[(0x12 >> (unsigned(m_index) * 2)) & 3]; }
        __forceinline Edge next() const { return Edge(m_triangle, (9 >> (unsigned(m_index) * 2)) & 3); }
        __forceinline Edge prev() const { return Edge(m_triangle, (0x12 >> (unsigned(m_index) * 2)) & 3); }
        __forceinline Edge link() const
        {
            const hkUlong l = m_triangle->m_links[m_index];
            Edge r;
            r.m_index = int(l) & 3;
            r.m_triangle = reinterpret_cast<Triangle *>(l & ~hkUlong(3));
            return r;
        }
        __forceinline bool isValid() const { return m_triangle != nullptr; }
        __forceinline bool operator!=(const Edge &o) const
        {
            return (hkUlong(m_triangle) + unsigned(m_index)) != (hkUlong(o.m_triangle) + unsigned(o.m_index));
        }
        Triangle *m_triangle;
        int m_index;
    };

    struct SortedEdge
    {
        __forceinline bool operator<(const SortedEdge &o) const { return m_volume < o.m_volume; }
        Edge m_edge;
        float m_volume;
    };

    struct VertexIterator
    {
        __forceinline VertexIterator(Vertex *v) : m_item(v) {}
        __forceinline operator const void *() const { return m_item ? this : nullptr; }
        __forceinline void next()
        {
            if (m_item)
                m_item = m_item->m_next;
        }
        Vertex *m_item;
    };

    struct VertexPool
    {
        void hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl(Vertex *v);
        __forceinline void release(Vertex *v)
        {
            Vertex *next = v->m_next;
            Vertex *prev = v->m_prev;
            if (next)
                next->m_prev = prev;
            if (prev)
                prev->m_next = next;
            else
                m_used = next;
            --m_size;
            VertexBlock *block = static_cast<PooledVertex *>(v)->m_block;
            if (--block->m_used == 0)
            {
                if (block->m_prev)
                    block->m_prev->m_next = block->m_next;
                else
                    m_blocks = block->m_next;
                if (block->m_next)
                    block->m_next->m_prev = block->m_prev;
                hkContainerHeapAllocator().get(this).blockFree(block, sizeof(VertexBlock));
            }
        }
        VertexBlock *m_blocks;
        Vertex *m_used;
        int m_size;
    };

    struct TrianglePool
    {
        void *m_blocks;
        Triangle *m_used;
        int m_size;
    };

    struct Mesh
    {
        void *m_a;
        void *m_b;
        VertexPool m_vertices;
        TrianglePool m_triangles;
    };

    bool decimateVertices(int numVerticesToKeep, bool containment, bool useCgo);
    int build(const hkVector4f *points, int numPoints, bool forcePlanar, const hkgpConvexHullImpl *domain);
    hkBool ensureContainment(const hkArray<hkVector4f, hkContainerHeapAllocator> &sources);
    template <typename T> void buildIndices();
    template <typename T> hkResult buildMassProperties();
    void refitDomainFromSources();

    __forceinline void getVertexPositions(hkArray<hkVector4f, hkContainerHeapAllocator> &out) const
    {
        hkVector4f *p = out.expandBy(m_mesh.m_vertices.m_size);
        for (const Vertex *v = m_mesh.m_vertices.m_used; v; v = v->m_next)
        {
            *p++ = v->m_source;
        }
    }

    __forceinline float computeVolume(const Edge &e) const;
    __forceinline void decimate3D(int &numVerticesToKeep, bool containment, bool &result,
                                  const hkArray<hkVector4f, hkContainerHeapAllocator> &sources);
    __forceinline void decimate2D(int &numVerticesToKeep, bool containment, bool &result,
                                  const hkArray<hkVector4f, hkContainerHeapAllocator> &sources);

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull *m_hull;
    Mesh m_mesh;
    __declspec(align(16)) char m_pad0[0x110 - 0x60];
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    char m_pad1[0x1e0 - 0x140];
    int m_dimensions;
    int m_pid;
    unsigned int m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};

struct hkgpConvexHullImpl::WorldPosition
{
    __forceinline WorldPosition(const hkVector4f &s, const hkVector4f &o) : m_scale(s), m_origin(o) {}
    static __forceinline void getInts(const Vertex *v, hkIntVector &q) { q.set(v->m_x[0], v->m_x[1], v->m_x[2], 0); }
    static __forceinline void getInts(const int *x, hkIntVector &q) { q.set(x[0], x[1], x[2], 0); }
    static __forceinline hkIntVector ints(const Vertex *v)
    {
        hkIntVector iv;
        iv.set(v->m_x[0], v->m_x[1], v->m_x[2], 0);
        return iv;
    }
    __forceinline void convert(hkIntVector iv, hkVector4f &out) const
    {
        hkVector4f f;
        iv.convertS32ToF32(f);
        f.zeroComponent<3>();
        out.setAddMul(m_origin, f, m_scale);
    }
    __forceinline void get(const Vertex *v, hkVector4f &out) const
    {
        const hkIntVector iv = ints(v);
        convert(iv, out);
    }
    __forceinline hkVector4f at(const hkIntVector &iv) const
    {
        hkVector4f r;
        convert(iv, r);
        return r;
    }
    const hkVector4f &m_scale;
    const hkVector4f &m_origin;
};

__forceinline float hkgpConvexHullImpl::computeVolume(const Edge &e) const
{
    const Vertex *v0 = e.end();
    const Vertex *v1 = e.start();
    const WorldPosition transform(m_scaleInv, m_origin);
    hkVector4f o0;
    transform.get(v0, o0);
    hkIntVector q1;
    transform.getInts(v1, q1);
    hkIntVector q2;
    transform.getInts(e.apex()->m_x, q2);
    hkIntVector q3;
    transform.getInts(e.link().apex(), q3);
    hkVector4f d1;
    d1.setSub(transform.at(q1), o0);
    hkVector4f d2;
    d2.setSub(transform.at(q2), o0);
    hkVector4f d3;
    d3.setSub(transform.at(q3), o0);
    hkMatrix3f m;
    m.setCols(d1, d2, d3);
    const hkSimdFloat32 det = m.getDeterminant();
    return det.getReal();
}

__forceinline void hkgpConvexHullImpl::decimate3D(int &numVerticesToKeep, bool containment, bool &result,
                                                  const hkArray<hkVector4f, hkContainerHeapAllocator> &sources)
{
    if (numVerticesToKeep < 4)
    {
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << str_The_number_of_vertices_requested << numVerticesToKeep << str_is_less_than_4;
            hkError_messageWarning(0xc25bdde6, assertBuf, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x659);
        }
        numVerticesToKeep = 4;
    }
    if (m_mesh.m_vertices.m_size > numVerticesToKeep)
    {
        const bool hasIndexing = m_hasIndexing;
        hkArray<hkVector4f, hkContainerHeapAllocator> backupVertices;
        const bool hasMassProperties = m_hasMassProperties;
        const hkResult r0 = backupVertices.reserve(m_mesh.m_vertices.m_size);
        hkArray<SortedEdge, hkContainerHeapAllocator> edges;
        const hkResult r1 = edges.reserveExactly(m_mesh.m_vertices.m_size);
        while (m_mesh.m_vertices.m_size > numVerticesToKeep)
        {
            backupVertices.clear();
            getVertexPositions(backupVertices);
            edges.clear();
            for (Vertex *v = m_mesh.m_vertices.m_used; v; v = v->m_next)
            {
                v->m_scratch = 0.0f;
            }
            for (Triangle *t = m_mesh.m_triangles.m_used; t; t = t->m_next)
            {
                for (int i = 0; i < 3; ++i)
                {
                    Edge e(t, i);
                    if (e.start()->m_scratch == 0.0f)
                    {
                        float volume = 0.0f;
                        Edge it;
                        it = Edge(e.m_triangle, e.m_index);
                        do
                        {
                            volume += computeVolume(it);
                            it = it.prev().link();
                        } while (it.isValid() && it != e);
                        if (!it.isValid())
                        {
                            it = e.link().next();
                            while (it.isValid())
                            {
                                volume += computeVolume(it);
                                it = it.link().next();
                            }
                        }
                        SortedEdge &sorted = edges.expandOne();
                        sorted.m_edge = e;
                        sorted.m_volume = volume;
                        e.start()->m_scratch = 1.0f;
                    }
                }
            }
            for (Vertex *v = m_mesh.m_vertices.m_used; v; v = v->m_next)
            {
                v->m_scratch = 0.0f;
            }
            hkAlgorithm::quickSort(edges.begin(), edges.getSize());
            const int numToRemove = m_mesh.m_vertices.m_size - numVerticesToKeep;
            int numRemoved;
            for (numRemoved = 0; numRemoved < numToRemove; ++numRemoved)
            {
                edges[numRemoved].m_edge.start()->m_scratch += 1.0f;
                const Edge e(edges[numRemoved].m_edge.m_triangle, edges[numRemoved].m_edge.m_index);
                Edge it;
                it = Edge(e.m_triangle, e.m_index);
                bool shared = false;
                do
                {
                    Vertex *v = it.end();
                    v->m_scratch += 1.0f;
                    if (v->m_scratch > 1.0f)
                        shared = true;
                    it = it.prev().link();
                } while (it.isValid() && it != e);
                if (!it.isValid())
                {
                    it = e.link().next();
                    while (it.isValid())
                    {
                        Vertex *v = it.end();
                        v->m_scratch += 1.0f;
                        if (v->m_scratch > 1.0f)
                            shared = true;
                        it = it.link().next();
                    }
                }
                if (shared)
                {
                    break;
                }
            }
            for (int j = 0; j < numRemoved; ++j)
            {
                m_mesh.m_vertices.release((edges.begin()[j]).m_edge.start());
            }
            hkArray<hkVector4f, hkContainerHeapAllocator> vertices;
            getVertexPositions(vertices);
            if (build(vertices.begin(), vertices.getSize(), false, nullptr) == -1)
            {
                build(backupVertices.begin(), backupVertices.getSize(), false, nullptr);
                result = false;
                break;
            }
        }
        if (result && containment)
        {
            buildIndices<PositionAsTransform>();
            ensureContainment(sources);
        }
        if (hasIndexing)
        {
            buildIndices<PositionAsTransform>();
        }
        if (hasMassProperties)
        {
            buildMassProperties<PositionAsTransform>();
        }
    }
}

__forceinline void hkgpConvexHullImpl::decimate2D(int &numVerticesToKeep, bool containment, bool &result,
                                                  const hkArray<hkVector4f, hkContainerHeapAllocator> &sources)
{
    if (numVerticesToKeep < 3)
    {
        {
            char assertBuf[512];
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << str_The_number_of_vertices_requested << numVerticesToKeep << str_is_less_than_3;
            hkError_messageWarning(0xc25bdde7, assertBuf, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 0x6ab);
        }
        numVerticesToKeep = 3;
    }
    if (m_mesh.m_vertices.m_size > numVerticesToKeep)
    {
        const bool hasMassProperties = m_hasMassProperties;
        const bool hasIndexing = m_hasIndexing;
        hkArray<Vertex *, hkContainerHeapAllocator> vertices;
        do
        {
            hkSimdFloat32 minArea = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            int best = -1;
            for (VertexIterator it(m_mesh.m_vertices.m_used); it; it.next())
            {
                vertices.pushBack(it.m_item);
            }
            const int n = vertices.getSize();
            for (int i = 0, j = n - 1, k = n - 2; i < vertices.getSize(); k = j, j = i, ++i)
            {
                const hkVector4f &a = vertices.begin()[k]->m_source;
                hkVector4f e0;
                e0.setSub(vertices[j]->m_source, a);
                hkVector4f e1;
                e1.setSub(vertices[i]->m_source, a);
                hkVector4f normal;
                normal.setCross(e0, e1);
                const hkSimdFloat32 area = normal.length<3>();
                if (area.isLess(minArea))
                {
                    minArea = area;
                    best = j;
                }
            }
            m_mesh.m_vertices.hkgpAbstractMeshDefinitions_List_release_hkgpConvexHullImpl(vertices[best]);
            vertices.clear();
        } while (m_mesh.m_vertices.m_size > numVerticesToKeep);
        refitDomainFromSources();
        if (result && containment)
        {
            ensureContainment(sources);
        }
        if (hasIndexing)
        {
            buildIndices<PositionAsTransform>();
        }
        if (hasMassProperties)
        {
            buildMassProperties<PositionAsTransform>();
        }
    }
}

// src: PC_PDB_2019 0x141828550
bool hkgpConvexHullImpl::decimateVertices(int numVerticesToKeep, bool containment, bool useCgo)
{
    if (useCgo)
    {
        hkgpConvexHull *current = m_hull;
        const bool hasIndexing = m_hasIndexing;
        const bool hasMassProperties = m_hasMassProperties;
        const int dimensions = current->getDimensions();
        if (current->getNumVertices() > numVerticesToKeep)
        {
            if (dimensions >= 2)
            {
                hkGeometry geometry;
                current->generateGeometry(hkgpConvexHull::INTERNAL_VERTICES, geometry, 0, false);
                hkgpCgo::Config cgoConfig;
                cgoConfig.m_maxVertices = numVerticesToKeep;
                if (containment)
                {
                    cgoConfig.m_maxShrink = 0.0f;
                }
                else
                {
                    cgoConfig.m_maxShrink = real_3f800000;
                }
                cgoConfig.m_solverAccuracy = 0x40;
                hkgpCgo::optimize(cgoConfig, geometry, nullptr, nullptr);
                hkgpConvexHull *hull = m_hull;
                const hkgpConvexHull::BuildConfig &original = hull->getConfiguration();
                hkgpConvexHull::BuildConfig hullConfig;
                memcpy(&hullConfig, &original, 4);
                memcpy(&hullConfig.m_minCosAngle, &original.m_minCosAngle, 4);
                hkUint32 flags;
                memcpy(&flags, &original.m_setSourceIndices, 4);
                memcpy(&hullConfig.m_internalInputs, &original.m_internalInputs, 4);
                memcpy(&hullConfig.m_setSourceIndices, &flags, 4);
                hullConfig.m_buildIndices = !!hasIndexing;
                hullConfig.m_buildMassProperties = !!hasMassProperties;
                if (dimensions < 3)
                {
                    const hkVector4f plane = hull->getProjectionPlane();
                    return hull->buildPlanar(geometry.m_vertices, plane, hullConfig) != -1;
                }
                else
                {
                    return hull->build(geometry.m_vertices, hullConfig) != -1;
                }
            }
            return false;
        }
        return true;
    }
    else
    {
        bool result = m_dimensions != -1;
        hkArray<hkVector4f, hkContainerHeapAllocator> sources;
        if (containment)
        {
            getVertexPositions(sources);
        }

        switch (m_dimensions)
        {
        case 3:
            decimate3D(numVerticesToKeep, containment, result, sources);
            break;
        case 2:
            decimate2D(numVerticesToKeep, containment, result, sources);
            break;
        }
        return result;
    }
}
}   // namespace ns_hkgpConvexHullImpl_decimateVertices
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182e2e0  Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals.h:1224
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_simplify {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const char str_No_index_available[], str_hkgpConvexHull_buildIndices_need_to_be_c[], str_Y_NightlyJobs_06_23_Mon_05_Source_Common[];
class hkFourTransposedPointsf;

class hkgpConvexHull {
public:
    struct SimplifyConfig {
        int m_maxVertices;
        hkBool m_ensureContainment;
        float m_minArea, m_minEdgeLength;
        hkBool m_removeUnreferencedVertices, m_forceRebuild;
    };
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs;
        hkBool m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    };
};

class hkgpConvexHullImpl {
public:
    struct PositionAsTransform;
    struct Vertex {
        Vertex *m_next, *m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct Triangle {
        Triangle *m_next, *m_prev;
        Vertex *m_vertices[3];
        unsigned __int64 m_links[3];
    };
    template<class T> struct MeshList {
        void *m_allocator;
        T *m_first;
        int m_count;
    };
    struct Mesh : hkReferencedObject {
        MeshList<Vertex> m_vertices;
        MeshList<Triangle> m_triangles;
    };
    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull *m_hull;
    Mesh m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4f> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume, m_surface;
    int m_dimensions, m_pid;
    unsigned m_uid;
    bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;

    bool decimateVertices(int numVerticesToKeep, bool containment, bool useCgo);
    int build(const hkVector4f *points, int numPoints, bool forcePlanar, const hkgpConvexHullImpl *domain);
    template<class Transform> void buildIndices();
    template<class Transform> hkResult buildMassProperties();
    template<class Count, class Index> int generateIndexedFaces(hkArray<Count>& vpf, hkArray<Index>& vi,
                                                                bool useSourceIndex, bool maximizeArea);
    hkResult simplify(const hkgpConvexHull::SimplifyConfig& config);

    __forceinline void getPositions(hkArray<hkVector4f>& points) const {
        hkVector4f *out = points.expandBy(m_mesh.m_vertices.m_count);
        for (Vertex *v = m_mesh.m_vertices.m_first; v; v = v->m_next)
            *out++ = v->m_source;
    }
};

// src: PC_PDB_2019 0x14182e2e0
hkResult hkgpConvexHullImpl::simplify(const hkgpConvexHull::SimplifyConfig& config) {
    const bool hadMassProperties = m_hasMassProperties;
    const bool hadIndexing = m_hasIndexing;
    bool rebuild = config.m_forceRebuild;
    switch (m_dimensions) {
    case 0:
    case 1:
    case 2:
        break;
    case 3: {
        if (config.m_maxVertices >= 4) {
            int count = m_mesh.m_vertices.m_count;
            decimateVertices(config.m_maxVertices, config.m_ensureContainment, false);
            rebuild = m_mesh.m_vertices.m_count != count;
        }

        if (config.m_minArea > 0) {
            const hkSimdFloat32 area = hkSimdFloat32::fromFloat(config.m_minArea);
            const hkSimdFloat32 threshold = area + area;
            Triangle *face;
            do {
                hkSimdFloat32 smallest = threshold;
                face = 0;
                for (Triangle *t = m_mesh.m_triangles.m_first; t; t = t->m_next) {
                    hkVector4f ab, ac, normal;
                    ab.setSub(t->m_vertices[1]->m_source, t->m_vertices[0]->m_source);
                    ac.setSub(t->m_vertices[2]->m_source, t->m_vertices[0]->m_source);
                    normal.setCross(ab, ac);
                    hkSimdFloat32 magnitude = normal.length<3>();
                    if (magnitude.isLess(smallest)) {
                        smallest = magnitude;
                        face = t;
                    }
                }
                if (face) {
                    Vertex **verts = face->m_vertices;
                    int longest = 0;
                    hkSimdFloat32 length = verts[0]->m_source.distanceToSquared(verts[1]->m_source);
                    for (int i = 1; i < 3; ++i) {
                        hkSimdFloat32 d = verts[i]->m_source.distanceToSquared(verts[(i + 1) % 3]->m_source);
                        if (d.isGreater(length)) {
                            length = d;
                            longest = i;
                        }
                    }
                    if (longest == 0)
                        verts[2]->m_index = -1;
                    else if (longest == 1)
                        verts[0]->m_index = -1;
                    else
                        verts[1]->m_index = -1;
                    hkArray<hkVector4f> points;
                    points.reserve(m_mesh.m_vertices.m_count);
                    for (Vertex *v = m_mesh.m_vertices.m_first; v; v = v->m_next)
                        if (v->m_index != -1)
                            points.pushBack(v->m_source);
                    if (build(points.begin(), points.getSize(), false, 0) == 3)
                        buildIndices<PositionAsTransform>();
                    rebuild = true;
                }
            } while (face && m_dimensions == 3);
        }

        if (config.m_removeUnreferencedVertices && m_dimensions == 3) {
            if (!m_hasIndexing) {
                char buffer[512];
                hkErrStream stream(buffer, sizeof(buffer));
                stream << str_No_index_available << m_uid << str_hkgpConvexHull_buildIndices_need_to_be_c;
                if (hkError::messageError(0x79f9d886, buffer, str_Y_NightlyJobs_06_23_Mon_05_Source_Common, 358))
                    __debugbreak();
            }
            hkArray<int> verticesPerFace, vertexIndices, usedIndices;
            do {
                verticesPerFace.clear();
                vertexIndices.clear();
                usedIndices.clear();
                generateIndexedFaces(verticesPerFace, vertexIndices, false, false);
                for (int i = 0; i < vertexIndices.getSize(); ++i)
                    if (usedIndices.indexOf(vertexIndices[i]) == -1)
                        usedIndices.pushBack(vertexIndices[i]);
                if (usedIndices.getSize() >= m_mesh.m_vertices.m_count)
                    break;
                rebuild = true;
                hkArray<hkVector4f> old_points, new_points;
                getPositions(old_points);
                new_points.setSize(usedIndices.getSize());
                for (int i = 0; i < usedIndices.getSize(); ++i)
                    new_points[i] = old_points[usedIndices[i]];
                if (build(new_points.begin(), new_points.getSize(), false, 0) == 3)
                    buildIndices<PositionAsTransform>();
            } while (m_dimensions == 3);
        }
        if (rebuild && m_dimensions == 3) {
            hkArray<hkVector4f> points;
            getPositions(points);
            build(points.begin(), points.getSize(), false, 0);
            if (hadIndexing)
                buildIndices<PositionAsTransform>();
            if (hadMassProperties) {
                // Q14: A named result shares the slot vacated by the indexing flag.
                const hkResult massResult = buildMassProperties<PositionAsTransform>();
            }
        }
        break;
    }
    default:
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkgpConvexHullImpl_simplify
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
