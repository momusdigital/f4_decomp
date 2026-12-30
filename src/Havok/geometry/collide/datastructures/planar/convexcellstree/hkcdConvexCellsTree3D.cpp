// Functions of Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <algorithm>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "shared/HeapAlloc.h"
#include "shared/hkArr.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

// @f4 0x141fd4f10  Havok/common/base/math/largeint/sse/hksseint64vector4.inl:349
// src: PC_PDB_2019 0x141ffccc0

extern "C" __m128i hkInt64Vector4Impl_vec2x64_max_hkcdConvexCellsTree3D(__m128i a, __m128i b)
{
    __m128i sa = _mm_shuffle_epi32(_mm_srai_epi32(a, 31), 0xf5);
    __m128i sb = _mm_shuffle_epi32(_mm_srai_epi32(b, 31), 0xf5);
    __m128i diff = _mm_sub_epi64(a, b);
    __m128i diffsign = _mm_xor_si128(sb, sa);
    __m128i sd = _mm_shuffle_epi32(_mm_srai_epi32(diff, 31), 0xf5);
    __m128i t0 = _mm_and_si128(b, sd);
    __m128i t1 = _mm_and_si128(b, sa);
    __m128i t2 = _mm_andnot_si128(sa, a);
    __m128i t3 = _mm_andnot_si128(sd, a);
    __m128i r0 = _mm_or_si128(t3, t0);
    __m128i r1 = _mm_or_si128(t2, t1);
    return _mm_or_si128(_mm_andnot_si128(diffsign, r0), _mm_and_si128(r1, diffsign));
}

// @f4 0x141fd5650  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D.cpp:26
namespace ns_hkcdConvexCellsTree3D_ctor_hkcdPlanarGeometry_bool {
struct hkcdConvexCellsTree3D {
    const void* vtable;
    uint8_t unk08[0x28 - 0x08];
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t m_buildCellConnectivity;
};

void hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D_3(hkcdConvexCellsTree3D* tree);

extern const char hkcdConvexCellsTree3D_vftable;

hkcdConvexCellsTree3D* hkcdConvexCellsTree3D_ctor_hkcdPlanarGeometry_bool(hkcdConvexCellsTree3D* tree, uint8_t geom, bool withConnectivity)
{
    hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D_3(tree);
    tree->vtable = &hkcdConvexCellsTree3D_vftable;
    tree->m_buildCellConnectivity = withConnectivity;
    tree->unk38 = 0;
    tree->unk30 = 0;
    tree->unk28 = 0;
    return tree;
}
}   // namespace ns_hkcdConvexCellsTree3D_ctor_hkcdPlanarGeometry_bool

// @f4 0x141fd56a0  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D.cpp:39
namespace ns_hkcdConvexCellsTree3D_ctor_hkcdConvexCellsCollection_hkcdPlanarGeometry {
class hkcdConvexCellsCollection;
class hkcdPlanarGeometry;
struct hkcdConvexCellsTree3D;
struct Object2;

struct hkcdConvexCellsTree3D
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m_buildCellConnectivity; // +0x40
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char hkcdConvexCellsTree3D_vftable[];
void hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D_2(void*, void*, void*, void*);

void* hkcdConvexCellsTree3D_ctor_hkcdConvexCellsCollection_hkcdPlanarGeometry(hkcdConvexCellsTree3D* apArg1, hkcdConvexCellsCollection* cells, hkcdPlanarGeometry* geom, Object2* other)
{
    hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D_2(apArg1, cells, geom, other);
    apArg1->m0 = hkcdConvexCellsTree3D_vftable;
    apArg1->m_buildCellConnectivity = other->m40;
    apArg1->m28 = other->m28;
    apArg1->m2c = other->m2c;
    apArg1->m30 = other->m30;
    apArg1->m34 = other->m34;
    apArg1->m38 = other->m38;
    apArg1->m3c = other->m3c;
    return apArg1;
}
}   // namespace ns_hkcdConvexCellsTree3D_ctor_hkcdConvexCellsCollection_hkcdPlanarGeometry

// @f4 0x141fd5700  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D.cpp:53
extern uint8_t hkcdConvexCellsTree3D_vftable[];
extern void hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D_2(void);

uint64_t * hkcdConvexCellsTree3D_ctor_hkcdConvexCellsCollection_bool(uint64_t *self,uint64_t cells,uint64_t geom,uint8_t withConnectivity)
{
  hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D_2();
  *(uint8_t *)(self + 8) = withConnectivity;
  *self = reinterpret_cast<uint64_t>(hkcdConvexCellsTree3D_vftable);
  self[5] = 0;
  self[6] = 0;
  self[7] = 0;
  return self;
}

