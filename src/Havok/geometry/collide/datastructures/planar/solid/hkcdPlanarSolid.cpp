// Functions of Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include <algorithm>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "shared/hkArr.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"
#include "types/hkGeometry.h"

// @f4 0x141f2b4e0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:37
namespace ns_hkcdPlanarSolid_ctor_NodeStorage {




class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    char pad10[0x40 - 0x10];
};

class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkcdPlanarEntity(hkcdPlanarEntityDebugger* debugger) throw() : m_debugger(debugger) {}
    virtual ~hkcdPlanarEntity();

    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;      // 0x10
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    struct NodeIdDiscriminant;
    struct NodeStorage : public hkReferencedObject
    {
        char pad10[0x28 - 0x10];
    };

    hkcdPlanarSolid(NodeStorage* nodeStorage, hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> rootNodeId,
        const hkcdPlanarGeometryPlanesCollection* planesCollection, hkcdPlanarEntityDebugger* debugger) throw();
    virtual ~hkcdPlanarSolid();

    hkRefPtr<NodeStorage> m_nodes;                                          // 0x18
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;            // 0x20
    hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> m_rootNodeId;   // 0x28
};

// src: PC_PDB_2019 0x141f2b4e0
hkcdPlanarSolid::hkcdPlanarSolid(NodeStorage* nodeStorage, hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> rootNodeId,
    const hkcdPlanarGeometryPlanesCollection* planesCollection, hkcdPlanarEntityDebugger* debugger) throw()
    : hkcdPlanarEntity(debugger), m_nodes(nodeStorage), m_planes(planesCollection), m_rootNodeId(rootNodeId)
{
}
}   // namespace ns_hkcdPlanarSolid_ctor_NodeStorage

// @f4 0x141f2b750  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:57
namespace ns_hkcdPlanarSolid_ctor_hkFinishLoadedObjectFlag {
struct hkcdPlanarSolid;

class hkcdPlanarEntityDebugger;
struct hkcdPlanarSolid
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    hkcdPlanarEntityDebugger* m_debugger; // +0x10
};

extern unsigned char hkcdPlanarSolid_vftable[];

hkcdPlanarSolid* hkcdPlanarSolid_ctor(hkcdPlanarSolid* apArg1)
{
    apArg1->m_debugger = 0;
    apArg1->m0 = hkcdPlanarSolid_vftable;
    return apArg1;
}
}   // namespace ns_hkcdPlanarSolid_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f2b890  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:80
namespace ns_hkcdPlanarSolid_buildConvex {
class hkcdPlanarGeometryPlanesCollection;


class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
    struct NodeIdDiscriminant {};
    typedef hkHandle<hkUint32, 0xffffffffu, NodeIdDiscriminant> NodeId;

    enum NodeTypes
    {
        NODE_TYPE_INTERNAL = 0,
        NODE_TYPE_IN = 1,
        NODE_TYPE_OUT = 2,
        NODE_TYPE_FREE = 15
    };

    struct Node
    {
        Node() : m_parent(NodeId::invalid()), m_typeAndFlags(NODE_TYPE_FREE) {}

        NodeId m_parent;
        NodeId m_left;
        NodeId m_right;
        NodeId m_nextFreeNodeId;
        PlaneId m_planeId;
        hkUint32 m_data;
        hkUint32 m_typeAndFlags;
    };

    struct NodeStorage : hkReferencedObject
    {
        __forceinline NodeId allocate()
        {
            if (m_firstFreeNodeId.isValid()) {
                const NodeId freeNode = m_firstFreeNodeId;
                m_firstFreeNodeId = m_storage[m_firstFreeNodeId.value()].m_nextFreeNodeId;
                m_storage[freeNode.value()].m_nextFreeNodeId = NodeId::invalid();
                return freeNode;
            }
            m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
            return NodeId(m_storage.getSize() - 1);
        }

        hkArray<Node> m_storage;
        NodeId m_firstFreeNodeId;
    };

    void buildConvex(const PlaneId* __restrict planes, int numPlanes);

    Node& accessNode(NodeId nodeId)
    {
        return m_nodes->m_storage[nodeId.value()];
    }

    __forceinline NodeId createInsideNode(NodeId parent)
    {
        NodeId child = m_nodes->allocate();
        Node& node = accessNode(child);
        node.m_left = NodeId::invalid();
        node.m_right = NodeId::invalid();
        node.m_typeAndFlags = NODE_TYPE_IN;
        node.m_planeId = PlaneId::invalid();
        node.m_parent = parent;
        node.m_data = 0;
        return child;
    }

    __forceinline NodeId createOutsideNode(NodeId parent)
    {
        NodeId child = m_nodes->allocate();
        Node& node = accessNode(child);
        node.m_left = NodeId::invalid();
        node.m_right = NodeId::invalid();
        node.m_typeAndFlags = NODE_TYPE_OUT;
        node.m_planeId = PlaneId::invalid();
        node.m_parent = parent;
        node.m_data = 0;
        return child;
    }

protected:
    hkRefPtr<NodeStorage> m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    NodeId m_rootNodeId;
};

// src: shared symbol map, 0x141f2b890
void hkcdPlanarSolid::buildConvex(const PlaneId* __restrict planesIn, int numPlanes)
{
    if (!numPlanes) {
        return;
    }

    NodeId current = m_nodes->allocate();
    accessNode(current).m_parent = NodeId::invalid();
    m_rootNodeId = current;

    for (int i = 0; i < numPlanes; ++i) {
        Node& split = accessNode(current);
        split.m_typeAndFlags = NODE_TYPE_INTERNAL;
        split.m_data = 0;
        split.m_planeId = planesIn[i];

        NodeId inside = createInsideNode(current);
        NodeId outside = createOutsideNode(current);
        accessNode(current).m_left = inside;
        accessNode(current).m_right = outside;
        current = accessNode(current).m_left;
    }
}
}   // namespace ns_hkcdPlanarSolid_buildConvex

// @f4 0x141f2e2c0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:146
namespace ns_hkcdPlanarSolid_shiftPlaneIds {
typedef uint32_t hkUint32;




class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarSolid
{
public:
    enum
    {
        NODE_TYPE_FREE      = 15,
        INVALID_PLANE_ID    = 0x0FFFFFFF,
        FLIPPED_PLANE_BIT   = 0x10000000,
        NUM_BOUNDING_PLANES = 6
    };

    struct PlaneId
    {
        PlaneId() {}

        explicit PlaneId(hkUint32 value) : m_value(value) {}

        hkUint32 value() const { return m_value; }

        hkUint32 valueUnflipped() const { return m_value & ~FLIPPED_PLANE_BIT; }

        bool isValid() const { return m_value != INVALID_PLANE_ID; }

        hkUint32 m_value;
    };

    struct Node
    {
        hkUint32 m_parent;
        hkUint32 m_left;
        hkUint32 m_right;
        hkUint32 m_nextFreeNodeId;
        PlaneId  m_planeId;
        hkUint32 m_data;
        hkUint32 m_typeAndFlags;
    };

    class NodeStorage : public hkReferencedObject
    {
    public:
        hkArray<Node> m_storage;
    };

    void shiftPlaneIds(int offsetValue);

    unsigned char                                    m_base[24];
    hkRefPtr<NodeStorage>                            m_nodes;
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
    hkUint32                                         m_rootNodeId;
};

// Adds offsetValue to the plane id of every allocated node that uses a non-boundary plane.
// src: PC_PDB_2019 0x141f2e2c0
void hkcdPlanarSolid::shiftPlaneIds(int offsetValue)
{
    for (int k = m_nodes->m_storage.getSize() - 1; k >= 0; k--)
    {
        Node& node = m_nodes->m_storage[k];
        const PlaneId planeId = node.m_planeId;
        if (node.m_typeAndFlags != NODE_TYPE_FREE && planeId.isValid() && (int)planeId.valueUnflipped() >= NUM_BOUNDING_PLANES)
        {
            node.m_planeId = PlaneId(planeId.value() + offsetValue);
        }
    }
}
}   // namespace ns_hkcdPlanarSolid_shiftPlaneIds

// @f4 0x141f2e330  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:193
namespace ns_hkcdPlanarSolid_collapseIdenticalLabels {
// Havok 2014.1 hkcdPlanarEntity.h, hkcdPlanarSolid.h, hkcdPlanarSolid.inl, only what this function uses.
class hkcdPlanarGeometryPlanesCollection;


class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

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
			__forceinline void clear() { m_typeAndFlags = NODE_TYPE_FREE; }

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
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline Node& accessNode(NodeId nodeId)			{ return m_storage[nodeId.value()]; }
			__forceinline int getCapacity() const					{ return m_storage.getSize(); }
			__forceinline void release(NodeId nodeId)
			{
				accessNode(nodeId).m_nextFreeNodeId = m_firstFreeNodeId;
				accessNode(nodeId).clear();
				m_firstFreeNodeId = nodeId;
			}

			protected:

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline const Node& getNode(NodeId nodeId) const	{ return m_nodes->getNode(nodeId); }
		__forceinline Node& accessNode(NodeId nodeId)			{ return m_nodes->accessNode(nodeId); }

