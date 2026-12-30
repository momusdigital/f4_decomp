// Functions of Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <algorithm>
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "shared/HashSlot.h"
#include "shared/HkReferencedObject.h"
#include "havok_base.h"
#include "fields/hkcdBspBooleanImpl.h"
#include "types/hkcdPlanarSolid.h"
#include "types/hkcdPlanarCsgOperand.h"
#include "types/hkCriticalSection.h"
#include "types/hkcdPlanarEntity.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarGeometry.h"

// @f4 0x141fe97b0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:2300
extern "C" const volatile __m128i xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f;
extern "C" const volatile __m128i xmm_33333333333333333333333333333333;
extern "C" const volatile __m128i xmm_55555555555555555555555555555555;

int hkMath_countBitsSet_hkcdPlanarGeometryBooleanUtil(unsigned int value) {
    __m128i m55 = _mm_load_si128((const __m128i*)&xmm_55555555555555555555555555555555);
    __m128i m33 = _mm_load_si128((const __m128i*)&xmm_33333333333333333333333333333333);
    __m128i m0f = _mm_load_si128((const __m128i*)&xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f);
    __m128i x = _mm_cvtsi32_si128((int)value);
    __m128i y = x;
    x = _mm_and_si128(x, m55);
    y = _mm_srli_epi16(y, 1);
    y = _mm_and_si128(y, m55);
    y = _mm_add_epi8(y, x);
    x = y;
    y = _mm_and_si128(y, m33);
    x = _mm_srli_epi16(x, 2);
    x = _mm_and_si128(x, m33);
    x = _mm_add_epi8(x, y);
    __m128i z = x;
    z = _mm_srli_epi16(z, 4);
    z = _mm_add_epi8(z, x);
    z = _mm_and_si128(z, m0f);
    __m128i zero = _mm_setzero_si128();
    z = _mm_sad_epu8(z, zero);
    x = _mm_shuffle_epi32(z, 0x4e);
    x = _mm_add_epi32(x, z);
    return _mm_cvtsi128_si32(x);
}

// @f4 0x141fe98e0  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil.cpp:956
namespace ns_hkcdPlanarGeometryBooleanUtil_mergeInPlace {
// src: PC_PDB_2019 0x141fe98e0

class hkcdConvexCellsTree3D
{
};


class hkcdPlanarGeometryBooleanUtil
{
public:
    enum Operation
    {
        OPERATION_NONE = 0
    };

    struct BooleanState;

    static void mergeInPlace(BooleanState* bState, hkcdPlanarCsgOperand const* operandToMergeWith,
                             Operation op, bool collapse);
};

// The boolean implementation: the tree-typed merge runs on the state object itself.
class hkcdBspBooleanImpl
{
protected:
    friend class hkcdPlanarGeometryBooleanUtil;

    template <class T>
    void mergeInPlace(T* pCellsTree, hkcdPlanarCsgOperand const* operand,
                      hkcdPlanarGeometryBooleanUtil::Operation op, bool collapse);
};

struct hkcdPlanarGeometryBooleanUtil::BooleanState : public hkcdBspBooleanImpl
{
    uint8_t m_reserved[8];
    hkcdConvexCellsTree3D* m_pCellsTree;
};

// src: PC_PDB_2019 0x141fe98e0
void hkcdPlanarGeometryBooleanUtil::mergeInPlace(BooleanState* bState,
                                                hkcdPlanarCsgOperand const* operandToMergeWith,
                                                Operation op, bool collapse)
{
    bState->mergeInPlace<hkcdConvexCellsTree3D>(bState->m_pCellsTree, operandToMergeWith, op, collapse);
}
}   // namespace ns_hkcdPlanarGeometryBooleanUtil_mergeInPlace

