// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkcdRay.h"
#include "shared/hknpQueryFilterData.h"
#include "shared/hkBitFieldStorage.h"
#include "shared/hkBitFieldBase.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/hknpCollisionQueryContext.h"
#include "shared/hkFixedInplaceArray.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpShapeKeyMask.h"

// @f4 0x1415807a0  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape.cpp:900
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpCompressedMeshShapeUtil_getClosestPointsToConvex {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpShapeTagCodec;
struct hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryContext {
  hknpCollisionQueryDispatcherBase* m_dispatcher;
  hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpShape : public hkReferencedObject {
public:
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  virtual int getType() const;
  virtual int calcSize() const;
  virtual void calcAabb(const hkTransformf &, hkAabb &) const;
};
class hknpConvexShape : public hknpShape {};
struct hknpClosestPointsQuery {
  char m_collisionQuery[32];
  const hknpShape *m_shape;
};
struct hknpShapeQueryInfo {
  const hknpBody* m_body;
  const hknpShape *m_rootShape, *m_parentShape;
  hkUint64 m_shapeKeyPath;
  const hkTransformf *m_shapeToWorld;
  const hknpShapeKeyMask *m_shapeKeyMask;
  float m_shapeConvexRadius;
  unsigned m_shapeIsScaled, m_shapeScaleMode;
  hkVector4f m_shapeScale, m_shapeScaleOffset;
  __forceinline void setTransformWithScale(const hkTransformf &source,
                                        hkTransformf &result) const {
    result.getRotation().getColumn<0>().setMul(source.getColumn<0>(),
                                               m_shapeScale.getComponent<0>());
    result.getRotation().getColumn<1>().setMul(source.getColumn<1>(),
                                               m_shapeScale.getComponent<1>());
    result.getRotation().getColumn<2>().setMul(source.getColumn<2>(),
                                               m_shapeScale.getComponent<2>());
    result.getTranslation().setAdd(source.getTranslation(), m_shapeScaleOffset);
  }
};
struct hknpCompressedMeshShapeTree {
  void *m_nodes;
  int m_numNodes, m_nodeCapacity;
  hkAabb m_domain;
  int m_numPrimitiveKeys, m_bitsPerKey;
  char m_sectionsAndVertices[0xa0 - 0x38];
};
class hkcdSimdTree : public hkBaseObject {
public:
  struct Node {
    hkVector4f m_bounds[6];
    hkIntVector m_data;
  };
  hkArray<Node> m_nodes;
  template <class Query>
  void closestFromAabb(const hkAabb &, const hkSimdFloat32 &, Query &,
                       unsigned) const;
};
class hknpCompressedMeshShapeData : public hkReferencedObject {
public:
  hknpCompressedMeshShapeTree m_meshTree;
  hkcdSimdTree m_simdTree;
};
class hknpCompressedMeshShape : public hknpShape {
public:
  char m_compositeShapeData[0x60 - sizeof(hknpShape)];
  const hknpCompressedMeshShapeData *m_data;
};
class hknpCollisionQueryCollector {
public:
  void *m_virtualTable;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64;
namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  __m128 m_sharedParms[2], m_packedParms[2];
  const hknpCompressedMeshShapeTree *m_mesh;
  const void *m_section, *m_primitives, *m_packedVertices, *m_sharedVertices,
      *m_sharedVerticesIndex, *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  void initialize(const hknpCompressedMeshShapeTree &tree) {

    m_sharedParms[0] = _mm_setzero_ps();
    m_sharedParms[1] = _mm_setzero_ps();
    m_packedParms[0] = _mm_setzero_ps();
    m_packedParms[1] = _mm_setzero_ps();
    m_mesh = &tree;
    m_section = 0;
    m_primitives = 0;
    m_packedVertices = 0;
    m_sharedVertices = 0;
    m_sharedVerticesIndex = 0;
    m_primitiveDataRuns = 0;
    m_firstSharedIndex = 0;

    m_sectionIndex = -1;
    m_nodeSectionIndex = -1;
    m_sharedParms[1] = _mm_sub_ps(m_mesh->m_domain.m_max.m_quad,
                                  m_mesh->m_domain.m_min.m_quad);
    m_sharedParms[0] = m_mesh->m_domain.m_min.m_quad;
    m_sharedParms[1] = _mm_mul_ps(m_sharedParms[1], hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64.m_quad);
  }
};
struct BaseUnaryQuery {
  Decoder m_decoder;
  int m_bitsShift;
  const hknpShapeKeyMask *m_mask;
};
struct GetClosestPointsToConvexQueryBase : BaseUnaryQuery {
  hknpCollisionQueryContext *m_queryContext;
  const hknpClosestPointsQuery *m_query;
  const hknpConvexShape *m_queryShape;
  const hknpShapeQueryInfo *m_queryShapeInfo;
  const hknpCompressedMeshShape *m_targetShape;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpShapeTagCodec *m_shapeTagCodec;
  const hknpQueryFilterData *m_targetShapeFilterData;
  hkTransformf m_queryToTarget;
  bool m_queryAndTargetSwapped, m_isQueryShapePoint;
  hknpCollisionQueryCollector *m_collector;
};
struct GetClosestPointsToConvexQueryUnscaled
    : GetClosestPointsToConvexQueryBase {};
struct GetClosestPointsToConvexQueryScaled : GetClosestPointsToConvexQueryBase {
  hkTransformf m_targetToWorldWithScale;
  hkAabb m_queryAabb;
  int m_selectResult;
};
} // namespace hknpCompressedMeshShapeInternals
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
namespace hkcdStaticTree {
class DynamicStorage5;
template <class Storage> struct Tree {
  struct Slot {
    hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
    hkAabb m_aabb;
    int m_index;
  };
};
} // namespace hkcdStaticTree
namespace hkcdTreeQueriesStacks {
template <int N, class Slot> struct Dynamic {
  hkLocalArray<Slot> m_stack;
  Dynamic() : m_stack(N) {}
  __forceinline ~Dynamic() {}
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class Stack, int Capacity, int Options>
struct hkcdTreeQueries {
  template <class Tree, class Query>
  static hkSimdFloat32 closest(const Tree &, const hkAabb &, Query &,
                               const hkSimdFloat32 &);
  template <class Tree, class StackType, class Query>
  static void unary(const Tree &, StackType &, Query &);
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
using namespace hknpCompressedMeshShapeInternals;
class hknpCompressedMeshShapeUtil {
public:
  static void getClosestPointsToConvex(
      hknpCollisionQueryContext *, const hknpClosestPointsQuery &,
      const hknpShapeQueryInfo &, const hknpCompressedMeshShape *,
      const hknpQueryFilterData &, const hknpShapeQueryInfo &,
      const hkTransformf &, bool, hknpCollisionQueryCollector *);
};
// src: PC_PDB_2019 0x1415807a0
void hknpCompressedMeshShapeUtil::getClosestPointsToConvex(
    hknpCollisionQueryContext *queryContext,
    const hknpClosestPointsQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo,
    const hknpCompressedMeshShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData,
    const hknpShapeQueryInfo &targetShapeInfo,
    const hkTransformf &queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector *collector) {
  const hknpConvexShape *convexQueryShape =
      query.m_shape->m_flags & 1
          ? static_cast<const hknpConvexShape *>(query.m_shape)
          : 0;
  const hknpCompressedMeshShapeTree &smt = targetShape->m_data->m_meshTree;
  if (!targetShapeInfo.m_shapeIsScaled) {
    hkAabb aabb;
    {
      hkTransformf transform;
      queryShapeInfo.setTransformWithScale(queryToTarget, transform);
      query.m_shape->calcAabb(transform, aabb);
    }
    GetClosestPointsToConvexQueryUnscaled cmsQuery;
    cmsQuery.m_decoder.initialize(smt);
    cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
    cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShape = convexQueryShape;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_targetShape = targetShape;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_shapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_queryToTarget = queryToTarget;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    cmsQuery.m_isQueryShapePoint =
        targetShape->m_convexRadius == 0 &&
        aabb.m_min.equal(aabb.m_max)
            .allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
    hkSimdFloat32 threshold = collector->m_earlyOutThreshold;
    const hkcdSimdTree::Node *nodes =
        targetShape->m_data->m_simdTree.m_nodes.begin();
    hkSimdFloat32 maxDistSquared = threshold * threshold;
    if (nodes[1].m_bounds[0].lessEqual(nodes[1].m_bounds[1]).anyIsSet())
      targetShape->m_data->m_simdTree.closestFromAabb(aabb, maxDistSquared,
                                                      cmsQuery, 1);
    else
      MeshQueries::closest(smt, aabb, cmsQuery, maxDistSquared);
  } else {
    GetClosestPointsToConvexQueryScaled cmsQuery;
    cmsQuery.m_decoder.initialize(smt);
    cmsQuery.m_bitsShift = 32 - smt.m_bitsPerKey;
    cmsQuery.m_mask = targetShapeInfo.m_shapeKeyMask;
    cmsQuery.m_queryContext = queryContext;
    cmsQuery.m_query = &query;
    cmsQuery.m_queryShape = convexQueryShape;
    cmsQuery.m_queryShapeInfo = &queryShapeInfo;
    cmsQuery.m_targetShape = targetShape;
    cmsQuery.m_targetShapeInfo = &targetShapeInfo;
    cmsQuery.m_shapeTagCodec = queryContext->m_shapeTagCodec;
    cmsQuery.m_targetShapeFilterData = &targetShapeFilterData;
    cmsQuery.m_queryToTarget = queryToTarget;
    cmsQuery.m_queryAndTargetSwapped = queryAndTargetSwapped;
    cmsQuery.m_collector = collector;
    cmsQuery.m_isQueryShapePoint = false;
    hkTransformf queryToWorld;
    queryShapeInfo.setTransformWithScale(*queryShapeInfo.m_shapeToWorld,
                                      queryToWorld);
    query.m_shape->calcAabb(queryToWorld, cmsQuery.m_queryAabb);
    targetShapeInfo.setTransformWithScale(*targetShapeInfo.m_shapeToWorld,
                                       cmsQuery.m_targetToWorldWithScale);
    hkcdTreeQueriesStacks::Dynamic<
        64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>
        stack;
    MeshQueries::unary(smt, stack, cmsQuery);
  }
}
}   // namespace ns_hknpCompressedMeshShapeUtil_getClosestPointsToConvex
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14158ebd0  Havok/geometry/internal/datastructures/staticmeshtree/hkcdstaticmeshtreebuilder.inl:402
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdStaticMeshTree_Utilities_buildStep3 {
// Q14: the game's Havok library was built with this switch, kept for the bytes; 15374 B with it (exact), 15374 B without it with 4445 bytes differing
#define HK_DISABLE_MATH_CONSTRUCTORS



// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
class hkBitField : public hkBitFieldBase< hkBitFieldStorage< hkArray<hkUint32> > > {};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkFixedInplaceArray.h
template <typename T, int Capacity>
class hkFixedInplaceArray
{
public:
	hkFixedInplaceArray() : m_size(0) {}

	int getSize() const { return m_size; }
	void clear() { m_size = 0; }
	T* begin() { return m_data; }
	void append(const T* items, int count) { while (count--) pushBack(*items++); }
	void setSize(int size) { m_size = size; }
	T& expandOne() { return m_data[m_size++]; }
	T& operator[](int i) { return m_data[i]; }
	void pushBack(const T& e) { expandOne() = e; }

	T m_data[Capacity];
	int m_size;
};

namespace hkAlgorithm
{
	// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
	template <typename T, typename L>
	void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

	// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl
	template <typename T, typename L>
	inline void quickSort(T* pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			int low = 0;
			int high = iSize - 1;
			quickSortRecursive(pArr, low, high, cmpLess);
		}
	}
}

// src: Havok 2014.1.0 SDK, Common/GeometryUtilities/Misc/hkGeometryUtils.h
class hkGeometryUtils
{
public:
	struct IVertices
	{
		virtual ~IVertices() {}
		virtual int getNumVertices() const = 0;
		virtual void getVertex(int index, hkVector4& vertexOut) const = 0;
		virtual bool isWeldingAllowed(int vertexA, int vertexB) const;
	};

};

namespace hkcdDynamicTree
{
	// src: PDB 1.10.155 (class and members)
	template <typename IndexT>
	struct CodecRaw
	{
		// The library marks its plain data types with this member; hkArray then constructs and destroys nothing.
		// Q14: kept for the bytes; 15374 B with the 9 declarations in this file (exact), 15390 B without them with 6522 bytes differing
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		typedef IndexT Index;

		void getAabb(hkAabb& aabb) const { aabb = m_aabb; }
		void setAabb(const hkAabb& aabb) { m_aabb = aabb; }
		Index getChild(int index) const { return m_children[index]; }
		void setChild(int index, Index value) { m_children[index] = value; }
		Index getData() const { return getChild(1); }
		template <typename T>
		void setData(T data) { setChild(1, (Index)data); }
		Index getParent() const { return m_parent; }
		hkBool32 isInternal() const { return (hkBool32)m_children[0]; }

		hkAabb m_aabb;
		Index m_parent;
		Index m_children[2];
	};

	// src: PDB 1.10.155 (class and members)
	struct CodecRawUlong : public CodecRaw<hkUlong> {};

	// src: PDB 1.10.155 (class and members)
	struct AnisotropicMetric
	{
		// src: PDB 1.10.155 (class and members)
		struct MetricData
		{
			hkVector4 m_center;
			hkVector4 m_extent;
		};

	};

	// src: PDB 1.10.155 (class and members)
	template <int StorageKind, typename MetricT, typename CodecT>
	struct DynamicStorage : public MetricT
	{
		typedef CodecT Node;
		typedef typename CodecT::Index Index;

		Node* getNodesBuffer() { return m_nodes.begin(); }
		const Node* getNodesBuffer() const { return m_nodes.begin(); }

		hkResult reserveLeaves(int count) { return reserveNodes(count * 2); }
		hkResult reserveNodes(int numNodes);

		hkArray<Node> m_nodes;
		Index m_firstFree;
	};

	// Q14: the body is kept for the bytes, because from it the compiler knows that the call does not keep the address of the result; 15374 B with it (exact), 15406 B with the declaration alone with 11254 bytes differing
	template <int StorageKind, typename MetricT, typename CodecT>
	hkResult DynamicStorage<StorageKind, MetricT, CodecT>::reserveNodes(int numNodes)
	{
		if (numNodes)
		{
			hkResult reserved;
			const int firstNew = hkMath::max2(1, m_nodes.getSize());
			if (StorageKind) reserved = m_nodes.reserveExactly(m_nodes.getSize() + numNodes);
			else reserved = m_nodes.reserve(m_nodes.getSize() + numNodes + 1);
			if (reserved != HK_SUCCESS) return HK_FAILURE;

			const int prevSize = m_nodes.getSize();
			m_nodes.expandBy(m_nodes.getCapacity() - m_nodes.getSize());
			hkString::memSet(m_nodes.begin() + prevSize, 0, (m_nodes.getSize() - prevSize) * sizeof(Node));
			for (int i = firstNew, last = m_nodes.getSize() - 1; i <= last; ++i)
			{
				reinterpret_cast<Index&>(m_nodes[i]) = i < last ? Index(i + 1) : m_firstFree;
			}
			m_firstFree = firstNew;
		}
		return HK_SUCCESS;
	}

	// src: PDB 1.10.155 (class and members)
	template <typename CodecT>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CodecT> {};

	// src: PDB 1.10.155 (class and members)
	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong> {};

	// src: PDB 1.10.155 (class and members)
	template <typename StorageT>
	struct Tree : public StorageT
	{
		typedef typename StorageT::Node Node;
		typedef typename StorageT::Index Index;

		void detachBranch(Index node, Index data, Tree& branch);

		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 15278 B with plain inline with 14432 bytes differing
		__forceinline void refitUpdate(Index leaf, const hkAabb& aabb)
		{
			Node* node = getNode(leaf);
			node->setAabb(aabb);
			Index parent = node->getParent();
			while (parent)
			{
				node = getNode(parent);
				hkAabb parentAabb; node->getAabb(parentAabb);
				if (parentAabb.notContains(aabb))
				{
					parentAabb.includeAabb(aabb);
					node->setAabb(parentAabb);
					parent = node->getParent();
				}
				else break;
			}
		}

		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 14933 B with plain inline with 14275 bytes differing
		template <typename CollectorT>
		__forceinline void collectLeavesWithCollector(Index node, CollectorT& collector) const
		{
			if (node)
			{
				if (getNode(node, false)->isInternal())
				{
					const Index parent = node;
					for (node = getNode(node, false)->getChild(0); node; node = nextLeftNode(node, parent))
					{
						if (!getNode(node, false)->isInternal()) collector.append(this, node);
					}
				}
				else
				{
					collector.append(this, node);
				}
			}
		}

		const Node* getNode(Index node, bool useCache) const { return this->getNodesBuffer() + node; }
		Node* getNode(Index node) { return this->getNodesBuffer() + node; }

		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 14990 B with plain inline with 14401 bytes differing
		__forceinline int countLeaves(Index node) const
		{
			int count = 0;
			if (node)
			{
				if (getNode(node, false)->isInternal())
				{
					const Index parent = node;
					for (node = getNode(node, false)->getChild(0); node; node = nextLeftNode(node, parent))
					{
						count += getNode(node, false)->isInternal() ? 0 : 1;
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		Index nextLeftNode(Index node, Index root) const
		{
			if (node)
			{
				if (getNode(node, false)->isInternal())
				{
					return getNode(node, false)->getChild(0);
				}
				else
				{
					return nextRightNode(node, root);
				}
			}
			return 0;
		}

		Index nextRightNode(Index node, Index root) const
		{
			if (node)
			{
				Index parent = getNode(node, false)->getParent();
				while (parent != root && internalIndex(parent, node))
				{
					node = parent;
					parent = getNode(node, false)->getParent();
				}
				Index rightNode = parent ? getNode(parent, false)->getChild(1) : node;
				if (parent != root || rightNode != node)
				{
					return rightNode;
				}
			}
			return 0;
		}

		int internalIndex(Index node, Index child) const
		{
			return getNode(node, false)->getChild(1) == child ? 1 : 0;
		}

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};
}

namespace hkcdStaticTree
{
	// src: PDB 1.10.155 (class and members)
	struct Codec3Axis
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		static void unpack(const hkAabb& parentAabb, const Codec3Axis& child, hkAabb& childAabb);

		hkUint8 m_xyz[3];
	};

	// src: PDB 1.10.155 (class and members)
	struct Codec3Axis4 : public Codec3Axis
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkBool32 isInternal() const { return m_data & 1; }
		int getDelta() const { return m_data & 0xfe; }
		void setData(int data) { m_data = (hkUint8)(data << 1); }
		int getData() const { return m_data >> 1; }

		hkUint8 m_data;
	};

	// src: PDB 1.10.155 (class and members)
	struct Codec3Axis5 : public Codec3Axis
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkBool32 isInternal() const { return m_hiData & 0x80; }
		int getData() const { return (m_hiData << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename CodecT>
	struct DynamicStorage
	{
		typedef CodecT Node;

		int getNumNodes() const { return m_nodes.getSize(); }
		const Node* getNode(int index, bool useCache) const { return &m_nodes[index]; }

		hkArray<CodecT> m_nodes;
	};

	// src: PDB 1.10.155 (class and members)
	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	public:
		DynamicStorage4() {}
	};

	// src: PDB 1.10.155 (class and members)
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	// src: PDB 1.10.155 (class and members)
	template <typename StorageT>
	struct Tree : public StorageT
	{
		typedef typename StorageT::Node Node;

		Tree() { m_domain.setEmpty(); }
		~Tree() {}
		int findLeafByValue(int value) const
		{
			for (int i = 0, n = this->getNumNodes(); i < n; ++i)
			{
				const Node* p = this->getNode(i, false);
				if (!p->isInternal())
				{
					if (value == p->getData()) return i;
				}
			}
			return -1;
		}

		int getRoot() const { return 0; }
		void getDomain(hkAabb& aabbOut) const { aabbOut = m_domain; }
		void getNodeAabb(int node, hkAabb& aabb) const;
		template <typename DynamicTreeT>
		void convertFromDynamicTree(const DynamicTreeT& source);

		hkAabb m_domain;
	};

	// src: PC_PDB_2019 0x1415e6460
	// Q14: the body is kept for the bytes, because from it the compiler knows that the call does not keep the address of the box; 15374 B with it (exact), 15406 B with the declaration alone with 11406 bytes differing
	template <typename StorageT>
	void Tree<StorageT>::getNodeAabb(int node, hkAabb& aabb) const
	{
		int currentNode = getRoot();
		hkAabb currentAabb; getDomain(currentAabb);
		while (currentNode != node)
		{
			const Node* parentNode = this->getNode(currentNode, false);
			const int childrenIndex[2] = { currentNode + 1, currentNode + parentNode->getDelta() };
			const int child = childrenIndex[node >= childrenIndex[1] ? 1 : 0];
			hkAabb childAabb; Codec3Axis::unpack(currentAabb, *this->getNode(child, false), childAabb);
			currentAabb = childAabb;
			currentNode = child;
		}
		aabb = currentAabb;
	}
}

// The inverse of the largest value of each axis, { 1 / MASK_X, 1 / MASK_Y, 1 / MASK_Z, 1 }, for the codecs with 64, 32 and 16 bits.
extern hkVector4 hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64[3];

// src: PDB 1.10.155 (class and members)
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// src: PDB 1.10.155 (class and members)
	enum CompressionMode { CM_GLOBAL = 0, CM_LOCAL_4 = 1, CM_LOCAL_2 = 2, CM_AUTO = 3 };

	// src: PDB 1.10.155 (class and members)
	struct Primitive
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		enum Type { INVALID = 0, TRIANGLE = 1, QUAD = 2, CUSTOM = 3 };

		hkUint8 m_indices[4];
	};

	// src: PDB 1.10.155 (class and members)
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		enum Flags { SF_REQUIRE_TREE = 1 };

		// Q14: the class's own operator delete, kept for the bytes; 15374 B with it (exact), 15374 B without it with 13 bytes differing
		static void operator delete(void* p, hk_size_t nbytes)
		{
			if (p)
			{
				hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Section));
			}
		}

		Section() {}

		struct SharedVertices
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

			void setFirstShared(hkUint32 value) { m_data = (value << 8) | (m_data & 0xff); }
			void setFirstLocal(hkUint32 value) { m_data = (m_data & ~0xffu) | value; }

			hkUint32 m_data;
		};

		struct Primitives
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

			hkUint32 getFirst() const { return m_data >> 8; }
			void setFirst(hkUint32 value) { m_data = (value << 8) | (m_data & 0xff); }
			hkUint32 getCount() const { return m_data & 0xff; }
			void setCount(hkUint32 value) { m_data = (m_data & ~0xffu) | value; }

			hkUint32 m_data;
		};

		struct DataRuns
		{
			hkUint32 getFirst() const { return m_data >> 8; }
			void setFirst(hkUint32 value) { m_data = (value << 8) | (m_data & 0xff); }
			hkUint32 getCount() const { return m_data & 0xff; }
			void setCount(hkUint32 value) { m_data = (m_data & ~0xffu) | value; }

			hkUint32 m_data;
		};

		hkReal m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	// src: PDB 1.10.155 (class and members)
	struct BuildConfig
	{
		enum Vrp { VRP_EMBED_ADAPTIVE = 0, VRP_EMBED_GLOBAL = 1, VRP_EXTERN = 2 };
		enum Pbd { PBD_IGNORE = 0, PBD_MARK = 1, PBD_REMOVE = 2 };

		hkBool m_globalOptimizations;
		hkBool m_compactData;
		hkBool m_forceConvexQuads;
		hkBool m_preserveVertexOrder;
		hkBool m_vertexHasFlags;
		int m_balanceThreshold;
		Vrp m_vrp;
		Pbd m_pbd;
		int m_verbosity;
		hkBool m_weldVertices;
		hkReal m_weldTolerance;
		hkReal m_convexRadius;
		hkReal m_degenerateTolerance;
		hkReal m_maxCompressionError;
	};

	// src: PDB 1.10.155 (class and members)
	struct BuildMapping
	{
		hkArray<hkUint32> m_triangleIndexToKey;
		hkArray<hkUint32> m_customIndexToKey;
		hkArray<hkUint8> m_triangleVertexRotations;
	};

	// src: PDB 1.10.155 (class and members)
	struct BuildCustomInfos
	{
		BuildCustomInfos() : m_numVertices(0), m_customType(0), m_layerData(0), m_maxError(3.40282e+38f), m_compression(CM_LOCAL_4)
		{
			m_aabb.setEmpty();
		}

		hkAabb m_aabb;
		int m_numVertices;
		int m_customType;
		hkUint8 m_layerData;
		hkFixedInplaceArray<hkUint16, 3> m_tags;
		hkReal m_maxError;
		CompressionMode m_compression;
	};

	// src: PDB 1.10.155 (class and members)
	struct CodecParameters
	{
		CodecParameters() { m_origin.setZero(); m_scale.setZero(); }

		void load(const hkReal data[6]) { m_origin.load<4, HK_IO_NATIVE_ALIGNED>(data); m_scale.load<3, HK_IO_NATIVE_ALIGNED>(data + 3); m_scale.zeroComponent<3>(); }
		void store(hkReal data[6]) const { m_origin.store<4, HK_IO_NATIVE_ALIGNED>(data); m_scale.store<3, HK_IO_NATIVE_ALIGNED>(data + 3); }

		hkVector4 m_origin;
		hkVector4 m_scale;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename T, int BitsX, int BitsY>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BitsX - BitsY,
			SHIFT_Z = BitsX + BitsY,
			MASK_X = (1 << BitsX) - 1,
			MASK_Y = (1 << BitsY) - 1,
			MASK_Z = (1 << BITS_Z) - 1,
			SCALE_ROW = sizeof(T) == 8 ? 0 : sizeof(T) == 4 ? 1 : 2
		};

		static void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			hkVector4 bitScales = hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint64[SCALE_ROW];
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_origin = aabb.m_min;
			config.m_scale.mul(bitScales);
		}

		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 13885 B with plain inline with 13249 bytes differing
		static __forceinline void encode(const hkAabb& aabb, const hkVector4& vertex, T& output)
		{
			hkVector4 delta; delta.setSub(aabb.m_max, aabb.m_min); delta.setMax(delta, hkVector4::getConstant<HK_QUADREAL_0>());
			hkVector4 invDelta; invDelta.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(delta);
			hkVector4 offset; offset.setSub(vertex, aabb.m_min);
			hkVector4 fractions; fractions.setMul(offset, invDelta); fractions.setClampedZeroOne(fractions);
			const T x = T(fractions(0) * hkReal(MASK_X) + 0.5f);
			const T y = T(fractions(1) * hkReal(MASK_Y) + 0.5f);
			const T z = T(fractions(2) * hkReal(MASK_Z) + 0.5f);
			const T packed = (z << SHIFT_Z) | (y << BitsX) | x;
			output = packed;
		}

		static void decode(const CodecParameters& config, const T& vertex, hkVector4& output)
		{
			__declspec(align(16)) static const hkUint32 s_maskX[4] = { MASK_X, 0, 0, 0 };
			__declspec(align(16)) static const hkUint32 s_maskY[4] = { 0, MASK_Y, 0, 0 };
			__declspec(align(16)) static const hkUint32 s_maskZ[4] = { 0, 0, MASK_Z, 0 };
			hkVector4 unpacked;
			if (sizeof(T) == 4)
			{
				hkIntVector a; a.load<1>((const hkUint32*)&vertex);
				hkIntVector x, y, z;
				z.setShiftRight32<SHIFT_Z % 32>(a); z.setBroadcast<0>(z); z.setAnd(z, (const hkIntVector&)s_maskZ);
				y.setShiftRight32<BitsX>(a); y.setBroadcast<0>(y); y.setAnd(y, (const hkIntVector&)s_maskY);
				x.setAnd(a, (const hkIntVector&)s_maskX);
				hkIntVector i; i.setOr(x, z); i.setOr(i, y);
				i.convertS32ToF32(unpacked);
			}
			else if (sizeof(T) == 8)
			{
				hkIntVector a; a.load<2>((const hkUint32*)&vertex);
				hkIntVector x, y, z;
				y.setShiftRight128<BitsX / 8>(a);
				y.setShiftRight32<BitsX % 8>(y);
				y.setAnd(y, (const hkIntVector&)s_maskY);
				z.setShiftRight32<SHIFT_Z % 32>(a);
				z.setBroadcast<1>(z);
				z.setAnd(z, (const hkIntVector&)s_maskZ);
				x.setAnd(a, (const hkIntVector&)s_maskX);
				hkIntVector i; i.setOr(x, z); i.setOr(i, y);
				i.convertS32ToF32(unpacked);
			}
			else
			{
				hkIntVector i; i.set((int)(vertex & MASK_X), (int)((vertex >> BitsX) & MASK_Y), (int)((vertex >> SHIFT_Z) & MASK_Z), 0);
				i.convertS32ToF32(unpacked);
			}
			output.setAddMul(config.m_origin, unpacked, config.m_scale);
		}

		static void decode(const hkAabb& aabb, const T& vertex, hkVector4& output)
		{
			hkVector4 delta; delta.setSub(aabb.m_max, aabb.m_min);
			const int x = (int)(vertex & MASK_X);
			const int y = (int)((vertex >> BitsX) & MASK_Y);
			const int z = (int)((vertex >> SHIFT_Z) & MASK_Z);
			hkVector4 fractions; fractions.set(x / hkReal(MASK_X), y / hkReal(MASK_Y), z / hkReal(MASK_Z));
			output.setAddMul(aabb.m_min, fractions, delta);
		}

		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 15230 B with plain inline with 14264 bytes differing
		static __forceinline void roundTrip(const hkAabb& aabb, const hkVector4& vertexIn, hkVector4& vertexOut)
		{
			T packed;
			encode(aabb, vertexIn, packed);
			decode(aabb, packed, vertexOut);
		}
	};

	// src: PDB 1.10.155 (class and members)
	template <typename DataT>
	struct PrimitiveDataRunBase
	{
		const DataT& getValue() const { return m_value; }
		void setValue(const DataT& value) { m_value = value; }
		int getIndex() const { return m_index; }
		void setIndex(int index) { m_index = (hkUint8)index; }
		int getCount() const { return m_count; }
		void setCount(int count) { m_count = (hkUint8)count; }

		DataT m_value;
		hkUint8 m_index;
		hkUint8 m_count;
	};

	// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 15278 B with plain inline with 13998 bytes differing
	template <typename T, typename BlockT>
	static __forceinline void swapBlocks(BlockT* blocks, int numBlocks)
	{
		const int valuesPerBlock = sizeof(BlockT) / sizeof(T);
		for (int i = 0; i < numBlocks; ++i)
		{
			const BlockT original = blocks[i];
			const T* from = (const T*)&original;
			BlockT swapped = 0;
			T* to = (T*)&swapped;
			for (int j = 0; j < valuesPerBlock; ++j)
			{
				to[valuesPerBlock - j - 1] = from[j];
			}
			blocks[i] = swapped;
		}
	}

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section> m_sections;
	hkArray<Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

