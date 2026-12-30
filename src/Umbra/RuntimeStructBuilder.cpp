// Functions of Umbra/RuntimeStructBuilder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <string.h>
#include <new>
#include <float.h>
#include <stddef.h>
#include <cstdint>
#include <cstddef>
#include <stdint.h>
#include <limits.h>

// @f4 0x1428e4730
struct BufferSection {
    int beginOffset;
    int endOffset;
};

struct BufferBlock {
    uint8_t* begin;
    uint8_t* cursor;
    uint32_t capacity;
};

class NestedBufferWriter {
public:
    uint8_t* BeginZeroedSection80(int& relativeOffset);

private:
    void* allocator;
    BufferSection sections[16];
    int sectionDepth;
    bool hasWritableBlock;
    bool blockAllocationDisabled;
    void* blockArrayAllocator;
    BufferBlock* blocks;
    int blockCapacity;
    int blockCount;
};

// src: reasoned name, starts a nested section with an 80-byte zeroed header.
uint8_t* NestedBufferWriter::BeginZeroedSection80(int& relativeOffset) {
    const int headerSize = 80;
    const int sectionStart = sections[sectionDepth].endOffset;
    BufferBlock& block = blocks[blockCount - 1];
    uint8_t* header = block.cursor;
    memset(header, 0, headerSize);
    block.cursor += headerSize;

    relativeOffset = sections[sectionDepth].endOffset - sections[sectionDepth].beginOffset;
    sections[sectionDepth].endOffset += headerSize;
    const int sectionEnd = sections[sectionDepth].endOffset;
    ++sectionDepth;
    sections[sectionDepth].beginOffset = sectionStart;
    sections[sectionDepth].endOffset = sectionEnd;
    return header;
}

// @f4 0x1428e4800
namespace ns_Umbra_RuntimeStructBuilder_beginStruct_Umbra_ImpTome {
struct Mark
{
    int32_t start;      // +0x00
    int32_t end;        // +0x04
};

struct Block
{
    char* base;         // 0x00
    char* cursor;       // 0x08
    char* limit;        // 0x10
};

class Arena
{
public:
    char* Umbra_RuntimeStructBuilder_beginStruct_Umbra_ImpTome(int* pOffset);

    char pad00[8];
    Mark marks[16];       // 0x08
    int32_t level;                  // 0x88
    char pad8c[0x98 - 0x8c];
    Block* blocks;        // 0x98
    char padA0[4];
    int32_t blockCount;             // 0xa4
};

char* Arena::Umbra_RuntimeStructBuilder_beginStruct_Umbra_ImpTome(int* pOffset)
{
    int32_t savedStart = marks[level].end;
    Block& block = blocks[blockCount - 1];
    char* result = block.cursor;
    memset(result, 0, 0x150);
    block.cursor += 0x150;
    *pOffset = marks[level].end - marks[level].start;
    marks[level].end += 0x150;
    int32_t end = marks[level].end;
    ++level;
    marks[level].start = savedStart;
    marks[level].end = end;
    return result;
}
}   // namespace ns_Umbra_RuntimeStructBuilder_beginStruct_Umbra_ImpTome

// @f4 0x1428e5800
namespace ns_Umbra_RuntimeStructBuilder_ctor {
class Allocator;

Allocator* Umbra_getAllocator();

struct PointerArray
{
    Allocator* m_allocator;
    void* m_data;
    int m_size;
    int m_capacity;

    PointerArray(Allocator* allocator = 0) : m_allocator(allocator)
    {
        if (!m_allocator)
            m_allocator = Umbra_getAllocator();
        m_data = 0;
        m_size = 0;
        m_capacity = 0;
    }
};

struct Object
{
    Object();

    void* unk00[18];
    PointerArray m_items;
};

// Constructs the object's item array with the default allocator.
Object::Object()
{
}
}   // namespace ns_Umbra_RuntimeStructBuilder_ctor

// @f4 0x1428e6380
namespace ns_Umbra_RuntimeStructBuilder_dtor {

struct Alloc
{
    virtual ~Alloc();
    virtual void reserved() = 0;
    virtual void deallocate(void* apBlock) = 0;
};

struct Block
{
    // the block starts one header before the data
    static void Free(Alloc* allocator, char* data) { allocator->deallocate(data ? data - 0x10 : data); }

    ~Block()
    {
        if (data != nullptr)
            Free(allocator, data);
        data = end = nullptr;
    }

