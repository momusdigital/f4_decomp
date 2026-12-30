#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "hkPlanarPrelude.h"
#include "types/hkCriticalSection.h"
#include "types/hkcdPlanarEntity.h"
#include "types/hkcdPlanarEntityDebugger.h"

namespace hkcdPlanarGeometryPrimitives {
    template<int V0> class Collection;
}
template<class T0, class T1, class T2> class hkcdConvexCellsTree;
struct hkcdBspBooleanImpl;
class hkcdConvexCellsCollection;
class hkcdConvexCellsTree2D;
class hkcdConvexCellsTree3D;
class hkcdPlanarCsgOperand;
namespace hkcdPlanarGeometryPrimitives {
    template<class T> class CollectionManager { public: void getUnusedCollection(hkRefPtr<T>& out); };
}
class hkcdPlanarGeometry;
class hkcdPlanarGeometryBooleanUtil;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;
namespace hkcdPlanarGeometryPrimitives {
    struct Plane;
}
namespace hkcdPlanarGeometryPrimitives {
    struct PlaneIdDiscriminant;
}
class hkcdPlanarSolid;
// Havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.h:18  (size 0x1)
class hkcdPlanarGeometryBooleanUtil
{
public:
    enum Operation { OP_UNION = 0, OP_INTERSECTION = 1, OP_DIFFERENCE = 2 };   // 2014 SDK hkcdPlanarGeometryBooleanUtil.h:33-38
    struct BooleanState;
    // Havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.h:42  (size 0x1)
    struct BooleanState
    {
    };
};
// Havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h:21  (size 0x30)
class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    struct NodeIdDiscriminant;
    typedef hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> NodeId;
    enum NodeTypes { NODE_TYPE_INTERNAL = 0x0, NODE_TYPE_IN = 0x1, NODE_TYPE_OUT = 0x2, NODE_TYPE_UNKNOWN = 0x3, NODE_TYPE_INVALID = 0x4, NODE_TYPE_FREE = 0xF };
    // 2014 SDK hkcdPlanarSolid.h Node (7 x 4 bytes)
    struct Node
    {
        __forceinline Node() : m_parent(NodeId::invalid()), m_typeAndFlags(NODE_TYPE_FREE) {}
        NodeId m_parent;
        NodeId m_left;
        NodeId m_right;
        NodeId m_nextFreeNodeId;
        hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> m_planeId;
        unsigned int m_data;
        unsigned int m_typeAndFlags;
        __forceinline void setChildId(int childIdx, NodeId childNodeId) { (&m_left)[childIdx] = childNodeId; }
    };
    struct NodeStorage;
    // Havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h:33  (size 0x28)
    struct NodeStorage : public hkReferencedObject
    {
        hkArray<hkcdPlanarSolid::Node,hkContainerHeapAllocator> m_storage;   // 0x10
        hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> m_firstFreeNodeId;   // 0x20
        __forceinline const Node& getNode(NodeId nodeId) const { return m_storage[nodeId.value()]; }
        __forceinline Node& accessNode(NodeId nodeId) { return m_storage[nodeId.value()]; }
        __forceinline NodeId allocate()
        {
            if (m_firstFreeNodeId.isValid())
            {
                const NodeId ret = m_firstFreeNodeId;
                m_firstFreeNodeId = getNode(m_firstFreeNodeId).m_nextFreeNodeId;
                accessNode(ret).m_nextFreeNodeId = NodeId::invalid();
                return ret;
            }
            else
            {
                m_storage.expandOne().m_nextFreeNodeId = NodeId::invalid();
                return NodeId(m_storage.getSize() - 1);
            }
        }
    };
    // Havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h:32  (size 0x1)
    struct NodeIdDiscriminant
    {
    };
    __forceinline const Node& getNode(NodeId nodeId) const { return m_nodes->getNode(nodeId); }
    __forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }
    __forceinline const NodeId getRootNodeId() const { return m_rootNodeId; }
    __forceinline bool isValid() const { return m_rootNodeId.isValid(); }
    typedef hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    int computeMaxDepth() const;
    int computeNumNodesWithLabel(unsigned int label) const;
    int computeNumLeafNodes() const;
    __forceinline const hkcdPlanarGeometryPlanesCollection* getPlanesCollection() const { return m_planes; }
    __forceinline NodeTypes getNodeLabel(NodeId nodeId) const { const Node& node = getNode(nodeId); return (NodeTypes)node.m_typeAndFlags; }
    __forceinline NodeId createNode(PlaneId splitPlaneId, NodeId leftChild, NodeId rightChild)
    {
        const NodeId nodeId = m_nodes->allocate();
        Node& node = accessNode(nodeId);
        node.m_planeId = splitPlaneId;
        node.m_left = leftChild;
        node.m_right = rightChild;
        node.m_typeAndFlags = NODE_TYPE_INTERNAL;
        node.m_data = 0;
        return nodeId;
    }
    unsigned int collapseUnknownLabels();
    unsigned int collapseIdenticalLabels();
    void optimizeStorage();
    __forceinline const NodeStorage* getNodes() const { return m_nodes; }
    hkRefPtr<hkcdPlanarSolid::NodeStorage> m_nodes;   // 0x18
    hkRefPtr<hkcdPlanarGeometryPlanesCollection const > m_planes;   // 0x20
    hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> m_rootNodeId;   // 0x28
};
// Havok/geometry/collide/datastructures/planar/csg/hkcdplanarcsgoperand.h:17  (size 0x40)
class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    struct GeomSource;
    // Havok/geometry/collide/datastructures/planar/csg/hkcdplanarcsgoperand.h:32  (size 0x18)
    struct GeomSource
    {
        hkRefPtr<hkcdPlanarGeometry> m_geometry;   // 0x0
        int m_materialOffset;   // 0x8
        int m_numMaterialIds;   // 0xc
        unsigned int m_flipPolygons;   // 0x10
    };
    hkRefPtr<hkcdPlanarGeometry> m_geometry;   // 0x10
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;   // 0x18
    hkRefPtr<hkcdPlanarSolid> m_solid;   // 0x20
    hkArray<hkcdPlanarCsgOperand::GeomSource,hkContainerHeapAllocator> m_geomSources;   // 0x28
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;   // 0x38
    __forceinline hkcdPlanarSolid* accessSolid() { return m_solid; }
    __forceinline const hkcdPlanarSolid* getSolid() const { return m_solid; }
    void simplifyFromBoundaries();
    void setRegions(hkcdConvexCellsTree3D* regions);
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes))); return b; }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); }
    hkcdPlanarCsgOperand();
    const hkcdPlanarGeometryPlanesCollection* getPlanesCollection() const;
    __forceinline hkcdPlanarGeometryPlanesCollection* accessPlanesCollection() { const hkcdPlanarGeometryPlanesCollection* planesCol = getPlanesCollection(); return const_cast<hkcdPlanarGeometryPlanesCollection*>(planesCol); }
    void setPlanesCollection(const hkcdPlanarGeometryPlanesCollection* newPlanes, const int* __restrict planeRemapTable);
    hkcdConvexCellsTree3D* getOrCreateConvexCellTree(bool withConnectivity = false, bool rebuildIfConnectivityDoesntMatch = true);
    void copyData(const hkcdPlanarCsgOperand& operandSrc, bool copySolid, bool copyRegions, bool copyGeometry = false, bool copySources = false);
    void copyData(const hkcdPlanarCsgOperand& operandSrc, hkcdPlanarGeometryPlanesCollection* dstPlaneCollection, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarGeometryPolygonCollection>* polysCollManager, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdConvexCellsCollection>* cellsCollManager, bool copyRegions = true, bool copyGeometry = false, bool copySources = false);
    __forceinline hkcdConvexCellsTree3D* accessRegions() { return m_regions; }
};
namespace hkcdPlanarGeometryPrimitives {
    // Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h:19  (size 0xd90)
    template<> class Collection<28> : public hkReferencedObject
    {
    public:
        hkArray<int,hkContainerHeapAllocator> m_storage;   // 0x10
        unsigned int m_primaryBitmap;   // 0x20
        unsigned int m_secondaryBitmaps[26];   // 0x24
        unsigned int m_freeBlocks[26][32];   // 0x8c
        // 2014 SDK hkcdPlanarGeometryPrimitivesCollection.h/.inl (flags, Block, getNextAllocatedAddress, computePayloadSize, blockFree)
        enum { END_PAYLOAD_BIT = 29, END_BLOCK_BIT = 30, FREE_BLOCK_BIT = 31, END_PAYLOAD_FLAG = 1 << END_PAYLOAD_BIT, END_BLOCK_FLAG = 1 << END_BLOCK_BIT, FREE_BLOCK_FLAG = 1u << FREE_BLOCK_BIT, INVALID_BLOCK_ADDR = 0, MIN_BLOCK_SIZE = 4, BLOCK_FLAGS_MASK = 0xE0000000, PAYLOAD_MASK = 0x1FFFFFFF };
        struct Block
        {
            __forceinline int isFree() const { return (m_prevBlockAddr & FREE_BLOCK_FLAG); }
            __forceinline int isAllocated() const { return !isFree(); }
            __forceinline unsigned int getSize() const { return m_size; }
            unsigned int m_prevBlockAddr;
            unsigned int m_nextBlockAddr;
            unsigned int m_size;
        };
        __forceinline const Block* getFreeBlock(unsigned int polyId) const { return reinterpret_cast<const Block*>(&m_storage[polyId]); }
        __forceinline unsigned int getNextAllocatedAddress(unsigned int blockAddr) const
        {
            const unsigned int maxAddr = m_storage.getSize() - MIN_BLOCK_SIZE;
            do
            {
                const Block* block = getFreeBlock(blockAddr);
                if (block->isAllocated())
                {
                    while (!(m_storage[blockAddr++] & END_BLOCK_FLAG)) {}
                }
                else
                {
                    const unsigned int blockSize = block->getSize();
                    blockAddr += blockSize;
                }
            } while ((blockAddr < maxAddr) && getFreeBlock(blockAddr)->isFree());
            return (blockAddr < maxAddr) ? blockAddr : (int)INVALID_BLOCK_ADDR;
        }
        __forceinline unsigned int computePayloadSize(unsigned int blockAddr) const
        {
            unsigned int nextBlockAddr = blockAddr;
            while (!(m_storage[nextBlockAddr++] & END_PAYLOAD_FLAG)) {}
            return nextBlockAddr - blockAddr;
        }
        void blockFree(unsigned int blockAddr, unsigned int payloadLen);
        __forceinline void blockFree(unsigned int blockAddr) { blockFree(blockAddr, computePayloadSize(blockAddr)); }
    };
}
// Havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h:18  (size 0xd90)
class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct Cell;
    struct CellIdDiscriminant;
    // Havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h:56  (size 0x8)
    enum Labels { CELL_UNKNOWN = 0, CELL_EMPTY = 1, CELL_SOLID = 2 };
    enum { CELL_EMPTY_BIT = 0, CELL_SOLID_BIT = 1, CELL_LEAF_BIT = 2, CELL_VISITED_BIT = 3, CELL_EMPTY_MASK = (1 << CELL_EMPTY_BIT), CELL_SOLID_MASK = (1 << CELL_SOLID_BIT), CELL_LEAF_MASK = (1 << CELL_LEAF_BIT), CELL_VISITED_MASK = (1 << CELL_VISITED_BIT) };
    struct Cell
    {
        __forceinline int isSolid() const { return (m_flags & CELL_SOLID_MASK); }
        __forceinline void setEmpty() { m_flags &= ~CELL_SOLID_MASK; m_flags |= CELL_EMPTY_MASK; }
        __forceinline void setSolid() { m_flags &= ~CELL_EMPTY_MASK; m_flags |= CELL_SOLID_MASK; }
        __forceinline int isVisited() const { return (m_flags & CELL_VISITED_MASK); }
        __forceinline void setVisited(bool visited) { if (visited) m_flags = m_flags | CELL_VISITED_MASK; else m_flags = m_flags & (~CELL_VISITED_MASK); }
        __forceinline void setLeaf(bool leaf) { if (leaf) m_flags = m_flags | CELL_LEAF_MASK; else m_flags = m_flags & (~CELL_LEAF_MASK); }
        __forceinline void setUserData(unsigned int data) { m_userData = (m_userData & (~PAYLOAD_MASK)) | (data & PAYLOAD_MASK); }
        __forceinline void setLabel(Labels l) { if (l == CELL_SOLID) { setSolid(); } else { setEmpty(); } }
        unsigned int m_userData;   // 0x0
        unsigned int m_flags;   // 0x4
    };
    struct CellIdDiscriminant
    {
    };
    typedef hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant> CellId;
    __forceinline Cell& accessCell(CellId cellId) { return *reinterpret_cast<Cell*>(&m_storage[cellId.value()]); }
    __forceinline CellId getFirstCellId() const { return getNextCellId(CellId(INVALID_BLOCK_ADDR)); }
    __forceinline CellId getNextCellId(CellId cellId) const { return CellId(getNextAllocatedAddress(cellId.valueUnchecked())); }
    __forceinline void freeCell(CellId cellId) { blockFree(cellId.value()); }
};
// Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h:24  (size 0x28)
template<> class hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection> : public hkcdPlanarEntity
{
public:
    hkRefPtr<hkcdConvexCellsCollection> m_cells;   // 0x18
    hkRefPtr<hkcdPlanarGeometry> m_mesh;   // 0x20
    __forceinline hkcdConvexCellsCollection* accessCells() { return m_cells; }
};
// Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h:17  (size 0xd90)
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct Polygon;
    struct PolygonIdDiscriminant;
    // Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h:25  (size 0x1)
    struct PolygonIdDiscriminant
    {
    };
    // Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h:33  (size 0x10)
    struct Polygon
    {
        unsigned int m_materialId;   // 0x0
        unsigned int m_posCellId;   // 0x4
        unsigned int m_negCellId;   // 0x8
        unsigned int m_supportId;   // 0xc
    };
};
// Havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h:18  (size 0x30)
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    struct VertexStorage;
    // Havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h:33  (size 0x20)
    struct VertexStorage : public hkReferencedObject, public hkArray<hkVector4d,hkContainerHeapAllocator>
    {
    };
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;   // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;   // 0x20
    hkRefPtr<hkcdPlanarGeometry::VertexStorage> m_vertices;   // 0x28
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes))); return b; }
    __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); }
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planes, hkcdPlanarGeometryPolygonCollection* polys, hkcdPlanarEntityDebugger* debugger);
    void recomputeVerticesCache(int numVertices);
    hkcdPlanarGeometryPredicates::Orientation classify(hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> polygonId, hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> planeId) const;
    void split(hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> polygonId, hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> h, hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>& insidePolyId, hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>& outsidePolyId);
};
// Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree3d.h:17  (size 0x48)
class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection>
{
public:
    typedef hkcdConvexCellsCollection::Cell Cell;
    typedef hkcdConvexCellsCollection::CellId CellId;
    __forceinline Cell& accessCell(CellId cellId) { return m_cells->accessCell(cellId); }
    void* __cdecl operator new(hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes))); return b; }
    void __cdecl operator delete(void* p, hk_size_t nbytes) { hkReferencedObject* b = static_cast<hkReferencedObject*>(p); hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags()); }
    hkcdConvexCellsTree3D(const hkcdConvexCellsTree3D& other);
    hkcdConvexCellsTree3D(hkcdConvexCellsCollection* cells, hkcdPlanarGeometry* geom, bool buildCellConnectivity);
    void buildFromSolid(hkcdPlanarSolid* solid);
    void relabelCellsFromSolid(const hkcdPlanarSolid* solid);
    void splitCell(hkcdPlanarSolid* solid, CellId cellId, hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> splitPlaneId, CellId& insideCellIdOut, CellId& outsideCellIdOut);
    hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_boundingPolys[6];   // 0x28
    bool m_buildCellConnectivity;   // 0x40
};
// Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h:24  (size 0x28)
template<> class hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry> : public hkcdPlanarEntity
{
public:
    hkRefPtr<hkcdPlanarGeometry> m_cells;   // 0x18
    hkRefPtr<hkcdPlanarGeometry> m_mesh;   // 0x20
};
// Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree2d.h:17  (size 0x30)
class hkcdConvexCellsTree2D : public hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry>
{
public:
    typedef hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> CellId;
    hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> m_supportPlaneId;   // 0x28
    typedef hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    // 2014 SDK hkcdConvexCellsTree2D.inl:12-45
    __forceinline void splitCell(hkcdPlanarSolid* solid, CellId cellId, PlaneId splitPlaneId, CellId& insideCellIdOut, CellId& outsideCellIdOut)
    {
        const hkcdPlanarGeometryPredicates::Orientation orientation = m_cells->classify(cellId, splitPlaneId);
        switch (orientation)
        {
        case hkcdPlanarGeometryPredicates::BEHIND:
            {
                insideCellIdOut = cellId;
                outsideCellIdOut = CellId::invalid();
            }
            break;
        case hkcdPlanarGeometryPredicates::IN_FRONT_OF:
            {
                insideCellIdOut = CellId::invalid();
                outsideCellIdOut = cellId;
            }
            break;
        case hkcdPlanarGeometryPredicates::ON_PLANE:
            {
                insideCellIdOut = CellId::invalid();
                outsideCellIdOut = CellId::invalid();
            }
            break;
        default:
            {
                m_cells->split(cellId, splitPlaneId, insideCellIdOut, outsideCellIdOut);
            }
            break;
        }
    }
};
// Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h:21  (size 0x40)
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    hkVector4f m_offsetAndScale;   // 0x10
    hkArray<hkcdPlanarGeometryPrimitives::Plane,hkContainerHeapAllocator> m_planes;   // 0x20
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;   // 0x30
    hkCriticalSection* m_criticalAccess;   // 0x38
    __forceinline int getNumPlanes() const { return m_planes.getSize(); }
    static hkcdPlanarGeometryPlanesCollection* createMergedCollection(const hkcdPlanarGeometryPlanesCollection* planesColA, const hkcdPlanarGeometryPlanesCollection* planesColB, hkArray<int,hkContainerHeapAllocator>* planesRemapTableOut);
};

// Havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.cpp:31  (size 0x30)
struct hkcdBspBooleanImpl : public hkcdPlanarGeometryBooleanUtil::BooleanState
{
    struct StackEntry;
    void merge(hkcdPlanarGeometryBooleanUtil::Operation op, bool computeOp, bool computeDualOp, bool simplifyResults);
    void setOperands(const hkcdPlanarCsgOperand* operandA, const hkcdPlanarCsgOperand* operandB, int neededTrees, hkcdPlanarGeometryBooleanUtil::Operation op, bool manifoldCells, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarGeometryPolygonCollection>* polysCollManager, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdConvexCellsCollection>* cellsCollManager);
    void doMerge(hkcdPlanarCsgOperand const * operandToMergeWith, hkcdPlanarGeometryBooleanUtil::Operation op, hkcdPlanarCsgOperand * result, hkcdPlanarCsgOperand * dualResult);
    template <typename T> void mergeInPlace(T* regions, const hkcdPlanarCsgOperand* operandToMergeWith, hkcdPlanarGeometryBooleanUtil::Operation op, bool collapse);
    inline hkcdPlanarSolid::NodeTypes eval(hkcdPlanarSolid::NodeTypes labelA, hkcdPlanarGeometryBooleanUtil::Operation op, hkcdPlanarSolid::NodeTypes labelB)
    {
        const int labelCode = ((labelA << 2) | labelB) << 1;
        const unsigned int opCode = (op == hkcdPlanarGeometryBooleanUtil::OP_UNION) ? 0xFFE4D5C7 : 0xFFEAE4E3;
        return (hkcdPlanarSolid::NodeTypes)((opCode >> labelCode) & 3);
    }
    // Havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.cpp:55  (size 0x18)
    struct StackEntry
    {
        enum { IDX_TREE_A_BIT = hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_BIT, IS_RIGHT_CHILD_BIT = IDX_TREE_A_BIT + 1, COMPUTE_RESULT_A = IS_RIGHT_CHILD_BIT + 1, COMPUTE_RESULT_B = COMPUTE_RESULT_A + 1 };
        __forceinline void set(hkcdPlanarSolid::NodeId nodeIdA, hkcdPlanarSolid::NodeId nodeIdB, hkcdPlanarSolid::NodeId parentNodeIdA, hkcdPlanarSolid::NodeId parentNodeIdB, int idxTreeA, int childIdx, int computeResultA, int computeResultB, hkcdConvexCellsCollection::CellId regionId)
        {
            m_nodeIdA = nodeIdA.valueUnchecked();
            m_nodeIdB = nodeIdB.valueUnchecked();
            m_parentNodeIdA = parentNodeIdA.valueUnchecked();
            m_parentNodeIdB = parentNodeIdB.valueUnchecked();
            m_regionId = regionId.valueUnchecked();
            m_flags = (idxTreeA << IDX_TREE_A_BIT) | (childIdx << IS_RIGHT_CHILD_BIT) | (computeResultA << COMPUTE_RESULT_A) | (computeResultB << COMPUTE_RESULT_B);
        }
        inline hkcdPlanarSolid::NodeId getNodeIdA() const { return hkcdPlanarSolid::NodeId(m_nodeIdA); }
        inline hkcdPlanarSolid::NodeId getNodeIdB() const { return hkcdPlanarSolid::NodeId(m_nodeIdB); }
        inline hkcdPlanarSolid::NodeId getParentNodeIdA() const { return hkcdPlanarSolid::NodeId(m_parentNodeIdA); }
        inline hkcdPlanarSolid::NodeId getParentNodeIdB() const { return hkcdPlanarSolid::NodeId(m_parentNodeIdB); }
        unsigned int m_nodeIdA;   // 0x0
        unsigned int m_nodeIdB;   // 0x4
        unsigned int m_parentNodeIdA;   // 0x8
        unsigned int m_parentNodeIdB;   // 0xc
        unsigned int m_regionId;   // 0x10
        unsigned int m_flags;   // 0x14
    };
protected:
public:
    hkRefPtr<hkcdPlanarCsgOperand const > m_operandToMerge;   // 0x0
    hkcdConvexCellsTree3D* m_regions;   // 0x8
    hkcdConvexCellsTree2D* m_regions2d;   // 0x10
    bool m_swapInputTrees;   // 0x18
    hkRefPtr<hkcdPlanarCsgOperand> m_result[2];   // 0x20
};


