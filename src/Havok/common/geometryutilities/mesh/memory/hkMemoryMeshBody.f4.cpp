// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "types/hkClass.h"
#include "havok_base.h"
#include "types/hkMeshShape.h"
#include "types/hkMeshVertexBuffer.h"

// @f4 0x141ac1c30  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.cpp:17
namespace ns_hkMemoryMeshBody_ctor_hkMeshSystem {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int) = 0;
    virtual void blockFree(void*, int) = 0;
    virtual void* bufAlloc(int&) = 0;
    virtual void bufFree(void*, int) = 0;
};
struct hkContainerHeapAllocator
{
    struct Allocator;
    static __forceinline hkMemoryAllocator& get(const void*);
};
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;
__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return *reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
}




namespace hkTrait
{
    template<bool Value> struct TraitBool {};
}

template<class T> struct hkIsPodType
{
    typedef hkTrait::TraitBool<false> type;
};
template<> struct hkIsPodType<short>
{
    typedef hkTrait::TraitBool<true> type;
};
template<> struct hkIsPodType<hkMatrix4f>
{
    typedef hkTrait::TraitBool<true> type;
};


class __declspec(novtable) hkBaseObject
{
public:
    __forceinline virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__();
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    __forceinline virtual ~hkReferencedObject() {}
    virtual const hkClass* getClassType() const;
protected:
    virtual void deleteThisReferencedObject() const;
public:
    union
    {
        mutable long m_memSizeAndRefCount;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };

    static void removeReferences(const hkReferencedObject* const*, int, int);
    __forceinline hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    __forceinline void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                unsigned int updated = (previous & 0xffff0000u) | ((previous + 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
        }
    }

    __forceinline void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            unsigned int updated;
            for (;;)
            {
                unsigned int previous = static_cast<unsigned int>(m_memSizeAndRefCount);
                updated = (previous & 0xffff0000u) | ((previous - 1) & 0xffffu);
                if (_InterlockedCompareExchange(&m_memSizeAndRefCount, updated, previous) == static_cast<long>(previous))
                    break;
            }
            if ((updated & 0xffffu) == 0)
                deleteThisReferencedObject();
        }
    }

};






extern unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void* blockAlloc(int);
    virtual void blockFree(void*, int);
    __forceinline void* fastBlockAlloc(int size)
    {
        char* memory = static_cast<char*>(m_cur);
        char* next = memory + size;
        if (size <= m_slabSize && next <= m_end)
        {
            m_cur = next;
            return memory;
        }
        return allocateFromNewSlab(size);
    }
    __forceinline void fastBlockFree(void* memory, int size)
    {
        int alignedSize = (size + 15) & ~15;
        if (size <= m_slabSize && static_cast<char*>(memory) + alignedSize == m_cur && m_firstNonLifoEnd != memory)
            m_cur = memory;
        else
            slowBlockFree(memory, alignedSize);
    }
    virtual void* bufAlloc(int&);
    virtual void bufFree(void*, int);
protected:
    void* allocateFromNewSlab(int);
    void slowBlockFree(void*, int);
public:
    class Implementation;
    Implementation* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};
static_assert(sizeof(hkLifoAllocator) == 80, "stack allocator size");
class hkMemoryRouter
{
public:
    hkLifoAllocator m_stack;
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
    hkMemoryAllocator* m_debug;
    hkMemoryAllocator* m_solver;
    void* m_userData;
    unsigned int m_refObjLocalStore;
    static __forceinline hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
    __forceinline hkMemoryAllocator& heap() { return *m_heap; }
    static void easyFree(hkMemoryAllocator&, void*);
};
static_assert(sizeof(hkMemoryRouter) == 128, "memory router size");