// @f4 0x141fd5750  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D.cpp:67
namespace ns_hkcdConvexCellsTree3D_ctor {
struct hkcdConvexCellsTree3D;
struct Object2;

struct hkcdConvexCellsTree3D
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m_buildCellConnectivity; // +0x40
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char hkcdConvexCellsTree3D_vftable[];
void hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D(void*, void*);

void* hkcdConvexCellsTree3D_ctor(hkcdConvexCellsTree3D* apArg1, Object2* other)
{
    hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D(apArg1, other);
    apArg1->m0 = hkcdConvexCellsTree3D_vftable;
    apArg1->m_buildCellConnectivity = other->m40;
    apArg1->m28 = other->m28;
    apArg1->m2c = other->m2c;
    apArg1->m30 = other->m30;
    apArg1->m34 = other->m34;
    apArg1->m38 = other->m38;
    apArg1->m3c = other->m3c;
    return apArg1;
}
}   // namespace ns_hkcdConvexCellsTree3D_ctor

// @f4 0x141fd57b0  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D.cpp:152
namespace ns_hkcdConvexCellsTree3D_dtor {
struct hkcdConvexCellsTree3D;

class hkcdPlanarGeometry;
struct hkcdConvexCellsTree3D
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    hkcdPlanarGeometry* m_mesh; // +0x20
};

extern unsigned char hkcdConvexCellsTree3D_vftable[];
void hkcdConvexCellsTree_dtor_hkcdConvexCellsCollection(void*);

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

void hkcdConvexCellsTree3D_dtor(hkcdConvexCellsTree3D* apArg1)
{
    apArg1->m0 = hkcdConvexCellsTree3D_vftable;
    if (apArg1->m_mesh != 0)
    {
        HkRemoveReference(apArg1->m_mesh);
    }
    apArg1->m_mesh = 0;
    hkcdConvexCellsTree_dtor_hkcdConvexCellsCollection(apArg1);
}
}   // namespace ns_hkcdConvexCellsTree3D_dtor

// @f4 0x141fd6980  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D.cpp:160
namespace ns_hkcdConvexCellsTree3D_createBoundaryCell {
static const unsigned payloadMask = 0x1fffffff;
static const unsigned endPayload = 0x20000000;

static inline void setPayload(unsigned &word, unsigned value) {
    word = (word & ~payloadMask) | (value & payloadMask);
}
struct BoundaryCell {
    unsigned m_userData, m_flags, m_polygons[6];
};
struct BoundaryPolygon {
    unsigned m_materialId, m_posCellId, m_negCellId, m_supportId;
    enum { POLY_SURFACE_INVALID = 4 };
    void setBoundaryConnectivity(unsigned positive) {
        m_posCellId &= ~payloadMask;
        m_negCellId &= ~payloadMask;
        m_materialId &= ~payloadMask;
        m_posCellId |= (positive & payloadMask);
        m_materialId |= (POLY_SURFACE_INVALID & payloadMask);
    }
    struct Boundary {
        unsigned plane, vertex;
    } m_bounds[4];
};
struct PrimitiveCollection : hkReferencedObject {
    hkArray<unsigned> m_storage;
};
extern unsigned hkcdPlanarGeometryPrimitives_Collection_28_blockAlloc(PrimitiveCollection *self, unsigned &allocSizeOut);
struct hkcdConvexCellsCollection : PrimitiveCollection {
    struct CellIdDiscriminant;
    typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;

    CellId allocBoundaryCell() {
        unsigned words = 8;
        CellId id(hkcdPlanarGeometryPrimitives_Collection_28_blockAlloc(this, words));
        BoundaryCell *cell = reinterpret_cast<BoundaryCell *>(&m_storage[id.value()]);
        cell->m_flags = 0;
        cell->m_polygons[5] |= endPayload;
        return id;
    }
};
struct hkcdPlanarGeometryPolygonCollection : PrimitiveCollection {
    struct PolygonIdDiscriminant;
    typedef hkHandle<unsigned, 0, PolygonIdDiscriminant> PolygonId;
    BoundaryPolygon &accessPolygon(const PolygonId &id) {
        return *reinterpret_cast<BoundaryPolygon *>(&m_storage[id.value()]);
    }
    PolygonId allocQuad(int plane) {
        unsigned words = 12;
        PolygonId id(hkcdPlanarGeometryPrimitives_Collection_28_blockAlloc(this, words));
        BoundaryPolygon *poly = reinterpret_cast<BoundaryPolygon *>(&m_storage[id.value()]);
        setPayload(poly->m_supportId, plane);
        setPayload(poly->m_materialId, 0);
        poly->m_bounds[3].vertex |= endPayload;
        return id;
    }
};
typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;
typedef hkcdConvexCellsCollection::CellId CellId;
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometry : public hkcdPlanarEntity {
    hkcdPlanarGeometryPlanesCollection* m_planes;

  public:
    hkcdPlanarGeometryPolygonCollection *m_polys;
    void computePolygonApproxVertices(const PolygonId &);
    BoundaryPolygon *accessPolygon(const PolygonId &id) { return &m_polys->accessPolygon(id); }
    PolygonId addBoundaryQuad(int face) {
        PolygonId id = m_polys->allocQuad(face);
        BoundaryPolygon *poly = accessPolygon(id);
        for (int i = 0; i < 4; ++i)
            setPayload(poly->m_bounds[i].vertex, payloadMask);
        return id;
    }
};
class hkcdConvexCellsTree3D : public hkcdPlanarEntity {
    hkcdConvexCellsCollection *m_cells;
    hkcdPlanarGeometry *m_mesh;
    PolygonId m_boundingPolys[6];
    bool m_buildCellConnectivity;