    Alloc* allocator;
    char* data;
    char* end;
};

struct Owner;
void Umbra_RuntimeStructBuilder_clean(Owner* object);

struct Owner
{
    __forceinline ~Owner() { Umbra_RuntimeStructBuilder_clean(this); }

    unsigned char pad[0x90];
    Block block;
};

// src: PC_PDB_2019 0x1428e6380
void Umbra_RuntimeStructBuilder_dtor(Owner* object)
{
    object->~Owner();
}

}   // namespace ns_Umbra_RuntimeStructBuilder_dtor

// @f4 0x1428e6900
namespace ns_Umbra_RuntimeStructBuilder_allocOutput {
struct Chunk
{
    void* base;         // 0x00
    char* cursor;       // 0x08
    uint64_t limit;     // 0x10
};

struct Mark
{
    uint32_t start;
    uint32_t end;
};

struct ScrapStack
{
    char pad00[8];
    Mark marks[16];       // 0x08
    int topMark;                    // 0x88
    char pad8c[0xc];
    Chunk* chunks;        // 0x98
    char pada0[4];
    int chunkCount;                 // 0xa4

    void* Umbra_RuntimeStructBuilder_allocOutput(uint32_t* outOffset, uint32_t size);
};

void* ScrapStack::Umbra_RuntimeStructBuilder_allocOutput(uint32_t* outOffset, uint32_t size)
{
    uint32_t aligned = (size + 15) & 0xfffffff0;
    Chunk* chunk = &chunks[chunkCount - 1];
    char* block = chunk->cursor;
    memset(block, 0, aligned);
    chunk->cursor += aligned;
    *outOffset = marks[topMark].end - marks[topMark].start;
    marks[topMark].end += aligned;
    return block;
}
}   // namespace ns_Umbra_RuntimeStructBuilder_allocOutput

// @f4 0x1428e7440
namespace ns_Umbra_RuntimeStructBuilder_clean {
namespace Umbra
{

struct BuilderAllocator // src: reasoned
{
    virtual ~BuilderAllocator();
    virtual void* allocate(unsigned int size, const char* info);
    virtual void deallocate(void* memory);
};

class OutOfMemoryException // src: PDB 1.10.155
{
};

struct MemEntry // src: reasoned
{
    void* object;          // 0x00
    unsigned char pad[0x10];
}; // 0x18 bytes

struct RuntimeStructBuilder // src: PDB 1.10.155
{
    BuilderAllocator* allocator0;     // 0x00
    unsigned char pad00[0x85];
    bool ownsData;                    // 0x8d
    unsigned char pad8e[2];
    BuilderAllocator* allocator;      // 0x90
    MemEntry* entries;                // 0x98
    int capacity;                     // 0xa0
    int count;                        // 0xa4
};

} // namespace Umbra

void Umbra_RuntimeStructBuilder_clean(Umbra::RuntimeStructBuilder* builder)
{
    if (!builder->ownsData)
    {
        int index = 0;
        if (builder->count > 0)
        {
            size_t byteOffset = 0;
            do
            {
                Umbra::MemEntry* entry = (Umbra::MemEntry*)((unsigned char*)builder->entries + byteOffset);
                void* object = entry->object;
                Umbra::BuilderAllocator* allocator = builder->allocator0;
                if (object)
                {
                    unsigned int headerSize = *(unsigned int*)((unsigned char*)object - 4);
                    allocator->deallocate((unsigned char*)object - headerSize);
                }
                ++index;
                byteOffset += 0x18;
            } while (index < builder->count);
        }
    }

    if (builder->capacity < 0)
    {
        void* memory = builder->allocator->allocate(16, 0);
        if (!memory)
            throw Umbra::OutOfMemoryException();

        Umbra::MemEntry* newEntries = (Umbra::MemEntry*)((unsigned char*)memory + 16);
        *(unsigned int*)memory = 0;
        builder->capacity = 0;

        if (newEntries)
        {
            if (builder->entries)
                builder->allocator->deallocate((unsigned char*)builder->entries - 16);
            builder->entries = newEntries;
        }
    }

    builder->count = 0;
}
}   // namespace ns_Umbra_RuntimeStructBuilder_clean

