// Functions of Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"
#include <Windows.h>
#include "types/hkcdPlanarEntityDebugger.h"

// @f4 0x141efb750  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:236
namespace ns_hkcdPlanarCsgOperand_dtor {

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};



template <class T>
struct hkRefPtr {
    T* m_pntr;

    __forceinline void setNull() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    __forceinline ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

class hkcdPlanarCsgOperand : public hkReferencedObject {
public:
    struct GeomSource {
        ~GeomSource();
        uint8_t unk00[0x18];
    };

    virtual ~hkcdPlanarCsgOperand();

    hkRefPtr<hkReferencedObject> m_solid;
    hkRefPtr<hkReferencedObject> m_danglingGeometry;
    hkRefPtr<hkReferencedObject> m_regions;
    hkObjArray<GeomSource> m_geomSources;
    hkRefPtr<hkReferencedObject> m_extra;
};

// src: PC_PDB_2019 0x141efb750
hkcdPlanarCsgOperand::~hkcdPlanarCsgOperand() {
    m_extra.setNull();
    m_regions.setNull();
    m_solid.setNull();
}
}   // namespace ns_hkcdPlanarCsgOperand_dtor

// @f4 0x141efb9c0  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:254
namespace ns_hkcdPlanarCsgOperand_getOrCreateConvexCellTree {
// Getting the operand's convex cell tree, building it when there is none (or when its connectivity setting does not
// match and a rebuild was asked for): a new cell geometry on the solid's planes, a new cell tree over it, then the
// tree is built from the solid.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

// The memory router's thread-local slot (hkMemoryRouter::s_memoryRouter) is not in the symbol map; read the router
// through its TLS index placeholder, as the shared havok_base.h does.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

// hkReferencedObject's class allocator, reading the router through the TLS placeholder.
class hkcdPlanarEntityBase : public hkReferencedObject
{
public:
    void* operator new(hk_size_t nbytes)
    {
        return static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap().blockAlloc(static_cast<int>(nbytes));
    }
    void operator delete(void* p, hk_size_t nbytes)
    {
        static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap().blockFree(p, static_cast<int>(nbytes));
    }
};

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;

class hkcdPlanarEntity : public hkcdPlanarEntityBase
{
public:
    hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarGeometryPolygonCollection;
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planesCollection, int initialPolyCapacity,
                       hkcdPlanarEntityDebugger* debugger);

    hkcdPlanarGeometryPlanesCollection* m_unk18;
    hkcdPlanarGeometryPolygonCollection* m_unk20;
    void* m_unk28;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
public:
    void* m_unk18;
    hkcdPlanarGeometryPlanesCollection* m_planes;

    hkcdPlanarGeometryPlanesCollection* accessPlanesCollection() { return m_planes; }
    hkcdPlanarEntityDebugger* accessDebugger() { return m_debugger; }
};

class hkcdConvexCellsTree3D : public hkcdPlanarEntityBase
{
public:
    hkcdConvexCellsTree3D(hkcdPlanarGeometry* geom, bool withConnectivity);
    void buildFromSolid(hkcdPlanarSolid* solid);

    hkUint8 m_unk10[0x30];
    bool m_buildCellConnectivity;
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

    hkcdConvexCellsTree3D* getOrCreateConvexCellTree(bool withConnectivity, bool rebuildIfConnectivityDoesntMatch);

    hkRefPtr<hkcdPlanarGeometry> m_geometry;
    hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
    hkRefPtr<hkcdPlanarSolid> m_solid;
    hkArray<GeomSource, ContainerHeap> m_geomSources;
    hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// src: PC_PDB_2019 0x141efb9c0
hkcdConvexCellsTree3D* hkcdPlanarCsgOperand::getOrCreateConvexCellTree(bool withConnectivity, bool rebuildIfConnectivityDoesntMatch)
{
    if (!m_regions || (rebuildIfConnectivityDoesntMatch && m_regions->m_buildCellConnectivity != withConnectivity))
    {
        hkcdPlanarGeometry* cellsGeom = new hkcdPlanarGeometry(m_solid->accessPlanesCollection(), 0, m_solid->accessDebugger());
        m_regions.setAndDontIncrementRefCount(new hkcdConvexCellsTree3D(cellsGeom, withConnectivity));
        cellsGeom->removeReference();
        m_regions->buildFromSolid(m_solid);
    }
    return m_regions;
}
}   // namespace ns_hkcdPlanarCsgOperand_getOrCreateConvexCellTree

// @f4 0x141efbc40  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:352
namespace ns_hkcdPlanarCsgOperand_simplifyFromBoundaries {
extern "C" {
extern unsigned long hkMemoryRouter_s_memoryRouter;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
}

// src: Havok Content Tools 2012.1.0
class hkcdPlanarGeometryPlanesCollection;
class hkcdConvexCellsTree3D;

struct HkRefBase {
    void** vftable;
    unsigned short refCount;
    unsigned short immortalFlags;
};

inline void releaseRef(HkRefBase* obj)
{
    if (obj->immortalFlags != 0) {
        for (;;) {
            unsigned int oldRef = *(unsigned int*)&obj->refCount;
            unsigned int newRef = (oldRef & 0xffff0000u) | ((oldRef - 1u) & 0xffffu);
            if (_InterlockedCompareExchange((long*)&obj->refCount, (long)newRef, (long)oldRef) == (long)oldRef) {
                if (!(newRef & 0xffffu)) {
                    void** const vt = obj->vftable;
                    ((void(__fastcall*)(HkRefBase*))vt[3])(obj);
                }
                return;
            }
        }
    }
}

// src: Havok Content Tools 2012.1.0
class hkcdPlanarGeometryPlanesCollection {
public:
    void** vftable;
    unsigned short refCount;
    unsigned short immortalFlags;
    char reserved[0x28];

    hkcdPlanarGeometryPlanesCollection();
};

// The global Havok allocator used by hkArray's deallocation.
struct HkAllocatorGlobal {
    void** vftable;
    char reserved[0x28];
};
extern "C" HkAllocatorGlobal hkContainerHeapAllocator_s_alloc;

namespace hkcdPlanarGeometryPolygonCollection {
struct PolygonIdDiscriminant {};
}
namespace hkcdPlanarGeometryPrimitives {
struct PlaneIdDiscriminant {};
}


template <typename T, typename A>
class hkArray {
public:
    T* data;
    int size;
    int capacity;

    hkArray() : data(nullptr), size(0), capacity((int)0x80000000) {}

    ~hkArray()
    {
        const int cap = capacity;
        size = 0;
        if (cap >= 0) {
            void** const vt = hkContainerHeapAllocator_s_alloc.vftable;
            ((void(__fastcall*)(HkAllocatorGlobal*, T*, int))vt[4])(&hkContainerHeapAllocator_s_alloc, data,
                                                                   (cap & 0x3fffffff) * (int)sizeof(T));
        }
        data = nullptr;
        capacity = (int)0x80000000;
    }
};

typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
typedef hkHandle<unsigned int, 0x0fffffff, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

// src: Havok Content Tools 2012.1.0
class hkcdPlanarGeometry {
public:
    char reserved[0x28];
    hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection* planes, int, hkcdPlanarEntityDebugger* dbg);
    virtual ~hkcdPlanarGeometry();
    void getAllPolygons(hkArray<PolygonId, hkContainerHeapAllocator>& ids) const;
    void getAllPolygonsPlanes(hkArray<PolygonId, hkContainerHeapAllocator> const& polygonIds,
                              hkArray<PlaneId, hkContainerHeapAllocator>& planeIds, bool computeUnused) const;
};

