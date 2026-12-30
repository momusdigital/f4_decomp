// Functions of Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <emmintrin.h>
#include <cstdint>
#include <type_traits>
#include <xmmintrin.h>
#include "havok_base.h"
#include <Windows.h>
#include <algorithm>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HashSlot.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "shared/hkRefObj.h"
#include "shared/hkSignal.h"
#include "shared/hkArr.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "fields/hkcdPlanarCsgOperand.h"
#include "fields/hkcdConvexCellsCollection.h"
#include "types/hkcdPlanarGeometry.h"
#include "types/hkcdPlanarSolid.h"
#include "types/hkDataObjectImpl.h"
#include "types/hkbEventPayload.h"

// @f4 0x141efb600  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:223
namespace ns_hkcdPlanarCsgOperand_GeomSource_ctor_int {
struct hkcdPlanarCsgOperand;
struct GeomSource;

struct hkcdPlanarCsgOperand
{
    uint8_t pad0[0x10];
    void* m10;
};

struct GeomSource
{
    void* m0;
    int m8;
    int mc;
    int m10;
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

void* hkcdPlanarCsgOperand_GeomSource_ctor_int(GeomSource* apArg1, const hkcdPlanarCsgOperand& operand, int nbMatIds)
{
    if (operand.m10 != 0)
    {
        HkAddReference(operand.m10);
    }
    apArg1->m0 = operand.m10;
    (&apArg1->mc)[0] = nbMatIds;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_hkcdPlanarCsgOperand_GeomSource_ctor_int

// @f4 0x141efb660  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:230
namespace ns_hkcdPlanarCsgOperand_GeomSource_ctor_hkFinishLoadedObjectFlag {
namespace hkcdPlanarCsgOperand {
class GeomSource {
public:
    GeomSource(class hkFinishLoadedObjectFlag);
};
}

hkcdPlanarCsgOperand::GeomSource::GeomSource(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkcdPlanarCsgOperand_GeomSource_ctor_hkFinishLoadedObjectFlag

// @f4 0x141efb670  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:246
namespace ns_hkcdPlanarCsgOperand_GeomSource_dtor {



class hkcdPlanarCsgOperand {
public:
    // The geometry an operand was built from.  src: PC_PDB_2019 0x141efb670
    struct GeomSource {
        ~GeomSource();

        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_materialOffset;
        int m_numMaterialIds;
        unsigned int m_flipPolygons;
    };
};

// src: PC_PDB_2019 0x141efb670
hkcdPlanarCsgOperand::GeomSource::~GeomSource()
{
}
}   // namespace ns_hkcdPlanarCsgOperand_GeomSource_dtor

// @f4 0x141efb6e0  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:187
extern uint8_t hkcdPlanarCsgOperand_vftable[];

uint64_t * hkcdPlanarCsgOperand_ctor(uint64_t *self)
{
  *(uint32_t *)(self + 1) = 0xffff0001;
  *self = reinterpret_cast<uint64_t>(hkcdPlanarCsgOperand_vftable);
  self[2] = 0;
  self[3] = 0;
  self[4] = 0;
  self[5] = 0;
  *(uint32_t *)(self + 6) = 0;
  *(uint32_t *)&((fields::hkcdPlanarCsgOperand *)self)->m_geomSources_m_capacityAndFlags = 0x80000000;
  self[7] = 0;
  return self;
}

// @f4 0x141efb720  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:198
namespace ns_hkcdPlanarCsgOperand_ctor_hkFinishLoadedObjectFlag {

template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pObj(nullptr) {}
    hkRefPtr& operator=(T* pObj)
    {
        m_pObj = pObj;
        return *this;
    }

    T* m_pObj;
};

class hkcdPlanarCsgOperand
{
public:
    hkcdPlanarCsgOperand(hkFinishLoadedObjectFlag flag);
    virtual ~hkcdPlanarCsgOperand();

    unsigned char m_unused_0008[0x30];      // +0x08
    hkRefPtr<void> m_regions;               // +0x38
};

// src: PC_PDB_2019 0x141efb720
hkcdPlanarCsgOperand::hkcdPlanarCsgOperand(hkFinishLoadedObjectFlag flag)
    : m_regions()
{
    if (flag.m_finishing)
        m_regions = nullptr;
}
}   // namespace ns_hkcdPlanarCsgOperand_ctor_hkFinishLoadedObjectFlag

// @f4 0x141efbb10  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:336
namespace ns_hkcdPlanarCsgOperand_getPlanesCollection {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarGeometry
{
public:
    uint8_t unknown000[0x18];
    hkcdPlanarGeometryPlanesCollection* planesCollection;
};

class hkcdPlanarSolid
{
public:
    uint8_t unknown000[0x20];
    hkcdPlanarGeometryPlanesCollection* planesCollection;
};

class hkcdConvexCellsTree3D
{
public:
    uint8_t unknown000[0x20];
    hkcdPlanarGeometry* geometry;
};

class hkcdPlanarCsgOperand
{
public:
    const hkcdPlanarGeometryPlanesCollection* getPlanesCollection() const;

    uint8_t unknown000[0x10];
    hkcdPlanarGeometry* geometry;
    uint8_t unknown018[0x8];
    hkcdPlanarSolid* solid;
    uint8_t unknown028[0x10];
    hkcdConvexCellsTree3D* regions;
};

const hkcdPlanarGeometryPlanesCollection* hkcdPlanarCsgOperand::getPlanesCollection() const
{
    if (solid != NULL)
        return solid->planesCollection;
    if (geometry != NULL)
        return geometry->planesCollection;
    if (regions != NULL)
        return regions->geometry->planesCollection;
    return NULL;
}
}   // namespace ns_hkcdPlanarCsgOperand_getPlanesCollection

// @f4 0x141efbb50  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:271
namespace ns_hkcdPlanarCsgOperand_setPlanesCollection {
class hkcdPlanarGeometryPlanesCollection;
struct hkcdPlanarCsgOperand;
struct hkcdConvexCellsTree3D;

struct hkcdPlanarCsgOperand
{
    uint8_t pad0[0x10];
    void* m_geometry; // +0x10
    void* m_danglingGeometry; // +0x18
    void* m_solid; // +0x20
    uint8_t pad28[0x10];
    hkcdConvexCellsTree3D* m_regions; // +0x38
    void setPlanesCollection(void* apArg2, void* apArg3);
};

class hkcdPlanarGeometry;
struct hkcdConvexCellsTree3D
{
    uint8_t pad0[0x20];
    hkcdPlanarGeometry* m_mesh; // +0x20
};

void hkcdPlanarGeometry_setPlanesCollection(void*, void*, void*);
void hkcdPlanarSolid_setPlanesCollection(void*, void*, void*, int);

void hkcdPlanarCsgOperand::setPlanesCollection(void* newPlanes, void* planeRemapTable)
{
    if (m_geometry != 0)
    {
        hkcdPlanarGeometry_setPlanesCollection(m_geometry, newPlanes, planeRemapTable);
    }
    if (m_danglingGeometry != 0)
    {
        hkcdPlanarGeometry_setPlanesCollection(m_danglingGeometry, newPlanes, planeRemapTable);
    }
    if (m_solid != 0)
    {
        hkcdPlanarSolid_setPlanesCollection(m_solid, newPlanes, planeRemapTable, 0);
    }
    if (m_regions != 0)
    {
        hkcdPlanarGeometry_setPlanesCollection(m_regions->m_mesh, newPlanes, planeRemapTable);
    }
}
}   // namespace ns_hkcdPlanarCsgOperand_setPlanesCollection

// @f4 0x141efbbd0  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:304
namespace ns_hkcdPlanarCsgOperand_shiftPlaneIds {
struct hkcdPlanarCsgOperand;
struct hkcdConvexCellsTree3D;

struct hkcdPlanarCsgOperand
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x10];
    hkcdConvexCellsTree3D* m38; // +0x38
    void shiftPlaneIds(int apArg2);
};

class hkcdPlanarGeometry;
struct hkcdConvexCellsTree3D
{
    uint8_t pad0[0x20];
    hkcdPlanarGeometry* m_mesh; // +0x20
};

void hkcdPlanarGeometry_shiftPlaneIds(void*, int);
void hkcdPlanarSolid_shiftPlaneIds(void*, int);

void hkcdPlanarCsgOperand::shiftPlaneIds(int offsetValue)
{
    if (m10 != 0)
    {
        hkcdPlanarGeometry_shiftPlaneIds(m10, offsetValue);
    }
    if (m18 != 0)
    {
        hkcdPlanarGeometry_shiftPlaneIds(m18, offsetValue);
    }
    if (m20 != 0)
    {
        hkcdPlanarSolid_shiftPlaneIds(m20, offsetValue);
    }
    if (m38 != 0)
    {
        hkcdPlanarGeometry_shiftPlaneIds(m38->m_mesh, offsetValue);
    }
}
}   // namespace ns_hkcdPlanarCsgOperand_shiftPlaneIds

// @f4 0x141efde50  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:892
namespace ns_hkcdPlanarCsgOperand_createGeometryFromGeometrySource {
class hkcdPlanarGeometry;
struct hkcdPlanarCsgOperand;
struct Object2;
struct Object3;
struct Object4;
struct hkMemoryAllocator;

struct hkcdPlanarCsgOperand
{
    uint8_t pad0[0x28];
    void* m_geomSources_m_data;
    void createGeometryFromGeometrySource(int geomSourceId, hkcdPlanarGeometry* geomRes, unsigned int maxPlaneIdValue, void* polyIds, Object4* remapTable);
};

struct Object2
{
    Object3* m0;
    int m8;
    uint8_t padc[0x4];
    int m10;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

struct StackObj40
{
    void* m0;
    int m8;
    unsigned int mc;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkcdPlanarCsgOperand_getPlanesCollection(void*);
void* hkcdPlanarGeometry_getAllPolygons(void*, void*, void*);
void* hkcdPlanarGeometry_appendGeometryPolygons(void*, void*, void*, int, void*, void*, unsigned char, int);
void* hkcdPlanarGeometry_appendGeometryPolygons_2(void*, void*, void*, bool, void*, int);
void* hkcdPlanarGeometryPlanesCollection_computeMappingBetweenPlaneSets(void*, void*, void*);

void hkcdPlanarCsgOperand::createGeometryFromGeometrySource(int geomSourceId, hkcdPlanarGeometry* geomRes, unsigned int maxPlaneIdValue, void* polyIds, Object4* remapTable)
{
    StackObj40 srcPolyIds;
    srcPolyIds.m0 = 0;
    srcPolyIds.m8 = 0;
    void* value = this->m_geomSources_m_data;
    srcPolyIds.mc = 2147483648;
    Object2* sub = (Object2*)((uint8_t*)value + (__int64)geomSourceId * 24);
    hkcdPlanarGeometry_getAllPolygons(sub->m0, &srcPolyIds, geomRes);
    void* value4 = sub->m0;
    void* value5;
    value5 = sub->m0->m18;
    if (value5 != (void*)(hkcdPlanarCsgOperand_getPlanesCollection(this)))
    {
        void* result3 = hkcdPlanarCsgOperand_getPlanesCollection(this);
        hkcdPlanarGeometryPlanesCollection_computeMappingBetweenPlaneSets(value5, result3, remapTable);
        hkcdPlanarGeometry_appendGeometryPolygons(geomRes, sub->m0, remapTable->m0, maxPlaneIdValue, &srcPolyIds, polyIds, (sub->m10 != 0), sub->m8);
    }
    else
    {
        hkcdPlanarGeometry_appendGeometryPolygons_2(geomRes, value4, &srcPolyIds, (sub->m10 != 0), polyIds, (sub->m8));
    }
    srcPolyIds.m8 = 0;
    if ((int)srcPolyIds.mc >= 0)
    {
        hkMemoryAllocator* obj = (hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc;
        obj->bufFree(srcPolyIds.m0, (srcPolyIds.mc & 0x3fffffff) * 4);
    }
}
}   // namespace ns_hkcdPlanarCsgOperand_createGeometryFromGeometrySource

// @f4 0x141eff5a0  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:920
namespace ns_hkcdPlanarCsgOperand_collectUsedPlaneIds {
struct hkcdPlanarCsgOperand;
struct hkcdConvexCellsTree3D;

struct hkcdPlanarCsgOperand
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x10];
    hkcdConvexCellsTree3D* m38; // +0x38
    void collectUsedPlaneIds(void* apArg2);
};

class hkcdPlanarGeometry;
struct hkcdConvexCellsTree3D
{
    uint8_t pad0[0x20];
    hkcdPlanarGeometry* m_mesh; // +0x20
};

void hkcdPlanarGeometry_collectUsedPlaneIds(void*, void*);
void hkcdPlanarSolid_collectUsedPlaneIds(void*, void*);

void hkcdPlanarCsgOperand::collectUsedPlaneIds(void* usedPlaneIdsOut)
{
    if (m10 != 0)
    {
        hkcdPlanarGeometry_collectUsedPlaneIds(m10, usedPlaneIdsOut);
    }
    if (m18 != 0)
    {
        hkcdPlanarGeometry_collectUsedPlaneIds(m18, usedPlaneIdsOut);
    }
    if (m20 != 0)
    {
        hkcdPlanarSolid_collectUsedPlaneIds(m20, usedPlaneIdsOut);
    }
    if (m38 != 0)
    {
        hkcdPlanarGeometry_collectUsedPlaneIds(m38->m_mesh, usedPlaneIdsOut);
    }
}
}   // namespace ns_hkcdPlanarCsgOperand_collectUsedPlaneIds

// @f4 0x141eff610  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:976
namespace ns_hkcdPlanarCsgOperand_addGeometrySource {
// Registering a geometry source with a planar CSG operand: empty or already registered sources are ignored; a new
// source is appended and its first index set right after the previous source's range. Returns the stored source.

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
        int m_unk08;   // first index of the source's range (field names not known)
        int m_unk0C;   // size of the range
        int m_unk10;   // compared to detect a source that is already registered
    };