		__forceinline bool canCollapse(NodeId nodeId) const
		{
			if ( !nodeId.isValid() ) return false;
			const Node& node		= getNode(nodeId);
			const Node& nodeLeft	= getNode(node.m_left);
			const Node& nodeRight	= getNode(node.m_right);
			return	(nodeLeft.m_typeAndFlags == nodeRight.m_typeAndFlags) &&
					((nodeLeft.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_IN) || (nodeLeft.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_OUT));
		}

		hkBool32 collapseIdenticalLabels();

	protected:

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// Collapses internal nodes whose two children are the same leaf label, walking up to the root.
// src: PC_PDB_2019 0x141f2e330
hkBool32 hkcdPlanarSolid::collapseIdenticalLabels()
{
	int numIterations = -1;
	bool found;
	do
	{
		found = false;
		numIterations++;
		for (int ni = m_nodes->getCapacity() - 1; ni >= 0; ni--)
		{
			if ( getNode(NodeId(ni)).m_typeAndFlags == NODE_TYPE_INTERNAL )
			{
				for (NodeId nodeId(ni); canCollapse(nodeId); nodeId = getNode(nodeId).m_parent)
				{
					accessNode(nodeId).m_typeAndFlags = getNode(getNode(nodeId).m_left).m_typeAndFlags;
					m_nodes->release(accessNode(nodeId).m_left);
					m_nodes->release(accessNode(nodeId).m_right);
					accessNode(nodeId).m_left	= NodeId::invalid();
					accessNode(nodeId).m_right	= NodeId::invalid();
					found = true;
				}
			}
		}
	} while ( found );

	return numIterations;
}
}   // namespace ns_hkcdPlanarSolid_collapseIdenticalLabels

// @f4 0x141f2e750  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:720
namespace ns_hkcdPlanarSolid_collapseUnknownLabels {
class hkcdPlanarGeometryPlanesCollection;


class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		typedef hkcdPlanarGeometryPrimitives::PlaneId					PlaneId;
		typedef hkcdPlanarGeometryPlanesCollection						PlanesCollection;

		virtual void extractGeometry(hkGeometry& geomOut) const {}

	protected:

		hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

// Havok 2014.1 hkcdPlanarSolid.h, hkcdPlanarSolid.inl, only what this function uses.
class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct Node;
		struct NodeIdDiscriminant {}; typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		struct NodeStorage : public hkReferencedObject
		{
			public:

				__forceinline const Node& getNode(NodeId nodeId) const;
				__forceinline Node& accessNode(NodeId nodeId);
				__forceinline int getCapacity() const;
				__forceinline void release(NodeId nodeId);

			protected:

				hkArray<Node> m_storage;
				NodeId m_firstFreeNodeId;
		};

	public:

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
			__forceinline void clear();

			NodeId	m_parent;
			NodeId	m_left;
			NodeId	m_right;
			NodeId	m_nextFreeNodeId;
			PlaneId m_planeId;
			hkUint32 m_data;
			hkUint32 m_typeAndFlags;
		};

	public:

		hkBool32 collapseUnknownLabels();

		__forceinline const Node& getNode(NodeId nodeId) const;
		__forceinline Node& accessNode(NodeId nodeId);

	protected:

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const PlanesCollection> m_planes;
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

__forceinline int hkcdPlanarSolid::NodeStorage::getCapacity() const
{
	return m_storage.getSize();
}

__forceinline void hkcdPlanarSolid::NodeStorage::release(NodeId nodeId)
{
	accessNode(nodeId).m_nextFreeNodeId = m_firstFreeNodeId;
	accessNode(nodeId).clear();
	m_firstFreeNodeId = nodeId;
}

__forceinline const hkcdPlanarSolid::Node& hkcdPlanarSolid::getNode(NodeId nodeId) const	{	return m_nodes->getNode(nodeId);	}
__forceinline hkcdPlanarSolid::Node& hkcdPlanarSolid::accessNode(NodeId nodeId)			{	return m_nodes->accessNode(nodeId);	}

__forceinline bool hkcdPlanarSolid::Node::isAllocated() const
{
	return m_typeAndFlags != NODE_TYPE_FREE;
}

__forceinline void hkcdPlanarSolid::Node::clear()
{
	m_typeAndFlags = NODE_TYPE_FREE;
}

// Collapses internal nodes that still have an unknown child into their other child.
// src: PC_PDB_2019 0x141f2e750
hkBool32 hkcdPlanarSolid::collapseUnknownLabels()
{
	hkBool32 numCollapsed = 0;
	bool found = true;
	while ( found )
	{
		found = false;
		for (int ni = m_nodes->getCapacity() - 1; ni >= 0; ni--)
		{
			const NodeId nodeId(ni);
			Node& node = accessNode(nodeId);
			if ( node.m_typeAndFlags == NODE_TYPE_INTERNAL )
			{
				const Node& nodeLeft	= getNode(node.m_left);
				const Node& nodeRight	= getNode(node.m_right);
				if ( (nodeLeft.m_typeAndFlags == NODE_TYPE_UNKNOWN) || (nodeRight.m_typeAndFlags == NODE_TYPE_UNKNOWN) )
				{
					const NodeId childId	= (nodeLeft.m_typeAndFlags == NODE_TYPE_UNKNOWN) ? node.m_right : node.m_left;
					Node& child				= accessNode(childId);
					if ( node.m_parent.isValid() )
					{
						Node& parent = accessNode(node.m_parent);
						if ( parent.m_left == nodeId )
						{
							parent.m_left = childId;
						}
						else
						{
							parent.m_right = childId;
						}
					}
					else
					{
						m_rootNodeId = childId;
					}

					if ( child.isAllocated() )
					{
						child.m_parent = node.m_parent;
					}

					const NodeId unknownId = (nodeLeft.m_typeAndFlags == NODE_TYPE_UNKNOWN) ? node.m_left : node.m_right;
					m_nodes->release(unknownId);
					m_nodes->release(nodeId);
					numCollapsed++;
					found = true;
				}
			}
		}
	}

	return numCollapsed;
}
}   // namespace ns_hkcdPlanarSolid_collapseUnknownLabels

// @f4 0x141f2f160  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:168
namespace ns_hkcdPlanarSolid_collectUsedPlaneIds {

class hkBitField
{
public:
    void set(int i) { m_words[i >> 5] |= (1 << (i & 0x1f)); }
    hkArray<unsigned int> m_words;
    int m_numBits;
};

struct hkcdPlanarSolidNode
{
    char pad00[0x10];
    unsigned int m_planeId;      // +0x10
    char pad14[0x4];
    unsigned int m_typeAndFlags; // +0x18
};

class NodeStorage
{
public:
    char pad00[0x10];
    hkArray<hkcdPlanarSolidNode> m_nodes; // +0x10
};

class hkcdPlanarSolid
{
public:
    void collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const;
    char pad00[0x18];
    NodeStorage* m_nodes; // +0x18
};

void hkcdPlanarSolid::collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const
{
    for (int i = m_nodes->m_nodes.getSize() - 1; i >= 0; i--)
    {
        const hkcdPlanarSolidNode& node = m_nodes->m_nodes[i];
        const unsigned int planeId = node.m_planeId;
        if (node.m_typeAndFlags != 0xf && planeId != 0xfffffff)
            usedPlaneIdsOut.set(planeId & ~0x10000000);
    }
    for (int k = 5; k >= 0; k--)
        usedPlaneIdsOut.set(k);
}
}   // namespace ns_hkcdPlanarSolid_collectUsedPlaneIds

// @f4 0x141f2f5b0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:1386
namespace ns_hkcdPlanarSolid_computeMaxDepth {
// Havok 2014.1 hkcdPlanarEntity, hkcdPlanarSolid, only what this function uses.
class hkcdPlanarGeometryPlanesCollection;


class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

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
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline int getCapacity() const					{ return m_storage.getSize(); }

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline const Node& getNode(NodeId nodeId) const { return m_nodes->getNode(nodeId); }

		int computeMaxDepth() const;

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141f2f5b0
int hkcdPlanarSolid::computeMaxDepth() const
{
	int maxDepth = 0;
	for (int ni = m_nodes->getCapacity() - 1; ni >= 0; ni--)
	{
		const NodeId nodeId(ni);
		const Node& node = getNode(nodeId);
		NodeId parentId = nodeId;
		if ( (node.m_typeAndFlags == NODE_TYPE_INTERNAL) &&
			 node.m_left.isValid() && (getNode(node.m_left).m_typeAndFlags != NODE_TYPE_INTERNAL) &&
			 node.m_right.isValid() && (getNode(node.m_right).m_typeAndFlags != NODE_TYPE_INTERNAL) )
		{
			int depth = 0;
			for ( ; parentId.isValid(); parentId = getNode(parentId).m_parent)
			{
				depth++;
			}
			maxDepth = hkMath::max2(depth, maxDepth);
		}
	}
	return maxDepth;
}
}   // namespace ns_hkcdPlanarSolid_computeMaxDepth

// @f4 0x141f2f640  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:71
namespace ns_hkcdPlanarSolid_clear {
struct hkcdPlanarSolid;
struct NodeStorage;

struct hkcdPlanarSolid
{
    uint8_t pad0[0x18];
    NodeStorage* m_nodes_m_pntr; // +0x18
    uint8_t pad20[0x8];
    unsigned int m_rootNodeId; // +0x28
    void* clear();
};

struct NodeStorage
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    unsigned int m20; // +0x20
};