// @f4 0x1428e9d40
namespace ns_Umbra_RuntimeStructBuilder_finalize {
namespace Umbra {
class OutOfMemoryException
{
public:
    char m_pad;
};

extern const unsigned char TI1_AVOutOfMemoryException_Umbra[];
// Raises the exception without returning to the caller.
__declspec(noreturn) void CxxThrowException(void* exceptionObject, const void* throwInfo);

class Allocator {
public:
    virtual ~Allocator();
    virtual void* allocate(size_t bytes, const char* info);
    virtual void deallocate(void* memory);
};

template<class T>
struct Array {
    Allocator* allocator;
    T* data;
    int capacity;
    int size;

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    // Resizes the array; a shrink to an exact size reallocates.
    bool update(int newSize, bool allowShrink, bool exact)
    {
        if (newSize > capacity || (allowShrink && newSize < capacity))
        {
            OutOfMemoryException exception;

            int newCapacity = exact ? newSize : max2(16, newSize * 2);

            void* memory = allocator->allocate(newCapacity * sizeof(T) + 16, 0);
            if (memory == 0)
            {
                exception = OutOfMemoryException();
                CxxThrowException(&exception, TI1_AVOutOfMemoryException_Umbra);
            }

            *(int*)memory = newCapacity;
            T* newData = (T*)((char*)memory + 16);
            capacity = newCapacity;

            if (newData != 0)
            {
                if (data != 0)
                    allocator->deallocate((char*)data - 16);
                data = newData;
            }
        }
        size = newSize;
        return true;
    }
};

class RuntimeStructBuilder {
public:
    struct HeapBlock {
        unsigned char* begin;
        unsigned char* end;
        unsigned capacity;

        unsigned used() const { return static_cast<unsigned>(end - begin); }
    };

    struct OffsetRange {
        unsigned begin;
        unsigned end;
    };

    Allocator* allocator;
    OffsetRange ranges[16]; // Indexed by depth when allocating space within a block.
    int depth;
    bool reserved;
    bool singleBlock;
    Array<HeapBlock> blocks;

    unsigned char* finish(Allocator* resultAllocator);
};
}

void Umbra_RuntimeStructBuilder_clean(Umbra::RuntimeStructBuilder* builder);

// Allocates size bytes aligned to 16, with the offset back to the allocation stored before them.
static __forceinline unsigned char* allocAligned16(Umbra::Allocator* a, size_t size)
{
    unsigned char* allocation = static_cast<unsigned char*>(a->allocate(size + 20, 0));
    if (!allocation)
        return 0;
    unsigned char* result = reinterpret_cast<unsigned char*>((reinterpret_cast<uintptr_t>(allocation) + 19) & ~uintptr_t(15));
    reinterpret_cast<unsigned*>(result)[-1] = static_cast<unsigned>(result - allocation);
    return result;
}

// src: reasoned, returns the contents of the builder as one aligned allocation.
unsigned char* Umbra::RuntimeStructBuilder::finish(Allocator* resultAllocator)
{
    if (singleBlock) {
        unsigned char* result = blocks.data[0].begin;
        Umbra_RuntimeStructBuilder_clean(this);
        return result;
    }

    size_t total = 0;
    for (int i = 0; i < blocks.size; ++i)
        total += blocks.data[i].used();
    if (!total)
        return 0;

    unsigned char* result = allocAligned16(resultAllocator, total);
    if (!result)
        return 0;

    unsigned char* dest = result;
    for (int i = 0; i < blocks.size; ++i) {
        memcpy(dest, blocks.data[i].begin, blocks.data[i].used());
        dest += blocks.data[i].used();
        unsigned char* source = blocks.data[i].begin;
        Allocator* a = allocator;
        if (source)
            a->deallocate(source - reinterpret_cast<unsigned*>(source)[-1]);
    }

    blocks.update(0, false, true);
    return result;
}
}   // namespace ns_Umbra_RuntimeStructBuilder_finalize

// @f4 0x1428ed9f0
uint64_t Umbra_getAllocator();
void Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_reset(uint64_t, uint64_t);

void Umbra_RuntimeStructBuilder_init(int64_t *argument1,int64_t argument2)

{

  int64_t allocator;

  *argument1 = argument2;

  argument1[0x12] = argument2;

  if (argument2 == 0) {

    allocator = Umbra_getAllocator();

    argument1[0x12] = allocator;

  }

  Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_reset((uint64_t)(argument1 + 0x12),(uint64_t)(0x10));

  Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_reset((uint64_t)(argument1 + 0x12),(uint64_t)(0));

  argument1[1] = 0;

  *(uint32_t *)(argument1 + 0x11) = 0;

  *(uint16_t *)((int64_t)argument1 + 0x8c) = 0;

  return;

}

