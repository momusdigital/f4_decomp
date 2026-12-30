// Functions of Havok/behavior/internal/hkbParametricMotionTriangulatorInternal in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a67290  Havok/behavior/internal/hkbParametricMotionTriangulatorInternal.cpp:22
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PC_PDB_2019 0x141a67290
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        // Plain data for hkArray (what the SDK's HK_DECLARE_POD_TYPE() declares).
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
        int m_a, m_b, m_c, m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
namespace hkAabbUtil { void calcAabb(const hkVector4f*,int,hkAabb&); }
namespace hkVector2Util { hkResult convexHullIndices(const hkArrayBase<hkVector2f>&,hkArrayBase<int>&); }
extern const hkVector4f xmm_0000000000000000bf800000bf800000, xmm_00000000000000003f8000003f800000;
extern const hkSimdFloat32 xmm_3a83126f3a83126f3a83126f3a83126f;
extern const double real_3eb0c6f7a0b5ed8d;

// Stand-in for Havok's hkLocalArray (the shared headers have none); the SDK declares its constructor and
// destructor HK_FORCE_INLINE.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
        {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    __forceinline hkBool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }

protected:
    T* m_localMemory;
    int m_initialCapacity;
};


// Stand-ins for the hkgp triangulator types (the shared headers have none); fields named by their use.
class hkgpTriangulatorBase : public hkReferencedObject {
public:
    struct VertexBase {};
    struct TriangleBase {};
    template<class A> struct DefaultEdgeData;
    template<class D,class A> struct SparseEdgeDataPolicy {
        void* m_edgeData;
        void* m_edgeDataAllocator;
        SparseEdgeDataPolicy() : m_edgeData(0),m_edgeDataAllocator(0) {}
        ~SparseEdgeDataPolicy();
    };
};

// Pool storage of the mesh lists (the shared headers have neither): hkGeometryProcessing::PoolAllocator and
// hkgpAbstractMeshDefinitions::List, laid out as their allocate routines use them: 32 items a pool,
// each item followed by a pointer to its pool.
namespace hkGeometryProcessing {
template<class T,int N,class A>
struct PoolAllocator {
    struct Pool;
    struct Item {
        T m_data;
        Pool* m_pool;
    };
    struct Pool {
        Item m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int m_used;
    };
    Pool* m_firstPool;
    PoolAllocator() : m_firstPool(0) {}
    void clear() {
        while (m_firstPool) {
            Pool* pool = m_firstPool;
            if (pool->m_links[0]) pool->m_links[0]->m_links[1] = pool->m_links[1];
            else m_firstPool = pool->m_links[1];
            if (pool->m_links[1]) pool->m_links[1]->m_links[0] = pool->m_links[0];
            A().get(this).blockFree(pool,sizeof(Pool));
        }
    }
    ~PoolAllocator() { clear(); }
};
}
namespace hkgpAbstractMeshDefinitions {
template<class T,class POOL>
struct List {
    POOL m_allocator;
    T* m_used;
    int m_numUsed;
    List() : m_used(0), m_numUsed(0) {}
    void reset() {
        m_allocator.clear();
        m_used = 0;
        m_numUsed = 0;
    }
    ~List() { reset(); }
};
}
template<class E, class V, class T, class A>
class hkgpAbstractMesh : public hkReferencedObject {
public:
    hkgpAbstractMeshDefinitions::List<V,hkGeometryProcessing::PoolAllocator<V,32,A> > m_vertices;
    hkgpAbstractMeshDefinitions::List<T,hkGeometryProcessing::PoolAllocator<T,32,A> > m_triangles;
    ~hkgpAbstractMesh() {}
};

