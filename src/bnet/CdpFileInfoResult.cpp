// Functions of bnet/CdpFileInfoResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmemory>
#include <vector>
#include <intrin.h>

// @f4 0x14261d5e0
// Answers the block's secondary link.
void* bnet_CdpFileInfoResult_GetSize(void** block)
{
    return block[1];
}

// @f4 0x14261d610
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x90];
    Item* first;
    char unknown098[0x8];
    Item* other;
    char unknown0a8[0x8];
    Item storage;

    Item* bnet_CdpFileInfoResult_GetStorageUrl();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_CdpFileInfoResult_GetStorageUrl()
{
    return other != first ? first : &storage;
}

// @f4 0x14269a960
// bnet-style fixed string: std::vector storage + length + inline buffer (neutral stand-in names)
template <class CharT, size_t N>
struct FixedStringBase
{
    FixedStringBase() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    std::vector<CharT> m_data;      // 0x00
    size_t m_length;                // 0x18
    CharT m_buffer[N];              // 0x20
};

struct Object
{
    Object();

    uint32_t id;                                        // 0x00
    int32_t index;                                      // 0x04
    void* unk08;                                        // 0x08
    FixedStringBase<char, 0x60> str0;         // 0x10
    FixedStringBase<char, 0x80> str1;         // 0x90
    FixedStringBase<char, 0x40> str2;         // 0x130
    void* unk190;                                       // 0x190
    std::vector<char> data198;                          // 0x198
};

Object::Object() : id(0), index(-1), unk08(0), unk190(0)
{
}

// @f4 0x14269aba0

extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

// The elements: the storage part has its own cleanup, which also runs when clearing them fails.
struct ElementStorage;
void bnet_impl_FixedVector_ClearStaticBuffer_CdpChunk(ElementStorage* range);
void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_clear(ElementStorage* range);
void std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Tidy(ElementStorage* range);

struct ElementStorage
{
    ~ElementStorage() { std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_Tidy(this); }

    void* first;
    void* last;
    void* limit;
};

struct CdpChunkVector
{
    __forceinline ~CdpChunkVector()
    {
        if (storage.first == storage.last)
            bnet_impl_FixedVector_ClearStaticBuffer_CdpChunk(&storage);
        else
            std_vector_bnet_CdpChunk_bnet_impl_StdAllocator_bnet_CdpChunk_clear(&storage);
        size = 0;
    }

    ElementStorage storage;
    uint64_t size;
};

// The heap part of the vector: it destroys what it holds and frees its block when it goes away.
template <class T>
struct HeapVector
{
    ~HeapVector()
    {
        if (first)
        {
            bnet_impl_detail_ToValue_ctor_helper(first);
            first = 0;
            last = 0;
            limit = 0;
        }
    }

    T* first;
    T* last;
    T* limit;
};

struct Url;
struct Hash;
struct Name;

struct CdpFileInfoResult
{
    ~CdpFileInfoResult();

    char gap0[0x10];
    HeapVector<Name> field10;
    char gap28[0x68];
    HeapVector<Hash> field90;
    char gapA8[0x88];
    HeapVector<Url> field130;
    char gap148[0x48];
    CdpChunkVector chunks;      // +0x190
};

CdpFileInfoResult::~CdpFileInfoResult()
{
}

