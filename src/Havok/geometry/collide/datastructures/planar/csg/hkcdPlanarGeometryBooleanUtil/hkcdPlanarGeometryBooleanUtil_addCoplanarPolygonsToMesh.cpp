// src: Havok 2014.1.0 (hkcdPlanarGeometryBooleanUtil.h:35,62; hkcdPlanarCsgOperand.h/.inl; hkcdPlanarSolid.h/.inl;
// hkcdPlanarGeometry.h/.inl; hkcdPlanarGeometryPolygonCollection.h/.inl; hkcdPlanarGeometryPrimitivesCollection.h/.inl;
// hkcdPlanarEntity.h; hkFreeListArray.h/.inl; hkcdConvexCellsTree.h/.inl; hkcdConvexCellsTree2D.h/.inl);
// src: Havok 2013.2 (hkcdPlanarGeometryBooleanUtil.cpp:31-186,421-467,490-608,724-745,905-923,1011-1091)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#define HKVOLATILE_SPECIAL_MEMBERS
#include "hkPlanarPrelude.h"
#include "types/hkcdPlanarEntityDebugger.h"

// --- hkFreeListArray (src: Havok 2014.1.0 hkFreeListArray.h, hkFreeListArray.inl:16) ---
template <typename VALUE_TYPE>
struct hkFreeListArrayElement
{
	VALUE_TYPE m_pod;
};

template <typename VALUE_TYPE, typename INDEX_TYPE, int GROWTH>
struct hkFreeListArray
{
	__forceinline hkFreeListArray() : m_firstFree(-1) {}
	__forceinline ~hkFreeListArray() { clear(); }
	void clear();

	hkArray<hkFreeListArrayElement<VALUE_TYPE> > m_elements;
	hkInt32 m_firstFree;
};

// --- hkcdPlanarGeometryPrimitives::Collection (src: Havok 2014.1.0 hkcdPlanarGeometryPrimitivesCollection.h) ---
namespace hkcdPlanarGeometryPrimitives
{
	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
	public:
		enum
		{
			LOG_MIN_BLOCK_SIZE = 2,
			LOG_MAX_BLOCK_SIZE = LogMaxN,
			LOG_MAX_DIVISIONS  = 5,
			MAX_DIVISIONS      = (1 << LOG_MAX_DIVISIONS),
			NUM_SECONDARY_BMPS = LOG_MAX_BLOCK_SIZE - LOG_MIN_BLOCK_SIZE,
			INVALID_BLOCK_ADDR = 0,
			END_PAYLOAD_BIT    = LogMaxN + 1,
			END_PAYLOAD_FLAG   = 1 << END_PAYLOAD_BIT,
			BLOCK_FLAGS_MASK   = (hkUint32)(-1 << END_PAYLOAD_BIT),
			PAYLOAD_MASK       = ~BLOCK_FLAGS_MASK,
		};

		__forceinline Collection() {}

		void clear();

	protected:
		hkArray<int> m_storage;
		hkUint32 m_primaryBitmap;
		hkUint32 m_secondaryBitmaps[NUM_SECONDARY_BMPS];
		hkUint32 m_freeBlocks[NUM_SECONDARY_BMPS][MAX_DIVISIONS];
	};
}

// hkcdPlanarGeometryPredicates is provided by hkPlanarPrelude.h

// --- hkcdPlanarGeometryPolygonCollection (src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.h/.inl) ---
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
public:
	struct PolygonIdDiscriminant {};
	typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, PolygonIdDiscriminant> PolygonId;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	struct Polygon
	{
		enum
		{
			SUPPORT_PLANE_ID_OFFSET = 3,
		};

		__forceinline PlaneId getSupportPlaneId() const
		{
			return PlaneId(m_supportId & PAYLOAD_MASK);
		}

		__forceinline PlaneId getBoundaryPlaneId(int i) const
		{
			return PlaneId((&m_supportId)[1 + (i << 1)] & PAYLOAD_MASK);
		}

	protected:
		hkUint32 m_matId;
		hkUint32 m_posCellId;
		hkUint32 m_negCellId;
		hkUint32 m_supportId;
	};

	__forceinline const Polygon& getPolygon(PolygonId polyId) const
	{
		return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
	}

	__forceinline int getNumBoundaryPlanes(PolygonId polyId) const
	{
		const int* planes = &m_storage[polyId.value() + Polygon::SUPPORT_PLANE_ID_OFFSET];

		int count = 0;
		while ( !(planes[count] & END_PAYLOAD_FLAG) )
		{
			count += 2;
		}
		return (count >> 1);
	}
};

