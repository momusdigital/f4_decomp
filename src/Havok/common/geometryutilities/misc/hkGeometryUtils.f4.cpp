// Functions of Havok/common/geometryutilities/misc/hkGeometryUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbEventPayload.h"

// @f4 0x14182fb50  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:60
namespace ns_hkGeometryUtils_createSphere {
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;
struct GeometryTempAllocator {
    hkMemoryAllocator &get(const void *) const { return hkContainerTempAllocator_s_alloc; }
};
struct hkGeometry;
struct hkStridedVertices {
    const float *m_vertices;
    int m_numVertices, m_striding;
    hkStridedVertices(const hkVector4f *p, int n)
        : m_vertices(reinterpret_cast<const float *>(p)), m_numVertices(n), m_striding(sizeof(*p)) {}
};
class hkgpConvexHull : public hkReferencedObject {
public:
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs,
            m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
        BuildConfig();
    };
    enum Inputs { ORIGINAL };
    hkgpConvexHull();
    virtual ~hkgpConvexHull();
    int build(const hkStridedVertices &, const BuildConfig &);
    void generateGeometry(Inputs, hkGeometry &, int, bool) const;
    void *m_data, *m_userData, *m_userObject;
};
class hkGeometryProcessing {
public:
    static void octahedronToNormal(const hkVector4f &, hkVector4f &);
};
class hkGeometryUtils {
public:
    static void createSphere(const hkVector4f &, float, int, hkGeometry *, int);
};
// src: PC_PDB_2019 0x14182fb50
void hkGeometryUtils::createSphere(const hkVector4f &center, float radius, int numSteps, hkGeometry *geomOut, int material) {
    hkArray<hkVector4f, GeometryTempAllocator> vertices;
    vertices.reserve(numSteps * numSteps);
    const hkSimdFloat32 scaledRadius = hkSimdFloat32::fromFloat(radius);
    const float step = 1.0f / (numSteps - 1);
    for (int i = 0; i < numSteps; ++i) {
        for (int j = 0; j < numSteps; ++j) {
            hkVector4f uv;
            uv.set(i * step, j * step, 0.0f, 0.0f);
            hkVector4f &normal = vertices.expandOne();
            hkGeometryProcessing::octahedronToNormal(uv, normal);
            normal.mul(scaledRadius);
            normal.add(center);
        }
    }
    hkgpConvexHull hull;
    hull.build(hkStridedVertices(vertices.begin(), vertices.getSize()), hkgpConvexHull::BuildConfig());
    hull.generateGeometry(hkgpConvexHull::ORIGINAL, *geomOut, material, true);
}
}   // namespace ns_hkGeometryUtils_createSphere

// @f4 0x14182fe70  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:273
namespace ns_hkGeometryUtils_weldVerticesVirtual {
class hkGeometryUtils {
public:
  struct IVertices {
    virtual ~IVertices();
    virtual int getNumVertices() const = 0;
    virtual void getVertex(int index, hkVector4f &out) const = 0;
    virtual bool isWeldingAllowed(int a, int b) const = 0;
  };
};
namespace weldVerticesVirtualNs {
struct VertexRef {
  hkSimdFloat32 x;
  int index;
};
} // namespace weldVerticesVirtualNs
namespace hkAlgorithm {
template <class T> class less {};
template <class T, class C> void quickSortRecursive(T *, int, int, C);
template <class T, class C> inline void quickSort(T *items, int n, C cmp) {
  if (n > 1)
    quickSortRecursive(items, 0, n - 1, cmp);
}
} // namespace hkAlgorithm
int hkGeometryUtils_weldVerticesVirtual(const hkGeometryUtils::IVertices *vertices,
                  hkArray<int> &remap, float thr) {
  using weldVerticesVirtualNs::VertexRef;
  hkSimdFloat32 tolerance;
  tolerance.setFromFloat(thr);
  hkSimdFloat32 squared = tolerance * tolerance;
  int count = vertices->getNumVertices();
  hkArray<VertexRef> refs(count);
  int unique = 0;
  remap.setSize(count);
  VertexRef *entries = refs.begin();
  for (int i = 0; i < count; ++i) {
    hkVector4f point;
    vertices->getVertex(i, point);
    entries[i].x = point.getComponent<0>();
    entries[i].index = i;
  }
  hkAlgorithm::quickSort(refs.begin(), count, hkAlgorithm::less<VertexRef>());

  for (int i = 0; i < count; ++i) {
    VertexRef &base = refs[i];
    if (base.index < 0)
      continue;
    remap[base.index] = base.index;
    hkVector4f point;
    vertices->getVertex(base.index, point);
    for (int j = i + 1; j < count; ++j) {
      VertexRef &other = refs[j];
      if (other.index < 0)
        continue;
      if ((other.x - base.x).isGreater(tolerance))
        break;
      hkVector4f xj;
      vertices->getVertex(other.index, xj);
      if (point.distanceToSquared(xj).isLessEqual(squared) &&
          vertices->isWeldingAllowed(other.index, base.index)) {
        remap[other.index] = base.index;
        other.index = -1;
      }
    }
    base.index = -1;
    ++unique;
  }
  return unique;
}
}   // namespace ns_hkGeometryUtils_weldVerticesVirtual

// @f4 0x141830140  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:323
namespace ns_hkGeometryUtils_weldVertices {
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

class hk1AxisSweep
{
public:
    struct __declspec(align(16)) AabbInt
    {
        hkUint32 m_min[4];
        hkUint32 m_max[4];
    };
};

class hkRadixSort
{
public:
    struct SortData32
    {
        hkUint32 m_key;
        hkUint32 m_data;
    };
};

class hkGeometryUtils
{
public:
    static void weldVertices(hkGeometry& geometry, float threshold);

    static void _weldVertices(hkGeometry& geometry, float threshold, hkBool keepVertexOrder,
                              hkArray<int>& vertexRemap, hkArray<int>& triangleRemap,
                              hkArray<hkVector4f>& weldedVertices, hkArrayBase<hk1AxisSweep::AabbInt>& aabbs,
                              hkArrayBase<hkRadixSort::SortData32>& sortData,
                              hkArrayBase<hk1AxisSweep::AabbInt>& scratchAabbs);
};

namespace
{
class WeldAabbScratch : public hkArrayBase<hk1AxisSweep::AabbInt>
{
public:
    typedef hk1AxisSweep::AabbInt Aabb;