void* hkcdPlanarSolid::clear()
{
    NodeStorage* value = m_nodes_m_pntr;
    m_nodes_m_pntr->m18 = 0;
    value->m20 = 0xffffffff;
    m_rootNodeId = 0xffffffff;
    return value;
}
}   // namespace ns_hkcdPlanarSolid_clear

// @f4 0x141f2f660  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:1439
namespace ns_hkcdPlanarSolid_computeNumNodesWithLabel {
struct hkcdPlanarSolidNode { char unk00[0x18]; unsigned int m_label; };
struct NodeStorage { char unk00[0x10]; hkcdPlanarSolidNode* m_data; int m_size; };
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarSolid
{
public:
    virtual void v0();
    char unk08[0x10];
    NodeStorage* m_nodes;
    hkcdPlanarGeometryPlanesCollection* m_planes;
    unsigned int m_rootNodeId;
    int computeNumNodesWithLabel(unsigned int label) const;
};
// src: PC_PDB_2019 0x141f2f660
int hkcdPlanarSolid::computeNumNodesWithLabel(unsigned int label) const
{
    int n = 0;
    for (int i = m_nodes->m_size - 1; i >= 0; --i)
    {
        unsigned int l = m_nodes->m_data[i].m_label;
        if (l != 15 && l == label)
            ++n;
    }
    return n;
}
}   // namespace ns_hkcdPlanarSolid_computeNumNodesWithLabel

// @f4 0x141f2f6b0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:1420
namespace ns_hkcdPlanarSolid_computeNumLeafNodes {
struct Node
{
    char pad00[0x18];
    uint32_t m_typeAndFlags;     // 0x18
};

struct NodeStorage
{
    char pad00[0x10];
    Node* m_data;     // 0x10
    int m_size;                      // 0x18
};


class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    int computeNumLeafNodes() const;

    NodeStorage* m_nodes;     // 0x18
};

// src: PC_PDB_2019 0x141f2f6b0
int hkcdPlanarSolid::computeNumLeafNodes() const
{
    int numLeaves = 0;
    for (int i = m_nodes->m_size - 1; i >= 0; i--)
    {
        const Node& node = m_nodes->m_data[i];
        if (node.m_typeAndFlags != 0xf && node.m_typeAndFlags != 0)
            numLeaves++;
    }
    return numLeaves;
}
}   // namespace ns_hkcdPlanarSolid_computeNumLeafNodes

// @f4 0x141f2f8a0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:353
namespace ns_hkcdPlanarSolid_pickSplittingPlane {
// src: PC_PDB_2019 0x141f2f8a0

struct hkPseudoRandomGenerator
{
	unsigned int m_seed;
	unsigned int m_current;

	unsigned int getRand32()
	{
		m_current = m_current * 1664525 + 1013904223;
		return m_current;
	}
};

struct hkcdPlanarGeometryPolygonCollection
{
	struct PolygonIdDiscriminant {};
	typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

struct hkcdPlanarGeometry
{
	hkcdPlanarGeometryPredicates::Orientation approxClassify(PolygonId polygonId, PlaneId planeId) const;
};

struct hkcdPlanarSolid
{
	int pickSplittingPlane(const hkcdPlanarGeometry& geom, hkPseudoRandomGenerator& rng, const PlaneId* planeIds, int numPlanes, const PolygonId* polygonIds, int numPolygons);
};

int hkcdPlanarSolid::pickSplittingPlane(const hkcdPlanarGeometry& geom, hkPseudoRandomGenerator& rng, const PlaneId* planeIds, int numPlanes, const PolygonId* polygonIds, int numPolygons)
{
	int bestPlane = -1;
	int bestScore = -0x7FFFFFFF;

	for (int trial = 0; trial < 5; ++trial)
	{
		unsigned int candidate = rng.getRand32() % (unsigned int)numPlanes;
		PlaneId planeId = planeIds[(int)candidate];
		int numFront = 0;
		int numSplit = 0;
		int numBehind = 0;

		for (int i = 0; i < numPolygons; ++i)
		{
			if (i == (int)candidate)
				continue;

			switch (geom.approxClassify(polygonIds[i], planeId))
			{
			case hkcdPlanarGeometryPredicates::IN_FRONT_OF:
				++numFront;
				break;
			case hkcdPlanarGeometryPredicates::BEHIND:
				++numBehind;
				break;
			case hkcdPlanarGeometryPredicates::INTERSECT:
				++numSplit;
				break;
			default:
				break;
			}
		}

		int score = numFront - 8 * numSplit;
		if (score > bestScore)
		{
			bestScore = score;
			bestPlane = (int)candidate;
		}
	}
	return bestPlane;
}
}   // namespace ns_hkcdPlanarSolid_pickSplittingPlane

// @f4 0x141f318a0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkcdPlanarGeometryPrimitives {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct CellLike
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141f318a0
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

template void hkArrayUtil::destruct<CellLike>(CellLike* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkcdPlanarGeometryPrimitives

// @f4 0x141f31970  Havok/common/base/algorithm/sort/hkSort.h:366
namespace ns_hkAlgorithm_intersectionOfSortedLists_hkcdPlanarSolid {
template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool operator<(const hkHandle& other) const { return m_value < other.m_value; }
    bool operator==(const hkHandle& other) const { return m_value == other.m_value; }
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkHandle<unsigned int, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

namespace hkAlgorithm
{
    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    template<typename T>
    class eq
    {
    public:
        bool operator()(const T& a, const T& b) { return a == b; }
    };

    // Writes the elements present in both sorted lists to elementsAB; returns their number.
    // (The overload with hkAlgorithm::less / eq comparators, inlined.)
    // src: PC_PDB_2019 0x141f31970
    template<typename T>
    int intersectionOfSortedLists(const T* __restrict elementsA, int numElementsA, const T* __restrict elementsB, int numElementsB,
                                  T* __restrict elementsAB)
    {
        less<T> cmpLess;
        eq<T> cmpEq;
        int numAB = 0;
        int a = 0;
        int b = 0;
        while (a < numElementsA && b < numElementsB)
        {
            const T& eA = elementsA[a];
            const T& eB = elementsB[b];
            if (cmpLess(eA, eB))
            {
                a++;
            }
            else if (cmpEq(eA, eB))
            {
                elementsAB[numAB++] = eA;
                a++;
                b++;
            }
            else
            {
                b++;
            }
        }
        return numAB;
    }

    template int intersectionOfSortedLists<PlaneId>(const PlaneId* __restrict elementsA, int numElementsA, const PlaneId* __restrict elementsB,
                                                    int numElementsB, PlaneId* __restrict elementsAB);
}
}   // namespace ns_hkAlgorithm_intersectionOfSortedLists_hkcdPlanarSolid

// @f4 0x141f319f0  Havok/common/base/algorithm/sort/hkSort.h:281
namespace ns_hkAlgorithm_intersectionOfSortedLists_less {
template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool operator<(const hkHandle& other) const { return m_value < other.m_value; }
    bool operator==(const hkHandle& other) const { return m_value == other.m_value; }
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkHandle<unsigned int, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

namespace hkAlgorithm
{
    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    template<typename T>
    class eq
    {
    public:
        bool operator()(const T& a, const T& b) { return a == b; }
    };

    // Writes the elements present in both sorted lists to elementsAB; returns their number.
    // src: PC_PDB_2019 0x141f319f0
    template<typename T, typename L, typename E>
    int intersectionOfSortedLists(const T* __restrict elementsA, int numElementsA, const T* __restrict elementsB, int numElementsB,
                                  T* __restrict elementsAB, L cmpLess, E cmpEq)
    {
        int numAB = 0;
        int a = 0;
        int b = 0;
        while (a < numElementsA && b < numElementsB)
        {
            const T& eA = elementsA[a];
            const T& eB = elementsB[b];
            if (cmpLess(eA, eB))
            {
                a++;
            }
            else if (cmpEq(eA, eB))
            {
                elementsAB[numAB++] = eA;
                a++;
                b++;
            }
            else
            {
                b++;
            }
        }
        return numAB;
    }

    template int intersectionOfSortedLists<PlaneId, less<PlaneId>, eq<PlaneId> >(const PlaneId* __restrict elementsA, int numElementsA,
        const PlaneId* __restrict elementsB, int numElementsB, PlaneId* __restrict elementsAB, less<PlaneId> cmpLess, eq<PlaneId> cmpEq);
}
}   // namespace ns_hkAlgorithm_intersectionOfSortedLists_less

// @f4 0x141f31af0  Havok/common/base/algorithm/sort/hkSort.inl:143
namespace ns_hkAlgorithm_quickSort_hkcdPlanarGeometryPolygonCollection {
// src: PC_PDB_2019 0x141f31af0
// hkAlgorithm::quickSort<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkAlgorithm::less<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

class hkcdPlanarGeometryPolygonCollection
{
public:
	struct PolygonIdDiscriminant
	{
	};
};


template void hkAlgorithm::quickSort<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkAlgorithm::less<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>* pArr, int iSize, hkAlgorithm::less<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>> cmpLess);
}   // namespace ns_hkAlgorithm_quickSort_hkcdPlanarGeometryPolygonCollection

// @f4 0x141f31b30  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkcdPlanarGeometryPolygonCollection {

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141f31b30
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    template void quickSortRecursive<PolygonId, less<PolygonId> >(PolygonId* pArr, int d, int h, less<PolygonId> cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkcdPlanarGeometryPolygonCollection

// @f4 0x141f31c00  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkcdBspImpl {
// src: PC_PDB_2019 0x141f31c00




struct hkcdPlanarGeometryPolygonCollection { struct PolygonIdDiscriminant {}; };
namespace hkcdBspImpl { struct MatPoly { uint32_t m_matId; hkHandle<uint32_t, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_polyId; }; }
typedef unsigned int (*CmpFn)(const hkcdBspImpl::MatPoly&, const hkcdBspImpl::MatPoly&);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkcdBspImpl::MatPoly, CmpFn>(hkcdBspImpl::MatPoly* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkcdBspImpl::MatPoly str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkcdBspImpl::MatPoly zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkcdBspImpl

// @f4 0x141f32140  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.h:48
namespace ns_hkcdPlanarSolid_NodeStorage_ctor {
struct NodeStorage;
struct Object2;
struct Object3;

struct NodeStorage
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    int m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
};

extern unsigned char hkcdPlanarSolid_NodeStorage_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayBase_hkcdPlanarSolid_Node_append(Object2*, void*, void*, int);

NodeStorage* hkcdPlanarSolid_NodeStorage_ctor(NodeStorage* apArg1, Object3* other)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkcdPlanarSolid_NodeStorage_vftable;
    Object2* sub = (Object2*)&apArg1->m10;
    sub->mc = 0x80000000;
    sub->m0 = 0;
    sub->m8 = 0;
    apArg1->m20 = other->m20;
    hkArrayBase_hkcdPlanarSolid_Node_append(sub, hkContainerHeapAllocator_s_alloc, other->m10, other->m18);
    return apArg1;
}
}   // namespace ns_hkcdPlanarSolid_NodeStorage_ctor

// @f4 0x141f32200  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_NodeIdDiscriminant {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor_hkcdPlanarSolid(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_NodeIdDiscriminant

// @f4 0x141f32260  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f32260)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[5];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_dtor

// @f4 0x141f322c0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkcdBspImpl_MatPoly_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f322c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkcdBspImpl_MatPoly_hkContainerHeapAllocator_dtor

// @f4 0x141f32320  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkcdPlanarSolid {
// src: PC_PDB_2019 0x141572400 (twin 0x141f32320)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;


    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hkcdPlanarSolid

// @f4 0x141f32420  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkcdPlanarGeometryPlanesCollection_dtor_hkcdPlanarSolid {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkcdPlanarGeometryPlanesCollection_dtor_hkcdPlanarSolid

// @f4 0x141f32480  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkcdPlanarSolid_NodeStorage_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkcdPlanarSolid_NodeStorage_dtor

// @f4 0x141f324e0
namespace ns_hkcdBspImpl_Stack_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f324e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkcdBspImpl_Stack_dtor

// @f4 0x141f32540  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.h:35
namespace ns_hkcdPlanarSolid_NodeStorage_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkcdPlanarSolid_NodeStorage_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkcdPlanarSolid_NodeStorage_operator_new

// @f4 0x141f32570  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_operator_delete_hkcdPlanarGeometryPrimitives {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkArrayBase_operator_delete_hkcdPlanarGeometryPrimitives(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_operator_delete_hkcdPlanarGeometryPrimitives

// @f4 0x141f325b0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.h:25
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdPlanarSolid_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f32620  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkcdPlanarGeometryPlanesCollection_operator_assign_hkcdPlanarSolid {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f32620
template <>
void hkRefPtr<Obj>::operator=(Obj* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdPlanarGeometryPlanesCollection_operator_assign_hkcdPlanarSolid

// @f4 0x141f327d0
namespace ns_hkArray_scalar_deleting_dtor_hkcdPlanarGeometryPrimitives {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};


hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkArray_scalar_deleting_dtor_hkcdPlanarGeometryPrimitives

// @f4 0x141f32850
namespace ns_hkcdPlanarSolid_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdPlanarSolid_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkcdPlanarSolid_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkcdPlanarSolid_scalar_deleting_dtor

// @f4 0x141f328b0  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_append_hkcdPlanarGeometryPrimitives {


namespace hkcdPlanarGeometryPrimitives { struct PlaneIdDiscriminant {}; }


template <class T> struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _append(hkMemoryAllocator& alloc, const T* a, int numtoinsert);
    void reserve(hkMemoryAllocator& alloc, int n)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int grown = cap * 2;
            hkResult r = hkArrayUtil::_reserve(alloc, this, n < grown ? grown : n, 4);
        }
    }
};