class hkPseudoRandomGenerator {
public:
    int seed;
    int state;
    hkPseudoRandomGenerator(int s) : seed(s), state(s) {}
};

class hkcdPlanarSolid {
public:
    void computeBoundary(hkcdConvexCellsTree3D* tree, hkcdPlanarGeometry& geom, hkcdPlanarEntityDebugger* dbg);
    void clear();
    void buildTree(hkcdPlanarGeometry& geom,
                   hkPseudoRandomGenerator& rng,
                   hkArray<PlaneId, hkContainerHeapAllocator>& planeIds,
                   hkArray<PolygonId, hkContainerHeapAllocator> const& polygonIds,
                   bool deleteInput,
                   hkcdPlanarEntityDebugger* dbg);
};


class hkcdConvexCellsTree3D;

// src: PC_PDB_2019 0x141efbc40
class hkcdPlanarCsgOperand {
public:
    hkReferencedObject base;
    hkcdPlanarGeometry* m_geometry;
    hkcdPlanarGeometry* m_danglingGeometry;
    hkcdPlanarSolid* m_solid;
    char m_geomSources[16];
    hkcdConvexCellsTree3D* m_regions;

    hkcdConvexCellsTree3D* getOrCreateConvexCellTree(bool, bool);
    void simplifyFromBoundaries();
};

void hkcdPlanarCsgOperand::simplifyFromBoundaries()
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* allocator = *(void**)((char*)tls + 0x58);
    void** allocVt = *(void***)allocator;
    void* mem = ((void*(__fastcall*)(void*, size_t))allocVt[1])(allocator, 0x40);

    hkcdPlanarGeometryPlanesCollection* planes = mem ? new (mem) hkcdPlanarGeometryPlanesCollection() : nullptr;

    hkcdPlanarGeometry boundaries(planes, 0, nullptr);
    releaseRef((HkRefBase*)planes);

    hkcdPlanarSolid* solid = m_solid;
    solid->computeBoundary(getOrCreateConvexCellTree(true, true), boundaries, nullptr);

    hkArray<PolygonId, hkContainerHeapAllocator> polygonIds;
    boundaries.getAllPolygons(polygonIds);
    if (polygonIds.size != 0) {
        hkArray<PlaneId, hkContainerHeapAllocator> planeIds;
        boundaries.getAllPolygonsPlanes(polygonIds, planeIds, false);
        hkPseudoRandomGenerator rng(13);
        m_solid->clear();
        m_solid->buildTree(boundaries, rng, planeIds, polygonIds, false, nullptr);
    }

    if (m_regions)
        releaseRef((HkRefBase*)m_regions);
    m_regions = nullptr;
}
}   // namespace ns_hkcdPlanarCsgOperand_simplifyFromBoundaries

// @f4 0x141efd960  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:661
namespace ns_hkcdPlanarCsgOperand_buildDanglingGeometry {
namespace hkcdPlanarGeometryPrimitives {
template <int BlockSize> class Collection : public hkReferencedObject {
public:
  hkArray<int> m_storage;
  unsigned m_primaryBitmap, m_secondaryBitmaps[26], m_freeBlocks[26][32];
  void clear();
};
}

class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
class hkcdConvexCellsCollection {
public:
    struct CellIdDiscriminant;
};
class hkcdPlanarGeometryPolygonCollection {
public:
    struct PolygonIdDiscriminant;
};
typedef hkHandle<unsigned,0,hkcdConvexCellsCollection::CellIdDiscriminant> CellId;
typedef hkHandle<unsigned,0,hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
typedef hkArray<PolygonId> Polygons;
class hkcdPlanarEntity : public hkReferencedObject {
    hkcdPlanarEntityDebugger *m_debugger;
};
class hkcdPlanarGeometry : public hkcdPlanarEntity {
public:
    void getAllPolygons(Polygons&) const;
    void setPlanesCollection(hkcdPlanarGeometryPlanesCollection *,const int *__restrict);
    void appendGeometryPolygons(const hkcdPlanarGeometry &,const Polygons &,bool,Polygons &,int);
    void keepPolygons(const Polygons &);
};
class hkcdConvexCellsTree3D : public hkcdPlanarEntity {
public:
    hkcdConvexCellsCollection *m_cells;
    hkcdPlanarGeometry *m_mesh;
    PolygonId m_boundingPolys[6];
    bool m_buildCellConnectivity;
    void collectSolidCells(hkArray<CellId> &) const;
    void extractBoundaryPolygonsFromCellIds(const hkArray<CellId> &,hkcdPlanarGeometry &,Polygons &);
    void getUniquePolygonIdsFromCellIds(const hkArray<CellId> &,Polygons &);
};
namespace hkAlgorithm {
template <class T> class less {
public:
  bool operator()(const T&, const T&) const;
};
template <class T, class Less> void quickSortRecursive(T *, int, int, Less);
template <class T, class Less>
inline void quickSort(T *data, int size, Less less) {
  if (size > 1)
    quickSortRecursive(data, 0, size - 1, less);
}
template <class T> inline void quickSort(T *data, int size) {
  quickSort(data, size, less<T>());
}
}

class hkcdPlanarSolid : public hkcdPlanarEntity {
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
  struct NodeIdDiscriminant;
  typedef hkHandle<unsigned,0xffffffff,NodeIdDiscriminant> NodeId;
  void *m_nodes;
  hkcdPlanarGeometryPlanesCollection *m_planes;
  NodeId m_rootNodeId;
friend class hkcdPlanarCsgOperand;
protected:
  void classifyPolygons(hkcdPlanarGeometry &,NodeId,const Polygons &,Polygons &,Polygons &,Polygons &,ArrayMgr &) const;
public:
  void computeBoundary(hkcdConvexCellsTree3D *,hkcdPlanarGeometry &,hkcdPlanarEntityDebugger *);
};

class hkcdPlanarCsgOperand : public hkcdPlanarEntity {
    hkcdPlanarGeometry* m_geometry;
public:
    void buildDanglingGeometry(bool, bool, hkcdPlanarSolid*);
};
// src: PC_PDB_2019 0x141efd960
void hkcdPlanarCsgOperand::buildDanglingGeometry(bool split, bool negPart, hkcdPlanarSolid* cutoutSolid) {
    if (m_geometry && split) {
        Polygons insidePolyIds, boundaryPolyIds, outsidePolyIds, originalPolyIds;
        m_geometry->getAllPolygons(originalPolyIds);
        {
            hkcdPlanarGeometry& geometry = *m_geometry;
            hkcdPlanarSolid::ArrayMgr manager;
            manager.clear();
            cutoutSolid->classifyPolygons(geometry, cutoutSolid->m_rootNodeId, originalPolyIds, insidePolyIds, boundaryPolyIds, outsidePolyIds, manager);
        }
        if (negPart) {
            hkAlgorithm::quickSort(outsidePolyIds.begin(), outsidePolyIds.getSize());
            m_geometry->keepPolygons(outsidePolyIds);
        } else {
            hkAlgorithm::quickSort(insidePolyIds.begin(), insidePolyIds.getSize());
            m_geometry->keepPolygons(insidePolyIds);
        }
    }
}
}   // namespace ns_hkcdPlanarCsgOperand_buildDanglingGeometry