    explicit WeldAabbScratch(int count)
        : hkArrayBase<Aabb>(hkFinishLoadedObjectFlag())
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator().get(this);
        const int size = count;
        Aabb* const buffer = count ? allocator._bufAlloc<Aabb>(count) : nullptr;
        _setDataUnchecked(buffer, size, count ? count : DONT_DEALLOCATE_FLAG);
    }

    ~WeldAabbScratch()
    {
        if (!(getCapacityAndFlags() & DONT_DEALLOCATE_FLAG))
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator::s_alloc;
            allocator._bufFree<Aabb>(begin(), getCapacity());
        }
    }
};
}

// src: PC_PDB_2019 0x141830140
void hkGeometryUtils::weldVertices(hkGeometry& meshGeometry, float threshold)
{
    hkArray<int> vertexRemap;
    hkArray<int> triangleRemap;
    hkArray<hkVector4f> uniqueVerts;

    // The sweep buffers include room for four sentinel entries.
    const int sentinelCount = 4;
    WeldAabbScratch sweepAabbs(meshGeometry.m_vertices.getSize() + sentinelCount);
    hkArray<hkRadixSort::SortData32> sortData(meshGeometry.m_vertices.getSize() + sentinelCount);
    hkArray<hk1AxisSweep::AabbInt> sortedAabbs(meshGeometry.m_vertices.getSize() + sentinelCount);

    _weldVertices(meshGeometry, threshold, false, vertexRemap, triangleRemap, uniqueVerts, sweepAabbs, sortData,
                  sortedAabbs);
}
}   // namespace ns_hkGeometryUtils_weldVertices

// @f4 0x141830430  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:334
namespace ns_hkGeometryUtils_weldVertices_hkBool_hkArray {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    virtual ~hkGeometry();

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hk1AxisSweep
{
public:
    struct __declspec(align(16)) AabbInt
    {
        hkUint32 m_min[3];
        int m_key;
        hkUint32 m_max[3];
        hkUint32 m_padding;
    };
};

class hkRadixSort
{
public:
    struct SortData32
    {
        hkUint32 m_key;
        hkUint32 m_userData;
    };
};

class hkGeometryUtils
{
public:
    static void weldVertices(hkGeometry& geometry, float tolerance, hkBool keepVertexOrder,
        hkArray<int>& vertexRemap, hkArray<int>& triangleRemap);

    static void _weldVertices(hkGeometry& geometry, float tolerance, hkBool keepVertexOrder,
        hkArray<int>& vertexRemap, hkArray<int>& triangleRemap, hkArray<hkVector4f>& weldedVertices,
        hkArrayBase<hk1AxisSweep::AabbInt>& aabbs, hkArrayBase<hkRadixSort::SortData32>& sortData,
        hkArrayBase<hk1AxisSweep::AabbInt>& sortScratch);
};

namespace
{
class WeldAabbScratch : public hkArrayBase<hk1AxisSweep::AabbInt>
{
public:
    typedef hk1AxisSweep::AabbInt AabbInt;

    WeldAabbScratch(AabbInt* data, int size, int capacity)
    {
        _setDataUnchecked(data, size, capacity ? capacity : DONT_DEALLOCATE_FLAG);
    }

    // Only the backing buffer needs to be released when this array goes out of scope.
    ~WeldAabbScratch()
    {
        if (!(getCapacityAndFlags() & DONT_DEALLOCATE_FLAG)) {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator::s_alloc;
            allocator._bufFree<AabbInt>(begin(), getCapacity());
        }
    }
};
}

// src: decorated symbol in the shared registry
void hkGeometryUtils::weldVertices(hkGeometry& meshGeometry, float threshold, hkBool keepVertexOrder,
    hkArray<int>& vertexRemapOut, hkArray<int>& triangleRemapOut)
{
    typedef hk1AxisSweep::AabbInt AabbInt;
    hkArray<hkVector4f> uniqueVerts;
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator::s_alloc;
        int capacity = meshGeometry.m_vertices.getSize() + 4;
        const int size = capacity;
        AabbInt* data = capacity ? allocator._bufAlloc<AabbInt>(capacity) : nullptr;
        WeldAabbScratch sweepAabbs(data, size, capacity);

        hkArray<hkRadixSort::SortData32> sortData(meshGeometry.m_vertices.getSize() + 4);
        hkArray<AabbInt> sortedAabbs(meshGeometry.m_vertices.getSize() + 4);
        _weldVertices(meshGeometry, threshold, keepVertexOrder, vertexRemapOut, triangleRemapOut, uniqueVerts,
            sweepAabbs, sortData, sortedAabbs);
    }
}
}   // namespace ns_hkGeometryUtils_weldVertices_hkBool_hkArray

// @f4 0x1418306b0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:584
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryUtils_weldVertices_hkVector4f {
// src: Havok 2013.2 Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:495 + PC_PDB_2019 0x1418306b0
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkGeometry;
class hkGeometryUtils;

// src: Havok 2013.2 Common/Internal/Collide/Sweep/hk1AxisSweep.h + PC_PDB_2019
class hk1AxisSweep
{
public:
    struct AabbInt;
};

// src: Havok 2013.2 Common/Base/Algorithm/Sort/hkRadixSort.h + PC_PDB_2019
class hkRadixSort
{
public:
    struct SortData32;
};

// src: Havok 2013.2 Common/Base/Types/Geometry/hkGeometry.h:18 + PC_PDB_2019
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const; // HK_DECLARE_POD_TYPE()

        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
    };

    virtual ~hkGeometry();   // slot 0 (+0x0)
    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> m_triangles;   // 0x20
};

// src: Havok 2013.2 Common/GeometryUtilities/Misc/hkGeometryUtils.h:18 + PC_PDB_2019
class hkGeometryUtils
{
public:
    static void _weldVertices(struct hkGeometry& meshGeometry, hkReal threshold, hkBool keepVertexOrder, hkArray<int>& vertexRemapOut, hkArray<int>& triangleRemapOut, hkArray<hkVector4>& uniqueVerts, hkArrayBase<hk1AxisSweep::AabbInt>& sweepAabbs, hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<hk1AxisSweep::AabbInt>& sortedAabbs);
};

