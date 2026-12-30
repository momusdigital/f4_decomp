// Functions of bnet/Network/ThreadContainer/ThreadAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>
#include <new>
#include <type_traits>
#include <utility>
#include <stdexcept>

// @f4 0x1425f18c0
extern "C" void bnet_Network_ThreadContainer_ThreadOptions_ctor(void* self, void* src);

extern "C" void* bnet_Network_ThreadContainer_ThreadAllocator_ctor(void* self, void* src)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* s = reinterpret_cast<uint8_t*>(src);
    *reinterpret_cast<uint64_t*>(dst) = *reinterpret_cast<uint64_t*>(s);
    *reinterpret_cast<uint64_t*>(dst + 8) = *reinterpret_cast<uint64_t*>(s + 8);
    bnet_Network_ThreadContainer_ThreadOptions_ctor(dst + 0x10, s + 0x10);
    *reinterpret_cast<uint64_t*>(dst + 0x80) = *reinterpret_cast<uint64_t*>(s + 0x80);
    return self;
}

// @f4 0x1425f1910
namespace ns_bnet_Network_ThreadContainer_ThreadAllocator_ctor_NetworkLoop {
struct Object;

struct Member10_Object
{
	char data[0x70];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	Member10_Object k10;
	unsigned __int64 u80;
};

void bnet_Network_ThreadContainer_ThreadOptions_ctor(void*, unsigned __int64);

Object* bnet_Network_ThreadContainer_ThreadAllocator_ctor_NetworkLoop(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	apThis->u0 = auiArg1;
	apThis->u8 = auiArg2;
	bnet_Network_ThreadContainer_ThreadOptions_ctor(&apThis->k10, auiArg3);
	apThis->u80 = 0;
	return apThis;
}
}   // namespace ns_bnet_Network_ThreadContainer_ThreadAllocator_ctor_NetworkLoop

// @f4 0x1425f5320
struct Entry
{
    char data[0xd588];
    struct Info { uint32_t value; bool initialized;
    } info;
};

struct Table
{
    char data[0xd048];
    uint64_t maxIndex;
    Entry* entries;
};

namespace bnet_Thread_ctor_NetworkLoop {
struct Result
{
    void* unk00;
    void* unk08;
    uint32_t value;
    uint32_t unk14;
    void* unk18;
    Result(void* source, Entry* entry, void* ptr, uint32_t val);
};
}

struct Context
{
    void* source;
    Table* table;
    void** pointers;
    void** pointersEnd;
    void* unk20;
    void* unk28;
    void* inlinePointers[4];
    uint32_t* values;
    uint32_t* valuesEnd;
    void* unk60;
    void* unk68;
    uint32_t inlineValues[4];
    uint64_t startIndex;

    uint32_t& Value(uint64_t i) { return values != valuesEnd ? values[i] : inlineValues[i]; }
    void*& Pointer(uint64_t i) { return pointers != pointersEnd ? pointers[i] : inlinePointers[i]; }
};

extern void* (*bnet_impl_Memory_s_allocator)(uint64_t size);

// src: reasoned name (allocates count results, constructs each from its table entry and caches the result value in the entry) 0x1425f5320
bnet_Thread_ctor_NetworkLoop::Result* BuildEntryResults(Context* ctx, uint64_t count)
{
    if (!ctx->table)
        return 0;
    uint64_t start = ctx->startIndex;
    if (count - 1 + start > ctx->table->maxIndex)
        return 0;
    bnet_Thread_ctor_NetworkLoop::Result* results = (bnet_Thread_ctor_NetworkLoop::Result*)bnet_impl_Memory_s_allocator(count * sizeof(bnet_Thread_ctor_NetworkLoop::Result));
    for (uint64_t i = ctx->startIndex; i < ctx->startIndex + count; ++i)
    {
        Entry* entry = &ctx->table->entries[i];
        uint32_t& val = ctx->Value(i);
        void*& ptr = ctx->Pointer(i);
        bnet_Thread_ctor_NetworkLoop::Result* r = results + i;
        new (r) bnet_Thread_ctor_NetworkLoop::Result(ctx->source, entry, ptr, val);
        uint32_t v = r->value;
        Entry::Info& e = ctx->table->entries[i].info;
        if (!e.initialized) { new (&e.value) uint32_t(v); e.initialized = true; } else { e.value = v; }
    }
    return results;
}