namespace Umbra { class OutOfMemoryException {}; }

// @f4 0x1428f2dd0
namespace ns_Umbra_RuntimeStructBuilder_reserveHeap {
struct Allocator
{
    virtual ~Allocator();
    virtual void* Allocate(size_t size, uint32_t flags);
};

struct Page
{
    uint8_t* base;
    uint8_t* cursor;
    uint32_t capacity;

    uint32_t Remaining() const
    {
        return capacity - static_cast<uint32_t>(cursor - base);
    }
};

struct Pages
{
    uint64_t allocationState;
    Page* data;
    uint32_t capacity;
    int32_t count;

    bool Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_pushBack(const Page& page);
};

struct Arena
{
    Allocator* allocator;
    uint8_t arenaState[0x84];
    bool available;
    bool fixedCapacity;
    Pages pages;

    bool Umbra_RuntimeStructBuilder_reserveHeap(size_t required, size_t growth);
};

static inline uint8_t* AllocatePage(Allocator* allocator, size_t size)
{
    uint8_t* raw = static_cast<uint8_t*>(allocator->Allocate(size + 0x14, 0));
    if (!raw)
        return 0;
    uintptr_t alignedAddress = (reinterpret_cast<uintptr_t>(raw) + 0x13) & ~uintptr_t(0xf);
    uint8_t* aligned = reinterpret_cast<uint8_t*>(alignedAddress);
    reinterpret_cast<uint32_t*>(aligned)[-1] = static_cast<uint32_t>(aligned - raw);
    return aligned;
}

bool Arena::Umbra_RuntimeStructBuilder_reserveHeap(size_t required, size_t growth)
{
    if (!pages.count || pages.data[pages.count - 1].Remaining() < required)
    {
        if (fixedCapacity)
            return false;
        if (required <= growth)
            required += growth;

        Page page;
        page.base = AllocatePage(allocator, required);
        if (!page.base)
            return false;
        page.cursor = page.base;
        page.capacity = static_cast<uint32_t>(required);
        if (!pages.Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_pushBack(page))
            return false;
    }

    available = true;
    return true;
}
}   // namespace ns_Umbra_RuntimeStructBuilder_reserveHeap

// @f4 0x1428f2ea0
namespace ns_Umbra_RuntimeStructBuilder_reserveOutput {
namespace Umbra {

class Allocator_1428f2ea0 {
public:
    virtual ~Allocator_1428f2ea0();
    virtual void* allocate(size_t auiSize, const char* apInfo = 0);
};

template <class T>
class Array {
public:
    bool pushBack(const T& arItem);
    unsigned char pad00[0x18];
};

class RuntimeStructBuilder {
public:
    struct HeapBlock {
        char* pBase;
        char* pCurrent;
        uint32_t uiSize;
    };


    unsigned char pad00[0x8d];
    bool bHasHeap;
    unsigned char pad8e[0x2];
    Array<HeapBlock> kHeaps;
};

static inline char* allocAligned16(Allocator_1428f2ea0* apAllocator, size_t auiSize)
{
    char* pRaw = static_cast<char*>(apAllocator->allocate(auiSize + 0x14));
    if (!pRaw)
        return 0;
    char* pAligned = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(pRaw) + 0x13) & ~static_cast<uintptr_t>(0xf));
    reinterpret_cast<uint32_t*>(pAligned)[-1] = static_cast<uint32_t>(pAligned - pRaw);
    return pAligned;
}

}

// src: PC_PDB_2019 0x1428f2ea0
bool Umbra_RuntimeStructBuilder_reserveOutput(Umbra::RuntimeStructBuilder* apBuilder, Umbra::Allocator_1428f2ea0* apAllocator, size_t auiSize)
{
    if (auiSize < 0x40)
        return false;
    size_t uiHeapSize = auiSize - 0x40;
    Umbra::RuntimeStructBuilder::HeapBlock kBlock;
    kBlock.pBase = Umbra::allocAligned16(apAllocator, uiHeapSize);
    if (!kBlock.pBase)
        return false;
    kBlock.pCurrent = kBlock.pBase;
    kBlock.uiSize = static_cast<uint32_t>(uiHeapSize);
    if (!apBuilder->kHeaps.pushBack(kBlock))
        return false;
    apBuilder->bHasHeap = true;
    return true;
}
}   // namespace ns_Umbra_RuntimeStructBuilder_reserveOutput
