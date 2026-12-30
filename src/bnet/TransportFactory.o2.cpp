// Functions of bnet/TransportFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <bitset>
#include <type_traits>
#include <vector>
#include <atomic>
#include <utility>
#include <stdexcept>
#include <new>
#include <memory>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x142647e00
extern void* (*bnet_impl_Memory_s_allocator)(size_t);   // allocation hook
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);     // matching free hook

template <class T>
struct Optional
{
    Optional(const Optional& o) { bHas = o.bHas; if (bHas) kValue = o.kValue; }
    T kValue;
    bool bHas;
};

template <class T>
class Handle
{
public:
    Handle(Handle&& o) { p = o.p; pfnDelete = o.pfnDelete; o.p = 0; o.pfnDelete = 0; }
    ~Handle() { if (pfnDelete) pfnDelete(p); }
    T* p;
    void (*pfnDelete)(void*);
};

class Base {};

// bnet::UniquePtr<bnet::HttpTransport>, named after its destructor.
class bnet_UniquePtr_bnet_HttpTransport_dtor
{
public:
    template <class U>
    bnet_UniquePtr_bnet_HttpTransport_dtor(Handle<U>&& arOther)
    {
        m_ptr = arOther.p;
        m_deleter = arOther.pfnDelete;
        arOther.p = 0;
        arOther.pfnDelete = 0;
    }
    ~bnet_UniquePtr_bnet_HttpTransport_dtor();

    void* m_ptr;                    // 0x00
    void (*m_deleter)(void*);       // 0x08
};


class Obj_bnet_WinHttpTransport_ctor : public Base
{
public:
    Obj_bnet_WinHttpTransport_ctor(void* apOwner, const uint64_t& arKey, Optional<uint64_t> aOpt);
    uint64_t aData[0x606];
};

Handle<Obj_bnet_WinHttpTransport_ctor> bnet_impl_UniquePtrFactory_Create_bnet_WinHttpTransport(Obj_bnet_WinHttpTransport_ctor* p);

namespace bnet
{
class TransportFactory
{
public:
    // The request is taken over; the callback is one pointer-sized value; the timeout is optional.
    static bnet_UniquePtr_bnet_HttpTransport_dtor Create(void* apRequest, uint64_t aOnCompleted, const Optional<uint64_t>& arTimeout);
};
}

// src: PDB 1.10.155 0x142647e00
bnet_UniquePtr_bnet_HttpTransport_dtor bnet::TransportFactory::Create(void* apRequest, uint64_t aOnCompleted, const Optional<uint64_t>& arTimeout)
{
    return bnet_impl_UniquePtrFactory_Create_bnet_WinHttpTransport(new (bnet_impl_Memory_s_allocator(sizeof(Obj_bnet_WinHttpTransport_ctor))) Obj_bnet_WinHttpTransport_ctor(apRequest, aOnCompleted, arTimeout));
}