// src: PDB 1.10.155 (class and members)
struct hknpCompressedMeshShapeTreeDataRunData
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	hknpCompressedMeshShapeTreeDataRunData() {}
	hknpCompressedMeshShapeTreeDataRunData(hkUint16 data) : m_data(data) {}
	operator hkUint16() const { return m_data; }

	hkUint16 m_data;
};

// src: PDB 1.10.155 (class and members)
template <typename KeyT, typename SharedVertexT, int PrimitiveBits, int SectionBits>
struct hkcdStaticMeshTreeCommonConfig {};

// src: PDB 1.10.155 (class and members)
template <typename ConfigT, typename DataRunT>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	// src: PDB 1.10.155 (class and members)
	struct EdgeBase
	{
		int t() const { return m_t; }
		int s(int i) const { return (int(m_s) + i) % 3; }

		hkUint32 m_t : 30;
		hkUint32 m_s : 2;
	};

	// src: PDB 1.10.155 (class and members)
	struct Quad
	{
		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 13368 B with plain inline with 12953 bytes differing
		template <typename ProviderT>
		__forceinline int index(const ProviderT& provider, int i) const
		{
			switch (i)
			{
				case 0: return provider.getIndex(m_edges[0].t(), m_edges[0].s(1));
				case 1: return provider.getIndex(m_edges[0].t(), m_edges[0].s(2));
				case 2: return provider.getIndex(m_edges[1].t(), m_edges[1].s(1));
				case 3: return provider.getIndex(m_edges[1].t(), m_edges[1].s(2));
			}
			return -1;
		}

		EdgeBase m_edges[2];
		hkReal m_value;
	};

	// src: PDB 1.10.155 (class and members)
	struct DynamicTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>
	{
		DynamicTree();
		~DynamicTree();
	};

	template <typename ProviderT>
	struct BuildGeometryProvider;

	// src: PDB 1.10.155 (class and members)
	struct SubTree
	{
		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 14958 B with plain inline with 14409 bytes differing
		__forceinline SubTree(const DynamicTree& tree, hkUlong node, int layer)
			: m_node(node), m_layer(layer), m_numLeaves(tree.countLeaves(node)), m_numVertices(-1)
		{
		}

		template <typename ProviderT>
		int countVertices(const DynamicTree& tree, const ProviderT& provider, const hkArray<Quad>& quads) const;

		hkUlong m_node;
		int m_layer;
		int m_numLeaves;
		int m_numVertices;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename ProviderT>
	struct BuildGeometryProvider : public hkGeometryUtils::IVertices
	{
		int getNumTriangles() const { return m_provider.getNumTriangles(); }
		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 15421 B with plain inline with 14319 bytes differing
		__forceinline void getIndices(int ti, int* indices) const
		{
			m_provider.getIndices(ti, indices);
			indices[0] = m_vMap[indices[0]];
			indices[1] = m_vMap[indices[1]];
			indices[2] = m_vMap[indices[2]];
		}
		template <typename T>
		void getTriangleData(int ti, T& data) const { m_provider.getTriangleData(ti, data); }
		void getCustomPrimitiveInfos(int cpi, BuildCustomInfos& infos) const { m_provider.getCustomPrimitiveInfos(cpi, infos); }
		template <typename T>
		void getCustomPrimitiveData(int cpi, T& data) const { m_provider.getCustomPrimitiveData(cpi, data); }
		void getCustomPrimitiveVertex(int cpi, int vi, hkVector4& vertexOut) const { m_provider.getCustomPrimitiveVertex(cpi, vi, vertexOut); }
		// Q14: forced inline, kept for the bytes; 15374 B with it (exact), 14800 B with plain inline with 14114 bytes differing
		__forceinline int getIndex(int ti, int vi) const { int i[3]; getIndices(ti, i); return i[vi]; }

		const ProviderT& m_provider;
		hkArray<int> m_vMap;
		hkBitField m_validTriangles;
	};

	// src: PDB 1.10.155 (class and members)
	struct RootToSectionData
	{
		int numPrimitives() const { return m_data.getSize(); }

		hkAabb m_aabb;
		hkFixedInplaceArray<hkUlong, 128> m_data;
		hkFixedInplaceArray<hkUlong, 128> m_leaves;
	};

	// src: PDB 1.10.155 (class and members)
	struct LeavesDataCollector
	{
		LeavesDataCollector(RootToSectionData& rts) : m_rts(rts) {}

		template <typename TreeT, typename IndexT>
		void append(const TreeT* tree, IndexT leaf) { m_rts.m_leaves.pushBack(leaf); m_rts.m_data.pushBack(tree->getNode(leaf, false)->getData()); }

		RootToSectionData& m_rts;
	};

	// src: PDB 1.10.155 (class and members)
	struct BranchLeavesRemapCollector
	{
		BranchLeavesRemapCollector() : m_index(0) {}

		template <typename TreeT, typename IndexT>
		void append(const TreeT* tree, IndexT leaf) { const_cast<TreeT*>(tree)->getNode(leaf)->setData((IndexT)m_index++); }

		int m_index;
	};

	// src: PDB 1.10.155 (class and members)
	struct VertexMap
	{
		VertexMap() : m_section(-1), m_index(-1) {}

		int m_section;
		int m_index;
	};

	// src: PDB 1.10.155 (class and members)
	struct PrimitiveMap
	{
		int m_sources[2];
	};

	// src: PDB 1.10.155 (class and members)
	struct DataSorter
	{
		DataSorter(const hknpCompressedMeshShapeTreeDataRunData* data) : m_data(data) {}
		bool operator()(int x, int y) const { return m_data[x] < m_data[y]; }

		const hknpCompressedMeshShapeTreeDataRunData* m_data;
	};

	struct Utilities
	{
		// src: PDB 1.10.155 (class and members)
		struct QuantizersInfos
		{
			int m_size[3];
			int m_count[3];
			int m_numTags;
		};

		template <typename ProviderT>
		static bool buildStep3(const BuildConfig& config, QuantizersInfos& qInfos, ProviderT& provider, BuildMapping& mapping, hkArray<Quad>& quads, hkArray<SubTree>& roots, DynamicTree& masterTree, hkcdStaticMeshTree& mesh);
	};

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<DataRunT> m_primitiveDataRuns;
};

struct hknpShapeInstance;

// src: PDB 1.10.155 (class and members)
class hknpCompressedMeshShapeCinfo
{
public:
	virtual ~hknpCompressedMeshShapeCinfo();
	virtual int getNumVertices() const = 0;
	virtual int getNumTriangles() const = 0;
	virtual void getVertex(int index, hkVector4& vertexOut) const = 0;
	virtual void getIndices(int index, int* indices) const = 0;
	virtual hkUint16 getTriangleShapeTag(int index) const;
	virtual int getNumConvexShapes() const = 0;
	virtual const hknpShapeInstance& getConvexShape(int index) const = 0;
	virtual hkUint16 getConvexShapeTag(int index) const;

	hkReal m_convexRadius;
	hkBool m_mergeCoplanarTriangles;
	hkReal m_mergeCoplanarTrianglesTolerance;
	hkBool m_flagInteriorTriangles;
	hkReal m_triangleDegeneracyTolerance;
	hkReal m_maxConvexShapeError;
	hkBool m_preserveVertexOrder;
	hkBool m_optimizeForSpeed;
	hkArray<hkUint32>* m_triangleIndexToShapeKeyMap;
	hkArray<hkUint8>* m_triangleIndexToVertexOrderMap;
};

// src: PDB 1.10.155 (class and members)
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
};

namespace hknpCompressedMeshShapeInternals
{
	// src: PDB 1.10.155 (class and members)
	struct GeometryProvider
	{
		// src: PDB 1.10.155 (class and members)
		struct PrimitiveCache
		{
			hkAabb m_aabb;
			hkArray<hkVector4> m_vertices;
		};

		int getNumTriangles() const { return m_cInfo.getNumTriangles(); }
		void getIndices(int ti, int* indices) const { m_cInfo.getIndices(ti, indices); }
		template <typename T>
		void getTriangleData(int ti, T& data) const { data = m_cInfo.getTriangleShapeTag(ti); }
		void getCustomPrimitiveInfos(int cpi, hkcdStaticMeshTreeBase::BuildCustomInfos& infos) const;
		template <typename T>
		void getCustomPrimitiveData(int cpi, T& data) const { data = m_cInfo.getConvexShapeTag(cpi); }
		void getCustomPrimitiveVertex(int cpi, int vi, hkVector4& vertexOut) const { vertexOut = m_primitiveCaches[cpi]->m_vertices[vi]; }

		const hknpCompressedMeshShapeCinfo& m_cInfo;
		mutable hkArray<PrimitiveCache*> m_primitiveCaches;
	};
}

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> MeshTree;
typedef MeshTree::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> MeshProvider;

// src: PC_PDB_2019 0x14158ebd0
template <>
template <>
bool MeshTree::Utilities::buildStep3<MeshProvider>(const BuildConfig& config, QuantizersInfos& qInfos, MeshProvider& provider, BuildMapping& mapping, hkArray<Quad>& quads, hkArray<SubTree>& roots, DynamicTree& masterTree, MeshTree& mesh)
{
	const int firstTriangle = quads.getSize();
	const int firstCustom = firstTriangle + provider.getNumTriangles();

	// Split the subtrees that are too large for one section.
	for (int i = 0; i < roots.getSize(); ++i)
	{
		if (roots[i].m_numLeaves >= 128 || roots[i].countVertices(masterTree, provider, quads) >= 256)
		{
			const int subtreeLayer = roots[i].m_layer;
			const DynamicTree::Node* splitNode = masterTree.getNode(roots[i].m_node);
			roots.pushBack(SubTree(masterTree, splitNode->getChild(1), subtreeLayer));
			roots[i--] = SubTree(masterTree, splitNode->getChild(0), subtreeLayer);
		}
	}

	mesh.m_sections.setSize(roots.getSize());
	hkString::memSet(mesh.m_sections.begin(), 0, mesh.m_sections.getSize() * sizeof(Section));

	int numShared = 0;
	int numLocal = 0;
	int numAllPrimitives = 0;
	hkArray<VertexMap> vertexMaps(provider.getNumVertices(), VertexMap());
	hkAabb meshDomain; masterTree.getNode(masterTree.m_root)->getAabb(meshDomain);
	CodecParameters sharedParms; VertexCODEC<hkUint64, 21, 21>::setupParameters(meshDomain, sharedParms);
	int sources[2] = { -1, -1 };
	hkArray<RootToSectionData> sections(roots.getSize());

	hkArray<hkPointerMap<int, int> > externVerticesMaps;
	if (config.m_vrp == BuildConfig::VRP_EXTERN)
	{
		externVerticesMaps.setSize(roots.getSize());
	}

	// Decide which vertices are local to a section and which are shared.
	{
		int numPromoted = 0;
		for (int rootIndex = 0; rootIndex < roots.getSize(); ++rootIndex)
		{
			hkAabb rootAabb; masterTree.getNode(roots[rootIndex].m_node)->getAabb(rootAabb);

			LeavesDataCollector leafCollector(sections[rootIndex]);
			masterTree.collectLeavesWithCollector(roots[rootIndex].m_node, leafCollector);

			const int numPrimitives = sections[rootIndex].numPrimitives();

			numAllPrimitives += numPrimitives;

			for (int primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex)
			{
				const int customIndex = (int)sections[rootIndex].m_data[primitiveIndex] - firstCustom;
				if (customIndex >= 0)
				{
					BuildCustomInfos bci; provider.getCustomPrimitiveInfos(customIndex, bci);
					numShared += bci.m_numVertices;
				}
				else if (config.m_vrp != BuildConfig::VRP_EXTERN)
				{
					int indices[4] = { 0, 0, 0, 0 };
					{
						const int item = (int)sections[rootIndex].m_data[primitiveIndex];
						if (item >= firstTriangle)
						{
							sources[0] = item - quads.getSize();
							sources[1] = -1;
							provider.getIndices(sources[0], indices);
							indices[3] = indices[2];
						}
						else
						{
							const Quad& quad = quads[item];
							sources[0] = quad.m_edges[0].m_t;
							sources[1] = quad.m_edges[1].m_t;
							indices[0] = quad.index(provider, 0);
							indices[1] = quad.index(provider, 1);
							indices[2] = quad.index(provider, 2);
							indices[3] = quad.index(provider, 3);
						}
					}
					for (int i = 0; i < 4; ++i)
					{
						VertexMap& mapEntry = vertexMaps[indices[i]];
						if (mapEntry.m_section != -2)
						{
							if (config.m_vrp == BuildConfig::VRP_EMBED_GLOBAL)
							{
								numLocal++;
								mapEntry.m_section = rootIndex + 1;
							}
							else if (config.m_vertexHasFlags)
							{
								hkVector4 vertex; provider.getVertex(indices[i], vertex);
								const int flagBits = vertex.getInt24W();
								if (flagBits & 1)
								{
									numLocal++;
									mapEntry.m_section = rootIndex + 1;
								}
							}

							if (mapEntry.m_section == -1 && config.m_maxCompressionError < 3.40282e+38f)
							{
								hkVector4 vertex; provider.getVertex(indices[i], vertex);
								hkVector4 unpacked; VertexCODEC<hkUint32, 11, 11>::roundTrip(rootAabb, vertex, unpacked);
								const hkSimdReal distance = vertex.distanceTo<HK_ACC_FULL, HK_SQRT_SET_ZERO>(unpacked);
								if (distance.getReal() > config.m_maxCompressionError)
								{
									numPromoted++;
									numLocal++;
									mapEntry.m_section = rootIndex + 1;
								}
							}

							if (mapEntry.m_section == -1) { numLocal++; mapEntry.m_section = rootIndex; }
							else if (mapEntry.m_section != rootIndex) { numLocal--; numShared++; mapEntry.m_section = -2; }
						}
					}
				}
			}
		}

		if ((config.m_verbosity & 1) && numPromoted)
		{
			char reportBuf[512];
			hkErrStream ostr(reportBuf, sizeof(reportBuf));
			ostr << "Promoted " << numPromoted << " vertices in order to comply with compression error constraint.";
			hkError::messageReport(0, reportBuf, 0, 0);
		}

		// The quantization domain of each section.
		for (int rootIndex = 0; rootIndex < roots.getSize(); ++rootIndex)
		{
			Section& section = mesh.m_sections[rootIndex];
			const int numPrimitives = sections[rootIndex].numPrimitives();
			hkAabb quantizationDomain; quantizationDomain.setEmpty();
			for (int primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex)
			{
				if ((int)sections[rootIndex].m_data[primitiveIndex] - firstCustom < 0)
				{
					int indices[4] = { 0, 0, 0, 0 };
					{
						const int item = (int)sections[rootIndex].m_data[primitiveIndex];
						if (item >= firstTriangle)
						{
							sources[0] = item - quads.getSize();
							sources[1] = -1;
							provider.getIndices(sources[0], indices);
							indices[3] = indices[2];
						}
						else
						{
							const Quad& quad = quads[item];
							sources[0] = quad.m_edges[0].m_t;
							sources[1] = quad.m_edges[1].m_t;
							indices[0] = quad.index(provider, 0);
							indices[1] = quad.index(provider, 1);
							indices[2] = quad.index(provider, 2);
							indices[3] = quad.index(provider, 3);
						}
					}
					for (int i = 0; i < 4; ++i)
					{
						if (vertexMaps[indices[i]].m_section != -2)
						{
							hkVector4 x; provider.getVertex(indices[i], x);
							quantizationDomain.includePoint(x);
						}
					}
				}
			}
			sections[rootIndex].m_aabb = quantizationDomain;

			CodecParameters codecParms;
			VertexCODEC<hkUint32, 11, 11>::setupParameters(quantizationDomain, codecParms);
			codecParms.store(section.m_codecParms);
		}

		mesh.m_primitives.reserve(numAllPrimitives);
		mesh.m_sharedVerticesIndex.reserve(numShared * 4);
		mesh.m_sharedVertices.reserve(numShared);
		mesh.m_packedVertices.reserve(numLocal);

		// Pack the local vertices and refit the tree to what the packed vertices decode to.
		for (int rootIndex = 0; rootIndex < roots.getSize(); ++rootIndex)
		{
			Section& section = mesh.m_sections[rootIndex];
			CodecParameters packedParms; packedParms.load(section.m_codecParms);
			RootToSectionData& data = sections[rootIndex];
			const int numPrimitives = data.numPrimitives();
			section.m_numPackedVertices = 0;
			section.m_firstPackedVertex = mesh.m_packedVertices.getSize();

			for (int primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex)
			{
				hkAabb leafAabb; masterTree.getNode(data.m_leaves[primitiveIndex])->getAabb(leafAabb);
				const int customIndex = (int)sections[rootIndex].m_data[primitiveIndex] - firstCustom;
				if (customIndex < 0)
				{
					int indices[4] = { 0, 0, 0, 0 };
					{
						const int item = (int)sections[rootIndex].m_data[primitiveIndex];
						if (item >= firstTriangle)
						{
							sources[0] = item - quads.getSize();
							sources[1] = -1;
							provider.getIndices(sources[0], indices);
							indices[3] = indices[2];
						}
						else
						{
							const Quad& quad = quads[item];
							sources[0] = quad.m_edges[0].m_t;
							sources[1] = quad.m_edges[1].m_t;
							indices[0] = quad.index(provider, 0);
							indices[1] = quad.index(provider, 1);
							indices[2] = quad.index(provider, 2);
							indices[3] = quad.index(provider, 3);
						}
					}
					for (int i = 0; i < 4; ++i)
					{
						VertexMap& mapEntry = vertexMaps[indices[i]];
						if (mapEntry.m_section == rootIndex)
						{
							if (mapEntry.m_index == -1)
							{
								mapEntry.m_index = section.m_numPackedVertices++;
								hkVector4 orgVertex; provider.getVertex(indices[i], orgVertex);
								VertexCODEC<hkUint32, 11, 11>::encode(data.m_aabb, orgVertex, mesh.m_packedVertices.expandOne());
							}

							hkVector4 decoded;
							VertexCODEC<hkUint32, 11, 11>::decode(packedParms, mesh.m_packedVertices[section.m_firstPackedVertex + mapEntry.m_index], decoded);
							leafAabb.includePoint(decoded);
						}
						else if (mapEntry.m_section == -2)
						{
							hkVector4 orgVertex, decoded; hkUint64 qtzVertex;
							provider.getVertex(indices[i], orgVertex);
							VertexCODEC<hkUint64, 21, 21>::encode(meshDomain, orgVertex, qtzVertex);
							VertexCODEC<hkUint64, 21, 21>::decode(sharedParms, qtzVertex, decoded);
							leafAabb.includePoint(decoded);
						}
						else
						{
							hkPointerMap<int, int>& externVertices = externVerticesMaps[rootIndex];
							if (!externVertices.hasKey(indices[i]))
							{
								hkVector4 orgVertex; provider.getVertex(indices[i], orgVertex);
								externVertices.insert(indices[i], section.m_numPackedVertices++);
								mesh.m_packedVertices.expandOne() = indices[i];
								leafAabb.includePoint(orgVertex);
							}
							mapEntry.m_index = 0;
						}
					}
				}
				else
				{
					BuildCustomInfos bci; provider.getCustomPrimitiveInfos(customIndex, bci);
					for (int i = 0; i < bci.m_numVertices; ++i)
					{
						hkVector4 orgVertex, decoded; hkUint64 qtzVertex;
						provider.getCustomPrimitiveVertex(customIndex, i, orgVertex);
						VertexCODEC<hkUint64, 21, 21>::encode(meshDomain, orgVertex, qtzVertex);
						VertexCODEC<hkUint64, 21, 21>::decode(sharedParms, qtzVertex, decoded);
						leafAabb.includePoint(decoded);
					}
				}

				leafAabb.setIntersection(leafAabb, meshDomain);
				masterTree.refitUpdate(data.m_leaves[primitiveIndex], leafAabb);
			}
		}
	}

	hkFixedInplaceArray<hknpCompressedMeshShapeTreeDataRunData, 128> primitiveData;
	hkFixedInplaceArray<int, 128> primitiveIndices;
	hkFixedInplaceArray<int, 128> primitiveRevIndices;
	hkFixedInplaceArray<PrimitiveMap, 128> primitiveMaps;
	hkFixedInplaceArray<Primitive, 128> primitiveBuffer;
	hkArray<hkInt16>::Temp sharedIndexOf(65536 + 256);
	DynamicTree branch; branch.reserveLeaves(128);
	int pageIndex = 0;
	int numPageVertices = 0;
	for (int rootIndex = 0; rootIndex < roots.getSize(); ++rootIndex)
	{
		Section& section = mesh.m_sections[rootIndex];
		const int numPrimitives = sections[rootIndex].numPrimitives();
		const int sharedIndexStart = mesh.m_sharedVerticesIndex.getSize();
		const int primitiveStart = mesh.m_primitives.getSize();
		const int sharedStart = mesh.m_sharedVertices.getSize();

		// Take the tree of the section out of the master tree.
		masterTree.detachBranch(roots[rootIndex].m_node, rootIndex, branch);
		{
			BranchLeavesRemapCollector leafRemap;
			branch.collectLeavesWithCollector(branch.m_root, leafRemap);
		}
		section.convertFromDynamicTree(branch);

		const int firstIndexOfPass = mesh.m_sharedVerticesIndex.getSize();
		// A second pass starts a new page when the shared vertices do not fit.
		for (int pass = 0; pass < 2; ++pass)
		{
			for (int i = 0; i < sharedIndexOf.getSize(); ++i) sharedIndexOf[i] = -1;

			section.m_sharedVertices.setFirstShared(sharedIndexStart);
			section.m_sharedVertices.setFirstLocal(section.m_numPackedVertices);
			section.m_primitives.setFirst(mesh.m_primitives.getSize());
			section.m_primitives.setCount((hkUint8)numPrimitives);
			section.m_dataRuns.setFirst(mesh.m_primitiveDataRuns.getSize());
			section.m_dataRuns.setCount(0);
			section.m_page = (hkUint8)pageIndex;
			section.m_numSharedIndices = 0;
			section.m_flags = 0;
			section.m_layerData = (hkUint8)roots[rootIndex].m_layer;

			primitiveRevIndices.setSize(numPrimitives);
			primitiveIndices.setSize(numPrimitives);
			primitiveData.setSize(numPrimitives);
			primitiveMaps.setSize(numPrimitives);
			for (int primitiveIndex = 0; primitiveIndex < numPrimitives; ++primitiveIndex)
			{
				primitiveIndices[primitiveIndex] = primitiveIndex;

				Primitive& newPrimitive = mesh.m_primitives.expandOne();
				const int customIndex = (int)sections[rootIndex].m_data[primitiveIndex] - firstCustom;
				if (customIndex >= 0)
				{
					const hkUint8 leafIndex = (hkUint8)section.findLeafByValue(primitiveIndex);
					const hkUint8 indexStart = (hkUint8)(section.m_numPackedVertices + mesh.m_sharedVerticesIndex.getSize() - sharedIndexStart);
					const int firstVertex = mesh.m_sharedVertices.getSize();
					hkAabb domain; section.getNodeAabb(leafIndex, domain);
					BuildCustomInfos bci; provider.getCustomPrimitiveInfos(customIndex, bci);
					hkSimdReal maxError; maxError.setFromFloat(bci.m_maxError);

					newPrimitive.m_indices[0] = indexStart;
					newPrimitive.m_indices[1] = leafIndex;
					newPrimitive.m_indices[2] = leafIndex;
					newPrimitive.m_indices[3] = leafIndex;

					// Two bytes for each vertex.
					if (bci.m_compression == CM_LOCAL_2 || bci.m_compression == CM_AUTO)
					{
						const int numWords = (int)((bci.m_numVertices + 1) * sizeof(hkUint16) / sizeof(hkUint64));
						CodecParameters codecParms; VertexCODEC<hkUint16, 5, 5>::setupParameters(domain, codecParms);
						hkUint16* packedOut = (hkUint16*)mesh.m_sharedVertices.expandBy(numWords);
						bool fits = true;
						for (int i = 0; i < bci.m_numVertices; ++i)
						{
							hkVector4 x; provider.getCustomPrimitiveVertex(customIndex, i, x);
							VertexCODEC<hkUint16, 5, 5>::encode(domain, x, packedOut[i]);
							if (bci.m_compression == CM_AUTO)
							{
								hkVector4 unpackedX;
								VertexCODEC<hkUint16, 5, 5>::decode(codecParms, packedOut[i], unpackedX);
								if (unpackedX.distanceTo(x) > maxError)
								{
									mesh.m_sharedVertices.setSize(firstVertex);
									fits = false;
									break;
								}
							}
						}
						if (fits) bci.m_compression = CM_LOCAL_2;
					}

					// Four bytes for each vertex.
					if (bci.m_compression == CM_LOCAL_4 || bci.m_compression == CM_AUTO)
					{
						const int numWords = (int)((bci.m_numVertices + 1) * sizeof(hkUint32) / sizeof(hkUint64));
						CodecParameters codecParms; VertexCODEC<hkUint32, 11, 11>::setupParameters(domain, codecParms);
						hkUint32* packedOut = (hkUint32*)mesh.m_sharedVertices.expandBy(numWords);
						bool fits = true;
						for (int i = 0; i < bci.m_numVertices; ++i)
						{
							hkVector4 x; provider.getCustomPrimitiveVertex(customIndex, i, x);
							VertexCODEC<hkUint32, 11, 11>::encode(domain, x, packedOut[i]);
							if (bci.m_compression == CM_AUTO)
							{
								hkVector4 unpackedX;
								VertexCODEC<hkUint32, 11, 11>::decode(codecParms, packedOut[i], unpackedX);
								if (unpackedX.distanceTo(x) > maxError)
								{
									mesh.m_sharedVertices.setSize(firstVertex);
									fits = false;
									break;
								}
							}
						}
						if (fits) bci.m_compression = CM_LOCAL_4;
					}

					// Eight bytes for each vertex, in the domain of the mesh.
					if (bci.m_compression == CM_GLOBAL || bci.m_compression == CM_AUTO)
					{
						hkUint64* packedOut = mesh.m_sharedVertices.expandBy(bci.m_numVertices);
						for (int i = 0; i < bci.m_numVertices; ++i)
						{
							hkVector4 x; provider.getCustomPrimitiveVertex(customIndex, i, x);
							VertexCODEC<hkUint64, 21, 21>::encode(meshDomain, x, packedOut[i]);
						}

						bci.m_compression = CM_GLOBAL;
					}

					{
						const int numBlocks = mesh.m_sharedVertices.getSize() - firstVertex;
						switch (bci.m_compression)
						{
							case CM_LOCAL_2: swapBlocks<hkUint16>(mesh.m_sharedVertices.begin() + firstVertex, numBlocks); break;
							case CM_LOCAL_4: swapBlocks<hkUint32>(mesh.m_sharedVertices.begin() + firstVertex, numBlocks); break;
						}
					}

					if (bci.m_compression == CM_LOCAL_2 || bci.m_compression == CM_LOCAL_4)
					{
						section.m_flags |= Section::SF_REQUIRE_TREE;
					}

					qInfos.m_count[bci.m_compression] += bci.m_numVertices;
					qInfos.m_size[bci.m_compression] += (mesh.m_sharedVertices.getSize() - firstVertex) * sizeof(hkUint64);
					qInfos.m_numTags += bci.m_tags.getSize();

					const hkUint16 vertexBits = (hkUint16)((bci.m_numVertices & 0xff) << 8);
					const hkUint16 tagBits = (hkUint16)((bci.m_tags.getSize() & 3) << 6);
					const hkUint16 compressionBits = (hkUint16)((bci.m_compression & 3) << 4);
					const hkUint16 typeBits = (hkUint16)(bci.m_customType & 0xf);
					const hkUint16 header = vertexBits | tagBits | compressionBits | typeBits;

					mesh.m_sharedVerticesIndex.pushBack(header);
					mesh.m_sharedVerticesIndex.pushBack((hkUint16)numPageVertices);

					for (int i = 0; i < bci.m_tags.getSize(); ++i)
					{
						mesh.m_sharedVerticesIndex.pushBack(bci.m_tags[i]);
					}

					numPageVertices += mesh.m_sharedVertices.getSize() - firstVertex;

					primitiveMaps[primitiveIndex].m_sources[0] = -(customIndex + 1);
					primitiveMaps[primitiveIndex].m_sources[1] = 0;
					provider.getCustomPrimitiveData(customIndex, primitiveData[primitiveIndex]);
				}
				else
				{
					int indices[4] = { 0, 0, 0, 0 };
					{
						const int item = (int)sections[rootIndex].m_data[primitiveIndex];
						if (item >= firstTriangle)
						{
							sources[0] = item - quads.getSize();
							sources[1] = -1;
							provider.getIndices(sources[0], indices);
							indices[3] = indices[2];
						}
						else
						{
							const Quad& quad = quads[item];
							sources[0] = quad.m_edges[0].m_t;
							sources[1] = quad.m_edges[1].m_t;
							indices[0] = quad.index(provider, 0);
							indices[1] = quad.index(provider, 1);
							indices[2] = quad.index(provider, 2);
							indices[3] = quad.index(provider, 3);
						}
					}
					for (int corner = 0; corner < 4; ++corner)
					{
						VertexMap& mapEntry = vertexMaps[indices[corner]];
						if (mapEntry.m_index < 0)
						{
							mapEntry.m_index = numPageVertices++;

							hkVector4 x; provider.getVertex(indices[corner], x);
							VertexCODEC<hkUint64, 21, 21>::encode(meshDomain, x, mesh.m_sharedVertices.expandOne());
						}
						if (mapEntry.m_section == -2)
						{
							if (sharedIndexOf[mapEntry.m_index] == -1)
							{
								sharedIndexOf[mapEntry.m_index] = (hkInt16)(section.m_numPackedVertices + mesh.m_sharedVerticesIndex.getSize() - sharedIndexStart);
								mesh.m_sharedVerticesIndex.pushBack((hkUint16)mapEntry.m_index);
							}
							newPrimitive.m_indices[corner] = (hkUint8)sharedIndexOf[mapEntry.m_index];
						}
						else if (mapEntry.m_section != -1)
						{
							newPrimitive.m_indices[corner] = (hkUint8)mapEntry.m_index;
						}
						else
						{
							int externIndex = 0; externVerticesMaps[rootIndex].get(indices[corner], &externIndex);
							newPrimitive.m_indices[corner] = (hkUint8)externIndex;
						}
					}

					primitiveMaps[primitiveIndex].m_sources[0] = sources[0];
					primitiveMaps[primitiveIndex].m_sources[1] = sources[1];
					provider.getTriangleData(sources[0], primitiveData[primitiveIndex]);
				}

				if (numPageVertices > 65536) break;
			}

			if (numPageVertices > 65536)
			{
				// Undo the section and start a new page.
				mesh.m_primitives.setSize(primitiveStart);
				mesh.m_sharedVertices.setSize(sharedStart);
				mesh.m_sharedVerticesIndex.setSize(sharedIndexStart);

				while (mesh.m_sharedVertices.getSize() % 65536) mesh.m_sharedVertices.pushBack(0);

				for (int i = 0; i < vertexMaps.getSize(); ++i) if (vertexMaps[i].m_section == -2) vertexMaps[i].m_index = -1;

				numPageVertices = 0;
				pageIndex++;
			}
			else
			{
				break;
			}
		}

		const int numIndices = mesh.m_sharedVerticesIndex.getSize() - firstIndexOfPass;
		section.m_numSharedIndices = (hkUint8)numIndices;

		// Sort the primitives by their data.
		DataSorter byData(primitiveData.begin());
		hkAlgorithm::quickSort(primitiveIndices.begin(), primitiveIndices.getSize(), byData);

		for (int i = 0; i < numPrimitives; ++i)
		{
			primitiveRevIndices[primitiveIndices[i]] = i;
		}

		primitiveBuffer.clear();
		primitiveBuffer.append(mesh.m_primitives.begin() + section.m_primitives.getFirst(), numPrimitives);
		for (int i = 0; i < numPrimitives; ++i)
		{
			mesh.m_primitives[section.m_primitives.getFirst() + primitiveIndices[i]] = primitiveBuffer[i];
		}

		for (int i = 0; i < section.getNumNodes(); ++i)
		{
			if (!section.m_nodes[i].isInternal())
			{
				section.m_nodes[i].setData(primitiveIndices[section.m_nodes[i].getData()]);
			}
		}

		// Map the input triangles and custom primitives to their keys.
		for (int i = 0; i < primitiveMaps.getSize(); ++i)
		{
			const PrimitiveMap& sourceMap = primitiveMaps[i];
			const hkUint32 key = (rootIndex << 8) | (primitiveIndices[i] << 1);
			if (sourceMap.m_sources[0] < 0 && sourceMap.m_sources[1] == 0)
			{
				mapping.m_customIndexToKey[-(sourceMap.m_sources[0] + 1)] = key;
			}
			else
			{
				for (int j = 0; j < 2; ++j)
				{
					if (sourceMap.m_sources[j] >= 0)
					{
						mapping.m_triangleIndexToKey[sourceMap.m_sources[j]] = key | j;
					}
				}
			}
		}

		// Runs of equal data.
		for (int i = 0; i < numPrimitives;)
		{
			hknpCompressedMeshShapeTreeDataRun& dataRun = mesh.m_primitiveDataRuns.expandOne();
			dataRun.setValue(primitiveData[primitiveRevIndices[i]]);
			dataRun.setIndex(i);
			dataRun.setCount(1);
			for (int j = i + 1; j < numPrimitives; ++j)
			{
				if (dataRun.getValue() == primitiveData[primitiveRevIndices[j]])
					dataRun.setCount(dataRun.getCount() + 1);
				else
					break;
			}
			i += dataRun.getCount();
			section.m_dataRuns.setCount(section.m_dataRuns.getCount() + 1);
		}

		// Share the runs with an earlier section that has the same ones.
		if (config.m_compactData)
		{
			const hknpCompressedMeshShapeTreeDataRun* sectionRuns = &mesh.m_primitiveDataRuns[section.m_dataRuns.getFirst()];
			for (int i = 0, n = section.m_dataRuns.getFirst() - section.m_dataRuns.getCount(); i < n; ++i)
			{
				bool same = true;
				const hknpCompressedMeshShapeTreeDataRun* earlierRuns = &mesh.m_primitiveDataRuns[i];
				for (int j = 0; j < (int)section.m_dataRuns.getCount(); ++j)
				{
					if (sectionRuns[j].getIndex() != earlierRuns[j].getIndex() || sectionRuns[j].getCount() != earlierRuns[j].getCount() || sectionRuns[j].getValue() != earlierRuns[j].getValue())
					{
						same = false;
						break;
					}
				}
				if (same)
				{
					section.m_dataRuns.setFirst(i);
					mesh.m_primitiveDataRuns.popBack(section.m_dataRuns.getCount());
					break;
				}
			}
		}
	}

	mesh.convertFromDynamicTree(masterTree);

	for (int i = 0; i < mesh.getNumNodes(); ++i)
	{
		if (!mesh.m_nodes[i].isInternal())
		{
			mesh.m_sections[mesh.m_nodes[i].getData()].m_leafIndex = (hkUint16)i;
		}
	}

	mesh.m_nodes.optimizeCapacity(0, true);
	mesh.m_primitives.optimizeCapacity(0, true);
	mesh.m_packedVertices.optimizeCapacity(0, true);
	mesh.m_sharedVertices.optimizeCapacity(0, true);
	mesh.m_sharedVerticesIndex.optimizeCapacity(0, true);
	mesh.m_primitiveDataRuns.optimizeCapacity(0, true);
	for (int i = 0; i < mesh.m_sections.getSize(); ++i) mesh.m_sections[i].m_nodes.optimizeCapacity(0, true);

	return true;
}
}   // namespace ns_hkcdStaticMeshTree_Utilities_buildStep3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159d7c0  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:300
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdStaticTree_Tree_processLeaf_DynamicStorage4_AabbCastWrapperExternal_ShapeCastQueryUnscaled {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS

// Havok 2014.1 compressed mesh shape cast (hknpCompressedMeshShape.cpp): a leaf of the mesh tree is one primitive,
// decoded into the context's target triangle (triangles and quads) or into a convex shape built on the stack
// (custom primitives), then cast against with the collision query dispatcher.


template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
		__forceinline int getSize() const { return m_size; }
		__forceinline void _setSize(int size) { m_size = hkUint16(size); }
		__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// The vertex codecs' component masks and the inverse quantization scales of the custom primitive vertex formats.
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// Vertex quantized in an integer: X and Y bits from the bottom, Z in the remaining top bits.
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
	static __forceinline void decode(const hkUint32& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<1>(&packed);
		hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
		hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setAddMul(offset, v, scale);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		v.mul(scale);
		vertexOut.setAdd(offset, v);
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }

		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		template <typename QUERY>
		void processLeaf(QUERY& q, const NodeContext& leaf) const;

		int findLeafByValue(int value) const;
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

// Defined in this unit and, under /Ob1, called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_findLeafByValue): the index of the leaf holding a value.
template <typename STORAGE>
int hkcdStaticTree::Tree<STORAGE>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec3Axis4& node = this->m_nodes[i];
		if (!(node.m_data & 1) && value == (node.m_data >> 1))
		{
			return i;
		}
	}
	return -1;
}