// --- hkcdPlanarEntity / hkcdPlanarGeometry (src: Havok 2014.1.0 hkcdPlanarEntity.h, hkcdPlanarGeometry.h/.inl) ---
class hkcdPlanarGeometryPlanesCollection;
class hkcdConvexCellsTree2D;

class hkcdPlanarEntity : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::PlaneId          PlaneId;
	typedef hkcdPlanarGeometryPolygonCollection::Polygon   Polygon;
	typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
	typedef hkcdPlanarGeometryPlanesCollection             PlanesCollection;

	__forceinline hkcdPlanarEntityDebugger* accessDebugger() { return m_debugger; }

protected:
	hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
	struct VertexStorage;

	hkcdPlanarGeometryPredicates::Orientation classify(PolygonId polygonId, PlaneId planeId) const;
	void split(PolygonId polygonId, PlaneId splitPlaneId, PolygonId& insidePolygonIdOut, PolygonId& outsidePolygonIdOut);

	__forceinline const Polygon& getPolygon(PolygonId polyId) const
	{
		return m_polys->getPolygon(polyId);
	}

	__forceinline int getNumBoundaryPlanes(PolygonId polyId) const
	{
		return m_polys->getNumBoundaryPlanes(polyId);
	}

	__forceinline hkcdPlanarGeometryPolygonCollection& accessPolygons() { return *m_polys; }
	__forceinline const PlanesCollection* getPlanesCollection() const { return m_planes; }

protected:
	hkRefPtr<PlanesCollection> m_planes;
	hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
	hkRefPtr<VertexStorage> m_vertices;
};