// @f4 0x141fe9910  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil.cpp:965
namespace ns_hkcdPlanarGeometryBooleanUtil_finalizeInPlaceMerge {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkcdBspBooleanImpl_finalizeInPlaceMerge(void);
extern void hkcdBspBooleanImpl_dtor(uint64_t);

void hkcdPlanarGeometryBooleanUtil_finalizeInPlaceMerge(int64_t bState)
{
  int64_t value1;

  hkcdBspBooleanImpl_finalizeInPlaceMerge();
  if (bState == 0) {
    return;
  }
  hkcdBspBooleanImpl_dtor((uint64_t)(bState));
  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(bState), (uint64_t)(0x30));
  return;
}
}   // namespace ns_hkcdPlanarGeometryBooleanUtil_finalizeInPlaceMerge

// @f4 0x141feb810  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil.cpp:699
namespace ns_hkcdBspBooleanImpl_finalizeInPlaceMerge {
struct hkcdBspBooleanImpl;
struct Object2;

class hkcdConvexCellsTree3D;
struct hkcdBspBooleanImpl
{
    uint8_t pad0[0x8];
    hkcdConvexCellsTree3D* m_regions; // +0x8
    uint8_t pad10[0x10];
    Object2* m20; // +0x20
    void finalizeInPlaceMerge(void* apArg2, bool apArg3);
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void hkcdPlanarSolid_collapseIdenticalLabels(void*);
void hkcdPlanarSolid_optimizeStorage(void*);
void hkcdPlanarSolid_collapseUnknownLabels(void*, void*, unsigned char);
void hkcdConvexCellsTree3D_removeCellsOfType(void*, int);
void hkcdPlanarCsgOperand_operator_assign(void*, void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkcdBspBooleanImpl::finalizeInPlaceMerge(void* operandInOut, bool collapse)
{
    void* value5 = m20->m20;
    if (collapse != 0)
    {
        void* value = value5;
        hkcdPlanarSolid_collapseUnknownLabels(value5, operandInOut, collapse);
        hkcdPlanarSolid_collapseIdenticalLabels(value);
        hkcdPlanarSolid_optimizeStorage(value);
        value5 = value;
    }
    if (m_regions != 0)
    {
        hkcdConvexCellsTree3D_removeCellsOfType(m_regions, 0);
        HkRemoveReference(m_regions);
        m_regions = 0;
    }
    hkcdPlanarCsgOperand_operator_assign(operandInOut, m20);
}
}   // namespace ns_hkcdBspBooleanImpl_finalizeInPlaceMerge

// @f4 0x141feb8c0  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil.cpp:923
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdBspBooleanImpl_setOperatorsForInPlaceMerge2d {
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

}   // namespace ns_hkcdBspBooleanImpl_setOperatorsForInPlaceMerge2d
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141feba80  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil.cpp:725
namespace ns_hkcdBspBooleanImpl_finalizeInPlaceMerge2d {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void hkcdPlanarGeometryPrimitives_Collection_28_clear(uint64_t);
extern void hkcdPlanarSolid_collapseIdenticalLabels(uint64_t);
extern void hkcdPlanarSolid_optimizeStorage(uint64_t);
extern void hkcdPlanarSolid_collapseUnknownLabels(uint64_t);
extern void hkcdPlanarCsgOperand_operator_assign(uint64_t, uint64_t);

void hkcdBspBooleanImpl_finalizeInPlaceMerge2d(int64_t self,uint64_t operandInOut,bool collapse)
{
  uint64_t value1;
  uint64_t *regions2d;

  value1 = *(uint64_t *)(*(int64_t *)(self + 0x20) + 0x20);
  if (collapse != '\0') {
    hkcdPlanarSolid_collapseUnknownLabels((uint64_t)(value1));
    hkcdPlanarSolid_collapseIdenticalLabels((uint64_t)(value1));
    hkcdPlanarSolid_optimizeStorage((uint64_t)(value1));
  }
  if (*(int64_t *)&((fields::hkcdBspBooleanImpl *)self)->m_regions2d != 0) {
    hkcdPlanarGeometryPrimitives_Collection_28_clear((uint64_t)(*(uint64_t *)(*(int64_t *)(*(int64_t *)&((fields::hkcdBspBooleanImpl *)self)->m_regions2d + 0x18) + 0x20)));
    regions2d = *(uint64_t * *)&((fields::hkcdBspBooleanImpl *)self)->m_regions2d;
    if (regions2d != (uint64_t *)0x0) {
      ((Callback2V)(*(uint64_t *)*regions2d))((uint64_t)(regions2d), (uint64_t)(1));
    }
    *(uint64_t *)&((fields::hkcdBspBooleanImpl *)self)->m_regions2d = 0;
  }
  hkcdPlanarCsgOperand_operator_assign((uint64_t)(operandInOut), (uint64_t)(*(uint64_t *)(self + 0x20)));
  return;
}
}   // namespace ns_hkcdBspBooleanImpl_finalizeInPlaceMerge2d

// @f4 0x141fed560  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141fed560)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_dtor

// @f4 0x141fed5d0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkcdPlanarCsgOperand_dtor_hkcdPlanarGeometryBooleanUtil {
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
}   // namespace ns_hkRefPtr_hkcdPlanarCsgOperand_dtor_hkcdPlanarGeometryBooleanUtil

// @f4 0x141fed630  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkcdPlanarCsgOperand_dtor_hkcdPlanarGeometryBooleanUtil_2 {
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
}   // namespace ns_hkRefPtr_hkcdPlanarCsgOperand_dtor_hkcdPlanarGeometryBooleanUtil_2