template<class A,class VBase,class TBase,class Data,class Policy,int Bound,int Bits,int Precision,int Mode>
class hkgpTriangulatorType : public hkgpTriangulatorBase {
public:
    struct Vertex;
    // Mesh items are 16-byte aligned: a pool item is 96 bytes for a triangle and 48 for a vertex.
    struct __declspec(align(16)) Triangle {
        Triangle *next,*prev;
        Vertex* vertices[3];
        struct Link { hkUlong m_index:2; hkUlong m_triangle:62; };
        Link adjacent[3];
        hkUint16 extra;
        // Low three bits store the constrained edges. Preserve root, marker and region.
        hkUint16 m_flags;
        hkUint16 m_sets;
        void setConstraints(hkUint16 bits)
        {
            // Toggle only the constraint bits that changed.
            m_flags = hkUint16(m_flags ^ ((bits ^ m_flags) & 7));
        }
        void setConstrained(int edgeIndex) { setConstraints(m_flags | (1 << edgeIndex)); }
    };
    struct Edge {
        Triangle* triangle;
        int index;
        Vertex* start() const { return triangle->vertices[index]; }
        Vertex* end() const { return triangle->vertices[(hkLong(9) >> (2*index)) & 3]; }
        // Marks the edge constrained on the triangle of the pair whose start vertex sorts first.
        void constrain() const {
            Triangle* master;
            int i=index;
            if (start()->compare(*end()) > 0) {
                const typename Triangle::Link link=triangle->adjacent[index];
                if (link.m_triangle) {
                    i = int(link.m_index);
                    master = reinterpret_cast<Triangle*>(hkUlong(link.m_triangle) << 2);
                } else {
                    master = triangle;
                }
            } else {
                master = triangle;
            }
            master->setConstrained(i);
        }
    };
    struct Location { int m_type; Edge m_edge; };
    struct Insertion { int m_type; Edge m_edge; };
    hkgpAbstractMesh<Edge,Vertex,Triangle,A> m_mesh;
    hkInplaceArray<Edge,64,A> m_stack;
    Policy m_edgeDataPolicy;
    Triangle* m_roots[256];
    int m_margin;
    hkUint8 m_status;
    hkMatrix4f m_localToWorld, m_worldToLocal;
    // Q14: the constructor is forced inline, as HK_FORCE_INLINE in the SDK header would make it (assumed).
    __forceinline hkgpTriangulatorType() : m_status(0) {
        hkVector4f lo, hi;
        lo.m_quad = xmm_0000000000000000bf800000bf800000.m_quad;
        hi.m_quad = xmm_00000000000000003f8000003f800000.m_quad;
        setDomain(lo,hi,0.f,true);
    }
    ~hkgpTriangulatorType() { reset(true); }
    void reset(bool);
    void setDomain(const hkVector4f&,const hkVector4f&,float,bool);
    Location locateVertex(int,int) const;
    Insertion insertVertex(int,int,bool,const Location&,bool);
    Insertion insertVertex(int x,int y,bool conform) {
        const Location location = locateVertex(x,y);
        return insertVertex(x,y,conform,location,false);
    }
    Insertion insertEdge(int,int,int,int,bool,const Data*);

    void project(const hkVector4f& point,int& x,int& y) const {
        hkVector4f r, low, high, rounded;
        m_worldToLocal.transformPosition(point,r);
        const hkVector4f& amount=hkVector4f::getConstant<HK_QUADREAL_INV_2>();
        low.setSub(r,amount);
        high.setAdd(r,amount);
        rounded.setSelect(r.lessZero(),low,high);
        hkIntVector iv;
        iv.setConvertF32toS32(rounded);
        const int upper=(1<<Precision)-1-m_margin;
        x = iv.getComponent<0>();
        if (x<m_margin) x=m_margin; else if (x>upper) x=upper;
        y = iv.getComponent<1>();
        if (y<m_margin) y=m_margin; else if (y>upper) y=upper;
    }
};

template<class A,class VBase,class TBase,class Data,class Policy,int Bound,int Bits,int Precision,int Mode>
struct __declspec(align(16)) hkgpTriangulatorType<A,VBase,TBase,Data,Policy,Bound,Bits,Precision,Mode>::Vertex : public VBase {
        Vertex *next,*prev;
        int m_x, m_y;
        hkUint64 m_constraint:1, m_marker:1, m_data:62;
        int compare(const Vertex& other) const {
            if (m_x < other.m_x) return -1;
            if (m_x > other.m_x) return 1;
            if (m_y < other.m_y) return -1;
            if (m_y > other.m_y) return 1;
            return 0;
        }
    };

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> EdgeData;
typedef hkgpTriangulatorBase::SparseEdgeDataPolicy<EdgeData,hkContainerHeapAllocator> EdgePolicy;
typedef hkgpTriangulatorType<hkContainerHeapAllocator,hkgpTriangulatorBase::VertexBase,
    hkgpTriangulatorBase::TriangleBase,EdgeData,EdgePolicy,-1,4,15,0> Triangulator;
static_assert(sizeof(Triangulator)==3328 && sizeof(Triangulator::Triangle)==80, "triangulator");
static_assert(sizeof(Triangulator::Vertex)==32 && sizeof(Triangulator::Insertion)==24, "vertex");
static_assert(sizeof(hkGeometryProcessing::PoolAllocator<Triangulator::Vertex,32,hkContainerHeapAllocator>::Pool)==0x620, "vertex pool");
static_assert(sizeof(hkGeometryProcessing::PoolAllocator<Triangulator::Triangle,32,hkContainerHeapAllocator>::Pool)==0xc20, "triangle pool");
static_assert(sizeof(hkGeometry)==48 && sizeof(hkGeometry::Triangle)==16,"geometry");