  public:
    CellId createBoundaryCell();
};

// src: PC_PDB_2019 0x141fd6980
CellId hkcdConvexCellsTree3D::createBoundaryCell() {
    const CellId cellId = m_cells->allocBoundaryCell();
    BoundaryCell *cell = reinterpret_cast<BoundaryCell *>(&m_cells->m_storage[cellId.value()]);
    hkIntVector polyBounds[6];
    polyBounds[0].set(3, 5, 2, 4);
    polyBounds[1].set(3, 4, 2, 5);
    polyBounds[2].set(5, 1, 4, 0);
    polyBounds[3].set(5, 0, 4, 1);
    polyBounds[4].set(3, 0, 2, 1);
    polyBounds[5].set(3, 1, 2, 0);
    for (int i = 0; i < 6; ++i) {
        const PolygonId polyId = m_mesh->addBoundaryQuad(i);
        m_boundingPolys[i] = polyId;
        setPayload(cell->m_polygons[i], polyId.value());
        BoundaryPolygon *poly = m_mesh->accessPolygon(m_boundingPolys[i]);
        if (m_buildCellConnectivity)
            poly->setBoundaryConnectivity(cellId.value());
        for (int j = 0; j < 4; ++j)
            setPayload(poly->m_bounds[j].plane, polyBounds[i].getU32(j));
        m_mesh->computePolygonApproxVertices(m_boundingPolys[i]);
    }
    return cellId;
}
}   // namespace ns_hkcdConvexCellsTree3D_createBoundaryCell

// @f4 0x141fd6d30  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D.cpp:644
namespace ns_hkcdConvexCellsTree3D_collectSolidCells {
// Havok: collects the ids of all solid leaf cells of a convex cell tree.

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;






// src: Havok (class name)
class hkcdConvexCellsCollection : public hkReferencedObject {
public:
    // src: Havok (class name)
    struct CellIdDiscriminant;
    typedef hkHandle<uint32_t, 0, CellIdDiscriminant> CellId;

    enum {
        FREE_BLOCK_FLAG = 0x80000000,   // src: reasoned name
        LAST_WORD_FLAG = 0x40000000,    // src: reasoned name
        LEAF_FLAG = 2,                  // src: reasoned name
        SOLID_BIT = 2                   // src: reasoned name
    };

    // src: Havok (class name)
    struct Cell {
        uint32_t isLeaf() const { return m_flags & LEAF_FLAG; }  // src: reasoned name
        uint8_t getLabel() const { return uint8_t(m_flags >> SOLID_BIT); }  // src: reasoned name

        uint32_t m_header;  // src: reasoned name
        uint32_t m_flags;   // src: reasoned name
    };

    // src: reasoned name
    const Cell& getCell(CellId cellId) const
    {
        return reinterpret_cast<const Cell&>(m_storage[cellId.value()]);
    }

    // src: reasoned name
    CellId getNextCellId(CellId prevCellId) const
    {
        uint32_t id = prevCellId.value();
        const uint32_t endId = m_storage.getSize() - 4;
        do {
            const uint32_t* block = &m_storage[id];
            if ((block[0] & FREE_BLOCK_FLAG) == 0) {
                while ((m_storage[id++] & LAST_WORD_FLAG) == 0) {
                }
            } else {
                id += block[2];
            }
        } while (id < endId && (m_storage[id] & FREE_BLOCK_FLAG));
        return CellId(id < endId ? id : 0);
    }

    // src: reasoned name
    CellId getFirstCellId() const { return getNextCellId(CellId(0)); }

    hkArray<uint32_t> m_storage;  // src: reasoned name
};

// src: Havok (class name)
class hkcdConvexCellsTree3D : public hkReferencedObject {
public:
    typedef hkcdConvexCellsCollection::CellId CellId;
    typedef hkcdConvexCellsCollection::Cell Cell;

    // src: PC_PDB_2019 0x141fd6d30
    void collectSolidCells(hkArray<CellId, hkContainerHeapAllocator>& cellIdsOut) const;

