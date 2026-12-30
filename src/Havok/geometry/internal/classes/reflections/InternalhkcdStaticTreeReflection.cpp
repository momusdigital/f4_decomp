// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include "shared/ValueBuffer.h"
#include <stdint.h>

// @f4 0x141a5f780  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:77
void finishLoadedObjecthkcdStaticTreeDefaultTreeStorage32()
{
}

// @f4 0x141a5f790  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:83
namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage32 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f790)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage32

// @f4 0x141a5f800  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:127
class FinishLoadedStub {
public:
    virtual void finishLoadedObjecthkcdStaticTreeDefaultTreeStorage4();
};

// src: PC_PDB_2019 0x141a5f800
void FinishLoadedStub::finishLoadedObjecthkcdStaticTreeDefaultTreeStorage4() {}

// @f4 0x141a5f810  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:133
namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage4 {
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
void cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage4(ValueBuffer* p)
{
    int32_t count = p->count;
    p->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(p->data, bytes);
    }
    p->data = 0;
    p->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage4

// @f4 0x141a5f880  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:177
// A minimal virtual dispatch stub: the virtual table entry needs no work, so the
// function body is empty and exists only to satisfy the vtable slot.
class hkBaseObject {
public:
    virtual void finishLoadedObjecthkcdStaticTreeDefaultTreeStorage5();
};

// src: PC_PDB_2019 0x141a5f880
void hkBaseObject::finishLoadedObjecthkcdStaticTreeDefaultTreeStorage5() {}

// @f4 0x141a5f890  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:183
namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage5 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage5(Buffer* p)
{
    int32_t count = p->count;
    p->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(p->data, bytes);
    }
    p->data = 0;
    p->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage5

// @f4 0x141a5f900  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:227
void finishLoadedObjecthkcdStaticTreeDefaultTreeStorage6()
{
}

// @f4 0x141a5f910  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:233
namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage6 {
// Havok's memory allocator interface.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// A six-byte element (three 16-bit values); its real type is not known yet.
struct Element6 {
    uint16_t m_values[3];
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

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<T>(m_data, getCapacity());
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An array whose buffer comes from the container heap.
template <typename T>
class hkArray : public hkArrayBase<T> {
public:
    void cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage6();
};

// Empties the array and frees its buffer unless the buffer is not the array's to free (clearAndDeallocate).
template <typename T>
void hkArray<T>::cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage6()
{
    this->_clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}

template void hkArray<Element6>::cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage6();
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage6

// @f4 0x141a5f980  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:280
void finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage32()
{
}

// @f4 0x141a5f990  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:286
namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage32 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f990)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage32

// @f4 0x141a5fa00  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:333
void finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage4()
{
}

// @f4 0x141a5fa10  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:339
namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage4 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fa10)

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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage4

// @f4 0x141a5fa80  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:386
void finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage5()
{
}

// @f4 0x141a5fa90  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:392
namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage5 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage5(Buffer* p)
{
    int32_t count = p->count;
    p->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(p->data, bytes);
    }
    p->data = 0;
    p->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage5

// @f4 0x141a5fb00  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:439
void finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage6()
{
}

// @f4 0x141a5fb10  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:445
namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage6 {
// src: PC_PDB_2019 0x141a5fb10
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

struct Elem
{
	char m_pad[6];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a5fb10
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage6

// @f4 0x141a5fc50  Havok/geometry/internal/datastructures/statictree/hkcdstatictreestorages.h:32
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_CodecRaw_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fc50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_CodecRaw_dtor

// @f4 0x141a5fcb0  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.h:64
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage32_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fcb0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage32_dtor

// @f4 0x141a5fd10  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkcdStaticTree_CodecRaw_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fd10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_hkcdStaticTree_CodecRaw_hkContainerHeapAllocator_dtor

// @f4 0x141a5fd80
namespace ns_hkcdStaticTree_DefaultTreeStorage32_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fd80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage32_dtor

// @f4 0x141a5fde0
namespace ns_hkcdStaticTree_DefaultTreeStorage4_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fde0)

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
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage4_dtor

// @f4 0x141a5fe40
namespace ns_hkcdStaticTree_DefaultTreeStorage5_dtor {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct DefaultTreeStorage5 {
    void* m_nodes_m_data;
    uint32_t m_nodes_m_size;
    int32_t m_nodes_m_capacityAndFlags;
};

void hkcdStaticTree_DefaultTreeStorage5_dtor(DefaultTreeStorage5* buffer)
{
    int32_t count = buffer->m_nodes_m_capacityAndFlags;
    buffer->m_nodes_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_nodes_m_data, bytes);
    }
    buffer->m_nodes_m_data = 0;
    buffer->m_nodes_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage5_dtor

// @f4 0x141a5fea0
namespace ns_hkcdStaticTree_DynamicStorage32_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fea0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkcdStaticTree_DynamicStorage32_dtor

// @f4 0x141a5ffc0  Havok/geometry/internal/datastructures/statictree/hkcdStaticTree.h:316
namespace ns_hkcdStaticTree_DefaultTreeStorage32_operator_delete {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

void hkcdStaticTree_DefaultTreeStorage32_operator_delete(void* p)
{
    if (p != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        hkMemoryAllocator* allocator = (hkMemoryAllocator*)threadData->unk58;
        allocator->blockFree(p, 0x30);
    }
}
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage32_operator_delete

// @f4 0x142ae7a30  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:67
namespace ns_init_hkcdStaticTreeDefaultTreeStorage32Class {
// Class-descriptor constructor: (this, name, parent, objectSize, interfaces, numInterfaces,
// enums, numEnums, members, numMembers, defaults, attributes, flags, version).
void hkClass_ctor(void* self, const char* name, void* parent, int objectSize,
                   const void* interfaces, int numInterfaces,
                   const void* enums, int numEnums,
                   const void* members, int numMembers,
                   const void* defaults, const void* attributes,
                   uint32_t flags, uint32_t version);

extern uint8_t hkcdStaticTreeDefaultTreeStorage32Class[];
extern uint8_t hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32Class[];

// src: reasoned name unknown; kept as the placeholder.
// Static initializer for the hkcdStaticTreeDefaultTreeStorage32 class descriptor.
void init_hkcdStaticTreeDefaultTreeStorage32Class()
{
    hkClass_ctor(hkcdStaticTreeDefaultTreeStorage32Class, "hkcdStaticTreeDefaultTreeStorage32", hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32Class, 0x30,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDefaultTreeStorage32Class

// @f4 0x142ae7a90  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:117
namespace ns_init_hkcdStaticTreeDefaultTreeStorage4Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDefaultTreeStorage4Class;
extern const hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDefaultTreeStorage4"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDefaultTreeStorage4()
{
    hkClass_ctor(&hkcdStaticTreeDefaultTreeStorage4Class, "hkcdStaticTreeDefaultTreeStorage4", &hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class, 0x30, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDefaultTreeStorage4Class

// @f4 0x142ae7af0  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:167
namespace ns_init_hkcdStaticTreeDefaultTreeStorage5Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDefaultTreeStorage5Class;
extern const hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDefaultTreeStorage5"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDefaultTreeStorage5()
{
    hkClass_ctor(&hkcdStaticTreeDefaultTreeStorage5Class, "hkcdStaticTreeDefaultTreeStorage5", &hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class, 0x30, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDefaultTreeStorage5Class

// @f4 0x142ae7b50  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:217
namespace ns_init_hkcdStaticTreeDefaultTreeStorage6Class {
extern "C" char hkcdStaticTreeDefaultTreeStorage6Class[];
extern "C" char hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class[];

void hkClass_ctor(void* object, const char* name, const void* parent, int objectSize,
                   const void* p5, int p6, const void* p7, int p8, const void* p9, int p10,
                   const void* p11, const void* p12, int p13, int p14);

// src: reasoned name — the class registration string "hkcdStaticTreeDefaultTreeStorage6"
// and the name/parent/object-size fields hkClass_ctor stores.
void hkClassInit_hkcdStaticTreeDefaultTreeStorage6()
{
    hkClass_ctor(hkcdStaticTreeDefaultTreeStorage6Class, "hkcdStaticTreeDefaultTreeStorage6", hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class, 0x30,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDefaultTreeStorage6Class

// @f4 0x142ae7bb0  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:274
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32Class;
extern hkClass hkcdStaticTreeDynamicStorage32Class;
extern const hkClassMember hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32_typenameClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32"); named like the bound
// hkClassInit_ siblings (hkClassInit_hkcdStaticTreeDefaultTreeStorage6 just before it)
void hkClassInit_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32()
{
    hkClass_ctor(&hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32Class, "hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32", &hkcdStaticTreeDynamicStorage32Class, 0x30,
                  0, 0, 0, 0, hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32_typenameClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142ae7c20  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:327
namespace ns_init_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class;
extern const hkClass hkcdStaticTreeDynamicStorage4Class;
extern hkClassMember const hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4_typenameClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4()
{
    hkClass_ctor(&hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class, "hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4", &hkcdStaticTreeDynamicStorage4Class, 0x30, 0, 0,
                  0, 0, hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class

// @f4 0x142ae7c90  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:380
namespace ns_init_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class;
extern const hkClass hkcdStaticTreeDynamicStorage5Class;
extern hkClassMember const hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5_typenameClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5()
{
    hkClass_ctor(&hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class, "hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5", &hkcdStaticTreeDynamicStorage5Class, 0x30, 0, 0,
                  0, 0, hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class

// @f4 0x142ae7d00  Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection.cpp:433
namespace ns_init_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class;
extern const hkClass hkcdStaticTreeDynamicStorage6Class;
extern hkClassMember const hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6_typenameClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6()
{
    hkClass_ctor(&hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class, "hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6", &hkcdStaticTreeDynamicStorage6Class, 0x30, 0, 0,
                  0, 0, hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class