    GeomSource* addGeometrySource(const GeomSource& geomSource);

    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
    hkArray<GeomSource, ContainerHeap> m_geomSources;
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// src: PC_PDB_2019 0x141eff610
hkcdPlanarCsgOperand::GeomSource* hkcdPlanarCsgOperand::addGeometrySource(const GeomSource& geomSource)
{
    if (!geomSource.m_geometry || geomSource.m_unk0C <= 0)
        return 0;

    for (int k = m_geomSources.getSize() - 1; k >= 0; k--)
    {
        const GeomSource& gs = m_geomSources[k];
        if (gs.m_geometry == geomSource.m_geometry && gs.m_unk10 == geomSource.m_unk10)
            return 0;
    }

    m_geomSources.pushBack(geomSource);
    const int numSources = m_geomSources.getSize();
    GeomSource& newSource = m_geomSources[numSources - 1];
    if (numSources > 1)
    {
        newSource.m_unk08 = m_geomSources[numSources - 2].m_unk0C + m_geomSources[numSources - 2].m_unk08;
    }
    else
    {
        newSource.m_unk08 = 0;
    }
    return &newSource;
}
}   // namespace ns_hkcdPlanarCsgOperand_addGeometrySource

// @f4 0x141f001f0  Havok/common/base/container/bitfield/hkBitField.inl:209
namespace ns_hkBitFieldImpl_inplaceBitwiseOp_hkcdPlanarCsgOperand {
// src: PC_PDB_2019 0x141f001f0
struct Storage {
    unsigned int* volatile data;
    int size;
};

typedef unsigned int (__cdecl *BitOp)(unsigned int, unsigned int);

void hkBitFieldImpl_inplaceBitwiseOp_hkcdPlanarCsgOperand(Storage* ret, const Storage* a, BitOp op)
{
    __int64 n = a->size;
    unsigned int* base = ret->data;
    unsigned int* src = a->data;
    if (n == 0)
        return;
    unsigned int* end = base + n;
    unsigned char* delta = (unsigned char*)((unsigned char*)src - (unsigned char*)base);
    do {
        unsigned int av = *(unsigned int*)(delta + (unsigned long long)end - 4);
        unsigned int rv = end[-1];
        --end;
        *end = op(rv, av);
    } while (--n);
}
}   // namespace ns_hkBitFieldImpl_inplaceBitwiseOp_hkcdPlanarCsgOperand

// @f4 0x141f003b0  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkcdPlanarCsgOperand_GeomSource {
namespace hkTrait {
template <int N>
struct TraitBool {};
}




struct hkcdPlanarCsgOperand {
    struct GeomSource {
        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_materialOffset;
        int m_numMaterialIds;
        unsigned int m_flipPolygons;
    };
};

class hkArrayUtil {
public:
    static void constructWithArray(hkcdPlanarCsgOperand::GeomSource* t, int n, const hkcdPlanarCsgOperand::GeomSource* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141f003b0
void hkArrayUtil::constructWithArray(hkcdPlanarCsgOperand::GeomSource* t, int n, const hkcdPlanarCsgOperand::GeomSource* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; i++)
        new (&t[i]) hkcdPlanarCsgOperand::GeomSource(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkcdPlanarCsgOperand_GeomSource

// @f4 0x141f00580  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkcdPlanarCsgOperand_GeomSource {
void hkcdPlanarCsgOperand_GeomSource_dtor(void* entry);

struct Entry {
    char unk00[0x18];
};

struct GeomSource {
    Entry entries[1];
};

void hkArrayUtil_destruct_hkcdPlanarCsgOperand_GeomSource(GeomSource* t, int n)
{
    for (int index = n - 1; index >= 0; --index)
    {
        hkcdPlanarCsgOperand_GeomSource_dtor(&t->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkcdPlanarCsgOperand_GeomSource

// @f4 0x141f005d0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkcdPlanarGeometryPolygonCollection {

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

// src: PC_PDB_2019 0x141f005d0
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
}

template void hkArrayUtil::destruct<CellLike>(CellLike* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkcdPlanarGeometryPolygonCollection

// @f4 0x141f00650  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkcdPlanarSolid {
// hkArrayUtil_destruct_hkRefPtr_hkcdPlanarSolid: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkcdPlanarSolid(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkcdPlanarSolid<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkcdPlanarSolid

// @f4 0x141f00710  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkcdOperandImpl {
// src: PC_PDB_2019 0x141f00710




struct hkcdPlanarGeometryPolygonCollection { struct PolygonIdDiscriminant {}; };
namespace hkcdOperandImpl { struct SrcPoly { hkHandle<uint32_t, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_polyId; uint32_t m_uid; }; }
typedef bool (*CmpFn)(const hkcdOperandImpl::SrcPoly&, const hkcdOperandImpl::SrcPoly&);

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
void quickSortRecursive<hkcdOperandImpl::SrcPoly, CmpFn>(hkcdOperandImpl::SrcPoly* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkcdOperandImpl::SrcPoly str;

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
                hkcdOperandImpl::SrcPoly zal;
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
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkcdOperandImpl

// @f4 0x141f00e00  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.inl:289
namespace ns_hkcdPlanarSolid_ArrayMgr_ctor {
struct ArrayMgr {
    const void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20[0xd70];
    uint64_t unkd90;
    uint32_t unkd98;
    uint8_t unkd9c[8];
};

void hkcdPlanarGeometryPrimitives_Collection_28_clear(ArrayMgr* object);

extern const char hkcdPlanarSolid_ArrayMgr_vftable;

ArrayMgr* hkcdPlanarSolid_ArrayMgr_ctor(ArrayMgr* object)
{
    object->unk08 = 0xffff0001u;
    object->unk10 = 0;
    object->unk18 = 0;
    object->unk1c = 0x80000000u;
    const void** vtableSlot = &object->vtable;
    *vtableSlot = &hkcdPlanarSolid_ArrayMgr_vftable;
    object->unkd90 = 0;
    object->unkd98 = 0;
    *(uint64_t*)&object->unkd9c[0] = 0xffffffff80000000ull;
    hkcdPlanarGeometryPrimitives_Collection_28_clear(object);
    return object;
}
}   // namespace ns_hkcdPlanarSolid_ArrayMgr_ctor

// @f4 0x141f00ed0  Havok/geometry/collide/datastructures/planar/memory/hkcdConvexCellsCollection.h:104
extern uint8_t hkcdConvexCellsCollection_vftable[];
extern void hkcdPlanarGeometryPrimitives_Collection_28_clear(void);

uint64_t * hkcdConvexCellsCollection_ctor(uint64_t *self)
{
  *(uint32_t *)(self + 1) = 0xffff0001;
  *(uint32_t *)&((fields::hkcdConvexCellsCollection *)self)->m_storage_m_capacityAndFlags = 0x80000000;
  self[2] = 0;
  *(uint32_t *)(self + 3) = 0;
  *self = reinterpret_cast<uint64_t>(hkcdConvexCellsCollection_vftable);
  hkcdPlanarGeometryPrimitives_Collection_28_clear();
  return self;
}

// @f4 0x141f00f10  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_ArraySlot {
// src: PC_PDB_2019 0x140060630 (twin 0x141f00f10)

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
}   // namespace ns_hkArray_dtor_ArraySlot

// @f4 0x141f00f70  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkcdConvexCellsCollection {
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
void hkArray_dtor_hkcdConvexCellsCollection(ValueBuffer* buffer)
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
}   // namespace ns_hkArray_dtor_hkcdConvexCellsCollection

// @f4 0x141f00fd0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkHandle_uint_0_hkcdPlanarCsgOperand {
// src: PC_PDB_2019 0x140060630 (twin 0x141f00fd0)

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
}   // namespace ns_hkArray_dtor_hkHandle_uint_0_hkcdPlanarCsgOperand

// @f4 0x141f01030  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_VPolygonCollectionBase {
// src: PC_PDB_2019 0x140060630 (twin 0x141f01030)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_VPolygonCollectionBase

// @f4 0x141f01090  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkHandle_uint_268435455_hkcdPlanarCsgOperand {
// src: PC_PDB_2019 0x140060630 (twin 0x141f01090)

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
}   // namespace ns_hkArray_dtor_hkHandle_uint_268435455_hkcdPlanarCsgOperand

// @f4 0x141f010f0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkcdPlanarCsgOperand_GeomSource_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141f010f0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;


namespace hkcdPlanarCsgOperand
{
	struct GeomSource
	{
	public:
		~GeomSource();

		char m_pad[24];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141f010f0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkcdPlanarCsgOperand_GeomSource_hkContainerHeapAllocator_dtor

// @f4 0x141f01170  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkcdOperandImpl_SrcPoly_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f01170)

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
}   // namespace ns_hkArray_hkcdOperandImpl_SrcPoly_hkContainerHeapAllocator_dtor

// @f4 0x141f011d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hkHandle_uint_0_hkcdPlanarCsgOperand_2 {
// src: PC_PDB_2019 0x141572400 (twin 0x141f011d0)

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
}   // namespace ns_hkArray_dtor_hkHandle_uint_0_hkcdPlanarCsgOperand_2

// @f4 0x141f01290  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkcdPlanarSolid_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};




namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}


// src: PC_PDB_2019 0x141f01290
template <>
hkArray<hkRefPtr<hkcdPlanarSolid>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkcdPlanarSolid_hkContainerHeapAllocator_dtor

// @f4 0x141f01570  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkcdPlanarSolid_ArrayMgr_dtor {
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
}   // namespace ns_hkRefPtr_hkcdPlanarSolid_ArrayMgr_dtor

// @f4 0x141f015d0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkcdConvexCellsCollection_dtor {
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
}   // namespace ns_hkRefPtr_hkcdConvexCellsCollection_dtor

// @f4 0x141f01630  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkcdConvexCellsTree3D_dtor {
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
}   // namespace ns_hkRefPtr_hkcdConvexCellsTree3D_dtor

// @f4 0x141f01690  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkcdPlanarGeometry_dtor {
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
}   // namespace ns_hkRefPtr_hkcdPlanarGeometry_dtor

