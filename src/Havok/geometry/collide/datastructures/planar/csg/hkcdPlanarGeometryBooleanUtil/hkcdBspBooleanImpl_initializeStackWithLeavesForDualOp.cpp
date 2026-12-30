// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdBspBooleanImpl::initializeStackWithLeavesForDualOp (0x141fec3a0, 838 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?initializeStackWithLeavesForDualOp@hkcdBspBooleanImpl@@IEAAXPEAVhkcdPlanarCsgOperand@@0U?$hkHandle@I$0PPPPPPPP@UNodeIdDiscriminant@hkcdPlanarSolid@@@@AEAV?$hkArray@UStackEntry@hkcdBspBooleanImpl@@UhkContainerHeapAllocator@@@@@Z
// signature:  protected: void __cdecl hkcdBspBooleanImpl::initializeStackWithLeavesForDualOp(class hkcdPlanarCsgOperand *,class hkcdPlanarCsgOperand *,struct hkHandle<unsigned int,4294967295,struct hkcdPlanarSolid::NodeIdDiscriminant>,class hkArray<struct hkcdBspBooleanImpl::StackEntry,struct hkContainerHeapAllocator> &)
// params:     hkcdPlanarCsgOperand * result, hkcdPlanarCsgOperand * dualResult, hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> treeBRootNodeId, hkArray<hkcdBspBooleanImpl::StackEntry,hkContainerHeapAllocator> & stack
// locals:     flipLabel  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1414d7200 hkArrayUtil::_reserveMore
//   note:     hkArrayUtil::_reserveMore is a member of the shared hkArrayUtil: public: static void __cdecl hkArrayUtil::_reserveMore(class hkMemoryAllocator &,void *,int)
// lines:      36 statement groups from the dev PDB line table (1.10.155 rva 0x1fec390, relocations only)
//   +0x00..+0x1d hkcdplanargeometrybooleanutil.cpp:342  12 ins
//   +0x1e..+0x20 hkcdplanargeometrybooleanutil.cpp:343  1 ins
//   +0x21..+0x3f hkcdplanargeometrybooleanutil.cpp:344  6 ins
//   +0x40..+0x45 hkcdplanargeometrybooleanutil.cpp:346  2 ins
//   +0x46..+0x49 hkcdplanargeometrybooleanutil.cpp:347  1 ins
//   +0x4a..+0x52 hkcdplanargeometrybooleanutil.cpp:348  3 ins
//   +0x53..+0x64 hkcdplanargeometrybooleanutil.cpp:349  5 ins
//   +0x65..+0x80 hkcdplanargeometrybooleanutil.cpp:354  10 ins
//   +0x81..+0xc1 hkcdplanargeometrybooleanutil.cpp:359  14 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0xc2..+0xc4 hkcdplanargeometrybooleanutil.cpp:365  1 ins
//   +0xc5..+0xd5 hkcdplanargeometrybooleanutil.cpp:359  5 ins
//   +0xd6..+0xff hkcdplanargeometrybooleanutil.cpp:360  7 ins
//   +0x100..+0x102 hkcdplanargeometrybooleanutil.cpp:368  1 ins
//   +0x103..+0x106 hkcdplanargeometrybooleanutil.cpp:370  1 ins
//   +0x107..+0x10b hkcdplanargeometrybooleanutil.cpp:371  1 ins
//   +0x10c..+0x10f hkcdplanargeometrybooleanutil.cpp:368  1 ins
//   +0x110..+0x12c hkcdplanargeometrybooleanutil.cpp:373  9 ins
//   +0x12d..+0x136 hkcdplanargeometrybooleanutil.cpp:375  2 ins
//   +0x137..+0x16f hkcdplanargeometrybooleanutil.cpp:378  14 ins
//   +0x170..+0x1b4 hkcdplanargeometrybooleanutil.cpp:381  16 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x1b5..+0x211 hkcdplanargeometrybooleanutil.cpp:384  24 ins
//   +0x212..+0x254 hkcdplanargeometrybooleanutil.cpp:387  16 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x255..+0x296 hkcdplanargeometrybooleanutil.cpp:390  19 ins
//   +0x297..+0x29e hkcdplanargeometrybooleanutil.cpp:394  2 ins
//   +0x29f..+0x2b9 hkcdplanargeometrybooleanutil.cpp:390  5 ins
//   +0x2ba..+0x2bb hkcdplanargeometrybooleanutil.cpp:394  1 ins
//   +0x2bc..+0x2c7 hkcdplanargeometrybooleanutil.cpp:397  4 ins
//   +0x2c8..+0x2d6 hkcdplanargeometrybooleanutil.cpp:399  4 ins
//   +0x2d7..+0x2e1 hkcdplanargeometrybooleanutil.cpp:400  4 ins
//   +0x2e2..+0x2e8 hkcdplanargeometrybooleanutil.cpp:402  2 ins
//   +0x2e9..+0x2f0 hkcdplanargeometrybooleanutil.cpp:404  3 ins
//   +0x2f1..+0x301 hkcdplanargeometrybooleanutil.cpp:406  4 ins
//   +0x302..+0x31e hkcdplanargeometrybooleanutil.cpp:408  11 ins
//   +0x31f..+0x324 hkcdplanargeometrybooleanutil.cpp:413  2 ins
//   +0x325..+0x32d hkcdplanargeometrybooleanutil.cpp:366  2 ins
//   +0x32e..+0x345 hkcdplanargeometrybooleanutil.cpp:416  10 ins
//   statement order: 342 343 344 346 347 348 349 354 359 365 359 360 368 370 371 368 373 375 378 381 384 387 390 394 390 394 397 399 400 402 404 406 408 413 366 416
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdPlanarGeometryBooleanUtil.obj  (module hkcdPlanarGeometryBooleanUtil.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Geometry/Collide/DataStructures/Planar/CSG/hkcdPlanarGeometryBooleanUtil.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Collide/hkcdCollide.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.cpp:31
// types:      25 defined here, 4 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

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
        NodeId m_parent;
        NodeId m_left;
        NodeId m_right;
        NodeId m_nextFreeNodeId;
        hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> m_planeId;
        unsigned int m_data;
        unsigned int m_typeAndFlags;
    };
    struct NodeStorage;
    // Havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h:33  (size 0x28)
    struct NodeStorage : public hkReferencedObject
    {
        hkArray<hkcdPlanarSolid::Node,hkContainerHeapAllocator> m_storage;   // 0x10
        hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> m_firstFreeNodeId;   // 0x20
        __forceinline const Node& getNode(NodeId nodeId) const { return m_storage[nodeId.value()]; }
        __forceinline Node& accessNode(NodeId nodeId) { return m_storage[nodeId.value()]; }
    };
    // Havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h:32  (size 0x1)
    struct NodeIdDiscriminant
    {
    };
    __forceinline const Node& getNode(NodeId nodeId) const { return m_nodes->getNode(nodeId); }
    __forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }
    __forceinline const NodeId getRootNodeId() const { return m_rootNodeId; }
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
    __forceinline hkcdConvexCellsTree3D* accessRegions() { return m_regions; }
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
    };
}
// Havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h:18  (size 0xd90)
class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct Cell;
    struct CellIdDiscriminant;
    // Havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h:56  (size 0x8)
    enum { CELL_EMPTY_BIT = 0, CELL_SOLID_BIT = 1, CELL_EMPTY_MASK = (1 << CELL_EMPTY_BIT), CELL_SOLID_MASK = (1 << CELL_SOLID_BIT) };
    struct Cell
    {
        __forceinline int isSolid() const { return (m_flags & CELL_SOLID_MASK); }
        __forceinline void setEmpty() { m_flags &= ~CELL_SOLID_MASK; m_flags |= CELL_EMPTY_MASK; }
        __forceinline void setSolid() { m_flags &= ~CELL_EMPTY_MASK; m_flags |= CELL_SOLID_MASK; }
        unsigned int m_userData;   // 0x0
        unsigned int m_flags;   // 0x4
    };
    struct CellIdDiscriminant
    {
    };
    typedef hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant> CellId;
    __forceinline Cell& accessCell(CellId cellId) { return *reinterpret_cast<Cell*>(&m_storage[cellId.value()]); }
};
// Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h:24  (size 0x28)
template<> class hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection> : public hkcdPlanarEntity
{
public:
    hkRefPtr<hkcdConvexCellsCollection> m_cells;   // 0x18
    hkRefPtr<hkcdPlanarGeometry> m_mesh;   // 0x20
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
// Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree3d.h:17  (size 0x48)
class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection>
{
public:
    typedef hkcdConvexCellsCollection::Cell Cell;
    typedef hkcdConvexCellsCollection::CellId CellId;
    __forceinline Cell& accessCell(CellId cellId) { return m_cells->accessCell(cellId); }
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
    hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> m_supportPlaneId;   // 0x28
};
// Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h:21  (size 0x40)
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    hkVector4f m_offsetAndScale;   // 0x10
    hkArray<hkcdPlanarGeometryPrimitives::Plane,hkContainerHeapAllocator> m_planes;   // 0x20
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;   // 0x30
    hkCriticalSection* m_criticalAccess;   // 0x38
};

// Havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.cpp:31  (size 0x30)
struct hkcdBspBooleanImpl : public hkcdPlanarGeometryBooleanUtil::BooleanState
{
    struct StackEntry;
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
        unsigned int m_nodeIdA;   // 0x0
        unsigned int m_nodeIdB;   // 0x4
        unsigned int m_parentNodeIdA;   // 0x8
        unsigned int m_parentNodeIdB;   // 0xc
        unsigned int m_regionId;   // 0x10
        unsigned int m_flags;   // 0x14
    };
protected:
    void initializeStackWithLeavesForDualOp(hkcdPlanarCsgOperand * result, hkcdPlanarCsgOperand * dualResult, hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> treeBRootNodeId, hkArray<hkcdBspBooleanImpl::StackEntry,hkContainerHeapAllocator> & stack);   // the target
public:
    hkRefPtr<hkcdPlanarCsgOperand const > m_operandToMerge;   // 0x0
    hkcdConvexCellsTree3D* m_regions;   // 0x8
    hkcdConvexCellsTree2D* m_regions2d;   // 0x10
    bool m_swapInputTrees;   // 0x18
    hkRefPtr<hkcdPlanarCsgOperand> m_result[2];   // 0x20
};

// src: accessor/inline shapes from Havok 2014.1 SDK hkcdPlanarSolid.h/.inl, hkcdPlanarCsgOperand.inl:60-90,
// hkConvexCellsCollection.h/.inl, hkcdConvexCellsTree3D.inl:13; body from the PDB line map (csg/hkcdplanargeometrybooleanutil.cpp:342-416)
typedef hkcdPlanarSolid::NodeId NodeId;
typedef hkcdPlanarSolid::Node Node;
typedef hkcdPlanarSolid::NodeTypes NodeType;
typedef hkcdConvexCellsCollection::CellId CellId;
typedef hkcdConvexCellsCollection::Cell Cell;
typedef hkcdPlanarCsgOperand CsgOperand;
typedef hkcdBspBooleanImpl::StackEntry StackEntry;