// src: Havok 2013.2 hkGeometryUtils.cpp:257 (anonymous-namespace hkWeldVertices)
void hkWeldVertices(const hkArray<hkVector4>& vertsIn, hkArray<hkVector4>& uniqueVerts, hkArray<int>& remap, hkArrayBase<hk1AxisSweep::AabbInt>& vertAabbs, hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<hk1AxisSweep::AabbInt>& tempAabbs, hkReal tol);
// src: Havok 2013.2 hkGeometryUtils.cpp:326 (anonymous-namespace hkTriangle_isDegenerate)
bool hkTriangle_isDegenerate(const hkGeometry::Triangle& a);

// src: Havok 2013.2 Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:495-571
void hkGeometryUtils::_weldVertices(struct hkGeometry& meshGeometry, hkReal threshold, hkBool keepVertexOrder, hkArray<int>& vertexRemapOut, hkArray<int>& triangleRemapOut, hkArray<hkVector4>& uniqueVerts, hkArrayBase<hk1AxisSweep::AabbInt>& sweepAabbs, hkArrayBase<hkRadixSort::SortData32>& sortData, hkArrayBase<hk1AxisSweep::AabbInt>& sortedAabbs)
{
    const int originalNumVertices = meshGeometry.m_vertices.getSize();
    const int originalNumTriangles = meshGeometry.m_triangles.getSize();

    // Delete any duplicate vertices, building the map from old to new indices
    {
        vertexRemapOut.setSize(originalNumVertices);
        hkWeldVertices(meshGeometry.m_vertices, uniqueVerts, vertexRemapOut, sweepAabbs, sortData, sortedAabbs, threshold);

        if (keepVertexOrder)
        {
            hkArray<hkVector4> orderedVerts; orderedVerts.reserve(uniqueVerts.getSize());
            hkArray<int> extraMap;
            extraMap.setSize(uniqueVerts.getSize(), -1);

            for (int i = 0; i < vertexRemapOut.getSize(); ++i)
            {
                const int originalIndex = i;
                const int remapedIndex = vertexRemapOut[i];
                int newIndex = extraMap[remapedIndex];
                if (newIndex == -1) // new vert
                {
                    newIndex = orderedVerts.getSize();
                    extraMap[remapedIndex] = newIndex;
                    orderedVerts.pushBack(uniqueVerts[remapedIndex]);
                }
                vertexRemapOut[originalIndex] = newIndex;
            }

            meshGeometry.m_vertices = orderedVerts;
        }
        else
        {
            meshGeometry.m_vertices = uniqueVerts;
        }
    }

    // Remap each triangle's vertex indices
    {
        for (int i = 0; i < originalNumTriangles; ++i)
        {
            hkGeometry::Triangle& triangle = meshGeometry.m_triangles[i];
            triangle.m_a = vertexRemapOut[triangle.m_a];
            triangle.m_b = vertexRemapOut[triangle.m_b];
            triangle.m_c = vertexRemapOut[triangle.m_c];
        }
    }

    triangleRemapOut.setSize(originalNumTriangles);

    // Copy down nondegenerate triangles in place
    {
        hkArray<hkGeometry::Triangle>& triangles = meshGeometry.m_triangles;
        hkGeometry::Triangle* nonDegenerate = triangles.begin();
        for (int i = 0; i < originalNumTriangles; ++i)
        {
            hkGeometry::Triangle* begin = triangles.begin();
            const hkGeometry::Triangle& triangle = begin[i];

            int remappedIndex = -1; // -1 implies the triangle is degenerate

            if (!hkTriangle_isDegenerate(triangle))
            {
                // Copy if not degenerate
                remappedIndex = (int)(nonDegenerate - begin);
                *nonDegenerate++ = triangle;
            }

            triangleRemapOut[i] = remappedIndex;
        }
        triangles.setSize((int)(nonDegenerate - triangles.begin()));
    }
}
}   // namespace ns_hkGeometryUtils_weldVertices_hkVector4f
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141830ba0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:667
namespace ns_hkGeometryUtils_removeDuplicateTriangles {
// Havok 2014.1 hkGeometry.h
struct hkGeometry : public hkReferencedObject
{
	public:
		struct Triangle
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			int m_a;
			int m_b;
			int m_c;
			int m_material;
		};

		hkArray<hkVector4> m_vertices;
		hkArray<struct Triangle> m_triangles;
};

// Havok 2014.1 hkGeometryUtils.h
class hkGeometryUtils
{
	public:
		static void __cdecl removeDuplicateTriangles (struct hkGeometry& meshGeometry, hkArray<int>& triangleMapOut, bool ignoreWinding=true);

		struct Node
		{
			Node( hkUint32 vertexIndex );
			Node(const Node& other);
			Node& operator= (const Node& other);

			struct Triangle
			{
				Triangle(hkUint32 a, hkUint32 b, hkUint32 c);

				hkUint32 m_indices[3];
				hkUint32 m_sortedIndices[3];
			};

			struct Edge
			{
				Edge(hkUint32 endpointIndex, const Node::Triangle& triangle, hkUint32 triangleIndex);
				Edge& operator= (const Edge& other);
				Edge(const Edge& other);

				bool hasTriangleSameWinding(const Node::Triangle& triangle, int& triIndex);
				bool hasTriangleIgnoreWinding(const Node::Triangle& triangle, int& triIndex);

				hkUint32 m_endpointIndex;
				hkArray<Node::Triangle> m_triangles;
				hkArray<hkUint32> m_triangleIndices;
				int m_numIncoming;
				int m_numOutgoing;
				bool m_nonManifold;
				bool m_inconsistentWinding;
				bool m_processed;
			};

			hkUint32 m_vertexIndex;
			hkArray<Edge> m_edges;

			void addEdge(hkUint32 endpointIndex, const Node::Triangle& triangle, hkUint32 triangleIndex, bool incoming=false);
			Edge* findEdge(hkUint32 endpointIndex);
		};
};