// --- hkcdPlanarSolid (src: Havok 2014.1.0 hkcdPlanarSolid.h, hkcdPlanarSolid.inl) ---
class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
	struct NodeIdDiscriminant {};
	typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;

	enum NodeTypes
	{
		NODE_TYPE_INTERNAL = 0x0,
		NODE_TYPE_IN       = 0x1,
		NODE_TYPE_OUT      = 0x2,
		NODE_TYPE_UNKNOWN  = 0x3,
		NODE_TYPE_INVALID  = 0x4,
		NODE_TYPE_FREE     = 0xF,
	};

	struct Node
	{
		// src: Havok 2014.1.0 hkcdPlanarSolid.h:104 (HK_FORCE_INLINE Node())
		__forceinline Node() : m_parent(NodeId::invalid()), m_typeAndFlags(NODE_TYPE_FREE) {}

		__forceinline void setChildId(int childIdx, NodeId childNodeId)
		{
			(&m_left)[childIdx] = childNodeId;
		}

		NodeId   m_parent;
		NodeId   m_left;
		NodeId   m_right;
		NodeId   m_nextFreeNodeId;	// src: PC_PDB_2019 hkcdPlanarSolid::Node (size 0x1c; absent from the 2014 header)
		PlaneId  m_planeId;
		hkUint32 m_data;
		hkUint32 m_typeAndFlags;
	};

	struct NodeStorage : public hkReferencedObject
	{
		// src: Havok 2014.1.0 hkcdPlanarSolid.h:66,69; bodies hkcdPlanarSolid.inl:20-23,28-45
		__forceinline Node& accessNode(NodeId nodeId) { return m_storage[nodeId.value()]; }
		__forceinline NodeId allocate()
		{
			if ( m_firstFreeNodeId.isValid() )
			{
				const NodeId ret = m_firstFreeNodeId;
				m_firstFreeNodeId = m_storage[m_firstFreeNodeId.value()].m_nextFreeNodeId;
				accessNode(ret).m_nextFreeNodeId = NodeId::invalid();
				return ret;
			}
			else
			{
				m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
				return NodeId(m_storage.getSize() - 1);
			}
		}
		hkArray<Node> m_storage;
		NodeId m_firstFreeNodeId;
	};

	struct ArraySlot
	{
		hkUint32 m_offset;
		hkUint32 m_size;
	};

	struct ArrayIdDiscriminant {};
	typedef hkHandle<hkUint32, 0xFFFFFFFFU, ArrayIdDiscriminant> ArrayId;

	struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
	{
		__forceinline ArrayMgr()
		{
			clear();
		}

	protected:
		hkFreeListArray<ArraySlot, ArrayId, 128> m_arrays;
	};

	hkcdPlanarSolid(const PlanesCollection* planesCollection, int initialNodeCapacity = 0, hkcdPlanarEntityDebugger* debugger = nullptr);
	virtual ~hkcdPlanarSolid();

	void buildConvex(const PlaneId* __restrict planesIn, int numPlanes);
	hkBool32 collapseIdenticalLabels();
	void optimizeStorage();
	hkBool32 collapseUnknownLabels();
	int computeMaxDepth() const;

	__forceinline const Node& getNode(NodeId nodeId) const { return m_nodes->m_storage[nodeId.value()]; }
	__forceinline Node& accessNode(NodeId nodeId) { return m_nodes->m_storage[nodeId.value()]; }
	__forceinline bool isValid() const { return m_rootNodeId.isValid(); }
	__forceinline const NodeId getRootNodeId() const { return m_rootNodeId; }
	__forceinline NodeTypes getNodeLabel(NodeId nodeId) const { return (NodeTypes)getNode(nodeId).m_typeAndFlags; }
	__forceinline void setRootNode(NodeId rootNodeId) { m_rootNodeId = rootNodeId; }

	__forceinline NodeId createNode(PlaneId splitPlaneId, NodeId leftChild, NodeId rightChild)
	{
		const NodeId nodeId = m_nodes->allocate();
		Node& node = accessNode(nodeId);
		node.m_planeId      = splitPlaneId;
		node.m_left         = leftChild;
		node.m_right        = rightChild;
		node.m_typeAndFlags = NODE_TYPE_INTERNAL;
		node.m_data         = 0;
		return nodeId;
	}

	__forceinline void classifyPolygons(hkcdPlanarGeometry& polySoup, const hkArray<PolygonId>& polygonsIn,
		hkArray<PolygonId>& insidePieces, hkArray<PolygonId>& boundaryPieces, hkArray<PolygonId>& outsidePieces, ArrayMgr* arrayMgr = nullptr) const
	{
		if ( arrayMgr == nullptr )
		{
			ArrayMgr localArrayMgr;
			classifyPolygons(polySoup, getRootNodeId(), polygonsIn, insidePieces, boundaryPieces, outsidePieces, localArrayMgr);
		}
		else
		{
			classifyPolygons(polySoup, getRootNodeId(), polygonsIn, insidePieces, boundaryPieces, outsidePieces, *arrayMgr);
		}
	}

protected:
	void classifyPolygons(hkcdPlanarGeometry& polySoup, NodeId nodeId, const hkArray<PolygonId>& polygonsIn,
		hkArray<PolygonId>& insidePieces, hkArray<PolygonId>& boundaryPieces, hkArray<PolygonId>& outsidePieces,
		ArrayMgr& arrayMgr) const;

protected:
	hkRefPtr<NodeStorage> m_nodes;
	hkRefPtr<const PlanesCollection> m_planes;
	NodeId m_rootNodeId;
};

// --- hkcdConvexCellsTree / hkcdConvexCellsTree2D (src: Havok 2013.2 hkcdConvexCellsTree.h/.inl, hkcdConvexCellsTree2D.h/.inl) ---
template <class CellType, class CellIdType, class CellStorage>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
public:
	typedef CellType Cell;
	typedef CellIdType CellId;

	__forceinline CellStorage* accessCells() { return m_cells; }

protected:
	hkRefPtr<CellStorage> m_cells;
	hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

