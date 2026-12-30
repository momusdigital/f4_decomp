// Functions of Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkcdPlanarEntityDebugger.h"
#include "types/hkcdPlanarEntity.h"

// @f4 0x141f2b390  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:21
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkcdPlanarSolid_ctor_int {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;





class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
};
// The base of planar geometry objects.  src: PC_PDB_2019 (class name)
class hkcdPlanarEntity : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkcdPlanarEntity(hkcdPlanarEntityDebugger* debugger) : m_debugger(debugger) {}
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;  // +10
};


// A solid stored as a tree of splitting planes.  src: PC_PDB_2019 (class name, field names and types of 0x141f2b5c0)
class hkcdPlanarSolid : public hkcdPlanarEntity {
public:
    struct NodeIdDiscriminant;
    typedef hkHandle<unsigned int, 0xFFFFFFFF, NodeIdDiscriminant> NodeId;
    // One node of the tree.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct Node {
        uint8_t pad00[0x18];
    };
    // The nodes of the tree.  src: PC_PDB_2019 (class name)
    class NodeStorage : public hkReferencedObject {
    public:
        HK_FORCE_INLINE NodeStorage() : m_firstFreeNodeId(-1) {}
        hkArray<Node, hkContainerHeapAllocator> m_storage;  // +10
        int m_firstFreeNodeId;                              // +20
    };

    // src: PC_PDB_2019 0x141f2b390
    hkcdPlanarSolid(const hkcdPlanarGeometryPlanesCollection* planesCollection, int initialNodeCapacity, hkcdPlanarEntityDebugger* debugger);

    hkRefPtr<NodeStorage> m_nodes;                                  // +18
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;    // +20
    NodeId m_rootNodeId;                                            // +28
};

// Makes an empty solid over the given planes, with an empty node tree.  src: PC_PDB_2019 0x141f2b390
hkcdPlanarSolid::hkcdPlanarSolid(const hkcdPlanarGeometryPlanesCollection* planesCollection, int initialNodeCapacity,
                                 hkcdPlanarEntityDebugger* debugger) :
    hkcdPlanarEntity(debugger), m_planes(planesCollection)
{
    m_rootNodeId.m_value = 0xFFFFFFFF;
    m_nodes.setAndDontIncrementRefCount(new NodeStorage());
}
}   // namespace ns_hkcdPlanarSolid_ctor_int
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141f2b5c0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:46
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkcdPlanarSolid_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;




// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }
    void clear() { m_size = 0; }
    // src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    HK_FORCE_INLINE ~hkArray() { releaseMemory(); }
    HK_FORCE_INLINE void releaseMemory()
    {
        this->clear();
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * (int)sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE void append(const T* a, int numElems) { this->_append(Allocator::get(), a, numElems); }
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), &this->m_data, sizeof(T));
        new (this->m_data + this->m_size) T(t);
        this->m_size++;
    }
    // Resizes the array: destroys the elements past n, default-constructs the new ones.  src: reasoned
    HK_FORCE_INLINE void setSize(int n)
    {
        if (this->getCapacity() < n) {
            int capacity = 2 * this->getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &this->m_data, n < capacity ? capacity : n, sizeof(T));
        }
        destruct(this->m_data + n, this->m_size - n);
        construct(this->m_data + this->m_size, n - this->m_size);
        this->m_size = n;
    }
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    static HK_FORCE_INLINE void construct(T* p, int n)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T();
    }
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
};
// The base of planar geometry objects.  src: PC_PDB_2019 (class name)
class hkcdPlanarEntity : public hkReferencedObject {
public:
    HK_FORCE_INLINE hkcdPlanarEntity(const hkcdPlanarEntity& other) :
        hkReferencedObject(other), m_debugger(other.m_debugger)
    {
    }
    hkRefPtr<hkcdPlanarEntityDebugger> m_debugger;  // +10
};


// A solid stored as a tree of splitting planes.  src: PC_PDB_2019 (class name, field names and types of 0x141f2b5c0)
class hkcdPlanarSolid : public hkcdPlanarEntity {
public:
    struct NodeIdDiscriminant;
    typedef hkHandle<unsigned int, 0xFFFFFFFF, NodeIdDiscriminant> NodeId;
    // One node of the tree.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct Node {
        uint8_t pad00[0x18];
    };
    // The nodes of the tree.  src: PC_PDB_2019 (class name)
    class NodeStorage : public hkReferencedObject {
    public:
        HK_FORCE_INLINE NodeStorage(const NodeStorage& other) : hkReferencedObject(other)
        {
            m_firstFreeNodeId = other.m_firstFreeNodeId;
            m_storage.append(other.m_storage.m_data, other.m_storage.getSize());
        }
        hkArray<Node, hkContainerHeapAllocator> m_storage;  // +10
        int m_firstFreeNodeId;                              // +20
    };

    // src: PC_PDB_2019 0x141f2b5c0
    hkcdPlanarSolid(const hkcdPlanarSolid& other);

    hkRefPtr<NodeStorage> m_nodes;                                  // +18
    hkRefPtr<const hkcdPlanarGeometryPlanesCollection> m_planes;    // +20
    NodeId m_rootNodeId;                                            // +28
};