typedef hkcdPlanarSolid::NodeId NodeId;
typedef hkcdPlanarSolid::Node Node;
typedef hkcdPlanarSolid::NodeTypes NodeType;
typedef hkcdPlanarGeometryBooleanUtil::Operation Operation;
typedef hkcdPlanarSolid::PlaneId PlaneId;
typedef hkcdConvexCellsCollection::CellId CellId;
typedef hkcdConvexCellsCollection::Cell Cell;
typedef hkcdPlanarCsgOperand CsgOperand;
typedef hkcdBspBooleanImpl::StackEntry StackEntry;
// 2014 SDK hkcdPlanarCsgOperand.inl:88-92
__forceinline void hkcdPlanarCsgOperand::setRegions(hkcdConvexCellsTree3D* regions)
{
    m_regions = regions;
}
void hkcdBspBooleanImpl_initializeStackWithLeavesForDualOp(hkcdBspBooleanImpl* self, hkcdPlanarCsgOperand* result, hkcdPlanarCsgOperand* dualResult, hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> treeBRootNodeId, hkArray<hkcdBspBooleanImpl::StackEntry,hkContainerHeapAllocator>& stack);   // hkcdBspBooleanImpl::initializeStackWithLeavesForDualOp, 0x141fec3a0 (this passed first)