// Defined in this unit and called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb): decodes the AABB of a node by walking down from the root.
template <typename STORAGE>
void hkcdStaticTree::Tree<STORAGE>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec3Axis4& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + (node.m_data & 0xfe) };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getCount() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};


struct hknpShapeType
{
	enum Enum { CONVEX };
};

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkVector4f m_origin;
	hkVector4f m_direction;
};

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		enum ScaleMode
		{
			SCALE_SURFACE,
			SCALE_VERTICES
		};

		__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
		{
			m_properties = 0;
			m_flags.clear();
			m_numShapeKeyBits = 0;
			m_dispatchType = hkUint8(dispatchType);
			m_convexRadius = 0.0f;
			m_userData = 0;
		}

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		:	hknpShape(hknpCollisionDispatchType::CONVEX)
		{
			m_flags.orWith(IS_CONVEX_SHAPE);
			m_convexRadius = radius;
			m_vertices._setOffset(sizeOfBaseClass - 0x30);
			m_vertices._setSize(numVertices);
		}

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
		__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(4, radius, sizeof(hknpSphereShape))
		{
			m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
		{
			m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
			const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
			const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
			const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
			const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
			m_planes._setSize(numPlanes);
			m_planes._setOffset(verticesEnd - 0x40);
			m_faces._setSize(numFaces);
			m_faces._setOffset(planesEnd - 0x44);
			m_indices._setSize(numIndices);
			m_indices._setOffset(facesEnd - 0x48);
		}

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
};

namespace hkcdTriangleUtil
{
	__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4f& normalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vAC; vAC.setSub(vC, vA);
		normalOut.setCross(vAB, vAC);
	}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the four vertices (d == a for a triangle) and the two face planes.
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(d);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCollisionQueryDispatcherBase
{
	public:

		void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
			hknpCollisionQueryCollector* startPointCollector) const;
};

class hknpShapeUtil
{
	public:

		static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
			hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
			hkVector4f* __restrict offsetOut);
};

class hkBitField
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitField m_quadIsFlat;
};

namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryBase
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder, vertexOut);
			}
			else
			{
				hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder, vertexOut);
			}
		}

		__forceinline const hkUint16* getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]];
		}

		// Index of the i-th N-bit word of a stream of big-endian 64-bit words.
		template <int N>
		static __forceinline int fetchIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkcdVertex& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		// Decodes up to maxVertices vertices of a custom primitive; a quantized format is relative to the primitive's AABB.
		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const int customIndex = m_primitives[primitiveIndex].m_indices[0];
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
						hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					}
				}
				break;

				case 1:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[fetchIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitiveNumTags(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return count;
		}

		// The AABB the quantized vertices of a primitive are relative to: its leaf in the section tree.
		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (m_primitives[primitiveIndex].getType() == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		// Builds the convex shape of a custom primitive in the buffer.
		__forceinline const hknpShape* decodeCustomPrimitive(int primitiveIndex, hkUint8* buffer, hkcdVertex* vertexBuffer) const
		{
			const hkUint16* header = getCustomPrimitiveNumTags(primitiveIndex);
			hkReal radius;
			if ((header[0] >> 6) & 3)
			{
				radius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
			}
			else
			{
				radius = m_shape->m_convexRadius;
			}

			hkAabb aabb;
			if (((header[0] >> 4) & 3) == 0)
			{
				aabb.setEmpty();
			}
			else
			{
				getPrimitiveAabb(primitiveIndex, aabb);
			}

			const hkUint16 info = getCustomPrimitiveNumTags(primitiveIndex)[0];
			int numVertices = info >> 8;
			const int shapeType = info & 0xf;
			int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);
			const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();

			hknpConvexShape* shape;
			hkcdVertex* vertices;
			if (shapeType == CUSTOM_CONVEX)
			{
				hknpConvexShape* convex = new (buffer) hknpConvexShape(numAllocatedVertices, radius, sizeof(hknpConvexShape));
				convex->setMemorySizeAndFlags(0);
				vertices = convex->getVertices();
				shape = convex;
			}
			else
			{
				radius = radius * scale(0);
				shape = 0;
				vertices = vertexBuffer;
			}

			getCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

			if (shapeType == CUSTOM_SPHERE)
			{
				hknpSphereShape* sphere = new (buffer) hknpSphereShape(vertices[0], radius);
				sphere->setMemorySizeAndFlags(0);
				shape = sphere;
			}
			else if (shapeType == CUSTOM_CAPSULE)
			{
				hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(vertices[0], vertices[1], radius);
				capsule->setMemorySizeAndFlags(0);
				numVertices = 8;
				numAllocatedVertices = numVertices;
				shape = capsule;
			}

			hkcdVertex* shapeVertices = shape->getVertices();
			for (int i = 0; i < numVertices; ++i)
			{
				const hkVector4f vertex = shapeVertices[i];
				shapeVertices[i].setMul(scale, vertex);
				shapeVertices[i].setInt24W(i);
			}
if (numVertices < numAllocatedVertices)
			{
				const hkLong numUsed = numVertices;
				for (int i = numVertices; i < numAllocatedVertices; ++i)
				{
					shapeVertices[i] = shapeVertices[numUsed - 1];
				}
			}
			return shape;
		}

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int hi = m_section->getCount() - 1;
			int lo = 0;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		__forceinline void processLeaf(int primitiveIndex)
		{
			const Primitive& primitive = m_primitives[primitiveIndex];
			int numShapes = 1;
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return;
			}

			const hkBool32 isTriangleOrQuad = (type == Primitive::TRIANGLE || type == Primitive::QUAD);
			__declspec(align(16)) hkUint8 shapeBuffer[2048];
			hkcdVertex customVertices[2];
			hkcdVertex vertices[4];
			const hknpShape* shape;
			if (isTriangleOrQuad)
			{
				decodeVertex(primitive.m_indices[0], vertices[0]);
				decodeVertex(primitive.m_indices[1], vertices[1]);
				decodeVertex(primitive.m_indices[2], vertices[2]);
				decodeVertex(primitive.m_indices[3], vertices[3]);
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
				triangle->m_convexRadius = m_shape->m_convexRadius;
				shape = triangle;
				if (type == Primitive::QUAD)
				{
					const hknpShapeKey quadKey = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
					if (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(quadKey >> 1))
					{
						numShapes = 2;
						hkcdVertex* triangleVertices = triangle->getVertices();
						triangleVertices[3] = triangleVertices[0];
					}
				}
			}
			else
			{
				shape = decodeCustomPrimitive(primitiveIndex, shapeBuffer, customVertices);
			}

			const hkUint16 shapeTag = getPrimitiveData(primitiveIndex)->m_value;
			for (int i = 0; i < numShapes; ++i)
			{
				const hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | i;
				const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
				if (mask && !mask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				if (i > 0)
				{
					hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
					triangle->setVertices(vertices[0], vertices[2], vertices[3]);
					triangle->m_convexRadius = m_shape->m_convexRadius;
				}

				hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
				hknpShapeQueryInfo targetShapeInfo(*m_targetShapeInfo);
				targetShapeInfo.m_parentShape = m_shape;
				targetShapeInfo.m_shapeKeyPath.appendSubKey(key, m_mesh->getBitsPerKey());
				targetShapeInfo.m_shapeConvexRadius = shape->m_convexRadius;

				if (m_queryContext->m_shapeTagCodec)
				{
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, targetShapeInfo.m_shapeKeyPath.getKey(), shape, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = m_query->m_shape;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
						targetInput.m_shape = shape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, queryInput, targetInput))
						{
							continue;
						}
					}
				}

				if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
				{
					const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(shape);
					hknpShapeUtil::calcScalingParameters(shape->getType(), convex->getVertices(), convex->getNumberOfVertices(),
						hknpShape::ScaleMode(targetShapeInfo.m_shapeScaleMode.val()), &targetShapeInfo.m_shapeScale,
						&targetShapeInfo.m_shapeConvexRadius.ref(), &targetShapeInfo.m_shapeScaleOffset);
				}

				m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, shape, targetShapeFilterData,
					targetShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector, m_startPointCollector);
			}
		}

		__forceinline void processLeaf(const NodeContext& leaf) { processLeaf(leaf.m_node->getData()); }

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const void* m_reserved98;
		hkTransformf m_queryToTarget;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startPointCollector;
	};
}


namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryUnscaled : public ShapeCastQueryBase
	{
		__forceinline void processLeaf(const NodeContext& leaf, const hkcdRay& ray) { ShapeCastQueryBase::processLeaf(leaf); }
	};
}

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
		hkUint8 m_pad08[8];
	};

	// Casts an AABB through the tree; leaves are handed to the query with the ray.
	template <typename QUERY>
	struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		hkVector4f m_halfExtent;
		int m_selectResult;
	};

	template <typename BASE, int X>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK, typename QUERY>
		static void processLeaf(const TREE& tree, STACK&, QUERY& query, const typename TREE::NodeContext& context);
	};
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled ShapeCastQueryUnscaledT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkcdStaticTree4;

// src: PC_PDB_2019 0x14159d7c0
template <>
template <>
void hkcdStaticTree4::processLeaf<hkcdDynamicQueries64::AabbCastWrapperExternal<ShapeCastQueryUnscaledT> >(
	hkcdDynamicQueries64::AabbCastWrapperExternal<ShapeCastQueryUnscaledT>& q, const hkcdStaticTree4::NodeContext& leaf) const
{
	q.processLeaf(leaf);
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_DynamicStorage4_AabbCastWrapperExternal_ShapeCastQueryUnscaled
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415a4900  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:1129
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processLeaf_hknpCompressedMeshShapeInternals {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS

// Havok 2014.1 compressed mesh shape cast (hknpCompressedMeshShape.cpp): a leaf of the mesh tree is one primitive,
// decoded into the context's target triangle (triangles and quads) or into a convex shape built on the stack
// (custom primitives), then cast against with the collision query dispatcher.


template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
		__forceinline int getSize() const { return m_size; }
		__forceinline void _setSize(int size) { m_size = hkUint16(size); }
		__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// The vertex codecs' component masks and the inverse quantization scales of the custom primitive vertex formats.
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// Vertex quantized in an integer: X and Y bits from the bottom, Z in the remaining top bits.
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
	static __forceinline void decode(const hkUint32& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<1>(&packed);
		hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
		hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
		hkIntVector x; x.setAnd(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX, value);
		hkIntVector xyz; hkIntVector zx; zx.setOr(z, x); xyz.setOr(zx, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		v.mul(scale);
		vertexOut.setAdd(offset, v);
	}

	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
		hkIntVector x; x.setAnd(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX, value);
		hkIntVector xyz; hkIntVector zx; zx.setOr(z, x); xyz.setOr(zx, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		v.mul(scale);
		vertexOut.setAdd(offset, v);
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }

		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			q.processLeaf(leaf);
		}

		int findLeafByValue(int value) const;
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

// Defined in this unit and, under /Ob1, called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_findLeafByValue): the index of the leaf holding a value.
template <typename STORAGE>
int hkcdStaticTree::Tree<STORAGE>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec3Axis4& node = this->m_nodes[i];
		if (!(node.m_data & 1) && value == (node.m_data >> 1))
		{
			return i;
		}
	}
	return -1;
}

// Defined in this unit and called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb): decodes the AABB of a node by walking down from the root.
template <typename STORAGE>
void hkcdStaticTree::Tree<STORAGE>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec3Axis4& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + (node.m_data & 0xfe) };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getCount() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};


struct hknpShapeType
{
	enum Enum { CONVEX };
};

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkVector4f m_origin;
	hkVector4f m_direction;
};

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		enum ScaleMode
		{
			SCALE_SURFACE,
			SCALE_VERTICES
		};

		__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
		{
			m_properties = 0;
			m_flags.clear();
			m_numShapeKeyBits = 0;
			m_dispatchType = hkUint8(dispatchType);
			m_convexRadius = 0.0f;
			m_userData = 0;
		}

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		:	hknpShape(hknpCollisionDispatchType::CONVEX)
		{
			m_flags.orWith(IS_CONVEX_SHAPE);
			m_convexRadius = radius;
			m_vertices._setOffset(sizeOfBaseClass - 0x30);
			m_vertices._setSize(numVertices);
		}

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
		__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(4, radius, sizeof(hknpSphereShape))
		{
			m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
		{
			m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
			const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
			const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
			const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
			const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
			m_planes._setSize(numPlanes);
			m_planes._setOffset(verticesEnd - 0x40);
			m_faces._setSize(numFaces);
			m_faces._setOffset(planesEnd - 0x44);
			m_indices._setSize(numIndices);
			m_indices._setOffset(facesEnd - 0x48);
		}

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
};

namespace hkcdTriangleUtil
{
	__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4f& normalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vAC; vAC.setSub(vC, vA);
		normalOut.setCross(vAB, vAC);
	}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the four vertices (d == a for a triangle) and the two face planes.
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(d);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCollisionQueryDispatcherBase
{
	public:

		void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
			hknpCollisionQueryCollector* startPointCollector) const;
};

class hknpShapeUtil
{
	public:

		static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
			hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
			hkVector4f* __restrict offsetOut);
};

class hkBitField
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitField m_quadIsFlat;
};

namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryBase
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				goto shared;
			}
			hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder, vertexOut);
			return;

		shared:
			hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder.m_offset, m_sharedDecoder.m_scale, vertexOut);
		}

		__forceinline const hkUint16* getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]];
		}

		// Index of the i-th N-bit word of a stream of big-endian 64-bit words.
		template <int N>
		static __forceinline int fetchIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkcdVertex& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		// Decodes up to maxVertices vertices of a custom primitive; a quantized format is relative to the primitive's AABB.
		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const int customIndex = m_primitives[primitiveIndex].m_indices[0];
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
						hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					}
				}
				break;

				case 1:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[fetchIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitiveNumTags(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return count;
		}

		// The AABB the quantized vertices of a primitive are relative to: its leaf in the section tree.
		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (m_primitives[primitiveIndex].getType() == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		// Builds the convex shape of a custom primitive in the buffer.
		__forceinline const hknpShape* decodeCustomPrimitive(int primitiveIndex, hkUint8* buffer, hkcdVertex* vertexBuffer) const
		{
			const hkUint16* header = getCustomPrimitiveNumTags(primitiveIndex);
			hkReal radius;
			if ((header[0] >> 6) & 3)
			{
				radius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
			}
			else
			{
				radius = m_shape->m_convexRadius;
			}

			hkAabb aabb;
			if (((header[0] >> 4) & 3) == 0)
			{
				aabb.setEmpty();
			}
			else
			{
				getPrimitiveAabb(primitiveIndex, aabb);
			}

			const hkUint16 info = getCustomPrimitiveNumTags(primitiveIndex)[0];
			int numVertices = info >> 8;
			const int shapeType = info & 0xf;
			int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);
			const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();

			hknpConvexShape* shape;
			hkcdVertex* vertices;
			if (shapeType == CUSTOM_CONVEX)
			{
				hknpConvexShape* convex = new (buffer) hknpConvexShape(numAllocatedVertices, radius, sizeof(hknpConvexShape));
				convex->setMemorySizeAndFlags(0);
				vertices = convex->getVertices();
				shape = convex;
			}
			else
			{
				radius = radius * scale(0);
				shape = 0;
				vertices = vertexBuffer;
			}

			getCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

			if (shapeType == CUSTOM_SPHERE)
			{
				hknpSphereShape* sphere = new (buffer) hknpSphereShape(vertices[0], radius);
				sphere->setMemorySizeAndFlags(0);
				shape = sphere;
			}
			else if (shapeType == CUSTOM_CAPSULE)
			{
				hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(vertices[0], vertices[1], radius);
				capsule->setMemorySizeAndFlags(0);
				numVertices = 8;
				numAllocatedVertices = numVertices;
				shape = capsule;
			}

			hkcdVertex* shapeVertices = shape->getVertices();
			for (int i = 0; i < numVertices; ++i)
			{
				const hkVector4f vertex = shapeVertices[i];
				shapeVertices[i].setMul(scale, vertex);
				shapeVertices[i].setInt24W(i);
			}
if (numVertices < numAllocatedVertices)
			{
				const hkLong numUsed = numVertices;
				for (int i = numVertices; i < numAllocatedVertices; ++i)
				{
					shapeVertices[i] = shapeVertices[numUsed - 1];
				}
			}
			return shape;
		}

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int hi = m_section->getCount() - 1;
			int lo = 0;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		__forceinline void processLeaf(int primitiveIndex)
		{
			const Primitive& primitive = m_primitives[primitiveIndex];
			int numShapes(1);
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return;
			}

			const hkBool32 isTriangleOrQuad = (type == Primitive::TRIANGLE || type == Primitive::QUAD);
			__declspec(align(16)) hkUint8 shapeBuffer[2048];
			hkcdVertex customVertices[2];
			hkcdVertex vertices[4];
			const hknpShape* shape;
			if (isTriangleOrQuad)
			{
				decodeVertex(primitive.m_indices[0], vertices[0]);
				decodeVertex(primitive.m_indices[1], vertices[1]);
				decodeVertex(primitive.m_indices[2], vertices[2]);
				decodeVertex(primitive.m_indices[3], vertices[3]);
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
				triangle->m_convexRadius = m_shape->m_convexRadius;
				shape = triangle;
				if (type == Primitive::QUAD)
				{
					const hknpShapeKey quadKey = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
					if (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(quadKey >> 1))
					{
						numShapes = 2;
						hkcdVertex* triangleVertices = triangle->getVertices();
						triangleVertices[3] = triangleVertices[0];
					}
				}
			}
			else
			{
				shape = decodeCustomPrimitive(primitiveIndex, shapeBuffer, customVertices);
			}

			const hkUint16 shapeTag = getPrimitiveData(primitiveIndex)->m_value;
			for (int i = 0; i < numShapes; ++i)
			{
				const hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | i;
				const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
				if (mask && !mask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				if (i > 0)
				{
					hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
					triangle->setVertices(vertices[0], vertices[2], vertices[3]);
					triangle->m_convexRadius = m_shape->m_convexRadius;
				}

				hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
				hknpShapeQueryInfo targetShapeInfo(*m_targetShapeInfo);
				targetShapeInfo.m_parentShape = m_shape;
				targetShapeInfo.m_shapeKeyPath.appendSubKey(key, m_mesh->getBitsPerKey());
				targetShapeInfo.m_shapeConvexRadius = shape->m_convexRadius;

				if (m_queryContext->m_shapeTagCodec)
				{
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, targetShapeInfo.m_shapeKeyPath.getKey(), shape, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = m_query->m_shape;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
						targetInput.m_shape = shape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, (m_queryAndTargetSwapped == false), queryInput, targetInput))
						{
							continue;
						}
					}
				}

				if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
				{
					const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(shape);
					hknpShapeUtil::calcScalingParameters(shape->getType(), convex->getVertices(), convex->getNumberOfVertices(),
						hknpShape::ScaleMode(targetShapeInfo.m_shapeScaleMode.val()), &targetShapeInfo.m_shapeScale,
						&targetShapeInfo.m_shapeConvexRadius.ref(), &targetShapeInfo.m_shapeScaleOffset);
				}

				m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, shape, targetShapeFilterData,
					targetShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector, m_startPointCollector);
			}
		}

		__forceinline void processLeaf(const NodeContext& leaf) { processLeaf(leaf.m_node->getData()); }

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const void* m_reserved98;
		hkTransformf m_queryToTarget;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startPointCollector;
	};
}


namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryUnscaled : public ShapeCastQueryBase
	{
		__forceinline void processLeaf(const NodeContext& leaf, const hkcdRay& ray) { ShapeCastQueryBase::processLeaf(leaf); }
	};
}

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
		hkUint8 m_pad08[8];
	};

	// Casts an AABB through the tree; leaves are handed to the query with the ray.
	template <typename QUERY>
	struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		void processLeaf(const NODE_CONTEXT& leaf) const;

		hkcdRay m_ray;
		hkVector4f m_halfExtent;
		int m_selectResult;
	};

	template <typename BASE, int X>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK, typename QUERY>
		static void processLeaf(const TREE& tree, STACK&, QUERY& query, const typename TREE::NodeContext& context);
	};
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled ShapeCastQueryUnscaledT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkcdStaticTree4;