// Copies the solid with its own copy of the node tree; the planes are shared.  src: PC_PDB_2019 0x141f2b5c0
hkcdPlanarSolid::hkcdPlanarSolid(const hkcdPlanarSolid& other) :
    hkcdPlanarEntity(other), m_planes(other.m_planes), m_rootNodeId(other.m_rootNodeId)
{
    m_nodes.setAndDontIncrementRefCount(new NodeStorage(*other.m_nodes));
}
}   // namespace ns_hkcdPlanarSolid_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141f2b770  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:63
namespace ns_hkcdPlanarSolid_dtor {
// src: PC_PDB_2019 0x141f2b770




class hkcdPlanarSolid : public hkReferencedObject {
public:
    virtual ~hkcdPlanarSolid();
    hkRefPtr<hkReferencedObject> m_unk10; // +0x10
    hkRefPtr<hkReferencedObject> m_unk18; // +0x18
    hkRefPtr<hkReferencedObject> m_unk20; // +0x20
};

hkcdPlanarSolid::~hkcdPlanarSolid() {
}
}   // namespace ns_hkcdPlanarSolid_dtor

// @f4 0x141f2e4a0  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:242
namespace ns_hkcdPlanarSolid_optimizeStorage {
// Havok: rebuilds the node storage of a planar solid without the free nodes and remaps every node id.

// src: Havok (class name)
struct hkResult {
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;  // src: Havok
};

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
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
    // src: PC_PDB_2019 0x1414d7200
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
    // src: PC_PDB_2019 0x1414d72a0
    static void _reduce(hkMemoryAllocator& alloc, void* array, int elementSize, char* inplaceMem, int requestedCapacity);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,         // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000   // src: Havok
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    ~hkArray() { _clearAndDeallocate(Allocator::get()); }

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T& operator[](int i) { return m_data[i]; }

    hkResult reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, newSize, int(sizeof(T)));
        }
        return hkResult(0);
    }

    void setSize(int n, const T& fill)
    {
        reserve(n);
        T* dst = m_data + m_size;
        const int numToAssign = n - m_size;
        for (int i = 0; i < numToAssign; ++i) {
            dst[i] = fill;
        }
        m_size = n;
    }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, int(sizeof(T)));
        }
        new (m_data + m_size) T(t);
        m_size++;
    }

    void optimizeCapacity(int numFreeElemsLeft)
    {
        const int totalSize = numFreeElemsLeft + m_size;
        if (totalSize < getCapacity()) {
            hkArrayUtil::_reduce(Allocator::get(), this, int(sizeof(T)), 0, totalSize);
        }
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


// src: Havok (class name)
class hkcdPlanarSolid {
public:
    // src: PC_PDB_2019 (class name)
    struct NodeIdDiscriminant;
    typedef hkHandle<uint32_t, 0xFFFFFFFF, NodeIdDiscriminant> NodeId;

    enum {
        NODE_TYPE_FREE = 0xF   // src: reasoned name
    };
    // src: Havok (class name)
    struct Node {
        NodeId m_parent;       // src: reasoned name
        NodeId m_left;         // src: Havok
        NodeId m_right;        // src: Havok
        uint32_t unk0C;
        uint32_t unk10;
        uint32_t unk14;
        uint32_t m_typeAndFlags;  // src: reasoned name
    };

    // src: Havok (class name)
    struct NodeStorage {
        // src: PC_PDB_2019 0x141f34750
        void swapStorage(hkArray<Node>& nodes);
        // src: PC_PDB_2019 0x141f33890
        void compact();

        virtual ~NodeStorage();

        uint64_t unk08;
        hkArray<Node> m_storage;  // src: reasoned name
        NodeId m_firstFree;       // src: reasoned name
    };

    void optimizeStorage();

    virtual ~hkcdPlanarSolid();

    uint64_t unk08;
    uint64_t unk10;
    NodeStorage* m_nodes;  // src: Havok
    uint64_t m_planes_m_pntr;
    NodeId m_rootNodeId;   // src: Havok
};

void hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_swap(hkArray<hkcdPlanarSolid::Node>* array, hkArray<hkcdPlanarSolid::Node>* other);

inline void hkcdPlanarSolid::NodeStorage::swapStorage(hkArray<Node>& nodes)
{
    hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_swap(&m_storage, &nodes);
    m_firstFree = NodeId::invalid();
}

inline void hkcdPlanarSolid::NodeStorage::compact()
{
    m_storage.optimizeCapacity(0);
    m_firstFree = NodeId::invalid();
}

// src: PC_PDB_2019 0x141f2e4a0
void hkcdPlanarSolid::optimizeStorage()
{
    const int numNodes = m_nodes->m_storage.getSize();
    hkArray<Node> newNodes;
    newNodes.reserve(numNodes);
    hkArray<NodeId> newFromOldId;
    newFromOldId.setSize(numNodes, NodeId::invalid());

    // Copy the allocated nodes and remember where each one went.
    for (int ni = 0, k = 0; ni < numNodes; ni++) {
        const Node& node = m_nodes->m_storage[ni];
        if (node.m_typeAndFlags != NODE_TYPE_FREE) {
            newNodes.pushBack(node);
            newFromOldId[ni] = NodeId(k++);
        }
    }

    // Remap the node links.
    for (int i = 0; i < newNodes.getSize(); i++) {
        Node& node = newNodes[i];
        if (node.m_left.isValid()) {
            node.m_left = newFromOldId[node.m_left.value()];
        }
        if (node.m_right.isValid()) {
            node.m_right = newFromOldId[node.m_right.value()];
        }
        if (node.m_parent.isValid()) {
            node.m_parent = newFromOldId[node.m_parent.value()];
        }
    }
    if (m_rootNodeId.isValid()) {
        m_rootNodeId = newFromOldId[m_rootNodeId.value()];
    }

    m_nodes->swapStorage(newNodes);
    m_nodes->compact();
}
}   // namespace ns_hkcdPlanarSolid_optimizeStorage