typedef hkHandle<unsigned int, 268435455u, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

// src: PC_PDB_2019 0x141f328b0
template <>
void hkArrayBase<PlaneId>::_append(hkMemoryAllocator& alloc, const PlaneId* a, int numtoinsert)
{
    int oldSize = m_size;
    int newSize = oldSize + numtoinsert;
    if (newSize > (m_capacityAndFlags & 0x3fffffff))
        reserve(alloc, newSize);
    PlaneId* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; i++)
        dst[i] = a[i];
    m_size = newSize;
}
}   // namespace ns_hkArrayBase_append_hkcdPlanarGeometryPrimitives

// @f4 0x141f32950  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_hkcdPlanarSolid_Node_append {
// src: PDB 1.10.155




struct hkcdPlanarSolid { struct Node { uint32_t m[7]; }; };

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void append(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hkcdPlanarSolid::Node>::append(hkMemoryAllocator& alloc, const hkcdPlanarSolid::Node* a, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hkcdPlanarSolid::Node* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        ::new (dst + i) hkcdPlanarSolid::Node(a[i]);
    }
    m_size = newSize;
}
}   // namespace ns_hkArrayBase_hkcdPlanarSolid_Node_append

// @f4 0x141f32a20  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_NodeIdDiscriminant {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f32a20)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_NodeIdDiscriminant

// @f4 0x141f32a80  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkcdBspImpl_Job_clearAndDeallocate {
// src: PC_PDB_2019 0x141f32a80

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 20u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkcdBspImpl_Job_clearAndDeallocate

// @f4 0x141f32ad0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkcdBspImpl_MatPoly_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkcdBspImpl_MatPoly_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkcdBspImpl_MatPoly_clearAndDeallocate

// @f4 0x141f32b30  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkArray_268435455_hkcdPlanarGeometryPrimitives_PlaneIdDiscriminant {
// src: PC_PDB_2019 0x141571400 (twin 0x141f32b30)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct Elem {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~Elem() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArrayBase {
    Elem* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_clearAndDeallocate_hkcdPlanarGeometryPrimitives(hkMemoryAllocator& alloc) {
        Elem* p = m_data;
        for (int i = m_size - 1; i >= 0; --i) {
            p[i].~Elem();
        }
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(Elem)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc) {
    a->hkArrayBase_clearAndDeallocate_hkcdPlanarGeometryPrimitives(alloc);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkArray_268435455_hkcdPlanarGeometryPrimitives_PlaneIdDiscriminant

// @f4 0x141f32c00  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkcdBspImpl_Job_expandBy {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141f32c00
    T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdBspImpl {
struct Job
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
};
}

template hkcdBspImpl::Job* hkArrayBase<hkcdBspImpl::Job>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkcdBspImpl_Job_expandBy

// @f4 0x141f32c70  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkcdBspImpl_Job_expandOne {
struct QwordArray;

struct Job
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

struct EntryArray
{
    Job* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

Job* hkArrayBase_hkcdBspImpl_Job_expandOne(EntryArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (QwordArray*)array, 0x14);

    Job* entry = &array->data[array->size];
    ++array->size;
    return entry;
}
}   // namespace ns_hkArrayBase_hkcdBspImpl_Job_expandOne

// @f4 0x141f32cc0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkcdPlanarSolid_Node_expandOne {
struct QwordArray;

struct Node
{
    int32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct EntryArray
{
    Node* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

Node* hkArrayBase_hkcdPlanarSolid_Node_expandOne(EntryArray* array, void* alloc)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, (QwordArray*)array, 0x1c);

    Node* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk00 = -1;
        entry->unk18 = 0xf;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkcdPlanarSolid_Node_expandOne

// @f4 0x141f32d20  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_hkcdPlanarGeometryPrimitives {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x14197bd50 (the real name: struct hkgpIndexedMesh::SetInfos & hkArrayBase<struct hkgpIndexedMesh::SetInfos>::_expandOne(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)


namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_expandOne (src: PC_PDB_2019 0x14197bd50); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}



// src: PDB 1.10.155 (the member of hkgpIndexedMesh::SetInfos)
class hkgpIndexedMesh
{
public:
    struct SetInfos
    {
        hkArray<int, hkContainerHeapAllocator> m_links;
    };
};

template hkgpIndexedMesh::SetInfos& hkArrayBase<hkgpIndexedMesh::SetInfos>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_expandOne_hkcdPlanarGeometryPrimitives