// src: PC_PDB_2019 0x141830ba0
void __cdecl hkGeometryUtils::removeDuplicateTriangles(struct hkGeometry& meshGeometry, hkArray<int>& triangleMapOut, bool ignoreWinding)
{
	hkArray<hkGeometry::Triangle> newTriangles;
	hkArray<Node>::Temp nodes;

	for (hkUint32 i = 0; i < (hkUint32)meshGeometry.m_vertices.getSize(); i++)
	{
		Node node(i);
		nodes.pushBack(node);
	}

	int numDuplicates = 0;

	if (ignoreWinding)
	{
		for (hkUint32 t = 0; t < (hkUint32)meshGeometry.m_triangles.getSize(); t++)
		{
			const hkGeometry::Triangle& tri = meshGeometry.m_triangles[t];
			int a, b, c;
			{
				Node::Triangle triangle(tri.m_a, tri.m_b, tri.m_c);

				b = tri.m_b;
				a = tri.m_a;
				Node* nodeArray = nodes.begin();
				Node::Edge* e0 = nodeArray[a].findEdge(b);
				c = tri.m_c;
				Node::Edge* e1 = nodeArray[b].findEdge(c);
				Node::Edge* e2 = nodeArray[c].findEdge(a);

				int triIndex;
				if ((e0 && e0->hasTriangleIgnoreWinding(triangle, triIndex)) ||
					(e1 && e1->hasTriangleIgnoreWinding(triangle, triIndex)) ||
					(e2 && e2->hasTriangleIgnoreWinding(triangle, triIndex)))
				{
					triangleMapOut.pushBack(triIndex);
					numDuplicates++;
					continue;
				}
			}
			{
				int indices[3] = { a, b, c };
				int newIndex = newTriangles.getSize();
				Node::Triangle newTriangle(indices[0], indices[1], indices[2]);
				for (int i = 0; i < 3; i++)
				{
					nodes[indices[i]].addEdge(indices[(i + 1) % 3], newTriangle, newIndex, false);
					nodes[indices[(i + 1) % 3]].addEdge(indices[i], newTriangle, newIndex, true);
				}
				triangleMapOut.pushBack(newIndex);
				newTriangles.pushBack(meshGeometry.m_triangles[t]);
			}
		}
	}
	else
	{
		for (hkUint32 t = 0; t < (hkUint32)meshGeometry.m_triangles.getSize(); t++)
		{
			const hkGeometry::Triangle& tri = meshGeometry.m_triangles[t];
			int a, b, c;
			{
				Node::Triangle triangle(tri.m_a, tri.m_b, tri.m_c);

				b = tri.m_b;
				a = tri.m_a;
				Node* nodeArray = nodes.begin();
				Node::Edge* e0 = nodeArray[a].findEdge(b);
				c = tri.m_c;
				Node::Edge* e1 = nodeArray[b].findEdge(c);
				Node::Edge* e2 = nodeArray[c].findEdge(a);

				int triIndex;
				if ((e0 && e0->hasTriangleSameWinding(triangle, triIndex)) ||
					(e1 && e1->hasTriangleSameWinding(triangle, triIndex)) ||
					(e2 && e2->hasTriangleSameWinding(triangle, triIndex)))
				{
					triangleMapOut.pushBack(triIndex);
					numDuplicates++;
					continue;
				}
			}
			{
				int indices[3] = { a, b, c };
				int newIndex = newTriangles.getSize();
				Node::Triangle newTriangle(indices[0], indices[1], indices[2]);
				for (int i = 0; i < 3; i++)
				{
					nodes[indices[i]].addEdge(indices[(i + 1) % 3], newTriangle, newIndex, false);
					nodes[indices[(i + 1) % 3]].addEdge(indices[i], newTriangle, newIndex, true);
				}
				triangleMapOut.pushBack(newIndex);
				newTriangles.pushBack(meshGeometry.m_triangles[t]);
			}
		}
	}

	if (numDuplicates > 0)
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, sizeof(reportBuf));
		ostr << "Removed " << numDuplicates << " duplicate triangles out of a total of " << meshGeometry.m_triangles.getSize() << " triangles.";
		hkError::messageReport(-1, reportBuf, "Misc\\hkGeometryUtils.cpp", 767);
	}

	meshGeometry.m_triangles = newTriangles;
}
}   // namespace ns_hkGeometryUtils_removeDuplicateTriangles

// @f4 0x1418319c0  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:777
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryUtils_createCapsuleGeometry {
// src: PC_PDB_2019 0x1418319c0
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2013.2 source, Common/Base/Types/Geometry/hkGeometry.h (Triangle is declared POD there)
struct hkGeometry : public hkReferencedObject
{
	struct Triangle
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;	// HK_DECLARE_POD_TYPE()

		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};

	hkArray<hkVector4> m_vertices;
	hkArray<Triangle> m_triangles;
};

// src: Havok 2013.2 source, Common/GeometryUtilities/Misc/hkGeometryUtils.h
class hkGeometryUtils
{
	public:
		static void __cdecl createCapsuleGeometry(const hkVector4& start, const hkVector4& end, hkReal radius, int heightSamples, int thetaSamples, const hkTransform& transform, hkGeometry& geometryOut);
};

// src: PC_PDB_2019 (hkArray<hkVector4f,hkContainerHeapAllocator>::swap, bound by address)
extern "C" void hkArray_hkVector4f_hkContainerHeapAllocator_swap(hkArray<hkVector4>* self, hkArray<hkVector4>& other);
// src: PC_PDB_2019 (hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::swap, bound by address)
extern "C" void hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_swap(hkArray<hkGeometry::Triangle>* self, hkArray<hkGeometry::Triangle>& other);