// src: PC_PDB_2019 0x1415a4900
template <>
template <>
template <>
void hkcdDynamicQueries64::AabbCastWrapperExternal<ShapeCastQueryUnscaledT>::processLeaf<hkcdStaticTree4::NodeContext>(const hkcdStaticTree4::NodeContext& leaf) const
{
	this->m_query->processLeaf(leaf, m_ray);
}
}   // namespace ns_hkcdTreeQueries_AabbCastWrapperExternal_processLeaf_hknpCompressedMeshShapeInternals
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415aba20  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:1311
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryBase_processLeaf {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS


template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
		__forceinline int getSize() const { return m_size; }
		__forceinline void _setSize(int size) { m_size = hkUint16(size); }
		__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		static __forceinline Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		__forceinline Type getType() const { return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]); }

		__forceinline hkUint8 getIndex(int i) const { return m_indices[i]; }

		hkUint8 m_indices[4];
	};

	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void decode(const T& vertex, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& output)
		{
			hkVector4f v;
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				static __declspec(align(16)) const hkUint32 maskX[4] = { 0x7ff, 0, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskY[4] = { 0, 0x7ff, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, 0x3ff, 0 };
				hkIntVector value; value.load<1>(&vertex);
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				z.setOr(z, x); z.setOr(z, y); z.convertS32ToF32(v);
			}
			else if (sizeof(T) == 8 && BITS_X == 21 && BITS_Y == 21)
			{
				static __declspec(align(16)) const hkUint32 maskX[4] = { 0x1fffff, 0, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskY[4] = { 0, 0x1fffff, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, 0x3fffff, 0 };
				hkIntVector value; value.load<2>(&vertex);
				hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				z.setOr(z, x); z.setOr(z, y);
				z.convertS32ToF32(v);
			}
			else
			{
				hkIntVector xyz; xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				xyz.convertS32ToF32(v);
			}
			output.setAddMul(offset, v, scale);
		}

		static __forceinline void decode(const T& vertex, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& output)
		{
			decode(vertex, decoder.m_offset, decoder.m_scale, output);
		}
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		static __declspec(align(16)) const hkUint32 maskX[4] = { 0x1fffff, 0, 0, 0 };
		static __declspec(align(16)) const hkUint32 maskY[4] = { 0, 0x1fffff, 0, 0 };
		static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, 0x3fffff, 0 };
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
		hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
		z.setOr(z, x); z.setOr(z, y);
		hkVector4f v; z.convertS32ToF32(v);
		vertexOut.setAddMul(offset, v, scale);
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }

		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		int findLeafByValue(int value) const;
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

template <typename STORAGE>
int hkcdStaticTree::Tree<STORAGE>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec3Axis4& node = this->m_nodes[i];
		if (!(node.m_data & 1) && value == (node.m_data >> 1))
		{
			return i;
		}
	}
	return -1;
}

template <typename STORAGE>
void hkcdStaticTree::Tree<STORAGE>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec3Axis4& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + (node.m_data & 0xfe) };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getCount() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<hkcdStaticMeshTreeBase::Section> m_sections;
	hkArray<hkcdStaticMeshTreeBase::Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};


struct hknpShapeType
{
	enum Enum { CONVEX };
};

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpShape;
class hknpHeightFieldShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector
{
	public:

		__forceinline hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
		virtual ~hknpCollisionQueryCollector() {}
		virtual void reset();
		virtual bool hasHit() const;
		virtual void addHit(const void* hit);
		virtual bool shouldStop() const;

		int m_hints;
		hkSimdFloat32 m_earlyOutThreshold;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
	public:

		__forceinline hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
		:	m_childCollector(childCollector)
		{
			m_hints = childCollector->m_hints;
			m_earlyOutThreshold = childCollector->m_earlyOutThreshold;
		}

		virtual ~hknpFlippedGetClosestPointsQueryCollector() {}
		virtual void reset();
		virtual bool hasHit() const;
		virtual void addHit(const void* hit);
		virtual int getNumHits() const;
		virtual const void* getHits() const;

		hknpCollisionQueryCollector* m_childCollector;
};

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }
		__forceinline int getSize() const { return m_size; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkReal m_maxDistanceForContactChecking;
	const hknpBody* m_body;
};

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		enum ScaleMode
		{
			SCALE_SURFACE,
			SCALE_VERTICES
		};

		__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
		{
			m_properties = 0;
			m_flags.clear();
			m_numShapeKeyBits = 0;
			m_dispatchType = hkUint8(dispatchType);
			m_convexRadius = 0.0f;
			m_userData = 0;
		}

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		:	hknpShape(hknpCollisionDispatchType::CONVEX)
		{
			m_flags.orWith(IS_CONVEX_SHAPE);
			m_convexRadius = radius;
			m_vertices._setOffset(sizeOfBaseClass - 0x30);
			m_vertices._setSize(numVertices);
		}

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
		__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(4, radius, sizeof(hknpSphereShape))
		{
			m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
		{
			m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
			const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
			const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
			const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
			const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
			m_planes._setSize(numPlanes);
			m_planes._setOffset(verticesEnd - 0x40);
			m_faces._setSize(numFaces);
			m_faces._setOffset(planesEnd - 0x44);
			m_indices._setSize(numIndices);
			m_indices._setOffset(facesEnd - 0x48);
		}

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setXYZ_W(plane, -plane.dot<3>(a));
			plane.mul(invLength);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(d);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		__forceinline void convertToSingleTriangle() { hkcdVertex* v = m_vertices.begin(); v[3] = v[0]; }
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkVector4Util::setNormalOfTriangle(plane, a, b, c);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setXYZ_W(plane, -plane.dot<3>(a));
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpHeightFieldShape : public hknpShape
{
	public:

		static void getClosestPointsImpl(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpHeightFieldShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);
};

class hknpShapeUtil
{
	public:

		static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
			hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
			hkVector4f* __restrict offsetOut);
};

class hkBitField
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		__forceinline hkBool32 isTrianglePartOfQuad(hknpShapeKey key) const { return m_quadIsFlat.getSize() && m_quadIsFlat.get(key >> 1); }
		hkBitField m_quadIsFlat;
};

namespace hknpCompressedMeshShapeInternals
{
	struct BaseUnaryQuery
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder, vertexOut);
			}
			else
			{
				hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder, vertexOut);
			}
		}

		__forceinline hknpShapeKey getPrimitiveKey(int primitiveIndex) const { return (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1); }

		__forceinline const hkUint16* getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0)];
		}

		template <int N>
		static __forceinline int fetchIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkcdVertex& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const int customIndex = m_primitives[primitiveIndex].getIndex(0);
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
						hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					}
				}
				break;

				case 1:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[fetchIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitiveNumTags(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return count;
		}

		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (m_primitives[primitiveIndex].getType() == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].getIndex(1), aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		__forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int hi = m_section->getCount() - 1;
			int lo = 0;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const void* m_reserved98;
	};

	struct GetClosestPointsToHeightFieldQueryBase : public BaseUnaryQuery
	{
		__forceinline const hknpShape* decodeCustomPrimitive(int primitiveIndex, hkUint8* buffer, hkcdVertex* vertexBuffer) const
		{
			const hkUint16* header = getCustomPrimitiveNumTags(primitiveIndex);
			hkReal radius;
			if ((header[0] >> 6) & 3)
			{
				radius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
			}
			else
			{
				radius = m_targetShape->m_convexRadius;
			}

			hkAabb aabb;
			if (((header[0] >> 4) & 3) == 0)
			{
				aabb.setEmpty();
			}
			else
			{
				getPrimitiveAabb(primitiveIndex, aabb);
			}

			const hkUint16 info = getCustomPrimitiveNumTags(primitiveIndex)[0];
			int numVertices = info >> 8;
			const int shapeType = info & 0xf;
			int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);
			const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();

			hknpConvexShape* shape;
			hkcdVertex* vertices;
			if (shapeType == CUSTOM_CONVEX)
			{
				hknpConvexShape* convex = new (buffer) hknpConvexShape(numAllocatedVertices, radius, sizeof(hknpConvexShape));
				convex->setMemorySizeAndFlags(0);
				vertices = convex->getVertices();
				shape = convex;
			}
			else
			{
				radius = radius * scale(0);
				shape = 0;
				vertices = vertexBuffer;
			}

			getCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

			if (shapeType == CUSTOM_SPHERE)
			{
				hknpSphereShape* sphere = new (buffer) hknpSphereShape(vertices[0], radius);
				sphere->setMemorySizeAndFlags(0);
				shape = sphere;
			}
			else if (shapeType == CUSTOM_CAPSULE)
			{
				hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(vertices[0], vertices[1], radius);
				capsule->setMemorySizeAndFlags(0);
				numVertices = 8;
				numAllocatedVertices = numVertices;
				shape = capsule;
			}

			hkcdVertex* shapeVertices = shape->getVertices();
			for (int i = 0; i < numVertices; ++i)
			{
				shapeVertices[i].setMul(scale, shapeVertices[i]);
				shapeVertices[i].setInt24W(i);
			}
			if (numVertices < numAllocatedVertices)
			{
				const hkLong numUsed = numVertices;
				for (int i = numVertices; i < numAllocatedVertices; ++i)
				{
					shapeVertices[i] = shapeVertices[numUsed - 1];
				}
			}
			return shape;
		}

		template <typename NODE_CONTEXT>
		unsigned int processLeaf(const NODE_CONTEXT& leaf);

		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpHeightFieldShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		hknpCollisionQueryCollector* m_collector;
		hknpClosestPointsQuery m_flippedQuery;
		hkTransformf m_queryToTarget;
		hkTransformf m_targetToQuery;
		bool m_queryAndTargetSwapped;
		int m_selectResult;
	};
}

// src: PC_PDB_2019 0x1415aba20
template <>
unsigned int hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryBase::processLeaf<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(
	const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf)
{
	const int primitiveIndex = leaf.m_node->getData();
	const Primitive& primitive = m_primitives[primitiveIndex];
	const Primitive::Type pType = m_primitives[primitiveIndex].getType();
	if (pType == Primitive::INVALID)
	{
		return 1;
	}
	int numKeys = 1;

	hkBool32 isTriangleOrQuad;
	__declspec(align(16)) hkUint8 shapeBuffer[2048];
	hkcdVertex customVertices[2];
	hkVector4f vertices[4];
	const hknpShape* queryTriangleShape;
	if (pType == Primitive::TRIANGLE || pType == Primitive::QUAD)
	{
		isTriangleOrQuad = 1;
		decodeVertex(primitive.m_indices[0], vertices[0]);
		decodeVertex(primitive.m_indices[1], vertices[1]);
		decodeVertex(primitive.m_indices[2], vertices[2]);
		decodeVertex(primitive.m_indices[3], vertices[3]);
		if (m_targetShapeInfo->m_shapeIsScaled)
		{
			const hkVector4f& scale = m_targetShapeInfo->m_shapeScale;
			const hkVector4f& offset = m_targetShapeInfo->m_shapeScaleOffset;
			for (int i = 0; i < 4; ++i)
			{
				vertices[i].mul(scale); vertices[i].add(offset);
			}
		}
		hknpTriangleShape* triangle = m_queryContext->m_queryTriangle;
		triangle->setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
		triangle->m_convexRadius = m_targetShape->m_convexRadius;
		queryTriangleShape = triangle;
		if (pType == Primitive::QUAD)
		{
			const hknpShapeKey quadKey = getPrimitiveKey(primitiveIndex);
			if (!m_targetShape->isTrianglePartOfQuad(quadKey))
			{
				numKeys = 2;
				triangle->convertToSingleTriangle();
			}
		}
	}
	else
	{
		isTriangleOrQuad = 0;
		queryTriangleShape = decodeCustomPrimitive(primitiveIndex, shapeBuffer, customVertices);
	}

	const hkUint16 targetShapeTag = getPrimitiveData(primitiveIndex)->m_value;
	m_flippedQuery = *m_query;
	m_flippedQuery.m_shape = queryTriangleShape;
	hknpFlippedGetClosestPointsQueryCollector flippedCollector(m_collector);

	for (int i = 0; i < numKeys; ++i)
	{
		const hknpShapeKey targetPrimitiveKey = getPrimitiveKey(primitiveIndex) | i;
		const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
		if (mask != 0 && !mask->isShapeKeyEnabled(targetPrimitiveKey << m_keyShift))
		{
			continue;
		}

		if (i == 1)
		{
			hknpTriangleShape* triangle = m_queryContext->m_queryTriangle;
			triangle->setVertices(vertices[0], vertices[2], vertices[3]);
			triangle->m_convexRadius = m_targetShape->m_convexRadius;
		}

		hknpShapeQueryInfo childShapeInfo(*m_targetShapeInfo);
		const int bitsPerKey = m_mesh->m_bitsPerKey;
		childShapeInfo.m_shapeKeyPath.appendSubKey(targetPrimitiveKey, bitsPerKey);
		childShapeInfo.m_shapeConvexRadius = queryTriangleShape->m_convexRadius;
		if (isTriangleOrQuad || !childShapeInfo.m_shapeIsScaled)
		{
			childShapeInfo.m_shapeIsScaled = 0;
			childShapeInfo.m_shapeScale.setAll(1.0f);
			childShapeInfo.m_shapeScaleOffset.setZero();
		}
		else
		{
			const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(queryTriangleShape);
			hknpShapeUtil::calcScalingParameters(queryTriangleShape->getType(), convex->getVertices(), convex->getNumberOfVertices(),
				hknpShape::ScaleMode(childShapeInfo.m_shapeScaleMode.val()), &childShapeInfo.m_shapeScale,
				&childShapeInfo.m_shapeConvexRadius.ref(), &childShapeInfo.m_shapeScaleOffset);
		}

		if (m_queryContext->m_shapeTagCodec)
		{
			m_flippedQuery.m_filterData = *m_targetShapeFilterData;
			m_targetShapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::GET_CLOSEST_POINTS, m_targetShapeInfo->m_body,
				m_targetShapeInfo->m_rootShape, m_targetShape, childShapeInfo.m_shapeKeyPath.getKey(), queryTriangleShape, &m_flippedQuery.m_filterData);
		}

		hknpHeightFieldShape::getClosestPointsImpl(m_queryContext, m_flippedQuery, childShapeInfo, m_queryShape,
			m_query->m_filterData, *m_queryShapeInfo, m_targetToQuery, !m_queryAndTargetSwapped, &flippedCollector);
	}
	return 1;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToHeightFieldQueryBase_processLeaf
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x1415ace00  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hkcdStaticMeshTreeBase_Section_hkcdStaticTree_hknpCompressedMeshSh {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS

// Havok 2014.1 compressed mesh shape cast (hknpCompressedMeshShape.cpp): a leaf of the mesh tree is one primitive,
// decoded into the context's target triangle (triangles and quads) or into a convex shape built on the stack
// (custom primitives), then cast against with the collision query dispatcher.


template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
		__forceinline int getSize() const { return m_size; }
		__forceinline void _setSize(int size) { m_size = hkUint16(size); }
		__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// The vertex codecs' component masks and the inverse quantization scales of the custom primitive vertex formats.
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// Vertex quantized in an integer: X and Y bits from the bottom, Z in the remaining top bits.
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
	static __forceinline void decode(const hkUint32& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<1>(&packed);
		hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
		hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setAddMul(offset, v, scale);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setAddMul(offset, v, scale);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }

		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			q.processLeaf(leaf);
		}

		int findLeafByValue(int value) const;
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

// Defined in this unit and, under /Ob1, called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_findLeafByValue): the index of the leaf holding a value.
template <typename STORAGE>
int hkcdStaticTree::Tree<STORAGE>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec3Axis4& node = this->m_nodes[i];
		if (!(node.m_data & 1) && value == (node.m_data >> 1))
		{
			return i;
		}
	}
	return -1;
}

// Defined in this unit and called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb): decodes the AABB of a node by walking down from the root.
template <typename STORAGE>
void hkcdStaticTree::Tree<STORAGE>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec3Axis4& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + (node.m_data & 0xfe) };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getCount() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};


struct hknpShapeType
{
	enum Enum { CONVEX };
};

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkVector4f m_origin;
	hkVector4f m_direction;
};

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		enum ScaleMode
		{
			SCALE_SURFACE,
			SCALE_VERTICES
		};

		__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
		{
			m_properties = 0;
			m_flags.clear();
			m_numShapeKeyBits = 0;
			m_dispatchType = hkUint8(dispatchType);
			m_convexRadius = 0.0f;
			m_userData = 0;
		}

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		:	hknpShape(hknpCollisionDispatchType::CONVEX)
		{
			m_flags.orWith(IS_CONVEX_SHAPE);
			m_convexRadius = radius;
			m_vertices._setOffset(sizeOfBaseClass - 0x30);
			m_vertices._setSize(numVertices);
		}

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
		__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(4, radius, sizeof(hknpSphereShape))
		{
			m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
		{
			m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
			const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
			const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
			const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
			const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
			m_planes._setSize(numPlanes);
			m_planes._setOffset(verticesEnd - 0x40);
			m_faces._setSize(numFaces);
			m_faces._setOffset(planesEnd - 0x44);
			m_indices._setSize(numIndices);
			m_indices._setOffset(facesEnd - 0x48);
		}

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
};

namespace hkcdTriangleUtil
{
	__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4f& normalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vAC; vAC.setSub(vC, vA);
		normalOut.setCross(vAB, vAC);
	}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the four vertices (d == a for a triangle) and the two face planes.
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(d);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCollisionQueryDispatcherBase
{
	public:

		void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
			hknpCollisionQueryCollector* startPointCollector) const;
};

class hknpShapeUtil
{
	public:

		static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
			hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
			hkVector4f* __restrict offsetOut);
};

class hkBitField
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitField m_quadIsFlat;
};

namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryBase
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder, vertexOut);
			}
			else
			{
				hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder, vertexOut);
			}
		}

		__forceinline const hkUint16* getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]];
		}

		// Index of the i-th N-bit word of a stream of big-endian 64-bit words.
		template <int N>
		static __forceinline int fetchIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkcdVertex& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		// Decodes up to maxVertices vertices of a custom primitive; a quantized format is relative to the primitive's AABB.
		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const int customIndex = m_primitives[primitiveIndex].m_indices[0];
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
						hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					}
				}
				break;

				case 1:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[fetchIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitiveNumTags(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return count;
		}

		// The AABB the quantized vertices of a primitive are relative to: its leaf in the section tree.
		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (m_primitives[primitiveIndex].getType() == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		// Builds the convex shape of a custom primitive in the buffer.
		__forceinline const hknpShape* decodeCustomPrimitive(int primitiveIndex, hkUint8* buffer, hkcdVertex* vertexBuffer) const
		{
			const hkUint16* header = getCustomPrimitiveNumTags(primitiveIndex);
			hkReal radius;
			if ((header[0] >> 6) & 3)
			{
				radius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
			}
			else
			{
				radius = m_shape->m_convexRadius;
			}

			hkAabb aabb;
			if (((header[0] >> 4) & 3) == 0)
			{
				aabb.setEmpty();
			}
			else
			{
				getPrimitiveAabb(primitiveIndex, aabb);
			}

			const hkUint16 info = getCustomPrimitiveNumTags(primitiveIndex)[0];
			int numVertices = info >> 8;
			const int shapeType = info & 0xf;
			int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);
			const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();

			hknpConvexShape* shape;
			hkcdVertex* vertices;
			if (shapeType == CUSTOM_CONVEX)
			{
				hknpConvexShape* convex = new (buffer) hknpConvexShape(numAllocatedVertices, radius, sizeof(hknpConvexShape));
				convex->setMemorySizeAndFlags(0);
				vertices = convex->getVertices();
				shape = convex;
			}
			else
			{
				radius = radius * scale(0);
				shape = 0;
				vertices = vertexBuffer;
			}

			getCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

			if (shapeType == CUSTOM_SPHERE)
			{
				hknpSphereShape* sphere = new (buffer) hknpSphereShape(vertices[0], radius);
				sphere->setMemorySizeAndFlags(0);
				shape = sphere;
			}
			else if (shapeType == CUSTOM_CAPSULE)
			{
				hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(vertices[0], vertices[1], radius);
				capsule->setMemorySizeAndFlags(0);
				numVertices = 8;
				numAllocatedVertices = numVertices;
				shape = capsule;
			}

			hkcdVertex* shapeVertices = shape->getVertices();
			for (int i = 0; i < numVertices; ++i)
			{
				hkcdVertex& vertex = shapeVertices[i]; vertex.setMul(scale, vertex);
				shapeVertices[i].setInt24W(i);
			}
if (numVertices < numAllocatedVertices)
			{
				const hkLong numUsed = numVertices;
				for (int i = numVertices; i < numAllocatedVertices; ++i)
				{
					shapeVertices[i] = shapeVertices[numUsed - 1];
				}
			}
			return shape;
		}

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int lo = 0;
			int hi = m_section->getCount() - 1;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		__forceinline void processLeaf(int primitiveIndex)
		{
			const Primitive& primitive = m_primitives[primitiveIndex];
			int numShapes = 1;
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return;
			}

			const hkBool32 isTriangleOrQuad = (type == Primitive::TRIANGLE || type == Primitive::QUAD);
			__declspec(align(16)) hkUint8 shapeBuffer[2048];
			hkcdVertex customVertices[2];
			hkcdVertex vertices[4];
			const hknpShape* shape;
			if (isTriangleOrQuad)
			{
				decodeVertex(primitive.m_indices[0], vertices[0]);
				decodeVertex(primitive.m_indices[1], vertices[1]);
				decodeVertex(primitive.m_indices[2], vertices[2]);
				decodeVertex(primitive.m_indices[3], vertices[3]);
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
				triangle->m_convexRadius = m_shape->m_convexRadius;
				shape = triangle;
				if (type == Primitive::QUAD)
				{
					const hknpShapeKey quadKey = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
					if (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(quadKey >> 1))
					{
						numShapes = 2;
						hkcdVertex* triangleVertices = triangle->getVertices();
						triangleVertices[3] = triangleVertices[0];
					}
				}
			}
			else
			{
				shape = decodeCustomPrimitive(primitiveIndex, shapeBuffer, customVertices);
			}

			const hkUint16 shapeTag = getPrimitiveData(primitiveIndex)->m_value;
			for (int i = 0; i < numShapes; ++i)
			{
				const hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | i;
				const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
				if (mask && !mask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				if (i > 0)
				{
					hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
					triangle->setVertices(vertices[0], vertices[2], vertices[3]);
					triangle->m_convexRadius = m_shape->m_convexRadius;
				}

				hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
				hknpShapeQueryInfo targetShapeInfo(*m_targetShapeInfo);
				targetShapeInfo.m_parentShape = m_shape;
				targetShapeInfo.m_shapeKeyPath.appendSubKey(key, m_mesh->getBitsPerKey());
				targetShapeInfo.m_shapeConvexRadius = shape->m_convexRadius;

				if (m_queryContext->m_shapeTagCodec)
				{
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, targetShapeInfo.m_shapeKeyPath.getKey(), shape, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = m_query->m_shape;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
						targetInput.m_shape = shape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, queryInput, targetInput))
						{
							continue;
						}
					}
				}

				if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
				{
					const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(shape);
					hknpShapeUtil::calcScalingParameters(shape->getType(), convex->getVertices(), convex->getNumberOfVertices(),
						hknpShape::ScaleMode(targetShapeInfo.m_shapeScaleMode.val()), &targetShapeInfo.m_shapeScale,
						&targetShapeInfo.m_shapeConvexRadius.ref(), &targetShapeInfo.m_shapeScaleOffset);
				}

				m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, shape, targetShapeFilterData,
					targetShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector, m_startPointCollector);
			}
		}

		__forceinline void processLeaf(const NodeContext& leaf) { processLeaf(leaf.m_node->getData()); }

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const void* m_reserved98;
		hkTransformf m_queryToTarget;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startPointCollector;
	};
}


namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryUnscaled : public ShapeCastQueryBase
	{
		__forceinline void processLeaf(const NodeContext& leaf, const hkcdRay& ray) { ShapeCastQueryBase::processLeaf(leaf); }
	};
}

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
		hkUint8 m_pad08[8];
	};

	// Casts an AABB through the tree; leaves are handed to the query with the ray.
	template <typename QUERY>
	struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		hkVector4f m_halfExtent;
		int m_selectResult;
	};

	template <typename BASE, int X>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK, typename QUERY>
		static void processLeaf(const TREE& tree, STACK&, QUERY& query, const typename TREE::NodeContext& context);
	};
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled ShapeCastQueryUnscaledT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkcdStaticTree4;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree4::Slot> hkcdStackDynamic64;

// src: PC_PDB_2019 0x1415ace00
template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 0>::processLeaf<hkcdStaticMeshTreeBase::Section,
	hkcdStackDynamic64, hkcdDynamicQueries64::AabbCastWrapperExternal<ShapeCastQueryUnscaledT> >(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdStackDynamic64&,
	hkcdDynamicQueries64::AabbCastWrapperExternal<ShapeCastQueryUnscaledT>& query, const hkcdStaticTree4::NodeContext& context)
{
	tree.processLeaf(query, context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hkcdStaticMeshTreeBase_Section_hkcdStaticTree_hknpCompressedMeshSh
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b3f10  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeriesinternals.inl:319
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hkcdStaticMeshTreeBase_ShapeCastQueryScaled {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS

// Havok 2014.1 compressed mesh shape cast (hknpCompressedMeshShape.cpp): a leaf of the mesh tree is one primitive,
// decoded into the context's target triangle (triangles and quads) or into a convex shape built on the stack
// (custom primitives), then cast against with the collision query dispatcher.


template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
		__forceinline int getSize() const { return m_size; }
		__forceinline void _setSize(int size) { m_size = hkUint16(size); }
		__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// The vertex codecs' component masks and the inverse quantization scales of the custom primitive vertex formats.
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// Vertex quantized in an integer: X and Y bits from the bottom, Z in the remaining top bits.
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
	static __forceinline void decode(const hkUint32& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<1>(&packed);
		hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
		hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setMul(v, scale);
		result.add(offset);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setMul(v, scale);
		result.add(offset);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }

		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			q.processLeaf(leaf);
		}

		int findLeafByValue(int value) const;
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

// Defined in this unit and, under /Ob1, called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_findLeafByValue): the index of the leaf holding a value.
template <typename STORAGE>
int hkcdStaticTree::Tree<STORAGE>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec3Axis4& node = this->m_nodes[i];
		if (!(node.m_data & 1) && value == (node.m_data >> 1))
		{
			return i;
		}
	}
	return -1;
}

// Defined in this unit and called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb): decodes the AABB of a node by walking down from the root.
template <typename STORAGE>
void hkcdStaticTree::Tree<STORAGE>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec3Axis4& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + (node.m_data & 0xfe) };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getCount() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};


struct hknpShapeType
{
	enum Enum { CONVEX };
};

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkVector4f m_origin;
	hkVector4f m_direction;
};

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		enum ScaleMode
		{
			SCALE_SURFACE,
			SCALE_VERTICES
		};

		__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
		{
			m_properties = 0;
			m_flags.clear();
			m_numShapeKeyBits = 0;
			m_dispatchType = hkUint8(dispatchType);
			m_convexRadius = 0.0f;
			m_userData = 0;
		}

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		:	hknpShape(hknpCollisionDispatchType::CONVEX)
		{
			m_flags.orWith(IS_CONVEX_SHAPE);
			m_convexRadius = radius;
			m_vertices._setOffset(sizeOfBaseClass - 0x30);
			m_vertices._setSize(numVertices);
		}

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
		__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(4, radius, sizeof(hknpSphereShape))
		{
			m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
		{
			m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
			const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
			const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
			const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
			const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
			m_planes._setSize(numPlanes);
			m_planes._setOffset(verticesEnd - 0x40);
			m_faces._setSize(numFaces);
			m_faces._setOffset(planesEnd - 0x44);
			m_indices._setSize(numIndices);
			m_indices._setOffset(facesEnd - 0x48);
		}

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
};

namespace hkcdTriangleUtil
{
	__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4f& normalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vAC; vAC.setSub(vC, vA);
		normalOut.setCross(vAB, vAC);
	}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the four vertices (d == a for a triangle) and the two face planes.
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(d);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCollisionQueryDispatcherBase
{
	public:

		void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
			hknpCollisionQueryCollector* startPointCollector) const;
};

class hknpShapeUtil
{
	public:

		static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
			hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
			hkVector4f* __restrict offsetOut);
};

class hkBitField
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitField m_quadIsFlat;
};

namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryBase
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				goto shared;
			}
			hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder, vertexOut);
			return;

		shared:
			hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder, vertexOut);
		}

		__forceinline const hkUint16* getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]];
		}

		// Index of the i-th N-bit word of a stream of big-endian 64-bit words.
		template <int N>
		static __forceinline int fetchIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkcdVertex& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		// Decodes up to maxVertices vertices of a custom primitive; a quantized format is relative to the primitive's AABB.
		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const int customIndex = m_primitives[primitiveIndex].m_indices[0];
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
						hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					}
				}
				break;

				case 1:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[fetchIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitiveNumTags(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return count;
		}

		// The AABB the quantized vertices of a primitive are relative to: its leaf in the section tree.
		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (m_primitives[primitiveIndex].getType() == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		// Builds the convex shape of a custom primitive in the buffer.
		__forceinline const hknpShape* decodeCustomPrimitive(int primitiveIndex, hkUint8* buffer, hkcdVertex* vertexBuffer) const
		{
			const hkUint16* header = getCustomPrimitiveNumTags(primitiveIndex);
			hkReal radius;
			if ((header[0] >> 6) & 3)
			{
				radius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
			}
			else
			{
				radius = m_shape->m_convexRadius;
			}

			hkAabb aabb;
			if (((header[0] >> 4) & 3) == 0)
			{
				aabb.setEmpty();
			}
			else
			{
				getPrimitiveAabb(primitiveIndex, aabb);
			}

			const hkUint16 info = getCustomPrimitiveNumTags(primitiveIndex)[0];
			int numVertices = info >> 8;
			const int shapeType = info & 0xf;
			int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);
			const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();

			hknpConvexShape* shape;
			hkcdVertex* vertices;
			if (shapeType == CUSTOM_CONVEX)
			{
				hknpConvexShape* convex = new (buffer) hknpConvexShape(numAllocatedVertices, radius, sizeof(hknpConvexShape));
				convex->setMemorySizeAndFlags(0);
				vertices = convex->getVertices();
				shape = convex;
			}
			else
			{
				radius = radius * scale(0);
				shape = 0;
				vertices = vertexBuffer;
			}

			getCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

			if (shapeType == CUSTOM_SPHERE)
			{
				hknpSphereShape* sphere = new (buffer) hknpSphereShape(vertices[0], radius);
				sphere->setMemorySizeAndFlags(0);
				shape = sphere;
			}
			else if (shapeType == CUSTOM_CAPSULE)
			{
				hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(vertices[0], vertices[1], radius);
				capsule->setMemorySizeAndFlags(0);
				numVertices = 8;
				numAllocatedVertices = numVertices;
				shape = capsule;
			}

			hkcdVertex* shapeVertices = shape->getVertices();
			for (int i = 0; i < numVertices; ++i)
			{
				hkcdVertex& vertex = shapeVertices[i]; vertex.setMul(scale, vertex);
				shapeVertices[i].setInt24W(i);
			}
if (numVertices < numAllocatedVertices)
			{
				const hkLong numUsed = numVertices;
				for (int i = numVertices; i < numAllocatedVertices; ++i)
				{
					shapeVertices[i] = shapeVertices[numUsed - 1];
				}
			}
			return shape;
		}

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int hi = m_section->getCount() - 1;
			int lo = 0;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		__forceinline void processLeaf(int primitiveIndex)
		{
			const Primitive& primitive = m_primitives[primitiveIndex];
			int numShapes = 1;
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return;
			}

			const hkBool32 isTriangleOrQuad = (type == Primitive::TRIANGLE || type == Primitive::QUAD);
			__declspec(align(16)) hkUint8 shapeBuffer[2048];
			hkcdVertex customVertices[2];
			hkcdVertex vertices[4];
			const hknpShape* shape;
			if (isTriangleOrQuad)
			{
				decodeVertex(primitive.m_indices[0], vertices[0]);
				decodeVertex(primitive.m_indices[1], vertices[1]);
				decodeVertex(primitive.m_indices[2], vertices[2]);
				decodeVertex(primitive.m_indices[3], vertices[3]);
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
				triangle->m_convexRadius = m_shape->m_convexRadius;
				shape = triangle;
				if (type == Primitive::QUAD)
				{
					const hknpShapeKey quadKey = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
					if (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(quadKey >> 1))
					{
						numShapes = 2;
						hkcdVertex* triangleVertices = triangle->getVertices();
						triangleVertices[3] = triangleVertices[0];
					}
				}
			}
			else
			{
				shape = decodeCustomPrimitive(primitiveIndex, shapeBuffer, customVertices);
			}

			const hkUint16 shapeTag = getPrimitiveData(primitiveIndex)->m_value;
			for (int i = 0; i < numShapes; ++i)
			{
				const hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | i;
				const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
				if (mask != 0 && !mask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				if (i > 0)
				{
					hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
					triangle->setVertices(vertices[0], vertices[2], vertices[3]);
					triangle->m_convexRadius = m_shape->m_convexRadius;
				}

				hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
				hknpShapeQueryInfo targetShapeInfo(*m_targetShapeInfo);
				targetShapeInfo.m_parentShape = m_shape;
				targetShapeInfo.m_shapeKeyPath.appendSubKey(key, m_mesh->getBitsPerKey());
				targetShapeInfo.m_shapeConvexRadius = shape->m_convexRadius;

				if (m_queryContext->m_shapeTagCodec)
				{
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, targetShapeInfo.m_shapeKeyPath.getKey(), shape, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = m_query->m_shape;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
						targetInput.m_shape = shape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, queryInput, targetInput))
						{
							continue;
						}
					}
				}

				if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
				{
					const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(shape);
					hknpShapeUtil::calcScalingParameters(shape->getType(), convex->getVertices(), convex->getNumberOfVertices(),
						hknpShape::ScaleMode(targetShapeInfo.m_shapeScaleMode.val()), &targetShapeInfo.m_shapeScale,
						&targetShapeInfo.m_shapeConvexRadius.ref(), &targetShapeInfo.m_shapeScaleOffset);
				}

				m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, shape, targetShapeFilterData,
					targetShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector, m_startPointCollector);
			}
		}

		__forceinline void processLeaf(const NodeContext& leaf) { processLeaf(leaf.m_node->getData()); }

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const void* m_reserved98;
		hkTransformf m_queryToTarget;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startPointCollector;
	};
}


namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryUnscaled : public ShapeCastQueryBase
	{
		__forceinline void processLeaf(const NodeContext& leaf, const hkcdRay& ray) { ShapeCastQueryBase::processLeaf(leaf); }
	};
}


namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryScaled : public ShapeCastQueryBase
	{
		hkcdRay m_ray;
		hkVector4f m_halfExtent;
		hkTransformf m_targetToWorldWithScale;
		int m_selectResult;
	};
}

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
		hkUint8 m_pad08[8];
	};

	// Casts an AABB through the tree; leaves are handed to the query with the ray.
	template <typename QUERY>
	struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		hkVector4f m_halfExtent;
		int m_selectResult;
	};

	template <typename BASE, int X>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK, typename QUERY>
		static void processLeaf(const TREE& tree, STACK&, QUERY& query, const typename TREE::NodeContext& context);
	};
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled ShapeCastQueryUnscaledT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkcdStaticTree4;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree4::Slot> hkcdStackDynamic64;

// src: PC_PDB_2019 0x1415b3f10
template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 0>::processLeaf<hkcdStaticMeshTreeBase::Section,
	hkcdStackDynamic64, hknpCompressedMeshShapeInternals::ShapeCastQueryScaled >(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdStackDynamic64&,
	hknpCompressedMeshShapeInternals::ShapeCastQueryScaled& query, const hkcdStaticTree4::NodeContext& context)
{
	tree.processLeaf(query, context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hkcdStaticMeshTreeBase_ShapeCastQueryScaled
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b5280  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.inl:300
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdStaticTree_Tree_processLeaf_DynamicStorage4_ShapeCastQueryScaled {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS

// Havok 2014.1 compressed mesh shape cast (hknpCompressedMeshShape.cpp): a leaf of the mesh tree is one primitive,
// decoded into the context's target triangle (triangles and quads) or into a convex shape built on the stack
// (custom primitives), then cast against with the collision query dispatcher.


template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
		__forceinline int getSize() const { return m_size; }
		__forceinline void _setSize(int size) { m_size = hkUint16(size); }
		__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// The vertex codecs' component masks and the inverse quantization scales of the custom primitive vertex formats.
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// Vertex quantized in an integer: X and Y bits from the bottom, Z in the remaining top bits.
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
	static __forceinline void decode(const hkUint32& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<1>(&packed);
		hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
		hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		v.mul(scale);
		vertexOut.setAdd(offset, v);
	}

	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		vertexOut.setAddMul(offset, v, scale);
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }

		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		template <typename QUERY>
		void processLeaf(QUERY& q, const NodeContext& leaf) const;

		int findLeafByValue(int value) const;
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

// Defined in this unit and, under /Ob1, called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_findLeafByValue): the index of the leaf holding a value.
template <typename STORAGE>
int hkcdStaticTree::Tree<STORAGE>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec3Axis4& node = this->m_nodes[i];
		if (!(node.m_data & 1) && value == (node.m_data >> 1))
		{
			return i;
		}
	}
	return -1;
}

// Defined in this unit and called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb): decodes the AABB of a node by walking down from the root.
template <typename STORAGE>
void hkcdStaticTree::Tree<STORAGE>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec3Axis4& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + (node.m_data & 0xfe) };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getCount() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};


struct hknpShapeType
{
	enum Enum { CONVEX };
};

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;

class hknpShapeKeyMask : public hkBaseObject
{
	public:

		virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
		virtual bool commitChanges() = 0;
		virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkVector4f m_origin;
	hkVector4f m_direction;
};

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		enum ScaleMode
		{
			SCALE_SURFACE,
			SCALE_VERTICES
		};

		__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
		{
			m_properties = 0;
			m_flags.clear();
			m_numShapeKeyBits = 0;
			m_dispatchType = hkUint8(dispatchType);
			m_convexRadius = 0.0f;
			m_userData = 0;
		}

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		:	hknpShape(hknpCollisionDispatchType::CONVEX)
		{
			m_flags.orWith(IS_CONVEX_SHAPE);
			m_convexRadius = radius;
			m_vertices._setOffset(sizeOfBaseClass - 0x30);
			m_vertices._setSize(numVertices);
		}

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
		__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(4, radius, sizeof(hknpSphereShape))
		{
			m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
		{
			m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
			const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
			const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
			const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
			const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
			m_planes._setSize(numPlanes);
			m_planes._setOffset(verticesEnd - 0x40);
			m_faces._setSize(numFaces);
			m_faces._setOffset(planesEnd - 0x44);
			m_indices._setSize(numIndices);
			m_indices._setOffset(facesEnd - 0x48);
		}

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
};

namespace hkcdTriangleUtil
{
	__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4f& normalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vAC; vAC.setSub(vC, vA);
		normalOut.setCross(vAB, vAC);
	}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the four vertices (d == a for a triangle) and the two face planes.
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(d);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCollisionQueryDispatcherBase
{
	public:

		void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
			hknpCollisionQueryCollector* startPointCollector) const;
};

class hknpShapeUtil
{
	public:

		static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
			hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
			hkVector4f* __restrict offsetOut);
};

class hkBitField
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitField m_quadIsFlat;
};

namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryBase
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				goto shared;
			}
			hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder.m_offset, m_decoder.m_scale, vertexOut);
			return;

		shared:
			hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder, vertexOut);
		}

		__forceinline const hkUint16* getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]];
		}

		// Index of the i-th N-bit word of a stream of big-endian 64-bit words.
		template <int N>
		static __forceinline int fetchIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkcdVertex& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		// Decodes up to maxVertices vertices of a custom primitive; a quantized format is relative to the primitive's AABB.
		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const int customIndex = m_primitives[primitiveIndex].m_indices[0];
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
						hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					}
				}
				break;

				case 1:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[fetchIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitiveNumTags(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return count;
		}

		// The AABB the quantized vertices of a primitive are relative to: its leaf in the section tree.
		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (m_primitives[primitiveIndex].getType() == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		// Builds the convex shape of a custom primitive in the buffer.
		__forceinline const hknpShape* decodeCustomPrimitive(int primitiveIndex, hkUint8* buffer, hkcdVertex* vertexBuffer) const
		{
			const hkUint16* header = getCustomPrimitiveNumTags(primitiveIndex);
			hkReal radius;
			if ((header[0] >> 6) & 3)
			{
				radius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
			}
			else
			{
				radius = m_shape->m_convexRadius;
			}

			hkAabb aabb;
			if (((header[0] >> 4) & 3) == 0)
			{
				aabb.setEmpty();
			}
			else
			{
				getPrimitiveAabb(primitiveIndex, aabb);
			}

			const hkUint16 info = getCustomPrimitiveNumTags(primitiveIndex)[0];
			int numVertices = info >> 8;
			const int shapeType = info & 0xf;
			int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);
			const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();

			hknpConvexShape* shape;
			hkcdVertex* vertices;
			if (shapeType == CUSTOM_CONVEX)
			{
				hknpConvexShape* convex = new (buffer) hknpConvexShape(numAllocatedVertices, radius, sizeof(hknpConvexShape));
				convex->setMemorySizeAndFlags(0);
				vertices = convex->getVertices();
				shape = convex;
			}
			else
			{
				radius = radius * scale(0);
				shape = 0;
				vertices = vertexBuffer;
			}

			getCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

			if (shapeType == CUSTOM_SPHERE)
			{
				hknpSphereShape* sphere = new (buffer) hknpSphereShape(vertices[0], radius);
				sphere->setMemorySizeAndFlags(0);
				shape = sphere;
			}
			else if (shapeType == CUSTOM_CAPSULE)
			{
				hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(vertices[0], vertices[1], radius);
				capsule->setMemorySizeAndFlags(0);
				numVertices = 8;
				numAllocatedVertices = numVertices;
				shape = capsule;
			}

			hkcdVertex* shapeVertices = shape->getVertices();
			for (int i = 0; i < numVertices; ++i)
			{
				const hkVector4f vertex = shapeVertices[i];
				shapeVertices[i].setMul(scale, vertex);
				shapeVertices[i].setInt24W(i);
			}
if (numVertices < numAllocatedVertices)
			{
				const hkLong numUsed = numVertices;
				for (int i = numVertices; i < numAllocatedVertices; ++i)
				{
					shapeVertices[i] = shapeVertices[numUsed - 1];
				}
			}
			return shape;
		}

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int hi = m_section->getCount() - 1;
			int lo = 0;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		__forceinline void castPrimitive(int primitiveIndex)
		{
			const Primitive& primitive = m_primitives[primitiveIndex];
			int numShapes = 1;
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return;
			}

			const hkBool32 isTriangleOrQuad = (type == Primitive::TRIANGLE || type == Primitive::QUAD);
			__declspec(align(16)) hkUint8 shapeBuffer[2048];
			hkcdVertex customVertices[2];
			hkcdVertex vertices[4];
			const hknpShape* shape;
			if (isTriangleOrQuad)
			{
				decodeVertex(primitive.m_indices[0], vertices[0]);
				decodeVertex(primitive.m_indices[1], vertices[1]);
				decodeVertex(primitive.m_indices[2], vertices[2]);
				decodeVertex(primitive.m_indices[3], vertices[3]);
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
				triangle->m_convexRadius = m_shape->m_convexRadius;
				shape = triangle;
				if (type == Primitive::QUAD)
				{
					const hknpShapeKey quadKey = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
					if (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(quadKey >> 1))
					{
						numShapes = 2;
						hkcdVertex* triangleVertices = triangle->getVertices();
						triangleVertices[3] = triangleVertices[0];
					}
				}
			}
			else
			{
				shape = decodeCustomPrimitive(primitiveIndex, shapeBuffer, customVertices);
			}

			const hkUint16 shapeTag = getPrimitiveData(primitiveIndex)->m_value;
			for (int i = 0; i < numShapes; ++i)
			{
				const hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | i;
				const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
				if (mask && !mask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				if (i > 0)
				{
					hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
					triangle->setVertices(vertices[0], vertices[2], vertices[3]);
					triangle->m_convexRadius = m_shape->m_convexRadius;
				}

				hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
				hknpShapeQueryInfo targetShapeInfo(*m_targetShapeInfo);
				targetShapeInfo.m_parentShape = m_shape;
				targetShapeInfo.m_shapeKeyPath.appendSubKey(key, m_mesh->getBitsPerKey());
				targetShapeInfo.m_shapeConvexRadius = shape->m_convexRadius;

				if (m_queryContext->m_shapeTagCodec)
				{
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, targetShapeInfo.m_shapeKeyPath.getKey(), shape, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = m_query->m_shape;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
						targetInput.m_shape = shape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, (m_queryAndTargetSwapped == false), queryInput, targetInput))
						{
							continue;
						}
					}
				}

				if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
				{
					const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(shape);
					hknpShapeUtil::calcScalingParameters(shape->getType(), convex->getVertices(), convex->getNumberOfVertices(),
						hknpShape::ScaleMode(targetShapeInfo.m_shapeScaleMode.val()), &targetShapeInfo.m_shapeScale,
						&targetShapeInfo.m_shapeConvexRadius.ref(), &targetShapeInfo.m_shapeScaleOffset);
				}

				m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, shape, targetShapeFilterData,
					targetShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector, m_startPointCollector);
			}
		}

		__forceinline void processLeaf(int primitiveIndex) { castPrimitive(primitiveIndex); }

		__forceinline void processLeaf(const NodeContext& leaf) { processLeaf(leaf.m_node->getData()); }

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const void* m_reserved98;
		hkTransformf m_queryToTarget;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startPointCollector;
	};
}


namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryScaled : public ShapeCastQueryBase
	{
		hkcdRay m_ray;
		hkVector4f m_halfExtent;
		hkTransformf m_targetToWorldWithScale;
		int m_selectResult;
	};
}

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> hkcdStaticTree4;

// src: PC_PDB_2019 0x1415b5280
template <>
template <>
void hkcdStaticTree4::processLeaf<hknpCompressedMeshShapeInternals::ShapeCastQueryScaled>(
	hknpCompressedMeshShapeInternals::ShapeCastQueryScaled& q, const hkcdStaticTree4::NodeContext& leaf) const
{
	q.processLeaf(leaf);
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_DynamicStorage4_ShapeCastQueryScaled
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b7e50  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:812
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryBase_processLeaves {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1
#define HKVOLATILE_SPECIAL_MEMBERS 1

extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];


namespace hkcdStaticTree
{
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);
	hkUint8 m_xyz[3];
};

struct Codec3Axis4 : Codec3Axis
{
	hkUint8 m_data;

	__forceinline hkUint32 isInternal() const { return m_data & 1; }
	__forceinline int getDelta() const { return m_data & 0xfe; }
	__forceinline int getData() const { return m_data >> 1; }
};

struct Codec3Axis5 : Codec3Axis
{
	hkUint8 m_hiData;
	hkUint8 m_loData;
};

template <typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;
	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;
};

class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

template <typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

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

		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	int findLeafByValue(int value) const;
	void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
};

template <typename StorageType>
int Tree<StorageType>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec& node = this->m_nodes[i];
		if (!node.isInternal() && value == node.getData())
		{
			return i;
		}
	}
	return -1;
}

template <typename StorageType>
void Tree<StorageType>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + node.getDelta() };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		static __forceinline Type getType(int a, int b, int c, int d)
		{
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == b)
			{
				return INVALID;
			}
			return QUAD;
		}

		__forceinline Type getType() const { return getType(m_indices[0], m_indices[1], m_indices[2], m_indices[3]); }
		__forceinline hkUint8 getIndex(int i) const { return m_indices[i]; }

		hkUint8 m_indices[4];
	};

	template <typename T, typename STORAGE>
	static __forceinline int fetchIndex(int index)
	{
		enum { N = sizeof(STORAGE) / sizeof(T) };
		return (N == 1) ? index : ((index & ~(N - 1)) - (index & (N - 1)) + (N - 1));
	}

	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
		enum
		{
			BITS_Z = sizeof(T) * 8 - BITS_X - BITS_Y,
			MASK_X = (1 << BITS_X) - 1,
			MASK_Y = (1 << BITS_Y) - 1,
			MASK_Z = (1 << BITS_Z) - 1
		};

		static __forceinline void setupParameters(const hkAabb& aabb, CodecParameters& config)
		{
			static __declspec(align(16)) const hkFloat32 invBitScalesBuffer[4] = {
				1.0f / hkFloat32(MASK_X),
				1.0f / hkFloat32(MASK_Y),
				1.0f / hkFloat32(MASK_Z),
				1.0f
			};
			config.m_scale.setSub(aabb.m_max, aabb.m_min);
			config.m_scale.mul(reinterpret_cast<const hkVector4f&>(invBitScalesBuffer));
			config.m_origin = aabb.m_min;
		}

		static __forceinline void decode(const T& vertex, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& output)
		{
			if (sizeof(T) == 4 && BITS_X == 11 && BITS_Y == 11)
			{
				static __declspec(align(16)) const hkUint32 maskX[4] = { 0x7ff, 0, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskY[4] = { 0, 0x7ff, 0, 0 };
				static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, 0x3ff, 0 };
				hkIntVector value; value.load<1>(reinterpret_cast<const hkUint32*>(&vertex));
				hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
				hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
				hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
				z.setOr(z, x); z.setOr(z, y); hkVector4f v; z.convertS32ToF32(v); output.setAddMul(offset, v, scale);
			}
			else
			{
				hkIntVector xyz; xyz.set(int(vertex & MASK_X), int((vertex >> BITS_X) & MASK_Y), int(vertex >> (BITS_X + BITS_Y)), 0);
				hkVector4f v; xyz.convertS32ToF32(v); output.setAddMul(offset, v, scale);
			}
		}

		static __forceinline void decode(const T& vertex, const CodecParameters& decoder, hkVector4f& output)
		{
			decode(vertex, decoder.m_origin, decoder.m_scale, output);
		}
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices { hkUint32 m_data; };
		struct Primitives { hkUint32 m_data; };
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline int getCount() const { return m_data & 0xff; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& vertex, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& output)
	{
		static __declspec(align(16)) const hkUint32 maskX[4] = { 0x1fffff, 0, 0, 0 };
		static __declspec(align(16)) const hkUint32 maskY[4] = { 0, 0x1fffff, 0, 0 };
		static __declspec(align(16)) const hkUint32 maskZ[4] = { 0, 0, 0x3fffff, 0 };
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&vertex));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, reinterpret_cast<const hkIntVector&>(maskZ));
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, reinterpret_cast<const hkIntVector&>(maskY));
		hkIntVector x; x.setAnd(value, reinterpret_cast<const hkIntVector&>(maskX));
		z.setOr(z, x); z.setOr(z, y);
		hkVector4f v; z.convertS32ToF32(v);
		output.setAddMul(offset, v, scale);
	}

	static __forceinline void decode(const hkUint64& vertex, const CodecParameters& decoder, hkVector4f& output)
	{
		decode(vertex, decoder.m_origin, decoder.m_scale, output);
	}
};

template <typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRunData
{
	hkUint16 m_value;
	__forceinline operator hkUint16() const { return m_value; }
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hknpCompressedMeshShapeTreeDataRunData m_value;
	hkUint8 m_index;
	hkUint8 m_count;

	__forceinline int getIndex() const { return m_index; }
	__forceinline int getCount() const { return m_count; }
	__forceinline const hknpCompressedMeshShapeTreeDataRunData& getValue() const { return m_value; }
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> PackedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> SharedCodec;
		typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5> Custom16Codec;

		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline const Primitive& getPrimitive(int primitiveIndex) const { return m_primitives[primitiveIndex]; }
		__forceinline Primitive::Type getPrimitiveType(int primitiveIndex) const { return getPrimitive(primitiveIndex).getType(); }

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				SharedCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedParms, vertexOut);
			}
			else
			{
				PackedCodec::decode(m_packedVertices[index], m_packedParms, vertexOut);
			}
		}

		__forceinline void decodePrimitive(int primitiveIndex, hkVector4f* verticesOut) const
		{
			const Primitive& p = getPrimitive(primitiveIndex);
			decodeVertex(p.getIndex(0), verticesOut[0]);
			decodeVertex(p.getIndex(1), verticesOut[1]);
			decodeVertex(p.getIndex(2), verticesOut[2]);
			decodeVertex(p.getIndex(3), verticesOut[3]);
		}

		__forceinline hkUint32 getPrimitiveKey(int primitiveIndex, int triIndex = 0) const
		{
			return (hkUint32(m_sectionIndex) << 8) | (primitiveIndex << 1) | triIndex;
		}

		__forceinline const hkUint16* getCustomPrimitive(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0)];
		}

		__forceinline int getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return (getCustomPrimitive(primitiveIndex)[0] >> 6) & 3;
		}

		__forceinline int getCustomPrimitiveCompressionMode(int primitiveIndex) const
		{
			return (getCustomPrimitive(primitiveIndex)[0] >> 4) & 3;
		}

		__forceinline int getCustomPrimitiveType(int primitiveIndex) const
		{
			return getCustomPrimitive(primitiveIndex)[0] & 0xf;
		}

		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (getPrimitiveType(primitiveIndex) == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].getIndex(1), aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		template <typename CODEC, typename T>
		__forceinline void decompressCustomPrimitiveVertices(const CodecParameters& parms, int numVertices, const T* inputs, hkVector4f* __restrict verticesOut) const
		{
			int i = 0;
			for (; i < numVertices - 1; i += 2)
			{
				CODEC::decode(inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i)], parms, verticesOut[i]);
				CODEC::decode(inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(i + 1)], parms, verticesOut[i + 1]);
			}
			for (int j = i; j < numVertices; ++j)
			{
				CODEC::decode(inputs[hkcdStaticMeshTreeBase::fetchIndex<T, hkUint64>(j)], parms, verticesOut[j]);
			}
		}

		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, hkVector4f* verticesOut, int maxVertices) const
		{
			const int customIndex = m_primitives[primitiveIndex].getIndex(0);
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
			case 0:
				{
					decompressCustomPrimitiveVertices<SharedCodec, hkUint64>(m_sharedParms, count, &m_sharedVertices[dataOffset], verticesOut);
				}
				break;

			case 1:
				{
					CodecParameters config;
					PackedCodec::setupParameters(aabb, config);
					decompressCustomPrimitiveVertices<PackedCodec, hkUint32>(config, count, reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;

			case 2:
				{
					CodecParameters config;
					Custom16Codec::setupParameters(aabb, config);
					decompressCustomPrimitiveVertices<Custom16Codec, hkUint16>(config, count, reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]), verticesOut);
				}
				break;

			default:
				{
					if (1)
					{
						char assertBuf[512];
						hkErrStream ostr(assertBuf, sizeof(assertBuf));
						ostr << "Compression method #" << getCustomPrimitiveCompressionMode(primitiveIndex) << " not implemented";
						if (hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499))
						{
							__debugbreak();
						}
					}
				}
				break;
			}
			return count;
		}

		__forceinline const hknpCompressedMeshShapeTreeDataRunData& getPrimitiveData(int primitiveIndex) const
		{
			const DataRunType* runs = m_primitiveDataRuns;
			const DataRunType* found = 0;
			int bounds[2];
			bounds[0] = 0;
			bounds[1] = m_section->m_dataRuns.getCount() - 1;
			int n = bounds[1] - bounds[0] + 1;
			while (n > 4)
			{
				const int mid = (bounds[0] + bounds[1]) >> 1;
				const int offset = primitiveIndex - runs[mid].getIndex();
				if (offset >= 0)
				{
					if (offset < runs[mid].getCount())
					{
						return runs[mid].getValue();
					}
					bounds[0] = mid + 1;
				}
				else
				{
					bounds[1] = mid;
				}
				n = bounds[1] - bounds[0] + 1;
			}
			const DataRunType* run = &runs[bounds[0]];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->getIndex();
				if (offset >= 0 && offset < run->getCount())
				{
					found = run;
					break;
				}
			}
			return found->getValue();
		}
	};

	struct BaseBinaryQuery
	{
		Decoder m_decoders[2];
	};
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpShapeType
{
	enum Enum
	{
		CONVEX = 0,
		CONVEX_POLYTOPE = 1,
		SPHERE = 2,
		CAPSULE = 3,
		TRIANGLE = 4
	};
};

extern const hknpShapeType::Enum hknpCompressedMeshShapeInternals_s_customPrimitiveToShapeType[];

typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
struct hknpBodyId : public hknpBodyIdBase
{
	enum Preset { INVALID_BODY_ID = 0x7fffffff };
	__forceinline hknpBodyId() {}
	__forceinline hknpBodyId(const hknpBodyIdBase& h) : hknpBodyIdBase(h) {}
	__forceinline hknpBodyId(Preset p) : hknpBodyIdBase(p) {}
	__forceinline explicit hknpBodyId(int v) : hknpBodyIdBase(v) {}
};

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;
struct hknpMaterialId : public hknpMaterialIdBase
{
	enum Preset { INVALID_MATERIAL_ID = 0xffff };
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId(const hknpMaterialIdBase& h) : hknpMaterialIdBase(h) {}
	__forceinline hknpMaterialId(Preset p) : hknpMaterialIdBase(p) {}
	__forceinline explicit hknpMaterialId(int v) : hknpMaterialIdBase(v) {}
};

typedef hkUint32 hknpShapeKey;

class hknpBody
{
public:
	__forceinline hknpBodyId getId() const { return m_id; }
	hkUint8 m_reserved00[0x60];
	hknpBodyId m_id;
};

class hknpShape : public hkReferencedObject
{
public:
	enum ScaleMode
	{
		SCALE_SURFACE,
		SCALE_VERTICES
	};

	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_dispatchType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	const hkRefCountedProperties* m_properties;
};

class hknpCompressedMeshShape : public hknpShape
{
public:
};

class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;

class hknpShapeKeyMask : public hkBaseObject
{
public:
	virtual void setShapeKeyEnabled(hknpShapeKey key, bool isEnabled) = 0;
	virtual bool commitChanges() = 0;
	virtual bool isShapeKeyEnabled(hknpShapeKey key) const = 0;
};

struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
	__forceinline hknpShapeKeyPath() { reset(); }
	__forceinline void reset() { m_key = 0xffffffff; m_size = 0; }
	__forceinline hknpShapeKey getKey() const { return m_key; }

	__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
	{
		return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
	}

	__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
	{
		m_key = makeKey(subKey, subKeySize);
		m_size += subKeySize;
	}

	hknpShapeKey m_key;
	int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline void setFromInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
	struct FilterInput
	{
		hknpQueryFilterData m_filterData;
		hkPadSpu<const hknpBody*> m_body;
		hkPadSpu<const hknpShape*> m_rootShape;
		hkPadSpu<const hknpShape*> m_parentShape;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<const hknpShape*> m_shape;
	};

	virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
		const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
	virtual void init();
	virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
		const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
		hknpQueryFilterData* filterDataInOut) const;
};


struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkPadSpu<float> m_maxDistance;
	hkPadSpu<const hknpBody*> m_body;
};

struct hknpCollisionResult
{
	struct BodyInfo
	{
		__forceinline BodyInfo() {}

		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<hknpShapeKey> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	__forceinline hknpCollisionResult() { clear(); }

	__forceinline void clear()
	{
		m_position.setZero();
		m_normal.setZero();
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
		m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::invalid();
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
		m_queryType = hknpCollisionQueryType::UNDEFINED;
		m_hitResult = 0;
	}

	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;

	__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

class hknpShapeUtil
{
public:
	static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
		hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
		hkVector4f* __restrict offsetOut);
};

namespace hkcdGsk
{
	enum GetClosestPointStatus
	{
		STATUS_OK_NOT_PENTRATING = 0,
		STATUS_OK_PENETRATING = 1,
		STATUS_PD_HEURISTIC_SAMPLING = 2,
		STATUS_PD_OUT_OF_MEMORY = 3,
		STATUS_OK_FLAG = 4,
		STATUS_PD_DISTANCE_TOO_BIG = 5,
		STATUS_PENETRATING = 6,
		STATUS_PD_UNSOLVABLE = 7
	};

	struct GetClosestPointInput
	{
		__forceinline GetClosestPointInput()
		:	m_handlePenetration(1),
			m_coreCollisionTolerance(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>()),
			m_terminationGrowthRate(1.4f)
		{
		}

		hkTransformf m_aTb;
		hkPadSpu<hkUint32> m_handlePenetration;
		hkSimdFloat32 m_coreCollisionTolerance;
		hkPadSpu<float> m_terminationGrowthRate;
	};

	struct GetClosestPointOutput
	{
		hkSimdFloat32 m_distance;
		hkVector4f m_normalInA;
		hkVector4f m_pointAinA;
	};

	struct Cache
	{
		hkUint8 m_vertexIds[4];
		hkUint8 m_dimAb;
	};

	GetClosestPointStatus getClosestPoint(const hkcdVertex* vertsA, int numVertsA, const hkcdVertex* vertsB, int numVertsB,
		const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

static __forceinline void hkcdPointTriangleProject(
	hkVector4fParameter point,
	hkVector4fParameter vA,
	hkVector4fParameter vB,
	hkVector4fParameter vC,
	hkVector4f& closestPointOut)
{
	hkVector4f zero; zero.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
	hkVector4f one; one.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

	hkVector4f ab; ab.setSub(vB, vA);
	hkVector4f bc; bc.setSub(vC, vB);
	hkVector4f ca; ca.setSub(vA, vC);
	hkVector4f ap; ap.setSub(point, vA);
	hkVector4f bp; bp.setSub(point, vB);
	hkVector4f cp; cp.setSub(point, vC);

	hkVector4f normal; normal.setCross(ab, bc);
	hkVector4f c0; c0.setCross(ab, ap);
	hkVector4f c1; c1.setCross(bc, bp);
	hkVector4f c2; c2.setCross(ca, cp);

	hkVector4f dots;
	hkVector4Util::dot3_3vs3(c0, normal, c1, normal, c2, normal, dots);

	if (dots.greater(zero).allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		hkSimdFloat32 ratio; ratio.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(normal.dot<3>(ap), normal.lengthSquared<3>());
		closestPointOut.setSubMul(point, normal, ratio);
	}
	else
	{
		hkVector4f edgeLenSq;
		hkVector4Util::dot3_3vs3(ab, ab, bc, bc, ca, ca, edgeLenSq);
		hkVector4f proj;
		hkVector4Util::dot3_3vs3(ap, ab, bp, bc, cp, ca, proj);
		hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, edgeLenSq);
		t.setClamped(t, zero, one);

		hkVector4f d0; d0.setSubMul(ap, ab, t.getComponent<0>());
		hkVector4f d1; d1.setSubMul(bp, bc, t.getComponent<1>());
		hkVector4f d2; d2.setSubMul(cp, ca, t.getComponent<2>());

		hkVector4f best; best.setSelect(d0.lengthSquared<3>().less(d1.lengthSquared<3>()), d0, d1);
		best.setSelect(best.lengthSquared<3>().less(d2.lengthSquared<3>()), best, d2);

		closestPointOut.setSub(point, best);
	}
}

static __forceinline void getClosestPointsConvexConvex(
	const hkcdVertex* verticesA, int numVerticesA, const hknpQueryFilterData& filterDataA, const hknpShapeQueryInfo& shapeInfoA,
	const hkcdVertex* verticesB, int numVerticesB, const hknpQueryFilterData& filterDataB, const hknpShapeQueryInfo& shapeInfoB,
	const hkTransformf& aToB, hknpCollisionQueryCollector* collector)
{
	const hkcdVertex* vertsA = verticesA;
	const hkcdVertex* vertsB = verticesB;
	if (shapeInfoA.m_shapeIsScaled)
	{
		hkcdVertex* scaledA = hkAllocateStack<hkcdVertex>(numVerticesA);
		for (hkLong i = 0; i < numVerticesA; ++i)
		{
			const hkcdVertex& vIn = verticesA[i];
			hkVector4f v;
			v.setMul(shapeInfoA.m_shapeScale, vIn);
			v.add(shapeInfoA.m_shapeScaleOffset);
			scaledA[i].setXYZ_W(v, vIn);
		}
		vertsA = scaledA;
	}
	if (shapeInfoB.m_shapeIsScaled)
	{
		hkcdVertex* scaledB = hkAllocateStack<hkcdVertex>(numVerticesB);
		for (hkLong i = 0; i < numVerticesB; ++i)
		{
			const hkcdVertex& vIn = verticesB[i];
			hkVector4f v;
			v.setMul(shapeInfoB.m_shapeScale, vIn);
			v.add(shapeInfoB.m_shapeScaleOffset);
			scaledB[i].setXYZ_W(v, vIn);
		}
		vertsB = scaledB;
	}

	const float radiusBf = shapeInfoB.m_shapeConvexRadius;
	const float radiusAf = shapeInfoA.m_shapeConvexRadius;
	const hkSimdFloat32 radiusB = hkSimdFloat32::fromFloat(radiusBf);
	const hkSimdFloat32 radiusA = hkSimdFloat32::fromFloat(radiusAf);
	const hkSimdFloat32 sumRadius = radiusA + radiusB;

	hkVector4f normal; normal.setZero();
	hkVector4f position; position.setZero();
	hkSimdFloat32 distance = collector->getEarlyOutThreshold();
	bool hit;

	if (numVerticesA == 1 && numVerticesB == 3)
	{
		hkVector4f pointInB;
		pointInB._setTransformedPos(aToB, vertsA[0]);
		hkVector4f closestPoint;
		hkcdPointTriangleProject(pointInB, vertsB[0], vertsB[1], vertsB[2], closestPoint);

		hkVector4f delta; delta.setSub(pointInB, closestPoint);
		hkSimdFloat32 dist = delta.normalizeWithLength<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
		dist = dist - sumRadius;
		if (dist.isLess(distance))
		{
			hit = true;
			normal = delta;
			position.setAddMul(closestPoint, delta, radiusB);
			distance = dist;
		}
		else
		{
			hit = false;
		}
	}
	else
	{
		hkcdGsk::GetClosestPointInput input;
		input.m_aTb = aToB;

		hkcdGsk::Cache cache;
		*reinterpret_cast<hkUint32*>(cache.m_vertexIds) = 0;
		cache.m_dimAb = 0x41;

		hkcdGsk::GetClosestPointOutput output;
		hkcdGsk::GetClosestPointStatus status = hkcdGsk::getClosestPoint(vertsB, numVerticesB, vertsA, numVerticesA, input, &cache, output);
		hkSimdFloat32 dist = output.m_distance - sumRadius;
		if (status <= hkcdGsk::STATUS_OK_FLAG && dist.isLess(distance))
		{
			hit = true;
			position.setSubMul(output.m_pointAinA, output.m_normalInA, radiusB);
			distance = dist;
			normal.setNeg<4>(output.m_normalInA);
		}
		else
		{
			hit = false;
		}
	}

	if (shapeInfoB.m_shapeIsScaled)
	{
		hkDeallocateStack(const_cast<hkcdVertex*>(vertsB), numVerticesB);
	}
	if (shapeInfoA.m_shapeIsScaled)
	{
		hkDeallocateStack(const_cast<hkcdVertex*>(vertsA), numVerticesA);
	}

	if (hit)
	{
		hknpCollisionResult result;
		result.m_fraction = distance.getReal();
		result.m_queryType = hknpCollisionQueryType::GET_CLOSEST_POINTS;
		result.m_position._setTransformedPos(*shapeInfoB.m_shapeToWorld, position);
		result.m_normal._setRotatedDir(shapeInfoB.m_shapeToWorld->getRotation(), normal);
		result.m_queryBodyInfo.m_bodyId = shapeInfoA.m_body ? shapeInfoA.m_body->getId() : hknpBodyId::invalid();
		result.m_queryBodyInfo.m_shapeKey = shapeInfoA.m_shapeKeyPath.getKey();
		result.m_queryBodyInfo.m_shapeMaterialId = filterDataA.m_materialId;
		result.m_queryBodyInfo.m_shapeCollisionFilterInfo = filterDataA.m_collisionFilterInfo;
		result.m_queryBodyInfo.m_shapeUserData = filterDataA.m_userData;
		result.m_hitBodyInfo.m_bodyId = shapeInfoB.m_body ? shapeInfoB.m_body->getId() : hknpBodyId::invalid();
		result.m_hitBodyInfo.m_shapeKey = shapeInfoB.m_shapeKeyPath.getKey();
		result.m_hitBodyInfo.m_shapeMaterialId = filterDataB.m_materialId;
		result.m_hitBodyInfo.m_shapeCollisionFilterInfo = filterDataB.m_collisionFilterInfo;
		result.m_hitBodyInfo.m_shapeUserData = filterDataB.m_userData;
		collector->addHit(result);
	}
}

namespace hknpCompressedMeshShapeInternals
{
static __forceinline int decodePrimitiveVertices(
	const hknpCompressedMeshShapeTree::Decoder& decoder,
	int primitiveIndex,
	hkcdStaticMeshTreeBase::Primitive::Type pType,
	hkcdVertex* __restrict verticesOut,
	int* __restrict numVerticesOut,
	float defaultConvexRadius,
	float* __restrict convexRadiusOut)
{
	int numKeys = 1;
	float convexRadius = defaultConvexRadius;
	if (pType != hkcdStaticMeshTreeBase::Primitive::CUSTOM)
	{
		decoder.decodePrimitive(primitiveIndex, verticesOut);
		verticesOut[0].setInt24W(0);
		verticesOut[1].setInt24W(1);
		verticesOut[2].setInt24W(2);
		verticesOut[3].setInt24W(3);
		if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
		{
			numKeys = 2;
			verticesOut[4] = verticesOut[0];
			verticesOut[5] = verticesOut[2];
			verticesOut[6] = verticesOut[3];
			verticesOut[7] = verticesOut[0];
			verticesOut[3] = verticesOut[0];
			verticesOut[0].setInt24W(0);
			verticesOut[1].setInt24W(1);
			verticesOut[2].setInt24W(2);
			verticesOut[3].setInt24W(0);
			verticesOut[4].setInt24W(0);
			verticesOut[5].setInt24W(1);
			verticesOut[6].setInt24W(2);
			verticesOut[7].setInt24W(0);
		}
		*numVerticesOut = 4;
	}
	else
	{
		hkAabb aabb;
		if (decoder.getCustomPrimitiveCompressionMode(primitiveIndex) == 0)
		{
			aabb.setEmpty();
		}
		else
		{
			decoder.getPrimitiveAabb(primitiveIndex, aabb);
		}

		int numVertices = decoder.getCustomPrimitiveVertices(primitiveIndex, aabb, verticesOut, 112);
		for (int i = 0; i < numVertices; ++i)
		{
			verticesOut[i].setInt24W(i);
		}
		while (numVertices & 3)
		{
			verticesOut[numVertices] = verticesOut[numVertices - 1];
			++numVertices;
		}
		*numVerticesOut = numVertices;

		if (decoder.getCustomPrimitiveNumTags(primitiveIndex))
		{
			convexRadius = reinterpret_cast<const hkHalf*>(&decoder.getCustomPrimitive(primitiveIndex)[2])->getReal();
		}
	}
	*convexRadiusOut = convexRadius;
	return numKeys;
}

struct BaseBinaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery
{
	int m_bitsShiftA;
	int m_bitsShiftB;

	__forceinline bool filterPrimitiveKeyInA(hknpShapeKey key, const hknpShapeKeyMask* mask) const
	{
		return mask && !mask->isShapeKeyEnabled(key << m_bitsShiftA);
	}
	__forceinline bool filterPrimitiveKeyInB(hknpShapeKey key, const hknpShapeKeyMask* mask) const
	{
		return mask && !mask->isShapeKeyEnabled(key << m_bitsShiftB);
	}
};

struct GetClosestPointsToMeshQueryBase : BaseBinaryQuery
{
	hknpCollisionQueryContext* m_queryContext;
	const hknpClosestPointsQuery* m_query;
	const hknpCompressedMeshShape* m_queryShape;
	const hknpShapeQueryInfo* m_queryShapeInfo;
	const hknpShapeTagCodec* m_queryShapeTagCodec;
	const hknpCompressedMeshShape* m_targetShape;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpShapeTagCodec* m_targetShapeTagCodec;
	const hknpQueryFilterData* m_targetShapeFilterData;
	hkTransformf m_queryToTarget;
	hkTransformf m_targetToQuery;
	bool m_queryAndTargetSwapped;
	hknpCollisionQueryCollector* m_collector;

	template <typename NodeContextType>
	void processLeaves(const NodeContextType& leafA, const NodeContextType& leafB);
};
} // namespace hknpCompressedMeshShapeInternals

// src: PC_PDB_2019 0x1415b7e50
template <>
void hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryBase::processLeaves<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(
	const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leafA,
	const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leafB)
{
	typedef hkcdStaticMeshTreeBase::Primitive Primitive;

	int primitiveIndex[2];
	primitiveIndex[0] = leafA->getData();
	primitiveIndex[1] = leafB->getData();

	Primitive::Type pType[2];
	pType[0] = m_decoders[0].getPrimitiveType(primitiveIndex[0]);
	pType[1] = m_decoders[1].getPrimitiveType(primitiveIndex[1]);
	if (pType[0] == Primitive::INVALID || pType[1] == Primitive::INVALID)
	{
		return;
	}

	hkcdVertex vertexBuffer[2][112];
	const hkcdVertex* vertices[2] = { vertexBuffer[0], vertexBuffer[1] };
	int numVertices[2];
	int numKeys[2];
	float convexRadius[2];
	hkUint16 shapeTag[2];
	const hknpCompressedMeshShape* shapes[2] = { m_queryShape, m_targetShape };

	for (int i = 0; i < 2; ++i)
	{
		shapeTag[i] = m_decoders[i].getPrimitiveData(primitiveIndex[i]);
		numKeys[i] = decodePrimitiveVertices(m_decoders[i], primitiveIndex[i], pType[i], vertexBuffer[i], &numVertices[i], shapes[i]->m_convexRadius, &convexRadius[i]);
	}

	for (int i = 0; i < numKeys[0]; ++i)
	{
		const hknpShapeKey keyA = m_decoders[0].getPrimitiveKey(primitiveIndex[0], i);
		if (filterPrimitiveKeyInA(keyA, m_queryShapeInfo->m_shapeKeyMask))
		{
			continue;
		}

		hknpShapeQueryInfo queryChildShapeInfo; queryChildShapeInfo.setFromInfo(*m_queryShapeInfo);
		queryChildShapeInfo.m_shapeKeyPath.appendSubKey(keyA, m_decoders[0].m_mesh->m_bitsPerKey);
		queryChildShapeInfo.m_shapeConvexRadius = convexRadius[0];

		if (i == 1)
		{
			vertices[0] = &vertexBuffer[0][4];
		}

		for (int j = 0; j < numKeys[1]; ++j)
		{
			const hknpShapeKey keyB = m_decoders[1].getPrimitiveKey(primitiveIndex[1], j);
			if (filterPrimitiveKeyInB(keyB, m_targetShapeInfo->m_shapeKeyMask))
			{
				continue;
			}

			hknpQueryFilterData queryShapeFilterData = m_query->m_filterData;
			hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
			hknpShapeQueryInfo targetChildShapeInfo; targetChildShapeInfo.setFromInfo(*m_targetShapeInfo);
			targetChildShapeInfo.m_shapeKeyPath.appendSubKey(keyB, m_decoders[1].m_mesh->m_bitsPerKey);
			targetChildShapeInfo.m_shapeConvexRadius = convexRadius[1];

			if (m_queryContext->m_shapeTagCodec)
			{
				m_queryShapeTagCodec->decode(shapeTag[0], hknpCollisionQueryType::GET_CLOSEST_POINTS, m_queryShapeInfo->m_body,
					m_queryShapeInfo->m_rootShape, m_queryShape, queryChildShapeInfo.m_shapeKeyPath.getKey(), 0, &queryShapeFilterData);
				m_targetShapeTagCodec->decode(shapeTag[1], hknpCollisionQueryType::GET_CLOSEST_POINTS, m_targetShapeInfo->m_body,
					m_targetShapeInfo->m_rootShape, m_targetShape, targetChildShapeInfo.m_shapeKeyPath.getKey(), 0, &targetChildShapeFilterData);

				if (m_query->m_filter)
				{
					hknpCollisionFilter::FilterInput shapeFilterInputA;
					shapeFilterInputA.m_filterData = queryShapeFilterData;
					shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
					shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
					shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
					shapeFilterInputA.m_shapeKey = queryChildShapeInfo.m_shapeKeyPath.getKey();
					shapeFilterInputA.m_shape = 0;

					hknpCollisionFilter::FilterInput shapeFilterInputB;
					shapeFilterInputB.m_filterData = targetChildShapeFilterData;
					shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
					shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
					shapeFilterInputB.m_parentShape = m_targetShape;
					shapeFilterInputB.m_shapeKey = targetChildShapeInfo.m_shapeKeyPath.getKey();
					shapeFilterInputB.m_shape = 0;

					if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB))
					{
						continue;
					}
				}
			}

			if (j == 1)
			{
				vertices[1] = &vertexBuffer[1][4];
			}

			hknpShapeQueryInfo* shapeInfos[2] = { &queryChildShapeInfo, &targetChildShapeInfo };
			for (int k = 0; k < 2; ++k)
			{
				hknpShapeQueryInfo* shapeInfo = shapeInfos[k];
				if (pType[k] == Primitive::CUSTOM && shapeInfo->m_shapeIsScaled)
				{
					hknpShapeUtil::calcScalingParameters(
						hknpCompressedMeshShapeInternals_s_customPrimitiveToShapeType[m_decoders[k].getCustomPrimitiveType(primitiveIndex[k])],
						vertices[k],
						numVertices[k],
						hknpShape::ScaleMode(shapeInfo->m_shapeScaleMode.val()),
						&shapeInfo->m_shapeScale,
						&shapeInfo->m_shapeConvexRadius.ref(),
						&shapeInfo->m_shapeScaleOffset);
				}
			}

			getClosestPointsConvexConvex(
				vertices[0], numVertices[0], queryShapeFilterData, queryChildShapeInfo,
				vertices[1], numVertices[1], targetChildShapeFilterData, targetChildShapeInfo,
				m_queryToTarget, m_collector);
		}
	}
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryBase_processLeaves
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x1415c6b80  Havok/geometry/internal/algorithms/treequeries/hkcdtreequeries.inl:14
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
namespace ns_hkcdTreeQueries_unary_hkcdStaticMeshTreeBase_Section_hkcdStaticTree_Tree_DynamicStorage5_Slot_ClosestFromAabbWrapper {
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: Geometry/Internal/DataStructures/StaticTree (hkcdStaticTree, hkcdTreeQueries) as used by
// hknpCompressedMeshShape (hkcdStaticMeshTreeBase::Section).

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 4 bytes: 4 bits per side and axis relative to the parent, plus 8 bits of data.
	struct Aabb4BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		__forceinline int getDelta() const { return m_data & 0xfe; }

		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, hkcdStaticTree_Codec3Axis_v_mask);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}

		hkUint8 m_xyz[3];
		hkUint8 m_data;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getDelta();
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis4>
	{
	};
}

struct hkcdStaticMeshTreeBase
{
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
	};
};

namespace hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

namespace hknpCompressedMeshShapeInternals
{
	// The collector the closest-points queries report to; its early-out distance sits at +0x10.
	struct ClosestPointsCollector
	{
		void* m_vtable;
		hkSimdReal m_earlyOutDistance;
	};

	struct GetClosestPointsToConvexQueryBase
	{
		hkUint32 processLeaf(int key);

		ClosestPointsCollector* m_collector;
	};

	struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
	{
		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& leaf, const hkAabb& aabb, hkSimdReal& AabbAabbDistanceSquared);

		// Per-child node filter the AABB-distance wrappers call after their distance test; every node is enabled here.
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& node) const
		{
			return true;
		}
	};
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children) { return query.template processChildren<TREE>(children); }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Member::call(query, children); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline hkSimdReal AabbAabbDistanceSquared(const NODE_CONTEXT& context) const
		{
			hkVector4 emin; emin.setSub(context.m_aabb.m_min, m_extents);
			hkVector4 emax; emax.setAdd(context.m_aabb.m_max, m_extents);
			hkVector4 cp; cp.setMax(emin, m_center);
			cp.setMin(emax, cp);
			return m_center.distanceToSquared(cp);
		}

		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return AabbAabbDistanceSquared(context).isLessEqual(m_distanceSquared) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal d0 = AabbAabbDistanceSquared(children[0]);
			const hkSimdReal d1 = AabbAabbDistanceSquared(children[1]);
			const int mask = ((d0.isLessEqual(m_distanceSquared) && this->m_query->isNodeEnabled(children[0])) ? 1 : 0) | ((d1.isLessEqual(m_distanceSquared) && this->m_query->isNodeEnabled(children[1])) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = d1.isLess(d0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_aabb, m_distanceSquared);
		}

		hkAabb m_aabb;
		hkVector4 m_center;
		hkVector4 m_extents;
		hkSimdReal m_distanceSquared;
		int m_selectResult;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

// Defined in this unit (hknpCompressedMeshShape.cpp) and, under /Ob1, called out of line (hknpCompressedMeshShapeInternals_GetClosestPointsToConvexQueryUnscaled_processLeaf): reports the
// leaf's primitive and tightens the search distance to the collector's early-out distance.
template <typename NODE_CONTEXT>
hkUint32 hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled::processLeaf(const NODE_CONTEXT& leaf, const hkAabb& aabb, hkSimdReal& AabbAabbDistanceSquared)
{
	const hkUint32 result = GetClosestPointsToConvexQueryBase::processLeaf(leaf.m_node->m_data >> 1);
	hkSimdReal distance; distance.setMax(hkSimdReal::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutDistance);
	AabbAabbDistanceSquared = distance * distance;
	return result;
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
	if (!query.processNode(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;	// neither child is closer than the current best: take the next slot from the stack
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = query.m_selectResult;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}

	popNode:
		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

// src: PC_PDB_2019 0x1415c6b80
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<hkcdStaticMeshTreeBase::Section, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromAabbWrapper<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled> >(const hkcdStaticMeshTreeBase::Section& tree, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stackInstance, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromAabbWrapper<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled>& query);
}   // namespace ns_hkcdTreeQueries_unary_hkcdStaticMeshTreeBase_Section_hkcdStaticTree_Tree_DynamicStorage5_Slot_ClosestFromAabbWrapper
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")

// @f4 0x1415e5280  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.inl:67
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_FLOAT_MAX")
#pragma push_macro("HK_REAL_MAX")
namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_getCustomPrimitiveInfos {
// src: PC_PDB_2019 0x1415e5280 (hknpCompressedMeshShapeInternals::GeometryProvider::getCustomPrimitiveInfos,
//      compressed/hknpcompressedmeshshapeinternals.inl:67-192; layouts from the PDB facts in hklayout.h)
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1 SDK, Common/Base/Math/Functions/hkMathFuncs.h:21 and Common/Base/Math/Header/hkMathHeaderAliases2.h:117
#define HK_FLOAT_MAX 3.40282e+38f
#define HK_REAL_MAX HK_FLOAT_MAX


// src: Havok 2014.1 SDK, Common/Base/Container/RelArray/hkRelArray.h and hkRelArray.inl:26-29,41-44,53-56
template <typename T>
class hkRelArray
{
	public:
		__forceinline hkUint16 getSize() const { return m_size; }
		__forceinline const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
		__forceinline const T& operator[](int index) const { const T* ptr = reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); return ptr[index]; }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// src: Havok 2014.1 SDK, Geometry/Internal/Types/hkcdVertex.h:14,27
class hkcdVertex : public hkVector4f
{
	public:
		__forceinline int getId() const { return getInt16W(); }
};

class hknpConvexShape;

// src: PC_PDB_2019 hknpShape (size 0x30)
class hkRefCountedProperties;
class hknpShape : public hkReferencedObject
{
	public:
		enum FlagsEnum { IS_CONVEX_SHAPE = 1 };
		enum ScaleMode { SCALE_SURFACE = 0, SCALE_VERTICES = 1 };

		virtual ~hknpShape();
		virtual hknpShapeType::Enum getType() const;

		// shape/hknpshape.inl:146
		__forceinline const hknpConvexShape* asConvexShape() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;	// 0x10
		hkUint8 m_numShapeKeyBits;				// 0x12
		hkUint8 m_dispatchType;					// 0x13
		hkReal m_convexRadius;					// 0x14
		hkUint64 m_userData;					// 0x18
		hkRefCountedProperties* m_properties;						// 0x20
		hkUint8 m_pad28[8];
};

// src: PC_PDB_2019 hknpConvexShape (size 0x40)
class hknpConvexShape : public hknpShape
{
	public:
		__forceinline const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }

		hkRelArray<hkcdVertex> m_vertices;	// 0x30
		hkUint8 m_pad34[0xc];
};

// shape/hknpshape.inl:146
__forceinline const hknpConvexShape* hknpShape::asConvexShape() const
{
	return m_flags.get(IS_CONVEX_SHAPE) ? static_cast<const hknpConvexShape*>(this) : 0;
}

// src: PC_PDB_2019 hknpConvexPolytopeShape (size 0x50)
class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:
		hkUint32 m_planes;		// 0x40 hkRelArray<hkVector4f>
		hkUint32 m_faces;		// 0x44
		hkUint32 m_indices;		// 0x48
		hkUint32 m_pad4c;
};

// src: PC_PDB_2019 hknpCapsuleShape (size 0x70)
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:
		hkVector4f m_a;	// 0x50
		hkVector4f m_b;	// 0x60
};

// src: PC_PDB_2019 hknpDecoratorShape (size 0x40)
class hknpDecoratorShape : public hknpShape
{
	public:
		const hknpShape* m_coreShape;	// 0x30
		int m_coreShapeSize;			// 0x38
};

// src: PC_PDB_2019 hknpScaledConvexShapeBase (size 0x60)
class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
	public:
		hknpScaledConvexShapeBase(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode);

		// scaled/hknpscaledconvexshape.inl:86
		__forceinline void scaleVertex(const hkVector4f& vertex, hkVector4f& scaledVertexOut) const
		{
			scaledVertexOut.setAddMul(m_translation, vertex, m_scale);
		}

		hkVector4f m_scale;			// 0x40
		hkVector4f m_translation;	// 0x50
};

// src: PC_PDB_2019 hknpShapeInstance (size 0x80)
struct hknpShapeInstance
{
	enum Flags { HAS_TRANSLATION = 0x2, HAS_ROTATION = 0x4, HAS_SCALE = 0x8, FLIP_ORIENTATION = 0x10, SCALE_SURFACE = 0x20, IS_ENABLED = 0x40 };