class hkcdConvexCellsTree2D : public hkcdConvexCellsTree<hkcdPlanarEntity::Polygon, hkcdPlanarEntity::PolygonId, hkcdPlanarGeometry>
{
public:
	typedef PolygonId CellId;

	hkcdConvexCellsTree2D(hkcdPlanarGeometry* geom, PlaneId supportPlaneId);
	CellId createBoundaryCell();

	__forceinline void splitCell(hkcdPlanarSolid* solid, CellId cellId, PlaneId splitPlaneId, CellId& insideCellIdOut, CellId& outsideCellIdOut)
	{
		const hkcdPlanarGeometryPredicates::Orientation orientation = m_cells->classify(cellId, splitPlaneId);
		switch ( orientation )
		{
		case hkcdPlanarGeometryPredicates::BEHIND:
			insideCellIdOut  = cellId;
			outsideCellIdOut = CellId::invalid();
			break;
		case hkcdPlanarGeometryPredicates::IN_FRONT_OF:
			insideCellIdOut  = CellId::invalid();
			outsideCellIdOut = cellId;
			break;
		case hkcdPlanarGeometryPredicates::ON_PLANE:
			insideCellIdOut  = CellId::invalid();
			outsideCellIdOut = CellId::invalid();
			break;
		default:
			m_cells->split(cellId, splitPlaneId, insideCellIdOut, outsideCellIdOut);
			break;
		}
	}

protected:
	PlaneId m_supportPlaneId;
};

// --- hkcdPlanarCsgOperand (src: Havok 2014.1.0 hkcdPlanarCsgOperand.h, hkcdPlanarCsgOperand.inl) ---
class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
public:
	struct CellIdDiscriminant {};
	typedef hkHandle<hkUint32, INVALID_BLOCK_ADDR, CellIdDiscriminant> CellId;
	struct Cell
	{
		hkUint32 m_userData;
		hkUint32 m_flags;
	};
};

class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
public:
	PolygonId m_boundingPolys[6];
	bool m_buildCellConnectivity;
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
	struct GeomSource
	{
		hkRefPtr<hkcdPlanarGeometry> m_geometry;
		int m_materialOffset;
		int m_numMaterialIds;
		hkUint32 m_flipPolygons;
	};

	hkcdPlanarCsgOperand();
	virtual ~hkcdPlanarCsgOperand();

	__forceinline void setGeometry(hkcdPlanarGeometry* geom) { m_geometry = geom; }
	__forceinline const hkcdPlanarSolid* getSolid() const { return m_solid; }
	__forceinline hkcdPlanarSolid* accessSolid() { return m_solid; }
	__forceinline void setSolid(hkcdPlanarSolid* solid) { m_solid = solid; }

protected:
	hkRefPtr<hkcdPlanarGeometry> m_geometry;
	hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
	hkRefPtr<hkcdPlanarSolid> m_solid;
	hkArray<GeomSource> m_geomSources;
	hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// --- hkcdPlanarGeometryBooleanUtil (src: Havok 2014.1.0 hkcdPlanarGeometryBooleanUtil.h:18) ---
class hkcdPlanarGeometryBooleanUtil
{
public:
	typedef hkcdPlanarGeometry::PlaneId   PlaneId;
	typedef hkcdPlanarGeometry::PolygonId PolygonId;

	enum Operation
	{
		OP_UNION        = 0,
		OP_INTERSECTION = 1,
		OP_DIFFERENCE   = 2,
	};

	struct BooleanState
	{};

	static void __cdecl addCoplanarPolygonsToMesh(hkcdPlanarGeometry& workingGeom, const hkArray<PolygonId>& coplanarPolysIn, int numPolysOfA, hkArray<PolygonId>& meshPolysOut);
	static void __cdecl addCoplanarPolygonsToMeshPairedIntersectionTest(hkcdPlanarGeometry& workingGeom, const hkArray<PolygonId>& coplanarPolysIn, int numPolysOfA, hkArray<PolygonId>& meshPolysOut);
};