// src: Havok 2013.2 source, Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:688
void __cdecl hkGeometryUtils::createCapsuleGeometry(const hkVector4& start, const hkVector4& end, hkReal radius, int heightSamples, int thetaSamples, const hkTransform& transform, hkGeometry& geometryOut)
{
	const int phiSamples = thetaSamples >> 1;

	hkArray<hkVector4> verts;

	// Create "transform" from start, end.
	hkTransform capsuleToLocal;

	const hkVector4& zAxis = hkVector4::getConstant<HK_QUADREAL_0010>();
	hkVector4 axis;
	axis.setSub(end, start);
	hkSimdReal height = axis.length<3>();
	if (height.isGreaterZero())
	{
		axis.normalize<3>();

		hkSimdReal axisDot; axisDot.setAbs(axis.dot<3>(zAxis));
		if (axisDot < hkSimdReal::fromFloat(1.0f - 1e-5f))
		{
			hkRotation rotation;
			hkVector4& col0 = rotation.getColumn(0);
			hkVector4& col1 = rotation.getColumn(1);
			hkVector4& col2 = rotation.getColumn(2);

			col2 = axis;
			col1.setCross(col2, zAxis);
			col1.normalize<3>();
			col0.setCross(col1, col2);
			capsuleToLocal.setRotation(rotation);
		}
		else
		{
			capsuleToLocal.setIdentity();
		}
	}
	else
	{
		capsuleToLocal.setIdentity();
	}

	// Now recenter
	{
		hkVector4 toCentre;
		toCentre.setAdd(start, end);
		toCentre.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
		capsuleToLocal.setTranslation(toCentre);
	}

	int i, j;

	hkVector4 vert;

	hkVector4 bottomInGeom; bottomInGeom.setMul(zAxis, -height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
	hkVector4 topInGeom; topInGeom.setNeg<4>(bottomInGeom);
	hkVector4 axisInGeom;
	axisInGeom.setSub(topInGeom, bottomInGeom);
	hkVector4 axisNInGeom = zAxis;
	// Q14: the game reads the 1000 constant from memory at each use (no stack copy); 2013.2 has a by-value hkVector4 normalInGeom
	const hkVector4& normalInGeom = hkVector4::getConstant<HK_QUADREAL_1000>();
	hkVector4 binormalInGeom; binormalInGeom.setMul(hkVector4::getConstant<HK_QUADREAL_0100>(), hkSimdReal::getConstant<HK_QUADREAL_MINUS1>());

	verts.reserveExactly(2 * phiSamples * thetaSamples + 2 + (heightSamples - 1) * thetaSamples);

	//
	// GET TOP VERTICES
	//
	const hkSimdReal radiusSr = hkSimdReal::fromFloat(radius);

	vert.setMul(zAxis, height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>() + radiusSr);
	vert._setTransformedPos(capsuleToLocal, vert);
	verts.pushBack(vert);

	const hkSimdReal invPhiSamples = hkSimdReal::fromInt32(phiSamples).reciprocal() * hkSimdReal::getConstant<HK_QUADREAL_PI_HALF>();
	const hkSimdReal invThetaSamples = hkSimdReal::fromInt32(thetaSamples).reciprocal() * hkSimdReal::getConstant<HK_QUADREAL_TWO_PI>();
	for (i = phiSamples - 1; i >= 0; i--)
	{
		hkQuaternion qTop; qTop.setAxisAngle(binormalInGeom, hkSimdReal::fromInt32(i) * invPhiSamples);
		hkVector4 topElevation;
		topElevation._setRotatedDir(qTop, normalInGeom);

		for (j = 0; j < thetaSamples; j++)
		{
			hkQuaternion rotationTop; rotationTop.setAxisAngle(axisNInGeom, hkSimdReal::fromInt32(j) * invThetaSamples);
			hkVector4 topDirection;
			topDirection._setRotatedDir(rotationTop, topElevation);

			vert.setAddMul(topInGeom, topDirection, radiusSr);

			vert._setTransformedPos(capsuleToLocal, vert);

			// push back the rest of the vertices
			verts.pushBack(vert);
		}
	}

	//
	// GET MIDDLE VERTICES
	//
	const hkSimdReal invHeightSamples = hkSimdReal::fromInt32(heightSamples).reciprocal();
	for (j = heightSamples - 1; j > 0; j--)
	{
		for (i = 0; i < thetaSamples; i++)
		{
			//
			// Calculate direction vector for this angle
			//
			hkQuaternion q; q.setAxisAngle(axisNInGeom, hkSimdReal::fromInt32(i) * invThetaSamples);
			hkVector4 direction;
			direction._setRotatedDir(q, normalInGeom);

			hkVector4 s;
			s.setAddMul(bottomInGeom, axisInGeom, hkSimdReal::fromInt32(j) * invHeightSamples);

			vert.setAddMul(s, direction, radiusSr);

			vert._setTransformedPos(capsuleToLocal, vert);

			verts.pushBack(vert);
		}
	}

	//
	// GET BOTTOM VERTICES
	//
	for (i = 0; i < phiSamples; i++)
	{
		hkQuaternion qBottom; qBottom.setAxisAngle(binormalInGeom, -hkSimdReal::fromInt32(i) * invPhiSamples);
		hkVector4 bottomElevation;
		bottomElevation._setRotatedDir(qBottom, normalInGeom);

		for (j = 0; j < thetaSamples; j++)
		{
			hkQuaternion rotationBottom; rotationBottom.setAxisAngle(axisNInGeom, hkSimdReal::fromInt32(j) * invThetaSamples);
			hkVector4 bottomDirection;
			bottomDirection._setRotatedDir(rotationBottom, bottomElevation);

			vert.setAddMul(bottomInGeom, bottomDirection, radiusSr);
			vert._setTransformedPos(capsuleToLocal, vert);
			verts.pushBack(vert);
		}
	}

	vert.setMul(zAxis, -(height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>() + radiusSr));
	vert._setTransformedPos(capsuleToLocal, vert);

	// Push back bottom vertex
	verts.pushBack(vert);

	// Transform all the points by m_transform.
	{
		for (int vi = 0; vi < verts.getSize(); ++vi)
		{
			verts[vi]._setTransformedPos(transform, verts[vi]);
		}
	}

	//
	// CONSTRUCT FACE DATA
	//

	// First off, we have thetaSamples worth of faces connected to the top
	hkGeometry::Triangle tr;
	hkArray<hkGeometry::Triangle> tris;
	tr.m_material = -1;

	int currentBaseIndex = 1;
	for (i = 0; i < thetaSamples; i++)
	{
		tr.m_a = 0;
		tr.m_b = currentBaseIndex + i;
		tr.m_c = currentBaseIndex + (i + 1) % (thetaSamples);

		tris.pushBack(tr);
	}

	// Next we have phi-1 + height + phi-1 lots of thetaSamples*2 worth of faces connected to the previous row
	for (j = 0; j < 2 * (phiSamples - 1) + heightSamples; j++)
	{
		for (i = 0; i < thetaSamples; i++)
		{
			tr.m_a = currentBaseIndex + i;
			tr.m_b = currentBaseIndex + thetaSamples + i;
			tr.m_c = currentBaseIndex + thetaSamples + (i + 1) % (thetaSamples);

			tris.pushBack(tr);

			tr.m_b = currentBaseIndex + i;
			tr.m_a = currentBaseIndex + (i + 1) % (thetaSamples);
			tr.m_c = currentBaseIndex + thetaSamples + (i + 1) % (thetaSamples);

			tris.pushBack(tr);
		}
		currentBaseIndex += thetaSamples;
	}

	// Finally, we have thetaSamples worth of faces connected to the bottom
	for (i = 0; i < thetaSamples; i++)
	{
		tr.m_b = currentBaseIndex + i;
		tr.m_a = currentBaseIndex + (i + 1) % (thetaSamples);
		tr.m_c = currentBaseIndex + thetaSamples;

		tris.pushBack(tr);
	}

	hkArray_hkVector4f_hkContainerHeapAllocator_swap(&geometryOut.m_vertices, verts);
	hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_swap(&geometryOut.m_triangles, tris);
}
}   // namespace ns_hkGeometryUtils_createCapsuleGeometry
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141832690  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:1010
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkGeometryUtils_createTaperedCapsuleGeometry {
// src: PC_PDB_2019 0x141832690
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2013.2 source, Common/Base/Types/Geometry/hkGeometry.h (Triangle is declared POD there)
struct hkGeometry : public hkReferencedObject
{
	struct Triangle
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;	// HK_DECLARE_POD_TYPE()

		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};

	hkArray<hkVector4> m_vertices;
	hkArray<Triangle> m_triangles;
};