    uint64_t m_debugger_m_pntr;
    hkcdConvexCellsCollection* m_cells;  // src: reasoned name
};

// src: PC_PDB_2019 0x141fd6d30
void hkcdConvexCellsTree3D::collectSolidCells(hkArray<CellId, hkContainerHeapAllocator>& cellIdsOut) const
{
    for (CellId cellId = m_cells->getFirstCellId(); cellId.isValid(); cellId = m_cells->getNextCellId(cellId)) {
        const Cell& cell = m_cells->getCell(cellId);
        if (cell.isLeaf() && (cell.getLabel() & 1)) {
            cellIdsOut.pushBack(cellId);
        }
    }
}
}   // namespace ns_hkcdConvexCellsTree3D_collectSolidCells

// @f4 0x141fdab70  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkcdConvexCellsCollection {
struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkcdConvexCellsCollection(hkMemoryAllocator* object, int& reqNumInOut)
{
    int scaled = reqNumInOut * 4;
    void* result = object->bufAlloc(&scaled);
    reqNumInOut = scaled / 4;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkcdConvexCellsCollection

// @f4 0x141fdac30  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkcdConvexCellsCollection {
// src: PC_PDB_2019 0x141fdac30

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


namespace hkTrait {
template <int N>
struct TraitBool {};
}

struct hkcdConvexCellsCollection {
    struct CellIdDiscriminant {};
};



class hkArrayUtil {
public:
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);
};

template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>) {
    for (int i = n - 1; i >= 0; --i) {
        t[i].~T();
    }
}

template void hkArrayUtil::destruct<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> >(
    hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>* t,
    int n,
    hkTrait::TraitBool<0>);
}   // namespace ns_hkArrayUtil_destruct_hkcdConvexCellsCollection

// @f4 0x141fdacb0  Havok/common/base/math/largeint/hkInt64Vector4.inl:49
namespace ns_hkInt64Vector4_getIndexOfMaxComponent_3 {
extern "C" const __m128 hkVector4fComparison_maskToComparison_28_hkcdConvexCellsTree3D;
extern "C" const unsigned char hkVector4Comparison_maskToFirstIndex_2[];

struct __declspec(align(32)) hkQuadUlong {
    __m128i m_quad[2];
};

class hkInt64Vector4
{
public:
    hkQuadUlong m_quad;

    template <int N>
    __int64 horizontalMax() const;

    template <int N>
    int getIndexOfMaxComponent() const;
};

// src: PC_PDB_2019 0x141fdacb0
template <>
int hkInt64Vector4::getIndexOfMaxComponent<3>() const
{
    __int64 hmax = horizontalMax<3>();
    int low = (int)hmax;
    int high = (int)(hmax >> 32);
    __m128i hmaxVec = _mm_set_epi32(high, low, high, low);

    __m128 cmp0 = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad.m_quad[0], hmaxVec));
    __m128 cmp1 = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad.m_quad[1], hmaxVec));
    __m128 lo = _mm_shuffle_ps(cmp0, cmp1, 0x88);
    __m128 hi = _mm_shuffle_ps(cmp0, cmp1, 0xdd);
    __m128 eq = _mm_and_ps(hi, lo);
    __m128 masked = _mm_and_ps(eq, hkVector4fComparison_maskToComparison_28_hkcdConvexCellsTree3D);
    int mask = _mm_movemask_ps(masked);
    return hkVector4Comparison_maskToFirstIndex_2[mask];
}
}   // namespace ns_hkInt64Vector4_getIndexOfMaxComponent_3

// @f4 0x141fdae40  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkIntVector {
// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl,
// Common/Base/Math/Vector/hkIntVector.h, Common/Base/Math/Types/Sse/hkSseMathTypes.h, Common/Base/Types/hkBaseTypes.h

typedef unsigned int hkUint32;
typedef __m128i hkQuadUint;


namespace hkAlgorithm
{
    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i, j;
        T str;
    begin:
        i = h;
        j = d;

        str = pArr[(d + h) >> 1];

        do
        {
            while (cmpLess(pArr[j], str))
            {
                j++;
            }
            while (cmpLess(str, pArr[i]))
            {
                i--;
            }

            if (i >= j)
            {
                if (i != j)
                {
                    T zal;
                    T& pi = pArr[i];
                    T& pj = pArr[j];
                    zal = pi;
                    pi = pj;
                    pj = zal;
                }

                i--;
                j++;
            }
        } while (j <= i);

        if (d < i)
        {
            quickSortRecursive(pArr, d, i, cmpLess);
        }

        if (j < h)
        {
            d = j;
            goto begin;
        }
    }
}

// src: f4decomp symbol map (the target's own decorated name: this instantiation)
template void hkAlgorithm::quickSortRecursive<hkIntVector, hkUint32 (*)(const hkIntVector&, const hkIntVector&)>(
    hkIntVector* pArr, int d, int h, hkUint32 (*cmpLess)(const hkIntVector&, const hkIntVector&));
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkIntVector

// @f4 0x141fdb0a0  Havok/common/base/algorithm/sort/hkSort.h:251
namespace ns_hkAlgorithm_removeDuplicatesFromSortedList_hkIntVector {

namespace hkAlgorithm
{
    // Keeps the first of each run of equal elements; returns the new count.
    // src: PC_PDB_2019 0x141fdb0a0
    template<typename T, typename EQUAL>
    int removeDuplicatesFromSortedList(T* __restrict elements, int numElements, EQUAL eq)
    {
        if (numElements == 0)
        {
            return 0;
        }
        int unique = 0;
        for (int i = 1; i < numElements; i++)
        {
            if (!eq(elements[unique], elements[i]))
            {
                unique++;
                elements[unique] = elements[i];
            }
        }
        return unique + 1;
    }

    template int removeDuplicatesFromSortedList<hkIntVector, unsigned int (*)(const hkIntVector&, const hkIntVector&)>(
        hkIntVector* __restrict elements, int numElements, unsigned int (*equal)(const hkIntVector&, const hkIntVector&));
}
}   // namespace ns_hkAlgorithm_removeDuplicatesFromSortedList_hkIntVector

// @f4 0x141fdb160  Havok/common/base/container/array/hkarray.inl:540
namespace ns_hkArray_ctor_hkcdConvexCellsCollection {
class LocalAllocator;

// The heap every buffer's block comes from.
class Allocator;

extern LocalAllocator hkContainerHeapAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(hkMemoryAllocator& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.bufAlloc(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray* hkArray_ctor_hkcdConvexCellsCollection(ItemArray* array, int n)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray::kNotOwned);
    int size = n;
    uint32_t* block = n != 0
        ? ItemArray::Allocate(*reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc)), n)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = n != 0 ? n : static_cast<int>(ItemArray::kNotOwned);
    return array;
}
}   // namespace ns_hkArray_ctor_hkcdConvexCellsCollection

// @f4 0x141fdb4f0  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.inl:29
namespace ns_hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D_2 {
typedef uint32_t hkUint32;
typedef uint16_t hkUint16;



template <class T> class hkRefPtr
{
public:
	hkRefPtr(T* e)
	{
		if (e)
			e->addReference();
		m_pntr = e;
	}

	T* m_pntr;
};


class hkcdPlanarEntity : public hkReferencedObject
{
public:
	hkcdPlanarEntity(hkcdPlanarEntityDebugger* debugger) : m_debugger(debugger) {}
	virtual ~hkcdPlanarEntity();

	hkcdPlanarEntityDebugger* getDebugger() const { return m_debugger.m_pntr; }

	hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;
};

class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarGeometryPolygonCollection;

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
	struct VertexStorage;

	hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;
	hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
	hkRefPtr<VertexStorage> m_vertices;
};

class hkcdConvexCellsCollection : public hkReferencedObject
{
public:
	struct Cell;
	struct CellIdDiscriminant;
};


template <class Cell, class CellId, class CellCollection> class hkcdConvexCellsTree : public hkcdPlanarEntity
{
public:
	hkcdConvexCellsTree(CellCollection* cells, hkcdPlanarGeometry* geom);
	virtual ~hkcdConvexCellsTree();

	hkRefPtr<CellCollection> m_cells;
	hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

// src: PC_PDB_2019 0x141fdb4f0
template <class Cell, class CellId, class CellCollection>
hkcdConvexCellsTree<Cell, CellId, CellCollection>::hkcdConvexCellsTree(CellCollection* cells, hkcdPlanarGeometry* geom)
	: hkcdPlanarEntity(geom->getDebugger()), m_cells(cells), m_mesh(geom)
{
}

template hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>,
                             hkcdConvexCellsCollection>::hkcdConvexCellsTree(hkcdConvexCellsCollection* cells, hkcdPlanarGeometry* geom);
}   // namespace ns_hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D_2

// @f4 0x141fdb5b0  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.inl:16
namespace ns_hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D_3 {
struct hkcdPlanarGeometry;
struct Object2;
struct Object3;
struct hkMemoryAllocator;
struct Object5;

struct hkcdPlanarGeometry
{
    uint8_t pad0[0x10];
    hkcdPlanarEntityDebugger* m_debugger_m_pntr; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual Object5* blockAlloc(int);
};

struct Object5
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkcdPlanarEntity_vftable[];
extern unsigned char hkcdConvexCellsCollection_vftable[];
extern unsigned char hkcdConvexCellsTree_vftable_hkcdConvexCellsCollection[];
void* hkcdPlanarGeometryPrimitives_Collection_28_clear(Object5*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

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

void* hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D_3(Object2* apArg1, hkcdPlanarGeometry* geom)
{
    void* value = geom->m_debugger_m_pntr;
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkcdPlanarEntity_vftable;
    if (value != 0)
    {
        HkAddReference(value);
    }
    apArg1->m10 = value;
    apArg1->m0 = hkcdConvexCellsTree_vftable_hkcdConvexCellsCollection;
    (&apArg1->m18)[0] = 0;
    HkAddReference(geom);
    apArg1->m20 = geom;
    Object3* result = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object5* result2 = result->m58->blockAlloc(0xd90);
    Object5* value6;
    if (result2 != 0)
    {
        result2->m8 = 0xffff0001;
        result2->m10 = 0;
        result2->m18 = 0;
        result2->m1c = 0x80000000;
        result2->m0 = hkcdConvexCellsCollection_vftable;
        hkcdPlanarGeometryPrimitives_Collection_28_clear(result2);
        value6 = result2;
    }
    else
    {
        value6 = 0;
    }
    if (apArg1->m18 != 0 && apArg1->m18 != value6)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = value6;
    return apArg1;
}
}   // namespace ns_hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_Cell_CellIdDiscriminant_hkcdConvexCellsTree3D_3

// @f4 0x141fdb700  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_PolygonIdDiscriminant {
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
void hkInplaceArray_dtor_hkHandle(ValueBuffer* buffer)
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
}   // namespace ns_hkInplaceArray_dtor_PolygonIdDiscriminant