// @f4 0x141fed750  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil.cpp:35
namespace ns_hkcdBspBooleanImpl_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdBspBooleanImpl_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace ns_hkcdBspBooleanImpl_operator_new

// @f4 0x141fed780  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree2D.h:21
namespace ns_hkcdConvexCellsTree2D_operator_new {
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

void hkcdConvexCellsTree2D_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkcdConvexCellsTree2D_operator_new

// @f4 0x141fed7b0  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil.cpp:35
namespace ns_hkcdBspBooleanImpl_operator_delete {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

void hkcdBspBooleanImpl_operator_delete(void* p)
{
    if (p != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)threadData->unk58;
        allocator->blockFree(p, 0x30);
    }
}
}   // namespace ns_hkcdBspBooleanImpl_operator_delete

// @f4 0x141fed960  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkcdPlanarCsgOperand_operator_assign_hkcdPlanarGeometryBooleanUtil {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141fed960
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
}   // namespace ns_hkRefPtr_hkcdPlanarCsgOperand_operator_assign_hkcdPlanarGeometryBooleanUtil

// @f4 0x141fed9f0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkcdConvexCellsTree3D_operator_assign_hkcdPlanarGeometryBooleanUtil {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141fed9f0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkcdConvexCellsTree3D_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkcdConvexCellsTree3D_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkcdConvexCellsTree3D_operator_assign_hkcdPlanarGeometryBooleanUtil

// @f4 0x141feda90  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkcdPlanarCsgOperand_operator_assign_hkcdPlanarGeometryBooleanUtil_2 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141feda90)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkcdPlanarCsgOperand_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkcdPlanarCsgOperand_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkcdPlanarCsgOperand_operator_assign_hkcdPlanarGeometryBooleanUtil_2

// @f4 0x141fedb30  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkcdPlanarCsgOperand_operator_assign_hkcdPlanarGeometryBooleanUtil_3 {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141fedb30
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
}   // namespace ns_hkRefPtr_hkcdPlanarCsgOperand_operator_assign_hkcdPlanarGeometryBooleanUtil_3

// @f4 0x141fedbc0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkcdPlanarSolid_operator_assign_hkcdPlanarGeometryBooleanUtil {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141fedbc0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkcdPlanarSolid_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkcdPlanarSolid_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkcdPlanarSolid_operator_assign_hkcdPlanarGeometryBooleanUtil

// @f4 0x141fedc60
namespace ns_hkcdPlanarCsgOperand_GeomSource_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkcdPlanarCsgOperand_GeomSource_operator_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_hkcdPlanarCsgOperand_GeomSource_operator_assign