// @f4 0x141f2f200  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:1342
namespace ns_hkcdPlanarSolid_computeBoundary {
namespace hkcdPlanarGeometryPrimitives {
template <int BlockSize> class Collection : public hkReferencedObject {
public:
  hkArray<int> m_storage;
  unsigned m_primaryBitmap, m_secondaryBitmaps[26], m_freeBlocks[26][32];
  void clear();
};
}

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
class hkcdPlanarGeometry : public hkcdPlanarEntity {
public:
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
extern void hkArray_swap_uint(Polygons *, Polygons &);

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
protected:
  void classifyPolygons(hkcdPlanarGeometry &,NodeId,const Polygons &,Polygons &,Polygons &,Polygons &,ArrayMgr &) const;
public:
  void computeBoundary(hkcdConvexCellsTree3D *,hkcdPlanarGeometry &,hkcdPlanarEntityDebugger *);
};
// src: PC_PDB_2019 0x141f2f200
void hkcdPlanarSolid::computeBoundary(hkcdConvexCellsTree3D *cellGraph,hkcdPlanarGeometry &boundaryGeomOut,hkcdPlanarEntityDebugger *debugger) {
    boundaryGeomOut.setPlanesCollection(m_planes,0);
    if (cellGraph->m_buildCellConnectivity) {
        hkArray<CellId> solidCellIds;
        cellGraph->collectSolidCells(solidCellIds);
        Polygons boundaryPolygonsIds;
        cellGraph->extractBoundaryPolygonsFromCellIds(solidCellIds,boundaryGeomOut,boundaryPolygonsIds);
    } else {
        hkArray<CellId> solidCellIds;
        cellGraph->collectSolidCells(solidCellIds);
        Polygons cellPolys;
        cellGraph->getUniquePolygonIdsFromCellIds(solidCellIds,cellPolys);
        {
            Polygons insidePolys,boundaryPolys,outsidePolys,geomOutPolys;
            boundaryGeomOut.appendGeometryPolygons(*cellGraph->m_mesh,cellPolys,false,geomOutPolys,0);
            {
                ArrayMgr mgr;
                mgr.clear();
                classifyPolygons(boundaryGeomOut,m_rootNodeId,geomOutPolys,insidePolys,boundaryPolys,outsidePolys,mgr);
            }
            hkArray_swap_uint(&cellPolys,boundaryPolys);
        }
        hkAlgorithm::quickSort(cellPolys.begin(),cellPolys.getSize());
        boundaryGeomOut.keepPolygons(cellPolys);
    }
}
}   // namespace ns_hkcdPlanarSolid_computeBoundary

// @f4 0x141f2f700  Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid.cpp:1458
namespace ns_hkcdPlanarSolid_dbgPrint {
// Havok planar solid: prints every node of the BSP tree to the report stream.

typedef unsigned int hkUint32;

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;


// src: Havok (class name)










// src: Havok (namespace name)
namespace hkcdPlanarGeometryPrimitives {
    // src: Havok
    enum {
        FLIPPED_PLANE_FLAG = 1 << 28,   // src: reasoned name
        NUM_BOUNDING_PLANES = 6,        // src: reasoned name
        INVALID_PLANE_ID = 0x0FFFFFFF   // src: reasoned name
    };