// @f4 0x141f016f0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkcdPlanarGeometryPolygonCollection_dtor {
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
}   // namespace ns_hkRefPtr_hkcdPlanarGeometryPolygonCollection_dtor

// @f4 0x141f01750  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkcdPlanarSolid_dtor {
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
}   // namespace ns_hkRefPtr_hkcdPlanarSolid_dtor

// @f4 0x141f017b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdPlanarSolid_ArrayMgr_dtor {
// src: rebuilt from the listing and PDB layouts; hkLocalArray, hkBitFieldStorage and hkFreeListArray::clear ported from Havok 2014 SDK (Common/Base/Container/LocalArray/hkLocalArray.h:21-64, BitField/hkBitField.h:33-90 and .inl:21-33,176-181, FreeListArray/hkFreeListArray.inl:30-70)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

// src: Havok 2014.1 hkLocalArray.h:21-64 (HK_FORCE_INLINE ctor :33, wasReallocated :47, dtor :53)
template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T, hkContainerHeapAllocator>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline bool wasReallocated() const
    {
        return m_localMemory != this->m_data;
    }
    __forceinline ~hkLocalArray() throw()
    {
        if (wasReallocated() != true)
        {
            hkArray<T, hkContainerHeapAllocator>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T* m_localMemory;
    int m_initialCapacity;
};

// src: Havok 2014.1 hkBitField.h:33-90 (hkBitFieldStorage ctor :46); the game calls its destructor out of line
template <class T0>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage(int startBit, int numBits)
        : m_words((numBits + 31) >> 5), m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
    }
    ~hkBitFieldStorage() throw();
    T0 m_words;
    int m_numBits;
};

template<class T0> struct hkDefaultFreeListArrayOperations
{
    __forceinline static unsigned int getNext(const T0& element) { return (unsigned int&)element; }
};
template<class T0> struct hkFreeListArrayElement { T0 m_pod; };

// src: Havok 2014.1 hkFreeListArray.h / .inl (dtor :17, clear :30, _clear(CanNotCheckForEmpty) :36-56)
template<class T0, class T1, int V2, class T3> struct hkFreeListArray
{
    __forceinline ~hkFreeListArray() throw() { clear(); }
    __forceinline void clear()
    {
        hkBitFieldStorage<hkLocalArray<unsigned int> > isElementFree(0, m_elements.getSize());
        hkString::memSet4(isElementFree.m_words.begin(), 0, isElementFree.m_words.getSize());
        while (m_firstFree != -1)
        {
            isElementFree.m_words[(m_firstFree >> 5)] |= (1 << (m_firstFree & 31));
            m_firstFree = T3::getNext((T0&)m_elements[m_firstFree]);
        }
        m_elements.clear();
    }
    hkArray<hkFreeListArrayElement<T0>,hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

namespace hkcdPlanarGeometryPrimitives {
    template<int V0> class __declspec(novtable) Collection : public hkReferencedObject
    {
    public:
        virtual ~Collection() throw() {}
        hkArray<int,hkContainerHeapAllocator> m_storage;
        unsigned int m_primaryBitmap;
        unsigned int m_secondaryBitmaps[26];
        unsigned int m_freeBlocks[26][32];
    };
}
// layout from PDB (hkcdPlanarSolid::ArrayMgr, size 0xda8)
class hkcdPlanarSolid
{
public:
    struct ArraySlot { unsigned int m_offset; unsigned int m_size; };
    struct __declspec(novtable) ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
        virtual ~ArrayMgr() throw();
        hkFreeListArray<hkcdPlanarSolid::ArraySlot, int, 128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> > m_arrays;
    };
};