// @f4 0x141fdb760  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_268435455_512 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fdb760)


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
}   // namespace ns_hkInplaceArray_dtor_268435455_512

// @f4 0x141fdb7c0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_dtor_268435455_1024 {
// src: PC_PDB_2019 0x140060630 (twin 0x141fdb7c0)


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
}   // namespace ns_hkInplaceArray_dtor_268435455_1024

// @f4 0x141fdb820  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkIntVector_128_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141fdb820)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};


template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_hkIntVector_128_hkContainerHeapAllocator_dtor

// @f4 0x141fdb880
namespace ns_hkcdConvexCellsTree_dtor_hkcdConvexCellsCollection {
struct Object;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    void* m18;
    void* m20;
};

extern unsigned char hkBaseObject_vftable[];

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

void* hkcdConvexCellsTree_dtor_hkcdConvexCellsCollection(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    (&apArg1->m20)[0] = 0;
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    (&apArg1->m18)[0] = 0;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    (&apArg1->m10)[0] = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkcdConvexCellsTree_dtor_hkcdConvexCellsCollection

// @f4 0x141fdb980  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_operator_delete_hkcdConvexCellsCollection {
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

void hkArrayBase_operator_delete_hkcdConvexCellsCollection(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_operator_delete_hkcdConvexCellsCollection

// @f4 0x141fdb9c0  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h:28
namespace ns_hkcdConvexCellsTree_operator_delete_hkcdConvexCellsCollection {
// src: PC_PDB_2019 0x141fdb9c0
// hkcdConvexCellsTree<...>::operator delete

// The thread-local memory router of the Havok memory system.
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Memory interface of the Havok memory system: the third entry of the table
// frees a block of the given size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int numBytesIn) = 0;
    virtual void BlockFree(void* p, int numBytesIn) = 0;
};


// Per-thread entry of the Havok memory system.
class hkMemoryRouter
{
public:
    static hkMemoryRouter* GetInstance()
    {
        return static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkLifoAllocator stack;                  // 0x00
    hkMemoryAllocator* temp;                // 0x50
    hkMemoryAllocator* heap;                // 0x58
    hkMemoryAllocator* debug;               // 0x60
    hkMemoryAllocator* solver;              // 0x68
    void* userData;                         // 0x70
    unsigned int refObjLocalStore;          // 0x78
};

class hkcdConvexCellsCollection
{
public:
    struct Cell;
    struct CellIdDiscriminant;
};


template <class CELL, class HANDLE, class COLLECTION>
class hkcdConvexCellsTree
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

// The block handed out for a tree node: its byte size sits at 0x0A, 0xFFFF
// marks a block too large to have been taken from the small-block pool.
struct hkcdConvexCellsTreeBlock
{
    unsigned __int64 header;    // 0x00
    unsigned short kind;        // 0x08
    unsigned short size;        // 0x0A
};

template <>
void hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell,
                         hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>,
                         hkcdConvexCellsCollection>::operator delete(void* p, unsigned __int64 nbytes)
{
    const hkcdConvexCellsTreeBlock* block = static_cast<const hkcdConvexCellsTreeBlock*>(p);
    unsigned int size = static_cast<unsigned int>(nbytes);
    if (block->size != 0xFFFF)
        size = block->size;

    hkMemoryRouter::GetInstance()->heap->BlockFree(p, static_cast<int>(size));
}
}   // namespace ns_hkcdConvexCellsTree_operator_delete_hkcdConvexCellsCollection

// @f4 0x141fdba10  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdConvexCellsTree3D_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141fdbac0
namespace ns_hkArray_scalar_deleting_dtor_hkcdConvexCellsCollection {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;


extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};


hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkArray_scalar_deleting_dtor_hkcdConvexCellsCollection

// @f4 0x141fdbb40
namespace ns_hkcdConvexCellsTree_scalar_deleting_dtor_hkcdConvexCellsCollection {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdConvexCellsTree_dtor_hkcdConvexCellsCollection(void* self);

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
    hkcdConvexCellsTree_dtor_hkcdConvexCellsCollection(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkcdConvexCellsTree_scalar_deleting_dtor_hkcdConvexCellsCollection

// @f4 0x141fdbba0
namespace ns_hkcdConvexCellsTree3D_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdConvexCellsTree3D_dtor(void* self);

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
    hkcdConvexCellsTree3D_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkcdConvexCellsTree3D_scalar_deleting_dtor

// @f4 0x141fdbc00  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_expandBy_hkcdPlanarGeometryPolygonCollection {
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
    // src: PC_PDB_2019 0x141fdbc00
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


template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
};

typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;

template PolygonId* hkArrayBase<PolygonId>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_expandBy_hkcdPlanarGeometryPolygonCollection

// @f4 0x141fdbc70  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkIntVector_expandBy {

class hkIntVector
{
public:
    __m128i m_quad;
};

template <class T> struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T* _expandBy(hkMemoryAllocator& alloc, int n);
};

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

// src: PC_PDB_2019 0x141fdbc70
template <>
hkIntVector* hkArrayBase<hkIntVector>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int grown = cap * 2;
        hkResult r = hkArrayUtil::_reserve(alloc, this, newSize < grown ? grown : newSize, 0x10);
    }
    m_size += n;
    return m_data + oldSize;
}
}   // namespace ns_hkArrayBase_hkIntVector_expandBy