// @f4 0x141efdbf0  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:691
namespace ns_hkcdPlanarCsgOperand_buildFinalGeometry {
class hkcdPlanarGeometryPlanesCollection;
class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPolygonCollection {
public:
  struct PolygonIdDiscriminant;
  typedef hkHandle<unsigned, 0, PolygonIdDiscriminant> PolygonId;
};
typedef hkArray<hkcdPlanarGeometryPolygonCollection::PolygonId> PolygonIds;
class hkcdPlanarGeometry : public hkReferencedObject {
public:
  char m_geometryStorage[32];
  hkcdPlanarGeometry(hkcdPlanarGeometryPlanesCollection *, int,
                     hkcdPlanarEntityDebugger *);
  void getAllPolygons(PolygonIds &) const;
  void appendGeometryPolygons(const hkcdPlanarGeometry &, const PolygonIds &,
                              bool, PolygonIds &, int);
};
class hkcdPlanarCsgOperand : public hkReferencedObject {
public:
  hkRefPtr<hkcdPlanarGeometry> m_geometry, m_extraGeometry;
  const hkcdPlanarGeometryPlanesCollection *getPlanesCollection() const;
public:
    void buildFinalGeometry(hkRefPtr<hkcdPlanarGeometry> &result) const;
};
void hkcdPlanarCsgOperand::buildFinalGeometry(
                   hkRefPtr<hkcdPlanarGeometry> &geomOut) const {
  if (!m_extraGeometry) {
    geomOut = m_geometry;
    return;
  }
  geomOut.setAndDontIncrementRefCount(
      new hkcdPlanarGeometry(const_cast<hkcdPlanarGeometryPlanesCollection *>(
                                 getPlanesCollection()),
                             0, 0));
  PolygonIds srcPolyIds, tmpPolyIds;
  m_geometry->getAllPolygons(srcPolyIds);
  geomOut->appendGeometryPolygons(*m_geometry, srcPolyIds, false, tmpPolyIds,
                                 0);
  srcPolyIds.setSize(0);
  m_extraGeometry->getAllPolygons(srcPolyIds);
  geomOut->appendGeometryPolygons(*m_extraGeometry, srcPolyIds, false,
                                 tmpPolyIds, 0);
}
}   // namespace ns_hkcdPlanarCsgOperand_buildFinalGeometry

// @f4 0x141efdfa0  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:948
namespace ns_hkcdPlanarCsgOperand_removeUnusedPlanes {
// Havok 2014.1 hkBitField.h
template <class Storage>
struct hkBitFieldStorage
{
	public:
		__forceinline hkBitFieldStorage()
		:	m_words(0)
		,	m_numBits(0)
		{}

		__forceinline int getOffset() const	{	return 0;	}

	public:
		Storage m_words;
		int m_numBits;
};

typedef hkBitFieldStorage< hkArray<hkUint32> >	hkBitFieldArrayStorage;

// Havok 2014.1 hkBitField.h
template <class Storage>
class hkBitFieldBase
{
	public:
		__forceinline hkBitFieldBase() : m_storage() {}
		inline ~hkBitFieldBase() {}

		__forceinline int getNumWords() const { return m_storage.getOffset() + m_storage.m_words.getSize(); }
		__forceinline int getOffset() const { return m_storage.getOffset(); }
		__forceinline hkUint32* accessWords() { return m_storage.m_words.begin(); }
		__forceinline const hkUint32* getWords() const { return m_storage.m_words.begin(); }

		template <class S>
		__forceinline void setNot(const hkBitFieldBase<S>& a);

		void setSizeAndFill(int startBit, int numBits, int fillValue);

	public:
		Storage m_storage;
};

// Havok 2014.1 hkBitField.inl
namespace hkBitFieldImpl
{
	static __forceinline hkUint32 __cdecl op_not_b(hkUint32 a, hkUint32 b) { return ~b; }

	template <class T, class U, class Op>
	static __forceinline void __cdecl inplaceBitwiseOp(hkBitFieldBase<U>& ret, const hkBitFieldBase<T>& a, Op op)
	{
		const int deltaOffset = a.getOffset() - ret.getOffset();

		hkUint32* __restrict		wThis	= &ret.accessWords()[deltaOffset];
		const hkUint32* __restrict	wOther	= a.getWords();

		int len = a.getNumWords() - a.getOffset();
		while ( len-- )
		{
			wThis[len] = op(wThis[len], wOther[len]);
		}
	}
}

// Havok 2014.1 hkBitField.inl
template <class Storage>
template <class S>
__forceinline void hkBitFieldBase<Storage>::setNot(const hkBitFieldBase<S>& a)
{
	hkBitFieldImpl::inplaceBitwiseOp(*this, a, hkBitFieldImpl::op_not_b);
}

// Havok 2014.1 hkBitField.h
class hkBitField : public hkBitFieldBase< hkBitFieldArrayStorage >
{
	public:
		typedef hkBitFieldBase< hkBitFieldArrayStorage > Base;

		__forceinline hkBitField() : Base() {}
};

// Havok 2014.1 hkcdPlanarGeometryPlanesCollection.h
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	public:
		typedef hkcdPlanarGeometryPrimitives::Plane			Plane;
		typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12>		OrientationCache;

		hkcdPlanarGeometryPlanesCollection(const hkcdPlanarGeometryPlanesCollection& other);
		virtual ~hkcdPlanarGeometryPlanesCollection();

		void removePlanes(const hkBitField& planesToRemove, hkArray<int>* planeRemapOut);

		__forceinline int getNumPlanes() const { return m_planes.getSize(); }

	protected:
		hkVector4 m_offsetAndScale;
		hkArray<Plane> m_planes;
		mutable OrientationCache* m_cache;
		mutable hkCriticalSection* m_criticalAccess;
};

// Havok 2014.1 hkcdPlanarCsgOperand.h
class hkcdPlanarCsgOperand : public hkReferencedObject
{
	public:
		typedef hkcdPlanarGeometryPlanesCollection	PlanesCollection;

		const PlanesCollection* getPlanesCollection() const;
		void setPlanesCollection(const PlanesCollection* newPlanes, const int* __restrict planeRemapTable);
		void removeUnusedPlanes();

	protected:
		void collectUsedPlaneIds(hkBitField& usedPlaneIdsOut) const;
};

// src: PC_PDB_2019 0x141efdfa0
void hkcdPlanarCsgOperand::removeUnusedPlanes()
{
	// Collect the planes used by the operand
	PlanesCollection* planes = const_cast<PlanesCollection*>(getPlanesCollection());
	const int numPlanes = planes->getNumPlanes();
	hkBitField usedPlaneIds;
	usedPlaneIds.setSizeAndFill(0, numPlanes, 0);
	collectUsedPlaneIds(usedPlaneIds);

	// Use a temporary copy while the planes are removed
	PlanesCollection oldPlanes(*planes);
	planes->addReference();
	setPlanesCollection(&oldPlanes, 0);

	// Remove the unused planes and remap
	hkArray<int> remappedPlanes;
	usedPlaneIds.setNot(usedPlaneIds);
	planes->removePlanes(usedPlaneIds, &remappedPlanes);
	setPlanesCollection(planes, remappedPlanes.begin());
	planes->removeReference();
}
}   // namespace ns_hkcdPlanarCsgOperand_removeUnusedPlanes

