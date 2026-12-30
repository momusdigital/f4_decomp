// Functions of Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f2cb50  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:564
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdPlanarSolid_buildTree2D {
// src: PC_PDB_2019 0x141f2cb50
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkPseudoRandomGenerator;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

// src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.h (PolygonId handle)
class hkcdPlanarGeometryPolygonCollection
{
	public:
		struct PolygonIdDiscriminant {};
		typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

// src: Havok 2014.1.0 hkcdPlanarGeometry.h (classify, split)
class hkcdPlanarGeometry
{
	public:
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		hkcdPlanarGeometryPredicates::Orientation classify(PolygonId polygonId, PlaneId splitPlaneId) const;
		void split(PolygonId polygonId, PlaneId splitPlaneId, PolygonId& insidePolygonIdOut, PolygonId& outsidePolygonIdOut);
};

// src: Havok 2014.1.0 hkcdPlanarEntity.h
class hkcdPlanarEntity : public hkReferencedObject
{
	public:
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

	protected:
		hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// src: Havok 2014.1.0 hkcdPlanarSolid.h, hkcdPlanarSolid.inl
class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:
		struct Node;
		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const;
			__forceinline Node& accessNode(NodeId nodeId);
			__forceinline NodeId allocate();

		protected:
			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			__forceinline Node()
			:	m_parent(NodeId::invalid())
			,	m_typeAndFlags(NODE_TYPE_FREE)
			{}

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		void buildTree2D(hkcdPlanarGeometry& polySoup, hkPseudoRandomGenerator& rng, hkArray<PlaneId>& planes, const hkArray<PolygonId>& polygons, hkcdPlanarEntityDebugger* debugger);

		__forceinline Node& accessNode(NodeId nodeId);
		__forceinline NodeId createInsideNode(NodeId parentId);
		__forceinline NodeId createOutsideNode(NodeId parentId);

	protected:
		int pickSplittingPlane(const hkcdPlanarGeometry& geom, hkPseudoRandomGenerator& rng,
								const PlaneId* __restrict planeIds, int numPlanes,
								const PolygonId* __restrict polygonIds, int numPolygons);

	protected:
		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

__forceinline const hkcdPlanarSolid::Node& hkcdPlanarSolid::NodeStorage::getNode(NodeId nodeId) const
{
	return m_storage[nodeId.value()];
}

__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::NodeStorage::accessNode(NodeId nodeId)
{
	return m_storage[nodeId.value()];
}

__forceinline hkcdPlanarSolid::NodeId hkcdPlanarSolid::NodeStorage::allocate()
{
	// Check if space
	if ( m_firstFreeNodeId.isValid() )
	{
		const NodeId ret	= m_firstFreeNodeId;
		m_firstFreeNodeId	= getNode(m_firstFreeNodeId).m_nextFreeNodeId;
		accessNode(ret).m_nextFreeNodeId = NodeId::invalid();
		return ret;
	}
	else
	{
		m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
		return NodeId(m_storage.getSize() - 1);
	}
}

__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::accessNode(NodeId nodeId)	{	return m_nodes->accessNode(nodeId);	}

__forceinline hkcdPlanarSolid::NodeId hkcdPlanarSolid::createInsideNode(NodeId parentId)
{
	NodeId inNodeId				= m_nodes->allocate();
	Node& nodeIn				= accessNode(inNodeId);
	nodeIn.m_left				= NodeId::invalid();
	nodeIn.m_right				= NodeId::invalid();
	nodeIn.m_typeAndFlags		= NODE_TYPE_IN;
	nodeIn.m_planeId			= PlaneId::invalid();
	nodeIn.m_parent				= parentId;
	nodeIn.m_data				= 0;
	return inNodeId;
}

__forceinline hkcdPlanarSolid::NodeId hkcdPlanarSolid::createOutsideNode(NodeId parentId)
{
	NodeId outNodeId			= m_nodes->allocate();
	Node& nodeOut				= accessNode(outNodeId);
	nodeOut.m_left				= NodeId::invalid();
	nodeOut.m_right				= NodeId::invalid();
	nodeOut.m_typeAndFlags		= NODE_TYPE_OUT;
	nodeOut.m_planeId			= PlaneId::invalid();
	nodeOut.m_parent			= parentId;
	nodeOut.m_data				= 0;
	return outNodeId;
}

// src: Havok 2013.2 hkcdPlanarSolid.cpp:275 (hkcdBspImpl utility types)
namespace hkcdBspImpl
{
	// Type shortcuts
	typedef hkcdPlanarGeometry::PlaneId			PlaneId;
	typedef hkcdPlanarGeometry::PolygonId		PolygonId;
	typedef hkcdPlanarSolid::NodeId		NodeId;

	/// Stack entry
	struct StackEntry
	{
		PlaneId* m_planeIds;			///< The array of plane Ids that can be used to classify the polygons
		PolygonId* m_polygonIds;		///< The array of polygon Ids that still need to be classified
		int m_numPlaneIds;				///< The number of plane Ids
		int m_numPolygonIds;			///< The number of polygon Ids
		int m_isLeftChild;				///< True if this child is the left child of the parent node
		NodeId m_parentNodeId;			///< The parent node that pushed this entry
	};

	/// The stack
	class Stack
	{
		public:

			enum { LEFT_CHILD_FLAG	= 0x80000000, };

		public:

			__forceinline void pop(StackEntry& entryOut)
			{
				const int n = m_storage.getSize();
				entryOut.m_isLeftChild		= m_storage[n - 2] & LEFT_CHILD_FLAG;
				entryOut.m_parentNodeId		= NodeId(m_storage[n - 1]);
				entryOut.m_numPolygonIds	= m_storage[n - 2] & (~LEFT_CHILD_FLAG);
				entryOut.m_numPlaneIds		= m_storage[n - 3];
				entryOut.m_polygonIds		= reinterpret_cast<PolygonId*>(&m_storage[n - 3 - entryOut.m_numPolygonIds]);
				entryOut.m_planeIds			= reinterpret_cast<PlaneId*>(&m_storage[n - 3 - entryOut.m_numPolygonIds - entryOut.m_numPlaneIds]);
				m_storage.setSize(n - 3 - entryOut.m_numPolygonIds - entryOut.m_numPlaneIds);
			}

			__forceinline void push(const StackEntry& entryIn)
			{
				const int n = m_storage.getSize() + entryIn.m_numPlaneIds + entryIn.m_numPolygonIds + 3;
				m_storage.setSize(n);
				hkString::memCpy4(&m_storage[n - 3 - entryIn.m_numPolygonIds - entryIn.m_numPlaneIds], entryIn.m_planeIds, entryIn.m_numPlaneIds);
				hkString::memCpy4(&m_storage[n - 3 - entryIn.m_numPolygonIds], entryIn.m_polygonIds, entryIn.m_numPolygonIds);
				m_storage[n - 3]	= entryIn.m_numPlaneIds;
				m_storage[n - 2]	= entryIn.m_numPolygonIds | (entryIn.m_isLeftChild ? (int)LEFT_CHILD_FLAG : 0);
				m_storage[n - 1]	= entryIn.m_parentNodeId.valueUnchecked();
			}

			__forceinline bool isEmpty() const
			{
				return !m_storage.getSize();
			}

		protected:

			hkArray<int> m_storage;	///< The stack storage
	};
}

// src: Havok 2013.2 hkcdPlanarSolid.cpp:555 (buildTree2D)
//	Builds the tree for the given set of planes, considering the plane as delimiting a flat surface
void hkcdPlanarSolid::buildTree2D(hkcdPlanarGeometry& polySoup, hkPseudoRandomGenerator& rng, hkArray<PlaneId>& srcPlaneIds, const hkArray<PolygonId>& srcPolygonIds, hkcdPlanarEntityDebugger* debugger)
{
	// Type shortcuts
	typedef hkcdBspImpl::Stack		Stack;
	typedef hkcdBspImpl::StackEntry	StackEntry;

	// Preallocate the working memory
	const int numSrcPlanes	= srcPlaneIds.getSize();
	const int numSrcPolys	= srcPolygonIds.getSize();
	hkArray<PolygonId> frontPolyIds;	frontPolyIds.reserve(numSrcPolys);
	hkArray<PolygonId> backPolyIds;		backPolyIds.reserve(numSrcPolys);
	hkArray<PlaneId> frontPlaneIds;		frontPlaneIds.reserve(numSrcPlanes);
	hkArray<PlaneId> backPlaneIds;		backPlaneIds.reserve(numSrcPlanes);

	// Push all original data on the stack
	Stack stack;
	{
		StackEntry entry;
		entry.m_planeIds		= srcPlaneIds.begin();
		entry.m_polygonIds		= const_cast<PolygonId*>(srcPolygonIds.begin());
		entry.m_numPlaneIds		= numSrcPlanes;
		entry.m_numPolygonIds	= numSrcPolys;
		entry.m_parentNodeId	= NodeId::invalid();
		entry.m_isLeftChild		= false;
		stack.push(entry);
	}

	// While the stack is not empty, pop and process each entry
	while ( !stack.isEmpty() )
	{
		// Pop entry
		StackEntry entry;
		stack.pop(entry);

		// Pick a splitting plane
		const int splitPlaneIdx		= pickSplittingPlane(polySoup, rng, entry.m_planeIds, entry.m_numPlaneIds, entry.m_polygonIds, entry.m_numPolygonIds);
		const PlaneId splitPlaneId	= entry.m_planeIds[splitPlaneIdx];
		for (int k = splitPlaneIdx + 1; k < entry.m_numPlaneIds; k++)
		{
			entry.m_planeIds[k - 1] = entry.m_planeIds[k];
		}
		entry.m_numPlaneIds--;

		// Classify polygons w.r.t. the splitting plane
		frontPolyIds.setSize(0);	backPolyIds.setSize(0);
		for (int k = 0; k < entry.m_numPolygonIds; k++)
		{
			const PolygonId polyId = entry.m_polygonIds[k];
			const hkcdPlanarGeometryPredicates::Orientation ori = polySoup.classify(polyId, splitPlaneId);

			switch ( ori )
			{
			case hkcdPlanarGeometryPredicates::IN_FRONT_OF:	frontPolyIds.pushBack(polyId);	break;
			case hkcdPlanarGeometryPredicates::BEHIND:		backPolyIds.pushBack(polyId);	break;

			case hkcdPlanarGeometryPredicates::INTERSECT:
				{
					// We need to split the polygon with the plane
					PolygonId splitInside, splitOutside;
					polySoup.split(polyId, splitPlaneId, splitInside, splitOutside);
					backPolyIds.pushBack(splitInside);
					frontPolyIds.pushBack(splitOutside);
				}
				break;

			default:	// On plane
				break;
			}
		}

		// Allocate a new node
		NodeId nodeId = m_nodes->allocate();
		{
			Node& node			= accessNode(nodeId);
			node.m_left			= NodeId::invalid();
			node.m_right		= NodeId::invalid();
			node.m_typeAndFlags	= NODE_TYPE_INTERNAL;
			node.m_planeId		= splitPlaneId;
			node.m_parent		= entry.m_parentNodeId;

			if ( entry.m_parentNodeId.isValid() )
			{
				Node& parent = accessNode(entry.m_parentNodeId);
				if ( entry.m_isLeftChild )	{	parent.m_left	= nodeId;	}
				else						{	parent.m_right	= nodeId;	}
			}
			else
			{
				m_rootNodeId = nodeId;
			}
		}

		// Gather the left & right planes
		backPlaneIds.setSize(0);
		if ( backPolyIds.getSize() )
		{
			// Polygon planes might not match the BSP planes, just pass all!
			backPlaneIds.append(entry.m_planeIds, entry.m_numPlaneIds);
		}
		frontPlaneIds.setSize(0);
		if ( frontPolyIds.getSize() )
		{
			// Polygon planes might not match the BSP planes, just pass all!
			frontPlaneIds.append(entry.m_planeIds, entry.m_numPlaneIds);
		}

		// Recurse on left
		if ( backPlaneIds.getSize() )
		{
			StackEntry leftEntry;
			leftEntry.m_isLeftChild		= true;
			leftEntry.m_polygonIds		= backPolyIds.begin();
			leftEntry.m_numPolygonIds	= backPolyIds.getSize();
			leftEntry.m_planeIds		= backPlaneIds.begin();
			leftEntry.m_numPlaneIds		= backPlaneIds.getSize();
			leftEntry.m_parentNodeId	= nodeId;
			stack.push(leftEntry);
		}
		else
		{
			const NodeId leafNode			= ( backPolyIds.getSize() ) ? createInsideNode(nodeId) : createOutsideNode(nodeId);
			accessNode(nodeId).m_left		= leafNode;
		}

		// Recurse on right
		if ( frontPlaneIds.getSize() )
		{
			StackEntry rightEntry;
			rightEntry.m_isLeftChild	= false;
			rightEntry.m_polygonIds		= frontPolyIds.begin();
			rightEntry.m_numPolygonIds	= frontPolyIds.getSize();
			rightEntry.m_planeIds		= frontPlaneIds.begin();
			rightEntry.m_numPlaneIds	= frontPlaneIds.getSize();
			rightEntry.m_parentNodeId	= nodeId;
			stack.push(rightEntry);
		}
		else
		{
			const NodeId leafNode			= ( frontPolyIds.getSize() ) ? createInsideNode(nodeId) : createOutsideNode(nodeId);
			accessNode(nodeId).m_right		= leafNode;
		}
	}
}
}   // namespace ns_hkcdPlanarSolid_buildTree2D
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f2e8b0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:1194
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdPlanarSolid_classifyInsideOrBoundaryPolygons {
// src: PC_PDB_2019 0x141f2e8b0
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.h (PolygonId handle)
class hkcdPlanarGeometryPolygonCollection
{
	public:
		struct PolygonIdDiscriminant {};
		typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

// src: Havok 2014.1.0 hkcdPlanarGeometry.h (classify, split)
class hkcdPlanarGeometry
{
	public:
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

		hkcdPlanarGeometryPredicates::Orientation classify(PolygonId polygonId, PlaneId splitPlaneId) const;
		void split(PolygonId polygonId, PlaneId splitPlaneId, PolygonId& insidePolygonIdOut, PolygonId& outsidePolygonIdOut);
};

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

// src: Havok 2014.1.0 hkcdPlanarEntity.h
class hkcdPlanarEntity : public hkReferencedObject
{
	public:
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

	protected:
		hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// src: Havok 2014.1.0 hkcdPlanarSolid.h, hkcdPlanarSolid.inl
class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:
		struct Node;
		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline Node& accessNode(NodeId nodeId);
			__forceinline int getCapacity() const;

		protected:
			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		enum NodeTypes
		{
			NODE_TYPE_INTERNAL	= 0x0,
			NODE_TYPE_IN		= 0x1,
			NODE_TYPE_OUT		= 0x2,
			NODE_TYPE_UNKNOWN	= 0x3,
			NODE_TYPE_INVALID	= 0x4,
			NODE_TYPE_FREE		= 0xF,
		};

		struct Node
		{
			__forceinline bool isAllocated() const;

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

		struct ArrayMgr;

		void classifyInsideOrBoundaryPolygons(hkcdPlanarGeometry& polySoup, const hkArray<PolygonId>& polygonsIn, hkArray<PolygonId>& insideOrBoundPolyIds, ArrayMgr* arrayMgr);

		__forceinline Node& accessNode(NodeId nodeId);

	protected:
		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::NodeStorage::accessNode(NodeId nodeId)
{
	return m_storage[nodeId.value()];
}

__forceinline int hkcdPlanarSolid::NodeStorage::getCapacity() const
{
	return m_storage.getSize();
}

__forceinline bool hkcdPlanarSolid::Node::isAllocated() const
{
	return m_typeAndFlags != NODE_TYPE_FREE;
}

__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::accessNode(NodeId nodeId)	{	return m_nodes->accessNode(nodeId);	}

// hkArray<PolygonId>::swap, an out-of-line member template instance
void hkArray_swap_uint(hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>* self, hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId>& other);

// src: Havok 2013.2 hkcdPlanarSolid.cpp:1185 (classifyInsideOrBoundaryPolygons)
//	Special case of the classifies, where only the inside OR boundary polys are needed
void hkcdPlanarSolid::classifyInsideOrBoundaryPolygons(hkcdPlanarGeometry& polySoup, const hkArray<PolygonId>& polygonsIn, hkArray<PolygonId>& insideOrBoundPolyIds, ArrayMgr* arrayMgr)
{
	typedef hkcdPlanarGeometryPredicates::Orientation Orientation;
	hkArray< hkArray<PlaneId> > solidCellsPlaneIds;

	// First, get all the solid nodes
	int biggestArrayId = -1;
	int numPlanesinBiggestArray = -1;
	for (int k = m_nodes->getCapacity() - 1; k >= 0; k--)
	{
		NodeId nodeId(k);
		Node* node = &accessNode(nodeId);
		if ( node->isAllocated() )
		{
			if ( node->m_typeAndFlags == NODE_TYPE_IN )
			{
				hkArray<PlaneId>& solidCellPlaneIds = solidCellsPlaneIds.expandOne();
				// We got one, collect all the planes that form the convex solid cell
				int nbPlanes = 0;
				while ( node->m_parent.isValid() )
				{
					node = &accessNode(node->m_parent);
					nbPlanes++;
				}
				if ( nbPlanes > numPlanesinBiggestArray )
				{
					numPlanesinBiggestArray	= nbPlanes;
					biggestArrayId			= solidCellsPlaneIds.getSize() - 1;
				}
				solidCellPlaneIds.reserve(nbPlanes);
				node = &accessNode(nodeId);
				NodeId prevNodeId = nodeId;
				while ( node->m_parent.isValid() )
				{
					const NodeId parentId	= node->m_parent;
					node					= &accessNode(parentId);
					if ( node->m_left == prevNodeId )
					{
						solidCellPlaneIds.pushBack(node->m_planeId);
					}
					else
					{
						solidCellPlaneIds.pushBack(hkcdPlanarGeometryPrimitives::getOppositePlaneId(node->m_planeId));
					}
					prevNodeId = parentId;
				}
			}
		}
	}

	const int numSolidCells = solidCellsPlaneIds.getSize();
	if ( numSolidCells == 0 )
	{
		return;
	}

	// Compute a common plane path
	if ( numSolidCells > 1 )
	{
		hkArray<PlaneId> commonPlanePath;
		commonPlanePath.append(solidCellsPlaneIds[biggestArrayId]);
		for (int i = 0 ; i < numSolidCells ; i++)
		{
			if ( i == biggestArrayId )		continue;
			// Find the common planes (starting from the end)
			hkArray<PlaneId>& currPlaneArray = solidCellsPlaneIds[i];
			int numCommonPlanes = 0;
			for (int p = currPlaneArray.getSize() - 1, pRef = commonPlanePath.getSize() - 1 ; p >= 0 && pRef >= 0 ; p--, pRef--)
			{
				if ( currPlaneArray[p].value() == commonPlanePath[p].value() )
				{
					numCommonPlanes++;
				}
				else
				{
					break;
				}
			}
			commonPlanePath.setSize(numCommonPlanes);
		}
		solidCellsPlaneIds.pushBack(commonPlanePath);
	}

	// Classify all the polys against the common plane path, then against all solid cells
	hkArray<PolygonId> polysOnCommonPath, currInsidePolyIds, nextInsidePolyIds;
	insideOrBoundPolyIds.setSize(0);
	insideOrBoundPolyIds.reserve(polygonsIn.getSize()*2);
	nextInsidePolyIds.reserve(polygonsIn.getSize()*2);
	currInsidePolyIds.append(polygonsIn);

	for (int sc = solidCellsPlaneIds.getSize() - 1 ; sc >= 0 ; sc--)
	{
		hkArray<PlaneId>& currPlaneArray = solidCellsPlaneIds[sc];
		if ( sc != solidCellsPlaneIds.getSize() - 1 )
		{
			currInsidePolyIds.setSize(0);
			currInsidePolyIds.append(polysOnCommonPath);
		}
		for (int p = currPlaneArray.getSize() - 1 ; p >= 0 ; p--)
		{
			for (int polyIdx = currInsidePolyIds.getSize() - 1 ; polyIdx >= 0 ; polyIdx--)
			{
				const PolygonId polyId	= currInsidePolyIds[polyIdx];
				const Orientation ori	= polySoup.classify(polyId, currPlaneArray[p]);

				switch ( ori )
				{
				case hkcdPlanarGeometryPredicates::IN_FRONT_OF:	break;
				case hkcdPlanarGeometryPredicates::BEHIND:		nextInsidePolyIds.pushBack(polyId);	break;
				case hkcdPlanarGeometryPredicates::INTERSECT:
					{
						// We need to split the polygon into 2 parts
						PolygonId splitInside, splitOutside;
						polySoup.split(polyId, currPlaneArray[p], splitInside, splitOutside);

						nextInsidePolyIds.pushBack(splitInside);
					}
					break;
				default:
					{
						nextInsidePolyIds.pushBack(polyId);		// Add on boundary as well
					}
					break;
				}
			}

			// Swap poly ids
			hkArray_swap_uint(&currInsidePolyIds, nextInsidePolyIds);
			nextInsidePolyIds.setSize(0);
		}

		// Add the polys to the results
		if ( sc != solidCellsPlaneIds.getSize() - 1 || solidCellsPlaneIds.getSize() == 1 )
		{
			insideOrBoundPolyIds.append(currInsidePolyIds);
		}
		else
		{
			polysOnCommonPath.append(currInsidePolyIds);
		}
	}

}
}   // namespace ns_hkcdPlanarSolid_classifyInsideOrBoundaryPolygons
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
