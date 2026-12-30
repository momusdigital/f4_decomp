// src: PC_PDB_2019 0x141f0d140 (layouts, names)
// Layout for hkcdPlanarGeometry::extractPolygonsGeometry (0x141f0d140, 2422 bytes).
//
// decorated:  ?extractPolygonsGeometry@hkcdPlanarGeometry@@QEBAXAEBV?$hkArray@U?$hkHandle@I$0A@UPolygonIdDiscriminant@hkcdPlanarGeometryPolygonCollection@@@@UhkContainerHeapAllocator@@@@AEAUhkGeometry@@@Z
// signature:  public: void __cdecl hkcdPlanarGeometry::extractPolygonsGeometry(class hkArray<struct hkHandle<unsigned int,0,struct hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,struct hkContainerHeapAllocator> const &,struct hkGeometry &)const
// params:     hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator> const & polyIds, hkGeometry & geomOut
// locals:     planes  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1414d7140 hkArrayUtil::_reserve
// callee:     0x141ff4720 hkcdPlanarGeometryPredicates::computeIntersectionDeterminants
// callee:     0x141f19e50 hkSimdInt<256>::computeDiv32
// callee:     0x1414d7200 hkArrayUtil::_reserveMore
//   note:     hkArrayUtil::_reserve is a member of the shared hkArrayUtil: public: static struct hkResult __cdecl hkArrayUtil::_reserve(class hkMemoryAllocator &,void *,int,int)
//   note:     hkcdPlanarGeometryPredicates::computeIntersectionDeterminants is a member of the shared hkcdPlanarGeometryPredicates: public: static void __cdecl hkcdPlanarGeometryPredicates::computeIntersectionDeterminants(struct hkcdPlanarGeometryPrimitives::Plane const (&)[3],class hkSimdInt<256> *,class hkSimdInt<256> *,class hkSimdInt<256> *,class hkSimdInt<256> *)
//   note:     hkSimdInt<256>::computeDiv32 is a member of the shared hkSimdInt<256>: public: static int __cdecl hkSimdInt<256>::computeDiv32(class hkSimdInt<256> const &,class hkSimdInt<256> const &)
//   note:     hkArrayUtil::_reserveMore is a member of the shared hkArrayUtil: public: static void __cdecl hkArrayUtil::_reserveMore(class hkMemoryAllocator &,void *,int)
// lines:      49 statement groups from the dev PDB line table (1.10.155 rva 0x1f0d130, relocations only)
//   +0x00..+0x35 hkcdplanargeometry.cpp:1400  17 ins
//   +0x36..+0x39 hkcdplanargeometry.cpp:1402  1 ins
//   +0x3a..+0x3d hkcdplanargeometry.cpp:1401  1 ins
//   +0x3e..+0x7f hkcdplanargeometry.cpp:1402  17 ins  calls ?_reserve@hkArrayUtil@@SA?AUhkResult@@AEAVhkMemoryAllocator@
//   +0x80..+0x84 hkcdplanargeometry.cpp:1403  1 ins
//   +0x85..+0x8b hkcdplanargeometry.cpp:1402  1 ins
//   +0x8c..+0xc8 hkcdplanargeometry.cpp:1403  14 ins  calls ?_reserve@hkArrayUtil@@SA?AUhkResult@@AEAVhkMemoryAllocator@
//   +0xc9..+0xd9 hkcdplanargeometry.cpp:1405  3 ins
//   +0xda..+0xef hkcdplanargeometry.cpp:1403  4 ins
//   +0xf0..+0xf2 hkcdplanargeometry.cpp:1408  1 ins
//   +0xf3..+0xf5 hkcdplanargeometry.cpp:1412  1 ins
//   +0xf6..+0xf9 hkcdplanargeometry.cpp:1408  1 ins
//   +0xfa..+0x101 hkcdplanargeometry.cpp:1409  2 ins
//   +0x102..+0x104 hkcdplanargeometry.cpp:1412  1 ins
//   +0x105..+0x107 hkcdplanargeometry.cpp:1408  1 ins
//   +0x108..+0x10a hkcdplanargeometry.cpp:1412  1 ins
//   +0x10b..+0x10e hkcdplanargeometry.cpp:1409  1 ins
//   +0x10f..+0x12f hkcdplanargeometry.cpp:1412  8 ins
//   +0x130..+0x134 hkcdplanargeometry.cpp:1413  1 ins
//   +0x135..+0x138 hkcdplanargeometry.cpp:1414  1 ins
//   +0x139..+0x13b hkcdplanargeometry.cpp:1412  1 ins
//   +0x13c..+0x13e hkcdplanargeometry.cpp:1413  1 ins
//   +0x13f..+0x186 hkcdplanargeometry.cpp:1414  17 ins  calls ?_reserve@hkArrayUtil@@SA?AUhkResult@@AEAVhkMemoryAllocator@
//   +0x187..+0x192 hkcdplanargeometry.cpp:1416  3 ins
//   +0x193..+0x199 hkcdplanargeometry.cpp:1414  2 ins
//   +0x19a..+0x37b hkcdplanargeometry.cpp:1416  108 ins
//   +0x37c..+0x585 hkcdplanargeometry.cpp:1417  112 ins
//   +0x586..+0x59f hkcdplanargeometry.cpp:1418  6 ins
//   +0x5a0..+0x7a2 hkcdplanargeometry.cpp:1420  110 ins
//   +0x7a3..+0x7ed hkcdplanargeometry.cpp:1421  12 ins  calls ?computeIntersectionDeterminants@hkcdPlanarGeometryPredicate, ?computeDiv32@?$hkSimdInt@$0BAA@@@SAHAEBV1@0@Z
//   +0x7ee..+0x7f9 hkcdplanargeometry.cpp:1422  2 ins
//   +0x7fa..+0x7fb hkcdplanargeometry.cpp:1421  1 ins
//   +0x7fc..+0x805 hkcdplanargeometry.cpp:1422  3 ins
//   +0x806..+0x81f hkcdplanargeometry.cpp:1421  5 ins  calls ?computeDiv32@?$hkSimdInt@$0BAA@@@SAHAEBV1@0@Z, ?computeDiv32@?$hkSimdInt@$0BAA@@@SAHAEBV1@0@Z
//   +0x820..+0x823 hkcdplanargeometry.cpp:1418  1 ins
//   +0x824..+0x82f hkcdplanargeometry.cpp:1421  3 ins
//   +0x830..+0x837 hkcdplanargeometry.cpp:1418  2 ins
//   +0x838..+0x847 hkcdplanargeometry.cpp:1421  4 ins
//   +0x848..+0x86b hkcdplanargeometry.cpp:1422  7 ins
//   +0x86c..+0x88e hkcdplanargeometry.cpp:1423  5 ins
//   +0x88f..+0x89f hkcdplanargeometry.cpp:1418  4 ins
//   +0x8a0..+0x8bf hkcdplanargeometry.cpp:1427  6 ins
//   +0x8c0..+0x8f7 hkcdplanargeometry.cpp:1429  14 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x8f8..+0x8fd hkcdplanargeometry.cpp:1430  2 ins
//   +0x8fe..+0x8ff hkcdplanargeometry.cpp:1427  1 ins
//   +0x900..+0x908 hkcdplanargeometry.cpp:1430  3 ins
//   +0x909..+0x90d hkcdplanargeometry.cpp:1427  2 ins
//   +0x90e..+0x950 hkcdplanargeometry.cpp:1405  13 ins
//   +0x951..+0x975 hkcdplanargeometry.cpp:1433  13 ins
//   statement order: 1400 1402 1401 1402 1403 1402 1403 1405 1403 1408 1412 1408 1409 1412 1408 1412 1409 1412 1413 1414 1412 1413 1414 1416 1414 1416 1417 1418 1420 1421 1422 1421 1422 1421 1418 1421 1418 1421 1422 1423 1418 1427 1429 1430 1427 1430 1427 1405 1433
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdPlanarGeometry.obj  (module hkcdPlanarGeometry.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Geometry/Collide/DataStructures/Planar/Geometry/hkcdPlanarGeometry.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Collide/hkcdCollide.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h:18
// types:      15 defined here, 0 forward-declared, 0 enums
// renamed:    hkcdPlanarGeometryPrimitives::Plane -> Plane (its bare name is also a shared-header type; decorated names bind by the original, but f4lint would REFUSE it)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION   // as the unit was built
#endif
#include "hkPlanarPrelude.h"
#include "types/_LIST_ENTRY.h"
#include "types/_RTL_CRITICAL_SECTION.h"
#include "types/_RTL_CRITICAL_SECTION_DEBUG.h"
#include "types/hkCriticalSection.h"
#include "types/hkcdPlanarEntity.h"
#include "types/hkcdPlanarEntityDebugger.h"

namespace hkcdPlanarGeometryPrimitives {
    template<int V0> class Collection;
}
struct hkGeometry;
class hkcdPlanarGeometry;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;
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
// Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h:17  (size 0xd90)
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    // Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h:25  (size 0x1)
    struct PolygonIdDiscriminant
    {
    };
    enum { END_PAYLOAD_BIT = 29, END_PAYLOAD_FLAG = 1 << END_PAYLOAD_BIT, BLOCK_FLAGS_MASK = (unsigned int)(-1 << END_PAYLOAD_BIT), PAYLOAD_MASK = ~BLOCK_FLAGS_MASK };
    // src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.inl:153-163
    __forceinline int getNumBoundaryPlanes(hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> polyId) const
    {
        const int* planes = &m_storage[polyId.value() + 3];
        int count = 0;
        while (!(planes[count] & END_PAYLOAD_FLAG))
        {
            count += 2;
        }
        return (count >> 1);
    }
    // src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.inl:12-14,35-44,86-90
    struct Polygon
    {
        __forceinline hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> getSupportPlaneId() const
        {
            return hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>(m_supportId & PAYLOAD_MASK);
        }
        __forceinline hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> getBoundaryPlaneId(int i) const
        {
            return hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>((&m_supportId)[1 + (i << 1)] & PAYLOAD_MASK);
        }
        unsigned int m_materialId;
        unsigned int m_posCellId;
        unsigned int m_negCellId;
        unsigned int m_supportId;
    };
    __forceinline const Polygon& getPolygon(hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> polyId) const
    {
        return *reinterpret_cast<const Polygon*>(&m_storage[polyId.value()]);
    }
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
    // src: Havok 2014.1.0 hkcdPlanarGeometry.inl:22-25,35-38,50
    __forceinline const hkcdPlanarGeometryPolygonCollection::Polygon& getPolygon(hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> polyId) const { return m_polys->getPolygon(polyId); }
    __forceinline int getNumBoundaryPlanes(hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> polyId) const { return m_polys->getNumBoundaryPlanes(polyId); }
    __forceinline const hkcdPlanarGeometryPlanesCollection* getPlanesCollection() const { return m_planes; }
    void extractPolygonsGeometry(hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator> const & polyIds, hkGeometry & geomOut) const;   // the target
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;   // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;   // 0x20
    hkRefPtr<hkcdPlanarGeometry::VertexStorage> m_vertices;   // 0x28
};
// Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h:21  (size 0x40)
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    hkVector4f m_offsetAndScale;   // 0x10
    hkArray<hkcdPlanarGeometryPrimitives::Plane,hkContainerHeapAllocator> m_planes;   // 0x20
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;   // 0x30
    hkCriticalSection* m_criticalAccess;   // 0x38
    // src: Havok 2014.1.0 hkcdPlanarGeometryPlanesCollection.inl:12-25,102-108
    __forceinline void getPlane(hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> planeId, hkcdPlanarGeometryPrimitives::Plane& planeOut) const
    {
        const int idx = planeId.value() & (~hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG);
        const hkcdPlanarGeometryPrimitives::Plane& p = m_planes[idx];
        if ( planeId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG )
        {
            planeOut.setOpposite(p);
        }
        else
        {
            planeOut = p;
        }
    }
    __forceinline void convertFixedPosition(hkIntVectorParameter vSrc, hkVector4& vDst) const
    {
        hkSimdReal invScale;    invScale.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(m_offsetAndScale.getComponent<3>());
        hkVector4 v;            vSrc.convertS32ToF32(v);
        v.mul(invScale);
        vDst.setAdd(v, m_offsetAndScale);
    }
};
// Havok/common/base/types/geometry/hkgeometry.h:19  (size 0x30)
struct hkGeometry : public hkReferencedObject
{
    struct Triangle;
    // Havok/common/base/types/geometry/hkgeometry.h:35  (size 0x10)
    // src: Havok 2014.1.0 hkGeometry.h:34-47 (HK_DECLARE_POD_TYPE, set)
    struct Triangle
    {
        hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;
        int m_a;   // 0x0
        int m_b;   // 0x4
        int m_c;   // 0x8
        int m_material;   // 0xc
        void set(int a, int b, int c, int material = -1) { m_a = a; m_b = b; m_c = c; m_material = material; }
    };
    hkArray<hkVector4f,hkContainerHeapAllocator> m_vertices;   // 0x10
    hkArray<hkGeometry::Triangle,hkContainerHeapAllocator> m_triangles;   // 0x20
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdPlanarGeometry hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 48 ? 1 : -1];
typedef char hkl_off0_m_planes[offsetof(hkl_t0, m_planes) == 24 ? 1 : -1];
typedef char hkl_off0_m_polys[offsetof(hkl_t0, m_polys) == 32 ? 1 : -1];
typedef char hkl_off0_m_vertices[offsetof(hkl_t0, m_vertices) == 40 ? 1 : -1];
typedef hkcdPlanarEntity hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 24 ? 1 : -1];
typedef char hkl_off1_m_debugger[offsetof(hkl_t1, m_debugger) == 16 ? 1 : -1];
typedef hkcdPlanarEntityDebugger hkl_t2;
typedef char hkl_size2[sizeof(hkl_t2) == 16 ? 1 : -1];
typedef hkcdPlanarGeometryPlanesCollection hkl_t3;
typedef char hkl_size3[sizeof(hkl_t3) == 64 ? 1 : -1];
typedef char hkl_off3_m_offsetAndScale[offsetof(hkl_t3, m_offsetAndScale) == 16 ? 1 : -1];
typedef char hkl_off3_m_planes[offsetof(hkl_t3, m_planes) == 32 ? 1 : -1];
typedef char hkl_off3_m_cache[offsetof(hkl_t3, m_cache) == 48 ? 1 : -1];
typedef char hkl_off3_m_criticalAccess[offsetof(hkl_t3, m_criticalAccess) == 56 ? 1 : -1];
typedef hkcdPlanarGeometryPrimitives::Plane hkl_t4;
typedef char hkl_size4[sizeof(hkl_t4) == 64 ? 1 : -1];
typedef char hkl_off4_m_iEqn[offsetof(hkl_t4, m_iEqn) == 0 ? 1 : -1];
typedef char hkl_off4_m_dEqn[offsetof(hkl_t4, m_dEqn) == 32 ? 1 : -1];
typedef hkCriticalSection hkl_t5;
typedef char hkl_size5[sizeof(hkl_t5) == 40 ? 1 : -1];
typedef char hkl_off5_m_section[offsetof(hkl_t5, m_section) == 0 ? 1 : -1];
typedef _RTL_CRITICAL_SECTION hkl_t6;
typedef char hkl_size6[sizeof(hkl_t6) == 40 ? 1 : -1];
typedef char hkl_off6_DebugInfo[offsetof(hkl_t6, DebugInfo) == 0 ? 1 : -1];
typedef char hkl_off6_LockCount[offsetof(hkl_t6, LockCount) == 8 ? 1 : -1];
typedef char hkl_off6_RecursionCount[offsetof(hkl_t6, RecursionCount) == 12 ? 1 : -1];
typedef char hkl_off6_OwningThread[offsetof(hkl_t6, OwningThread) == 16 ? 1 : -1];
typedef char hkl_off6_LockSemaphore[offsetof(hkl_t6, LockSemaphore) == 24 ? 1 : -1];
typedef char hkl_off6_SpinCount[offsetof(hkl_t6, SpinCount) == 32 ? 1 : -1];
typedef hkcdPlanarGeometryPolygonCollection hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 3472 ? 1 : -1];
typedef hkcdPlanarGeometryPrimitives::Collection<28> hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 3472 ? 1 : -1];
typedef char hkl_off8_m_storage[offsetof(hkl_t8, m_storage) == 16 ? 1 : -1];
typedef char hkl_off8_m_primaryBitmap[offsetof(hkl_t8, m_primaryBitmap) == 32 ? 1 : -1];
typedef char hkl_off8_m_secondaryBitmaps[offsetof(hkl_t8, m_secondaryBitmaps) == 36 ? 1 : -1];
typedef char hkl_off8_m_freeBlocks[offsetof(hkl_t8, m_freeBlocks) == 140 ? 1 : -1];
typedef hkcdPlanarGeometry::VertexStorage hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 32 ? 1 : -1];
typedef _RTL_CRITICAL_SECTION_DEBUG hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 48 ? 1 : -1];
typedef char hkl_off10_Type[offsetof(hkl_t10, Type) == 0 ? 1 : -1];
typedef char hkl_off10_CreatorBackTraceIndex[offsetof(hkl_t10, CreatorBackTraceIndex) == 2 ? 1 : -1];
typedef char hkl_off10_CriticalSection[offsetof(hkl_t10, CriticalSection) == 8 ? 1 : -1];
typedef char hkl_off10_ProcessLocksList[offsetof(hkl_t10, ProcessLocksList) == 16 ? 1 : -1];
typedef char hkl_off10_EntryCount[offsetof(hkl_t10, EntryCount) == 32 ? 1 : -1];
typedef char hkl_off10_ContentionCount[offsetof(hkl_t10, ContentionCount) == 36 ? 1 : -1];
typedef char hkl_off10_Flags[offsetof(hkl_t10, Flags) == 40 ? 1 : -1];
typedef char hkl_off10_CreatorBackTraceIndexHigh[offsetof(hkl_t10, CreatorBackTraceIndexHigh) == 44 ? 1 : -1];
typedef char hkl_off10_SpareWORD[offsetof(hkl_t10, SpareWORD) == 46 ? 1 : -1];
typedef _LIST_ENTRY hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 16 ? 1 : -1];
typedef char hkl_off11_Flink[offsetof(hkl_t11, Flink) == 0 ? 1 : -1];
typedef char hkl_off11_Blink[offsetof(hkl_t11, Blink) == 8 ? 1 : -1];
typedef hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 1 ? 1 : -1];
typedef hkGeometry hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 48 ? 1 : -1];
typedef char hkl_off13_m_vertices[offsetof(hkl_t13, m_vertices) == 16 ? 1 : -1];
typedef char hkl_off13_m_triangles[offsetof(hkl_t13, m_triangles) == 32 ? 1 : -1];
typedef hkGeometry::Triangle hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 16 ? 1 : -1];
typedef char hkl_off14_m_a[offsetof(hkl_t14, m_a) == 0 ? 1 : -1];
typedef char hkl_off14_m_b[offsetof(hkl_t14, m_b) == 4 ? 1 : -1];
typedef char hkl_off14_m_c[offsetof(hkl_t14, m_c) == 8 ? 1 : -1];
typedef char hkl_off14_m_material[offsetof(hkl_t14, m_material) == 12 ? 1 : -1];