// @f4 0x141efe840  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:772
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdPlanarCsgOperand_copyData_hkcdPlanarGeometryPlanesCollection {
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
namespace hkcdPlanarGeometryPrimitives {
    template<class Coll> class CollectionManager;
}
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
    enum Operation { OP_UNION = 0, OP_INTERSECTION = 1, OP_DIFFERENCE = 2 };   // 2014 SDK hkcdPlanarGeometryBooleanUtil.h:33-38
    struct BooleanState;
    // Havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.h:42  (size 0x1)
    struct BooleanState
    {
    };
};
// Havok/geometry/collide/datastructures/planar/hkcdplanarentity.h:45  (size 0x18)
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;   // 0x10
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
    hkcdPlanarSolid(const hkcdPlanarSolid& other);   // src: Havok 2014.1.0 hkcdPlanarSolid.h (copy constructor)
    void setPlanesCollection(const hkcdPlanarGeometryPlanesCollection* newPlanes, int* __restrict planeRemapTable, bool addMissingPlanes = false);   // src: Havok 2014.1.0 hkcdPlanarSolid.h:232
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
    __forceinline const hkcdPlanarGeometry* getGeometry() const { return m_geometry; }
    __forceinline const hkcdConvexCellsTree3D* getRegions() const { return m_regions; }
    __forceinline const hkArray<hkcdPlanarCsgOperand::GeomSource,hkContainerHeapAllocator>& getGeometrySources() const { return m_geomSources; }
    void setGeometry(hkcdPlanarGeometry* geom);
    void setSolid(hkcdPlanarSolid* solid);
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
        void copy(const Collection<28>& other);   // src: Havok 2014.1.0 hkcdPlanarGeometryPrimitivesCollection.h (copy)
        void clear();   // src: Havok 2014.1.0 hkcdPlanarGeometryPrimitivesCollection.h:105
        __forceinline Collection() {}
        __forceinline void blockFree(unsigned int blockAddr) { blockFree(blockAddr, computePayloadSize(blockAddr)); }
    };
}
// Havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h:18  (size 0xd90)
class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    hkcdConvexCellsCollection() { clear(); }   // src: Havok 2014.1.0 hkcdConvexCellsCollection.h:103-106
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
    __forceinline const hkcdConvexCellsCollection* getCells() const { return m_cells; }
    __forceinline const hkcdPlanarGeometry* getGeometry() const { return m_mesh; }
    __forceinline hkcdPlanarGeometry* accessGeometry() { return m_mesh; }
};
// Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h:17  (size 0xd90)
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    hkcdPlanarGeometryPolygonCollection();   // src: Havok 2014.1.0 hkcdPlanarGeometryPolygonCollection.h:82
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
    void copyVerticesCacheFrom(const hkcdPlanarGeometry& other);   // src: Havok 2014.1.0 hkcdPlanarGeometry.h:150
    __forceinline const hkcdPlanarGeometryPolygonCollection& getPolygons() const { return *m_polys; }   // src: Havok 2014.1.0 hkcdPlanarGeometry.inl:43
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
    hkcdConvexCellsTree3D(hkcdConvexCellsCollection* cells, hkcdPlanarGeometry* geom, const hkcdConvexCellsTree3D& other);   // src: Havok 2014.1.0 hkcdConvexCellsTree3D.h:46
    void buildFromSolid(hkcdPlanarSolid* solid);
    void relabelCellsFromSolid(const hkcdPlanarSolid* solid);
    void splitCell(hkcdPlanarSolid* solid, CellId cellId, hkHandle<unsigned int,268435455,hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> splitPlaneId, CellId& insideCellIdOut, CellId& outsideCellIdOut);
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

// src: Havok 2014.1.0 Common/Base/Thread/CriticalSection/hkCriticalSection.h + Win32/hkWin32CriticalSection.inl (enter/leave); CRITICAL_SECTION as in the Windows SDK (WinNT.h, x64)
typedef struct _RTL_CRITICAL_SECTION_DEBUG* PRTL_CRITICAL_SECTION_DEBUG;
typedef struct _RTL_CRITICAL_SECTION
{
    PRTL_CRITICAL_SECTION_DEBUG DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
} CRITICAL_SECTION, *LPCRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(LPCRITICAL_SECTION lpCriticalSection);
class hkCriticalSection
{
public:
    void enter();
    void leave();
    CRITICAL_SECTION m_section;
};
inline void hkCriticalSection::enter()
{
    EnterCriticalSection(&m_section );
}
inline void hkCriticalSection::leave()
{
    LeaveCriticalSection(&m_section );
}

// src: Havok 2014.1.0 Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPrimitivesCollectionManager.h/.inl
namespace hkcdPlanarGeometryPrimitives
{
    template <class Coll>
    class CollectionManager : public hkReferencedObject
    {
        public:
            void getUnusedCollection(hkRefPtr<Coll>& collection);
        public:
            int m_maxSize;                                  // 0x10
            int m_lastReturnedCollectionId;                 // 0x14
            hkArray< hkRefPtr<Coll> > m_collectionsArray;   // 0x18
            hkCriticalSection m_criticalSection;            // 0x28
    };
}

template <class Coll>
void hkcdPlanarGeometryPrimitives::CollectionManager<Coll>::getUnusedCollection(hkRefPtr<Coll>& collection)
{
	m_criticalSection.enter();

	// Loop until we find a free collection
	if ( m_lastReturnedCollectionId >= 0 )
	{
		int nbSearches			= 0;
		const int nbColls		= m_collectionsArray.getSize();
		while ( m_collectionsArray[m_lastReturnedCollectionId]->getReferenceCount() > 1 && nbSearches < nbColls )
		{
			nbSearches++;
			m_lastReturnedCollectionId++;
			if ( m_lastReturnedCollectionId >= nbColls - 1 )
			{
				m_lastReturnedCollectionId = 0;
			}
		}
	}

	if ( m_lastReturnedCollectionId < 0 || m_collectionsArray[m_lastReturnedCollectionId]->getReferenceCount() > 1 )
	{
		// No more free collection, allocate a new one
		if ( m_collectionsArray.getSize() > m_maxSize )
		{
			// Maximum size reached (HK_WARN_ONCE is empty in release)
			collection.setAndDontIncrementRefCount(new Coll());
			m_criticalSection.leave();
			return;
		}

		m_collectionsArray.expandOne();
		m_lastReturnedCollectionId = m_collectionsArray.getSize() - 1;
		m_collectionsArray[m_lastReturnedCollectionId].setAndDontIncrementRefCount(new Coll());
	}

	collection = m_collectionsArray[m_lastReturnedCollectionId];
	m_criticalSection.leave();
	collection->clear();
}

// src: Havok 2014.1.0 hkMonitorStream / hkTimerEntry layout; the timer record below is the game's inlined
// HK_TIMER_BEGIN/HK_TIMER_END expansion (label store, __rdtsc tick store, cursor advance).
struct hkTimerEntry { const char* m_label; unsigned int m_ticks; };
struct hkMonitorStreamHolder { unsigned __int64 m_start; hkTimerEntry* m_cursor; unsigned __int64 m_pad; hkTimerEntry* m_end; };
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];
inline void hkTimerRecord(hkMonitorStreamHolder* stream, const char* label)
{
    if (stream->m_cursor < stream->m_end)
    {
        hkTimerEntry* entry = stream->m_cursor;
        entry->m_label = label;
        entry->m_ticks = (unsigned int)__rdtsc();
        stream->m_cursor = entry + 1;
    }
}
// src: Havok 2014.1.0 hkcdPlanarCsgOperand.inl (setGeometry / setSolid / setRegions bodies, assertions compiled out)
__forceinline void hkcdPlanarCsgOperand::setGeometry(hkcdPlanarGeometry* geom)
{
    m_geometry = geom;
}
__forceinline void hkcdPlanarCsgOperand::setSolid(hkcdPlanarSolid* solid)
{
    m_solid = solid;
}
__forceinline void hkcdPlanarCsgOperand::setRegions(hkcdConvexCellsTree3D* regions)
{
    m_regions = regions;
}