hkcdPlanarSolid::ArrayMgr::~ArrayMgr() throw()
{
}
}   // namespace ns_hkcdPlanarSolid_ArrayMgr_dtor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f01990
namespace ns_hkcdConvexCellsCollection_dtor {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct hkcdConvexCellsCollection {
    const void* const* vtable;
    uint64_t unk08;
    void* m_storage_m_data;
    uint32_t m_storage_m_size;
    int32_t m_storage_m_capacityAndFlags;
};

void hkcdConvexCellsCollection_dtor(hkcdConvexCellsCollection* buffer)
{
    int32_t count = buffer->m_storage_m_capacityAndFlags;
    buffer->m_storage_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_storage_m_data, bytes);
    }
    buffer->m_storage_m_data = 0;
    buffer->m_storage_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkcdConvexCellsCollection_dtor

// @f4 0x141f019f0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.h:171
namespace ns_hkcdPlanarSolid_ArrayMgr_operator_new {

struct hkMemoryRouter
{
	uint64_t unk00;
	uint64_t m_stack_m_impl;
	uint64_t unk10;
	uint64_t m_stack_m_cur;
	uint64_t m_stack_m_end;
	uint64_t m_stack_m_firstNonLifoEnd;
	uint64_t m_stack_m_cachedEmptySlab;
	uint64_t m_stack_m_slabAllocator;
	uint64_t m_stack_m_largeAllocator;
	uint64_t m_stack_m_internalAllocator;
	uint64_t m_temp;
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkcdConvexCellsCollection
{
public:
	static void* operator new(size_t nbytes);
};

// src: PC_PDB_2019 0x141f019f0
void* hkcdConvexCellsCollection::operator new(size_t nbytes)
{
	hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	return router->heap->blockAlloc(static_cast<int32_t>(nbytes));
}
}   // namespace ns_hkcdPlanarSolid_ArrayMgr_operator_new

// @f4 0x141f01a20  Havok/geometry/collide/datastructures/planar/memory/hkcdConvexCellsCollection.h:22
namespace ns_hkcdConvexCellsCollection_operator_new {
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

void hkcdConvexCellsCollection_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkcdConvexCellsCollection_operator_new

// @f4 0x141f01a50  Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D.h:21
namespace ns_hkcdConvexCellsTree3D_operator_new {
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

void hkcdConvexCellsTree3D_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkcdConvexCellsTree3D_operator_new

// @f4 0x141f01a80  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.h:21
namespace ns_hkcdPlanarCsgOperand_operator_new {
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

void hkcdPlanarCsgOperand_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkcdPlanarCsgOperand_operator_new

// @f4 0x141f01ab0  Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry.h:22
namespace ns_hkcdPlanarGeometry_operator_new {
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

void hkcdPlanarGeometry_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkcdPlanarGeometry_operator_new

// @f4 0x141f01ae0  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.h:25
namespace ns_hkcdPlanarGeometryPlanesCollection_operator_new {
// src: PC_PDB_2019 0x141f01ae0


extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkcdPlanarGeometryPlanesCollection
{
public:
    static void* operator new(unsigned __int64 nbytes);
};

void* hkcdPlanarGeometryPlanesCollection::operator new(unsigned __int64 nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_operator_new

// @f4 0x141f01b10  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPolygonCollection.h:21
namespace ns_hkcdPlanarGeometryPolygonCollection_operator_new {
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

void hkcdPlanarGeometryPolygonCollection_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkcdPlanarGeometryPolygonCollection_operator_new

// @f4 0x141f01b40  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.h:25
namespace ns_hkcdPlanarSolid_operator_new {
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

void hkcdPlanarSolid_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkcdPlanarSolid_operator_new

// @f4 0x141f01b70  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_operator_delete_hkcdPlanarGeometryPolygonCollection {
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

void hkArrayBase_operator_delete_hkcdPlanarGeometryPolygonCollection(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkArrayBase_operator_delete_hkcdPlanarGeometryPolygonCollection

// @f4 0x141f01bc0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.h:171
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdPlanarSolid_ArrayMgr_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f01c10  Havok/geometry/collide/datastructures/planar/memory/hkcdConvexCellsCollection.h:22
namespace ns_hkcdConvexCellsCollection_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


// The thread's memory router slot.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& GetThreadInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* unk00[11];
    hkMemoryAllocator* m_heap;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint16_t m_unk08;
    uint16_t m_memSizeAndFlags;
};

class hkcdConvexCellsCollection : public hkReferencedObject
{
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141f01c10
void hkcdConvexCellsCollection::operator delete(void* p, size_t nbytes)
{
    hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
    int size = object->m_memSizeAndFlags != 0xffff ? object->m_memSizeAndFlags : static_cast<int>(nbytes);
    hkMemoryRouter::GetThreadInstance().heap().blockFree(p, size);
}
}   // namespace ns_hkcdConvexCellsCollection_operator_delete

// @f4 0x141f01c60  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.h:21
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkcdPlanarCsgOperand_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141f01cd0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkcdPlanarSolid_ArrayMgr_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f01cd0)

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

    void hkRefPtr_hkcdPlanarSolid_ArrayMgr_operator_assign(const hkRefPtr& rp) {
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
    a->hkRefPtr_hkcdPlanarSolid_ArrayMgr_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkcdPlanarSolid_ArrayMgr_operator_assign

// @f4 0x141f01d70  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkcdConvexCellsCollection_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f01d70)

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

    void hkRefPtr_hkcdConvexCellsCollection_operator_assign(const hkRefPtr& rp) {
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
    a->hkRefPtr_hkcdConvexCellsCollection_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkcdConvexCellsCollection_operator_assign

// @f4 0x141f01e10  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkcdConvexCellsTree3D_operator_assign_hkcdPlanarCsgOperand {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f01e10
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
}   // namespace ns_hkRefPtr_hkcdConvexCellsTree3D_operator_assign_hkcdPlanarCsgOperand

// @f4 0x141f01ea0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkcdPlanarGeometry_operator_assign_hkcdPlanarCsgOperand {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f01ea0)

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

    void hkRefPtr_hkcdPlanarGeometry_operator_assign(const hkRefPtr& rp) {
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
    a->hkRefPtr_hkcdPlanarGeometry_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkcdPlanarGeometry_operator_assign_hkcdPlanarCsgOperand

// @f4 0x141f01f40  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkcdPlanarGeometry_operator_assign_hkcdPlanarCsgOperand_2 {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f01f40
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
}   // namespace ns_hkRefPtr_hkcdPlanarGeometry_operator_assign_hkcdPlanarCsgOperand_2

// @f4 0x141f01fd0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkcdPlanarGeometryPolygonCollection_operator_assign_hkcdPlanarCsgOperand {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141f01fd0)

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

    void hkRefPtr_hkcdPlanarGeometryPolygonCollection_operator_assign(const hkRefPtr& rp) {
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
    a->hkRefPtr_hkcdPlanarGeometryPolygonCollection_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkcdPlanarGeometryPolygonCollection_operator_assign_hkcdPlanarCsgOperand

// @f4 0x141f02070  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkcdPlanarGeometryPolygonCollection_operator_assign_hkcdPlanarCsgOperand_2 {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f02070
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
}   // namespace ns_hkRefPtr_hkcdPlanarGeometryPolygonCollection_operator_assign_hkcdPlanarCsgOperand_2

// @f4 0x141f02100  Havok/common/base/types/hkrefptr.inl:109
namespace ns_hkRefPtr_hkcdPlanarSolid_operator_assign_hkcdPlanarCsgOperand {

class Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141f02100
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
}   // namespace ns_hkRefPtr_hkcdPlanarSolid_operator_assign_hkcdPlanarCsgOperand

// @f4 0x141f02390
namespace ns_hkArray_scalar_deleting_dtor_hkcdPlanarGeometryPolygonCollection {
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
}   // namespace ns_hkArray_scalar_deleting_dtor_hkcdPlanarGeometryPolygonCollection

// @f4 0x141f02410
namespace ns_hkRefPtr_hkcdPlanarSolid_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141f02410

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkcdPlanarSolid_scalar_deleting_dtor

// @f4 0x141f02480
namespace ns_hkcdPlanarSolid_ArrayMgr_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdPlanarSolid_ArrayMgr_dtor(void* self);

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
    hkcdPlanarSolid_ArrayMgr_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xda8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkcdPlanarSolid_ArrayMgr_scalar_deleting_dtor

// @f4 0x141f024e0
namespace ns_hkcdConvexCellsCollection_scalar_deleting_dtor {
// src: placeholder name hkcdConvexCellsCollection_scalar_deleting_dtor (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkMemoryAllocator { virtual void v0(); virtual void blockAlloc(); virtual void blockFree(void *p, int numBytes); };
struct hkRouterStub { char pad[0x58]; hkMemoryAllocator *heap; };
class hkBaseObject { public: virtual ~hkBaseObject() {} };
struct hkcdConvexCellsCollection {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_storage_m_data; int m_size; int m_capacityAndFlags;
};
void *hkcdConvexCellsCollection_scalar_deleting_dtor(hkcdConvexCellsCollection *self, unsigned int flags)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(self->m_storage_m_data, (self->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(int));
    ::new (self) hkBaseObject();
    self->m_storage_m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    if (flags & 1) {
        int size = self->memSizeAndFlags == 0xffff ? 0xd90 : self->memSizeAndFlags;
        ((hkRouterStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkcdConvexCellsCollection_scalar_deleting_dtor

// @f4 0x141f02580
namespace ns_hkcdPlanarCsgOperand_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdPlanarCsgOperand_dtor(void* self);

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
    hkcdPlanarCsgOperand_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkcdPlanarCsgOperand_scalar_deleting_dtor

// @f4 0x141f025e0  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_append_hkcdPlanarGeometryPolygonCollection {
// src: PDB 1.10.155
struct hkcdPlanarGeometryPolygonCollection { struct PolygonIdDiscriminant {}; };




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
void hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::append(hkMemoryAllocator& alloc, const hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>* a, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        dst[i] = a[i];
    }
    m_size = newSize;
}
}   // namespace ns_hkArrayBase_append_hkcdPlanarGeometryPolygonCollection

// @f4 0x141f02770  Havok/common/base/container/freelistarray/hkfreelistarray.inl:48
namespace ns_hkFreeListArray_clear_hkcdPlanarSolid_0 {
// src: reasoned from the slab allocation fast path
struct hkStackAllocatorAccess : hkLifoAllocator
{
    static inline void* allocateAligned(hkLifoAllocator& stack, int numBytes)
    {
        void* hkLifoAllocator::* const cursor = &hkStackAllocatorAccess::m_cur;
        const int hkLifoAllocator::* const slabSize = &hkStackAllocatorAccess::m_slabSize;
        void* hkLifoAllocator::* const end = &hkStackAllocatorAccess::m_end;
        void* (hkLifoAllocator::* const allocateSlab)(int) =
            &hkStackAllocatorAccess::allocateFromNewSlab;

        const int alignedBytes = (numBytes + 127) & ~127;
        void* buffer = stack.*cursor;
        void* next = static_cast<char*>(buffer) + alignedBytes;
        if (alignedBytes <= stack.*slabSize && next <= stack.*end)
        {
            stack.*cursor = next;
        }
        else
        {
            buffer = (stack.*allocateSlab)(alignedBytes);
        }
        return buffer;
    }
};

// src: PC_PDB_2019 (local storage layout and destructor signature)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline void initialize(int capacity)
    {
        m_initialCapacity = capacity;
        T* buffer = capacity ? static_cast<T*>(hkStackAllocatorAccess::allocateAligned(
                                   hkMemoryRouter::getInstance().stack(),
                                   capacity * static_cast<int>(sizeof(T))))
                             : 0;
        this->m_data = buffer;
        m_localMemory = buffer;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

template <typename Array>
struct hkBitFieldStorage
{
    ~hkBitFieldStorage();

    Array m_words;
    int m_numBits;
};

// src: PC_PDB_2019 (nested slot and handle types)
class hkcdPlanarSolid
{
public:
    struct ArrayIdDiscriminant;

    struct ArraySlot
    {
        unsigned int m_nodeId;
        unsigned int m_flags;
    };
};

// src: reasoned from the free-list link and array element stride
template <typename T>
struct hkFreeListArrayElement
{
    union
    {
        T m_value;
        int m_next;
    };
};

template <typename T>
struct hkDefaultFreeListArrayOperations;

// src: PC_PDB_2019 0x141f02770
template <typename T, typename Id, int Growth, typename Operations>
struct hkFreeListArray
{
private:
    void _clear(hkTrait::TraitBool<false>);

    hkArray<hkFreeListArrayElement<T>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

template <>
void hkFreeListArray<hkcdPlanarSolid::ArraySlot,
                     hkHandle<unsigned int, 0xffffffffu, hkcdPlanarSolid::ArrayIdDiscriminant>,
                     128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> >::_clear(
    hkTrait::TraitBool<false>)
{
    const int numBits = m_elements.getSize();
    typedef hkBitFieldStorage<hkLocalArray<unsigned int> > BitField;
    std::aligned_storage<sizeof(BitField), __alignof(BitField)>::type storage;
    BitField& isElementFree = *::new (&storage) BitField;
    const int numWords = (numBits + 31) >> 5;
    isElementFree.m_words.initialize(numWords);
    isElementFree.m_numBits = numBits;
    unsigned int* words = isElementFree.m_words.begin();
    if (isElementFree.m_words.getCapacity() < numWords)
    {
        isElementFree.m_words.reserve(numWords);
        words = isElementFree.m_words.begin();
    }
    isElementFree.m_words.setSizeUnchecked(numWords);
    if (numWords - 1 >= 0)
    {
        hkString::memSet4(words, 0, numWords);
        words = isElementFree.m_words.begin();
    }

    while (m_firstFree != -1)
    {
        const hkLong index = m_firstFree;
        const int bit = static_cast<int>(index) & 31;
        words[index >> 5] |= 1u << bit;
        m_firstFree = m_elements[m_firstFree].m_next;
        if (m_firstFree != -1)
            words = isElementFree.m_words.begin();
    }

    m_elements.setSizeUnchecked(0);
    isElementFree.~BitField();
}
}   // namespace ns_hkFreeListArray_clear_hkcdPlanarSolid_0

// @f4 0x141f028c0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_ArraySlot {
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

void hkArrayBase_clearAndDeallocate_hkcdPlanarSolid(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_clearAndDeallocate_ArraySlot

// @f4 0x141f02920  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkcdConvexCellsCollection {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f02920)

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
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkcdConvexCellsCollection

// @f4 0x141f02980  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkHandle_0_hkcdPlanarGeometryPolygonCollection_PolygonIdDiscriminant {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f02980)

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
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkHandle_0_hkcdPlanarGeometryPolygonCollection_PolygonIdDiscriminant

// @f4 0x141f029e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_VPolygonCollectionBase {
// Havok's memory allocator interface.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

// A typed integer handle with a reserved invalid value.
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
};

class hkcdVertexGeometry {
public:
    class VPolygonCollectionBase {
    public:
        struct VPolygonIdDiscriminant;
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its buffer unless the buffer is not the array's to free.  src: PC_PDB_2019 0x141f029e0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_clearAndDeallocate_VPolygonCollectionBase

// @f4 0x141f02a40  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkHandle_268435455_hkcdPlanarGeometryPrimitives_PlaneIdDiscriminant {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f02a40)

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
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkHandle_268435455_hkcdPlanarGeometryPrimitives_PlaneIdDiscriminant

// @f4 0x141f02aa0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_clearAndDeallocate {
// src: PC_PDB_2019 0x141f02aa0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};



namespace hkcdPlanarCsgOperand
{
	class GeomSource
	{
	public:
		~GeomSource();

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

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f02aa0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<hkcdPlanarCsgOperand::GeomSource>;
}   // namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_clearAndDeallocate

// @f4 0x141f02b30  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkcdOperandImpl_SrcPoly_clearAndDeallocate {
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

void hkArrayBase_hkcdOperandImpl_SrcPoly_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkcdOperandImpl_SrcPoly_clearAndDeallocate

// @f4 0x141f02b90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkArray_0_hkcdPlanarGeometryPolygonCollection_PolygonIdDiscriminant {
// src: PC_PDB_2019 0x141571400 (twin 0x141f02b90)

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

    void hkArrayBase_clearAndDeallocate_hkcdPlanarGeometryPolygonCollection(hkMemoryAllocator& alloc) {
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
    a->hkArrayBase_clearAndDeallocate_hkcdPlanarGeometryPolygonCollection(alloc);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkArray_0_hkcdPlanarGeometryPolygonCollection_PolygonIdDiscriminant

// @f4 0x141f02c60  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkcdPlanarSolid_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};


struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141f02c60
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkcdPlanarSolid_clearAndDeallocate

// @f4 0x141f02d30  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkRefPtr_hkcdPlanarSolid_ArrayMgr_expandOne {
struct Entry
{
    uint64_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

Entry* hkArrayBase_hkRefPtr_hkcdPlanarSolid_ArrayMgr_expandOne(Array* array, void* alloc)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->value = 0;
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkcdPlanarSolid_ArrayMgr_expandOne

// @f4 0x141f02d90  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkRefPtr_hkcdConvexCellsCollection_expandOne {
struct Entry
{
    uint64_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

Entry* hkArrayBase_hkRefPtr_hkcdConvexCellsCollection_expandOne(Array* array, void* alloc)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->value = 0;
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkcdConvexCellsCollection_expandOne

// @f4 0x141f02df0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkRefPtr_hkcdPlanarGeometryPolygonCollection_expandOne {
struct Entry
{
    uint64_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

Entry* hkArrayBase_hkRefPtr_hkcdPlanarGeometryPolygonCollection_expandOne(Array* array, void* alloc)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->value = 0;
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkcdPlanarGeometryPolygonCollection_expandOne

// @f4 0x141f02e50  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_pushBack_hkcdPlanarGeometryPolygonCollection {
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


class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant
    {
    };
};

// src: PC_PDB_2019 0x141f02e50
template <>
void hkArrayBase<hkHandle<unsigned int, 0x0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::_pushBack(hkMemoryAllocator& alloc, hkHandle<unsigned int, 0x0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkHandle<unsigned int, 0x0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>)));
    hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 0x0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_pushBack_hkcdPlanarGeometryPolygonCollection

// @f4 0x141f02ea0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_pushBack {
// src: PC_PDB_2019 0x141f02ea0 (hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::_pushBack); body follows the Havok hkArrayBase template.






// src: PC_PDB_2019 (hkcdPlanarCsgOperand::GeomSource)
class hkcdPlanarCsgOperand
{
public:
	struct GeomSource
	{
		hkRefPtr<hkcdPlanarGeometry> m_geometry;   // 00
		int m_materialOffset;                      // 08
		int m_numMaterialIds;                      // 0c
		unsigned int m_flipPolygons;               // 10
	};
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void _pushBack(hkMemoryAllocator& alloc, const T& t);

	T* m_data;                 // 00
	int m_size;                // 08
	int m_capacityAndFlags;    // 0c
};

template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
	if (m_size == getCapacity())
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	new (m_data + m_size) T(t);
	m_size++;
}

template void hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::_pushBack(hkMemoryAllocator& alloc, const hkcdPlanarCsgOperand::GeomSource& t);
}   // namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_pushBack

// @f4 0x141f02f40  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hkHandle_0_hkcdPlanarGeometryPolygonCollection_PolygonIdDiscriminant {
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

void hkArrayUtil_reserve(LocalHashSlot* slot, void* key, LocalHashTable* table, int capacity, int mode);

LocalHashSlot* hkArrayBase_reserve_PolygonIdDiscriminant(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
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
}   // namespace ns_hkArrayBase_reserve_hkHandle_0_hkcdPlanarGeometryPolygonCollection_PolygonIdDiscriminant

// @f4 0x141f02f90  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hkcdPlanarGeometryPrimitives {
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

HashSlot* hkArrayBase_reserve_hkcdPlanarGeometryPrimitives(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hkcdPlanarGeometryPrimitives

// @f4 0x141f02fe0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_reserve {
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

HashSlot* hkArrayBase_hkcdPlanarCsgOperand_GeomSource_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((LocalHashSlot*)slot, alloc, (LocalHashTable*)table, n, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_reserve

// @f4 0x141f03030  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkcdOperandImpl_SrcPoly_reserve {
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

LocalHashSlot* hkArrayBase_hkcdOperandImpl_SrcPoly_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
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
}   // namespace ns_hkArrayBase_hkcdOperandImpl_SrcPoly_reserve

// @f4 0x141f03080  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_reserve_hkArray_0_hkcdPlanarGeometryPolygonCollection_PolygonIdDiscriminant {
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

// src: PC_PDB_2019 0x141f03080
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
}   // namespace ns_hkArrayBase_reserve_hkArray_0_hkcdPlanarGeometryPolygonCollection_PolygonIdDiscriminant

// @f4 0x141f030d0  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkRefPtr_hkcdPlanarSolid_reserve {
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

LocalHashSlot* hkArrayBase_hkRefPtr_hkcdPlanarSolid_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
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
}   // namespace ns_hkArrayBase_hkRefPtr_hkcdPlanarSolid_reserve

// @f4 0x141f03120  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_hkHandle_0_hkcdPlanarGeometryPolygonCollection_PolygonIdDiscriminant {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f03120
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
}   // namespace ns_hkArrayBase_setSize_hkHandle_0_hkcdPlanarGeometryPolygonCollection_PolygonIdDiscriminant

// @f4 0x141f03180  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_hkcdPlanarGeometryPrimitives {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f03180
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
}   // namespace ns_hkArrayBase_setSize_hkcdPlanarGeometryPrimitives

// @f4 0x141f031e0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkcdOperandImpl_SrcPoly_setSize {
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

// src: PC_PDB_2019 0x141f031e0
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
}   // namespace ns_hkArrayBase_hkcdOperandImpl_SrcPoly_setSize

// @f4 0x141f03240  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_setSize_hkArray_0_hkcdPlanarGeometryPolygonCollection_PolygonIdDiscriminant {
// src: PC_PDB_2019 0x1417607b0 (twin 0x141f03240)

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

    void hkArrayBase_setSize_hkcdPlanarGeometryPolygonCollection(hkMemoryAllocator& alloc, int n) {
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
    a->hkArrayBase_setSize_hkcdPlanarGeometryPolygonCollection(alloc, n);
}
}   // namespace ns_hkArrayBase_setSize_hkArray_0_hkcdPlanarGeometryPolygonCollection_PolygonIdDiscriminant

// @f4 0x141f03340  Havok/common/base/container/array/hkarray.inl:319
namespace ns_hkArrayBase_hkRefPtr_hkcdPlanarSolid_setSize {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;







class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and copy-constructing new ones from fill.
    // src: PC_PDB_2019 0x141f03340
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::constructWithCopy(m_data + m_size, n - m_size, fill);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};







template void hkArrayBase<hkRefPtr<hkcdPlanarSolid> >::_setSize(hkMemoryAllocator& alloc, int n, const hkRefPtr<hkcdPlanarSolid>& fill);
}   // namespace ns_hkArrayBase_hkRefPtr_hkcdPlanarSolid_setSize

// @f4 0x141f03870  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_clear {

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141f03870
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdPlanarCsgOperand { struct GeomSource
{
    ~GeomSource();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};
}

template void hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::clear();
}   // namespace ns_hkArrayBase_hkcdPlanarCsgOperand_GeomSource_clear

// @f4 0x141f038d0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_clear_hkcdPlanarGeometryPolygonCollection {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct hkcdPlanarGeometryPolygonCollection { struct PolygonIdDiscriminant; };


template <class T>
class hkArrayBase
{
public:
    void clear();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

typedef hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> PolyArray;

// src: PC_PDB_2019 0x141f038d0
template <>
void hkArrayBase<PolyArray>::clear()
{
    PolyArray* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~PolyArray();
    m_size = 0;
}
}   // namespace ns_hkArrayBase_clear_hkcdPlanarGeometryPolygonCollection

// @f4 0x141f03970  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkcdPlanarSolid_clear {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141f03970
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkcdPlanarSolid_clear

// @f4 0x141f03a20  Havok/common/base/container/freelistarray/hkfreelistarray.inl:41
namespace ns_hkFreeListArray_clear_hkcdPlanarSolid_ArraySlot {
// src: reasoned from the slab allocation fast path
struct hkStackAllocatorAccess : hkLifoAllocator
{
    static inline void* allocateAligned(hkLifoAllocator& stack, int numBytes)
    {
        void* hkLifoAllocator::* const cursor = &hkStackAllocatorAccess::m_cur;
        const int hkLifoAllocator::* const slabSize = &hkStackAllocatorAccess::m_slabSize;
        void* hkLifoAllocator::* const end = &hkStackAllocatorAccess::m_end;
        void* (hkLifoAllocator::* const allocateSlab)(int) =
            &hkStackAllocatorAccess::allocateFromNewSlab;

        const int alignedBytes = (numBytes + 127) & ~127;
        void* buffer = stack.*cursor;
        void* next = static_cast<char*>(buffer) + alignedBytes;
        if (alignedBytes <= stack.*slabSize && next <= stack.*end)
        {
            stack.*cursor = next;
        }
        else
        {
            buffer = (stack.*allocateSlab)(alignedBytes);
        }
        return buffer;
    }
};

// src: PC_PDB_2019 (local storage layout and destructor signature)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline void initialize(int capacity)
    {
        m_initialCapacity = capacity;
        T* buffer = capacity ? static_cast<T*>(hkStackAllocatorAccess::allocateAligned(
                                   hkMemoryRouter::getInstance().stack(),
                                   capacity * static_cast<int>(sizeof(T))))
                             : 0;
        this->m_data = buffer;
        m_localMemory = buffer;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

template <typename Array>
struct hkBitFieldStorage
{
    ~hkBitFieldStorage();

    Array m_words;
    int m_numBits;
};

// src: PC_PDB_2019 (nested slot and handle types)
class hkcdPlanarSolid
{
public:
    struct ArrayIdDiscriminant;

    struct ArraySlot
    {
        unsigned int m_nodeId;
        unsigned int m_flags;
    };
};

// src: reasoned from the free-list link and array element stride
template <typename T>
struct hkFreeListArrayElement
{
    union
    {
        T m_value;
        int m_next;
    };
};

template <typename T>
struct hkDefaultFreeListArrayOperations;

// src: PC_PDB_2019 0x141f03a20
template <typename T, typename Id, int Growth, typename Operations>
struct hkFreeListArray
{
public:
    void clear();

    hkArray<hkFreeListArrayElement<T>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};

template <>
void hkFreeListArray<hkcdPlanarSolid::ArraySlot,
                     hkHandle<unsigned int, 0xffffffffu, hkcdPlanarSolid::ArrayIdDiscriminant>,
                     128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> >::clear()
{
    const int numBits = m_elements.getSize();
    typedef hkBitFieldStorage<hkLocalArray<unsigned int> > BitField;
    std::aligned_storage<sizeof(BitField), __alignof(BitField)>::type storage;
    BitField& isElementFree = *::new (&storage) BitField;
    const int numWords = (numBits + 31) >> 5;
    isElementFree.m_words.initialize(numWords);
    isElementFree.m_numBits = numBits;
    unsigned int* words = isElementFree.m_words.begin();
    if (isElementFree.m_words.getCapacity() < numWords)
    {
        isElementFree.m_words.reserve(numWords);
        words = isElementFree.m_words.begin();
    }
    isElementFree.m_words.setSizeUnchecked(numWords);
    if (numWords - 1 >= 0)
    {
        hkString::memSet4(words, 0, numWords);
        words = isElementFree.m_words.begin();
    }

    while (m_firstFree != -1)
    {
        const hkLong index = m_firstFree;
        const int bit = static_cast<int>(index) & 31;
        words[index >> 5] |= 1u << bit;
        m_firstFree = m_elements[m_firstFree].m_next;
        if (m_firstFree != -1)
            words = isElementFree.m_words.begin();
    }

    m_elements.setSizeUnchecked(0);
    isElementFree.~BitField();
}
}   // namespace ns_hkFreeListArray_clear_hkcdPlanarSolid_ArraySlot

// @f4 0x141f03b70  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ArraySlot {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03b70)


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
}   // namespace ns_hkArray_clearAndDeallocate_ArraySlot

// @f4 0x141f03bd0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkcdConvexCellsCollection {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03bd0)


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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdConvexCellsCollection

// @f4 0x141f03c30  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkHandle_uint_0_hkcdPlanarCsgOperand {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03c30)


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
}   // namespace ns_hkArray_clearAndDeallocate_hkHandle_uint_0_hkcdPlanarCsgOperand

// @f4 0x141f03c90  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_VPolygonCollectionBase {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03c90)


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
}   // namespace ns_hkArray_clearAndDeallocate_VPolygonCollectionBase

// @f4 0x141f03cf0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkHandle_uint_268435455_hkcdPlanarCsgOperand {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03cf0)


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
}   // namespace ns_hkArray_clearAndDeallocate_hkHandle_uint_268435455_hkcdPlanarCsgOperand

// @f4 0x141f03d50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkcdPlanarCsgOperand {
// src: PC_PDB_2019 0x141f03d50
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkcdPlanarCsgOperand
{
	class GeomSource
	{
	public:
		~GeomSource();

		char m_pad[24];
	};
}

template <typename T, typename A>
class hkArrOuter
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrOuter();
};

// src: PC_PDB_2019 0x141f03d50
template <typename T, typename A>
hkArrOuter<T, A>::~hkArrOuter()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArrOuter<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::~hkArrOuter();
}   // namespace ns_hkArray_clearAndDeallocate_hkcdPlanarCsgOperand

// @f4 0x141f03dd0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkcdOperandImpl {
// src: PC_PDB_2019 0x140060630 (twin 0x141f03dd0)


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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdOperandImpl

// @f4 0x141f03e30  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkHandle_uint_0_hkcdPlanarCsgOperand_2 {
// src: PC_PDB_2019 0x141572400 (twin 0x141f03e30)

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
}   // namespace ns_hkArray_clearAndDeallocate_hkHandle_uint_0_hkcdPlanarCsgOperand_2

// @f4 0x141f03ef0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkRefPtr_hkcdPlanarSolid {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};




namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}


// src: PC_PDB_2019 0x141f03ef0
template <>
void hkArray<hkRefPtr<hkcdPlanarSolid>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<hkcdPlanarSolid>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkRefPtr_hkcdPlanarSolid

// @f4 0x141f04080  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkcdPlanarSolid {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417f2aa0 (the real name: class hkDataObject & hkArray<class hkDataObject,struct hkContainerHeapAllocator>::expandOne(void)); 0x1414d7200 (hkArrayUtil::_reserveMore)


// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the null constructor)
class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}

