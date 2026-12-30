// src: PC_PDB_2019 0x141f2bb90 (names, layouts)
// src: Havok 2013.2 source (hkcdPlanarSolid.cpp:275-337 hkcdBspImpl::Stack, :396 buildTree)
// src: Havok 2014.1.0 (hkcdPlanarSolid.h/.inl NodeStorage, hkcdPlanarGeometry.h/.inl, hkcdPlanarGeometryPolygonCollection.h/.inl, hkSort.h)
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
class hkPseudoRandomGenerator;

namespace hkcdPlanarGeometryPrimitives
{
	// src: Havok 2014.1.0 hkcdPlanarGeometryPrimitivesCollection.h:19
	template <int LogMaxN>
	class Collection : public hkReferencedObject
	{
	public:
		enum
		{
			END_PAYLOAD_BIT		= LogMaxN + 1,
			END_PAYLOAD_FLAG	= 1 << END_PAYLOAD_BIT,
			BLOCK_FLAGS_MASK	= (hkUint32)(-1 << END_PAYLOAD_BIT),
			PAYLOAD_MASK		= ~BLOCK_FLAGS_MASK,
		};

		hkArray<int> m_storage;
	};
}

// src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.h:17, .inl:26,90
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT>
{
public:
	struct PolygonIdDiscriminant;
	typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
	typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	struct Polygon
	{
		__forceinline PlaneId getSupportPlaneId() const
		{
			return PlaneId(m_supportId & PAYLOAD_MASK);
		}

		hkUint32 m_materialId;
		hkUint32 m_posCellId;
		hkUint32 m_negCellId;
		hkUint32 m_supportId;
	};

	__forceinline const Polygon& getPolygon(PolygonId polyId) const
	{
		return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
	}
};

// src: Havok 2014.1.0 hkcdPlanarEntity.h
class hkcdPlanarEntity : public hkReferencedObject
{
public:
	typedef hkcdPlanarGeometryPrimitives::PlaneId				PlaneId;
	typedef hkcdPlanarGeometryPolygonCollection::Polygon		Polygon;
	typedef hkcdPlanarGeometryPolygonCollection::PolygonId		PolygonId;

	hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// src: Havok 2014.1.0 hkcdPlanarGeometry.h, .inl:22
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
	hkcdPlanarGeometryPredicates::Orientation classify(PolygonId polygonId, PlaneId planeId) const;
	void split(PolygonId polygonId, PlaneId splitPlaneId, PolygonId& insidePolygonIdOut, PolygonId& outsidePolygonIdOut);
	void getAllPolygonsPlanes(const hkArray<PolygonId>& polygonsIn, hkArray<PlaneId>& planesOut, bool addBoundaryPlanes) const;

	__forceinline const Polygon& getPolygon(PolygonId polyId) const
	{
		return m_polys->getPolygon(polyId);
	}

	hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
	hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
};

