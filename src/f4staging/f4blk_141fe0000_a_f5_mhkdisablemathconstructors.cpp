// src/f4staging/f4blk_141fe0000_a_f5_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fea3e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141fea3e0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdPlanarGeometryBooleanUtil::addCoplanarPolygonsToMeshPairedIntersectionTest (0x141fea3e0, 948 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?addCoplanarPolygonsToMeshPairedIntersectionTest@hkcdPlanarGeometryBooleanUtil@@SAXAEAVhkcdPlanarGeometry@@AEBV?$hkArray@U?$hkHandle@I$0A@UPolygonIdDiscriminant@hkcdPlanarGeometryPolygonCollection@@@@UhkContainerHeapAllocator@@@@HAEAV3@@Z
// signature:  public: static void __cdecl hkcdPlanarGeometryBooleanUtil::addCoplanarPolygonsToMeshPairedIntersectionTest(class hkcdPlanarGeometry &,class hkArray<struct hkHandle<unsigned int,0,struct hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,struct hkContainerHeapAllocator> const &,int,class hkArray<struct hkHandle<unsigned int,0,struct hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,struct hkContainerHeapAllocator> &)
// params:     hkcdPlanarGeometry & workingGeom, hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator> const & coplanarPolysIn, int numPolysOfA, hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator> & meshPolysOut
// locals:     removeListIds, polyBToCutIds, polyAId, polyBId, polyOut, polyIn  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1414d7140 hkArrayUtil::_reserve
// callee:     0x141f025e0 hkArrayBase<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> >::_append
// callee:     0x141f09430 hkcdPlanarGeometry::check2dIntersection
// callee:     0x141f06eb0 hkcdPlanarGeometry::classify
// callee:     0x141f07a60 hkcdPlanarGeometry::split
// callee:     0x1414d7200 hkArrayUtil::_reserveMore
// callee:     0x141f0ba40 hkcdPlanarGeometry::removePolygons
//   note:     hkArrayUtil::_reserve is a member of the shared hkArrayUtil: public: static struct hkResult __cdecl hkArrayUtil::_reserve(class hkMemoryAllocator &,void *,int,int)
//   note:     hkArrayBase<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> >::_append is a member of the shared hkArrayBase<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> >: public: void __cdecl hkArrayBase<struct hkHandle<unsigned int,0,struct hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> >::_append(class hkMemoryAllocator &,struct hkHandle<unsigned int,0,struct hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const *,int)
//   note:     hkArrayUtil::_reserveMore is a member of the shared hkArrayUtil: public: static void __cdecl hkArrayUtil::_reserveMore(class hkMemoryAllocator &,void *,int)
// vcalls:     through vtable slots +0x20 (slot 4)
//   vtable:   hkcdPlanarEntity: virtuals not declared: hkcdPlanarEntity adds slot 4 (+0x20), extractGeometry
//   vtable:   hkcdPlanarGeometry: virtuals not declared: base hkcdPlanarEntity has none here either
// lines:      53 statement groups from the dev PDB line table (1.10.155 rva 0x1fea3d0, relocations only)
//   +0x00..+0x20 hkcdplanargeometrybooleanutil.cpp:1115  12 ins
//   +0x21..+0x32 hkcdplanargeometrybooleanutil.cpp:1119  6 ins
//   +0x33..+0x43 hkcdplanargeometrybooleanutil.cpp:1120  4 ins
//   +0x44..+0x45 hkcdplanargeometrybooleanutil.cpp:1127  1 ins
//   +0x46..+0x49 hkcdplanargeometrybooleanutil.cpp:1128  1 ins
//   +0x4a..+0x65 hkcdplanargeometrybooleanutil.cpp:1127  6 ins
//   +0x66..+0x8a hkcdplanargeometrybooleanutil.cpp:1128  8 ins  calls ?_reserve@hkArrayUtil@@SA?AUhkResult@@AEAVhkMemoryAllocator@
//   +0x8b..+0xa8 hkcdplanargeometrybooleanutil.cpp:1129  7 ins  calls ?_append@?$hkArrayBase@U?$hkHandle@I$0A@UPolygonIdDiscrimina
//   +0xa9..+0xcf hkcdplanargeometrybooleanutil.cpp:1133  9 ins
//   +0xd0..+0xd2 hkcdplanargeometrybooleanutil.cpp:1135  1 ins
//   +0xd3..+0xe3 hkcdplanargeometrybooleanutil.cpp:1137  5 ins
//   +0xe4..+0xef hkcdplanargeometrybooleanutil.cpp:1135  2 ins
//   +0xf0..+0xf3 hkcdplanargeometrybooleanutil.cpp:1140  1 ins
//   +0xf4..+0x10a hkcdplanargeometrybooleanutil.cpp:1141  6 ins  calls ?check2dIntersection@hkcdPlanarGeometry@@QEBA_NAEBU?$hkHandl
//   +0x10b..+0x112 hkcdplanargeometrybooleanutil.cpp:1144  2 ins
//   +0x113..+0x14e hkcdplanargeometrybooleanutil.cpp:1146  14 ins
//   +0x14f..+0x151 hkcdplanargeometrybooleanutil.cpp:1147  1 ins
//   +0x152..+0x157 hkcdplanargeometrybooleanutil.cpp:1146  2 ins
//   +0x158..+0x159 hkcdplanargeometrybooleanutil.cpp:1147  1 ins
//   +0x15a..+0x162 hkcdplanargeometrybooleanutil.cpp:1149  2 ins
//   +0x163..+0x16f hkcdplanargeometrybooleanutil.cpp:1147  2 ins
//   +0x170..+0x17d hkcdplanargeometrybooleanutil.cpp:1151  4 ins
//   +0x17e..+0x180 hkcdplanargeometrybooleanutil.cpp:1152  1 ins
//   +0x181..+0x184 hkcdplanargeometrybooleanutil.cpp:1151  1 ins
//   +0x185..+0x186 hkcdplanargeometrybooleanutil.cpp:1152  1 ins
//   +0x187..+0x18c hkcdplanargeometrybooleanutil.cpp:1151  1 ins
//   +0x18d..+0x194 hkcdplanargeometrybooleanutil.cpp:1152  2 ins  calls ?classify@hkcdPlanarGeometry@@QEBA?AW4Orientation@hkcdPlanar
//   +0x195..+0x19d hkcdplanargeometrybooleanutil.cpp:1154  2 ins
//   +0x19e..+0x1b8 hkcdplanargeometrybooleanutil.cpp:1157  7 ins  calls ?split@hkcdPlanarGeometry@@QEAAXU?$hkHandle@I$0A@UPolygonIdD
//   +0x1b9..+0x1f0 hkcdplanargeometrybooleanutil.cpp:1160  15 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x1f1..+0x1f6 hkcdplanargeometrybooleanutil.cpp:1163  2 ins
//   +0x1f7..+0x1f9 hkcdplanargeometrybooleanutil.cpp:1160  1 ins
//   +0x1fa..+0x1fc hkcdplanargeometrybooleanutil.cpp:1162  1 ins
//   +0x1fd..+0x22e hkcdplanargeometrybooleanutil.cpp:1163  13 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x22f..+0x231 hkcdplanargeometrybooleanutil.cpp:1164  1 ins
//   +0x232..+0x234 hkcdplanargeometrybooleanutil.cpp:1163  1 ins
//   +0x235..+0x23c hkcdplanargeometrybooleanutil.cpp:1164  3 ins
//   +0x23d..+0x245 hkcdplanargeometrybooleanutil.cpp:1149  3 ins
//   +0x246..+0x24f hkcdplanargeometrybooleanutil.cpp:1147  3 ins
//   +0x250..+0x253 hkcdplanargeometrybooleanutil.cpp:1169  2 ins
//   +0x254..+0x281 hkcdplanargeometrybooleanutil.cpp:1171  11 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x282..+0x284 hkcdplanargeometrybooleanutil.cpp:1172  1 ins
//   +0x285..+0x287 hkcdplanargeometrybooleanutil.cpp:1171  1 ins
//   +0x288..+0x2a2 hkcdplanargeometrybooleanutil.cpp:1172  9 ins
//   +0x2a3..+0x2ae hkcdplanargeometrybooleanutil.cpp:1173  4 ins
//   +0x2af..+0x2c6 hkcdplanargeometrybooleanutil.cpp:1137  6 ins
//   +0x2c7..+0x2eb hkcdplanargeometrybooleanutil.cpp:1133  8 ins
//   +0x2ec..+0x2f7 hkcdplanargeometrybooleanutil.cpp:1180  3 ins  calls ?removePolygons@hkcdPlanarGeometry@@QEAAXAEBV?$hkArray@U?$hk
//   +0x2f8..+0x30d hkcdplanargeometrybooleanutil.cpp:1183  5 ins  calls ?_append@?$hkArrayBase@U?$hkHandle@I$0A@UPolygonIdDiscrimina
//   +0x30e..+0x324 hkcdplanargeometrybooleanutil.cpp:1184  5 ins  calls ?_append@?$hkArrayBase@U?$hkHandle@I$0A@UPolygonIdDiscrimina
//   +0x325..+0x394 hkcdplanargeometrybooleanutil.cpp:1185  30 ins  calls qword ptr [rax + 0x20], qword ptr [rax + 0x20]
//   +0x395..+0x3a6 hkcdplanargeometrybooleanutil.cpp:1122  3 ins  calls ?_append@?$hkArrayBase@U?$hkHandle@I$0A@UPolygonIdDiscrimina
//   +0x3a7..+0x3b3 hkcdplanargeometrybooleanutil.cpp:1185  8 ins
//   statement order: 1115 1119 1120 1127 1128 1127 1128 1129 1133 1135 1137 1135 1140 1141 1144 1146 1147 1146 1147 1149 1147 1151 1152 1151 1152 1151 1152 1154 1157 1160 1163 1160 1162 1163 1164 1163 1164 1149 1147 1169 1171 1172 1171 1172 1173 1137 1133 1180 1183 1184 1185 1122 1185
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdPlanarGeometryBooleanUtil.obj  (module hkcdPlanarGeometryBooleanUtil.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Geometry/Collide/DataStructures/Planar/CSG/hkcdPlanarGeometryBooleanUtil.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Collide/hkcdCollide.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.h:18
// types:      9 defined here, 3 forward-declared, 0 enums; UNRESOLVED: hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant (no class record in the PDB facts)
// no record:  hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant (the PDB facts have no class record; forward-declared only)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hkcdPlanarGeometryPrimitives {
    template<int V0> class Collection;
}
class hkCriticalSection;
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
    struct PolygonIdDiscriminant
    {
    };
    // 2014 SDK hkcdPlanarGeometryPrimitivesCollection.h:38-49 (LogMaxN = 28)
    enum { END_PAYLOAD_BIT = 29, END_PAYLOAD_FLAG = 1 << END_PAYLOAD_BIT, BLOCK_FLAGS_MASK = (unsigned int)(-1 << END_PAYLOAD_BIT), PAYLOAD_MASK = ~BLOCK_FLAGS_MASK };
    // 2014 SDK hkcdPlanarGeometryPolygonCollection.inl:153-163, Polygon::getBoundaryPlaneId .inl:35-37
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
    // 2014 SDK hkcdPlanarGeometryPolygonCollection.inl:12-14,41-44,86-90 (Polygon, getBoundaryPlaneId, getPolygon)
    struct Polygon
    {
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
// Havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.h:18  (size 0x1)
class hkcdPlanarGeometryBooleanUtil
{
public:
    static void addCoplanarPolygonsToMeshPairedIntersectionTest(hkcdPlanarGeometry & workingGeom, hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator> const & coplanarPolysIn, int numPolysOfA, hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator> & meshPolysOut);   // the target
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
    bool check2dIntersection(hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const & polygonId1, hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const & polygonId2) const;   // callee 0x141f09430
    hkcdPlanarGeometryPredicates::Orientation classify(hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> polygonId, hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> planeId) const;   // callee 0x141f06eb0
    void split(hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> polygonId, hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> h, hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> & insidePolyId, hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> & outsidePolyId);   // callee 0x141f07a60
    void removePolygons(hkArray<hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>,hkContainerHeapAllocator> const & polygonIds);   // callee 0x141f0ba40
    __forceinline int getNumBoundaryPlanes(hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> polyId) const { return m_polys->getNumBoundaryPlanes(polyId); }
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;   // 0x18
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;   // 0x20
    hkRefPtr<hkcdPlanarGeometry::VertexStorage> m_vertices;   // 0x28
};
// Havok/geometry/collide/datastructures/planar/hkcdplanarentity.h:22  (size 0x10)
class hkcdPlanarEntityDebugger : public hkReferencedObject
{
public:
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


// body: PDB line map (csg/hkcdplanargeometrybooleanutil.cpp:1115-1183) and the 2014 SDK declaration
// (hkcdPlanarGeometryBooleanUtil.h:66); inline helpers cited above
typedef hkHandle<unsigned int,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
typedef hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

void hkcdPlanarGeometryBooleanUtil::addCoplanarPolygonsToMeshPairedIntersectionTest(hkcdPlanarGeometry& workingGeom, hkArray<PolygonId,hkContainerHeapAllocator> const & coplanarPolysIn, int numPolysOfA, hkArray<PolygonId,hkContainerHeapAllocator>& meshPolysOut)
{
    const int numPolysOfB = coplanarPolysIn.getSize() - numPolysOfA;
    if (!numPolysOfA || !numPolysOfB)
    {
        meshPolysOut.append(coplanarPolysIn);
        return;
    }

    hkArray<PolygonId,hkContainerHeapAllocator> removeListIds, polyBToCutIds;
    polyBToCutIds.reserve(numPolysOfB * 3);
    polyBToCutIds.append(&coplanarPolysIn[numPolysOfA], numPolysOfB);

    for (int ipolyAId = 0; ipolyAId < numPolysOfA; ipolyAId++)
    {
        const PolygonId polyAId = coplanarPolysIn[ipolyAId];

        for (int ipolyBId = 0; ipolyBId < polyBToCutIds.getSize(); ipolyBId++)
        {
            PolygonId polyBId = polyBToCutIds[ipolyBId];
            const bool intersect = workingGeom.check2dIntersection(polyAId, polyBId);

            if (intersect)
            {
                const int numBoundsA = workingGeom.getNumBoundaryPlanes(polyAId);
                PolygonId lastPid = polyBId;

                for (int b = 0; b < numBoundsA; b++)
                {
                    const PlaneId splitPlaneId = workingGeom.m_polys->getPolygon(polyAId).getBoundaryPlaneId(b);
                    const hkcdPlanarGeometryPredicates::Orientation orientation = workingGeom.classify(polyBId, splitPlaneId);

                    if (orientation == hkcdPlanarGeometryPredicates::INTERSECT)
                    {
                        PolygonId polyIn, polyOut;
                        workingGeom.split(polyBId, splitPlaneId, polyIn, polyOut);

                        polyBToCutIds.pushBack(polyOut);

                        lastPid = polyIn;
                        removeListIds.pushBack(polyBId);
                        polyBId = polyIn;
                    }
                }

                if (lastPid.isValid())
                {
                    removeListIds.pushBack(lastPid);
                    polyBToCutIds.removeAt(ipolyBId);
                    ipolyBId--;
                }
            }
        }
    }

    workingGeom.removePolygons(removeListIds);

    meshPolysOut.append(coplanarPolysIn.begin(), numPolysOfA);
    meshPolysOut.append(polyBToCutIds.begin(), polyBToCutIds.getSize());
}

}   // namespace f4m_141fea3e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