    hkDataObjectImpl* m_impl;
};

class hkMemoryAllocator;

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
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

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

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T& expandOne();
};

// hkArray<T, Allocator>::expandOne (src: PC_PDB_2019 0x1417f2aa0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
T& hkArray<T, Allocator>::expandOne()
{
    return hkArrayBase<T>::_expandOne(AllocatorType().get(this));
}

template hkDataObject& hkArray<hkDataObject, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_hkcdPlanarSolid

// @f4 0x141f040e0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkRefPtr_hkcdConvexCellsCollection {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417f2aa0 (the real name: class hkDataObject & hkArray<class hkDataObject,struct hkContainerHeapAllocator>::expandOne(void)); 0x1414d7200 (hkArrayUtil::_reserveMore)


// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the null constructor)
class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}

    hkDataObjectImpl* m_impl;
};

class hkMemoryAllocator;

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
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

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

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T& expandOne();
};

// hkArray<T, Allocator>::expandOne (src: PC_PDB_2019 0x1417f2aa0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
T& hkArray<T, Allocator>::expandOne()
{
    return hkArrayBase<T>::_expandOne(AllocatorType().get(this));
}

template hkDataObject& hkArray<hkDataObject, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_hkRefPtr_hkcdConvexCellsCollection

// @f4 0x141f04140  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkcdPlanarGeometryPolygonCollection {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417f2aa0 (the real name: class hkDataObject & hkArray<class hkDataObject,struct hkContainerHeapAllocator>::expandOne(void)); 0x1414d7200 (hkArrayUtil::_reserveMore)


// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the null constructor)
class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}

    hkDataObjectImpl* m_impl;
};

class hkMemoryAllocator;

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
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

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

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T& expandOne();
};

// hkArray<T, Allocator>::expandOne (src: PC_PDB_2019 0x1417f2aa0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
T& hkArray<T, Allocator>::expandOne()
{
    return hkArrayBase<T>::_expandOne(AllocatorType().get(this));
}

template hkDataObject& hkArray<hkDataObject, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_hkcdPlanarGeometryPolygonCollection

// @f4 0x141f04500  Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollectionmanager.inl:23
namespace ns_hkcdPlanarGeometryPrimitives_CollectionManager_getUnusedCollection_hkcdPlanarSolid {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(_RTL_CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(_RTL_CRITICAL_SECTION *);

class hkCriticalSection {
  __declspec(align(8)) char m_section[40];

public:
  void enter() {
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section));
  }
  void leave() {
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_section));
  }
};
namespace hkcdPlanarGeometryPrimitives {
template <int BlockSize> class Collection : public hkReferencedObject {
public:
  hkArray<int> m_storage;
  unsigned m_primaryBitmap, m_secondaryBitmaps[26], m_freeBlocks[26][32];
  void clear();
};
template <class T> class CollectionManager : public hkReferencedObject {
public:
  int m_maxSize, m_lastReturnedCollectionId;
  hkArray<hkRefPtr<T>> m_collectionsArray;
  hkCriticalSection m_criticalSection;
  void getUnusedCollection(hkRefPtr<T> &);
};
} // namespace hkcdPlanarGeometryPrimitives
class hkcdPlanarSolid {
public:
  struct ArraySlot {
    unsigned m_offset, m_size;
  };
  struct SlotFreeList {
    hkArray<ArraySlot> m_elements;
    int m_firstFree;
    SlotFreeList() : m_firstFree(-1) {}
  };
  struct ArrayMgr : hkcdPlanarGeometryPrimitives::Collection<28> {
    SlotFreeList m_arrays;
    virtual ~ArrayMgr();
  };
};
namespace hkcdPlanarGeometryPrimitives {
// src: PC_PDB_2019 0x141f04500
template <>
void CollectionManager<hkcdPlanarSolid::ArrayMgr>::getUnusedCollection(
    hkRefPtr<hkcdPlanarSolid::ArrayMgr> &collection) {
  typedef hkcdPlanarSolid::ArrayMgr ArrayMgr;
  m_criticalSection.enter();
  if (m_lastReturnedCollectionId >= 0) {
    int count = 0;
    const int n = m_collectionsArray.getSize();
    while (m_collectionsArray[m_lastReturnedCollectionId]->getReferenceCount() >
               1 &&
           count < n) {
      ++count;
      ++m_lastReturnedCollectionId;
      if (m_lastReturnedCollectionId >= n - 1)
        m_lastReturnedCollectionId = 0;
    }
  }
  if (m_lastReturnedCollectionId < 0 ||
      m_collectionsArray[m_lastReturnedCollectionId]->getReferenceCount() > 1) {
    if (m_collectionsArray.getSize() > m_maxSize) {
      ArrayMgr *fresh = new ArrayMgr;
      if (fresh)
        fresh->clear();
      collection.setAndDontIncrementRefCount(fresh);
      m_criticalSection.leave();
      return;
    }
    m_collectionsArray.expandOne();
    m_lastReturnedCollectionId = m_collectionsArray.getSize() - 1;
    ArrayMgr *fresh = new ArrayMgr;
    if (fresh)
      fresh->clear();
    m_collectionsArray[m_lastReturnedCollectionId].setAndDontIncrementRefCount(
        fresh);
  }
  collection = m_collectionsArray[m_lastReturnedCollectionId];
  m_criticalSection.leave();
  collection->clear();
}
} // namespace hkcdPlanarGeometryPrimitives
}   // namespace ns_hkcdPlanarGeometryPrimitives_CollectionManager_getUnusedCollection_hkcdPlanarSolid