// @f4 0x141f32d80  Havok/common/base/container/array/hkarray.inl:192
namespace ns_hkArrayBase_hkcdPlanarSolid_Node_optimizeCapacity {


typedef unsigned int hkBool32;
typedef unsigned int hkUint32;

inline hkUint32 hkNextPowerOf2(hkUint32 in)
{
    in -= 1;
    in |= in >> 16;
    in |= in >> 8;
    in |= in >> 4;
    in |= in >> 2;
    in |= in >> 1;
    return in + 1;
}



template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Shrinks the buffer to the size plus numFreeElemsLeft (rounded up to a power of two unless shrinkExact).
    // src: PC_PDB_2019 0x141f32d80
    void _optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact)
    {
        int totalSize;
        if (shrinkExact)
        {
            totalSize = numFreeElemsLeft + m_size;
        }
        else
        {
            totalSize = hkNextPowerOf2(numFreeElemsLeft + m_size);
        }
        if (totalSize < getCapacity())
        {
            hkArrayUtil::_reduce(alloc, this, sizeof(T), 0, totalSize);
        }
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdPlanarSolid {
struct Node
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};
}

template void hkArrayBase<hkcdPlanarSolid::Node>::_optimizeCapacity(hkMemoryAllocator& alloc, int numFreeElemsLeft, hkBool32 shrinkExact);
}   // namespace ns_hkArrayBase_hkcdPlanarSolid_Node_optimizeCapacity

// @f4 0x141f32df0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_268435455_hkcdPlanarGeometryPrimitives {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = bufAlloc(numBytes);
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}


struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}


class hkcdPlanarGeometryPrimitives
{
public:
    struct PlaneIdDiscriminant
    {
    };
};

// src: PC_PDB_2019 0x141f32df0
template <>
void hkArrayBase<hkHandle<unsigned int, 0xFFFFFFFu, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::_pushBack(hkMemoryAllocator& alloc, hkHandle<unsigned int, 0xFFFFFFFu, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkHandle<unsigned int, 0xFFFFFFFu, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>)));
    hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 0xFFFFFFFu, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_pushBack_268435455_hkcdPlanarGeometryPrimitives

// @f4 0x141f32e40  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkcdPlanarSolid_Node_pushBack {
struct Object;
struct Node;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Node
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

struct Object3
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_hkcdPlanarSolid_Node_pushBack(Object* apArg1, void* alloc, Node* t)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, apArg1, 0x1c);
    }
    if (((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x1c)) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x1c));
        sub->m0 = t->m0;
        sub->m4 = t->m4;
        sub->m8 = t->m8;
        sub->mc = t->mc;
        sub->m10 = t->m10;
        sub->m14 = t->m14;
        sub->m18 = t->m18;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_hkcdPlanarSolid_Node_pushBack

// @f4 0x141f32ec0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_hkArray {
// src: PC_PDB_2019 0x141f32ec0
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int);
    virtual void blockFree(void*,int);
    virtual void* bufAlloc(int&);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
class hkArrayUtil { public: static void _reserveMore(hkMemoryAllocator&,void*,int); };
class hkcdPlanarGeometryPrimitives { public: struct PlaneIdDiscriminant {}; };
template<class T> class hkArrayBase {
public:
    T* data;
    int size,capacity;
    void _pushBack(hkMemoryAllocator& alloc,const T& value);
};
template<class T,class Allocator> class hkArray : public hkArrayBase<T> {
public:
    static T* allocate(int& count) {
        if (!count) return 0;
        int bytes=count * sizeof(T);
        T* data=static_cast<T*>(Allocator::get().bufAlloc(bytes));
        count=bytes/int(sizeof(T));
        return data;
    }
    static void copy(T* dest,const T* source,int count) {
        for(int i=0;i<count;++i) dest[i]=source[i];
    }
    hkArray() { data=0; size=0; capacity=0x80000000; }
};
typedef hkHandle<unsigned,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneHandle;
typedef hkArray<PlaneHandle,hkContainerHeapAllocator> PlaneArray;
template<> void hkArrayBase<PlaneArray>::_pushBack(hkMemoryAllocator& alloc,const PlaneArray& t) {
    if (size == (capacity & 0x3fffffff)) hkArrayUtil::_reserveMore(alloc,this,sizeof(PlaneArray));
    PlaneArray* element = data + size;
    if (element) {
        new (element) PlaneArray;
        int allocated = t.size;
        const int count = allocated;
        PlaneHandle* buffer = PlaneArray::allocate(allocated);
        element->size = count;
        element->data = buffer;
        element->capacity = allocated ? allocated : 0x80000000;
        PlaneArray::copy(buffer,t.data,count);
    }
    ++size;
}
}   // namespace ns_hkArrayBase_pushBack_hkArray

// @f4 0x141f32fa0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hkcdPlanarSolid {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_reserve_hkcdPlanarSolid(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hkcdPlanarSolid

// @f4 0x141f32ff0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkcdBspImpl_Job_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*, void*, HashTable*, int, int);

LocalHashSlot* hkArrayBase_hkcdBspImpl_Job_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot*>(slot), alloc, reinterpret_cast<HashTable*>(table), n, 0x14);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdBspImpl_Job_reserve

// @f4 0x141f33040  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkcdBspImpl_MatPoly_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkcdBspImpl_MatPoly_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdBspImpl_MatPoly_reserve

// @f4 0x141f33090  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkcdPlanarSolid_Node_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkcdPlanarSolid_Node_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x1C);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdPlanarSolid_Node_reserve

// @f4 0x141f330e0  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_reserveExactly {
// src: placeholder name hkArrayBase_reserveExactly (the real member is an hkArray method; shape and callee from local disassembly)
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_reserveExactly(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub::hkArrayBase_reserveExactly(hkMemoryAllocator &alloc, int n)
{
    if ((capacityAndFlags & 0x3fffffff) < n)
        return hkArrayUtil::_reserve(alloc, this, n, 8);
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_reserveExactly

// @f4 0x141f33130  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_setSize_hkcdPlanarSolid {



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x141f33130
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkcdPlanarSolid
{
public:
    struct NodeIdDiscriminant;
};

typedef hkHandle<unsigned int, 0xFFFFFFFF, hkcdPlanarSolid::NodeIdDiscriminant> NodeId;

template void hkArrayBase<NodeId>::_setSize(hkMemoryAllocator& alloc, int n, NodeId const& fill);
}   // namespace ns_hkArrayBase_setSize_hkcdPlanarSolid

// @f4 0x141f331c0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkcdBspImpl_MatPoly_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f331c0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkcdBspImpl_MatPoly_setSize

// @f4 0x141f33240  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.inl:297
namespace ns_hkcdPlanarSolid_ArrayMgr_allocArraySlot {

struct hkcdPlanarSolid
{
    struct ArrayIdDiscriminant {};
    struct ArraySlot
    {
        void* m_value;
    };
    struct ArrayMgr;
};

template <class T>
struct hkDefaultFreeListArrayOperations {};

template <class T, class Handle, int N, class Ops>
struct hkFreeListArray
{
    void grow(int n);

    int allocate()
    {
        if (m_firstFree < 0)
            grow(N);
        int id = m_firstFree;
        T* slot = &m_elements[id];
        m_firstFree = (int)(intptr_t)slot->m_value;
        *slot = T();
        return id;
    }
    T* m_elements;          // 0x00
    int m_numElements;      // 0x08
    int m_lastFree;         // 0x0c
    int m_firstFree;        // 0x10 (relative offsets inside the array)
};

typedef hkHandle<unsigned int, 0xFFFFFFFFu, hkcdPlanarSolid::ArrayIdDiscriminant> ArrayId;

struct hkcdPlanarSolid::ArrayMgr
{
    ArrayId allocArraySlot();

    char pad[0xd90];
    hkFreeListArray<hkcdPlanarSolid::ArraySlot, ArrayId, 128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> > m_arrays;
};

// src: PC_PDB_2019 0x141f33240
ArrayId hkcdPlanarSolid::ArrayMgr::allocArraySlot()
{
    ArrayId result;
    result.m_value = m_arrays.allocate();
    return result;
}
}   // namespace ns_hkcdPlanarSolid_ArrayMgr_allocArraySlot

// @f4 0x141f33290  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.inl:343
namespace ns_hkcdPlanarSolid_ArrayMgr_allocArrayStorage_hkArray {
// Allocates storage for one polygon array of a planar solid and copies the polygon ids into it,
// keeping the flag bits of each storage word and marking the last entry as the end of the array.

typedef unsigned int hkUint32;


template <typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};



class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        // src: PC_PDB_2019 0x141f18920
        hkUint32 blockAlloc(hkUint32& blockSize);

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
        hkUint32 m_primaryBitmap;                               // src: reasoned name
        hkUint32 m_secondaryBitmaps[NBITS - 2];                 // src: reasoned name
        hkUint32 m_freeBlocks[NBITS - 2][32];                   // src: reasoned name
    };
}

namespace hkcdPlanarSolid
{
    struct ArrayIdDiscriminant;
    typedef hkHandle<hkUint32, 0xFFFFFFFF, ArrayIdDiscriminant> ArrayId;

    // src: reasoned name
    struct ArraySlot
    {
        hkUint32 m_offset;  // src: reasoned name
        int m_size;         // src: reasoned name
    };