// --- hkcdBspBooleanImpl (src: Havok 2013.2 hkcdPlanarGeometryBooleanUtil.cpp:31-186) ---
struct hkcdBspBooleanImpl : public hkcdPlanarGeometryBooleanUtil::BooleanState
{
	typedef hkcdPlanarGeometry::PlaneId                 PlaneId;
	typedef hkcdPlanarGeometry::PolygonId               PolygonId;
	typedef hkcdPlanarSolid::Node                       Node;
	typedef hkcdPlanarSolid::NodeId                     NodeId;
	typedef hkcdPlanarSolid::NodeTypes                  NodeType;
	typedef hkHandle<hkUint32, 0, struct CellIdDiscriminant> CellId;
	typedef hkcdPlanarGeometryBooleanUtil::Operation    Operation;
	typedef hkcdPlanarCsgOperand                        CsgOperand;

	struct StackEntry
	{
		enum
		{
			IDX_TREE_A_BIT     = hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT,
			IS_RIGHT_CHILD_BIT = IDX_TREE_A_BIT + 1,
			COMPUTE_RESULT_A   = IS_RIGHT_CHILD_BIT + 1,
			COMPUTE_RESULT_B   = COMPUTE_RESULT_A + 1,
		};

		__forceinline void set(NodeId nodeIdA, NodeId nodeIdB, NodeId parentNodeIdA, NodeId parentNodeIdB,
			int idxTreeA, int childIdx, int computeResultA, int computeResultB, CellId regionId)
		{
			m_nodeIdA      = nodeIdA.valueUnchecked();
			m_nodeIdB      = nodeIdB.valueUnchecked();
			m_parentNodeIdA = parentNodeIdA.valueUnchecked();
			m_parentNodeIdB = parentNodeIdB.valueUnchecked();
			m_regionId     = regionId.valueUnchecked();
			m_flags = (idxTreeA << IDX_TREE_A_BIT)
			        | (childIdx << IS_RIGHT_CHILD_BIT)
			        | (computeResultA << COMPUTE_RESULT_A)
			        | (computeResultB << COMPUTE_RESULT_B);
		}

		__forceinline NodeId getNodeIdA() const { return NodeId(m_nodeIdA); }
		__forceinline NodeId getNodeIdB() const { return NodeId(m_nodeIdB); }

	protected:
		hkUint32 m_nodeIdA;
		hkUint32 m_nodeIdB;
		hkUint32 m_parentNodeIdA;
		hkUint32 m_parentNodeIdB;
		hkUint32 m_regionId;
		hkUint32 m_flags;
	};

	__forceinline hkcdBspBooleanImpl()
	:	m_operandToMerge(nullptr)
	,	m_regions(nullptr)
	,	m_regions2d(nullptr)
	{
		m_result[0] = nullptr;
		m_result[1] = nullptr;
	}

	void setOperatorsForInPlaceMerge2d(CsgOperand* inputOutputOperand, hkcdPlanarGeometry& commonGeom, PlaneId supportPlaneId);

	__forceinline void mergeInPlace2d(const CsgOperand* operandToMergeWith, Operation op, bool collapse = true)
	{
		mergeInPlace<hkcdConvexCellsTree2D>(m_regions2d, operandToMergeWith, op, collapse);
	}

	void finalizeInPlaceMerge2d(CsgOperand& operandInOut, bool collapse = false);

protected:
	template <typename TREE>
	void mergeInPlace(TREE* regions, const CsgOperand* operandToMergeWith, Operation op, bool collapse);

	__forceinline NodeType eval(NodeType labelA, Operation op, NodeType labelB)
	{
		const int labelCode = ((labelA << 2) | labelB) << 1;
		const hkUint32 opCode = (op == hkcdPlanarGeometryBooleanUtil::OP_UNION) ? 0xFFE4D5C7 : 0xFFEAE4E3;
		return (NodeType)((opCode >> labelCode) & 3);
	}

	void initializeStackWithLeaves(const hkcdPlanarSolid* tree, hkArray<StackEntry>& stack);

public:
	hkRefPtr<const hkcdPlanarCsgOperand> m_operandToMerge;
	hkcdConvexCellsTree3D* m_regions;
	hkcdConvexCellsTree2D* m_regions2d;
	hkBool m_swapInputTrees;
	hkRefPtr<hkcdPlanarCsgOperand> m_result[2];
};

