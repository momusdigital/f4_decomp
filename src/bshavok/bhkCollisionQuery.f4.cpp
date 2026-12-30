// Functions of bshavok/bhkCollisionQuery in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "havok_base.h"
#include "types/hkRefCountedProperties.h"
#include "types/hknpClosestPointsQuery.h"
#include "types/hknpRayCastQuery.h"
#include "types/hknpShapeCastQuery.h"

// @f4 0x141dbf230  bshavok/bhkCollisionQuery.cpp:143
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkCollisionQueryRequest_InitializeCommand_hknpClosestPointsQuery {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;

template <typename T>
class hkLocalArray : public hkArray<T>
{
};

template <typename T>
struct hkRelArray
{
    hkUint16 m_size;     // 0x0
    hkUint16 m_offset;   // 0x2, from this field

    T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
};

// src: reasoned (hknp shape base layout from the stores below)
class hknpShape : public hkReferencedObject
{
public:
    hknpShape(float convexRadius)
    {
        m_convexRadius = convexRadius;
        m_properties = 0;
        m_numShapeKeyBits = 0;
        m_dispatchType = 1;
        m_userData = 0;
    }

    hkUint16 m_flags;              // 0x10
    hkUint8 m_numShapeKeyBits;     // 0x12
    hkUint8 m_dispatchType;        // 0x13
    float m_convexRadius;          // 0x14
    hkUint64 m_userData;           // 0x18
    hkRefCountedProperties* m_properties;            // 0x20
    hkUint64 m_reserved;           // 0x28
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(int numVertices, float convexRadius, int sizeOfBaseClass) : hknpShape(convexRadius)
    {
        m_vertices.m_offset = hkUint16(sizeOfBaseClass - 0x30);
        m_vertices.m_size = hkUint16(numVertices);
    }

    hkRelArray<hkVector4f> m_vertices;   // 0x30
    hkUint32 m_reserved34;               // 0x34
    hkUint64 m_reserved38;               // 0x38
};

class hknpSphereShape : public hknpConvexShape
{
public:
    __forceinline hknpSphereShape(const hkVector4f& center, float radius) : hknpConvexShape(4, radius, sizeof(hknpConvexShape))
    {
        m_flags = 0x111;
        hkVector4f* vertices = m_vertices.begin();
        vertices[0] = center;
        vertices[1] = center;
        vertices[2] = center;
        vertices[3] = center;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(0);
        vertices[2].setInt24W(0);
        vertices[3].setInt24W(0);
    }

    hkVector4f m_storage[4];   // 0x40
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    hknpConvexPolytopeShape(int numVertices, int numFaces, int numIndices, float convexRadius, int sizeOfBaseClass)
        : hknpConvexShape(numVertices, convexRadius, sizeOfBaseClass)
    {
        m_flags = 0x103;
        m_planes.m_size = hkUint16(numFaces + 2);
        m_planes.m_offset = 0xb0;
        m_faces.m_size = hkUint16(numFaces);
        m_faces.m_offset = 0x12c;
        m_indices.m_size = hkUint16(numIndices);
        m_indices.m_offset = 0x148;
    }

    static int __cdecl calcConvexPolytopeShapeSize(int numVertices, int numFaces, int numIndices, int sizeOfBaseClass);

    hkRelArray<hkVector4f> m_planes;   // 0x40
    hkRelArray<hkUint32> m_faces;      // 0x44
    hkRelArray<hkUint8> m_indices;     // 0x48
};

class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline hknpCapsuleShape(const hkVector4f& a, const hkVector4f& b, float radius)
        : hknpConvexPolytopeShape(8, 6, 0x18, radius, sizeof(hknpCapsuleShape))
    {
        init(a, b);
    }

protected:
    void init(const hkVector4f& a, const hkVector4f& b);

public:
    hkVector4f m_a;   // 0x50
    hkVector4f m_b;   // 0x60
};

struct hknpCollisionQuery
{
    hkUint8 m_header[12];     // 0x00
    hkUint32 m_filterData;    // 0x0c
    hkUint8 m_filter[16];     // 0x10
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;   // 0x20
    hkPadSpu<float> m_maxDistance;        // 0x28
    hkPadSpu<const hknpBody*> m_body;     // 0x30
};

class bhkCollisionQueryRequest
{
public:
    bool InitializeCommand(hknpClosestPointsQuery& arQuery, hkTransformf& arQueryShapeTransform,
                           hkLocalArray<const hknpShape*>& arLocalQueryObjectA) const;