// src: Havok 2013.2 hkcdPlanarCsgOperand.cpp:681 copyData (collection-manager overload, body);
// the game's build is the later form with the copySources argument, the copyVerticesCacheFrom
// calls and the geometry-source fixup loop, read from the listing at 0x141efe840.
// src: Havok 2014.1.0 hkcdPlanarCsgOperand.h:111 (signature with copySources)
void hkcdPlanarCsgOperand::copyData(const hkcdPlanarCsgOperand& operandSrc, hkcdPlanarGeometryPlanesCollection* dstPlaneCollection, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdPlanarGeometryPolygonCollection>* polysCollManager, hkcdPlanarGeometryPrimitives::CollectionManager<hkcdConvexCellsCollection>* cellsCollManager, bool copyRegions, bool copyGeometry, bool copySources)
{
    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance), "TtCopy operand");

    hkRefPtr<hkcdPlanarGeometryPolygonCollection> polysColl;
    hkRefPtr<hkcdConvexCellsCollection> cellsColl;

    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance), "TtCopy solid");
    if ( operandSrc.getSolid() )
    {
        hkcdPlanarSolid* solid = new hkcdPlanarSolid(*operandSrc.getSolid());
        solid->setPlanesCollection(dstPlaneCollection, 0);
        setSolid(solid);
        solid->removeReference();
    }
    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance), str_Et);

    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance), "TtCopy regions");
    if ( copyRegions && operandSrc.getRegions() )
    {
        polysCollManager->getUnusedCollection(polysColl);
        polysColl->copy(operandSrc.getRegions()->getGeometry()->getPolygons());
        hkcdPlanarGeometry* cellsGeom = new hkcdPlanarGeometry(dstPlaneCollection, polysColl, 0);
        cellsGeom->copyVerticesCacheFrom(*operandSrc.getRegions()->getGeometry());
        cellsCollManager->getUnusedCollection(cellsColl);
        cellsColl->copy(*operandSrc.getRegions()->getCells());
        hkcdConvexCellsTree3D* regions = new hkcdConvexCellsTree3D(cellsColl, cellsGeom, *operandSrc.getRegions());
        cellsGeom->removeReference();
        setRegions(regions);
        regions->removeReference();
    }
    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance), str_Et);

    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance), "TtCopy planar geom");
    if ( copyGeometry && operandSrc.getGeometry() )
    {
        polysCollManager->getUnusedCollection(polysColl);
        polysColl->copy(operandSrc.getGeometry()->getPolygons());
        hkcdPlanarGeometry* geom = new hkcdPlanarGeometry(dstPlaneCollection, polysColl, 0);
        geom->copyVerticesCacheFrom(*operandSrc.getGeometry());
        setGeometry(geom);
        geom->removeReference();
    }
    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance), str_Et);

    if ( copySources )
    {
        m_geomSources.append(operandSrc.getGeometrySources());
        if ( copyGeometry && operandSrc.getGeometry() )
        {
            const int numGeomSources = m_geomSources.getSize();
            for (int i = 0; i < numGeomSources; i++)
            {
                if ( m_geomSources[i].m_geometry.val() == operandSrc.getGeometry() )
                {
                    m_geomSources[i].m_geometry = m_geometry;
                }
            }
        }
    }
    hkTimerRecord((hkMonitorStreamHolder*)TlsGetValue(hkMonitorStream_m_instance), str_Et);
}
}   // namespace ns_hkcdPlanarCsgOperand_copyData_hkcdPlanarGeometryPlanesCollection
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141efef70  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:837
namespace ns_hkcdPlanarCsgOperand_createOperandWithSharedDataAndClonedPlanes {

// Havok 2014.1 hkcdPlanarEntity.h, hkcdPlanarGeometryPlanesCollection.h, hkcdPlanarGeometry.h, hkcdPlanarSolid.h,
// hkcdConvexCellsTree.h, hkcdConvexCellsTree3D.h, hkcdPlanarCsgOperand.h, only what this function uses.
class hkcdPlanarGeometryPolygonCollection
{
	public:

		struct PolygonIdDiscriminant;
		typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;
};

class hkcdConvexCellsCollection
{
	public:

		struct CellIdDiscriminant;
		typedef hkHandle<hkUint32, 0, CellIdDiscriminant> CellId;
		struct Cell;
};
class hkcdVertexGeometry;

class hkcdPlanarEntity : public hkReferencedObject
{
	public:

		__forceinline const hkcdPlanarEntityDebugger* getDebugger() const	{ return m_debugger; }

	protected:

		hkcdPlanarEntityDebugger* m_debugger;
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
	public:

		typedef hkcdPlanarGeometryPrimitives::Plane Plane;
		typedef hkcdPlanarGeometryPredicates::OrientationCacheBase<12> OrientationCache;

		enum Bounds
		{
			BOUND_POS_X	= 0,
			BOUND_NEG_X	= 1,
			BOUND_POS_Y	= 2,
			BOUND_NEG_Y	= 3,
			BOUND_POS_Z	= 4,
			BOUND_NEG_Z	= 5,
			NUM_BOUNDS	= 6,
		};

		hkcdPlanarGeometryPlanesCollection(const hkcdPlanarGeometryPlanesCollection& other);

	protected:

		hkVector4 m_offsetAndScale;
		hkArray<Plane> m_planes;
		mutable OrientationCache* m_cache;
		mutable hkCriticalSection* m_criticalAccess;
};

class hkcdPlanarGeometry : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		typedef hkcdVertexGeometry VertexStorage;

		hkcdPlanarGeometry(PlanesCollection* planesCollection, hkcdPlanarGeometryPolygonCollection* polygonCollection, hkcdPlanarEntityDebugger* debugger = 0);
		virtual ~hkcdPlanarGeometry();

		__forceinline const hkcdPlanarGeometryPolygonCollection& getPolygons() const	{ return *m_polys; }

	protected:

		hkRefPtr<PlanesCollection> m_planes;
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;
		hkRefPtr<VertexStorage> m_vertices;
};

class hkcdPlanarSolid : public hkcdPlanarEntity
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		struct NodeIdDiscriminant;
		typedef hkHandle<hkUint32, 0xFFFFFFFFU, NodeIdDiscriminant> NodeId;
		struct NodeStorage;

		hkcdPlanarSolid(NodeStorage* nodeStorage, NodeId rootNodeId, const PlanesCollection* planesCollection, hkcdPlanarEntityDebugger* debugger = 0);
		virtual ~hkcdPlanarSolid();

		void setPlanesCollection(const PlanesCollection* newPlanes, int* __restrict planeRemapTable, bool addMissingPlanes);

		__forceinline const NodeStorage* getNodes() const		{ return m_nodes; }
		__forceinline const NodeId getRootNodeId() const		{ return m_rootNodeId; }

	protected:

		hkRefPtr<NodeStorage> m_nodes;
		hkRefPtr<const PlanesCollection> m_planes;
		NodeId m_rootNodeId;
};

template <class CellType, class CellIdType, class CellStorage>
class hkcdConvexCellsTree : public hkcdPlanarEntity
{
	public:

		__forceinline const CellStorage* getCells() const			{ return m_cells; }
		__forceinline const hkcdPlanarGeometry* getGeometry() const	{ return m_mesh; }

	protected:

		hkRefPtr<CellStorage> m_cells;
		hkRefPtr<hkcdPlanarGeometry> m_mesh;
};

class hkcdConvexCellsTree3D : public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkcdConvexCellsCollection::CellId, hkcdConvexCellsCollection>
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;
		typedef hkcdPlanarGeometryPolygonCollection::PolygonId PolygonId;

		hkcdConvexCellsTree3D(hkcdConvexCellsCollection* cells, hkcdPlanarGeometry* geom, const hkcdConvexCellsTree3D& other);
		virtual ~hkcdConvexCellsTree3D();

	protected:

		PolygonId m_boundingPolys[PlanesCollection::NUM_BOUNDS];
		bool m_buildCellConnectivity;
};