// body: PDB line map (csg/hkcdplanargeometrybooleanutil.cpp:191-)
void hkcdBspBooleanImpl::doMerge(const CsgOperand* operandToMergeWith, Operation op, CsgOperand* result, CsgOperand* dualResult)
{
    hkArray<StackEntry,hkContainerHeapAllocator> stack;
    const NodeType flipLabel[] = { hkcdPlanarSolid::NODE_TYPE_INTERNAL, hkcdPlanarSolid::NODE_TYPE_OUT,
                                   hkcdPlanarSolid::NODE_TYPE_IN, hkcdPlanarSolid::NODE_TYPE_UNKNOWN };

    hkcdPlanarSolid* solids[2] = { 0, 0 };
    hkcdConvexCellsTree3D* regions[2] = { 0, 0 };
    if (result)     { solids[0] = result->accessSolid();     regions[0] = result->accessRegions(); }
    if (dualResult) { solids[1] = dualResult->accessSolid(); regions[1] = dualResult->accessRegions(); }

    const hkcdPlanarSolid* treeToMergeWith = operandToMergeWith->getSolid();
    hkcdBspBooleanImpl_initializeStackWithLeavesForDualOp(this, result, dualResult, treeToMergeWith->getRootNodeId(), stack);

    while (stack.getSize())
    {
        const StackEntry entry = stack[0];
        stack.removeAt(0);
        NodeId nodeResId[2];
        nodeResId[0] = entry.getNodeIdA();
        nodeResId[1] = entry.getNodeIdB();
        NodeId nodeToMergeId = entry.getParentNodeIdA();
        const Node& nodeToMerge = treeToMergeWith->getNode(nodeToMergeId);

        bool resEnable[2];
        for (int r = 0; r < 2; r++)
        {
            resEnable[r] = false;
            NodeId nodeRId = nodeResId[r];
            if (!solids[r] || !nodeRId.isValid())
            {
                continue;
            }

            Node& nodeRes = solids[r]->accessNode(nodeRId);
            const CellId regionId = CellId(nodeRes.m_data);
            if (!regionId.isValid())
            {
                nodeRes.m_typeAndFlags = hkcdPlanarSolid::NODE_TYPE_UNKNOWN;
                continue;
            }

            NodeType labels[2];
            labels[0] = solids[r]->getNodeLabel(nodeRId);
            labels[1] = treeToMergeWith->getNodeLabel(nodeToMergeId);

            if (labels[0] == hkcdPlanarSolid::NODE_TYPE_IN || labels[0] == hkcdPlanarSolid::NODE_TYPE_OUT)
            {
                const NodeType In_op_B = eval(hkcdPlanarSolid::NODE_TYPE_IN, op, labels[0]);
                const NodeType Out_op_B = eval(hkcdPlanarSolid::NODE_TYPE_OUT, op, labels[0]);
                if (In_op_B == Out_op_B)
                {
                    continue;
                }
            }

            if (labels[1] == hkcdPlanarSolid::NODE_TYPE_IN || labels[1] == hkcdPlanarSolid::NODE_TYPE_OUT)
            {
                nodeRes.m_typeAndFlags = (r == 0 || m_swapInputTrees) ? labels[1] : flipLabel[labels[1]];
                if (regions[r])
                {
                    Cell& cell = regions[r]->accessCell(regionId);
                    cell.setLabel((nodeRes.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_IN) ? hkcdConvexCellsCollection::CELL_SOLID : hkcdConvexCellsCollection::CELL_EMPTY);
                    cell.setLeaf(true);
                }
                continue;
            }

            resEnable[r] = true;
        }

        if (!resEnable[0] && !resEnable[1]) continue;

        const PlaneId splitPlaneId = nodeToMerge.m_planeId;

        CellId insideRegionId, outsideRegionId;
        for (int r = 0; r <= 1; r++)
        {
            if (!resEnable[r]) continue;

            NodeId nodeRId = nodeResId[r];
            Node& nodeRes = solids[r]->accessNode(nodeRId);
            const CellId regionId = CellId(nodeRes.m_data);

            if (regions[r])
            {
                regions[r]->splitCell(solids[r], regionId, splitPlaneId, insideRegionId, outsideRegionId);
            }

            nodeRes.m_planeId = splitPlaneId;
            nodeRes.m_typeAndFlags = hkcdPlanarSolid::NODE_TYPE_INTERNAL;

            {
                NodeId newChildId0 = NodeId::invalid();
                newChildId0 = solids[r]->createNode(PlaneId::invalid(), NodeId::invalid(), NodeId::invalid());
                Node& node0 = solids[r]->accessNode(newChildId0);
                node0.m_parent = nodeRId;
                node0.m_data = insideRegionId.valueUnchecked();
                if (insideRegionId.isValid() && regions[r]) regions[r]->accessCells()->accessCell(insideRegionId).setUserData(newChildId0.value());
                node0.m_typeAndFlags = hkcdPlanarSolid::NODE_TYPE_UNKNOWN;

                NodeId newChildId1 = NodeId::invalid();
                newChildId1 = solids[r]->createNode(PlaneId::invalid(), NodeId::invalid(), NodeId::invalid());
                Node& node1 = solids[r]->accessNode(newChildId1);
                node1.m_parent = nodeRId;
                node1.m_data = outsideRegionId.valueUnchecked();
                if (outsideRegionId.isValid() && regions[r]) regions[r]->accessCells()->accessCell(outsideRegionId).setUserData(newChildId1.value());
                node1.m_typeAndFlags = hkcdPlanarSolid::NODE_TYPE_UNKNOWN;

                Node& node = solids[r]->accessNode(nodeRId);
                node.setChildId(0, newChildId0);
                node.setChildId(1, newChildId1);
            }
        }

        StackEntry* se = stack.expandBy(2);
        se[0].set(resEnable[0] ? solids[0]->getNode(nodeResId[0]).m_left : NodeId::invalid(),
                  resEnable[1] ? solids[1]->getNode(nodeResId[1]).m_left : NodeId::invalid(), nodeToMerge.m_left,
                  NodeId(0), 0, 0, 0, 0, CellId::invalid());
        se[1].set(resEnable[0] ? solids[0]->getNode(nodeResId[0]).m_right : NodeId::invalid(),
                  resEnable[1] ? solids[1]->getNode(nodeResId[1]).m_right : NodeId::invalid(), nodeToMerge.m_right,
                  NodeId(0), 0, 0, 0, 0, CellId::invalid());
    }

    if (!m_swapInputTrees && result && dualResult)
    {
        hkcdConvexCellsTree3D* clone = new hkcdConvexCellsTree3D(*regions[0]);
        dualResult->setRegions(clone);
        clone->relabelCellsFromSolid(solids[1]);
        clone->removeReference();
    }
}