    // src: RTTI (hkcdPlanarSolid::ArrayMgr)
    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
        void allocArrayStorage(ArrayId arrayId, const hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId, hkContainerHeapAllocator>& polygonIds);

        hkArray<ArraySlot, hkContainerHeapAllocator> m_arrays;  // src: reasoned name
        int m_firstFreeArray;                                  // src: reasoned name
    };

    // src: PC_PDB_2019 0x141f33290
    void ArrayMgr::allocArrayStorage(ArrayId arraySlot, const hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId, hkContainerHeapAllocator>& srcPolyIds)
    {
        const int numPolygons = srcPolyIds.m_size;
        const hkcdPlanarGeometryPolygonCollection::PolygonId* srcIds = srcPolyIds.m_data;
        ArraySlot& slot = m_arrays.m_data[(int)arraySlot.m_value];

        hkUint32 blockSize = (hkUint32)numPolygons < 4 ? 4 : (hkUint32)numPolygons;
        slot.m_offset = blockAlloc(blockSize);
        slot.m_size = numPolygons;

        hkUint32* dstIds = &m_storage.m_data[(int)slot.m_offset];
        for (int k = numPolygons - 1; k >= 0; k--)
        {
            dstIds[k] = (dstIds[k] & 0xE0000000) | (srcIds[k].m_value & 0x1FFFFFFF);
        }
        dstIds[numPolygons - 1] |= 0x20000000;
    }
}
}   // namespace ns_hkcdPlanarSolid_ArrayMgr_allocArrayStorage_hkArray

// @f4 0x141f33340  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.inl:326
namespace ns_hkcdPlanarSolid_ArrayMgr_allocArrayStorage_int {
// Allocates storage for one polygon array of a planar solid and copies the given polygon ids into it,
// keeping the flag bits of each storage word and marking the last entry as the end of the array.

typedef unsigned int hkUint32;


template <typename T, typename Allocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};



class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        // src: PC_PDB_2019 0x141f18920
        hkUint32 blockAlloc(hkUint32& blockSize);

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
        hkUint32 m_primaryBitmap;                               // src: reasoned name
        hkUint32 m_secondaryBitmaps[NBITS - 2];                 // src: reasoned name
        hkUint32 m_freeBlocks[NBITS - 2][32];                   // src: reasoned name
    };
}

namespace hkcdPlanarSolid
{
    struct ArrayIdDiscriminant;
    typedef hkHandle<hkUint32, 0xFFFFFFFF, ArrayIdDiscriminant> ArrayId;

    // src: reasoned name
    struct ArraySlot
    {
        hkUint32 m_offset;  // src: reasoned name
        int m_size;         // src: reasoned name
    };

    // src: RTTI (hkcdPlanarSolid::ArrayMgr)
    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
        void allocArrayStorage(ArrayId arrayId, const hkcdPlanarGeometryPolygonCollection::PolygonId* __restrict polygonIds, int numPolygons);

        hkArray<ArraySlot, hkContainerHeapAllocator> m_arrays;  // src: reasoned name
        int m_firstFreeArray;                                  // src: reasoned name
    };

    // src: PC_PDB_2019 0x141f33340
    void ArrayMgr::allocArrayStorage(ArrayId arraySlot, const hkcdPlanarGeometryPolygonCollection::PolygonId* __restrict srcPolyIds, int numPolygons)
    {
        ArraySlot& slot = m_arrays.m_data[(int)arraySlot.m_value];

        hkUint32 allocSize = (hkUint32)numPolygons < 4 ? 4 : (hkUint32)numPolygons;
        slot.m_offset = blockAlloc(allocSize);
        slot.m_size = numPolygons;

        hkUint32* dstIds = &m_storage.m_data[(int)slot.m_offset];
        for (int k = numPolygons - 1; k >= 0; k--)
        {
            dstIds[k] = (dstIds[k] & 0xE0000000) | (srcPolyIds[k].m_value & 0x1FFFFFFF);
        }
        dstIds[numPolygons - 1] |= 0x20000000;
    }
}
}   // namespace ns_hkcdPlanarSolid_ArrayMgr_allocArrayStorage_int

// @f4 0x141f333f0  Havok/common/base/container/freelistarray/hkfreelistarray.inl:106
namespace ns_hkFreeListArray_allocate_hkcdPlanarSolid {
class hkcdPlanarSolid {
public:
    struct ArrayIdDiscriminant;
    struct ArraySlot {
        union {
            int m_nextFree;
            unsigned m_planeId;
        };
        unsigned m_nodeId;
    };
};

template <class T>
struct hkDefaultFreeListArrayOperations;

template <class T, class Handle, int GrowSize, class Operations>
class hkFreeListArray {
public:
    Handle allocate();
    void grow(int count);

private:
    hkArray<T, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

typedef hkHandle<unsigned, 0xffffffffu, hkcdPlanarSolid::ArrayIdDiscriminant> ArrayId;
typedef hkFreeListArray<hkcdPlanarSolid::ArraySlot, ArrayId, 128,
    hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> > PlanarFreeList;

// src: PC_PDB_2019 0x141f333f0
template <>
ArrayId PlanarFreeList::allocate()
{
    if (m_firstFree < 0)
        grow(128);
    const int next = m_elements[m_firstFree].m_nextFree;
    const int index = m_firstFree;
    m_firstFree = next;
    return ArrayId(index);
}
}   // namespace ns_hkFreeListArray_allocate_hkcdPlanarSolid

// @f4 0x141f33430  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.inl:29
namespace ns_hkcdPlanarSolid_NodeStorage_allocate {
class hkcdPlanarSolid {
public:
    struct NodeIdDiscriminant;
    typedef hkHandle<unsigned int, 4294967295u, NodeIdDiscriminant> NodeId;

    struct Node {
        Node() : m_planeId(0xffffffffu), m_typeAndFlags(15) {}

        unsigned int m_planeId;
        unsigned int m_left;
        unsigned int m_right;
        NodeId m_nextFreeNodeId;
        unsigned int m_parent;
        unsigned int m_material;
        unsigned int m_typeAndFlags;
    };

    struct NodeStorage : public hkReferencedObject {
        NodeId allocate();

        hkArray<Node> m_storage;
        NodeId m_firstFreeNodeId;
    };
};

// src: PC_PDB_2019 0x141f33430
hkcdPlanarSolid::NodeId hkcdPlanarSolid::NodeStorage::allocate() {
    if (m_firstFreeNodeId.isValid()) {
        const NodeId freeId = m_firstFreeNodeId;
        m_firstFreeNodeId = m_storage[m_firstFreeNodeId.value()].m_nextFreeNodeId;
        m_storage[freeId.value()].m_nextFreeNodeId = NodeId(0xffffffffu);
        return freeId;
    }
    Node& node = m_storage.expandOne();
    node.m_nextFreeNodeId = NodeId(0xffffffffu);
    return NodeId(m_storage.getSize() - 1);
}
}   // namespace ns_hkcdPlanarSolid_NodeStorage_allocate

// @f4 0x141f335f0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_clear_hkcdPlanarGeometryPrimitives {

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


struct CellLike
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x141f335f0
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<CellLike>;
}   // namespace ns_hkArrayBase_clear_hkcdPlanarGeometryPrimitives

// @f4 0x141f336b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_NodeIdDiscriminant {
// src: PC_PDB_2019 0x140060630 (twin 0x141f336b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_NodeIdDiscriminant

// @f4 0x141f33710  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f33710)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[5];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f33770  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkcdBspImpl_MatPoly_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141f33770)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkcdBspImpl_MatPoly_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f337d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkcdPlanarSolid {
// src: PC_PDB_2019 0x141572400 (twin 0x141f337d0)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;


    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkcdPlanarSolid

// @f4 0x141f33890  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.inl:73
namespace ns_hkcdPlanarSolid_NodeStorage_compact {
// src: PC_PDB_2019 0x141f33890
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
class hkArrayUtil { public: static void _reduce(hkMemoryAllocator& a, void* arr, int elemSize, char* defaultVal, int n); };
struct Node { char b[0x1c]; };
struct hkcdPlanarSolid {
  struct NodeStorage {
    virtual void v0();
    int refInfo[2];
    struct Arr { Node* m_data; int m_size; int m_capAndFlags; } m_storage;
    unsigned int m_firstFreeNodeId;
    void compact();
  };
};
void hkcdPlanarSolid::NodeStorage::compact()
{
  NodeStorage::Arr* a = &m_storage;
  if (a->m_size < (a->m_capAndFlags & 0x3fffffff))
    hkArrayUtil::_reduce(hkContainerHeapAllocator_s_alloc, a, 0x1c, 0, a->m_size);
  m_firstFreeNodeId = 0xffffffff;
}
}   // namespace ns_hkcdPlanarSolid_NodeStorage_compact

// @f4 0x141f338d0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.inl:169
namespace ns_hkcdPlanarSolid_createInsideNode {
// Havok 2014.1 hkcdPlanarEntity, hkcdPlanarSolid, only what this function uses.
class hkcdPlanarGeometryPlanesCollection;


class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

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
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline Node& accessNode(NodeId nodeId)			{ return m_storage[nodeId.value()]; }