// src: Havok 2013.2 hkcdPlanarGeometryBooleanUtil.cpp:421
// @f4-second-body 0x141fec6f0
void hkcdBspBooleanImpl::initializeStackWithLeaves(const hkcdPlanarSolid* tree, hkArray<StackEntry>& stack)
{
	{
		NodeId nodeId = tree->getRootNodeId();
		if ( !nodeId.isValid() )
		{
			return;
		}

		const Node& node = tree->getNode(nodeId);
		StackEntry& entry = stack.expandOne();
		entry.set(nodeId, NodeId::invalid(), NodeId::invalid(), NodeId::invalid(), 0, 0, 0, 0, CellId(node.m_data));
	}

	int head = 1;
	int queue = 0;
	while ( queue < head )
	{
		const StackEntry& entry = stack[queue];
		NodeId nodeId = entry.getNodeIdA();
		const Node& node = tree->getNode(nodeId);
		if ( node.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_INTERNAL )
		{
			stack.removeAt(queue);

			const Node& leftNode = tree->getNode(node.m_left);
			StackEntry& leftEntry = stack.expandOne();
			leftEntry.set(node.m_left, NodeId::invalid(), NodeId::invalid(), NodeId::invalid(), 0, 0, 0, 0, CellId(leftNode.m_data));

			const Node& rightNode = tree->getNode(node.m_right);
			StackEntry& rightEntry = stack.expandOne();
			rightEntry.set(node.m_right, NodeId::invalid(), NodeId::invalid(), NodeId::invalid(), 0, 0, 0, 0, CellId(rightNode.m_data));

			head++;
		}
		else
		{
			queue++;
		}
	}
}