class hkcdPlanarCsgOperand : public hkReferencedObject
{
	public:

		typedef hkcdPlanarGeometryPlanesCollection PlanesCollection;

		struct GeomSource
		{
			public:

				__forceinline void* __cdecl operator new(hk_size_t, void* p)	{ return p; }
				__forceinline void __cdecl operator delete(void*, void*)	{ }

				~GeomSource();

			public:

				hkRefPtr<hkcdPlanarGeometry> m_geometry;
				hkInt32 m_materialOffset;
				hkInt32 m_numMaterialIds;
				hkBool32 m_flipPolygons;
		};

		hkcdPlanarCsgOperand();
		virtual ~hkcdPlanarCsgOperand();

		const PlanesCollection* getPlanesCollection() const;
		void setPlanesCollection(const PlanesCollection* newPlanes, const int* __restrict planeRemapTable);

		__forceinline void setGeometry(hkcdPlanarGeometry* geom)		{ m_geometry = geom; }
		__forceinline void setSolid(hkcdPlanarSolid* solid)			{ m_solid = solid; }
		__forceinline void setRegions(hkcdConvexCellsTree3D* regions)	{ m_regions = regions; }

		static void __cdecl createOperandWithSharedDataAndClonedPlanes(const hkcdPlanarCsgOperand* operandSrc, hkRefPtr<hkcdPlanarCsgOperand>& operandDst);

	protected:

		hkRefPtr<hkcdPlanarGeometry> m_geometry;
		hkRefPtr<hkcdPlanarGeometry> m_danglingGeometry;
		hkRefPtr<hkcdPlanarSolid> m_solid;
		hkArray<GeomSource> m_geomSources;
		hkRefPtr<hkcdConvexCellsTree3D> m_regions;
};

// Copies the operand: new planes collection, new geometry / solid / regions sharing the source data.
// src: PC_PDB_2019 0x141efef70
void __cdecl hkcdPlanarCsgOperand::createOperandWithSharedDataAndClonedPlanes(const hkcdPlanarCsgOperand* operandSrc, hkRefPtr<hkcdPlanarCsgOperand>& operandDst)
{
	const PlanesCollection* srcPlanes = operandSrc->getPlanesCollection();
	PlanesCollection* dstPlanes = new PlanesCollection(*srcPlanes);

	hkcdPlanarCsgOperand* dst = new hkcdPlanarCsgOperand();
	dst->setPlanesCollection(dstPlanes, 0);

	// Geometry
	const hkcdPlanarGeometry* srcGeom = operandSrc->m_geometry;
	hkRefPtr<hkcdPlanarGeometry> dstGeom;
	if ( srcGeom )
	{
		dstGeom.setAndDontIncrementRefCount(new hkcdPlanarGeometry(dstPlanes, const_cast<hkcdPlanarGeometryPolygonCollection*>(&srcGeom->getPolygons()), const_cast<hkcdPlanarEntityDebugger*>(srcGeom->getDebugger())));
		dst->setGeometry(dstGeom);
	}

	// Regions
	if ( const hkcdConvexCellsTree3D* srcRegions = operandSrc->m_regions )
	{
		hkRefPtr<hkcdPlanarGeometry> regionsGeom;
		regionsGeom.setAndDontIncrementRefCount(new hkcdPlanarGeometry(dstPlanes, const_cast<hkcdPlanarGeometryPolygonCollection*>(&srcRegions->getGeometry()->getPolygons())));

		hkRefPtr<hkcdConvexCellsTree3D> dstRegions;
		dstRegions.setAndDontIncrementRefCount(new hkcdConvexCellsTree3D(const_cast<hkcdConvexCellsCollection*>(srcRegions->getCells()), regionsGeom, *srcRegions));
		dst->setRegions(dstRegions);
	}

	// Solid
	if ( const hkcdPlanarSolid* srcSolid = operandSrc->m_solid )
	{
		hkRefPtr<hkcdPlanarSolid> dstSolid;
		dstSolid.setAndDontIncrementRefCount(new hkcdPlanarSolid(const_cast<hkcdPlanarSolid::NodeStorage*>(srcSolid->getNodes()), srcSolid->getRootNodeId(), dstPlanes, const_cast<hkcdPlanarEntityDebugger*>(srcSolid->getDebugger())));
		dstSolid->setPlanesCollection(dstPlanes, 0, false);
		dst->setSolid(dstSolid);
	}

	// Geometry sources
	const int numSources = operandSrc->m_geomSources.getSize();
	for (int k = 0; k < numSources; k++)
	{
		dst->m_geomSources.pushBack(operandSrc->m_geomSources[k]);
		if ( operandSrc->m_geomSources[k].m_geometry == srcGeom )
		{
			dst->m_geomSources[dst->m_geomSources.getSize() - 1].m_geometry = dstGeom;
		}
	}

	operandDst.setAndDontIncrementRefCount(dst);
	dstPlanes->removeReference();
}
}   // namespace ns_hkcdPlanarCsgOperand_createOperandWithSharedDataAndClonedPlanes

// @f4 0x141eff770  Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarCsgOperand.cpp:89
namespace ns_hkcdOperandImpl_buildBSPsFromGeometryPlanes {
class hkcdPlanarEntityDebugger;

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkHandle<hkUint32, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    int getNumPlanes() const { return m_planes.getSize(); }

    hkUint8 m_unk10[0x10];
    hkArray<hkUint64> m_planes;
};

class hkcdPlanarGeometryPolygonCollection : public hkReferencedObject
{
public:
    struct PolygonIdDiscriminant;

    hkArray<hkUint32> m_storage;
};

typedef hkHandle<hkUint32, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;

class hkcdPlanarGeometry : public hkReferencedObject
{
public:
    hkUint8 m_unk10[0x10];
    hkcdPlanarGeometryPolygonCollection* m_polys;
};

class hkcdVertexGeometry : public hkReferencedObject
{
public:
    struct VPolygonCollectionBase
    {
        struct VPolygonIdDiscriminant;
    };
    typedef hkHandle<hkUint32, 0, VPolygonCollectionBase::VPolygonIdDiscriminant> VPolygonId;

    static hkcdVertexGeometry* __cdecl createFromPlanarGeometry(const hkcdPlanarGeometry* geom,
                                                                const hkArray<PolygonId>& polygonIds);
    void getAllPolygonIds(hkArray<VPolygonId>& polygonIdsOut);
};

class hkcdPlanarSolid : public hkReferencedObject
{
public:
    hkcdPlanarSolid(const hkcdPlanarGeometryPlanesCollection* planes, int initialCapacity,
                    hkcdPlanarEntityDebugger* debugger);
    void buildConvex(const PlaneId* __restrict planeIds, int numPlanes);

    hkUint8 m_unk10[0x20];
};

class hkcdPlanarGeometrySimplifier
{
public:
    static void __cdecl buildSimplifyingSolidForPolygonGroup(hkcdPlanarGeometry* geom,
        const hkcdVertexGeometry* vertexGeom, const hkArray<hkcdVertexGeometry::VPolygonId>& polygonIds,
        hkcdPlanarSolid* solid);
};

namespace hkcdOperandImpl
{
    void buildBSPsFromGeometryPlanes(hkcdPlanarGeometry* geomIn, const hkArray<PolygonId>& boundaryPolyIds,
        const hkcdPlanarGeometryPlanesCollection* planesCollection, void* cells,
        hkArray<hkRefPtr<hkcdPlanarSolid> >& BSPsOut);
}