class hkbParametricMotionTriangulator {
public:
    static void triangulate(const hkVector4f*,int,hkGeometry&,hkAabb&,hkArray<int>&);
};

void hkbParametricMotionTriangulator::triangulate(const hkVector4f* points,int numPoints,
        hkGeometry& geometryOut,hkAabb& outParamsDomain,hkArray<int>& outHullIndices)
{
    if (numPoints < 3) return;
    hkAabbUtil::calcAabb(points,numPoints,outParamsDomain);
    hkVector4f domainHE;
    domainHE.setSub(outParamsDomain.m_max,outParamsDomain.m_min);
    domainHE.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    if (outParamsDomain.m_min.allEqual<3>(outParamsDomain.m_max,xmm_3a83126f3a83126f3a83126f3a83126f) ||
        !(domainHE(0) >= real_3eb0c6f7a0b5ed8d) || !(domainHE(1) >= real_3eb0c6f7a0b5ed8d)) return;   // not (extent >= limit): a NaN extent is rejected too

    Triangulator triangulator;
    triangulator.setDomain(outParamsDomain.m_min,outParamsDomain.m_max,0.f,false);
    outHullIndices.reserveExactly(numPoints+1);
    {
        hkLocalArray<hkVector2f> points2d(numPoints);
        points2d.setSizeUnchecked(numPoints);
        for (int i=0; i<numPoints; ++i) {
            points2d[i].set(points[i](0),points[i](1));
        }
        hkVector2Util::convexHullIndices(points2d,outHullIndices);
    }

    for (int i=0, n=outHullIndices.getSize()-1; i<n; ++i) {
        int x0,y0,x1,y1;
        triangulator.project(points[outHullIndices[i]],x0,y0);
        triangulator.project(points[outHullIndices[i+1]],x1,y1);
        triangulator.insertVertex(x0,y0,true);
        triangulator.insertVertex(x1,y1,true);
        Triangulator::Insertion insertion=triangulator.insertEdge(x0,y0,x1,y1,true,0);
        if ((unsigned)insertion.m_type <= 1) {
            // Q14: copy the edge first (index, then triangle); the vertex store below must not be seen as changing it.
            Triangulator::Edge edge;
            edge.index = insertion.m_edge.index;
            edge.triangle = insertion.m_edge.triangle;
            edge.start()->m_data = points[outHullIndices[i]].getInt24W();
            edge.constrain();
        }
    }
    for (int i=0; i<numPoints; ++i) {
        if (outHullIndices.indexOf(i)!=-1) continue;
        int x,y;
        triangulator.project(points[i],x,y);
        Triangulator::Insertion insertion=triangulator.insertVertex(x,y,true);
        if ((unsigned)insertion.m_type<=1)
            insertion.m_edge.start()->m_data=points[i].getInt24W();
    }

    geometryOut.m_vertices.clear();
    geometryOut.m_triangles.clear();
    {   // the vertex-to-index map lives only while the geometry is filled
        hkPointerMap<Triangulator::Vertex*,int> indices;
        indices.reserve(triangulator.m_mesh.m_vertices.m_numUsed);
        Triangulator::Vertex* v=triangulator.m_mesh.m_vertices.m_used;
        for (int i=0; i<triangulator.m_mesh.m_vertices.m_numUsed; ++i,v=v->next) {
            hkVector4f position, world;
            hkIntVector xy;
            xy.load<2>(reinterpret_cast<const hkUint32*>(&v->m_x));
            xy.convertS32ToF32(position);
            position.zeroComponent<2>();
            position.zeroComponent<3>();
            triangulator.m_localToWorld.transformPosition(position,world);
            const int data = v->m_data < unsigned(numPoints) ? int(v->m_data) : 0xffffff;
            geometryOut.m_vertices.pushBack(world);
            geometryOut.m_vertices.back().setInt24W(data);
            indices.insert(v,geometryOut.m_vertices.getSize()-1);
        }
        Triangulator::Triangle* t=triangulator.m_mesh.m_triangles.m_used;
        for (int i=0; i<triangulator.m_mesh.m_triangles.m_numUsed; ++i,t=t->next) {
            int a=indices.getWithDefault(t->vertices[0],-1);
            int b=indices.getWithDefault(t->vertices[1],-1);
            int c=indices.getWithDefault(t->vertices[2],-1);
            if (a!=-1 && b!=-1 && c!=-1) {
                hkGeometry::Triangle& face=geometryOut.m_triangles.expandOne();
                face.m_a=a;
                face.m_b=b;
                face.m_c=c;
                face.m_material=-1;
            }
        }
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