void hkcdBspBooleanImpl::initializeStackWithLeavesForDualOp(hkcdPlanarCsgOperand* result, hkcdPlanarCsgOperand* dualResult, hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> treeBRootNodeId, hkArray<hkcdBspBooleanImpl::StackEntry,hkContainerHeapAllocator>& stack)
{
    const NodeType flipLabel[] = { hkcdPlanarSolid::NODE_TYPE_INTERNAL, hkcdPlanarSolid::NODE_TYPE_OUT,
                                   hkcdPlanarSolid::NODE_TYPE_IN, hkcdPlanarSolid::NODE_TYPE_UNKNOWN };

    hkcdPlanarSolid* solids[2] = { 0, 0 };
    hkcdConvexCellsTree3D* regions[2] = { 0, 0 };
    if (result)     { solids[0] = result->accessSolid();     regions[0] = result->accessRegions(); }
    if (dualResult) { solids[1] = dualResult->accessSolid(); regions[1] = dualResult->accessRegions(); }

    NodeId nodeId[2];
    for (int r = 0; r < 2; r++)
    {
        nodeId[r] = (solids[r]) ? solids[r]->getRootNodeId() : NodeId::invalid();
    }

    {
        StackEntry& entry = stack.expandOne();
        entry.set(nodeId[0], nodeId[1], treeBRootNodeId, NodeId::invalid(), 0, 0, 1, 1, CellId::invalid());
    }

    int head = 1;
    int queue = 0;
    while (queue < head)
    {
        const StackEntry& entry = stack[queue];

        nodeId[0] = entry.getNodeIdA();
        nodeId[1] = entry.getNodeIdB();
        const Node& node = (nodeId[0].isValid()) ? solids[0]->getNode(nodeId[0]) : solids[1]->getNode(nodeId[1]);

        if (node.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_INTERNAL)
        {
            stack.removeAt(queue);

            StackEntry& leftEntry = stack.expandOne();
            leftEntry.set((nodeId[0].isValid()) ? solids[0]->getNode(nodeId[0]).m_left : nodeId[0],
                          (nodeId[1].isValid()) ? solids[1]->getNode(nodeId[1]).m_left : nodeId[1],
                          treeBRootNodeId, NodeId::invalid(), 0, 0, 0, 0, CellId::invalid());

            StackEntry& rightEntry = stack.expandOne();
            rightEntry.set((nodeId[0].isValid()) ? solids[0]->getNode(nodeId[0]).m_right : nodeId[0],
                           (nodeId[1].isValid()) ? solids[1]->getNode(nodeId[1]).m_right : nodeId[1],
                           treeBRootNodeId, NodeId::invalid(), 0, 0, 0, 0, CellId::invalid());

            head++;
        }
        else
        {
            if (m_swapInputTrees && nodeId[1].isValid())
            {
                Node& nodeToFlip = solids[1]->accessNode(nodeId[1]);
                if (nodeToFlip.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_IN || nodeToFlip.m_typeAndFlags == hkcdPlanarSolid::NODE_TYPE_OUT)
                {
                    nodeToFlip.m_typeAndFlags = flipLabel[nodeToFlip.m_typeAndFlags];
                    const CellId cellToFlipId = CellId(nodeToFlip.m_data);
                    if (cellToFlipId.isValid())
                    {
                        Cell& cellToFlip = regions[1]->accessCell(CellId(nodeToFlip.m_data));
                        bool isSolid = cellToFlip.isSolid() != 0;
                        if (isSolid) cellToFlip.setEmpty(); else cellToFlip.setSolid();
                    }
                }
            }

            queue++;
        }
    }
}