	__forceinline const hkTransformf& getTransform() const { return m_transform; }
	__forceinline const hkVector4f& getScale() const { return m_scale; }
	__forceinline const hknpShape* getShape() const { return m_shape.val(); }
	__forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
	__forceinline hknpShape::ScaleMode getScaleMode() const
	{
		return (getFlags() & SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
	}

	hkTransformf m_transform;			// 0x00
	hkVector4f m_scale;					// 0x40
	hkRefPtr<const hknpShape> m_shape;	// 0x50
	hkUint16 m_shapeTag;				// 0x58
	hkUint16 m_destructionTag;			// 0x5a
	hkUint8 m_padding[30];				// 0x5c
};

// src: PC_PDB_2019 hknpCompressedMeshShapeCinfo (size 0x38; virtual order from hknpDefaultCompressedMeshShapeCinfo's vftable)
class hknpCompressedMeshShapeCinfo
{
	public:
		virtual ~hknpCompressedMeshShapeCinfo();
		virtual int getNumVertices() const = 0;
		virtual int getNumTriangles() const = 0;
		virtual void getVertex(int vertexIndex, hkVector4f& vertexOut) const = 0;
		virtual void getIndices(int triangleIndex, int* indices) const = 0;
		virtual hkUint16 getTriangleShapeTag(int triangleIndex) const = 0;
		virtual int getNumConvexShapes() const = 0;
		virtual const hknpShapeInstance& getConvexShape(int index) const = 0;
		virtual hkUint16 getConvexShapeTag(int index) const = 0;

		hkReal m_convexRadius;								// 0x08
		hkBool m_mergeCoplanarTriangles;					// 0x0c
		hkReal m_mergeCoplanarTrianglesTolerance;			// 0x10
		hkBool m_flagInteriorTriangles;						// 0x14
		hkReal m_triangleDegeneracyTolerance;				// 0x18
		hkReal m_maxConvexShapeError;						// 0x1c
		hkBool m_preserveVertexOrder;						// 0x20
		hkBool m_optimizeForSpeed;							// 0x21
		hkArray<hkUint32>* m_triangleIndexToShapeKeyMap;	// 0x28
		hkArray<hkUint8>* m_triangleIndexToVertexOrderMap;	// 0x30
};

// src: PC_PDB_2019 hknpConvexShapeUtil
class hknpConvexShapeUtil
{
	public:
		static int __cdecl getNumberOfUniqueVertices(const hknpConvexShape* shape);
};


// src: PC_PDB_2019 hkcdStaticMeshTreeBase::BuildCustomInfos (size 0x40)
struct hkcdStaticMeshTreeBase
{
	enum CompressionMode { CM_GLOBAL = 0, CM_LOCAL_4 = 1, CM_LOCAL_2 = 2, CM_AUTO = 3 };

	struct BuildCustomInfos
	{
		hkAabb m_aabb;							// 0x00
		int m_numVertices;						// 0x20
		int m_customType;						// 0x24
		hkUint8 m_layerData;					// 0x28
		hkFixedInplaceArray<hkUint16, 3> m_tags;	// 0x2c
		hkReal m_maxError;						// 0x38
		CompressionMode m_compression;			// 0x3c
	};
};

// src: PC_PDB_2019 hknpCompressedMeshShapeInternals (compressed/hknpcompressedmeshshapeinternals.h:124,154; .inl:216)
struct hknpCompressedMeshShapeInternals
{
	union F32I32
	{
		float m_f32;
		int m_i32;
	};

	static __forceinline hkInt16 encode16(const hkReal& x)
	{
		F32I32 roundingFactor; roundingFactor.m_i32 = 0x3f808000;
		F32I32 value; value.m_f32 = roundingFactor.m_f32 * x;
		return hkInt16(value.m_i32 >> 16);
	}

	struct GeometryProvider
	{
		struct PrimitiveCache
		{
			// compressed/hknpcompressedmeshshapeinternals.h:155
			__forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(PrimitiveCache)); }
			__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(PrimitiveCache)); }

			// compressed/hknpcompressedmeshshapeinternals.h:157
			PrimitiveCache() { m_aabb.setEmpty(); }

			hkAabb m_aabb;					// 0x00
			hkArray<hkVector4f> m_vertices;	// 0x20
		};

		void getCustomPrimitiveInfos(int primitiveIndex, hkcdStaticMeshTreeBase::BuildCustomInfos& buildInfo) const;

		const hknpCompressedMeshShapeCinfo& m_cInfo;	// 0x00
		mutable hkArray<PrimitiveCache*> m_primitiveCaches;		// 0x08
	};
};

void hknpCompressedMeshShapeInternals::GeometryProvider::getCustomPrimitiveInfos(int primitiveIndex, hkcdStaticMeshTreeBase::BuildCustomInfos& buildInfo) const
{
	const hknpShapeInstance& instance = m_cInfo.getConvexShape(primitiveIndex);
	const hknpConvexShape* convexShape = instance.getShape()->asConvexShape();
	hkVector4f scale = instance.getScale();

	if (m_cInfo.m_maxConvexShapeError < HK_REAL_MAX)
	{
		buildInfo.m_compression = hkcdStaticMeshTreeBase::CM_AUTO;
		buildInfo.m_maxError = m_cInfo.m_maxConvexShapeError;
	}
	else
	{
		buildInfo.m_compression = hkcdStaticMeshTreeBase::CM_LOCAL_4;
	}

	PrimitiveCache* primitiveCache = m_primitiveCaches[primitiveIndex];
	hkReal convexRadius = convexShape->m_convexRadius;
	const bool isSphere = hknpConvexShapeUtil::getNumberOfUniqueVertices(convexShape) == 1;
	const bool isCapsule = convexShape->getType() == hknpShapeType::CAPSULE;

	if (isSphere)
	{
		convexRadius *= scale(0);

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			hkVector4f center;
			center.setMul(convexShape->getVertices()[0], scale.getComponent<0>());
			center.setTransformedPos(instance.getTransform(), center);
			primitiveCache->m_vertices.pushBack(center);
			primitiveCache->m_aabb.setFromCenterRadius(center, hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 0;
	}
	else if (isCapsule)
	{
		convexRadius *= scale(0);

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			const hknpCapsuleShape* capsule = static_cast<const hknpCapsuleShape*>(convexShape);
			primitiveCache->m_vertices.setSize(2);
			hkVector4f scaledVertexA; scaledVertexA.setMul(capsule->m_a, scale);
			primitiveCache->m_vertices[0].setTransformedPos(instance.getTransform(), scaledVertexA);
			hkVector4f scaledVertexB; scaledVertexB.setMul(capsule->m_b, scale);
			primitiveCache->m_vertices[1].setTransformedPos(instance.getTransform(), scaledVertexB);
			primitiveCache->m_aabb.setFromLine(primitiveCache->m_vertices[0], primitiveCache->m_vertices[1]);
			primitiveCache->m_aabb.expandBy(hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 1;
	}
	else
	{
		hknpScaledConvexShapeBase scaledShape(convexShape, scale, instance.getScaleMode());
		convexRadius = scaledShape.m_convexRadius;

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			const hkcdVertex* vertices = convexShape->getVertices().begin();
			const int numVerticesPadded = convexShape->getVertices().getSize();

			primitiveCache->m_vertices.setSize(numVerticesPadded);

			int numVertices = 0;
			int lastIndex = -1;
			for (int i = 0; i < numVerticesPadded; i++, numVertices++)
			{
				if (lastIndex == vertices[i].getId())
				{
					break;
				}
				lastIndex = vertices[i].getId();

				hkVector4f scaledVertex;
				scaledShape.scaleVertex(vertices[i], scaledVertex);
				primitiveCache->m_vertices[numVertices].setTransformedPos(instance.getTransform(), scaledVertex);
				primitiveCache->m_aabb.includePoint(primitiveCache->m_vertices[numVertices]);
			}

			primitiveCache->m_vertices.setSize(numVertices);
			primitiveCache->m_aabb.expandBy(hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 2;
	}

	if (convexRadius != m_cInfo.m_convexRadius || isSphere || isCapsule)
	{
		buildInfo.m_tags.pushBack(encode16(convexRadius));
	}

	buildInfo.m_aabb = primitiveCache->m_aabb;
	buildInfo.m_numVertices = primitiveCache->m_vertices.getSize();
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_getCustomPrimitiveInfos
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_FLOAT_MAX")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x1415f7700  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapeinternalsqueries.inl:554
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryBase_processLeaf_int {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS

// Havok 2014.1 compressed mesh shape cast (hknpCompressedMeshShape.cpp): a leaf of the mesh tree is one primitive,
// decoded into the context's target triangle (triangles and quads) or into a convex shape built on the stack
// (custom primitives), then cast against with the collision query dispatcher.


template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
		__forceinline int getSize() const { return m_size; }
		__forceinline void _setSize(int size) { m_size = hkUint16(size); }
		__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// The vertex codecs' component masks and the inverse quantization scales of the custom primitive vertex formats.
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// Vertex quantized in an integer: X and Y bits from the bottom, Z in the remaining top bits.
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
	static __forceinline void decode(const hkUint32& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<1>(&packed);
		hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
		hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
		hkIntVector x; x.setAnd(hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX, value);
		hkIntVector xyz; hkIntVector zx; zx.setOr(z, x); xyz.setOr(zx, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setAddMul(offset, v, scale);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		vertexOut.setAddMul(offset, v, scale);
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }

		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			q.processLeaf(leaf);
		}

		int findLeafByValue(int value) const;
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

// Defined in this unit and, under /Ob1, called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_findLeafByValue): the index of the leaf holding a value.
template <typename STORAGE>
int hkcdStaticTree::Tree<STORAGE>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec3Axis4& node = this->m_nodes[i];
		if (!(node.m_data & 1) && value == (node.m_data >> 1))
		{
			return i;
		}
	}
	return -1;
}

// Defined in this unit and called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb): decodes the AABB of a node by walking down from the root.
template <typename STORAGE>
void hkcdStaticTree::Tree<STORAGE>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec3Axis4& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + (node.m_data & 0xfe) };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getCount() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};



typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;


struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkVector4f m_origin;
	hkVector4f m_direction;
};

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		enum ScaleMode
		{
			SCALE_SURFACE,
			SCALE_VERTICES
		};

		__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
		{
			m_properties = 0;
			m_flags.clear();
			m_numShapeKeyBits = 0;
			m_dispatchType = hkUint8(dispatchType);
			m_convexRadius = 0.0f;
			m_userData = 0;
		}

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		:	hknpShape(hknpCollisionDispatchType::CONVEX)
		{
			m_flags.orWith(IS_CONVEX_SHAPE);
			m_convexRadius = radius;
			m_vertices._setOffset(sizeOfBaseClass - 0x30);
			m_vertices._setSize(numVertices);
		}

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
		__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(4, radius, sizeof(hknpSphereShape))
		{
			m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
		{
			m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
			const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
			const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
			const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
			const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
			m_planes._setSize(numPlanes);
			m_planes._setOffset(verticesEnd - 0x40);
			m_faces._setSize(numFaces);
			m_faces._setOffset(planesEnd - 0x44);
			m_indices._setSize(numIndices);
			m_indices._setOffset(facesEnd - 0x48);
		}

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
};

namespace hkcdTriangleUtil
{
	__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4f& normalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vAC; vAC.setSub(vC, vA);
		normalOut.setCross(vAB, vAC);
	}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the four vertices (d == a for a triangle) and the two face planes.
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(d);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCollisionQueryDispatcherBase
{
	public:

		void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
			hknpCollisionQueryCollector* startPointCollector) const;
};

class hknpShapeUtil
{
	public:

		static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
			hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
			hkVector4f* __restrict offsetOut);
};

class hkBitField
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitField m_quadIsFlat;
};

namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryBase
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				goto shared;
			}
			hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder.m_offset, m_decoder.m_scale, vertexOut);
			return;

		shared:
			hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder.m_offset, m_sharedDecoder.m_scale, vertexOut);
		}

		__forceinline const hkUint16* getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]];
		}

		// Index of the i-th N-bit word of a stream of big-endian 64-bit words.
		template <int N>
		static __forceinline int fetchIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkcdVertex& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		// Decodes up to maxVertices vertices of a custom primitive; a quantized format is relative to the primitive's AABB.
		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const int customIndex = m_primitives[primitiveIndex].m_indices[0];
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
						hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					}
				}
				break;

				case 1:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[fetchIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitiveNumTags(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return count;
		}

		// The AABB the quantized vertices of a primitive are relative to: its leaf in the section tree.
		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (m_primitives[primitiveIndex].getType() == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		// Builds the convex shape of a custom primitive in the buffer.
		__forceinline const hknpShape* decodeCustomPrimitive(int primitiveIndex, hkUint8* buffer, hkcdVertex* vertexBuffer) const
		{
			const hkUint16* header = getCustomPrimitiveNumTags(primitiveIndex);
			hkReal radius;
			if ((header[0] >> 6) & 3)
			{
				radius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
			}
			else
			{
				radius = m_shape->m_convexRadius;
			}

			hkAabb aabb;
			if (((header[0] >> 4) & 3) == 0)
			{
				aabb.setEmpty();
			}
			else
			{
				getPrimitiveAabb(primitiveIndex, aabb);
			}

			const hkUint16 info = getCustomPrimitiveNumTags(primitiveIndex)[0];
			int numVertices = info >> 8;
			const int shapeType = info & 0xf;
			int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);
			const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();

			hknpConvexShape* shape;
			hkcdVertex* vertices;
			if (shapeType == CUSTOM_CONVEX)
			{
				hknpConvexShape* convex = new (buffer) hknpConvexShape(numAllocatedVertices, radius, sizeof(hknpConvexShape));
				convex->setMemorySizeAndFlags(0);
				vertices = convex->getVertices();
				shape = convex;
			}
			else
			{
				radius = radius * scale(0);
				shape = 0;
				vertices = vertexBuffer;
			}

			getCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

			if (shapeType == CUSTOM_SPHERE)
			{
				hknpSphereShape* sphere = new (buffer) hknpSphereShape(vertices[0], radius);
				sphere->setMemorySizeAndFlags(0);
				shape = sphere;
			}
			else if (shapeType == CUSTOM_CAPSULE)
			{
				hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(vertices[0], vertices[1], radius);
				capsule->setMemorySizeAndFlags(0);
				numVertices = 8;
				numAllocatedVertices = numVertices;
				shape = capsule;
			}

			hkcdVertex* shapeVertices = shape->getVertices();
			for (int i = 0; i < numVertices; ++i)
			{
				const hkVector4f vertex = shapeVertices[i];
				shapeVertices[i].setMul(scale, vertex);
				shapeVertices[i].setInt24W(i);
			}
if (numVertices < numAllocatedVertices)
			{
				const hkLong numUsed = numVertices;
				for (int i = numVertices; i < numAllocatedVertices; ++i)
				{
					shapeVertices[i] = shapeVertices[numUsed - 1];
				}
			}
			return shape;
		}

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int hi = m_section->getCount() - 1;
			int lo = 0;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		__forceinline void castPrimitive(int primitiveIndex)
		{
			const Primitive& primitive = m_primitives[primitiveIndex];
			int numShapes(1);
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return;
			}

			const hkBool32 isTriangleOrQuad = (type == Primitive::TRIANGLE || type == Primitive::QUAD);
			__declspec(align(16)) hkUint8 shapeBuffer[2048];
			hkcdVertex customVertices[2];
			hkcdVertex vertices[4];
			const hknpShape* shape;
			if (isTriangleOrQuad)
			{
				decodeVertex(primitive.m_indices[0], vertices[0]);
				decodeVertex(primitive.m_indices[1], vertices[1]);
				decodeVertex(primitive.m_indices[2], vertices[2]);
				decodeVertex(primitive.m_indices[3], vertices[3]);
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
				triangle->m_convexRadius = m_shape->m_convexRadius;
				shape = triangle;
				if (type == Primitive::QUAD)
				{
					const hknpShapeKey quadKey = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
					if (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(quadKey >> 1))
					{
						numShapes = 2;
						hkcdVertex* triangleVertices = triangle->getVertices();
						triangleVertices[3] = triangleVertices[0];
					}
				}
			}
			else
			{
				shape = decodeCustomPrimitive(primitiveIndex, shapeBuffer, customVertices);
			}

			const hkUint16 shapeTag = getPrimitiveData(primitiveIndex)->m_value;
			for (int i = 0; i < numShapes; ++i)
			{
				const hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | i;
				const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
				if (mask && !mask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				if (i > 0)
				{
					hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
					triangle->setVertices(vertices[0], vertices[2], vertices[3]);
					triangle->m_convexRadius = m_shape->m_convexRadius;
				}

				hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
				hknpShapeQueryInfo targetShapeInfo(*m_targetShapeInfo);
				targetShapeInfo.m_parentShape = m_shape;
				targetShapeInfo.m_shapeKeyPath.appendSubKey(key, m_mesh->getBitsPerKey());
				targetShapeInfo.m_shapeConvexRadius = shape->m_convexRadius;

				if (m_queryContext->m_shapeTagCodec)
				{
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, targetShapeInfo.m_shapeKeyPath.getKey(), shape, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = m_query->m_shape;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
						targetInput.m_shape = shape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, (m_queryAndTargetSwapped == false), queryInput, targetInput))
						{
							continue;
						}
					}
				}

				if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
				{
					const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(shape);
					hknpShapeUtil::calcScalingParameters(shape->getType(), convex->getVertices(), convex->getNumberOfVertices(),
						hknpShape::ScaleMode(targetShapeInfo.m_shapeScaleMode.val()), &targetShapeInfo.m_shapeScale,
						&targetShapeInfo.m_shapeConvexRadius.ref(), &targetShapeInfo.m_shapeScaleOffset);
				}

				m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, shape, targetShapeFilterData,
					targetShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector, m_startPointCollector);
			}
		}

		__forceinline void castLeafShape(int primitiveIndex) { castPrimitive(primitiveIndex); }

		void processLeaf(int primitiveIndex);

		__forceinline void processLeaf(const NodeContext& leaf) { processLeaf(leaf.m_node->getData()); }

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const void* m_reserved98;
		hkTransformf m_queryToTarget;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startPointCollector;
	};
}

// src: PC_PDB_2019 0x1415f7700
void hknpCompressedMeshShapeInternals::ShapeCastQueryBase::processLeaf(int primitiveIndex)
{
	castLeafShape(primitiveIndex);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryBase_processLeaf_int
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415f8a70  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.h:452
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryUnscaled_processLeaf {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS

// Havok 2014.1 compressed mesh shape cast (hknpCompressedMeshShape.cpp): a leaf of the mesh tree is one primitive,
// decoded into the context's target triangle (triangles and quads) or into a convex shape built on the stack
// (custom primitives), then cast against with the collision query dispatcher.


template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
		__forceinline int getSize() const { return m_size; }
		__forceinline void _setSize(int size) { m_size = hkUint16(size); }
		__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// The vertex codecs' component masks and the inverse quantization scales of the custom primitive vertex formats.
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// Vertex quantized in an integer: X and Y bits from the bottom, Z in the remaining top bits.
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
	static __forceinline void decode(const hkUint32& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<1>(&packed);
		hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
		hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX);
		hkIntVector xyz; hkIntVector zx; zx.setOr(z, x); xyz.setOr(zx, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setMul(v, scale);
		result.add(offset);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
		hkIntVector xyz; hkIntVector zx; zx.setOr(z, x); xyz.setOr(zx, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		vertexOut.setAddMul(offset, v, scale);
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }

		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			q.processLeaf(leaf);
		}

		int findLeafByValue(int value) const;
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

// Defined in this unit and, under /Ob1, called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_findLeafByValue): the index of the leaf holding a value.
template <typename STORAGE>
int hkcdStaticTree::Tree<STORAGE>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec3Axis4& node = this->m_nodes[i];
		if (!(node.m_data & 1) && value == (node.m_data >> 1))
		{
			return i;
		}
	}
	return -1;
}

// Defined in this unit and called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb): decodes the AABB of a node by walking down from the root.
template <typename STORAGE>
void hkcdStaticTree::Tree<STORAGE>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec3Axis4& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + (node.m_data & 0xfe) };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getCount() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};



typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector;


struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkVector4f m_origin;
	hkVector4f m_direction;
};

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		enum ScaleMode
		{
			SCALE_SURFACE,
			SCALE_VERTICES
		};

		__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
		{
			m_properties = 0;
			m_flags.clear();
			m_numShapeKeyBits = 0;
			m_dispatchType = hkUint8(dispatchType);
			m_convexRadius = 0.0f;
			m_userData = 0;
		}

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		:	hknpShape(hknpCollisionDispatchType::CONVEX)
		{
			m_flags.orWith(IS_CONVEX_SHAPE);
			m_convexRadius = radius;
			m_vertices._setOffset(sizeOfBaseClass - 0x30);
			m_vertices._setSize(numVertices);
		}

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
		__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(4, radius, sizeof(hknpSphereShape))
		{
			m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
		{
			m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
			const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
			const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
			const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
			const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
			m_planes._setSize(numPlanes);
			m_planes._setOffset(verticesEnd - 0x40);
			m_faces._setSize(numFaces);
			m_faces._setOffset(planesEnd - 0x44);
			m_indices._setSize(numIndices);
			m_indices._setOffset(facesEnd - 0x48);
		}

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
};

namespace hkcdTriangleUtil
{
	__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4f& normalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vAC; vAC.setSub(vC, vA);
		normalOut.setCross(vAB, vAC);
	}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the four vertices (d == a for a triangle) and the two face planes.
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(d);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCollisionQueryDispatcherBase
{
	public:

		void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
			hknpCollisionQueryCollector* startPointCollector) const;
};

class hknpShapeUtil
{
	public:

		static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
			hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
			hkVector4f* __restrict offsetOut);
};

class hkBitField
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitField m_quadIsFlat;
};

namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryBase
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				goto shared;
			}
			hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder, vertexOut);
			return;

		shared:
			hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder, vertexOut);
		}

		__forceinline const hkUint16* getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].m_indices[0]];
		}

		// Index of the i-th N-bit word of a stream of big-endian 64-bit words.
		template <int N>
		static __forceinline int fetchIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkcdVertex& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		// Decodes up to maxVertices vertices of a custom primitive; a quantized format is relative to the primitive's AABB.
		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const int customIndex = m_primitives[primitiveIndex].m_indices[0];
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
						hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					}
				}
				break;

				case 1:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[fetchIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitiveNumTags(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return count;
		}

		// The AABB the quantized vertices of a primitive are relative to: its leaf in the section tree.
		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (m_primitives[primitiveIndex].getType() == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		// Builds the convex shape of a custom primitive in the buffer.
		__forceinline const hknpShape* decodeCustomPrimitive(int primitiveIndex, hkUint8* buffer, hkcdVertex* vertexBuffer) const
		{
			const hkUint16* header = getCustomPrimitiveNumTags(primitiveIndex);
			hkReal radius;
			if ((header[0] >> 6) & 3)
			{
				radius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
			}
			else
			{
				radius = m_shape->m_convexRadius;
			}

			hkAabb aabb;
			if (((header[0] >> 4) & 3) == 0)
			{
				aabb.setEmpty();
			}
			else
			{
				getPrimitiveAabb(primitiveIndex, aabb);
			}

			const hkUint16 info = getCustomPrimitiveNumTags(primitiveIndex)[0];
			int numVertices = info >> 8;
			const int shapeType = info & 0xf;
			int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);
			const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();

			hknpConvexShape* shape;
			hkcdVertex* vertices;
			if (shapeType == CUSTOM_CONVEX)
			{
				hknpConvexShape* convex = new (buffer) hknpConvexShape(numAllocatedVertices, radius, sizeof(hknpConvexShape));
				convex->setMemorySizeAndFlags(0);
				vertices = convex->getVertices();
				shape = convex;
			}
			else
			{
				radius = radius * scale(0);
				shape = 0;
				vertices = vertexBuffer;
			}

			getCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

			if (shapeType == CUSTOM_SPHERE)
			{
				hknpSphereShape* sphere = new (buffer) hknpSphereShape(vertices[0], radius);
				sphere->setMemorySizeAndFlags(0);
				shape = sphere;
			}
			else if (shapeType == CUSTOM_CAPSULE)
			{
				hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(vertices[0], vertices[1], radius);
				capsule->setMemorySizeAndFlags(0);
				numVertices = 8;
				numAllocatedVertices = numVertices;
				shape = capsule;
			}

			hkcdVertex* shapeVertices = shape->getVertices();
			for (int i = 0; i < numVertices; ++i)
			{
				const hkVector4f vertex = shapeVertices[i];
				shapeVertices[i].setMul(scale, vertex);
				shapeVertices[i].setInt24W(i);
			}
if (numVertices < numAllocatedVertices)
			{
				const hkLong numUsed = numVertices;
				for (int i = numVertices; i < numAllocatedVertices; ++i)
				{
					shapeVertices[i] = shapeVertices[numUsed - 1];
				}
			}
			return shape;
		}

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int hi = m_section->getCount() - 1;
			int lo = 0;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		__forceinline void castPrimitive(int primitiveIndex)
		{
			const Primitive& primitive = m_primitives[primitiveIndex];
			int numShapes = 1;
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return;
			}

			const hkBool32 isTriangleOrQuad = (type == Primitive::TRIANGLE || type == Primitive::QUAD);
			__declspec(align(16)) hkUint8 shapeBuffer[2048];
			hkcdVertex customVertices[2];
			hkcdVertex vertices[4];
			const hknpShape* shape;
			if (isTriangleOrQuad)
			{
				decodeVertex(primitive.m_indices[0], vertices[0]);
				decodeVertex(primitive.m_indices[1], vertices[1]);
				decodeVertex(primitive.m_indices[2], vertices[2]);
				decodeVertex(primitive.m_indices[3], vertices[3]);
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
				triangle->m_convexRadius = m_shape->m_convexRadius;
				shape = triangle;
				if (type == Primitive::QUAD)
				{
					const hknpShapeKey quadKey = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1);
					if (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(quadKey >> 1))
					{
						numShapes = 2;
						hkcdVertex* triangleVertices = triangle->getVertices();
						triangleVertices[3] = triangleVertices[0];
					}
				}
			}
			else
			{
				shape = decodeCustomPrimitive(primitiveIndex, shapeBuffer, customVertices);
			}

			const hkUint16 shapeTag = getPrimitiveData(primitiveIndex)->m_value;
			for (int i = 0; i < numShapes; ++i)
			{
				const hknpShapeKey key = (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1) | i;
				const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
				if (mask && !mask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				if (i > 0)
				{
					hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
					triangle->setVertices(vertices[0], vertices[2], vertices[3]);
					triangle->m_convexRadius = m_shape->m_convexRadius;
				}

				hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
				hknpShapeQueryInfo targetShapeInfo(*m_targetShapeInfo);
				targetShapeInfo.m_parentShape = m_shape;
				targetShapeInfo.m_shapeKeyPath.appendSubKey(key, m_mesh->getBitsPerKey());
				targetShapeInfo.m_shapeConvexRadius = shape->m_convexRadius;

				if (m_queryContext->m_shapeTagCodec)
				{
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, targetShapeInfo.m_shapeKeyPath.getKey(), shape, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = m_query->m_shape;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
						targetInput.m_shape = shape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, queryInput, targetInput))
						{
							continue;
						}
					}
				}

				if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
				{
					const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(shape);
					hknpShapeUtil::calcScalingParameters(shape->getType(), convex->getVertices(), convex->getNumberOfVertices(),
						hknpShape::ScaleMode(targetShapeInfo.m_shapeScaleMode.val()), &targetShapeInfo.m_shapeScale,
						&targetShapeInfo.m_shapeConvexRadius.ref(), &targetShapeInfo.m_shapeScaleOffset);
				}

				m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, shape, targetShapeFilterData,
					targetShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector, m_startPointCollector);
			}
		}

		__forceinline void castPrimitiveShape(int primitiveIndex) { castPrimitive(primitiveIndex); }
		__forceinline void processLeaf(int primitiveIndex) { castPrimitiveShape(primitiveIndex); }

		__forceinline void processLeaf(const NodeContext& leaf) { processLeaf(leaf.m_node->getData()); }

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const void* m_reserved98;
		hkTransformf m_queryToTarget;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startPointCollector;
	};
}


namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryUnscaled : public ShapeCastQueryBase
	{
		void processLeaf(const NodeContext& leaf, const hkcdRay&);
	};
}

