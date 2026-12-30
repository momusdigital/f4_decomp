// Functions of Umbra/ThreadPool in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <stdint.h>
#include <process.h>

// @f4 0x14291c6c0
namespace ns_Umbra_ThreadPool_get {
namespace Umbra
{
    class OutOfMemoryException
    {
    };

    class Allocator
    {
    public:
        virtual ~Allocator();
        virtual void* allocate(size_t size, const char* info);
        virtual void deallocate(void* ptr);
    };
}

// The default allocator.
Umbra::Allocator* Umbra_getAllocator();

inline void* AllocateOrThrow(Umbra::Allocator* allocator, size_t size)
{
    void* memory = allocator->allocate(size, 0);
    if (!memory)
        throw Umbra::OutOfMemoryException();
    return memory;
}

struct NodeArray
{
    NodeArray(Umbra::Allocator* allocator)
    {
        Umbra_CriticalSection_ctor(allocator);
    }

    void Umbra_CriticalSection_ctor(Umbra::Allocator* allocator);

    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct State
{
    State(Umbra::Allocator* allocator) : nodes(allocator)
    {
        unk08 = 0;
        unk18 = 0;
        unk20 = -1;
        unk10 = 0;
        unk00 = 0;
        unk24 = 0;
    }

    void* unk00;
    uint32_t unk08;
    void* unk10;
    void* unk18;
    int32_t unk20;
    uint32_t unk24;
    NodeArray nodes;
};

struct Context
{
    Context(Umbra::Allocator* a = 0) : allocator(a)
    {
        if (!allocator)
            allocator = Umbra_getAllocator();
        state = new (AllocateOrThrow(allocator, sizeof(State))) State(allocator);
    }

    Umbra::Allocator* allocator;
    State* state;
};

Context* Umbra_ThreadPool_get()
{
    return new (AllocateOrThrow(Umbra_getAllocator(), sizeof(Context))) Context();
}
}   // namespace ns_Umbra_ThreadPool_get

// @f4 0x14291c930
namespace ns_Umbra_ThreadPool_release {
extern "C" void Umbra_ImpThread_waitToFinish(void* self, uint32_t flags);
extern "C" void* Umbra_getAllocator();
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* cs);

struct Cls {
    void* unk00;
    void* unk08;
};

struct Inner {
    uint8_t unk00[0x28];
    void* unk28;
    void* unk30;
};

extern "C" void Umbra_ThreadPool_release(Cls* self)
{
    if (self == nullptr) {
        return;
    }
    Inner* inner = static_cast<Inner*>(self->unk08);
    if (inner != nullptr) {
        Umbra_ImpThread_waitToFinish(inner, 0xFFFFFFFFU);
        void* cs = inner->unk30;
        if (cs != nullptr) {
            DeleteCriticalSection(cs);
            void** vtbl = *reinterpret_cast<void***>(inner->unk28);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[2])(inner->unk28, inner->unk30);
        }
        void** vtbl2 = *reinterpret_cast<void***>(self->unk00);
        reinterpret_cast<void(*)(void*, void*)>(vtbl2[2])(self->unk00, self->unk08);
    }
    void* mgr = Umbra_getAllocator();
    void** vtbl3 = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl3[2])(mgr, self);
}
}   // namespace ns_Umbra_ThreadPool_release