// @f4 0x141fdbce0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_expandOne_hkcdConvexCellsCollection {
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
}   // namespace ns_hkArrayBase_expandOne_hkcdConvexCellsCollection

// @f4 0x141fdbd40  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_hkcdConvexCellsCollection {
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

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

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

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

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

template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkcdConvexCellsCollection
{
public:
    struct CellIdDiscriminant
    {
    };
};

// src: PC_PDB_2019 0x141fdbd40
template <>
void hkArrayBase<hkHandle<unsigned int, 0x0u, hkcdConvexCellsCollection::CellIdDiscriminant>>::_pushBack(hkMemoryAllocator& alloc, hkHandle<unsigned int, 0x0u, hkcdConvexCellsCollection::CellIdDiscriminant> const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkHandle<unsigned int, 0x0u, hkcdConvexCellsCollection::CellIdDiscriminant>)));
    hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 0x0u, hkcdConvexCellsCollection::CellIdDiscriminant>>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_pushBack_hkcdConvexCellsCollection

// @f4 0x141fdbd90  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_hkcdPlanarSolid {
class hkMemoryAllocator;
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
    template <class T> static void construct(T* t, int n, const T& tcopy) {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};
namespace hkcdPlanarSolid { struct NodeIdDiscriminant; }
template <class T, T INVALID, class D>
struct hkHandle {
    T m_value;
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
typedef hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant> NodeId;

// src: PC_PDB_2019 0x141fdbd90
template <>
void hkArrayBase<NodeId>::_pushBack(hkMemoryAllocator& alloc, const NodeId& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(NodeId));
    hkArrayUtil::construct(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_pushBack_hkcdPlanarSolid

// @f4 0x141fdbde0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hkcdConvexCellsCollection {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fdbde0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_reserve_hkcdConvexCellsCollection

// @f4 0x141fdbe40  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_hkcdConvexCellsCollection {
// src: PC_PDB_2019 0x1417607b0 (twin 0x141fdbe40)

extern "C" void* hkContainerHeapAllocator_s_alloc;


struct CellData {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};


extern "C" void hkArrayUtil_reserve(hkResult* out, hkMemoryAllocator& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase {
    CellData* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_setSize_hkcdConvexCellsCollection(hkMemoryAllocator& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData));
        }
        int numDestruct = m_size - n;
        CellData* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData();
        }
        int numConstruct = n - m_size;
        CellData* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new ((q + i)) CellData();
        }
        m_size = n;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc, int n) {
    a->hkArrayBase_setSize_hkcdConvexCellsCollection(alloc, n);
}
}   // namespace ns_hkArrayBase_setSize_hkcdConvexCellsCollection

// @f4 0x141fdbf40  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkIntVector_setSize_hkcdConvexCellsTree3D {
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141fdbf40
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
}   // namespace ns_hkArrayBase_hkIntVector_setSize_hkcdConvexCellsTree3D

// @f4 0x141fdc4e0  Havok/geometry/collide/datastructures/planar/memory/hkcdConvexCellsCollection.inl:136
namespace ns_hkcdConvexCellsCollection_allocCell {

namespace hkcdPlanarGeometryPrimitives
{
    template <int N>
    class Collection
    {
    public:
        virtual ~Collection();
        unsigned int blockAlloc(unsigned int& allocSize);

        void* m_pad;
        unsigned int* m_data;
    };
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct CellIdDiscriminant {};
    typedef hkHandle<unsigned int, 0, CellIdDiscriminant> CellId;