// src: PC_PDB_2019 0x1415f8a70
void hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled::processLeaf(const NodeContext& leaf, const hkcdRay&)
{
	ShapeCastQueryBase::processLeaf(leaf);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryUnscaled_processLeaf
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415ff690  Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShapeInternals.h:458
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryUnscaled_processSimdTreeLeaf {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HKVOLATILE_SPECIAL_MEMBERS

// Havok 2014.1 compressed mesh shape cast (hknpCompressedMeshShape.cpp): a leaf of the mesh tree is one primitive,
// decoded into the context's target triangle (triangles and quads) or into a convex shape built on the stack
// (custom primitives), then cast against with the collision query dispatcher.

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
	public:

		__forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
		__forceinline int getSize() const { return m_size; }
		__forceinline void _setSize(int size) { m_size = hkUint16(size); }
		__forceinline void _setOffset(int offset) { m_offset = hkUint16(offset); }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// The vertex codecs' component masks and the inverse quantization scales of the custom primitive vertex formats.
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY;
extern const hkIntVector hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint;
extern const hkVector4f hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort;
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hkcdStaticMeshTreeBase
{
	struct Section;

	// A primitive: four vertex indices; a custom primitive keeps the index of its header in m_indices[0].
	struct Primitive
	{
		enum Type
		{
			INVALID,
			TRIANGLE,
			QUAD,
			CUSTOM
		};

		__forceinline Type getType() const
		{
			const int d = m_indices[3];
			const int c = m_indices[2];
			const int b = m_indices[1];
			const int a = m_indices[0];
			if (d == c)
			{
				if (c == b)
				{
					return CUSTOM;
				}
				return TRIANGLE;
			}
			if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
			{
				return INVALID;
			}
			return QUAD;
		}

		__forceinline hkUint8 getIndex(int i) const { return m_indices[i]; }

		hkUint8 m_indices[4];
	};

	// Dequantization of a vertex: offset + integer coordinates * scale.
	struct VertexDecoder
	{
		hkVector4f m_offset;
		hkVector4f m_scale;
	};

	// Vertex quantized in an integer: X and Y bits from the bottom, Z in the remaining top bits.
	template <typename T, int BITS_X, int BITS_Y>
	struct VertexCODEC
	{
	};
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11>
{
	static __forceinline void decode(const hkUint32& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<1>(&packed);
		hkIntVector z; z.setShiftRight32<22>(value); z.setBroadcast<0>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskZ);
		hkIntVector y; y.setShiftRight32<11>(value); y.setBroadcast<0>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int_11_11_decode_maskX);
		hkIntVector xyz; hkIntVector zx; zx.setOr(z, x); xyz.setOr(zx, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setMul(v, scale);
		result.add(offset);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint32& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21>
{
	static __forceinline void decode(const hkUint64& packed, hkVector4fParameter offset, hkVector4fParameter scale, hkVector4f& vertexOut)
	{
		hkIntVector value; value.load<2>(reinterpret_cast<const hkUint32*>(&packed));
		hkIntVector z; z.setShiftRight32<10>(value); z.setBroadcast<1>(z); z.setAnd(z, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskZ);
		hkIntVector y; y.setShiftRight128<2>(value); y.setShiftRight32<5>(y); y.setAnd(y, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskY);
		hkIntVector x; x.setAnd(value, hkcdStaticMeshTreeBase_VertexCODEC_unsigned_int64_21_21_decode_maskX);
		hkIntVector xyz; xyz.setOr(z, x); xyz.setOr(xyz, y);
		hkVector4f v; xyz.convertS32ToF32(v);
		hkVector4f result; result.setAddMul(offset, v, scale);
		vertexOut = result;
	}

	static __forceinline void decode(const hkUint64& packed, const hkcdStaticMeshTreeBase::VertexDecoder& decoder, hkVector4f& vertexOut)
	{
		decode(packed, decoder.m_offset, decoder.m_scale, vertexOut);
	}
};

typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint32, 11, 11> hkcdPackedVertexCodec;
typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint64, 21, 21> hkcdSharedVertexCodec;

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& node, hkAabb& aabbOut);

		hkUint8 m_xyz[3];
	};

	struct Codec3Axis4 : public Codec3Axis
	{
		__forceinline int getData() const { return m_data >> 1; }

		hkUint8 m_data;
	};

	class DynamicStorage4
	{
		public:

			hkArray<Codec3Axis4> m_nodes;
			hkAabb m_domain;
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		struct Slot
		{
			hkAabb m_aabb;
			int m_index;
		};

		struct NodeContext : public Slot
		{
			const Codec3Axis4* m_node;
		};

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
		{
			q.processLeaf(leaf);
		}

		int findLeafByValue(int value) const;
		void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;
	};
}

// Defined in this unit and, under /Ob1, called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_findLeafByValue): the index of the leaf holding a value.
template <typename STORAGE>
int hkcdStaticTree::Tree<STORAGE>::findLeafByValue(int value) const
{
	for (int i = 0; i < this->m_nodes.getSize(); ++i)
	{
		const Codec3Axis4& node = this->m_nodes[i];
		if (!(node.m_data & 1) && value == (node.m_data >> 1))
		{
			return i;
		}
	}
	return -1;
}

// Defined in this unit and called out of line (hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb): decodes the AABB of a node by walking down from the root.
template <typename STORAGE>
void hkcdStaticTree::Tree<STORAGE>::getNodeAabb(int nodeIndex, hkAabb& aabbOut) const
{
	hkAabb aabb = this->m_domain;
	int index = 0;
	while (index != nodeIndex)
	{
		const Codec3Axis4& node = this->m_nodes[index];
		const int children[2] = { index + 1, index + (node.m_data & 0xfe) };
		index = children[nodeIndex >= children[1] ? 1 : 0];
		hkAabb childAabb;
		Codec3Axis::unpack(aabb, this->m_nodes[index], childAabb);
		aabb = childAabb;
	}
	aabbOut = aabb;
}

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

struct hkcdStaticMeshTreeBase::Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
{
	hkFloat32 m_codecParms[6];
	hkUint32 m_firstPackedVertex;
	hkUint32 m_sharedVertices;
	hkUint32 m_primitives;
	hkUint32 m_dataRuns;
	hkUint8 m_numPackedVertices;
	hkUint8 m_numSharedIndices;
	hkUint16 m_leafIndex;
	hkUint8 m_page;
	hkUint8 m_flags;
	hkUint8 m_layerData;
	hkUint8 m_unusedData;

	__forceinline int getCount() const { return m_dataRuns & 0xff; }
};

struct hknpCompressedMeshShapeTree
{
	hkArray<hkcdStaticTree::Codec3Axis4> m_nodes;
	hkAabb m_domain;
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<hkcdStaticMeshTreeBase::Section> m_sections;
	hkArray<hkcdStaticMeshTreeBase::Primitive> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;

	__forceinline int getBitsPerKey() const { return m_bitsPerKey; }
};

struct hknpCollisionQueryType
{
	enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};



typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpShape;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpCollisionQueryCollector
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset();
		virtual bool hasHit() const;
		virtual void addHit(const void* hit);
		virtual bool shouldStop() const;
};


struct hknpQueryFilterData
{
	__forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

	hknpMaterialId m_materialId;
	hkPadSpu<hkUint32> m_collisionFilterInfo;
	hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
	public:

		__forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

		__forceinline hknpShapeKey getKey() const { return m_key; }
		__forceinline int getSize() const { return m_size; }

		__forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
		{
			return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (subKeySize + m_size))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
		}

		__forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
		{
			m_key = makeKey(subKey, subKeySize);
			m_size += subKeySize;
		}

		hknpShapeKey m_key;
		int m_size;
};

struct hknpShapeQueryInfo
{
	__forceinline hknpShapeQueryInfo() {}
	__forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
	{
		m_body = other.m_body;
		m_rootShape = other.m_rootShape;
		m_parentShape = other.m_parentShape;
		m_shapeKeyPath = other.m_shapeKeyPath;
		m_shapeToWorld = other.m_shapeToWorld;
		m_shapeKeyMask = 0;
		m_shapeIsScaled = other.m_shapeIsScaled;
		m_shapeScaleMode = other.m_shapeScaleMode;
		m_shapeScale = other.m_shapeScale;
		m_shapeScaleOffset = other.m_shapeScaleOffset;
		m_shapeConvexRadius = other.m_shapeConvexRadius;
	}

	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	hknpShapeKeyPath m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<hkUint32> m_shapeIsScaled;
	hkPadSpu<hkUint32> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
	public:

		struct FilterInput
		{
			hknpQueryFilterData m_filterData;
			hkPadSpu<const hknpBody*> m_body;
			hkPadSpu<const hknpShape*> m_rootShape;
			hkPadSpu<const hknpShape*> m_parentShape;
			hkPadSpu<hknpShapeKey> m_shapeKey;
			hkPadSpu<const hknpShape*> m_shape;
		};

		virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
		virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
			const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
	public:

		virtual void init();
		virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
			const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
			hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
	const hknpCollisionQueryDispatcherBase* m_dispatcher;
	const hknpShapeTagCodec* m_shapeTagCodec;
	hknpTriangleShape* m_queryTriangle;
	hknpTriangleShape* m_targetTriangle;
	unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
	hkPadSpu<const hknpCollisionFilter*> m_filter;
	hknpQueryFilterData m_filterData;
	hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
	hkPadSpu<const hknpShape*> m_shape;
	hkVector4f m_origin;
	hkVector4f m_direction;
};

class hknpShape : public hkReferencedObject
{
	public:

		enum FlagsEnum
		{
			IS_CONVEX_SHAPE = 1 << 0,
			IS_CONVEX_POLYTOPE_SHAPE = 1 << 1,
			IS_TRIANGLE_OR_QUAD_SHAPE = 1 << 4,
			IS_SPHERE_SHAPE = 1 << 8
		};

		enum ScaleMode
		{
			SCALE_SURFACE,
			SCALE_VERTICES
		};

		__forceinline hknpShape(hknpCollisionDispatchType::Enum dispatchType)
		{
			m_properties = 0;
			m_flags.clear();
			m_numShapeKeyBits = 0;
			m_dispatchType = hkUint8(dispatchType);
			m_convexRadius = 0.0f;
			m_userData = 0;
		}

		virtual hknpShapeType::Enum getType() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;
		hkUint8 m_numShapeKeyBits;
		hkUint8 m_dispatchType;
		hkReal m_convexRadius;
		hkUint64 m_userData;
		const hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
	public:

		__forceinline hknpConvexShape(int numVertices, hkReal radius, int sizeOfBaseClass)
		:	hknpShape(hknpCollisionDispatchType::CONVEX)
		{
			m_flags.orWith(IS_CONVEX_SHAPE);
			m_convexRadius = radius;
			m_vertices._setOffset(sizeOfBaseClass - 0x30);
			m_vertices._setSize(numVertices);
		}

		__forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }
		__forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

		hkUint64 m_reserved28;
		hkRelArray<hkcdVertex> m_vertices;
		hkUint32 m_reserved34[3];
};

class hknpSphereShape : public hknpConvexShape
{
	public:

		__forceinline hknpSphereShape(hkVector4fParameter center, hkReal radius)
		:	hknpConvexShape(4, radius, sizeof(hknpSphereShape))
		{
			m_flags.setAll(IS_CONVEX_SHAPE | IS_TRIANGLE_OR_QUAD_SHAPE | IS_SPHERE_SHAPE);
			hkcdVertex* vertices = getVertices();
			vertices[0] = static_cast<const hkcdVertex&>(center);
			vertices[1] = static_cast<const hkcdVertex&>(center);
			vertices[2] = static_cast<const hkcdVertex&>(center);
			vertices[3] = static_cast<const hkcdVertex&>(center);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(0);
			vertices[2].setInt24W(0);
			vertices[3].setInt24W(0);
		}

		virtual hknpShapeType::Enum getType() const;
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:

		struct Face
		{
			hkUint16 m_firstIndex;
			hkUint8 m_numIndices;
			hkUint8 m_minHalfAngle;
		};

		__forceinline hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, hkReal radius, int sizeOfBaseClass)
		:	hknpConvexShape(numVertices, radius, sizeOfBaseClass)
		{
			m_flags.orWith(IS_CONVEX_POLYTOPE_SHAPE | IS_SPHERE_SHAPE);
			const int numPlanes = HK_NEXT_MULTIPLE_OF(4, numFaces);
			const int verticesEnd = sizeOfBaseClass + numVertices * int(sizeof(hkcdVertex));
			const int planesEnd = verticesEnd + numPlanes * int(sizeof(hkVector4f));
			const int facesEnd = planesEnd + HK_NEXT_MULTIPLE_OF(4, numFaces) * int(sizeof(Face));
			m_planes._setSize(numPlanes);
			m_planes._setOffset(verticesEnd - 0x40);
			m_faces._setSize(numFaces);
			m_faces._setOffset(planesEnd - 0x44);
			m_indices._setSize(numIndices);
			m_indices._setOffset(facesEnd - 0x48);
		}

		__forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

		hkRelArray<hkVector4f> m_planes;
		hkRelArray<Face> m_faces;
		hkRelArray<hkUint8> m_indices;
		hkUint32 m_reserved4c;
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:

		__forceinline hknpCapsuleShape(hkVector4fParameter a, hkVector4fParameter b, hkReal radius)
		:	hknpConvexPolytopeShape(8, 6, 24, radius, sizeof(hknpCapsuleShape))
		{
			init(a, b);
		}

		virtual hknpShapeType::Enum getType() const;

	protected:

		void init(hkVector4fParameter a, hkVector4fParameter b);

	public:

		hkVector4f m_a;
		hkVector4f m_b;
};

namespace hkcdTriangleUtil
{
	__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC, hkVector4f& normalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vAC; vAC.setSub(vC, vA);
		normalOut.setCross(vAB, vAC);
	}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
	public:

		// Sets the four vertices (d == a for a triangle) and the two face planes.
		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c, hkVector4fParameter d)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(d);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(3);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}

		__forceinline void setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
		{
			hkcdVertex* vertices = getVertices();
			hkVector4f* planes = getPlanes();
			hkVector4f plane;
			hkcdTriangleUtil::calcNonUnitNormal(a, b, c, plane);
			const hkSimdFloat32 invLength = plane.lengthInverse<3>();
			plane.setPlaneConstant(a);
			plane.mul(invLength);
			vertices[0] = static_cast<const hkcdVertex&>(a);
			vertices[1] = static_cast<const hkcdVertex&>(b);
			vertices[2] = static_cast<const hkcdVertex&>(c);
			vertices[3] = static_cast<const hkcdVertex&>(a);
			vertices[0].setInt24W(0);
			vertices[1].setInt24W(1);
			vertices[2].setInt24W(2);
			vertices[3].setInt24W(0);
			planes[0] = plane;
			planes[1].setNeg<4>(plane);
			planes[2] = plane;
			planes[3] = plane;
		}
};

class hknpCollisionQueryDispatcherBase
{
	public:

		void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
			const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
			const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
			const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
			hknpCollisionQueryCollector* startPointCollector) const;
};

class hknpShapeUtil
{
	public:

		static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
			hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
			hkVector4f* __restrict offsetOut);
};

class hkBitField
{
	public:

		__forceinline int getSize() const { return m_numBits; }
		__forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

		hkArray<hkUint32> m_words;
		int m_numBits;
};

class hknpCompressedMeshShape : public hknpShape
{
	public:

		hkUint8 m_compositeData[0x40];
		hkBitField m_quadIsFlat;
};

namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryBase
	{
		typedef hkcdStaticMeshTreeBase::Primitive Primitive;
		typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;

		enum { CUSTOM_SPHERE = 0, CUSTOM_CAPSULE = 1, CUSTOM_CONVEX = 2 };

		__forceinline void decodeVertex(int index, hkVector4f& vertexOut) const
		{
			if (index >= m_firstSharedIndex)
			{
				// Q14: the jump keeps the shared vertex decode after the packed one, as the game lays them out.
				goto shared;
			}
			hkcdPackedVertexCodec::decode(m_packedVertices[index], m_decoder, vertexOut);
			return;

		shared:
			hkcdSharedVertexCodec::decode(m_sharedVertices[m_sharedVerticesIndex[index]], m_sharedDecoder, vertexOut);
		}

		__forceinline hknpShapeKey getPrimitiveKey(int primitiveIndex) const { return (hknpShapeKey(m_sectionIndex) << 8) | (primitiveIndex << 1); }

		__forceinline const hkUint16* getCustomPrimitiveNumTags(int primitiveIndex) const
		{
			return &m_sharedVerticesIndex[m_primitives[primitiveIndex].getIndex(0)];
		}

		// Index of the i-th N-bit word of a stream of big-endian 64-bit words.
		template <int N>
		static __forceinline int fetchIndex(hkUint32 i) { return int((i & ~hkUint32(N - 1)) - (i & (N - 1)) + (N - 1)); }

		static __forceinline void decodeVertex16(hkUint32 packed, hkVector4fParameter offset, hkVector4fParameter scale, hkcdVertex& vertexOut)
		{
			hkIntVector xyz; xyz.set(packed & 0x1f, (packed >> 5) & 0x1f, packed >> 10, 0);
			hkVector4f v; xyz.convertS32ToF32(v);
			vertexOut.setAddMul(offset, v, scale);
		}

		// Decodes up to maxVertices vertices of a custom primitive; a quantized format is relative to the primitive's AABB.
		__forceinline int getCustomPrimitiveVertices(int primitiveIndex, const hkAabb& aabb, int maxVertices, hkcdVertex* __restrict verticesOut) const
		{
			const int customIndex = m_primitives[primitiveIndex].getIndex(0);
			const hkUint16 info = m_sharedVerticesIndex[customIndex];
			const int count = hkMath::min2(int(info >> 8), maxVertices);
			const hkUint16 dataOffset = m_sharedVerticesIndex[customIndex + 1];
			switch ((info >> 4) & 3)
			{
				case 0:
				{
					const hkUint64* data = &m_sharedVertices[dataOffset];
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
						hkcdSharedVertexCodec::decode(data[i + 1], m_sharedDecoder, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdSharedVertexCodec::decode(data[i], m_sharedDecoder, verticesOut[i]);
					}
				}
				break;

				case 1:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_uint);
					const hkUint32* data32 = reinterpret_cast<const hkUint32*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						hkcdPackedVertexCodec::decode(data32[fetchIndex<2>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				case 2:
				{
					const hkVector4f offset = aabb.m_min;
					hkcdStaticMeshTreeBase::VertexDecoder decoder;
					decoder.m_scale.setSub(aabb.m_max, offset);
					decoder.m_scale.mul(hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer_ushort);
					const hkUint16* data16 = reinterpret_cast<const hkUint16*>(&m_sharedVertices[dataOffset]);
					int i = 0;
					for (; i < count - 1; i += 2)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
						decodeVertex16(data16[fetchIndex<4>(i + 1)], offset, decoder.m_scale, verticesOut[i + 1]);
					}
					for (; i < count; ++i)
					{
						decodeVertex16(data16[fetchIndex<4>(i)], offset, decoder.m_scale, verticesOut[i]);
					}
				}
				break;

				default:
				{
					if(1) { char assertBuf[512]; hkErrStream ostr(assertBuf,sizeof(assertBuf)); ostr << "Compression method #" << ((getCustomPrimitiveNumTags(primitiveIndex)[0] >> 4) & 3) << " not implemented"; if ( hkError::messageError(0x902f09ed, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/StaticMeshTree/hkcdStaticMeshTree.inl", 499) ) { __debugbreak();; } } else;
				}
				break;
			}
			return count;
		}

		// The AABB the quantized vertices of a primitive are relative to: its leaf in the section tree.
		__forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb& aabbOut) const
		{
			if (m_primitives[primitiveIndex].getType() == Primitive::CUSTOM)
			{
				m_section->getNodeAabb(m_primitives[primitiveIndex].getIndex(1), aabbOut);
			}
			else
			{
				m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabbOut);
			}
		}

		// Builds the convex shape of a custom primitive in the buffer.
		__forceinline const hknpShape* decodeCustomPrimitive(int primitiveIndex, hkUint8* buffer, hkcdVertex* vertexBuffer) const
		{
			const hkUint16* header = getCustomPrimitiveNumTags(primitiveIndex);
			hkReal radius;
			if ((header[0] >> 6) & 3)
			{
				radius = reinterpret_cast<const hkHalf*>(&header[2])->getReal();
			}
			else
			{
				radius = m_shape->m_convexRadius;
			}

			hkAabb aabb;
			if (((header[0] >> 4) & 3) == 0)
			{
				aabb.setEmpty();
			}
			else
			{
				getPrimitiveAabb(primitiveIndex, aabb);
			}

			const hkUint16 info = getCustomPrimitiveNumTags(primitiveIndex)[0];
			int numVertices = info >> 8;
			const int shapeType = info & 0xf;
			int numAllocatedVertices = HK_NEXT_MULTIPLE_OF(4, numVertices);
			const hkVector4f& scale = hkVector4f::getConstant<HK_QUADREAL_1>();

			hknpConvexShape* shape;
			hkcdVertex* vertices;
			if (shapeType == CUSTOM_CONVEX)
			{
				hknpConvexShape* convex = new (buffer) hknpConvexShape(numAllocatedVertices, radius, sizeof(hknpConvexShape));
				convex->setMemorySizeAndFlags(0);
				vertices = convex->getVertices();
				shape = convex;
			}
			else
			{
				radius = radius * scale(0);
				shape = 0;
				vertices = vertexBuffer;
			}

			getCustomPrimitiveVertices(primitiveIndex, aabb, numVertices, vertices);

			if (shapeType == CUSTOM_SPHERE)
			{
				hknpSphereShape* sphere = new (buffer) hknpSphereShape(vertices[0], radius);
				sphere->setMemorySizeAndFlags(0);
				shape = sphere;
			}
			else if (shapeType == CUSTOM_CAPSULE)
			{
				hknpCapsuleShape* capsule = new (buffer) hknpCapsuleShape(vertices[0], vertices[1], radius);
				capsule->setMemorySizeAndFlags(0);
				numVertices = 8;
				numAllocatedVertices = numVertices;
				shape = capsule;
			}

			hkcdVertex* shapeVertices = shape->getVertices();
			for (int i = 0; i < numVertices; ++i)
			{
				const hkVector4f v = shapeVertices[i];
				shapeVertices[i].setMul(v, scale);
				shapeVertices[i].setInt24W(i);
			}
			if (numVertices < numAllocatedVertices)
			{
				const hkLong numUsed = numVertices;
				for (int i = numVertices; i < numAllocatedVertices; ++i)
				{
					shapeVertices[i] = shapeVertices[numUsed - 1];
				}
			}
			return shape;
		}

		// The data run (shape tag) of a primitive: binary search down to a few runs, then a linear scan.
		__forceinline const hknpCompressedMeshShapeTreeDataRun* getPrimitiveData(int primitiveIndex) const
		{
			const hknpCompressedMeshShapeTreeDataRun* runs = m_primitiveDataRuns;
			const hknpCompressedMeshShapeTreeDataRun* found = 0;
			int hi = m_section->getCount() - 1;
			int lo = 0;
			int n = hi - lo + 1;
			while (n > 4)
			{
				const int mid = (lo + hi) >> 1;
				const int offset = primitiveIndex - runs[mid].m_index;
				if (offset >= 0)
				{
					if (offset < runs[mid].m_count)
					{
						return &runs[mid];
					}
					lo = mid + 1;
				}
				else
				{
					hi = mid;
				}
				n = hi - lo + 1;
			}
			const hknpCompressedMeshShapeTreeDataRun* run = &runs[lo];
			for (int i = 0; i < n; ++i, ++run)
			{
				const int offset = primitiveIndex - run->m_index;
				if (offset >= 0 && offset < run->m_count)
				{
					found = run;
					break;
				}
			}
			return found;
		}

		__forceinline void processLeaf0(int primitiveIndex)
		{
			const Primitive& primitive = m_primitives[primitiveIndex];
			int numShapes = 1;
			const Primitive::Type type = m_primitives[primitiveIndex].getType();
			if (type == Primitive::INVALID)
			{
				return;
			}

			const hkBool32 isTriangleOrQuad = (type == Primitive::TRIANGLE || type == Primitive::QUAD);
			__declspec(align(16)) hkUint8 shapeBuffer[2048];
			hkcdVertex customVertices[2];
			hkcdVertex vertices[4];
			const hknpShape* shape;
			if (isTriangleOrQuad)
			{
				decodeVertex(primitive.getIndex(0), vertices[0]);
				decodeVertex(primitive.getIndex(1), vertices[1]);
				decodeVertex(primitive.getIndex(2), vertices[2]);
				decodeVertex(primitive.getIndex(3), vertices[3]);
				hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
				triangle->setVertices(vertices[0], vertices[1], vertices[2], vertices[3]);
				triangle->m_convexRadius = m_shape->m_convexRadius;
				shape = triangle;
				if (type == Primitive::QUAD)
				{
					const hknpShapeKey quadKey = getPrimitiveKey(primitiveIndex);
					if (!m_shape->m_quadIsFlat.getSize() || !m_shape->m_quadIsFlat.get(quadKey >> 1))
					{
						numShapes = 2;
						hkcdVertex* triangleVertices = triangle->getVertices();
						triangleVertices[3] = triangleVertices[0];
					}
				}
			}
			else
			{
				shape = decodeCustomPrimitive(primitiveIndex, shapeBuffer, customVertices);
			}

			const hkUint16 shapeTag = getPrimitiveData(primitiveIndex)->m_value;
			for (int i = 0; i < numShapes; ++i)
			{
				const hknpShapeKey key = getPrimitiveKey(primitiveIndex) | i;
				const hknpShapeKeyMask* mask = m_targetShapeInfo->m_shapeKeyMask;
				if (mask && !mask->isShapeKeyEnabled(key << m_keyShift))
				{
					continue;
				}

				if (i > 0)
				{
					hknpTriangleShape* triangle = m_queryContext->m_targetTriangle;
					triangle->setVertices(vertices[0], vertices[2], vertices[3]);
					triangle->m_convexRadius = m_shape->m_convexRadius;
				}

				hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
				hknpShapeQueryInfo targetShapeInfo(*m_targetShapeInfo);
				targetShapeInfo.m_parentShape = m_shape;
				targetShapeInfo.m_shapeKeyPath.appendSubKey(key, m_mesh->getBitsPerKey());
				targetShapeInfo.m_shapeConvexRadius = shape->m_convexRadius;

				if (m_queryContext->m_shapeTagCodec)
				{
					m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::SHAPE_CAST, m_targetShapeInfo->m_body,
						m_targetShapeInfo->m_rootShape, m_shape, targetShapeInfo.m_shapeKeyPath.getKey(), shape, &targetShapeFilterData);

					if (m_query->m_filter)
					{
						hknpCollisionFilter::FilterInput queryInput;
						queryInput.m_filterData = m_query->m_filterData;
						queryInput.m_body = m_queryShapeInfo->m_body;
						queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
						queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
						queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
						queryInput.m_shape = m_query->m_shape;

						hknpCollisionFilter::FilterInput targetInput;
						targetInput.m_filterData = targetShapeFilterData;
						targetInput.m_body = m_targetShapeInfo->m_body;
						targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
						targetInput.m_parentShape = m_shape;
						targetInput.m_shapeKey = targetShapeInfo.m_shapeKeyPath.getKey();
						targetInput.m_shape = shape;

						if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, !m_queryAndTargetSwapped, queryInput, targetInput))
						{
							continue;
						}
					}
				}

				if (m_targetShapeInfo->m_shapeIsScaled && !isTriangleOrQuad)
				{
					const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(shape);
					hknpShapeUtil::calcScalingParameters(shape->getType(), convex->getVertices(), convex->getNumberOfVertices(),
						hknpShape::ScaleMode(targetShapeInfo.m_shapeScaleMode.val()), &targetShapeInfo.m_shapeScale,
						&targetShapeInfo.m_shapeConvexRadius.ref(), &targetShapeInfo.m_shapeScaleOffset);
				}

				m_queryContext->m_dispatcher->castShape(m_queryContext, *m_query, *m_queryShapeInfo, shape, targetShapeFilterData,
					targetShapeInfo, m_queryToTarget, m_queryAndTargetSwapped, m_collector, m_startPointCollector);
			}
		}

		// Q14: these forwarding levels stand in for the mesh tree's inlined query layers; their number is chosen for the bytes.
		__forceinline void processLeaf1(int primitiveIndex) { processLeaf0(primitiveIndex); }
		__forceinline void processLeaf2(int primitiveIndex) { processLeaf1(primitiveIndex); }
		__forceinline void processLeaf(int primitiveIndex) { processLeaf2(primitiveIndex); }

		// Points the decoder at a section of the mesh.
		__forceinline void setSection(int sectionIndex)
		{
			const hknpCompressedMeshShapeTree* const mesh = m_mesh;
			m_section = &mesh->m_sections[sectionIndex];
			m_nodeSectionIndex = sectionIndex;
			m_sectionIndex = sectionIndex;
			const hkcdStaticMeshTreeBase::Section& section = *m_section;
			m_packedVertices = mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
			m_sharedVertices = mesh->m_sharedVertices.begin() + (section.m_page << 16);
			m_sharedVerticesIndex = mesh->m_sharedVerticesIndex.begin() + (section.m_sharedVertices >> 8);
			m_primitiveDataRuns = mesh->m_primitiveDataRuns.begin() + (section.m_dataRuns >> 8);
			m_firstSharedIndex = section.m_sharedVertices & 0xff;
			m_primitives = mesh->m_primitives.begin() + (section.m_primitives >> 8);
			m_decoder.m_offset.load<4, HK_IO_NATIVE_ALIGNED>(section.m_codecParms);
			m_decoder.m_scale.load<3, HK_IO_NATIVE_ALIGNED>(section.m_codecParms + 3);
			m_decoder.m_scale.zeroComponent<3>();
			m_sharedVerticesIndex = m_sharedVerticesIndex - (m_section->m_sharedVertices & 0xff);
		}

		__forceinline void processLeaf(const NodeContext& leaf) { processLeaf(leaf.m_node->getData()); }

		hkcdStaticMeshTreeBase::VertexDecoder m_sharedDecoder;
		hkcdStaticMeshTreeBase::VertexDecoder m_decoder;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_reserved84[3];
		int m_keyShift;
		const void* m_reserved98;
		hkTransformf m_queryToTarget;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompressedMeshShape* m_shape;
		bool m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startPointCollector;
	};
}


namespace hknpCompressedMeshShapeInternals
{
	struct ShapeCastQueryUnscaled : public ShapeCastQueryBase
	{
		bool processSimdTreeLeaf(hknpShapeKey key, const hkcdRay&, const hkVector4f& halfExtents);
	};
}

// src: PC_PDB_2019 0x1415ff690
bool hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled::processSimdTreeLeaf(hknpShapeKey key, const hkcdRay&, const hkVector4f&)
{
	const int primitiveIndex = (key >> 1) & 0x7f;
	const int sectionIndex = key >> 8;
	if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
	{
		setSection(sectionIndex);
	}
	processLeaf(primitiveIndex);
	return m_collector->shouldStop();
}
}   // namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryUnscaled_processSimdTreeLeaf
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
