// Functions of Havok/behavior/behavior/linker/hkbSymbolLinker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "shared/Member10_Object.h"
#include "types/hkStringPtr.h"

// @f4 0x1418b1510  Havok/behavior/behavior/linker/hkbSymbolLinker.cpp:15
namespace ns_hkbSymbolLinker_ctor_char {
class hkStringPtr;
struct hkbSymbolLinker
{
    hkStringPtr* m_idToNameMap_m_data;
    uint32_t m_idToNameMap_m_size;
    uint32_t m_idToNameMap_m_capacityAndFlags;
    uint8_t unknown010;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(uint8_t* field, uint8_t value, uint32_t count);
void hkbSymbolLinker_addSymbols_char(hkbSymbolLinker* object, void* source, uint32_t count);

hkbSymbolLinker* hkbSymbolLinker_ctor_char(hkbSymbolLinker* object, void* initialSymbolNames, int numInitialSymbolNames)
{
    object->m_idToNameMap_m_capacityAndFlags = 0x80000000;
    object->m_idToNameMap_m_data = nullptr;
    object->m_idToNameMap_m_size = 0;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&object->unknown010, object->m_idToNameMap_m_size, numInitialSymbolNames);
    hkbSymbolLinker_addSymbols_char(object, initialSymbolNames, numInitialSymbolNames);
    return object;
}
}   // namespace ns_hkbSymbolLinker_ctor_char

// @f4 0x1418b1570  Havok/behavior/behavior/linker/hkbSymbolLinker.cpp:20
namespace ns_hkbSymbolLinker_ctor_hkStringPtr {
struct hkbSymbolLinker
{
    hkStringPtr* m_idToNameMap_m_data;
    uint32_t m_idToNameMap_m_size;
    uint32_t m_idToNameMap_m_capacityAndFlags;
    uint8_t unknown010;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(uint8_t* field, uint8_t value, uint32_t count);
void hkbSymbolLinker_addSymbols_hkStringPtr(hkbSymbolLinker* object, void* source, uint32_t count);

hkbSymbolLinker* hkbSymbolLinker_ctor_hkStringPtr(hkbSymbolLinker* object, hkStringPtr* initialSymbolNames, int numInitialSymbolNames)
{
    object->m_idToNameMap_m_capacityAndFlags = 0x80000000;
    object->m_idToNameMap_m_data = nullptr;
    object->m_idToNameMap_m_size = 0;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&object->unknown010, object->m_idToNameMap_m_size, numInitialSymbolNames);
    hkbSymbolLinker_addSymbols_hkStringPtr(object, initialSymbolNames, numInitialSymbolNames);
    return object;
}
}   // namespace ns_hkbSymbolLinker_ctor_hkStringPtr

// @f4 0x1418b1890  Havok/behavior/behavior/linker/hkbSymbolLinker.cpp:62
namespace ns_hkbSymbolLinker_addSymbols_char {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkStringPtr
{
    const char* p;
};

void hkStringPtr_ctor_char(hkStringPtr* self, const char* s) throw();
void hkStringPtr_ctor_2(hkStringPtr* self, const hkStringPtr* o) throw();
void hkStringPtr_dtor(hkStringPtr* self) throw();

struct Index
{
    void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(uint64_t value, int64_t index);
    char data[8];
};

struct hkbSymbolLinker
{
    hkStringPtr* m_data;      // 0x00
    int m_size;                         // 0x08
    int m_idToNameMap_m_capacityAndFlags;             // 0x0c
    Index index;              // 0x10

    void hkbSymbolLinker_addSymbols_char(const char** names, int count);
};

void hkArrayUtil_reserveMore(hkMemoryAllocator* alloc, void* array, int elemSize);

void hkbSymbolLinker::hkbSymbolLinker_addSymbols_char(const char** symbolNames, int numSymbolNames)
{
    for (int i = 0; i < numSymbolNames; ++i)
    {
        int64_t old = m_size;
        hkStringPtr tmp;
        hkStringPtr_ctor_char(&tmp, symbolNames[i]);
        if (m_size == (m_idToNameMap_m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 8);
        hkStringPtr* slot = &m_data[m_size];
        if (slot)
            hkStringPtr_ctor_2(slot, &tmp);
        ++m_size;
        hkStringPtr_dtor(&tmp);
        index.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((uint64_t)m_data[old].p & ~1ULL, old);
    }
}
}   // namespace ns_hkbSymbolLinker_addSymbols_char

// @f4 0x1418b1960  Havok/behavior/behavior/linker/hkbSymbolLinker.cpp:70
namespace ns_hkbSymbolLinker_addSymbols_hkStringPtr {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkStringPtr
{
    const char* p;
};

void hkStringPtr_ctor_char(hkStringPtr* self, const char* s) throw();
void hkStringPtr_ctor_2(hkStringPtr* self, const hkStringPtr* o) throw();
void hkStringPtr_dtor(hkStringPtr* self) throw();

struct Index
{
    void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(uint64_t value, int64_t index);
    char data[8];
};

struct hkbSymbolLinker
{
    hkStringPtr* m_data;      // 0x00
    int m_size;                         // 0x08
    int m_idToNameMap_m_capacityAndFlags;             // 0x0c
    Index index;              // 0x10