// src: Havok 2014.1.0 hkcdPlanarSolid.h, hkcdPlanarSolid.inl
class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:
		struct Node;
		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;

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

		struct NodeStorage : public hkReferencedObject
		{
			__forceinline const Node& getNode(NodeId nodeId) const;
			__forceinline Node& accessNode(NodeId nodeId);
			__forceinline NodeId allocate();

		protected:
			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		void buildTree(hkcdPlanarGeometry& polySoup, hkPseudoRandomGenerator& rng, hkArray<PlaneId>& srcPlaneIds, const hkArray<PolygonId>& srcPolygonIds, bool useBoundaryPlanes, hkcdPlanarEntityDebugger* debugger);

		__forceinline Node& accessNode(NodeId nodeId);
		__forceinline NodeId createInsideNode(NodeId parentId);
		__forceinline NodeId createOutsideNode(NodeId parentId);

	protected:
		int pickSplittingPlane(const hkcdPlanarGeometry& geom, hkPseudoRandomGenerator& rng, const PlaneId* __restrict planeIds, int numPlanes, const PolygonId* __restrict polygonIds, int numPolygons);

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

// src: Havok 2014.1.0 hkSort.h:67,92,277 (less, eq, intersectionOfSortedLists)
namespace hkAlgorithm
{
	template <typename T>
	class less
	{
		public:

			__forceinline hkBool32 operator() ( const T& a, const T& b )
			{
				return ( a < b );
			}
	};

	template <typename T>
	class eq
	{
	public:

		__forceinline hkBool32 operator() (const T& a, const T& b)
		{
			return (a == b);
		}
	};

	template <typename T, typename Less, typename Eq>
	__forceinline int intersectionOfSortedLists(	const T* __restrict elementsA, int numElementsA,
													const T* __restrict elementsB, int numElementsB,
													T* __restrict elementsAB, Less cmpLess, Eq cmpEq)
	{
		int iA = 0, iB = 0, iAB = 0;
		while ( (iA < numElementsA) && (iB < numElementsB) )
		{
			const T& valA = elementsA[iA];
			const T& valB = elementsB[iB];
			if		( cmpLess(valA, valB) )	{	iA++;			}
			else if	( cmpEq(valA, valB) )	{	elementsAB[iAB++] = valA;	iA++;	iB++;	}
			else 							{	iB++;			}
		}

		return iAB;
	}

	template <typename T>
	__forceinline int intersectionOfSortedLists(	const T* __restrict elementsA, int numElementsA,
													const T* __restrict elementsB, int numElementsB,
													T* __restrict elementsAB)
	{
		return intersectionOfSortedLists(elementsA, numElementsA, elementsB, numElementsB, elementsAB, less<T>(), eq<T>());
	}
}

// src: Havok 2013.2 hkcdPlanarSolid.cpp:275-337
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

// src: Havok 2013.2 hkcdPlanarSolid.cpp:396 (buildTree)
//	Recursively builds the tree for the given set of planes
void hkcdPlanarSolid::buildTree(hkcdPlanarGeometry& polySoup, hkPseudoRandomGenerator& rng,
								hkArray<PlaneId>& srcPlaneIds, const hkArray<PolygonId>& srcPolygonIds, bool useBoundaryPlanes,
								hkcdPlanarEntityDebugger* debugger)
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
	hkArray<PlaneId> tempPlaneIds;		tempPlaneIds.reserve(numSrcPlanes);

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
		int numSameCoplanar = 0, numOppositeCoplanar = 0;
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
				{
					const PlaneId polySupportId = polySoup.getPolygon(polyId).getSupportPlaneId();
					if ( hkcdPlanarGeometryPrimitives::sameOrientationPlaneIds(polySupportId, splitPlaneId) )	{	numSameCoplanar++;		}
					else																						{	numOppositeCoplanar++;	}
				}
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
		if ( backPolyIds.getSize() )
		{
			tempPlaneIds.setSize(0);				polySoup.getAllPolygonsPlanes(backPolyIds, tempPlaneIds, useBoundaryPlanes);
			backPlaneIds.setSize(numSrcPlanes);		backPlaneIds.setSize(hkAlgorithm::intersectionOfSortedLists(entry.m_planeIds, entry.m_numPlaneIds, tempPlaneIds.begin(), tempPlaneIds.getSize(), backPlaneIds.begin()));
		}
		if ( frontPolyIds.getSize() )
		{
			tempPlaneIds.setSize(0);				polySoup.getAllPolygonsPlanes(frontPolyIds, tempPlaneIds, useBoundaryPlanes);
			frontPlaneIds.setSize(numSrcPlanes);	frontPlaneIds.setSize(hkAlgorithm::intersectionOfSortedLists(entry.m_planeIds, entry.m_numPlaneIds, tempPlaneIds.begin(), tempPlaneIds.getSize(), frontPlaneIds.begin()));
		}

		// Recurse on left
		if ( backPolyIds.getSize() )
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
			const NodeId leafNode			= ( numSameCoplanar ) ? createInsideNode(nodeId) : createOutsideNode(nodeId);
			accessNode(nodeId).m_left		= leafNode;
		}

		// Recurse on right
		if ( frontPolyIds.getSize() )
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
			const NodeId leafNode			= ( numSameCoplanar ) ? createOutsideNode(nodeId) : createInsideNode(nodeId);
			accessNode(nodeId).m_right		= leafNode;
		}
	}
}