    hkVector4f From;                     // 0x00
    hkVector4f To;                       // 0x10
    hkVector4f Vec;                      // 0x20
    unsigned __int64 CustomCollideLayers;   // 0x30
    hkRefPtr<const hknpShape> spShape;   // 0x38
    unsigned int uiFilter;               // 0x40
    unsigned int uiFlags;                // 0x44
    unsigned int uiResultIdx;            // 0x48
};

// src: PC_PDB_2019 0x141dbf230
bool bhkCollisionQueryRequest::InitializeCommand(hknpClosestPointsQuery& arQuery, hkTransformf& arQueryShapeTransform,
                                                 hkLocalArray<const hknpShape*>& arLocalQueryObjectA) const
{
    if ((uiFlags & 7) == 2)
    {
        arQuery.m_filterData = uiFilter;
        if (!((uiFlags >> 16) & 1))
        {
            arQuery.m_shape = spShape;
            arQueryShapeTransform.setTranslation(From);
            arQuery.m_maxDistance = To(0);
            hkQuaternionf rot;
            rot.m_vec = Vec;
            arQueryShapeTransform.getRotation().set(rot);
            return true;
        }

        if (To(3) <= 0.0f)
        {
            void* buffer = hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().temp(), sizeof(hknpSphereShape));
            const float radius = To(0);
            hknpShape* shape = new (buffer) hknpSphereShape(From, radius);
            shape->setMemorySizeAndFlags(0);
            arQuery.m_shape = shape;
        }
        else
        {
            int size = hknpConvexPolytopeShape::calcConvexPolytopeShapeSize(8, 6, 0x18, sizeof(hknpCapsuleShape));
            void* buffer = hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().temp(), size);
            const hkVector4f& capsuleEnd = To;
            const float radius = capsuleEnd(3);
            hknpShape* shape = new (buffer) hknpCapsuleShape(From, capsuleEnd, radius);
            shape->setMemorySizeAndFlags(0);
            arQuery.m_shape = shape;
        }
        arLocalQueryObjectA.pushBack(arQuery.m_shape);

        arQueryShapeTransform.setIdentity();
        arQuery.m_maxDistance = 0.0f;
        return true;
    }
    return false;
}
}   // namespace ns_bhkCollisionQueryRequest_InitializeCommand_hknpClosestPointsQuery
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141dc0910  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hknpClosestPointsQuery_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}


// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpClosestPointsQuery>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hknpClosestPointsQuery_dtor

// @f4 0x141dc09d0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hknpRayCastQuery_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}


// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpRayCastQuery>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hknpRayCastQuery_dtor

// @f4 0x141dc0a90  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hknpShapeCastQuery_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}


// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpShapeCastQuery>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hknpShapeCastQuery_dtor

// @f4 0x141dc0b50  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkRotationf_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}


// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkRotationf>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkRotationf_dtor

// @f4 0x141dc0c10  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkTransformf_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return allocator.blockAlloc(numBytes);
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}


// Havok's heap allocator for containers.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator ~hkArray frees through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;



// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

// Frees the stack block (and the heap block, if the array grew past it).  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkTransformf>::~hkLocalArray()
{
    if (m_localMemory == m_data) {
        m_size = 0;
    }
    hkDeallocateStackInline(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkTransformf_dtor

// @f4 0x141dc0fd0
namespace ns_hknpFixedClosestHitCollector_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141dc0fd0
// hknpFixedClosestHitCollector's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    hkMemoryAllocator& debug() { return *m_debug; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkContainerHeapAllocator
{
public:
    class Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& hkContainerHeapAllocator::get()
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T, typename Allocator>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct Element_20
{
    uint8_t unk00[0x60];
};



class __declspec(novtable) hknpFixedClosestHitCollector : public hkReferencedObject
{
public:
    virtual ~hknpFixedClosestHitCollector() {}

    void operator delete(void* p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpFixedClosestHitCollector));
    }

    void* hknpFixedClosestHitCollector_scalar_deleting_dtor(unsigned int auiFlags);

    uint8_t unk10[0x20 - 0x10];
    hkArray<Element_20, hkContainerHeapAllocator> m_array20;
    uint8_t unk30[0x40 - 0x30];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hknpFixedClosestHitCollector::hknpFixedClosestHitCollector_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hknpFixedClosestHitCollector::~hknpFixedClosestHitCollector();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hknpFixedClosestHitCollector_scalar_deleting_dtor
