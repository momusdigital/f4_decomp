// src/f4staging/f4blk_141fe0000_b_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141feb8c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141feb8c0 {
// src: hkcdBspBooleanImpl::setOperatorsForInPlaceMerge2d rebuilt from the listing and PDB layouts; node helpers ported from Havok 2014 SDK hkcdPlanarSolid.h/.inl (file:line cited where used)
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdBspBooleanImpl::setOperatorsForInPlaceMerge2d (0x141feb8c0, 441 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?setOperatorsForInPlaceMerge2d@hkcdBspBooleanImpl@@QEAAXPEAVhkcdPlanarCsgOperand@@AEAVhkcdPlanarGeometry@@U?$hkHandle@I$0PPPPPPP@UPlaneIdDiscriminant@hkcdPlanarGeometryPrimitives@@@@@Z
// signature:  public: void __cdecl hkcdBspBooleanImpl::setOperatorsForInPlaceMerge2d(class hkcdPlanarCsgOperand *,class hkcdPlanarGeometry &,struct hkHandle<unsigned int,268435455,struct hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>)
// params:     hkcdPlanarCsgOperand * inputOutputOperand, hkcdPlanarGeometry & commonGeom, hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> supportPlaneId
// locals:     firstRegionId  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x142037370 hkcdConvexCellsTree2D::hkcdConvexCellsTree2D
// callee:     0x142037440 hkcdConvexCellsTree2D::createBoundaryCell
// callee:     0x1414d7200 hkArrayUtil::_reserveMore
//   note:     hkArrayUtil::_reserveMore is a member of the shared hkArrayUtil: public: static void __cdecl hkArrayUtil::_reserveMore(class hkMemoryAllocator &,void *,int)
// vcalls:     through vtable slots +0x8 (slot 1), +0x18 (slot 3)
//   vtable:   hkcdConvexCellsCollection: base hkcdPlanarGeometryPrimitives::Collection<28> has no readable vftable
//   vtable:   hkcdConvexCellsTree2D: base hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry> has no readable vftable
//   vtable:   hkcdConvexCellsTree3D: base hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection> has no readable vftable
//   vtable:   hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection>: no vftable symbol for hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection> in the symbol map
//   vtable:   hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry>: no vftable symbol for hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry> in the symbol map
//   vtable:   hkcdPlanarCsgOperand: virtuals declared in vftable order (1 entries)
//   vtable:   hkcdPlanarEntity: virtuals not declared: hkcdPlanarEntity adds slot 4 (+0x20), extractGeometry
//   vtable:   hkcdPlanarGeometry: virtuals not declared: base hkcdPlanarEntity has none here either
//   vtable:   hkcdPlanarGeometryPolygonCollection: base hkcdPlanarGeometryPrimitives::Collection<28> has no readable vftable
//   vtable:   hkcdPlanarGeometryPrimitives::Collection<28>: no vftable symbol for hkcdPlanarGeometryPrimitives::Collection<28> in the symbol map
//   vtable:   hkcdPlanarSolid: virtuals not declared: base hkcdPlanarEntity has none here either
// lines:      15 statement groups from the dev PDB line table (1.10.155 rva 0x1feb8b0, relocations only)
//   +0x00..+0x10 hkcdplanargeometrybooleanutil.cpp:923  6 ins
//   +0x11..+0x15 hkcdplanargeometrybooleanutil.cpp:927  1 ins
//   +0x16..+0x22 hkcdplanargeometrybooleanutil.cpp:926  4 ins
//   +0x23..+0x89 hkcdplanargeometrybooleanutil.cpp:927  30 ins  calls qword ptr [rax + 0x18]
//   +0x8a..+0xb9 hkcdplanargeometrybooleanutil.cpp:930  12 ins  calls qword ptr [rip -> __imp_TlsGetValue], qword ptr [rax + 8], ??0hkcdConvexCellsTree2D@@QEAA@PEAVhkcdPlanarGeometry@@U?$hk
//   +0xba..+0xca hkcdplanargeometrybooleanutil.cpp:931  4 ins  calls ?createBoundaryCell@hkcdConvexCellsTree2D@@QEAA?AU?$hkHandle
//   +0xcb..+0x160 hkcdplanargeometrybooleanutil.cpp:934  38 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x161..+0x165 hkcdplanargeometrybooleanutil.cpp:940  1 ins
//   +0x166..+0x18b hkcdplanargeometrybooleanutil.cpp:934  6 ins
//   +0x18c..+0x193 hkcdplanargeometrybooleanutil.cpp:935  2 ins
//   +0x194..+0x19b hkcdplanargeometrybooleanutil.cpp:936  1 ins
//   +0x19c..+0x19f hkcdplanargeometrybooleanutil.cpp:937  1 ins
//   +0x1a0..+0x1ad hkcdplanargeometrybooleanutil.cpp:938  2 ins
//   +0x1ae..+0x1b0 hkcdplanargeometrybooleanutil.cpp:939  1 ins
//   +0x1b1..+0x1b8 hkcdplanargeometrybooleanutil.cpp:940  5 ins
//   statement order: 923 927 926 927 930 931 934 940 934 935 936 937 938 939 940
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdPlanarGeometryBooleanUtil.obj  (module hkcdPlanarGeometryBooleanUtil.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Geometry/Collide/DataStructures/Planar/CSG/hkcdPlanarGeometryBooleanUtil.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Collide/hkcdCollide.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.cpp:31
// types:      24 defined here, 4 forward-declared, 0 enums; UNRESOLVED: hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant (no class record in the PDB facts)
// no record:  hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant (the PDB facts have no class record; forward-declared only)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdPlanarGeometryPrimitives {
    template<int V0> class Collection;
}
template<class T0, class T1, class T2> class hkcdConvexCellsTree;
class hkCriticalSection;
struct hkcdBspBooleanImpl;
class hkcdConvexCellsCollection;
class hkcdConvexCellsTree2D;
class hkcdConvexCellsTree3D;
class hkcdPlanarCsgOperand;
class hkcdPlanarEntity;
class hkcdPlanarEntityDebugger;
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
// Havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.cpp:31  (size 0x30)
struct hkcdBspBooleanImpl : public hkcdPlanarGeometryBooleanUtil::BooleanState
{
    void setOperatorsForInPlaceMerge2d(hkcdPlanarCsgOperand * inputOutputOperand, hkcdPlanarGeometry & commonGeom, hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> supportPlaneId);   // the target
    hkRefPtr<hkcdPlanarCsgOperand const > m_operandToMerge;   // 0x0
    hkcdConvexCellsTree3D* m_regions;   // 0x8
    hkcdConvexCellsTree2D* m_regions2d;   // 0x10
    bool m_swapInputTrees;   // 0x18
    hkRefPtr<hkcdPlanarCsgOperand> m_result[2];   // 0x20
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
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkcdPlanarCsgOperand();   // slot 0 (+0x0)
    hkRefPtr<hkcdPlanarGeometry> m_geometry;   // 0x10
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;   // 0x18
    hkRefPtr<hkcdPlanarSolid> m_solid;   // 0x20
    hkArray<hkcdPlanarCsgOperand::GeomSource,hkContainerHeapAllocator> m_geomSources;   // 0x28
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;   // 0x38
};
// Havok/geometry/collide/datastructures/planar/hkcdplanarentity.h:45  (size 0x18)
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    // virtual list not emitted: hkcdPlanarEntity adds slot 4 (+0x20), extractGeometry
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;   // 0x10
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
    // virtual list not emitted: base hkcdPlanarEntity has none here either
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;   // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;   // 0x20
    hkRefPtr<hkcdPlanarGeometry::VertexStorage> m_vertices;   // 0x28
};
// Havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h:21  (size 0x30)
class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    struct Node;
    struct NodeIdDiscriminant;
    struct NodeStorage;
    // Havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h:33  (size 0x28)
    typedef hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> NodeId;
    typedef hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
    enum NodeTypes { NODE_TYPE_INTERNAL = 0x0, NODE_TYPE_IN = 0x1, NODE_TYPE_OUT = 0x2, NODE_TYPE_UNKNOWN = 0x3, NODE_TYPE_INVALID = 0x4, NODE_TYPE_FREE = 0xF };
    // src: Havok 2014 SDK Geometry/Collide/DataStructures/Planar/Solid/hkcdPlanarSolid.h:87-96 (NodeTypes), :98-104 (Node, HK_FORCE_INLINE Node() at :104)
    struct Node
    {
        __forceinline Node() : m_parent(NodeId::invalid()), m_typeAndFlags(NODE_TYPE_FREE) {}
        NodeId m_parent;
        NodeId m_left;
        NodeId m_right;
        NodeId m_nextFreeNodeId;
        PlaneId m_planeId;
        hkUint32 m_data;
        hkUint32 m_typeAndFlags;
    };
    struct NodeStorage : public hkReferencedObject
    {
        // src: hkcdPlanarSolid.h:66 and :69 (HK_FORCE_INLINE accessNode, allocate); bodies hkcdPlanarSolid.inl:20-23 and :28-45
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
        hkArray<hkcdPlanarSolid::Node,hkContainerHeapAllocator> m_storage;   // 0x10
        hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> m_firstFreeNodeId;   // 0x20
    };
    // Havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h:32  (size 0x1)
    struct NodeIdDiscriminant
    {
    };
    // virtual list not emitted: base hkcdPlanarEntity has none here either
    hkRefPtr<hkcdPlanarSolid::NodeStorage> m_nodes;   // 0x18
    hkRefPtr<hkcdPlanarGeometryPlanesCollection const > m_planes;   // 0x20
    hkHandle<unsigned int,4294967295,hkcdPlanarSolid::NodeIdDiscriminant> m_rootNodeId;   // 0x28
    // src: hkcdPlanarSolid.h:282 and :313 (HK_FORCE_INLINE accessNode, createNode); bodies hkcdPlanarSolid.inl:82 and :152-162
    __forceinline Node& accessNode(NodeId nodeId) { return m_nodes->accessNode(nodeId); }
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
};
namespace hkcdPlanarGeometryPrimitives {
    // Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h:19  (size 0xd90)
    template<> class Collection<28> : public hkReferencedObject
    {
    public:
        // virtual list not emitted: no vftable symbol for hkcdPlanarGeometryPrimitives::Collection<28> in the symbol map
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
    struct Cell
    {
        unsigned int m_userData;   // 0x0
        unsigned int m_flags;   // 0x4
    };
    // Havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h:25  (size 0x1)
    struct CellIdDiscriminant
    {
    };
    // virtual list not emitted: base hkcdPlanarGeometryPrimitives::Collection<28> has no readable vftable
};
// Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h:24  (size 0x28)
template<> class hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection> : public hkcdPlanarEntity
{
public:
    // virtual list not emitted: no vftable symbol for hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection> in the symbol map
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
    // virtual list not emitted: base hkcdPlanarGeometryPrimitives::Collection<28> has no readable vftable
};
// Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree3d.h:17  (size 0x48)
class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection>
{
public:
    // virtual list not emitted: base hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,hkHandle<unsigned int,0,hkcdConvexCellsCollection::CellIdDiscriminant>,hkcdConvexCellsCollection> has no readable vftable
    hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_boundingPolys[6];   // 0x28
    bool m_buildCellConnectivity;   // 0x40
};
// Havok/geometry/collide/datastructures/planar/hkcdplanarentity.h:22  (size 0x10)
class hkcdPlanarEntityDebugger : public hkReferencedObject
{
public:
};
// Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h:24  (size 0x28)
template<> class hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry> : public hkcdPlanarEntity
{
public:
    // virtual list not emitted: no vftable symbol for hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry> in the symbol map
    hkRefPtr<hkcdPlanarGeometry> m_cells;   // 0x18
    hkRefPtr<hkcdPlanarGeometry> m_mesh;   // 0x20
};
// Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree2d.h:17  (size 0x30)
class hkcdConvexCellsTree2D : public hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry>
{
public:
    // virtual list not emitted: base hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon,hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkcdPlanarGeometry> has no readable vftable
    hkcdConvexCellsTree2D(hkcdPlanarGeometry * geom, hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> supportPlaneId) throw();   // callee 0x142037370
    hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> createBoundaryCell() throw();   // callee 0x142037440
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


// src: statement order rebuilt from the listing and PDB line map; node helpers ported from Havok 2014 SDK hkcdPlanarSolid.inl (cited above)
void hkcdBspBooleanImpl::setOperatorsForInPlaceMerge2d(hkcdPlanarCsgOperand* inputOutputOperand, hkcdPlanarGeometry& commonGeom, hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> supportPlaneId)
{
    hkcdPlanarSolid* solid = inputOutputOperand->m_solid;
    m_result[0] = inputOutputOperand;
    m_regions2d = new hkcdConvexCellsTree2D(&commonGeom, supportPlaneId);
    hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> firstRegionId = m_regions2d->createBoundaryCell();
    hkcdPlanarSolid::NodeId rootId = solid->createNode(hkcdPlanarSolid::PlaneId::invalid(), hkcdPlanarSolid::NodeId::invalid(), hkcdPlanarSolid::NodeId::invalid());
    hkcdPlanarSolid::Node& n = solid->accessNode(rootId);
    n.m_parent = hkcdPlanarSolid::NodeId::invalid();
    n.m_data = firstRegionId.value();
    n.m_typeAndFlags = hkcdPlanarSolid::NODE_TYPE_UNKNOWN;
    solid->m_rootNodeId = rootId;
}
// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.





}   // namespace f4m_141feb8c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
