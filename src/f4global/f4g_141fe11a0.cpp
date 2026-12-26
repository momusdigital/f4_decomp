// src: PDB facts (Mathisto, PC_PDB_2019) layouts via Geiger-1 hklayout + Havok 2014.1 SDK (cited below); repairTJunctions 0x141fe11a0.
// SDK cites (Source\Geometry\Collide\DataStructures\Planar): Geometry\hkcdVertexGeometry.h (Vertex/Line/Edge/VPolygon, EdgeIdConstants),
//   Geometry\hkcdVertexGeometry.inl (Edge::set, VPolygon getters/setters, VPolygonCollectionBase::alloc, getNumBoundaryEdges,
//   getFirstPolygonId/getNextPolygonId, getEdge, getEdgeVertex<I>), Memory\hkcdPlanarGeometryPrimitivesCollection.h Block +
//   Memory\hkcdPlanarGeometryPrimitivesCollection.inl getNextAllocatedAddress.
// Devices: __declspec(novtable) on Collection<28> and VPolygonCollectionBase (so the inline VPolygonCollectionBase() wrapper stores no vptr; the game's
//   0x141fdd950 constructor does its own stores); Collection<28> is written here with its own vptr/refcount fields instead of the hkReferencedObject base
//   (same layout) so no hkReferencedObject constructor stores precede that call; FUN_141fdd950 / FUN_141fe8790 (VertexLinePair::less) / FUN_141fe96b0
//   (hkArray<Edge>::swap, folded with the Line instance) are declared extern for names the symbol map lacks.
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkcdVertexGeometry::repairTJunctions (0x141fe11a0, 2110 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?repairTJunctions@hkcdVertexGeometry@@QEAAXXZ
// signature:  public: void __cdecl hkcdVertexGeometry::repairTJunctions(void)
// params:     (none)
// locals:     polyAabbs, vertexLines, colinearGroups, newPolys, newPolyEdges, newEdges  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141fe2e30 hkcdVertexGeometryImpl::computePolygonsAabbs
// callee:     0x141fe30d0 hkcdVertexGeometryImpl::findEdgeLinesContainingVertex  (by address: FUN_141fe30d0)
// callee:     0x141fe5740 hkAlgorithm::quickSortRecursive<hkcdVertexGeometryImpl::VertexLinePair,bool (__cdecl*)(hkcdVertexGeometryImpl::VertexLinePair const & __ptr64,hkcdVertexGeometryImpl::VertexLinePair const & __ptr64)>
// callee:     0x1414d7140 hkArrayUtil::_reserve
// callee:     0x141fe3f10 hkcdVertexGeometryImpl::sortColinearVertices  (by address: FUN_141fe3f10)
// callee:     0x141fdd950 hkcdVertexGeometry::VPolygonCollectionBase::VPolygonCollectionBase  (by address: FUN_141fdd950)
// callee:     0x1414d7200 hkArrayUtil::_reserveMore
// callee:     0x141f18920 hkcdPlanarGeometryPrimitives::Collection<28>::blockAlloc
// callee:     0x141fe96b0 hkArray<hkcdVertexGeometry::Line,hkContainerHeapAllocator>::swap  (by address: FUN_141fe96b0)
// callee:     0x141f03fc0 hkcdPlanarGeometryPrimitives::Collection<28>::copy
// callee:     0x141fe2e30 hkcdVertexGeometryImpl::computePolygonsAabbs  (by address: FUN_141fe2e30)
//   note:     hkcdVertexGeometryImpl::computePolygonsAabbs (?computePolygonsAabbs@hkcdVertexGeometryImpl@@YAXAEBVhkcdVertexGeometry@@AEAV?$hkArray@UAabbInt@hk1AxisSweep@@UhkContainerHeapAllocator@@@@@Z): compiler-generated or unparsed; call it by that name
//   note:     hkAlgorithm::quickSortRecursive<hkcdVertexGeometryImpl::VertexLinePair,bool (__cdecl*)(hkcdVertexGeometryImpl::VertexLinePair const & __ptr64,hkcdVertexGeometryImpl::VertexLinePair const & __ptr64)> is a function template instance: void __cdecl hkAlgorithm::quickSortRecursive<struct hkcdVertexGeometryImpl::VertexLinePair,bool (__cdecl*)(struct hkcdVertexGeometryImpl::VertexLinePair const & __ptr64,struct hkcdVertexGeometryImpl::VertexLinePair const & __ptr64)>(struct hkcdVertexGeometryImpl::VertexLinePair * __ptr64,int,int,bool (__cdecl*)(struct hkcdVertexGeometryImpl::VertexLinePair const & __ptr64,struct hkcdVertexGeometryImpl::VertexLinePair const & __ptr64))
//   note:     hkArrayUtil::_reserve is a member of the shared hkArrayUtil: public: static struct hkResult __cdecl hkArrayUtil::_reserve(class hkMemoryAllocator &,void *,int,int)
//   note:     hkArrayUtil::_reserveMore is a member of the shared hkArrayUtil: public: static void __cdecl hkArrayUtil::_reserveMore(class hkMemoryAllocator &,void *,int)
// vcalls:     through vtable slots +0x20 (slot 4)
//   vtable:   hkcdPlanarEntity: virtuals not declared: hkcdPlanarEntity adds slot 4 (+0x20), extractGeometry
//   vtable:   hkcdPlanarEntityDebugger: no vftable symbol for hkcdPlanarEntityDebugger in the symbol map
//   vtable:   hkcdPlanarGeometryPlanesCollection: virtuals declared in vftable order (1 entries)
//   vtable:   hkcdPlanarGeometryPrimitives::Collection<28>: no vftable symbol for hkcdPlanarGeometryPrimitives::Collection<28> in the symbol map
//   vtable:   hkcdVertexGeometry: virtuals not declared: base hkcdPlanarEntity has none here either
//   vtable:   hkcdVertexGeometry::VPolygonCollection: base hkcdVertexGeometry::VPolygonCollectionBase: base hkcdPlanarGeometryPrimitives::Collection<28> has no readable vftable
//   vtable:   hkcdVertexGeometry::VPolygonCollectionBase: base hkcdPlanarGeometryPrimitives::Collection<28> has no readable vftable
// lines:      109 statement groups from the dev PDB line table (1.10.155 rva 0x1fe1190, relocations only)
//   +0x00..+0x2d hkcdvertexgeometry.cpp:761  11 ins
//   +0x2e..+0x30 hkcdvertexgeometry.cpp:766  1 ins
//   +0x31..+0x3c hkcdvertexgeometry.cpp:767  3 ins
//   +0x3d..+0x4e hkcdvertexgeometry.cpp:766  3 ins
//   +0x4f..+0x53 hkcdvertexgeometry.cpp:767  1 ins  calls ?computePolygonsAabbs@hkcdVertexGeometryImpl@@YAXAEBVhkcdVer
//   +0x54..+0x57 hkcdvertexgeometry.cpp:772  1 ins
//   +0x58..+0x6c hkcdvertexgeometry.cpp:770  4 ins
//   +0x6d..+0x7f hkcdvertexgeometry.cpp:773  4 ins
//   +0x80..+0x9a hkcdvertexgeometry.cpp:775  8 ins  calls FUN_141fe30d0
//   +0x9b..+0xc1 hkcdvertexgeometry.cpp:779  9 ins  calls ??$quickSortRecursive@UVertexLinePair@hkcdVertexGeometryImpl
//   +0xc2..+0xc5 hkcdvertexgeometry.cpp:783  1 ins
//   +0xc6..+0xcd hkcdvertexgeometry.cpp:784  2 ins
//   +0xce..+0xd0 hkcdvertexgeometry.cpp:786  1 ins
//   +0xd1..+0xdd hkcdvertexgeometry.cpp:784  2 ins
//   +0xde..+0x115 hkcdvertexgeometry.cpp:786  12 ins  calls ?_reserve@hkArrayUtil@@SA?AUhkResult@@AEAVhkMemoryAllocator@
//   +0x116..+0x118 hkcdvertexgeometry.cpp:789  1 ins
//   +0x119..+0x11c hkcdvertexgeometry.cpp:786  1 ins
//   +0x11d..+0x12f hkcdvertexgeometry.cpp:790  6 ins
//   +0x130..+0x139 hkcdvertexgeometry.cpp:793  2 ins
//   +0x13a..+0x13d hkcdvertexgeometry.cpp:795  2 ins
//   +0x13e..+0x141 hkcdvertexgeometry.cpp:799  1 ins
//   +0x142..+0x148 hkcdvertexgeometry.cpp:800  2 ins
//   +0x149..+0x153 hkcdvertexgeometry.cpp:790  4 ins
//   +0x154..+0x157 hkcdvertexgeometry.cpp:803  1 ins
//   +0x158..+0x164 hkcdvertexgeometry.cpp:807  4 ins
//   +0x165..+0x168 hkcdvertexgeometry.cpp:809  1 ins
//   +0x169..+0x16d hkcdvertexgeometry.cpp:810  1 ins
//   +0x16e..+0x176 hkcdvertexgeometry.cpp:812  2 ins
//   +0x177..+0x179 hkcdvertexgeometry.cpp:810  1 ins
//   +0x17a..+0x192 hkcdvertexgeometry.cpp:812  7 ins  calls FUN_141fe3f10, FUN_141fdd950
//   +0x193..+0x1a8 hkcdvertexgeometry.cpp:821  5 ins
//   +0x1a9..+0x1c1 hkcdvertexgeometry.cpp:818  5 ins
//   +0x1c2..+0x1d3 hkcdvertexgeometry.cpp:819  3 ins
//   +0x1d4..+0x24f hkcdvertexgeometry.cpp:821  30 ins
//   +0x250..+0x25a hkcdvertexgeometry.cpp:824  3 ins
//   +0x25b..+0x260 hkcdvertexgeometry.cpp:825  2 ins
//   +0x261..+0x264 hkcdvertexgeometry.cpp:824  1 ins
//   +0x265..+0x280 hkcdvertexgeometry.cpp:825  8 ins
//   +0x281..+0x284 hkcdvertexgeometry.cpp:828  1 ins
//   +0x285..+0x287 hkcdvertexgeometry.cpp:825  1 ins
//   +0x288..+0x2c4 hkcdvertexgeometry.cpp:828  14 ins  calls ?_reserve@hkArrayUtil@@SA?AUhkResult@@AEAVhkMemoryAllocator@
//   +0x2c5..+0x2c7 hkcdvertexgeometry.cpp:831  1 ins
//   +0x2c8..+0x2cc hkcdvertexgeometry.cpp:828  1 ins
//   +0x2cd..+0x2d8 hkcdvertexgeometry.cpp:831  3 ins
//   +0x2d9..+0x2ef hkcdvertexgeometry.cpp:828  5 ins
//   +0x2f0..+0x2f6 hkcdvertexgeometry.cpp:834  1 ins
//   +0x2f7..+0x2f9 hkcdvertexgeometry.cpp:836  1 ins
//   +0x2fa..+0x2fb hkcdvertexgeometry.cpp:837  1 ins
//   +0x2fc..+0x300 hkcdvertexgeometry.cpp:835  1 ins
//   +0x301..+0x303 hkcdvertexgeometry.cpp:837  1 ins
//   +0x304..+0x307 hkcdvertexgeometry.cpp:835  1 ins
//   +0x308..+0x30a hkcdvertexgeometry.cpp:837  1 ins
//   +0x30b..+0x318 hkcdvertexgeometry.cpp:836  3 ins
//   +0x319..+0x341 hkcdvertexgeometry.cpp:837  13 ins
//   +0x342..+0x343 hkcdvertexgeometry.cpp:838  1 ins
//   +0x344..+0x348 hkcdvertexgeometry.cpp:837  1 ins
//   +0x349..+0x377 hkcdvertexgeometry.cpp:838  15 ins
//   +0x378..+0x37a hkcdvertexgeometry.cpp:841  1 ins
//   +0x37b..+0x37f hkcdvertexgeometry.cpp:838  1 ins
//   +0x380..+0x383 hkcdvertexgeometry.cpp:841  1 ins
//   +0x384..+0x389 hkcdvertexgeometry.cpp:844  2 ins
//   +0x38a..+0x38f hkcdvertexgeometry.cpp:842  2 ins
//   +0x390..+0x3b0 hkcdvertexgeometry.cpp:845  11 ins
//   +0x3b1..+0x3c6 hkcdvertexgeometry.cpp:846  8 ins
//   +0x3c7..+0x3d4 hkcdvertexgeometry.cpp:851  4 ins
//   +0x3d5..+0x3e1 hkcdvertexgeometry.cpp:852  4 ins
//   +0x3e2..+0x3ea hkcdvertexgeometry.cpp:853  2 ins
//   +0x3eb..+0x3ff hkcdvertexgeometry.cpp:851  4 ins
//   +0x400..+0x406 hkcdvertexgeometry.cpp:855  2 ins
//   +0x407..+0x40b hkcdvertexgeometry.cpp:857  1 ins
//   +0x40c..+0x413 hkcdvertexgeometry.cpp:856  1 ins
//   +0x414..+0x425 hkcdvertexgeometry.cpp:857  4 ins
//   +0x426..+0x42a hkcdvertexgeometry.cpp:858  1 ins
//   +0x42b..+0x46f hkcdvertexgeometry.cpp:857  17 ins
//   +0x470..+0x475 hkcdvertexgeometry.cpp:858  2 ins
//   +0x476..+0x479 hkcdvertexgeometry.cpp:860  1 ins
//   +0x47a..+0x47c hkcdvertexgeometry.cpp:858  1 ins
//   +0x47d..+0x481 hkcdvertexgeometry.cpp:860  1 ins
//   +0x482..+0x484 hkcdvertexgeometry.cpp:858  1 ins
//   +0x485..+0x4bc hkcdvertexgeometry.cpp:860  13 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   ... 29 more groups
//   statement order: 761 766 767 766 767 772 770 773 775 779 783 784 786 784 786 789 786 790 793 795 799 800 790 803 807 809 810 812 810 812 821 818 819 821 824 825 824 825 828 825 828 831 828 831 828 834 836 837 835 837 835 837 836 837 838 837 838 841 838 841
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: DAT_14382a4d0). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator DAT_14382a4d0
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkcdVertexGeometry.obj  (module hkcdVertexGeometry.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Geometry/Collide/DataStructures/Planar/Geometry/hkcdVertexGeometry.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuGeometry/Collide/hkcdCollide.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h:17
// types:      15 defined here, 1 forward-declared, 0 enums
// renamed:    hkcdPlanarGeometryPrimitives::Plane -> hkcdPlanarGeometryPrimitives_Plane (its bare name is also a shared-header type; decorated names bind by the original, but f4lint would REFUSE it)
// renamed:    hkcdVertexGeometry::Vertex -> hkcdVertexGeometry_Vertex (its bare name is also a shared-header type; nothing binds by it)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#include "hkPlanarPrelude.h"

namespace hkcdPlanarGeometryPrimitives {
    template<int V0> class Collection;
}
struct _LIST_ENTRY;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
class hkCriticalSection;
class hkcdPlanarEntity;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
namespace hkcdPlanarGeometryPrimitives {
    struct hkcdPlanarGeometryPrimitives_Plane;
}
class hkcdVertexGeometry;
extern "C" void FUN_141fdd950(void* self);   // hkcdVertexGeometry::VPolygonCollectionBase::VPolygonCollectionBase (PDB 1.10.155; not in the symbol map)
namespace hk1AxisSweep { struct AabbInt { int m_data[8]; }; }
class hkcdVertexGeometry;
namespace hkcdVertexGeometryImpl {
    struct VertexLinePair;
    void computePolygonsAabbs(const hkcdVertexGeometry& geomIn, hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>& polyAabbsOut);
}
// Havok/geometry/collide/datastructures/planar/hkcdplanarentity.h:45  (size 0x18)
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    // virtual list not emitted: hkcdPlanarEntity adds slot 4 (+0x20), extractGeometry
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;   // 0x10
};
namespace hkcdPlanarGeometryPrimitives {
    // Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h:19  (size 0xd90)
    template<> class __declspec(novtable) Collection<28>
    {
    public:
        // virtual list not emitted: no vftable symbol for hkcdPlanarGeometryPrimitives::Collection<28> in the symbol map
        virtual ~Collection() {}
        unsigned short m_memSizeAndFlags;
        short m_referenceCount;
        Collection() : m_storage(hkFinishLoadedObjectFlag()) {}
        unsigned int blockAlloc(unsigned int & allocSizeOut);   // callee 0x141f18920
        void copy(hkcdPlanarGeometryPrimitives::Collection<28> const & other);   // callee 0x141f03fc0
        hkArray<int,hkContainerHeapAllocator> m_storage;   // 0x10
        unsigned int m_primaryBitmap;   // 0x20
        unsigned int m_secondaryBitmaps[26];   // 0x24
        unsigned int m_freeBlocks[26][32];   // 0x8c
        enum { MIN_BLOCK_SIZE = 4, END_PAYLOAD_FLAG = 0x20000000, END_BLOCK_FLAG = 0x40000000, FREE_BLOCK_FLAG = 0x80000000, BLOCK_FLAGS_MASK = 0xe0000000, PAYLOAD_MASK = 0x1fffffff, INVALID_BLOCK_ADDR = 0 };
        // 2014 SDK hkcdPlanarGeometryPrimitivesCollection.h Block, .inl getNextAllocatedAddress
        struct Block
        {
            __forceinline int isAllocated() const { return !isFree(); }
            __forceinline int isFree() const { const unsigned int f = (m_prevBlockAddr & FREE_BLOCK_FLAG); return f; }
            __forceinline unsigned int getSize() const { return m_size; }
            unsigned int m_prevBlockAddr;
            unsigned int m_nextBlockAddr;
            unsigned int m_size;
            unsigned int m_endTerminator;
        };
        __forceinline const Block* getFreeBlock(unsigned int blockAddr) const { return reinterpret_cast<const Block*>(&m_storage[blockAddr]); }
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
    };
}
// Havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h:17  (size 0xde0)
class hkcdVertexGeometry : public hkcdPlanarEntity
{
public:
    struct Edge;
    struct Line;
    struct VPolygonCollection;
    class VPolygonCollectionBase;
    struct hkcdVertexGeometry_Vertex;
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;
    struct LineIdDiscriminant {};
    typedef hkHandle<unsigned int,0xFFFFFFFFU,LineIdDiscriminant> LineId;
    struct EdgeIdDiscriminant {};
    typedef hkHandle<unsigned int,0xFFFFFFFFU,EdgeIdDiscriminant> EdgeId;
    enum EdgeIdConstants { NUM_BITS_EDGE_ID = 28, FLIPPED_EDGE_BIT = NUM_BITS_EDGE_ID, FLIPPED_EDGE_FLAG = 1 << FLIPPED_EDGE_BIT };
    struct VPolygonIdDiscriminant {};
    typedef hkHandle<unsigned int,0,VPolygonIdDiscriminant> VPolygonId;
    // 2014 SDK hkcdVertexGeometry.h:131-176, .inl VPolygon
    struct VPolygon
    {
        __forceinline unsigned int getMaterialId() const { return m_materialId & 0x1fffffff; }
        __forceinline unsigned int getUserData() const { return m_userData & 0x1fffffff; }
        __forceinline void setMaterialId(int mtlId) { m_materialId = (mtlId & 0x1fffffff) | (m_materialId & 0xe0000000); }
        __forceinline void setUserData(unsigned int userData) { m_userData = (m_userData & 0xe0000000) | (userData & 0x1fffffff); }
        __forceinline EdgeId getBoundaryEdgeId(int i) const { return EdgeId((&m_userData)[1 + i] & 0x1fffffff); }
        __forceinline void setBoundaryEdgeId(int i, EdgeId pid) { unsigned int& p = (&m_userData)[1 + i]; p = (p & 0xe0000000) | (pid.valueUnchecked() & 0x1fffffff); }
        unsigned int m_materialId;
        unsigned int m_userData;
    };
    // Havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h:28  (size 0x20)
    struct hkcdVertexGeometry_Vertex
    {
        hkIntVector m_planes;   // 0x0
        hkIntVector m_pos;   // 0x10
    };
    // Havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h:57  (size 0x10)
    struct Line
    {
        hkIntVector m_data;   // 0x0
    };
    // Havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h:97  (size 0x10)
    struct Edge
    {
        __forceinline void set(int vtxA, int vtxB, LineId lineId, EdgeId edgeId)
        {
            hkIntVector v; v.set(vtxA, vtxB, lineId.valueUnchecked(), edgeId.valueUnchecked());
            m_data.setSortS32<2, HK_SORT_ASCENDING>(v);
        }
        __forceinline int getStartVertex() const { return m_data.getComponent<0>(); }
        __forceinline int getVertex(int I) const { return m_data.getComponent(I); }
        __forceinline LineId getLineId() const { return LineId(m_data.getComponent<2>()); }
        hkIntVector m_data;   // 0x0
    };
    // Havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h:129  (size 0xd90)
    class __declspec(novtable) VPolygonCollectionBase : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
    public:
        // virtual list not emitted: base hkcdPlanarGeometryPrimitives::Collection<28> has no readable vftable
        VPolygonCollectionBase() : Collection<28>() { FUN_141fdd950(this); }
        __forceinline VPolygonId alloc(unsigned int materialId, unsigned int userData, int numEdges)
        {
            unsigned int allocSize = hkMath::max2<unsigned int>(MIN_BLOCK_SIZE, (sizeof(VPolygon) / sizeof(int)) + numEdges);
            const VPolygonId polyId(blockAlloc(allocSize));
            VPolygon& poly = *reinterpret_cast<VPolygon*>(&m_storage[polyId.value()]);
            poly.setMaterialId(materialId);
            poly.setUserData(userData);
            unsigned int* edges = reinterpret_cast<unsigned int*>(&poly.m_userData);
            edges[numEdges] |= END_PAYLOAD_FLAG;
            return polyId;
        }
    };
    // Havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h:189  (size 0xd90)
    struct VPolygonCollection : public hkcdVertexGeometry::VPolygonCollectionBase
    {
        // virtual list not emitted: base hkcdVertexGeometry::VPolygonCollectionBase: base hkcdPlanarGeometryPrimitives::Collection<28> has no readable vftable
        __forceinline const VPolygon& getPolygon(VPolygonId polyId) const { return *reinterpret_cast<const VPolygon*>(&m_storage[polyId.value()]); }
        __forceinline VPolygon& accessPolygon(VPolygonId polyId) { return *reinterpret_cast<VPolygon*>(&m_storage[polyId.value()]); }
        __forceinline int getNumBoundaryEdges(VPolygonId polyId) const
        {
            const int* planes = &m_storage[polyId.value() + 1];
            int count = 0;
            while (!(planes[count++] & END_PAYLOAD_FLAG)) {}
            return count - 1;
        }
        __forceinline VPolygonId getFirstPolygonId() const { return getNextPolygonId(VPolygonId(INVALID_BLOCK_ADDR)); }
        __forceinline VPolygonId getNextPolygonId(VPolygonId polyId) const { return VPolygonId(getNextAllocatedAddress(polyId.valueUnchecked())); }
    };
    // virtual list not emitted: base hkcdPlanarEntity has none here either
    void repairTJunctions();   // the target
    __forceinline const Edge& getEdge(EdgeId edgeId) const { return m_edges[edgeId.value() & (~FLIPPED_EDGE_FLAG)]; }
    template <int I> __forceinline int getEdgeVertex(EdgeId edgeId) const
    {
        const int edgeIdx = edgeId.value();
        const Edge& edge = m_edges[edgeIdx & (~FLIPPED_EDGE_FLAG)];
        const int vtxIdx = ((edgeIdx >> FLIPPED_EDGE_BIT) ^ I) & 1;
        return edge.getVertex(vtxIdx);
    }
    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;   // 0x18
    hkArray<hkcdVertexGeometry::hkcdVertexGeometry_Vertex,hkContainerHeapAllocator> m_vertices;   // 0x20
    hkArray<hkcdVertexGeometry::Line,hkContainerHeapAllocator> m_lines;   // 0x30
    hkArray<hkcdVertexGeometry::Edge,hkContainerHeapAllocator> m_edges;   // 0x40
    hkcdVertexGeometry::VPolygonCollection m_polys;   // 0x50
};
// Havok/geometry/collide/datastructures/planar/hkcdplanarentity.h:22  (size 0x10)
class hkcdPlanarEntityDebugger : public hkReferencedObject
{
public:
    // virtual list not emitted: no vftable symbol for hkcdPlanarEntityDebugger in the symbol map
};
// Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h:21  (size 0x40)
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkcdPlanarGeometryPlanesCollection();   // slot 0 (+0x0)
    hkVector4f m_offsetAndScale;   // 0x10
    hkArray<hkcdPlanarGeometryPrimitives::hkcdPlanarGeometryPrimitives_Plane,hkContainerHeapAllocator> m_planes;   // 0x20
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;   // 0x30
    hkCriticalSection* m_criticalAccess;   // 0x38
};
namespace hkcdPlanarGeometryPrimitives {
    // Havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h:59  (size 0x40)
    struct hkcdPlanarGeometryPrimitives_Plane
    {
        hkInt64Vector4 m_iEqn;   // 0x0
        hkVector4d m_dEqn;   // 0x20
    };
}
// winnt.h:17231  (size 0x28)
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;   // 0x0
    long LockCount;   // 0x8
    long RecursionCount;   // 0xc
    void* OwningThread;   // 0x10
    void* LockSemaphore;   // 0x18
    unsigned __int64 SpinCount;   // 0x20
};
// havok/source/common/base/thread/criticalsection/hkcriticalsection.h:56  (size 0x28)
class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;   // 0x0
};
// winnt.h:993  (size 0x10)
struct _LIST_ENTRY
{
    _LIST_ENTRY* Flink;   // 0x0
    _LIST_ENTRY* Blink;   // 0x8
};
// winnt.h:17198  (size 0x30)
struct _RTL_CRITICAL_SECTION_DEBUG
{
    unsigned short Type;   // 0x0
    unsigned short CreatorBackTraceIndex;   // 0x2
    _RTL_CRITICAL_SECTION* CriticalSection;   // 0x8
    _LIST_ENTRY ProcessLocksList;   // 0x10
    unsigned long EntryCount;   // 0x20
    unsigned long ContentionCount;   // 0x24
    unsigned long Flags;   // 0x28
    unsigned short CreatorBackTraceIndexHigh;   // 0x2c
    unsigned short SpareWORD;   // 0x2e
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkcdVertexGeometry hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 3552 ? 1 : -1];
typedef char hkl_off0_m_planes[offsetof(hkl_t0, m_planes) == 24 ? 1 : -1];
typedef char hkl_off0_m_vertices[offsetof(hkl_t0, m_vertices) == 32 ? 1 : -1];
typedef char hkl_off0_m_lines[offsetof(hkl_t0, m_lines) == 48 ? 1 : -1];
typedef char hkl_off0_m_edges[offsetof(hkl_t0, m_edges) == 64 ? 1 : -1];
typedef char hkl_off0_m_polys[offsetof(hkl_t0, m_polys) == 80 ? 1 : -1];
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
typedef hkcdPlanarGeometryPrimitives::hkcdPlanarGeometryPrimitives_Plane hkl_t4;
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
typedef hkcdVertexGeometry::hkcdVertexGeometry_Vertex hkl_t7;
typedef char hkl_size7[sizeof(hkl_t7) == 32 ? 1 : -1];
typedef char hkl_off7_m_planes[offsetof(hkl_t7, m_planes) == 0 ? 1 : -1];
typedef char hkl_off7_m_pos[offsetof(hkl_t7, m_pos) == 16 ? 1 : -1];
typedef hkcdVertexGeometry::Line hkl_t8;
typedef char hkl_size8[sizeof(hkl_t8) == 16 ? 1 : -1];
typedef char hkl_off8_m_data[offsetof(hkl_t8, m_data) == 0 ? 1 : -1];
typedef hkcdVertexGeometry::Edge hkl_t9;
typedef char hkl_size9[sizeof(hkl_t9) == 16 ? 1 : -1];
typedef char hkl_off9_m_data[offsetof(hkl_t9, m_data) == 0 ? 1 : -1];
typedef hkcdVertexGeometry::VPolygonCollection hkl_t10;
typedef char hkl_size10[sizeof(hkl_t10) == 3472 ? 1 : -1];
typedef hkcdVertexGeometry::VPolygonCollectionBase hkl_t11;
typedef char hkl_size11[sizeof(hkl_t11) == 3472 ? 1 : -1];
typedef hkcdPlanarGeometryPrimitives::Collection<28> hkl_t12;
typedef char hkl_size12[sizeof(hkl_t12) == 3472 ? 1 : -1];
typedef char hkl_off12_m_storage[offsetof(hkl_t12, m_storage) == 16 ? 1 : -1];
typedef char hkl_off12_m_primaryBitmap[offsetof(hkl_t12, m_primaryBitmap) == 32 ? 1 : -1];
typedef char hkl_off12_m_secondaryBitmaps[offsetof(hkl_t12, m_secondaryBitmaps) == 36 ? 1 : -1];
typedef char hkl_off12_m_freeBlocks[offsetof(hkl_t12, m_freeBlocks) == 140 ? 1 : -1];
typedef _RTL_CRITICAL_SECTION_DEBUG hkl_t13;
typedef char hkl_size13[sizeof(hkl_t13) == 48 ? 1 : -1];
typedef char hkl_off13_Type[offsetof(hkl_t13, Type) == 0 ? 1 : -1];
typedef char hkl_off13_CreatorBackTraceIndex[offsetof(hkl_t13, CreatorBackTraceIndex) == 2 ? 1 : -1];
typedef char hkl_off13_CriticalSection[offsetof(hkl_t13, CriticalSection) == 8 ? 1 : -1];
typedef char hkl_off13_ProcessLocksList[offsetof(hkl_t13, ProcessLocksList) == 16 ? 1 : -1];
typedef char hkl_off13_EntryCount[offsetof(hkl_t13, EntryCount) == 32 ? 1 : -1];
typedef char hkl_off13_ContentionCount[offsetof(hkl_t13, ContentionCount) == 36 ? 1 : -1];
typedef char hkl_off13_Flags[offsetof(hkl_t13, Flags) == 40 ? 1 : -1];
typedef char hkl_off13_CreatorBackTraceIndexHigh[offsetof(hkl_t13, CreatorBackTraceIndexHigh) == 44 ? 1 : -1];
typedef char hkl_off13_SpareWORD[offsetof(hkl_t13, SpareWORD) == 46 ? 1 : -1];
typedef _LIST_ENTRY hkl_t14;
typedef char hkl_size14[sizeof(hkl_t14) == 16 ? 1 : -1];
typedef char hkl_off14_Flink[offsetof(hkl_t14, Flink) == 0 ? 1 : -1];
typedef char hkl_off14_Blink[offsetof(hkl_t14, Blink) == 8 ? 1 : -1];

namespace hkcdVertexGeometryImpl
{
    struct VertexLinePair
    {
        int m_vtxId;
        hkcdVertexGeometry::LineId m_lineId;
    };
}
namespace hkAlgorithm
{
    template<typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}
extern "C" bool FUN_141fe8790(const hkcdVertexGeometryImpl::VertexLinePair& vA, const hkcdVertexGeometryImpl::VertexLinePair& vB);   // hkcdVertexGeometryImpl::VertexLinePair::less (PDB 1.10.155; not in the symbol map)
extern "C" void FUN_141fe30d0(const hkcdVertexGeometry* geom, const hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator>& polyAabbs, int vi, hkArray<hkcdVertexGeometryImpl::VertexLinePair,hkContainerHeapAllocator>& out);
extern "C" void FUN_141fe3f10(const hkcdVertexGeometry* geom, hkcdVertexGeometryImpl::VertexLinePair* pairs, int n);

extern "C" void FUN_141fe96b0(void* self, hkArray<hkcdVertexGeometry::Edge,hkContainerHeapAllocator>& other);   // hkArray<Edge/Line,hkContainerHeapAllocator>::swap (identical code folded; PDB 1.10.155 names the Line instance)

void hkcdVertexGeometry::repairTJunctions()
{
    typedef hkcdVertexGeometryImpl::VertexLinePair VertexLinePair;

    hkArray<hk1AxisSweep::AabbInt,hkContainerHeapAllocator> polyAabbs;
    hkcdVertexGeometryImpl::computePolygonsAabbs(*this, polyAabbs);

    hkArray<VertexLinePair,hkContainerHeapAllocator> vertexLines;
    {
        const int numVerts = m_vertices.getSize();
        for (int vi = 0; vi < numVerts; vi++)
        {
            FUN_141fe30d0(this, polyAabbs, vi, vertexLines);
        }
        if (vertexLines.getSize() > 1)
        {
            hkAlgorithm::quickSortRecursive(&vertexLines[0], 0, vertexLines.getSize() - 1, &FUN_141fe8790);
        }
    }

    const int numLines = m_lines.getSize();
    hkArray<int,hkContainerHeapAllocator> colinearGroups;
    {
        colinearGroups.setSize(numLines + 1);

        const int numVertexLines = vertexLines.getSize();
        LineId prevLineId = LineId::invalid();
        for (int k = 0; k < numVertexLines; k++)
        {
            const VertexLinePair& crtPair = vertexLines[k];
            const LineId crtLineId = crtPair.m_lineId;

            if (prevLineId != crtLineId)
            {
                colinearGroups[crtLineId.value()] = k;
                prevLineId = crtLineId;
            }
        }
        colinearGroups[numLines] = numVertexLines;
    }

    for (int ei = 0; ei < numLines; ei++)
    {
        const int si = colinearGroups[ei];
        const int numVerts = colinearGroups[ei + 1] - si;

        FUN_141fe3f10(this, &vertexLines[si], numVerts);
    }

    {
        VPolygonCollection newPolys;
        hkArray<Edge,hkContainerHeapAllocator> newEdges;
        hkArray<EdgeId,hkContainerHeapAllocator> newPolyEdges;

        for (VPolygonId srcPolyId = m_polys.getFirstPolygonId(); srcPolyId.isValid(); srcPolyId = m_polys.getNextPolygonId(srcPolyId))
        {
            const VPolygon& srcPoly = m_polys.getPolygon(srcPolyId);
            const int numSrcEdges = m_polys.getNumBoundaryEdges(srcPolyId);

            newPolyEdges.setSize(0);

            for (int crt = 0; crt < numSrcEdges; crt++)
            {
                const EdgeId srcEdgeId = srcPoly.getBoundaryEdgeId(crt);
                const Edge& srcEdge = getEdge(srcEdgeId);
                const LineId lineId = srcEdge.getLineId();
                const int startVtx = getEdgeVertex<0>(srcEdgeId);
                const int endVtx = getEdgeVertex<1>(srcEdgeId);

                int sIdx = colinearGroups[lineId.value()];
                int eIdx = sIdx;
                {
                    const int idxMax = colinearGroups[lineId.value() + 1];
                    for (; sIdx < idxMax; sIdx++) { if (vertexLines[sIdx].m_vtxId == startVtx) { break; } }
                    for (; eIdx < idxMax; eIdx++) { if (vertexLines[eIdx].m_vtxId == endVtx) { break; } }
                }

                const int dIdx = (eIdx > sIdx) ? 1 : -1;
                const int numVertsToAdd = dIdx * (eIdx - sIdx);
                for (int i = 0; i < numVertsToAdd; i++)
                {
                    const int vtxIdA = vertexLines[sIdx].m_vtxId; sIdx += dIdx;
                    const int vtxIdB = vertexLines[sIdx].m_vtxId;
                    Edge edgeAB; edgeAB.set(vtxIdA, vtxIdB, lineId, EdgeId(newEdges.getSize()));
                    const EdgeId eid(newEdges.getSize() | ((edgeAB.getStartVertex() == vtxIdA) ? 0 : FLIPPED_EDGE_FLAG));

                    newEdges.pushBack(edgeAB);
                    newPolyEdges.pushBack(eid);
                }
            }

            const int numDstEdges = newPolyEdges.getSize();
            const VPolygonId dstPolyId = newPolys.alloc(srcPoly.getMaterialId(), srcPoly.getUserData(), numDstEdges);
            VPolygon& dstPoly = newPolys.accessPolygon(dstPolyId);

            for (int k = numDstEdges - 1; k >= 0; k--)
            {
                dstPoly.setBoundaryEdgeId(k, newPolyEdges[k]);
            }
        }

        FUN_141fe96b0(&m_edges, newEdges);
        m_polys.copy(newPolys);
    }
}