// @f4 0x141f04b10  Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollectionmanager.inl:23
#pragma push_macro("NOMINMAX")
#pragma push_macro("WIN32_LEAN_AND_MEAN")
namespace ns_hkcdPlanarGeometryPrimitives_CollectionManager_getUnusedCollection_hkcdPlanarGeometryPolygonCollection {
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX

namespace hkcdPlanarGeometryPrimitives
{
template <int NumIdBits>
class Collection : public hkReferencedObject
{
public:
    void clear();

private:
    enum { NumFreeBlockClasses = NumIdBits - 2, NumFreeBlockBins = 32 };
    hkArray<hkUint32, hkContainerHeapAllocator> m_storage;
    hkUint32 m_freeBlockClassMask;
    hkUint32 m_freeBlockBinMasks[NumFreeBlockClasses];
    hkUint32 m_freeBlockLists[NumFreeBlockClasses][NumFreeBlockBins];
};

template <class T>
class CollectionManager : public hkReferencedObject
{
public:
    void getUnusedCollection(hkRefPtr<T>& collectionOut);

private:
    int m_maxCollections;
    int m_nextCollection;
    hkArray<hkRefPtr<T>, hkContainerHeapAllocator> m_collections;
    CRITICAL_SECTION m_lock;
};
} // namespace hkcdPlanarGeometryPrimitives

class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
};