// src: PC_PDB_2019 0x141eff770
void hkcdOperandImpl::buildBSPsFromGeometryPlanes(hkcdPlanarGeometry* geomIn,
    const hkArray<PolygonId>& boundaryPolyIds, const hkcdPlanarGeometryPlanesCollection* planesCollection,
    void*, hkArray<hkRefPtr<hkcdPlanarSolid> >& BSPsOut)
{
    const int numPlaneIds = planesCollection->getNumPlanes() * 2;

    hkArray<hkArray<PolygonId> > planeIdToPolyIds;
    planeIdToPolyIds.setSize(numPlaneIds);

    for (int i = boundaryPolyIds.getSize() - 1; i >= 0; i--)
    {
        const hkUint32* polygon = &geomIn->m_polys->m_storage[boundaryPolyIds[i].value()];
        const PlaneId planeId(polygon[3] & 0x1FFFFFFF);
        const hkUint32 unflipped = planeId.value() & ~0x10000000;
        const int index = unflipped * 2 + (planeId.value() != unflipped ? 1 : 0);
        planeIdToPolyIds[index].pushBack(boundaryPolyIds[i]);
    }

    BSPsOut.setSize(numPlaneIds);

    for (int i = 0; i < numPlaneIds; i++)
    {
        hkArray<PolygonId>& polyIds = planeIdToPolyIds[i];
        if (polyIds.getSize())
        {
            BSPsOut[i].setAndDontIncrementRefCount(new hkcdPlanarSolid(planesCollection, 0, 0));

            if (polyIds.getSize() > 1)
            {
                hkcdVertexGeometry* vertexGeom =
                    hkcdVertexGeometry::createFromPlanarGeometry(geomIn, polyIds);
                hkArray<hkcdVertexGeometry::VPolygonId> vRepPolyIds;
                vertexGeom->getAllPolygonIds(vRepPolyIds);
                hkcdPlanarGeometrySimplifier::buildSimplifyingSolidForPolygonGroup(geomIn, vertexGeom,
                    vRepPolyIds, BSPsOut[i].val());
                vertexGeom->removeReference();
            }
            else
            {
                hkArray<PlaneId> edgePlaneIds; // Q14: declared before polyIds[0]/m_polys reads to match load order
                const PolygonId polyId = polyIds[0];
                const hkcdPlanarGeometryPolygonCollection* polys = geomIn->m_polys;
                const hkUint32* polygon = &polys->m_storage[polyId.value()];

                int numEdges = 0;
                for (const hkUint32* word = &polys->m_storage[polyId.value() + 3]; !(*word & 0x20000000); word += 2)
                {
                    numEdges += 2;
                }
                numEdges >>= 1;

                edgePlaneIds.setSize(numEdges);
                for (int e = 0; e < numEdges; e++)
                {
                    edgePlaneIds[e] = PlaneId(polygon[4 + 2 * e] & 0x1FFFFFFF);
                }
                BSPsOut[i].val()->buildConvex(edgePlaneIds.begin(), edgePlaneIds.getSize());
            }
        }
    }
}
}   // namespace ns_hkcdOperandImpl_buildBSPsFromGeometryPlanes

// @f4 0x141f013f0  Havok/common/base/container/freelistarray/hkfreelistarray.inl:24
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkFreeListArray_dtor_hkcdPlanarSolid {
// src: Havok 2014 SDK Common/Base/Container/FreeListArray/hkFreeListArray.inl:23-26 (destructor -> clear -> _clear(CanNotCheckForEmpty), line 41-60),
//      Common/Base/Container/BitField/hkBitField.h/.inl (hkLocalBitField), Common/Base/Container/LocalArray/hkLocalArray.h; layouts from PDB (hklayout 0x141f013f0)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkBitFieldValue { enum Initialized { ZERO = 0, ONE = 1 }; };

template <class T0>
class hkLocalArray : public hkArray<T0>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = (capacity ? hkAllocateStack<T0>(capacity) : 0);
        this->m_capacityAndFlags = capacity | hkArray<T0>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }
    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T0>::clear();
        }
        hkDeallocateStack<T0>(m_localMemory, m_initialCapacity);
    }
    T0* m_localMemory;
    int m_initialCapacity;
};

template <class Storage>
struct hkBitFieldStorage
{
    __forceinline hkBitFieldStorage(int startBit, int numBits) : m_words((numBits + 31) >> 5), m_numBits(numBits)
    {
        m_words.setSize((numBits + 31) >> 5);
    }
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int getOffset() const { return 0; }
    Storage m_words;
    int m_numBits;
};

template <class Storage>
class hkBitFieldBase
{
public:
    __forceinline hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue) : m_storage(0, numBits)
    {
        assignAll(initialValue);
    }
    inline ~hkBitFieldBase() {}
    __forceinline void assignAll(int bitVal)
    {
        hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
    }
    __forceinline int getSize() const { return m_storage.getSize(); }
    __forceinline int get(int index) const
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
    }
    __forceinline void set(int index)
    {
        const int wordIdx = (index >> 5) - m_storage.getOffset();
        m_storage.m_words[wordIdx] |= (1 << (index & 31));
    }
    Storage m_storage;
};
typedef hkBitFieldBase< hkBitFieldStorage< hkLocalArray<hkUint32> > > hkLocalBitField;

namespace hkcdPlanarSolid
{
    struct ArrayIdDiscriminant {};
    struct ArraySlot { unsigned int m_offset; unsigned int m_size; };
}

template <typename T>
struct hkDefaultFreeListArrayOperations
{
    __forceinline static void setEmpty(T& element, hkUint32 next) { (hkUint32&)element = next; }
    __forceinline static hkUint32 getNext(const T& element) { return (hkUint32&)element; }
};

template <typename VALUE_TYPE>
struct hkFreeListArrayElement { VALUE_TYPE m_pod; };

template <typename VALUE_TYPE, typename INDEX_TYPE, int GROWTH, typename OPERATIONS = hkDefaultFreeListArrayOperations<VALUE_TYPE> >
struct hkFreeListArray
{
    typedef hkFreeListArrayElement<VALUE_TYPE> ElementAsPod;
    __forceinline ~hkFreeListArray() { clear(); }
    __forceinline void clear()
    {
        hkLocalBitField isElementFree(m_elements.getSize(), hkBitFieldValue::ZERO);
        while (m_firstFree != -1)
        {
            isElementFree.set(m_firstFree);
            m_firstFree = OPERATIONS::getNext((VALUE_TYPE&)m_elements[m_firstFree]);
        }
        for (int i = 0; i < isElementFree.getSize(); ++i)
        {
            if (!isElementFree.get(i))
            {
                ((VALUE_TYPE&)m_elements[i]).~VALUE_TYPE();
            }
        }
        m_elements.clear();
    }
    hkArray<ElementAsPod> m_elements;
    hkInt32 m_firstFree;
};

typedef hkFreeListArray<hkcdPlanarSolid::ArraySlot, hkHandle<unsigned int, 4294967295u, hkcdPlanarSolid::ArrayIdDiscriminant>, 128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot> > hkcdPlanarSolidArrayList;
template hkcdPlanarSolidArrayList::~hkFreeListArray();
}   // namespace ns_hkFreeListArray_dtor_hkcdPlanarSolid
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f035c0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.inl:273
namespace ns_hkcdPlanarSolid_classifyPolygons_hkcdPlanarCsgOperand {
namespace hkcdPlanarGeometryPrimitives
{
    template <unsigned int N>
    class Collection
    {
    public:
        Collection()
        {
            m_flags = 0xffff0001u;
            m_capacity = 0x80000000u;
            m_data = 0;
            m_size = 0;
        }

        virtual ~Collection();
        void clear();

    private:
        uint32_t m_flags;
        void* m_data;
        uint32_t m_size;
        uint32_t m_capacity;
    };
}

class hkcdPlanarGeometry
{
};


struct hkcdPlanarGeometryPolygonCollection
{
    struct PolygonIdDiscriminant
    {
    };
};



class hkcdPlanarEntityDebugger;
class hkcdPlanarGeometryPlanesCollection;
struct hkcdPlanarSolid
{
    struct NodeIdDiscriminant
    {
    };

    typedef hkHandle<unsigned int, 0xFFFFFFFFu, NodeIdDiscriminant> NodeHandle;
    typedef hkArray<hkHandle<unsigned int, 0u, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> PolygonArray;

    struct Pool
    {
        void* m_data;
        uint32_t m_size;
        uint32_t m_capacity;
        uint32_t m_flags;

        Pool()
        {
            m_data = 0;
            m_size = 0;
            m_capacity = 0x80000000u;
            m_flags = 0xffffffffu;
        }
    };

    struct ArrayMgr : public hkcdPlanarGeometryPrimitives::Collection<28>
    {
        ArrayMgr()
        {
            clear();
        }

        virtual ~ArrayMgr();

    private:
        uint64_t m_workspace[430];
        Pool m_pool;
    };

    void classifyPolygons(hkcdPlanarGeometry& geometry,
                       const PolygonArray& polygonsA,
                       PolygonArray& polygonsB,
                       PolygonArray& polygonsC,
                       PolygonArray& polygonsD,
                       ArrayMgr* mgr) const;

protected:
    void classifyPolygons(hkcdPlanarGeometry& geometry,
                          NodeHandle node,
                          const PolygonArray& polygonsA,
                          PolygonArray& polygonsB,
                          PolygonArray& polygonsC,
                          PolygonArray& polygonsD,
                          ArrayMgr& mgr) const;

private:
    void* m_field00;
    void* m_field08;
    hkcdPlanarEntityDebugger* m_field10;
    void* m_field18;
    hkcdPlanarGeometryPlanesCollection* m_field20;
    NodeHandle m_nodeId;
};

void hkcdPlanarSolid::classifyPolygons(hkcdPlanarGeometry& polySoup,
                                    const PolygonArray& polygonsIn,
                                    PolygonArray& insidePieces,
                                    PolygonArray& boundaryPieces,
                                    PolygonArray& outsidePieces,
                                    ArrayMgr* arrayMgr) const
{
    if (!arrayMgr)
    {
        ArrayMgr localArrayMgr;
        classifyPolygons(polySoup, m_nodeId, polygonsIn, insidePieces, boundaryPieces, outsidePieces, localArrayMgr);
    }
    else
    {
        classifyPolygons(polySoup, m_nodeId, polygonsIn, insidePieces, boundaryPieces, outsidePieces, *arrayMgr);
    }
}
}   // namespace ns_hkcdPlanarSolid_classifyPolygons_hkcdPlanarCsgOperand

// @f4 0x141f04820  Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollectionmanager.inl:23
namespace ns_hkcdPlanarGeometryPrimitives_CollectionManager_getUnusedCollection_hkcdConvexCellsCollection {
namespace hkcdPlanarGeometryPrimitives
{
template <int NumBits>
class Collection : public hkReferencedObject
{
public:
    __forceinline Collection() {}
    virtual ~Collection();
    void clear();

private:
    hkArray<hkUint32, hkContainerHeapAllocator> m_storage;
    hkUint32 m_freeBlockMask;
    int m_numFreeBlocks[NumBits - 2];
    hkUint32 m_freeBlocks[NumBits - 2][32];
};

template <class CollectionType>
class CollectionManager : public hkReferencedObject
{
public:
    void getUnusedCollection(hkRefPtr<CollectionType>& collectionOut);

private:
    int m_maxCollections;
    int m_currentCollection;
    hkArray<hkRefPtr<CollectionType>, hkContainerHeapAllocator> m_collections;
    CRITICAL_SECTION m_criticalSection;
};
}

class hkcdConvexCellsCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    __forceinline hkcdConvexCellsCollection()
    {
        clear();
    }
    virtual ~hkcdConvexCellsCollection();
};

static_assert(sizeof(hkcdConvexCellsCollection) == 0xd90, "Convex cells collection size");

// src: shared symbol map
namespace hkcdPlanarGeometryPrimitives
{
template <>
void CollectionManager<hkcdConvexCellsCollection>::getUnusedCollection(
    hkRefPtr<hkcdConvexCellsCollection>& collection)
{
    EnterCriticalSection(&m_criticalSection);

    hkLong index = m_currentCollection;
    if (static_cast<int>(index) >= 0) {
        const int numCollections = m_collections.getSize();
        int visited = 0;
        while (m_collections[static_cast<int>(index)]->getReferenceCount() > 1 && visited < numCollections) {
            const int next = static_cast<int>(index) + 1;
            ++visited;
            m_currentCollection = (next >= numCollections - 1) ? 0 : next;
            index = m_currentCollection;
        }
    }

    if (m_currentCollection < 0 || m_collections[m_currentCollection]->getReferenceCount() > 1) {
        if (m_collections.getSize() > m_maxCollections) {
            collection.setAndDontIncrementRefCount(new hkcdConvexCellsCollection);
            LeaveCriticalSection(&m_criticalSection);
            return;
        }

        m_collections.expandOne();
        m_currentCollection = m_collections.getSize() - 1;
        m_collections[m_currentCollection].setAndDontIncrementRefCount(new hkcdConvexCellsCollection);
    }

    collection = m_collections[m_currentCollection];
    LeaveCriticalSection(&m_criticalSection);
    collection->clear();
}
}
}   // namespace ns_hkcdPlanarGeometryPrimitives_CollectionManager_getUnusedCollection_hkcdConvexCellsCollection

// @f4 0x141f04f80  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.inl:362
namespace ns_hkcdPlanarSolid_ArrayMgr_reset {
template <typename T> class hkLocalArray : public hkArray<T> {
public:
    T* m_localMemory;
    int m_localCapacity;
    __forceinline hkLocalArray(int capacity) : m_localCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
template <class Storage> class hkBitFieldStorage {
public:
    Storage m_words;
    int m_numBits;
    __forceinline hkBitFieldStorage(int count) : m_words((count + 31) >> 5), m_numBits(count) {
        int words = (count + 31) >> 5;
        m_words.reserve(words);
        m_words.setSizeUnchecked(words);
        hkUint32* data = m_words.begin();
        for (int i = words - 1; i >= 0; --i) *data++ = 0;
    }
    ~hkBitFieldStorage();
    void set(int bit) { m_words.begin()[hkLong(bit) >> 5] |= 1u << (bit & 31); }
};
namespace hkcdPlanarGeometryPrimitives {
    template <int Bits> class Collection;
    template <> class Collection<28> : public hkReferencedObject {
    public:
        unsigned char m_collectionStorage[3456];
        void clear();
    };
}
class hkcdPlanarSolid {
public:
    struct ArraySlot { int m_next; hkUint32 m_state; };
    struct ArrayMgr : hkcdPlanarGeometryPrimitives::Collection<28> {
        hkArray<ArraySlot> m_arrays;
        int m_firstFree;
        void reset();
    };
};
// src: PC_PDB_2019 0x141f04f80
void hkcdPlanarSolid::ArrayMgr::reset() {
    clear();
    hkBitFieldStorage<hkLocalArray<hkUint32> > freeSlots(m_arrays.getSize());
    while (m_firstFree != -1) {
        freeSlots.set(m_firstFree);
        m_firstFree = m_arrays[m_firstFree].m_next;
    }
    m_arrays.clear();
}

}   // namespace ns_hkcdPlanarSolid_ArrayMgr_reset