// @f4 0x141fedd10
namespace ns_hkcdPlanarCsgOperand_operator_assign {
// Assigning a planar CSG operand: the geometry, dangling geometry and solid references, the geometry sources and the
// convex cell regions are copied member by member.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};


class hkcdConvexCellsTree3D : public hkReferencedObject
{
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    struct GeomSource
    {
        ~GeomSource();
        GeomSource& operator=(const GeomSource& other);

        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_unk08;   // the three remaining fields' names are not known
        int m_unk0C;
        int m_unk10;
    };

    hkcdPlanarCsgOperand& operator=(const hkcdPlanarCsgOperand& other);

    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
    hkArray<GeomSource, ContainerHeap> m_geomSources;
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// src: PC_PDB_2019 0x141fedd10
hkcdPlanarCsgOperand& hkcdPlanarCsgOperand::operator=(const hkcdPlanarCsgOperand& other)
{
    hkReferencedObject::operator=(other);
    m_geometry = other.m_geometry;
    m_danglingGeometry = other.m_danglingGeometry;
    m_solid = other.m_solid;
    m_geomSources = other.m_geomSources;
    m_regions = other.m_regions;
    return *this;
}
}   // namespace ns_hkcdPlanarCsgOperand_operator_assign

// @f4 0x141fee0d0
namespace ns_hkcdBspBooleanImpl_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdBspBooleanImpl_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkcdBspBooleanImpl_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x30);
    }
    return self;
}
}   // namespace ns_hkcdBspBooleanImpl_scalar_deleting_dtor

// @f4 0x141fee120  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkcdBspBooleanImpl_StackEntry_clearAndDeallocate {
// src: PC_PDB_2019 0x141fee120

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
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkcdBspBooleanImpl_StackEntry_clearAndDeallocate

// @f4 0x141fee170  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkcdBspBooleanImpl_StackEntry_expandBy {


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
    // src: PC_PDB_2019 0x141fee170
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

namespace hkcdBspBooleanImpl {
struct StackEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};
}

template hkcdBspBooleanImpl::StackEntry* hkArrayBase<hkcdBspBooleanImpl::StackEntry>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkcdBspBooleanImpl_StackEntry_expandBy