    struct PlaneIdDiscriminant;
    typedef hkHandle<hkUint32, INVALID_PLANE_ID, PlaneIdDiscriminant> PlaneId;
}

extern const char str_Node_d_Parent_d_Left_d_Right_d_PlaneId_d[];  // node print format

// src: PC_PDB_2019 (class name)
class hkcdPlanarEntityDebugger;
class hkcdPlanarSolid : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (class name)
    struct Node {
        hkUint32 m_parent;   // src: reasoned name
        hkUint32 m_left;     // src: reasoned name
        hkUint32 m_right;    // src: reasoned name
        hkUint32 unk0C;
        hkcdPlanarGeometryPrimitives::PlaneId m_planeId;  // src: reasoned name
        hkUint32 m_typeAndFlags;  // src: reasoned name
        hkUint32 m_data;          // src: reasoned name
    };

    // src: PC_PDB_2019 (class name)
    struct NodeStorage : public hkReferencedObject {
        hkArray<Node, hkContainerHeapAllocator> m_storage;  // src: reasoned name
    };

    void dbgPrint() const;

    hkcdPlanarEntityDebugger* m_planes;          // src: reasoned name
    NodeStorage* m_nodes;    // src: reasoned name
};

// src: PC_PDB_2019 0x141f2f700
void hkcdPlanarSolid::dbgPrint() const
{
    typedef hkcdPlanarGeometryPrimitives::PlaneId PlaneId;

    hkStringBuf strb;
    for (int k = 0; k < m_nodes->m_storage.getSize(); k++) {
        const Node& node = m_nodes->m_storage[k];
        const PlaneId& nodePlaneId = node.m_planeId;
        const int planeIdx = nodePlaneId.isValid()
            ? int((nodePlaneId.value() & ~hkUint32(hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG)) - hkcdPlanarGeometryPrimitives::NUM_BOUNDING_PLANES)
            : int(hkcdPlanarGeometryPrimitives::INVALID_PLANE_ID);
        const PlaneId printedId = nodePlaneId.isValid()
            ? PlaneId((nodePlaneId.value() & hkcdPlanarGeometryPrimitives::FLIPPED_PLANE_FLAG) | planeIdx)
            : PlaneId::invalid();
        strb.printf(str_Node_d_Parent_d_Left_d_Right_d_PlaneId_d, k, node.m_parent, node.m_left, node.m_right, printedId.value(), planeIdx, node.m_typeAndFlags, node.m_data);

        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << strb;
        hkError::messageReport(-1, reportBuf, "DataStructures\\Planar\\Solid\\hkcdPlanarSolid.cpp", 1472);
    }
}
}   // namespace ns_hkcdPlanarSolid_dbgPrint

// @f4 0x141f31780  Havok/common/base/container/array/hkArrayUtil.inl:33
namespace ns_hkArrayUtil_constructWithCopy_hkArray {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);

    template <class T>
    T* _bufAlloc(int& reqNumInOut) {
        int n = reqNumInOut * static_cast<int>(sizeof(T));
        void* p = bufAlloc(n);
        reqNumInOut = n / static_cast<int>(sizeof(T));
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};

    static hkMemoryAllocator& get();
};

// hkContainerHeapAllocator::s_alloc (RTTI: hkContainerHeapAllocator::Allocator).
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return hkContainerHeapAllocator_s_alloc; }

namespace hkcdPlanarGeometryPrimitives {
struct PlaneIdDiscriminant {};
} // namespace hkcdPlanarGeometryPrimitives


namespace hkTrait {
template <int V>
struct TraitBool {};
} // namespace hkTrait

template <class T, class Allocator>
class hkArray {
public:
    enum {
        DONT_DEALLOCATE_FLAG = 0x80000000,
    };

    hkArray(const hkArray& a) : m_data(nullptr), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {
        int capacity = a.m_size;
        const int n = capacity;
        T* p = n ? Allocator::get()._bufAlloc<T>(capacity) : nullptr;
        m_data = p;
        m_size = n;
        m_capacityAndFlags = capacity ? capacity : DONT_DEALLOCATE_FLAG;
        copy(p, a.m_data, n);
    }

    static void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkArrayUtil {
public:
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TraitBool<0>);
};

typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
typedef hkArray<PlaneId, hkContainerHeapAllocator> PlaneIdArray;

// src: PC_PDB_2019 0x141f31780
template <>
void hkArrayUtil::constructWithCopy<PlaneIdArray>(PlaneIdArray* t, int n, const PlaneIdArray& tcopy,
                                                  hkTrait::TraitBool<0>) {
    for (int i = 0; i < n; ++i) {
        new (t + i) PlaneIdArray(tcopy);
    }
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkArray
