// Functions of Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <new>
#include "havok_base.h"

// @f4 0x141f22770  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.cpp:20
namespace ns_hkcdPlanarGeometryPlanesCollection_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;


struct hkMemoryRouter {
    char pad[0x58];
    hkMemoryAllocator* m_heap;
};

class hkCriticalSection {
public:
    char pad[0x28];
    hkCriticalSection(int spinCount = 0);
    static void* operator new(size_t nbytes) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        return router->m_heap->blockAlloc(static_cast<int>(nbytes));
    }
};


struct hkArrayBaseStub {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkArrayBaseStub() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    __m128 m_offsetAndScale;
    hkArrayBaseStub m_planes;
    void* m_cache;
    hkCriticalSection* m_criticalAccess;

    hkcdPlanarGeometryPlanesCollection();
protected:
    void createBoundaryPlanes();
};

// src: PC_PDB_2019 0x141f22770
hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection()
    : m_cache(0)
{
    m_criticalAccess = new hkCriticalSection(0);
    m_offsetAndScale = _mm_setzero_ps();
    createBoundaryPlanes();
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_ctor

// @f4 0x141f22800  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.cpp:34
namespace ns_hkcdPlanarGeometryPlanesCollection_ctor_hkAabb {
class hkCriticalSection {
public:
    CRITICAL_SECTION m_section;
    hkCriticalSection(int spinCount);
    static void* operator new(hk_size_t size) { return hkMemoryRouter::getInstance().heap().blockAlloc(int(size)); }
    static void operator delete(void* p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkCriticalSection)); }
};
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    hkVector4f m_offsetAndScale;
    hkArray<hkcdPlanarGeometryPrimitives::Plane> m_planes;
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;
    hkCriticalSection* m_criticalAccess;
    hkcdPlanarGeometryPlanesCollection(const hkAabb& origMaxAabb, int initialPlaneCapacity);
    virtual ~hkcdPlanarGeometryPlanesCollection();
    protected: void createBoundaryPlanes();
};
// src: PC_PDB_2019 0x141f22800
hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection(const hkAabb& origMaxAabb, int initialPlaneCapacity)
    : m_cache(0), m_criticalAccess(new hkCriticalSection(0)) {
    hkVector4f minimum, maximum, extent;
    minimum.setSub(origMaxAabb.m_min, hkVector4f::getConstant<HK_QUADREAL_1>());
    maximum.setAdd(origMaxAabb.m_max, hkVector4f::getConstant<HK_QUADREAL_1>());
    extent.setSub(maximum, minimum);
    hkSimdFloat32 extentMax = extent.horizontalMax<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    int roundedExtent;
    extentMax.storeSaturateInt32(&roundedExtent);
    int value = hkMath::max2(1, roundedExtent + 1);
    int exponent = hkMath::countLeadingZeros(hkUint32(value)) - 9;
    hkSimdFloat32 scale; scale.setFromInt32(1 << exponent);
    m_offsetAndScale = minimum;
    m_offsetAndScale.setW(scale);
    if (initialPlaneCapacity) m_planes.reserve(initialPlaneCapacity + 6);
    createBoundaryPlanes();
}

}   // namespace ns_hkcdPlanarGeometryPlanesCollection_ctor_hkAabb

// @f4 0x141f229d0  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.cpp:71
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkcdPlanarGeometryPlanesCollection_ctor_2 {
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

// A lock.  src: modding community (Buffout 4 PDB)
class hkCriticalSection {
public:
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    // src: PC_PDB_2019 (bound name)
    hkCriticalSection(int spinCount);
    uint8_t pad00[0x28];
};
// Plane types of the planar geometry code.  src: PC_PDB_2019 (class name)
struct hkcdPlanarGeometryPrimitives {
    // One plane in integer coordinates.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct Plane {
        uint8_t pad00[0x30];
    };
};


// The planes shared by planar geometry objects.  src: PC_PDB_2019 (class name, field names and types of 0x141f229d0)
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    // src: PC_PDB_2019 0x141f229d0
    hkcdPlanarGeometryPlanesCollection(const hkcdPlanarGeometryPlanesCollection& other);

    hkVector4f m_offsetAndScale;                                                     // +10
    hkArray<hkcdPlanarGeometryPrimitives::Plane, hkContainerHeapAllocator> m_planes;  // +20
    hkcdPlanarGeometryPredicates::OrientationCacheBase<12>* m_cache;                 // +30
    hkCriticalSection* m_criticalAccess;                                             // +38
};

// src: PC_PDB_2019 0x141f229d0
hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection(const hkcdPlanarGeometryPlanesCollection& other) :
    hkReferencedObject(other), m_offsetAndScale(other.m_offsetAndScale), m_cache(0)
{
    m_criticalAccess = new hkCriticalSection(0);
    m_planes.append(other.m_planes.m_data, other.m_planes.getSize());
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_ctor_2
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141f22a80  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.cpp:83
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdPlanarGeometryPlanesCollection_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f22a80
// src: Havok 2014.1 SDK Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.h:20-165 (class layout),
// Primitives/hkcdPlanarGeometryPrimitives.inl:207-250 (Plane::computeApproxEquation, HK_FORCE_INLINE; from the shared prelude).
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkCriticalSection
{
public:
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    hkCriticalSection(int spinCount);
    char m_section[40];
};

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;
    hkcdPlanarGeometryPlanesCollection(hkFinishLoadedObjectFlag flag);
    virtual ~hkcdPlanarGeometryPlanesCollection();

    hkVector4f m_offsetAndScale;
    hkArray<Plane,hkContainerHeapAllocator> m_planes;
    void* m_cache;
    hkCriticalSection* m_criticalAccess;
};

hkcdPlanarGeometryPlanesCollection::hkcdPlanarGeometryPlanesCollection(hkFinishLoadedObjectFlag flag)
:   hkReferencedObject(flag)
,   m_planes(flag)
{
    m_cache = 0;
    m_criticalAccess = 0;
    if (flag.m_finishing)
    {
        m_criticalAccess = new hkCriticalSection(0);
        for (int i = m_planes.getSize() - 1; i >= 0; i--)
        {
            m_planes[i].computeApproxEquation();
        }
    }
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_ctor_hkFinishLoadedObjectFlag
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f22f10  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.cpp:100
namespace ns_hkcdPlanarGeometryPlanesCollection_dtor {
// Provenance-backed name from the 2019-10-20 PC development build symbols.
// src: PC_PDB_2019 0x141f22f10

extern "C" {
    __declspec(dllimport) void DeleteCriticalSection(void* criticalSection);
    __declspec(dllimport) void* TlsGetValue(unsigned long index);
    extern unsigned long hkMemoryRouter_s_memoryRouter;
}

// The thread memory allocator reached through the game's TLS slot.
struct ThreadAllocatorVtable {
    void* unused[2];
    void (*deallocate)(void* allocator, void* block, unsigned int bytes);
};
struct ThreadAllocator {
    ThreadAllocatorVtable* vtable;
};
struct ThreadMemory {
    unsigned char reserved[0x58];
    ThreadAllocator* allocator;
};

// Free a block through the thread's allocator.
static inline void hkThreadFree(void* block, unsigned int bytes)
{
    ThreadMemory* memory = (ThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadAllocator* allocator = memory->allocator;
    allocator->vtable->deallocate(allocator, block, bytes);
}

struct HeapAllocatorVtable {
    void* unused[4];
    void (*deallocateBlock)(void* allocator, void* block, unsigned int bytes);
};
struct HeapAllocator {
    HeapAllocatorVtable* vtable;
};
extern "C" HeapAllocator hkContainerHeapAllocator_s_alloc;

// Havok's array: data pointer, element count, allocated capacity.
template <class T, unsigned int BytesPerItem>
struct hkArray {
    T* data;
    unsigned int count;
    unsigned int capacity;

    ~hkArray()
    {
        unsigned int cap = capacity;
        count = 0;
        if ((int)cap >= 0) {
            hkContainerHeapAllocator_s_alloc.vtable->deallocateBlock(&hkContainerHeapAllocator_s_alloc, data,
                                                   (cap & 0x3fffffffu) * BytesPerItem);
        }
        data = 0;
        capacity = 0x80000000u;
    }
};

struct Plane {
    unsigned char reserved[64];
};

struct OrientationCache {
    hkArray<unsigned char, 16> entries;
    unsigned char reserved[32];
};




class hkCriticalSection;
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject {
public:
    virtual ~hkcdPlanarGeometryPlanesCollection();

    hkVector4f offsetAndScale;
    hkArray<Plane, 64> planes;
    OrientationCache* cache;
    hkCriticalSection* criticalAccess;
};

// src: PC_PDB_2019 0x141f22f10
hkcdPlanarGeometryPlanesCollection::~hkcdPlanarGeometryPlanesCollection()
{
    void* section = criticalAccess;
    if (section) {
        DeleteCriticalSection(section);
        hkThreadFree(section, 0x28);
    }

    OrientationCache* orientationCache = cache;
    if (orientationCache) {
        orientationCache->~OrientationCache();
        hkThreadFree(orientationCache, 0x30);
        cache = 0;
    }
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_dtor

// @f4 0x141f248e0  Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection.cpp:110
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: PC_PDB_2019 0x141f248e0
// src: Havok 2014.1 SDK (hk2014_1_0_r1), Source/Geometry/Collide/DataStructures/Planar/Memory/hkcdPlanarGeometryPlanesCollection.h
// (class declaration; the SDK ships no body for createBoundaryPlanes). The body is the six world boundary planes, each set
// through Plane::setExactEquation (Primitives/hkcdPlanarGeometryPrimitives.inl, in the shared hkPlanarPrelude.h).
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    typedef hkcdPlanarGeometryPrimitives::Plane Plane;

    enum Bounds
    {
        BOUND_POS_X = 0,
        BOUND_NEG_X = 1,
        BOUND_POS_Y = 2,
        BOUND_NEG_Y = 3,
        BOUND_POS_Z = 4,
        BOUND_NEG_Z = 5,
        NUM_BOUNDS = 6,
    };

    virtual ~hkcdPlanarGeometryPlanesCollection();

protected:
    void createBoundaryPlanes();

protected:
    hkVector4f m_offsetAndScale;
    hkArray<Plane> m_planes;
    void* m_cache;
    hkCriticalSection* m_criticalAccess;
};

void hkcdPlanarGeometryPlanesCollection::createBoundaryPlanes()
{
    const int iMax = (1 << 23) - 1;
    hkInt64Vector4 iNrm;
    hkSimdInt<128> iOffset;

    m_planes.setSize(NUM_BOUNDS);

    iNrm.set(1, 0, 0, 0);   iOffset.setFromInt32(-iMax);  m_planes[BOUND_POS_X].setExactEquation(iNrm, iOffset, true);
    iNrm.set(-1, 0, 0, 0);  iOffset.setFromInt32(0);      m_planes[BOUND_NEG_X].setExactEquation(iNrm, iOffset, true);
    iNrm.set(0, 1, 0, 0);   iOffset.setFromInt32(-iMax);  m_planes[BOUND_POS_Y].setExactEquation(iNrm, iOffset, true);
    iNrm.set(0, -1, 0, 0);  iOffset.setFromInt32(0);      m_planes[BOUND_NEG_Y].setExactEquation(iNrm, iOffset, true);
    iNrm.set(0, 0, 1, 0);   iOffset.setFromInt32(-iMax);  m_planes[BOUND_POS_Z].setExactEquation(iNrm, iOffset, true);
    iNrm.set(0, 0, -1, 0);  iOffset.setFromInt32(0);      m_planes[BOUND_NEG_Z].setExactEquation(iNrm, iOffset, true);
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