// src: Havok 2013.2 source, Common/GeometryUtilities/Misc/hkGeometryUtils.h
class hkGeometryUtils
{
	public:
		static void __cdecl createTaperedCapsuleGeometry(const hkVector4& start, const hkVector4& end, hkReal startRadius, hkReal endRadius, int heightSamples, int thetaSamples, const hkTransform& transform, hkGeometry& geometryOut);
};

// src: PC_PDB_2019 (hkRotationf::setAxisAngle, bound by address)
extern "C" void hkRotationf_setAxisAngle_hkSimdFloat32(hkRotation* self, hkVector4Parameter axis, hkSimdRealParameter angle);
// src: PC_PDB_2019 (hkArray<hkVector4f,hkContainerHeapAllocator>::swap, bound by address)
extern "C" void hkArray_hkVector4f_hkContainerHeapAllocator_swap(hkArray<hkVector4>* self, hkArray<hkVector4>& other);
// src: PC_PDB_2019 (hkArray<hkGeometry::Triangle,hkContainerHeapAllocator>::swap, bound by address)
extern "C" void hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_swap(hkArray<hkGeometry::Triangle>* self, hkArray<hkGeometry::Triangle>& other);

// src: Havok 2013.2 source, Common/GeometryUtilities/Misc/hkGeometryUtils.cpp:921
void __cdecl hkGeometryUtils::createTaperedCapsuleGeometry(const hkVector4& start, const hkVector4& end, hkReal startRadius, hkReal endRadius, int heightSamples, int thetaSamples, const hkTransform& transform, hkGeometry& geometryOut)
{
	hkSimdReal bigRadius, smallRadius;
	hkVector4 big, small;

	if (startRadius > endRadius)
	{
		big = start;
		small = end;
		bigRadius.setFromFloat(startRadius);
		smallRadius.setFromFloat(endRadius);
	}
	else
	{
		big = end;
		small = start;
		bigRadius.setFromFloat(endRadius);
		smallRadius.setFromFloat(startRadius);
	}
	const int phiSamples = thetaSamples >> 1;
	hkArray<hkVector4> verts;

	hkVector4 axis;
	axis.setSub(big, small);
	hkSimdReal height = axis.normalizeWithLength<3>() + hkSimdReal::getConstant<HK_QUADREAL_EPS>();

	const hkVector4& xAxis = hkVector4::getConstant<HK_QUADREAL_1000>();
	const hkVector4& yAxis = hkVector4::getConstant<HK_QUADREAL_0100>();
	const hkVector4& zAxis = hkVector4::getConstant<HK_QUADREAL_0010>();

	// Create "transform" from start, end.
	hkTransform capsuleToLocal;
	{
		if (height > (hkSimdReal::getConstant<HK_QUADREAL_EPS>() + hkSimdReal::getConstant<HK_QUADREAL_EPS>()))
		{
			axis.normalize<3>();

			hkSimdReal axisDot; axisDot.setAbs(axis.dot<3>(zAxis));
			if (axisDot < hkSimdReal::fromFloat(1.0f - 1e-5f))
			{
				hkRotation rotation;
				hkVector4& col0 = rotation.getColumn(0);
				hkVector4& col1 = rotation.getColumn(1);
				hkVector4& col2 = rotation.getColumn(2);

				col2 = axis;
				col1.setCross(col2, zAxis);
				col1.normalize<3>();
				col0.setCross(col1, col2);
				capsuleToLocal.setRotation(rotation);
			}
			else
			{
				if (axis.dot<3>(zAxis).isLessZero())
				{
					// Capsule oriented along -z
					hkRotation rotation;
					hkRotationf_setAxisAngle_hkSimdFloat32(&rotation, xAxis, hkSimdReal::getConstant<HK_QUADREAL_PI>());
					capsuleToLocal.setRotation(rotation);
				}
				else
				{
					capsuleToLocal.setIdentity();
				}
			}
		}
		else
		{
			capsuleToLocal.setIdentity();
		}

		hkVector4 center;
		center.setAdd(start, end);
		center.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
		capsuleToLocal.setTranslation(center);
	}

	hkVector4 localBig;   localBig.setMul(zAxis, height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
	hkVector4 localSmall; localSmall.setNeg<4>(localBig);

	verts.reserveExactly(2 * phiSamples * thetaSamples + 2 + (heightSamples - 1) * thetaSamples);

	hkVector4 vert;

	//
	// GET BIG SPHERE VERTICES
	//
	vert.setMul(zAxis, height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>() + bigRadius);
	vert._setTransformedPos(capsuleToLocal, vert);
	verts.pushBack(vert);

	hkSimdReal sinTheta; sinTheta.setClamped((bigRadius - smallRadius) / height, hkSimdReal::getConstant<HK_QUADREAL_MINUS1>(), hkSimdReal::getConstant<HK_QUADREAL_1>());
	hkSimdReal cosTheta = (hkSimdReal::getConstant<HK_QUADREAL_1>() - sinTheta * sinTheta).sqrt();
	// Q14: the game computes asin on the SIMD value (no float round trip through memory); 2013.2 has theta.setFromFloat(hkMath::asin(sinTheta.getReal()))
	hkSimdReal theta = hkVector4Util::aSin(sinTheta);

	hkSimdReal invPhiSamples; invPhiSamples.setReciprocal(hkSimdReal::fromInt32(phiSamples));
	hkSimdReal invThetaSamples; invThetaSamples.setReciprocal(hkSimdReal::fromInt32(thetaSamples)); invThetaSamples.mul(hkSimdReal::getConstant<HK_QUADREAL_TWO_PI>());
	for (int i = phiSamples - 1; i >= 0; i--)
	{
		hkSimdReal frac = hkSimdReal::fromInt32(i) * invPhiSamples;
		hkSimdReal angle = -theta * (hkSimdReal::getConstant<HK_QUADREAL_1>() - frac) + hkSimdReal::getConstant<HK_QUADREAL_PI_HALF>() * frac;

		hkQuaternion qTop; qTop.setAxisAngle(yAxis, -angle);
		hkVector4 topElevation;
		topElevation._setRotatedDir(qTop, xAxis);

		for (int j = 0; j < thetaSamples; j++)
		{
			hkQuaternion rotationTop; rotationTop.setAxisAngle(zAxis, hkSimdReal::fromInt32(j) * invThetaSamples);
			hkVector4 topDirection;
			topDirection._setRotatedDir(rotationTop, topElevation);

			vert.setAddMul(localBig, topDirection, bigRadius);
			vert._setTransformedPos(capsuleToLocal, vert);
			verts.pushBack(vert);
		}
	}

	//
	// GET CONE VERTICES
	//
	hkSimdReal sMin = -smallRadius * sinTheta;
	hkSimdReal sMax = height - bigRadius * sinTheta;

	hkSimdReal rMin = smallRadius * cosTheta;
	hkSimdReal rMax = bigRadius * cosTheta;

	hkSimdReal invHeightSamples; invHeightSamples.setReciprocal(hkSimdReal::fromInt32(heightSamples));
	for (int j = heightSamples - 1; j > 0; j--)
	{
		for (int i = 0; i < thetaSamples; i++)
		{
			//
			// Calculate direction vector for this angle
			//
			hkQuaternion q; q.setAxisAngle(zAxis, hkSimdReal::fromInt32(i) * invThetaSamples);
			hkVector4 direction;
			direction._setRotatedDir(q, xAxis);

			hkSimdReal axisFrac = hkSimdReal::fromInt32(j) * invHeightSamples;

			hkSimdReal s = (hkSimdReal::getConstant<HK_QUADREAL_1>() - axisFrac) * sMin + axisFrac * sMax;

			hkVector4 coneZ;
			coneZ.setAddMul(localSmall, zAxis, s);

			hkSimdReal rad = (hkSimdReal::getConstant<HK_QUADREAL_1>() - axisFrac) * rMin + axisFrac * rMax;

			vert.setAddMul(coneZ, direction, rad);
			vert._setTransformedPos(capsuleToLocal, vert);
			verts.pushBack(vert);
		}
	}

	//
	// GET SMALL SPHERE VERTICES
	//
	for (int i = 0; i < phiSamples; i++)
	{
		hkSimdReal frac = hkSimdReal::fromInt32(i) * invPhiSamples;
		hkSimdReal angle = theta * (hkSimdReal::getConstant<HK_QUADREAL_1>() - frac) + hkSimdReal::getConstant<HK_QUADREAL_PI_HALF>() * frac;

		hkQuaternion qBottom; qBottom.setAxisAngle(yAxis, angle);
		hkVector4 bottomElevation;
		bottomElevation._setRotatedDir(qBottom, xAxis);

		for (int j = 0; j < thetaSamples; j++)
		{
			hkQuaternion rotationBottom; rotationBottom.setAxisAngle(zAxis, hkSimdReal::fromInt32(j) * invThetaSamples);
			hkVector4 bottomDirection;
			bottomDirection._setRotatedDir(rotationBottom, bottomElevation);

			vert.setAddMul(localSmall, bottomDirection, smallRadius);
			vert._setTransformedPos(capsuleToLocal, vert);
			verts.pushBack(vert);
		}
	}

	vert.setMul(zAxis, -(height * hkSimdReal::getConstant<HK_QUADREAL_INV_2>() + smallRadius));
	vert._setTransformedPos(capsuleToLocal, vert);

	// Push back bottom vertex
	verts.pushBack(vert);

	{
		for (int vi = 0; vi < verts.getSize(); ++vi)
		{
			verts[vi]._setTransformedPos(transform, verts[vi]);
		}
	}
	//
	// CONSTRUCT FACE DATA
	//

	// Num. samples AROUND axis is thetaSamples.
	// First off, we have thetaSamples worth of faces connected to the top
	hkGeometry::Triangle tr;
	hkArray<hkGeometry::Triangle> tris;
	tr.m_material = -1;

	int currentBaseIndex = 1;
	for (int i = 0; i < thetaSamples; i++)
	{
		tr.m_a = 0;
		tr.m_b = currentBaseIndex + i;
		tr.m_c = currentBaseIndex + (i + 1) % (thetaSamples);
		tris.pushBack(tr);
	}

	// Next we have phi-1 + height + phi-1 lots of thetaSamples*2 worth of faces connected to the previous row
	for (int j = 0; j < 2 * (phiSamples - 1) + heightSamples; j++)
	{
		for (int i = 0; i < thetaSamples; i++)
		{
			tr.m_a = currentBaseIndex + i;
			tr.m_b = currentBaseIndex + thetaSamples + i;
			tr.m_c = currentBaseIndex + thetaSamples + (i + 1) % (thetaSamples);
			tris.pushBack(tr);

			tr.m_b = currentBaseIndex + i;
			tr.m_a = currentBaseIndex + (i + 1) % (thetaSamples);
			tr.m_c = currentBaseIndex + thetaSamples + (i + 1) % (thetaSamples);
			tris.pushBack(tr);
		}
		currentBaseIndex += thetaSamples;
	}

	// Finally, we have thetaSamples worth of faces connected to the bottom
	for (int i = 0; i < thetaSamples; i++)
	{
		tr.m_b = currentBaseIndex + i;
		tr.m_a = currentBaseIndex + (i + 1) % (thetaSamples);
		tr.m_c = currentBaseIndex + thetaSamples;
		tris.pushBack(tr);
	}

	hkArray_hkVector4f_hkContainerHeapAllocator_swap(&geometryOut.m_vertices, verts);
	hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_swap(&geometryOut.m_triangles, tris);
}
}   // namespace ns_hkGeometryUtils_createTaperedCapsuleGeometry
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141834580  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:121
namespace ns_hkGeometryUtils_Node_ctor {
// A node of the geometry graph: its vertex and its outgoing edges. The copy constructor starts with an empty edge
// array and copies the vertex index and the edges (each edge with its own copy constructor and assignment).

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            Edge(const Edge& other);
            Edge& operator=(const Edge& other);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, ContainerHeap> m_triangles;
            hkArray<hkUint32, ContainerHeap> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };

        Node(const Node& other);
        Node& operator=(const Node& other);

        hkUint32 m_vertexIndex;
        hkArray<Edge, ContainerHeap> m_edges;
    };
};

// src: PC_PDB_2019 0x141834580
hkGeometryUtils::Node::Node(const Node& other)
{
    m_vertexIndex = other.m_vertexIndex;
    m_edges = other.m_edges;
}
}   // namespace ns_hkGeometryUtils_Node_ctor

// @f4 0x141834740  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:127
namespace ns_hkGeometryUtils_Node_operator_assign {
// A node of the geometry graph: its vertex and its outgoing edges. Assignment copies the vertex index and the edge
// array (edges are copied with their own copy constructor and assignment).

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            Edge(const Edge& other);
            Edge& operator=(const Edge& other);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, ContainerHeap> m_triangles;
            hkArray<hkUint32, ContainerHeap> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };

        Node& operator=(const Node& other);

        hkUint32 m_vertexIndex;
        hkArray<Edge, ContainerHeap> m_edges;
    };
};

// src: PC_PDB_2019 0x141834740
hkGeometryUtils::Node& hkGeometryUtils::Node::operator=(const Node& other)
{
    m_vertexIndex = other.m_vertexIndex;
    m_edges = other.m_edges;
    return *this;
}
}   // namespace ns_hkGeometryUtils_Node_operator_assign

// @f4 0x141834f50  Havok/common/geometryutilities/misc/hkGeometryUtils.cpp:214
namespace ns_hkGeometryUtils_Node_addEdge {
// Recording a triangle edge at a geometry graph node: an existing edge to the same endpoint gets the triangle added
// and its winding/manifold flags updated; otherwise a new edge is created for it.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            Edge(hkUint32 endpointIndex, const Triangle& triangle, hkUint32 triangleIndex);
            Edge(const Edge& other);
            Edge& operator=(const Edge& other);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, ContainerHeap> m_triangles;
            hkArray<hkUint32, ContainerHeap> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };

        Edge* findEdge(hkUint32 endpointIndex);
        void addEdge(hkUint32 endpointIndex, const Triangle& triangle, hkUint32 triangleIndex, bool incoming);

        hkUint32 m_vertexIndex;
        hkArray<Edge, ContainerHeap> m_edges;
    };
};

// src: PC_PDB_2019 0x141834f50
void hkGeometryUtils::Node::addEdge(hkUint32 endpointIndex, const Triangle& triangle, hkUint32 triangleIndex, bool incoming)
{
    Edge* edge = findEdge(endpointIndex);
    if (edge)
    {
        if (incoming)
            edge->m_numIncoming++;
        else
            edge->m_numOutgoing++;
        if (edge->m_numIncoming > 1 || edge->m_numOutgoing > 1)
            edge->m_inconsistentWinding = true;
        edge->m_triangleIndices.pushBack(triangleIndex);
        edge->m_triangles.pushBack(triangle);
        if (edge->m_triangleIndices.getSize() > 2)
            edge->m_nonManifold = true;
    }
    else
    {
        Edge e(endpointIndex, triangle, triangleIndex);
        if (incoming)
            e.m_numIncoming++;
        else
            e.m_numOutgoing++;
        m_edges.pushBack(e);
    }
}
}   // namespace ns_hkGeometryUtils_Node_addEdge

// @f4 0x1418357d0  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkGeometryUtils_Node_Edge {


struct hkGeometryUtils {
    struct Node {
        struct Triangle;
        struct Edge {
            Edge(Edge const& other);
            uint32_t m_endpointIndex;
            hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
            hkArray<uint32_t, hkContainerHeapAllocator> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
};

namespace hkTrait {
template <int V>
struct TraitBool {};
}

struct hkArrayUtil {
    template <typename T>
    static void constructWithArray(T* t, int n, T const* tcopy, hkTrait::TraitBool<0> formal);
};

// src: PC_PDB_2019 0x1418357d0
template <>
void hkArrayUtil::constructWithArray<hkGeometryUtils::Node::Edge>(hkGeometryUtils::Node::Edge* t, int n,
                                                                  hkGeometryUtils::Node::Edge const* tcopy,
                                                                  hkTrait::TraitBool<0> formal)
{
    for (int i = 0; i < n; ++i) {
        ::new (&t[i]) hkGeometryUtils::Node::Edge(tcopy[i]);
    }
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkGeometryUtils_Node_Edge

// @f4 0x141836c40  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_clearAndDeallocate {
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
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
namespace hkGeometryUtils {
struct Node {
    struct Triangle { uint64_t a, b, c; };
    struct Edge {
        uint64_t m_key;                                            // 00
        hkArray<Triangle, hkContainerHeapAllocator> m_triangles;   // 08
        hkArray<int, hkContainerHeapAllocator> m_triangleIndices;  // 18
        uint64_t m_unk28, m_unk30;
    };
};
}
typedef hkGeometryUtils::Node::Edge GEdge;

// src: PC_PDB_2019 0x141836c40
template <>
void hkArrayBase<GEdge>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    destruct(m_data, m_size);
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(GEdge));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_clearAndDeallocate

// @f4 0x1418372b0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x1418372b0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1418372b0
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};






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
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        // A 24-byte record (its type does not appear in this function's name).
        struct EdgeEntry
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
        };

        struct Edge
        {
            unsigned int                                m_a;
            unsigned int                                m_b;
            hkArray<EdgeEntry, hkContainerHeapAllocator> m_entries;
            hkArray<int, hkContainerHeapAllocator>       m_indices;
            uint64_t                                    unk28;
            uint64_t                                    unk30;
        };
    };
};

template void hkArrayBase<hkGeometryUtils::Node::Edge>::clear();
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_clear