// src: Havok 2013.2 hkcdPlanarGeometryBooleanUtil.cpp:490
// @f4-second-body 0x141fec980
template <typename T>
void hkcdBspBooleanImpl::mergeInPlace(T* regions, const CsgOperand* operandToMergeWith, Operation op, bool collapse)
{
	hkcdPlanarSolid* treeA = m_result[0]->accessSolid();
	const hkcdPlanarSolid* treeB = operandToMergeWith->getSolid();

	const int treeDepthA = treeA->computeMaxDepth();
	const int treeDepthB = treeB->computeMaxDepth();
	const int approxStackSize = (treeDepthA + treeDepthB) << 1;
	hkArray<StackEntry> stack;
	stack.reserve(approxStackSize);

	initializeStackWithLeaves(treeA, stack);

	while ( stack.getSize() )
	{
		const StackEntry entry = stack[0];
		stack.removeAt(0);
		NodeId nodeIdA = entry.getNodeIdA();
		NodeId nodeIdB = entry.getNodeIdB();
		if ( !nodeIdB.isValid() )
		{
			nodeIdB = treeB->getRootNodeId();
		}

		Node& nodeA = treeA->accessNode(nodeIdA);
		const typename T::CellId regionId = typename T::CellId(nodeA.m_data);

		if ( !regionId.isValid() )
		{
			nodeA.m_typeAndFlags = hkcdPlanarSolid::NODE_TYPE_UNKNOWN;
			continue;
		}

		NodeType labels[2];
		labels[0] = treeA->getNodeLabel(nodeIdA);
		labels[1] = treeB->getNodeLabel(nodeIdB);

		if ( labels[1] == hkcdPlanarSolid::NODE_TYPE_IN || labels[1] == hkcdPlanarSolid::NODE_TYPE_OUT )
		{
			if ( labels[0] != hkcdPlanarSolid::NODE_TYPE_UNKNOWN )
			{
				nodeA.m_typeAndFlags = eval(labels[0], op, labels[1]);
			}
			else
			{
				nodeA.m_typeAndFlags = labels[1];
			}
			continue;
		}

		if ( labels[0] == hkcdPlanarSolid::NODE_TYPE_IN || labels[0] == hkcdPlanarSolid::NODE_TYPE_OUT )
		{
			const NodeType In_op_B = eval(hkcdPlanarSolid::NODE_TYPE_IN, op, labels[0]);
			const NodeType Out_op_B = eval(hkcdPlanarSolid::NODE_TYPE_OUT, op, labels[0]);
			if ( In_op_B == Out_op_B )
			{
				continue;
			}
		}

		const Node& nodeB = treeB->getNode(nodeIdB);
		const PlaneId splitPlaneId = nodeB.m_planeId;

		typename T::CellId insideRegionId, outsideRegionId;
		regions->splitCell(nullptr, regionId, splitPlaneId, insideRegionId, outsideRegionId);

		nodeA.m_planeId = splitPlaneId;
		nodeA.m_typeAndFlags = hkcdPlanarSolid::NODE_TYPE_INTERNAL;

		{
			NodeId newChildId0 = NodeId::invalid();
			newChildId0 = treeA->createNode(PlaneId::invalid(), NodeId::invalid(), NodeId::invalid());
			Node& node0 = treeA->accessNode(newChildId0);
			node0.m_parent = nodeIdA;
			node0.m_data = insideRegionId.valueUnchecked();
			node0.m_typeAndFlags = hkcdPlanarSolid::NODE_TYPE_UNKNOWN;

			NodeId newChildId1 = NodeId::invalid();
			newChildId1 = treeA->createNode(PlaneId::invalid(), NodeId::invalid(), NodeId::invalid());
			Node& node1 = treeA->accessNode(newChildId1);
			node1.m_parent = nodeIdA;
			node1.m_data = outsideRegionId.valueUnchecked();
			node1.m_typeAndFlags = hkcdPlanarSolid::NODE_TYPE_UNKNOWN;

			Node& nA = treeA->accessNode(nodeIdA);
			const Node& nB = treeB->getNode(nodeIdB);
			nA.setChildId(0, newChildId0);
			nA.setChildId(1, newChildId1);

			StackEntry* se = stack.expandBy(2);
			se[0].set(nA.m_left, nB.m_left, NodeId(0), NodeId(0), 0, 0, 0, 0, CellId(insideRegionId.valueUnchecked()));
			se[1].set(nA.m_right, nB.m_right, NodeId(0), NodeId(0), 0, 0, 0, 0, CellId(outsideRegionId.valueUnchecked()));
		}
	}

	if ( collapse )
	{
		treeA->collapseUnknownLabels();
		treeA->collapseIdenticalLabels();
		treeA->optimizeStorage();
	}
}

// src: Havok 2013.2 hkcdPlanarGeometryBooleanUtil.cpp:724
// @f4-second-body 0x141feba80
void hkcdBspBooleanImpl::finalizeInPlaceMerge2d(CsgOperand& operandInOut, bool collapse)
{
	hkcdPlanarSolid* result = m_result[0]->accessSolid();

	if ( collapse )
	{
		result->collapseUnknownLabels();
		result->collapseIdenticalLabels();
		result->optimizeStorage();
	}

	if ( m_regions2d )
	{
		m_regions2d->accessCells()->accessPolygons().clear();
		delete m_regions2d;
		m_regions2d = nullptr;
	}

	operandInOut = *m_result[0];
}

// src: Havok 2013.2 hkcdPlanarGeometryBooleanUtil.cpp:905
// @f4-second-body 0x141feb8c0
void hkcdBspBooleanImpl::setOperatorsForInPlaceMerge2d(CsgOperand* inputOutputOperand, hkcdPlanarGeometry& commonGeom, PlaneId supportPlaneId)
{
	hkcdPlanarSolid* inputOutputTree = inputOutputOperand->accessSolid();
	m_result[0] = inputOutputOperand;

	m_regions2d = new hkcdConvexCellsTree2D(&commonGeom, supportPlaneId);
	const PolygonId firstRegionId = m_regions2d->createBoundaryCell();

	NodeId newNodeId = inputOutputTree->createNode(PlaneId::invalid(), NodeId::invalid(), NodeId::invalid());
	Node& node = inputOutputTree->accessNode(newNodeId);
	node.m_parent = NodeId::invalid();
	node.m_data = firstRegionId.valueUnchecked();
	node.m_typeAndFlags = hkcdPlanarSolid::NODE_TYPE_UNKNOWN;
	inputOutputTree->setRootNode(newNodeId);
}