    // src: PC_PDB_2019 0x141fdc4e0
    CellId allocCell(int numBoundaryPolys);
};

// src: PC_PDB_2019 0x141fdc4e0
hkcdConvexCellsCollection::CellId hkcdConvexCellsCollection::allocCell(int numBoundaryPolys)
{
    size_t s = (size_t)numBoundaryPolys + 2;
    unsigned int allocSize = (unsigned int)s < 4 ? 4 : (unsigned int)s;
    CellId id(blockAlloc(allocSize));
    unsigned int* cell = &m_data[(int)id.m_value];
    cell[1] = 0;
    cell[numBoundaryPolys + 1] |= 0x20000000;
    return id;
}
}   // namespace ns_hkcdConvexCellsCollection_allocCell

// @f4 0x141fdc980  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_expandBy_hkcdPlanarGeometryPolygonCollection {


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
    // src: PC_PDB_2019 0x141fdc980
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};


class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
};

typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;

template PolygonId* hkArray<PolygonId, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_expandBy_hkcdPlanarGeometryPolygonCollection

// @f4 0x141fdc9f0  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_expandBy {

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


class hkIntVector
{
public:
    __m128i m_quad;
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
    // src: PC_PDB_2019 0x141fdc9f0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkIntVector* hkArray<hkIntVector, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_expandBy

// @f4 0x141fdca60  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_CellIdDiscriminant {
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
    // src: PC_PDB_2019 0x141fdca60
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


class hkcdConvexCellsCollection
{
public:
    struct CellIdDiscriminant;
};

typedef hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> CellIdArray;
template CellIdArray& hkArray<CellIdArray, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_CellIdDiscriminant

// @f4 0x141fdcac0  Havok/geometry/collide/datastructures/planar/memory/hkcdConvexCellsCollection.inl:177
namespace ns_hkcdConvexCellsCollection_freeCell {
namespace hkcdPlanarGeometryPrimitives {
template <int NumBits>
class Collection : public hkReferencedObject {
public:
    void blockFree(unsigned index, unsigned count);

protected:
    enum { EndOfBlock = 0x20000000 };
    hkArray<unsigned, hkContainerHeapAllocator> m_storage;
};
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28> {
public:
    struct CellIdDiscriminant;
    typedef hkHandle<unsigned, 0, CellIdDiscriminant> CellId;
    void freeCell(CellId cell);
};

// src: PC_PDB_2019 0x141fdcac0
void hkcdConvexCellsCollection::freeCell(CellId cellId)
{
    const unsigned first = cellId.value();
    unsigned end = first;
    const unsigned* words = m_storage.begin() + first;
    unsigned flags;
    do {
        flags = *words++ & EndOfBlock;
        ++end;
    } while (!flags);
    blockFree(first, end - first);
}
}   // namespace ns_hkcdConvexCellsCollection_freeCell

// @f4 0x141fdce20  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkcdConvexCellsCollection {
// src: PC_PDB_2019 0x141fdce20
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdConvexCellsCollection { public: struct CellIdDiscriminant; };



template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned int, 0u, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 0u, hkcdConvexCellsCollection::CellIdDiscriminant>& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned int, 0u, hkcdConvexCellsCollection::CellIdDiscriminant>));
    }
    std::copy_n(&e, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hkcdConvexCellsCollection

// @f4 0x141fdce70  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkcdPlanarSolid {
// src: PC_PDB_2019 0x141fdce70
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdPlanarSolid { public: struct NodeIdDiscriminant; };



template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned int, 4294967295u, hkcdPlanarSolid::NodeIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 4294967295u, hkcdPlanarSolid::NodeIdDiscriminant>& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned int, 4294967295u, hkcdPlanarSolid::NodeIdDiscriminant>));
    }
    std::copy_n(&e, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hkcdPlanarSolid

// @f4 0x141fdcf00  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_reserve_hkcdConvexCellsCollection {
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
    uint8_t unk00[16];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141fdcf00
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
}   // namespace ns_hkArray_reserve_hkcdConvexCellsCollection

// @f4 0x141fdd0e0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_setSize_hkcdConvexCellsTree3D {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141fdd0e0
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
}   // namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_setSize_hkcdConvexCellsTree3D

// @f4 0x141fdd1c0  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D.cpp:531
struct hkIntVectorData
{
    __m128i values;     // three integer coordinates
};

// Sort order of the integer vertices in hkcdConvexCellsTree3D::computeCellVertices: by the third coordinate, then the second, then the first.
unsigned int hkcdConvexCellsTreeImpl_vectorLess(const hkIntVectorData& left, const hkIntVectorData& right)
{
    const __m128i leftValues = left.values;
    const __m128i rightValues = right.values;
    const int equalMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(rightValues, leftValues))) & 3;
    const int lessMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(rightValues, leftValues))) & 7;
    return (0xfaf8faf0u >> ((lessMask << 2) | equalMask)) & 1;     // the table holds the answer for every combination of the masks
}
