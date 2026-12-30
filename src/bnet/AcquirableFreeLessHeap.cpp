// Functions of bnet/AcquirableFreeLessHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <winsock2.h>
#include <new>
#include <memory>
#include <vector>
#include <string.h>
#include <windows.h>
#include <stdint.h>
#include <assert.h>
#include <stddef.h>

// @f4 0x1425f2240
namespace ns_bnet_AcquirableFreeLessHeap_dtor {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

void bnet_FreeLessHeap_dtor(void* object);

namespace bnet
{

class IHeap
{
public:
    virtual ~IHeap() {}
};

}

struct Member
{
    ~Member()
    {
        bnet_FreeLessHeap_dtor(this);
    }
};

struct Object
{
    bnet::IHeap unknown000;
    Member unknown008;
};

void bnet_AcquirableFreeLessHeap_dtor(Object* object)
{
    object->~Object();
}
}   // namespace ns_bnet_AcquirableFreeLessHeap_dtor

// @f4 0x142643670
namespace ns_bnet_AcquirableFreeLessHeap_ctor {
// src: RTTI
// bnet::AcquirableFreeLessHeap::AcquirableFreeLessHeap

extern "C" void* (*bnet_impl_Memory_s_allocator)(size_t);

namespace bnet {
    class IHeap {
    public:
        virtual void* allocate(size_t size) = 0;
        virtual void deallocate(void* ptr) = 0;
        virtual ~IHeap() {}
    };

    class FreeLessHeap : public IHeap {
    public:
        FreeLessHeap(size_t capacity)
            : m_buffer(bnet_impl_Memory_s_allocator(capacity))
            , m_capacity(capacity)
            , m_current(m_buffer)
        {
        }
        virtual ~FreeLessHeap();
        virtual void* allocate(size_t size);
        virtual void deallocate(void* ptr);

        void* m_buffer;
        size_t m_capacity;
        void* m_current;
    };

    class AcquirableFreeLessHeap : public IHeap {
    public:
        AcquirableFreeLessHeap(size_t capacity);
        virtual ~AcquirableFreeLessHeap();
        virtual void* allocate(size_t size);
        virtual void deallocate(void* ptr);

        FreeLessHeap m_heap;
        long m_lock;
    };

    AcquirableFreeLessHeap::AcquirableFreeLessHeap(size_t capacity)
        : m_heap(capacity)
    {
        _InterlockedExchange(&m_lock, 0);
    }
}
}   // namespace ns_bnet_AcquirableFreeLessHeap_ctor

// @f4 0x142643850
struct HandlerSlot {
    void* vtable;
};

struct DispatchState {
    void* unk00;
    HandlerSlot* handlerSlot;
};

void bnet_AcquirableFreeLessHeap_Allocate(DispatchState* state)
{
    typedef void (*Handler)(HandlerSlot*);
    Handler handler = static_cast<Handler>(state->handlerSlot->vtable);
    handler(reinterpret_cast<HandlerSlot*>(reinterpret_cast<char*>(state) + 8));
}

// @f4 0x142643890
class bnet_AcquirableFreeLessHeap_Deallocate_Interface
{
public:
    virtual void Unk00();
    virtual void Run(); // 0x08
};

// Reasoned: forwards to the interface member at 0x8.
struct bnet_AcquirableFreeLessHeap_Deallocate_Owner
{
    void bnet_AcquirableFreeLessHeap_Deallocate();

    uint8_t           unk00[0x8];
    bnet_AcquirableFreeLessHeap_Deallocate_Interface part; // 0x8
};

void bnet_AcquirableFreeLessHeap_Deallocate_Owner::bnet_AcquirableFreeLessHeap_Deallocate()
{
    part.Run();
}