// src: Havok 2013.2 hkcdPlanarGeometryBooleanUtil.cpp:1011
void __cdecl hkcdPlanarGeometryBooleanUtil::addCoplanarPolygonsToMesh(hkcdPlanarGeometry& workingGeom, const hkArray<PolygonId>& coplanarPolysIn, int numPolysOfA, hkArray<PolygonId>& meshPolysOut)
{
	const int numTotPolys = coplanarPolysIn.getSize();
	const int numPolysOfB = numTotPolys - numPolysOfA;

	// Nothing to merge when every polygon comes from the same operand
	if ( !numPolysOfA || !numPolysOfB )
	{
		meshPolysOut.append(coplanarPolysIn);
		return;
	}

	// Few polygons, or one side much smaller than the other: the paired test is cheaper
	const hkReal ratioA = (hkReal)numPolysOfA / (hkReal)numTotPolys;
	const hkReal ratioB = (hkReal)numPolysOfB / (hkReal)numTotPolys;
	if ( (numTotPolys < 200) || (((ratioA < 0.15f) || (ratioB < 0.15f)) && (numTotPolys < 10000)) )
	{
		addCoplanarPolygonsToMeshPairedIntersectionTest(workingGeom, coplanarPolysIn, numPolysOfA, meshPolysOut);
		return;
	}

	// Copy the polygons of B
	hkArray<PolygonId> polyBToCutIds;
	polyBToCutIds.setSize(numPolysOfB);
	int numCopied = 0;
	for (int i = 0; i < numPolysOfB; i++)
	{
		polyBToCutIds[numCopied] = coplanarPolysIn[i + numPolysOfA];
		numCopied++;
	}

	// Surface of A
	hkcdPlanarCsgOperand surfaceA;
	{
		hkcdPlanarSolid* newSolid = new hkcdPlanarSolid(workingGeom.getPlanesCollection(), 0, workingGeom.accessDebugger());
		surfaceA.setGeometry(&workingGeom);
		surfaceA.setSolid(newSolid);
		newSolid->removeReference();
	}

	hkcdBspBooleanImpl boolOp;
	boolOp.setOperatorsForInPlaceMerge2d(&surfaceA, workingGeom, workingGeom.getPolygon(coplanarPolysIn[0]).getSupportPlaneId());

	for (int k = 0; k < numPolysOfA; k++)
	{
		const PolygonId polyId = coplanarPolysIn[k];

		// Convex solid bounded by the polygon's edges
		hkcdPlanarSolid surfaceTmp(workingGeom.getPlanesCollection());
		hkcdPlanarCsgOperand tmpOperand;
		tmpOperand.setGeometry(&workingGeom);
		tmpOperand.setSolid(&surfaceTmp);

		const int numBounds = workingGeom.getNumBoundaryPlanes(polyId);
		hkArray<PlaneId> planesIds;
		for (int b = 0; b < numBounds; b++)
		{
			planesIds.pushBack(workingGeom.getPolygon(polyId).getBoundaryPlaneId(b));
		}

		surfaceTmp.buildConvex(planesIds.begin(), planesIds.getSize());

		// Union with the surface built so far
		boolOp.mergeInPlace2d(&tmpOperand, OP_UNION);
	}

	boolOp.finalizeInPlaceMerge2d(surfaceA);

	// Split the polygons of B by the surface of A
	hkArray<PolygonId> insidePolys;
	hkArray<PolygonId> outsidePolys;
	hkArray<PolygonId> boundPolys;
	surfaceA.accessSolid()->classifyPolygons(workingGeom, polyBToCutIds, insidePolys, boundPolys, outsidePolys);

	// Keep all polygons of A and the parts of B outside A
	if ( numPolysOfA > 0 )				meshPolysOut.append(&coplanarPolysIn[0], numPolysOfA);
	if ( outsidePolys.getSize() > 0 )	meshPolysOut.append(&outsidePolys[0], outsidePolys.getSize());
}