			__forceinline NodeId allocate()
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

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }

		NodeId createInsideNode(NodeId parentId);

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141f338d0
hkcdPlanarSolid::NodeId hkcdPlanarSolid::createInsideNode(NodeId parentId)
{
	NodeId inNodeId			= m_nodes->allocate();
	Node& nodeIn				= accessNode(inNodeId);
	nodeIn.m_left				= NodeId::invalid();
	nodeIn.m_right				= NodeId::invalid();
	nodeIn.m_typeAndFlags		= NODE_TYPE_IN;
	nodeIn.m_planeId			= PlaneId::invalid();
	nodeIn.m_parent			= parentId;
	nodeIn.m_data				= 0;
	return inNodeId;
}
}   // namespace ns_hkcdPlanarSolid_createInsideNode

// @f4 0x141f339d0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.inl:182
namespace ns_hkcdPlanarSolid_createOutsideNode {
// Havok 2014.1 hkcdPlanarEntity, hkcdPlanarSolid, only what this function uses.
class hkcdPlanarGeometryPlanesCollection;


class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		struct NodeIdDiscriminant {};
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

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
			__forceinline const Node& getNode(NodeId nodeId) const	{ return m_storage[nodeId.value()]; }
			__forceinline Node& accessNode(NodeId nodeId)			{ return m_storage[nodeId.value()]; }

			__forceinline NodeId allocate()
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

			hkArray<Node> m_storage;
			NodeId m_firstFreeNodeId;
		};

		__forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }

		NodeId createOutsideNode(NodeId parentId);

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141f339d0
hkcdPlanarSolid::NodeId hkcdPlanarSolid::createOutsideNode(NodeId parentId)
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
}   // namespace ns_hkcdPlanarSolid_createOutsideNode

// @f4 0x141f33ad0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_expandBy {
struct hkResult
{
    hkResult() throw() {}
    int m_enum;
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

namespace hkcdBspImpl
{
    struct Job
    {
        uint32_t m_nodeId;
        uint32_t m_arrays[4];
    };
}

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    T* expandBy(int n);
};

// src: PC_PDB_2019 0x141f33ad0
template <>
hkcdBspImpl::Job* hkArray<hkcdBspImpl::Job, hkContainerHeapAllocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    this->_reserve(hkContainerHeapAllocator_s_alloc, oldSize + n);
    this->m_size += n;
    return this->m_data + oldSize;
}
}   // namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_expandBy

// @f4 0x141f33b60  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_expandOne {
class hkcdPlanarSolid
{
public:
    struct NodeIdDiscriminant;
    struct ArrayIdDiscriminant;
};

template <class Storage, Storage InvalidValue, class Discriminant>
struct hkHandle
{
    Storage m_value;
};

class hkcdBspImpl
{
public:
    struct Job
    {
        hkHandle<unsigned int, 0xffffffffu, hkcdPlanarSolid::NodeIdDiscriminant> m_nodeId;
        hkHandle<unsigned int, 0xffffffffu, hkcdPlanarSolid::ArrayIdDiscriminant> m_arrays[4];
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141f33b60
template <>
hkcdBspImpl::Job& hkArray<hkcdBspImpl::Job, hkContainerHeapAllocator>::expandOne()
{
    const int capacityMask = 0x3fffffff;
    if (m_size == (m_capacityAndFlags & capacityMask))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkcdBspImpl::Job));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_expandOne

// @f4 0x141f33bb0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_expandOne {
struct QwordArray;

struct Node
{
    int32_t unk00;
    uint8_t unk04[0x14];
    int32_t unk18;
};

struct EntryArray
{
    Node* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

Node* hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_expandOne(EntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 0x1c);

    Node* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk00 = -1;
        entry->unk18 = 0xf;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_expandOne

// @f4 0x141f33c10  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkcdPlanarGeometryPrimitives {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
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
    // src: PC_PDB_2019 0x141f33c10
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }

    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};


namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkArray<hkHandle<unsigned int, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator> PlaneIdArray;
template PlaneIdArray& hkArray<PlaneIdArray, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_hkcdPlanarGeometryPrimitives

// @f4 0x141f33c70  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.inl:349
namespace ns_hkcdPlanarSolid_ArrayMgr_freeArray {
namespace hkcdPlanarGeometryPrimitives
{
template <int NumBits>
class Collection : public hkReferencedObject
{
public:
    void blockFree(hkUint32 offset, hkUint32 size);

private:
    hkArray<hkUint32> m_storage;
    hkUint32 m_firstLevelMask;
    hkUint32 m_secondLevelMasks[NumBits - 2];
    hkUint32 m_freeBlockHeads[NumBits - 2][32];
};
}

template <class T>
union hkFreeListArrayElement
{
    T m_value;
    int m_nextFree;
};

template <class T>
struct hkDefaultFreeListArrayOperations;

template <class T, class Handle, int GrowSize, class Operations = hkDefaultFreeListArrayOperations<T>>
class hkFreeListArray
{
public:
    const T& operator[](Handle id) const { return m_elements[static_cast<int>(id.value())].m_value; }

    void release(Handle id)
    {
        m_elements[static_cast<int>(id.value())].m_nextFree = m_firstFree;
        m_firstFree = static_cast<int>(id.value());
    }

private:
    hkArray<hkFreeListArrayElement<T>> m_elements;
    int m_firstFree;
};

class hkcdPlanarSolid
{
public:
    struct ArrayIdDiscriminant;
    typedef hkHandle<hkUint32, 0xffffffffu, ArrayIdDiscriminant> ArrayId;

    struct ArraySlot
    {
        hkUint32 m_offset;
        hkUint32 m_size;
    };

    struct ArrayMgr : hkcdPlanarGeometryPrimitives::Collection<28>
    {
        void freeArray(ArrayId id);

    private:
        hkFreeListArray<ArraySlot, ArrayId, 128> m_arrays;
    };
};

// src: PC_PDB_2019 0x141f33c70
void hkcdPlanarSolid::ArrayMgr::freeArray(ArrayId arraySlot)
{
    const ArraySlot& slot = m_arrays[arraySlot];
    if (slot.m_offset != 0)
        blockFree(slot.m_offset, slot.m_size);
    m_arrays.release(arraySlot);
}
}   // namespace ns_hkcdPlanarSolid_ArrayMgr_freeArray

// @f4 0x141f33da0  Havok/common/base/container/freelistarray/hkfreelistarray.inl:87
namespace ns_hkFreeListArray_grow_hkcdPlanarSolid {
// Havok: free-list array of planar-solid array slots; grow() enlarges the storage and threads the new slots onto the free list.


// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;





// src: Havok (class name)
template <typename T>
struct hkDefaultFreeListArrayOperations {
    // An empty element keeps the index of the next free slot in its first 32 bits.
    static void setEmpty(T& element, uint32_t next) { reinterpret_cast<uint32_t&>(element) = next; }
};

// src: Havok (class name)
class hkcdPlanarSolid {
public:
    // src: Havok (nested type name)
    struct ArrayIdDiscriminant {
    };

    // src: Havok (nested type name)
    struct ArraySlot {
        ArraySlot() {}

        uint32_t unk00;
        uint32_t unk04;
    };
};

// src: Havok (class name)
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
class hkFreeListArray {
public:
    void grow(int growth);

    hkArray<ELEMENT> m_elements;  // src: Havok
    int m_firstFree;              // src: Havok
};

// src: PC_PDB_2019 0x141f33da0
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
void hkFreeListArray<ELEMENT, INDEX, GROWTH, OPERATIONS>::grow(int growth)
{
    const int oldCapacity = m_elements.getSize();
    int newCapacity = oldCapacity ? oldCapacity * 2 : 1;
    if (oldCapacity + growth > newCapacity) {
        newCapacity = oldCapacity + growth;
    }
    const int numAdded = newCapacity - oldCapacity;
    m_elements.reserveExactly(newCapacity);
    m_elements.expandByUnchecked(numAdded);

    // Link the new slots into the free list, the last one onto the old head.
    const int lastIndex = newCapacity - 1;
    for (int i = oldCapacity; i <= lastIndex; ++i) {
        ELEMENT* element = &m_elements[INDEX(i).value()];
        const int next = (i < lastIndex) ? i + 1 : m_firstFree;
        new (element) ELEMENT();
        OPERATIONS::setEmpty(*element, next);
    }
    m_firstFree = oldCapacity;
}

template void hkFreeListArray<hkcdPlanarSolid::ArraySlot, hkHandle<uint32_t, 0xFFFFFFFF, hkcdPlanarSolid::ArrayIdDiscriminant>,
                              128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> >::grow(int);
}   // namespace ns_hkFreeListArray_grow_hkcdPlanarSolid

// @f4 0x141f33e90  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:844
int hkcdBspImpl_MatPoly_less(const unsigned* left, const unsigned* right)
{
    return *left < *right;
}

// @f4 0x141f33ea0  Havok/common/base/container/array/hkarray.h:344
namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_optimizeCapacity {
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t itemSize, uint32_t frontCount, uint32_t minCount);

struct DynamicArray
{
    void* data;
    uint32_t size;
    uint32_t capacityBits;
};

void hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_optimizeCapacity(DynamicArray* array, uint32_t numFreeElemsLeft, uint32_t shrinkExact)
{
    uint32_t required;
    if (shrinkExact != 0)
    {
        required = numFreeElemsLeft + array->size;
    }
    else
    {
        uint32_t value = numFreeElemsLeft - 1 + array->size;
        value |= value >> 16;
        value |= value >> 8;
        value |= value >> 4;
        value |= value >> 2;
        value |= value >> 1;
        required = value + 1;
    }

    if ((int32_t)required < (int32_t)(array->capacityBits & 0x3fffffff))
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, array, 0x1c, 0, required);
    }
}
}   // namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_optimizeCapacity

// @f4 0x141f33f20  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:314
struct Out {
    hkUint32* m_0;
    hkUint32* m_8;
    int m_10;
    int m_14;
    hkUint32 m_18;
    hkUint32 m_1c;
};

void hkcdBspImpl_Stack_pop(hkArray<hkUint32>* arr, Out* out) {
    int sz = arr->getSize();
    out->m_18 = (*arr)[sz - 2] & 0x80000000u;
    out->m_1c = (*arr)[sz - 1];
    out->m_14 = (*arr)[sz - 2] & 0x7fffffffu;
    out->m_10 = (*arr)[sz - 3];
    out->m_8 = &(*arr)[sz - out->m_14 - 3];
    out->m_0 = &(*arr)[sz - out->m_14 - out->m_10 - 3];
    arr->setSize(sz - out->m_14 - out->m_10 - 3);
}

// @f4 0x141f33fe0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:326
namespace ns_hkcdBspImpl_Stack_push {
// src: PC_PDB_2019 0x141f33fe0


class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int reqCapacity, int elementSize);
};

template <typename T>
class hkArray {
public:
    void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, (n < cap2) ? cap2 : n, sizeof(T));
        }
        m_size = n;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdBspImpl {

struct StackEntry {
    const int* m_p00;   // +0x00
    const int* m_p08;   // +0x08
    int m_num0;         // +0x10
    int m_num1;         // +0x14
    int m_flag;         // +0x18
    int m_nodeId;       // +0x1c
};

class Stack {
public:
    hkArray<int> m_storage;

    void push(const StackEntry& entryIn);
};

// src: PC_PDB_2019 0x141f33fe0
void Stack::push(const StackEntry& entryIn)
{
    int total = m_storage.m_size + entryIn.m_num0 + entryIn.m_num1 + 3;
    m_storage.setSize(total);

    int n0 = entryIn.m_num0;
    const int* src0 = entryIn.m_p00;
    int* dst0 = &m_storage.m_data[total - n0 - entryIn.m_num1 - 3];
    for (int i = 0; i < n0; ++i) {
        *dst0++ = *src0++;
    }

    int n1 = entryIn.m_num1;
    const int* src1 = entryIn.m_p08;
    int* dst1 = &m_storage.m_data[total - n1 - 3];
    for (int i = 0; i < n1; ++i) {
        *dst1++ = *src1++;
    }

    m_storage.m_data[total - 3] = entryIn.m_num0;
    m_storage.m_data[total - 2] = (entryIn.m_flag ? 0x80000000 : 0) | entryIn.m_num1;
    m_storage.m_data[total - 1] = entryIn.m_nodeId;
}

} // namespace hkcdBspImpl
}   // namespace ns_hkcdBspImpl_Stack_push

// @f4 0x141f34100  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkHandle_uint_268435455_hkcdPlanarSolid {
// src: PC_PDB_2019 0x141f34100
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdPlanarGeometryPrimitives { public: struct PlaneIdDiscriminant; };



template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned int, 268435455u, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 268435455u, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned int, 268435455u, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>));
    }
    std::copy_n(&e, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hkHandle_uint_268435455_hkcdPlanarSolid

// @f4 0x141f34150  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};


struct hkcdPlanarSolid {
    struct Node {
        static void* operator new(size_t, void* p) { return p; }
        static void operator delete(void*, void*) {}
        Node(const Node& o)
            : m_parent(o.m_parent), m_left(o.m_left), m_right(o.m_right), m_nextFreeNodeId(o.m_nextFreeNodeId),
              m_planeId(o.m_planeId), m_data(o.m_data), m_typeAndFlags(o.m_typeAndFlags) {}
        uint32_t m_parent;
        uint32_t m_left;
        uint32_t m_right;
        uint32_t m_nextFreeNodeId;
        uint32_t m_planeId;
        uint32_t m_data;
        uint32_t m_typeAndFlags;
    };
};


template <typename T, typename A>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141f34150
template <>
void hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::pushBack(const hkcdPlanarSolid::Node& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkcdPlanarSolid::Node));
    new (m_data + m_size) hkcdPlanarSolid::Node(e);
    m_size++;
}
}   // namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_pushBack

// @f4 0x141f34360  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_hkcdPlanarGeometryPolygonCollection {
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArray_reserve_hkcdPlanarGeometryPolygonCollection(HashTable* table, HashSlot* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, &hkContainerHeapAllocator_s_alloc, (LocalHashTable*)table, size, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hkcdPlanarGeometryPolygonCollection

// @f4 0x141f343c0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_PlaneIdDiscriminant {
struct LocalHashSlot;
struct LocalHashTable;
struct HashSlot;
struct HashTable;

struct HashSlotCopy
{
    uint32_t value;
};

struct HashTableCopy
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(LocalHashSlot*, void*, LocalHashTable*, int, int);

HashSlotCopy* hkArray_reserve_hkcdPlanarGeometryPrimitives(HashTableCopy* table, HashSlotCopy* slot, int size)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < size)
    {
        const int doubled = count * 2;
        if (size < doubled)
            size = doubled;
        hkArrayUtil_reserve(reinterpret_cast<LocalHashSlot*>((HashSlot*)slot), &hkContainerHeapAllocator_s_alloc, reinterpret_cast<LocalHashTable*>((HashTable*)table), size, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_PlaneIdDiscriminant

// @f4 0x141f34420  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[20];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141f34420
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_reserve

// @f4 0x141f34480  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_reserve {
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
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int size);
    hkResult reserveImpl(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkcdPlanarSolid { public: struct Node { uint32_t m_data[7]; }; };

// src: PC_PDB_2019 0x141f34480
template <>
hkResult hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::reserve(int size) {
    return reserveImpl(size);
}
}   // namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_reserve

// @f4 0x141f344e0  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_reserveExactly_hkcdPlanarSolid {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkcdPlanarSolid { public: struct ArraySlot; };

template <class Element>
struct hkFreeListArrayElement;

// src: PC_PDB_2019 0x141f344e0
template <>
hkResult hkArray<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    const int elementSize = 8;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, elementSize);
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_reserveExactly_hkcdPlanarSolid

// @f4 0x141f34530  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkcdPlanarSolid_NodeStorage_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f34530
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdPlanarSolid_NodeStorage_setAndDontIncrementRefCount

// @f4 0x141f345f0  Havok/common/base/container/array/hkarray.h:349
namespace ns_hkArray_setSize_hkcdPlanarSolid {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

namespace hkcdPlanarSolid
{
struct NodeIdDiscriminant
{
};
}



template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size, const Element& fill);
};

// src: PC_PDB_2019 0x141f345f0
template <>
void hkArray<hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant>, hkContainerHeapAllocator>::setSize(
    int size, const hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant>& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity,
                              sizeof(hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant>));
    }
    int count = size - m_size;
    hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant>* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        dest[i] = fill;
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_hkcdPlanarSolid

// @f4 0x141f34690  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkcdBspImpl_MatPoly_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f34690
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkcdBspImpl_MatPoly_hkContainerHeapAllocator_setSize

// @f4 0x141f346f0  Havok/common/base/container/array/hkarray.inl:590
void hkArray_swap_uint(uint64_t *self,uint64_t *a)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *self;
  *self = *a;
  *a = value2;
  value1 = *(uint32_t *)(self + 1);
  *(uint32_t *)(self + 1) = *(uint32_t *)(a + 1);
  *(uint32_t *)(a + 1) = value1;
  value1 = *(uint32_t *)((int64_t)self + 0xc);
  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)((int64_t)a + 0xc);
  *(uint32_t *)((int64_t)a + 0xc) = value1;
  return;
}

// @f4 0x141f34720  Havok/common/base/container/array/hkarray.inl:590
void hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_swap(uint64_t *self,uint64_t *a)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *self;
  *self = *a;
  *a = value2;
  value1 = *(uint32_t *)(self + 1);
  *(uint32_t *)(self + 1) = *(uint32_t *)(a + 1);
  *(uint32_t *)(a + 1) = value1;
  value1 = *(uint32_t *)((int64_t)self + 0xc);
  *(uint32_t *)((int64_t)self + 0xc) = *(uint32_t *)((int64_t)a + 0xc);
  *(uint32_t *)((int64_t)a + 0xc) = value1;
  return;
}

// @f4 0x141f34750  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.inl:67
namespace ns_hkcdPlanarSolid_NodeStorage_swapStorage {
struct NodeStorage;

struct NodeStorage
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned int m_firstFreeNodeId; // +0x20
    void swapStorage();
};

void hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_swap(void*);

void NodeStorage::swapStorage()
{
    hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_swap(&m10);
    m_firstFreeNodeId = 0xffffffff;
}
}   // namespace ns_hkcdPlanarSolid_NodeStorage_swapStorage