    void hkbSymbolLinker_addSymbols_hkStringPtr(const hkStringPtr* names, int count);
};

void hkArrayUtil_reserveMore(hkMemoryAllocator* alloc, void* array, int elemSize);

void hkbSymbolLinker::hkbSymbolLinker_addSymbols_hkStringPtr(const hkStringPtr* symbolNames, int numSymbolNames)
{
    for (int i = 0; i < numSymbolNames; ++i)
    {
        int64_t old = m_size;
        hkStringPtr tmp;
        hkStringPtr_ctor_char(&tmp, (const char*)((uint64_t)symbolNames[i].p & ~1ULL));
        if (m_size == (m_idToNameMap_m_capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 8);
        hkStringPtr* slot = &m_data[m_size];
        if (slot)
            hkStringPtr_ctor_2(slot, &tmp);
        ++m_size;
        hkStringPtr_dtor(&tmp);
        index.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((uint64_t)m_data[old].p & ~1ULL, old);
    }
}
}   // namespace ns_hkbSymbolLinker_addSymbols_hkStringPtr

// @f4 0x1418b1a30  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_char_hkbSymbolLinker {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScrapHeap
{
    char pad00[0x10];
    int limit;                  // 0x10
    char* cursor;               // 0x18
    char* end;                  // 0x20
};

void* hkLifoAllocator_allocateFromNewSlab(ScrapHeap* heap, int size);

void* hkAllocateStack_char_hkbSymbolLinker(uint32_t n)
{
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = (n * 8 + 0x7f) & ~0x7f;
    char* cursor = heap->cursor;
    char* newCursor = cursor + bytes;
    if (bytes <= heap->limit && newCursor <= heap->end)
    {
        heap->cursor = newCursor;
        return cursor;
    }
    return hkLifoAllocator_allocateFromNewSlab(heap, bytes);
}
}   // namespace ns_hkAllocateStack_char_hkbSymbolLinker

// @f4 0x1418b1a80  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_char_hkbSymbolLinker {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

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
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<char*>(char** elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(char*)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_char_hkbSymbolLinker

// @f4 0x1418b1b00  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_char_ctor_hkbSymbolLinker {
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
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<char*>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<char*>(numElements);
    m_size = numElements;
}
}   // namespace ns_hkLocalBuffer_char_ctor_hkbSymbolLinker

// @f4 0x1418b1b70  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_char_dtor_hkbSymbolLinker {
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

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<char*>::~hkLocalBuffer()
{
    hkDeallocateStackInline(m_p, m_size);
}
}   // namespace ns_hkLocalBuffer_char_dtor_hkbSymbolLinker

// @f4 0x1418b1c10  Havok/behavior/behavior/linker/hkbSymbolLinker.inl:14
namespace ns_hkbSymbolLinker_addSymbol {
struct hkbSymbolLinker;
struct Local8;
struct hkStringPtr;

struct hkbSymbolLinker
{
	hkStringPtr* m_idToNameMap_m_data;
	int m_idToNameMap_m_size;
	unsigned int m_idToNameMap_m_capacityAndFlags;
	Member10_Object k10;
    unsigned int addSymbol();
};

struct Local8
{
	char pad00[0x8];
};

struct hkStringPtr
{
	unsigned __int64 a0[1];
};

extern char hkContainerHeapAllocator_s_alloc[];
void hkStringPtr_ctor_char(void*);
void hkArrayUtil_reserveMore(void*, hkbSymbolLinker*, unsigned int);
void hkStringPtr_ctor_2(hkStringPtr*, void*);
void hkStringPtr_dtor(void*);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, unsigned __int64, unsigned __int64);

unsigned int hkbSymbolLinker::addSymbol()
{
	Local8 kLocal8;
	int v0 = m_idToNameMap_m_size;
	hkStringPtr_ctor_char(&kLocal8);
	if (m_idToNameMap_m_size == (m_idToNameMap_m_capacityAndFlags & 0x3fffffff))
	{
	hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, this, 8);
	}
	hkStringPtr* v1 = &m_idToNameMap_m_data[m_idToNameMap_m_size];
	if (v1)
	{
	hkStringPtr_ctor_2(v1, &kLocal8);
	}
	++m_idToNameMap_m_size;
	hkStringPtr_dtor(&kLocal8);
	hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&k10, m_idToNameMap_m_data->a0[v0] & 0xfffffffffffffffe, v0);
	return (unsigned int)v0;
}
}   // namespace ns_hkbSymbolLinker_addSymbol