// @f4 0x141fee1e0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkcdBspBooleanImpl_StackEntry_expandOne {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkcdBspBooleanImpl
{
	struct StackEntry
	{
		char m_pad[24];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141fee1e0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkcdBspBooleanImpl::StackEntry>;
}   // namespace ns_hkArrayBase_hkcdBspBooleanImpl_StackEntry_expandOne

// @f4 0x141fee230  Havok/common/base/container/array/hkarray.inl:76
struct LocalHashSlot;
struct LocalHashTable;

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(LocalHashSlot*,void*,LocalHashTable*,int,int);

HashSlot* hkArrayBase_hkcdBspBooleanImpl_StackEntry_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, key, (LocalHashTable*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141fee2b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkcdBspBooleanImpl {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141fee2b0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdBspBooleanImpl

// @f4 0x141fee310  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_copy {
typedef uint8_t hkUint8;
typedef int8_t hkInt8;
typedef uint16_t hkUint16;
typedef int16_t hkInt16;
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;


template<typename T>
class hkArrayBase
{
public:
    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x141fee310
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkcdPlanarCsgOperand
{
public:
    struct GeomSource
    {
        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_materialOffset;
        int m_numMaterialIds;
        hkUint32 m_flipPolygons;
    };
};

template void hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::copy(hkcdPlanarCsgOperand::GeomSource* dst, const hkcdPlanarCsgOperand::GeomSource* src, int n);
}   // namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_copy

// @f4 0x141fee3e0  Havok/common/base/container/array/hkarray.inl:137
namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_copyFromArray {


namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

struct hkcdPlanarCsgOperand {
    struct GeomSource {
        hkRefPtr<hkReferencedObject> m_geometry;
        uint32_t m_unk08;
        uint32_t m_unk0c;
        uint32_t m_unk10;
        ~GeomSource();
        GeomSource& operator=(const GeomSource& other);
    };
};

// src: PC_PDB_2019 0x141fee3e0
template <>
hkArrayBase<hkcdPlanarCsgOperand::GeomSource>&
hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::copyFromArray(
    hkMemoryAllocator& alloc,
    const hkArrayBase<hkcdPlanarCsgOperand::GeomSource>& a,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = a.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(alloc, this, nextCap, sizeof(hkcdPlanarCsgOperand::GeomSource));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, a.m_data, common);
    construct(m_data + common, a.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_copyFromArray

// @f4 0x141fee540  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.inl:153
namespace ns_hkcdPlanarSolid_createNode {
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

		NodeId createNode(PlaneId splitPlaneId, NodeId leftChild, NodeId rightChild);

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

// src: PC_PDB_2019 0x141fee540
hkcdPlanarSolid::NodeId hkcdPlanarSolid::createNode(PlaneId splitPlaneId, NodeId leftChild, NodeId rightChild)
{
	const NodeId nodeId = m_nodes->allocate();
	Node& node = accessNode(nodeId);

	node.m_planeId		= splitPlaneId;
	node.m_left			= leftChild;
	node.m_right		= rightChild;
	node.m_typeAndFlags	= NODE_TYPE_INTERNAL;
	node.m_data			= 0;
	return nodeId;
}
}   // namespace ns_hkcdPlanarSolid_createNode

// @f4 0x141fee660  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_expandBy {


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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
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

namespace hkcdBspBooleanImpl {
struct StackEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};
}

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
    // src: PC_PDB_2019 0x141fee660
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdBspBooleanImpl::StackEntry* hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_expandBy

// @f4 0x141fee6d0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_expandOne {
class hkcdBspBooleanImpl
{
public:
    struct StackEntry
    {
        unsigned int m_nodeIdA;
        unsigned int m_nodeIdB;
        unsigned int m_parentNodeIdA;
        unsigned int m_parentNodeIdB;
        unsigned int m_regionId;
        unsigned int m_flags;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141fee6d0
template <>
hkcdBspBooleanImpl::StackEntry& hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::expandOne()
{
    const int capacityMask = 0x3fffffff;
    if (m_size == (m_capacityAndFlags & capacityMask))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkcdBspBooleanImpl::StackEntry));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_expandOne

// @f4 0x141fee770  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil.cpp:481
namespace ns_hkcdBspBooleanImpl_mergeInPlace2d {
class hkcdPlanarCsgOperand;

namespace hkcdPlanarGeometryBooleanUtil {
enum Operation { OP_UNION, OP_INTERSECTION, OP_DIFFERENCE };
}

class hkcdConvexCellsTree2D;

class hkcdBspBooleanImpl {
public:
    void mergeInPlace2d(const hkcdPlanarCsgOperand* operand, hkcdPlanarGeometryBooleanUtil::Operation op, bool flag);

protected:
    template <class T>
    void mergeInPlace(T* other, const hkcdPlanarCsgOperand* operand, hkcdPlanarGeometryBooleanUtil::Operation op,
                      bool flag);

private:
    unsigned char m_head[0x10];
    hkcdConvexCellsTree2D* m_pTree;   // +0x10
};

// src: PC_PDB_2019 0x141fee770
void hkcdBspBooleanImpl::mergeInPlace2d(const hkcdPlanarCsgOperand* operandToMergeWith, hkcdPlanarGeometryBooleanUtil::Operation op,
                                       bool collapse)
{
    mergeInPlace<hkcdConvexCellsTree2D>(m_pTree, operandToMergeWith, op, collapse);
}
}   // namespace ns_hkcdBspBooleanImpl_mergeInPlace2d

// @f4 0x141fee790  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil.cpp:473
namespace ns_hkcdBspBooleanImpl_mergeInPlace {
// src: PC_PDB_2019 0x141fee790

class hkcdPlanarCsgOperand;
class hkcdConvexCellsTree3D;

// The boolean operation to apply.
enum Operation
{
    OPERATION_UNION,
    OPERATION_INTERSECTION,
    OPERATION_DIFFERENCE
};

class hkcdBspBooleanImpl
{
public:
    void mergeInPlace(hkcdPlanarCsgOperand const* operandToMergeWith, Operation op, bool collapse);

private:
    unsigned char unknown_00[8];    // 0x00
    hkcdConvexCellsTree3D* m_pTree; // 0x08
};

// The typed merge, called by its original address.
extern void hkcdBspBooleanImpl_mergeInPlace_hkcdConvexCellsTree3D(hkcdBspBooleanImpl* pThis, hkcdConvexCellsTree3D* pTree,
                          hkcdPlanarCsgOperand const* operandToMergeWith, int op, bool collapse);

// Merges the operand into this tree through the typed helper.
void hkcdBspBooleanImpl::mergeInPlace(hkcdPlanarCsgOperand const* operandToMergeWith, Operation op,
                                      bool collapse)
{
    hkcdBspBooleanImpl_mergeInPlace_hkcdConvexCellsTree3D(this, m_pTree, operandToMergeWith, op, collapse);
}
}   // namespace ns_hkcdBspBooleanImpl_mergeInPlace

// @f4 0x141fee800  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_reserve {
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
    uint8_t unk00[24];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141fee800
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
}   // namespace ns_hkArray_hkcdBspBooleanImpl_StackEntry_hkContainerHeapAllocator_reserve

// @f4 0x141fee8c0  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree2D.inl:13
namespace ns_hkcdConvexCellsTree2D_splitCell {
// src: PC_PDB_2019 0x141fee8c0

namespace hkcdPlanarGeometryPolygonCollection
{
    struct PolygonIdDiscriminant
    {
    };
}

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant
    {
    };
}

namespace hkcdPlanarGeometryPredicates
{
    // Which side of a plane a cell lies on.
    enum Orientation
    {
        ORIENTATION_INVALID,
        ORIENTATION_INSIDE,
        ORIENTATION_OUTSIDE,
        ORIENTATION_SPLIT
    };
}


typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;


class hkcdPlanarGeometry
{
public:
    hkcdPlanarGeometryPredicates::Orientation classify(PolygonId polygonId, PlaneId planeId) const;
    void split(PolygonId polygonId, PlaneId planeId, PolygonId& insidePolygonIdOut, PolygonId& outsidePolygonIdOut);
};

class hkcdConvexCellsTree2D
{
public:
    void splitCell(hkcdPlanarSolid* solid, PolygonId cellId, PlaneId splitPlaneId,
                   PolygonId& insideCellIdOut, PolygonId& outsideCellIdOut);

private:
    unsigned char m_pad0[0x18];
    hkcdPlanarGeometry* m_geometry;          // +0x18
    unsigned char m_pad1[0x08];
    PlaneId m_supportPlaneId;                // +0x28
    unsigned char m_pad2[0x04];
};

void hkcdConvexCellsTree2D::splitCell(hkcdPlanarSolid* solid, PolygonId cellId, PlaneId splitPlaneId,
                                      PolygonId& insideCellIdOut, PolygonId& outsideCellIdOut)
{
    hkcdPlanarGeometryPredicates::Orientation orientation = m_geometry->classify(cellId, splitPlaneId);

    switch (orientation)
    {
    case hkcdPlanarGeometryPredicates::ORIENTATION_INVALID:
        insideCellIdOut.m_value = 0;
        outsideCellIdOut.m_value = 0;
        break;
    case hkcdPlanarGeometryPredicates::ORIENTATION_INSIDE:
        insideCellIdOut.m_value = 0;
        outsideCellIdOut.m_value = cellId.m_value;
        break;
    case hkcdPlanarGeometryPredicates::ORIENTATION_OUTSIDE:
        insideCellIdOut.m_value = cellId.m_value;
        outsideCellIdOut.m_value = 0;
        break;
    default:
        m_geometry->split(cellId, splitPlaneId, insideCellIdOut, outsideCellIdOut);
        break;
    }
}
}   // namespace ns_hkcdConvexCellsTree2D_splitCell