static_assert(sizeof(hkcdPlanarGeometryPolygonCollection) == 0xd90, "Polygon collection layout");

// Default constructor entry point for storage from the Havok heap.
hkcdPlanarGeometryPolygonCollection* hkcdPlanarGeometryPolygonCollection_ctor(hkcdPlanarGeometryPolygonCollection* storage);

namespace
{
inline hkcdPlanarGeometryPolygonCollection* createPolygonCollection()
{
    typedef hkcdPlanarGeometryPolygonCollection PolygonCollection;
    PolygonCollection* storage =
        static_cast<PolygonCollection*>(PolygonCollection::operator new(sizeof(PolygonCollection)));
    return storage ? hkcdPlanarGeometryPolygonCollection_ctor(storage) : 0;
}
} // namespace

namespace hkcdPlanarGeometryPrimitives
{
// src: PC_PDB_2019 0x141f04b10
template <>
void CollectionManager<hkcdPlanarGeometryPolygonCollection>::getUnusedCollection(
    hkRefPtr<hkcdPlanarGeometryPolygonCollection>& collection)
{
    typedef hkcdPlanarGeometryPolygonCollection PolygonCollection;

    EnterCriticalSection(&m_lock);
    hkLong currentIndex = m_nextCollection;
    if (static_cast<int>(currentIndex) >= 0) {
        const int count = m_collections.getSize();
        for (int visited = 0;
             m_collections[static_cast<int>(currentIndex)]->getReferenceCount() > 1 && visited < count;) {
            const int next = static_cast<int>(currentIndex) + 1;
            ++visited;
            m_nextCollection = next >= count - 1 ? 0 : next;
            currentIndex = m_nextCollection;
        }
    }

    if (m_nextCollection < 0 || m_collections[m_nextCollection]->getReferenceCount() > 1) {
        if (m_collections.getSize() > m_maxCollections) {
            collection.setAndDontIncrementRefCount(createPolygonCollection());
            LeaveCriticalSection(&m_lock);
            return;
        }

        m_collections.expandOne();
        m_nextCollection = m_collections.getSize() - 1;
        m_collections[m_nextCollection].setAndDontIncrementRefCount(createPolygonCollection());
    }

    collection = m_collections[m_nextCollection];
    LeaveCriticalSection(&m_lock);
    collection->clear();
}
} // namespace hkcdPlanarGeometryPrimitives
}   // namespace ns_hkcdPlanarGeometryPrimitives_CollectionManager_getUnusedCollection_hkcdPlanarGeometryPolygonCollection
#pragma pop_macro("NOMINMAX")
#pragma pop_macro("WIN32_LEAN_AND_MEAN")

// @f4 0x141f04df0  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:65
namespace ns_hkcdOperandImpl_SrcPoly_less {
struct SrcPoly { unsigned char unknown[4]; unsigned key; };

bool hkcdOperandImpl_SrcPoly_less(const SrcPoly* pa, const SrcPoly* pb)
{
    return pa->key < pb->key;
}
}   // namespace ns_hkcdOperandImpl_SrcPoly_less

// @f4 0x141f04e00  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkcdPlanarGeometryPolygonCollection {
// src: PC_PDB_2019 0x141f04e00
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdPlanarGeometryPolygonCollection { public: struct PolygonIdDiscriminant; };



template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned int, 0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned int, 0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>));
    }
    std::copy_n(&e, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hkcdPlanarGeometryPolygonCollection

// @f4 0x141f04e50  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_pushBack_hkcdPlanarCsgOperand {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};




struct hkcdPlanarCsgOperand
{
    struct GeomSource
    {
        hkRefPtr<hkcdPlanarGeometry> m_geometry;
        int m_materialOffset;
        int m_numMaterialIds;
        unsigned int m_flipPolygons;
    };
};

template <class T, class A>
class hkArray
{
public:
    void pushBack(const T& e);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141f04e50
template <>
void hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::pushBack(const hkcdPlanarCsgOperand::GeomSource& e)
{
    if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(hkcdPlanarCsgOperand::GeomSource));
    ::new (&m_data[m_size]) hkcdPlanarCsgOperand::GeomSource(e);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hkcdPlanarCsgOperand

// @f4 0x141f04ef0  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.inl:118
namespace ns_hkcdPlanarCsgOperand_removeGeometrySources {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct hkcdPlanarCsgOperand {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* data;
    uint32_t size;
    uint32_t capacity;
    void removeGeometrySources();
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkcdPlanarCsgOperand_GeomSource_dtor(Object* entry);

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkcdPlanarCsgOperand::removeGeometrySources()
{
    Object* entries = (Object*)data;
    for (int index = (int)size - 1; index >= 0; --index) {
        Object& entry = entries[index];
        hkcdPlanarCsgOperand_GeomSource_dtor(&entry);
    }
    uint32_t capacity = this->capacity;
    size = 0;
    if ((int)capacity >= 0)
        Allocator()->bufFree(data, ((capacity & 0x3fffffff) * 3) * 8);
    data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkcdPlanarCsgOperand_removeGeometrySources

// @f4 0x141f05130  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkcdPlanarSolid_ArrayMgr_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f05130
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdPlanarSolid_ArrayMgr_setAndDontIncrementRefCount

// @f4 0x141f051a0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkcdConvexCellsCollection_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f051a0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdConvexCellsCollection_setAndDontIncrementRefCount

// @f4 0x141f05210  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkcdConvexCellsTree3D_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f05210
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdConvexCellsTree3D_setAndDontIncrementRefCount

// @f4 0x141f05280  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkcdPlanarCsgOperand_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f05280
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdPlanarCsgOperand_setAndDontIncrementRefCount

// @f4 0x141f052f0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkcdPlanarGeometry_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f052f0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdPlanarGeometry_setAndDontIncrementRefCount

// @f4 0x141f05360  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkcdPlanarGeometryPolygonCollection_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f05360
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdPlanarGeometryPolygonCollection_setAndDontIncrementRefCount

// @f4 0x141f053d0  Havok/common/base/types/hkrefptr.inl:139
namespace ns_hkRefPtr_hkcdPlanarSolid_setAndDontIncrementRefCount {

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f053d0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdPlanarSolid_setAndDontIncrementRefCount

// @f4 0x141f05440  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.inl:46
namespace ns_hkcdPlanarCsgOperand_setDanglingGeometry {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    void setDanglingGeometry(hkcdPlanarGeometry* geom);

    uint64_t m_geometry_m_pntr;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
};

// src: PC_PDB_2019 0x141f05440
void hkcdPlanarCsgOperand::setDanglingGeometry(hkcdPlanarGeometry* geom)
{
    m_danglingGeometry = geom;
}
}   // namespace ns_hkcdPlanarCsgOperand_setDanglingGeometry

// @f4 0x141f054d0  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.inl:27
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    void setGeometry(hkcdPlanarGeometry* geom);


    hkRefPtr<hkcdPlanarGeometry> m_geometry;
};

// src: PC_PDB_2019 0x141f054d0
void hkcdPlanarCsgOperand::setGeometry(hkcdPlanarGeometry* geom)
{
    m_geometry = geom;
}

// @f4 0x141f05580  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.inl:89
namespace ns_hkcdPlanarCsgOperand_setRegions {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;



class hkcdConvexCellsTree3D : public hkReferencedObject
{
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    void setRegions(hkcdConvexCellsTree3D* regions);

    uint64_t m_geometry_m_pntr;
    uint64_t m_danglingGeometry_m_pntr;
    uint64_t m_solid_m_pntr;
    uint64_t m_geomSources_m_data;
    uint64_t unk030;
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// src: PC_PDB_2019 0x141f05580
void hkcdPlanarCsgOperand::setRegions(hkcdConvexCellsTree3D* regions)
{
    m_regions = regions;
}
}   // namespace ns_hkcdPlanarCsgOperand_setRegions

// @f4 0x141f05610  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hkHandle_uint_0_hkcdPlanarCsgOperand {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f05610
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
}   // namespace ns_hkArray_setSize_hkHandle_uint_0_hkcdPlanarCsgOperand

// @f4 0x141f05670  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_PlaneIdDiscriminant {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f05670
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
}   // namespace ns_hkArray_setSize_PlaneIdDiscriminant

// @f4 0x141f056d0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkcdOperandImpl_SrcPoly_hkContainerHeapAllocator_setSize {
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

// src: PC_PDB_2019 0x141f056d0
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
}   // namespace ns_hkArray_hkcdOperandImpl_SrcPoly_hkContainerHeapAllocator_setSize

// @f4 0x141f059a0  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.inl:68
namespace ns_hkcdPlanarCsgOperand_setSolid {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;




class hkcdPlanarCsgOperand : public hkReferencedObject
{
public:
    void setSolid(hkcdPlanarSolid* solid);

    uint64_t m_geometry_m_pntr;
    uint64_t m_danglingGeometry_m_pntr;
    hkRefPtr<hkcdPlanarSolid> m_solid;
};

// src: PC_PDB_2019 0x141f059a0
void hkcdPlanarCsgOperand::setSolid(hkcdPlanarSolid* solid)
{
    m_solid = solid;
}
}   // namespace ns_hkcdPlanarCsgOperand_setSolid