template<class T> __forceinline void hkDeallocateStack(T* memory, int count)
{
    int bytes = (count * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().m_stack;
    stack.fastBlockFree(memory, bytes);
}

template<class T> class hkLocalArray : public hkArray<T>
{
public:
    T* m_localMemory;
    int m_initialCapacity;
    __forceinline hkLocalArray(int capacity)
    {
        m_initialCapacity = capacity;
        if (capacity != 0)
        {
            hkLifoAllocator& stack = hkMemoryRouter::getInstance().m_stack;
            this->m_data = static_cast<T*>(stack.fastBlockAlloc(
                (capacity * static_cast<int>(sizeof(T)) + 127) & ~127));
        }
        else
            this->m_data = 0;
        this->m_capacityAndFlags = capacity | 0x80000000;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
};
static_assert(sizeof(hkLocalArray<void*>) == 32, "local array size");

class hkMeshBoneIndexMapping;
struct hkIndexedTransformSetCinfo
{
    const hkMatrix4f* m_inverseMatrices;
    const hkMatrix4f* m_matrices;
    const short* m_matricesOrder;
    const hkStringPtr* m_matricesNames;
    int m_numMatrices;
    hkBool m_allTransformsAreAffine;
    const hkMeshBoneIndexMapping* m_indexMappings;
    int m_numIndexMappings;
};
class hkIndexedTransformSet : public hkReferencedObject
{
public:
    hkArray<hkMatrix4f> m_matrices;
    hkArray<hkMatrix4f> m_inverseMatrices;
    hkArray<short> m_matricesOrder;
    hkArray<hkStringPtr> m_matricesNames;
    hkArray<hkMeshBoneIndexMapping> m_indexMappings;
    hkBool m_allMatricesAreAffine;
    hkIndexedTransformSet(const hkIndexedTransformSetCinfo&);
    virtual ~hkIndexedTransformSet();
    static __forceinline void* operator new(size_t size)
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(size));
    }
};
static_assert(sizeof(hkIndexedTransformSet) == 104, "transform set size");
class __declspec(novtable) hkMeshBody : public hkReferencedObject
{
public:
    virtual ~hkMeshBody();
};
class hkMeshSystem : public hkReferencedObject {};
class __declspec(novtable) hkMeshVertexBuffer : public hkReferencedObject
{
public:
    virtual hkMeshVertexBuffer* clone() = 0;
};
class hkMeshMaterial;
struct hkMeshSection
{
    enum PrimitiveType { PRIMITIVE_TYPE_UNKNOWN };
    enum MeshSectionIndexType { INDEX_TYPE_NONE };
    hkEnum<PrimitiveType, unsigned char> m_primitiveType;
    int m_numPrimitives;
    int m_numIndices;
    int m_vertexStartIndex;
    int m_transformIndex;
    hkEnum<MeshSectionIndexType, unsigned char> m_indexType;
    const void* m_indices;
    hkMeshVertexBuffer* m_vertexBuffer;
    hkMeshMaterial* m_material;
    hkMeshBoneIndexMapping* m_boneMatrixMap;
    int m_sectionIndex;
};
static_assert(sizeof(hkMeshSection) == 64, "section size");
class __declspec(novtable) hkMeshShape : public hkReferencedObject
{
public:
    enum AccessFlags { ACCESS_INDICES = 1, ACCESS_VERTEX_BUFFER = 2 };
    virtual int getNumSections() const = 0;
    virtual void lockSection(int, unsigned char, hkMeshSection&) const = 0;
    virtual void unlockSection(const hkMeshSection&) const = 0;
};
struct hkVertexFormat
{
    enum ComponentType { TYPE_NONE };
    enum ComponentUsage { USAGE_NONE };
    struct Element
    {
        hkEnum<ComponentType, unsigned char> m_dataType;
        unsigned char m_numValues;
        hkEnum<ComponentUsage, unsigned char> m_usage;
        unsigned char m_subUsage;
        unsigned char m_flags;
        unsigned char m_pad[3];
    };
    Element m_elements[32];
    int m_numElements;
    hkVertexFormat();
};
static_assert(sizeof(hkVertexFormat) == 260, "vertex format size");
class hkMemoryMeshBody : public hkMeshBody
{
public:
    hkMatrix4f m_transform;
    hkRefPtr<hkIndexedTransformSet> m_transformSet;
    hkRefPtr<const hkMeshShape> m_shape;
    hkArray<hkMeshVertexBuffer*> m_vertexBuffers;
    hkStringPtr m_name;
    hkMemoryMeshBody(hkMeshSystem* meshSystem, const hkMeshShape* shape,
        const hkMatrix4f& transform, hkIndexedTransformSetCinfo* transformSet);
    virtual ~hkMemoryMeshBody();
};
static_assert(sizeof(hkMemoryMeshBody) == 128, "mesh body size");

// src: PC_PDB_2019 0x141ac1c30
hkMemoryMeshBody::hkMemoryMeshBody(hkMeshSystem* meshSystem, const hkMeshShape* shape,
    const hkMatrix4f& transform, hkIndexedTransformSetCinfo* transformSet)
{
    m_name = "";
    if (transformSet)
    {
        m_transformSet = new hkIndexedTransformSet(*transformSet);
        m_transformSet->removeReference();
    }
    if (shape)
    {
        const int numSections = shape->getNumSections();
        hkLocalArray<hkMeshVertexBuffer*> buffers(numSections);
        hkLocalArray<hkMeshVertexBuffer*> uniqueBuffers(numSections);
        hkLocalArray<hkMeshVertexBuffer*> dynamicBuffers(numSections);
        for (int index = 0; index < numSections; ++index)
        {
            hkMeshSection section;
            shape->lockSection(index, hkMeshShape::ACCESS_VERTEX_BUFFER, section);
            section.m_vertexBuffer->addReference();
            buffers.pushBack(section.m_vertexBuffer);
            shape->unlockSection(section);
        }
        for (int index = 0; index < numSections; ++index)
        {
            hkMeshVertexBuffer* buffer = buffers[index];
            if (uniqueBuffers.indexOf(buffer) < 0)
                uniqueBuffers.pushBack(buffer);
        }
        const int numUniqueBuffers = uniqueBuffers.getSize();
        dynamicBuffers.setSize(numUniqueBuffers);
        hkVertexFormat dstFormat;
        for (int index = 0; index < numUniqueBuffers; ++index)
            dynamicBuffers[index] = uniqueBuffers[index]->clone();
        m_vertexBuffers.setSize(numSections);
        for (int index = 0; index < numSections; ++index)
        {
            hkMeshVertexBuffer* buffer = dynamicBuffers[uniqueBuffers.indexOf(buffers[index])];
            buffer->addReference();
            m_vertexBuffers[index] = buffer;
        }
        hkReferencedObject::removeReferences(reinterpret_cast<const hkReferencedObject* const*>(buffers.begin()), buffers.getSize(), sizeof(hkMeshVertexBuffer*));
        hkReferencedObject::removeReferences(reinterpret_cast<const hkReferencedObject* const*>(dynamicBuffers.begin()), dynamicBuffers.getSize(), sizeof(hkMeshVertexBuffer*));
    }
    m_transform = transform;
    m_shape = shape;
}
}   // namespace ns_hkMemoryMeshBody_ctor_hkMeshSystem

