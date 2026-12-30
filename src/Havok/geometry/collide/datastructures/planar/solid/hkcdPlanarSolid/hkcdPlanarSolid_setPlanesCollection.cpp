#include "types/hkCriticalSection.h"
// src: PC_PDB_2019 0x141f2d8c0
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkVector4dComparison_maskToComparison_hkcdPlanarGeometry hkVector4dComparison_maskToComparison_hkcdPlanarSolid   // this unit's copy of the double mask table (SDK: static HK_ALIGN16 hkVector4dComparison_maskToComparison, hkSseVector4Comparison_D.inl:9), rebound as in verified 0x141ff5280
extern "C" __declspec(align(16)) const long long hkVector4dComparison_maskToComparison_hkcdPlanarSolid[4*2];
#include "hkPlanarPrelude.h"


// src: Havok 2013.2 hkcdPlanarGeometryPlanesCollection.h, hkcdPlanarGeometryPlanesCollection.inl (getPlane, addPlane)
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	public:
		typedef hkcdPlanarGeometryPrimitives::Plane			Plane;
		typedef hkcdPlanarGeometryPrimitives::PlaneId		PlaneId;

		__forceinline void getPlane(PlaneId planeId, Plane& planeOut) const;
		__forceinline PlaneId addPlane(const Plane& plane);

	protected:
		hkVector4 m_offsetAndScale;
		hkArray<Plane> m_planes;
		mutable hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
		mutable hkCriticalSection* m_criticalAccess;
};

__forceinline void hkcdPlanarGeometryPlanesCollection::getPlane(PlaneId planeId, Plane& planeOut) const
{
	const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
	const Plane& p = m_planes[idx];

	if ( planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG )
	{
		planeOut.setOpposite(p);
	}
	else
	{
		planeOut = p;
	}
}

__forceinline hkcdPlanarGeometryPlanesCollection::PlaneId hkcdPlanarGeometryPlanesCollection::addPlane(const Plane& plane)
{
	const PlaneId planeId(m_planes.getSize());
	m_planes.pushBack(plane);
	return planeId;
}

class hkcdPlanarEntityDebugger;

// src: Havok 2014.1.0 hkcdPlanarEntity.h
class hkcdPlanarEntity : public hkReferencedObject
{
	public:
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

	protected:
		hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// src: Havok 2014.1.0 hkcdPlanarSolid.h, hkcdPlanarSolid.inl
class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:
		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		typedef hkcdPlanarGeometryPrimitives::Plane Plane;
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

		void setPlanesCollection(const PlanesCollection* newPlanes, int* __restrict planeRemapTable, bool addMissingPlanes);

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

// src: Havok 2013.2 hkcdPlanarSolid.cpp:101 (setPlanesCollection)
//	Sets a new planes collection. If the plane remapping table is non-null, the plane Ids on all nodes will be re-set as well (i.e. to match the plane Ids in the new collection)
void hkcdPlanarSolid::setPlanesCollection(const PlanesCollection* newPlanes, int* __restrict planeRemapTable, bool addMissingPlanes)
{
	// Remap all plane Ids if necessary
	if ( planeRemapTable && m_planes && newPlanes && (m_planes != newPlanes) )
	{
		for (int ni = m_nodes->getCapacity() - 1; ni >= 0; ni--)
		{
			const NodeId nodeId		(ni);
			Node& node				= accessNode(nodeId);
			const PlaneId oldPlaneId = node.m_planeId;

			if ( node.isAllocated() && oldPlaneId.isValid() )
			{
				const int oldPlaneIdx		= oldPlaneId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
				int newPlaneIdx				= planeRemapTable[oldPlaneIdx] & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
				Plane oldPlane;				m_planes->getPlane(oldPlaneId, oldPlane);
				// We may want to add the plane now
				if ( addMissingPlanes && !PlaneId(newPlaneIdx).isValid() )
				{
					newPlaneIdx						= ((PlanesCollection*)newPlanes)->addPlane(oldPlane).value();
					planeRemapTable[oldPlaneIdx]	= newPlaneIdx;
				}
				Plane newPlane;				newPlanes->getPlane(PlaneId(newPlaneIdx), newPlane);
				const PlaneId newPlaneId	(newPlaneIdx | (hkcdPlanarGeometryPredicates::sameOrientation(oldPlane, newPlane) ? 0 : hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG));

				node.m_planeId = newPlaneId;
			}
		}
	}

	m_planes = newPlanes;
}