typedef hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
typedef hkcdPlanarGeometryPrimitives::Plane Plane;

// src: Havok 2013.2 source hkcdPlanarGeometry.cpp:1034 (body, statement order)
void hkcdPlanarGeometry::extractPolygonsGeometry(const hkArray<PolygonId,hkContainerHeapAllocator>& polyIds, hkGeometry& geomOut) const
{
    const hkcdPlanarGeometryPlanesCollection* planeCollection = getPlanesCollection();
    geomOut.m_vertices.setSize(0);
    geomOut.m_triangles.setSize(0);

    for (int k = 0; k < polyIds.getSize(); k++)
    {
        const PolygonId polyId = polyIds[k];
        const hkcdPlanarGeometryPolygonCollection::Polygon& poly = getPolygon(polyId);

        const int numPolyVerts = getNumBoundaryPlanes(polyId);
        const int vbIdxBase = geomOut.m_vertices.getSize();
        hkVector4f* vbPtr = geomOut.m_vertices.expandBy(numPolyVerts);

        Plane planes[3];    planeCollection->getPlane(poly.getSupportPlaneId(), planes[0]);
        planeCollection->getPlane(poly.getBoundaryPlaneId(numPolyVerts - 1), planes[1]);
        for (int crt = 0; crt < numPolyVerts; crt++)
        {
            planeCollection->getPlane(poly.getBoundaryPlaneId(crt), planes[2]);
            hkIntVector iv;     hkcdPlanarGeometryPredicates::approximateIntersection(planes, iv);
            planeCollection->convertFixedPosition(iv, vbPtr[crt]);
            planes[1] = planes[2];
        }

        for (int i = 2; i < numPolyVerts; i++)
        {
            hkGeometry::Triangle& tri = geomOut.m_triangles.expandOne();
            tri.set(vbIdxBase, vbIdxBase + i - 1, vbIdxBase + i, polyId.value());
        }
    }
}