// @f4 0x141ac2450  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.cpp:98
namespace ns_hkMemoryMeshBody_dtor {
// src: PC_PDB_2019 0x141ac2450

extern "C" void* hkContainerHeapAllocator_s_alloc[];


class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void destroy() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;

    void removeReference() const {
        if (m_referenceCount != 0) {
            long* p = (long*)&m_memSizeAndFlags;
            long cur, next;
            do {
                cur = *p;
                next = (cur & ~0xffffL) | ((cur - 1) & 0xffffL);
            } while (_InterlockedCompareExchange(p, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                ((hkReferencedObject*)this)->destroy();
            }
        }
    }
};




template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

class hkMemoryMeshBody : public hkReferencedObject {
public:
    unsigned long long m_fields[8];
    hkRefPtr<hkMeshShape> m_shape;
    hkRefPtr<hkMeshShape> m_transformSet;
    hkArray<hkMeshShape*> m_materials;
    hkStringPtr m_name;

    virtual ~hkMemoryMeshBody();
};

hkMemoryMeshBody::~hkMemoryMeshBody() {
    for (int i = 0; i < m_materials.m_size; ++i) {
        m_materials.m_data[i]->removeReference();
    }
}
}   // namespace ns_hkMemoryMeshBody_dtor

// @f4 0x141ac25c0  Havok/common/geometryutilities/mesh/memory/hkMemoryMeshBody.cpp:94
// src: PC_PDB_2019 0x141ac25c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkMeshBody
{
public:
    virtual ~hkMeshBody();

    uint8_t pad08[0x8];
};


class hkMemoryMeshBody : public hkMeshBody
{
public:
    hkMemoryMeshBody(hkFinishLoadedObjectFlag);

    uint8_t m_transform[0x40];   // 10 hkMatrix4f
    uint8_t m_transformSet[0x8];   // 50 hkRefPtr<hkIndexedTransformSet>
    uint8_t m_shape[0x8];   // 58 hkRefPtr<hkMeshShape const >
    uint8_t m_vertexBuffers[0x10];   // 60 hkArray<hkMeshVertexBuffer *,hkContainerHeapAllocator>
    hkStringPtr m_name;   // 70
};

hkMemoryMeshBody::hkMemoryMeshBody(hkFinishLoadedObjectFlag flag)
    : m_name(flag)
{
}

// @f4 0x141ac2770  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkMeshVertexBuffer_ctor {
// Havok array with an initial buffer taken from the thread's stack allocator: construction takes room for
// the requested capacity from the stack allocator (none for a capacity of zero).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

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


// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        void* oldCur = m_cur;
        void* nextCur = static_cast<char*>(oldCur) + numBytes;
        if (numBytes <= m_slabSize && nextCur <= m_end)
        {
            m_cur = nextCur;
            return oldCur;
        }
        return allocateFromNewSlab(numBytes);
    }

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Takes room for n elements from the thread's stack allocator.
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(stack.fastBlockAlloc((sizeof(T) * n + 127) & ~127));
}

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
}


template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};


// src: PC_PDB_2019 0x141ac2770
template <>
hkLocalArray<hkMeshVertexBuffer*>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    m_data = capacity ? hkAllocateStack<hkMeshVertexBuffer*>(capacity) : 0;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
    m_localMemory = m_data;
}
}   // namespace ns_hkLocalArray_hkMeshVertexBuffer_ctor

// @f4 0x141ac28f0  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkMeshVertexBuffer_dtor {
// Havok array with an initial buffer taken from the thread's stack allocator: on destruction the local
// buffer goes back to the stack allocator, then the heap buffer (if the array grew) is freed.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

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

// Last-in first-out allocator for short-lived per-thread buffers.
class hkLifoAllocator
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

    void* vtable;
    void* m_jobQueue;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);
};

// The thread-local memory router index.
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;
};

// Returns a buffer of n elements to the thread's stack allocator.
template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (sizeof(T) * n + 127) & ~127);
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

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    ~hkLocalArray();

    T* m_localMemory;
    int m_initialCapacity;
};

class hkMeshVertexBuffer;

// src: PC_PDB_2019 0x141ac28f0
template <>
hkLocalArray<hkMeshVertexBuffer*>::~hkLocalArray()
{
    if (m_localMemory == m_data)
        m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_hkMeshVertexBuffer_dtor
