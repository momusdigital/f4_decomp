// Functions of bnet/Caller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <algorithm>
#include <xutility>
#include <type_traits>
#include <cstring>

// @f4 0x1425f1d10
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_Caller_void_cdecl_bnet_NetworkLoop_bnet_NetworkLoop_dtor(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1425f37d0
namespace ns_bnet_Caller_void_cdecl_bnet_NetworkLoop_bnet_NetworkLoop_BaseClone {
struct UniquePtr
{
    uint64_t m_pObject;
    uint64_t m_pDeleter;
};

struct Local
{
    volatile uint32_t value;
    uint32_t a;
    uint64_t b;
};

struct Caller
{
    UniquePtr BaseClone() const;
};

UniquePtr Caller::BaseClone() const
{
    Local local;
    local.value = 0;

    UniquePtr result;
    result.m_pObject = 0;
    result.m_pDeleter = 0;
    return result;
}
}   // namespace ns_bnet_Caller_void_cdecl_bnet_NetworkLoop_bnet_NetworkLoop_BaseClone

// @f4 0x1425f3810
namespace ns_bnet_Caller_void_cdecl_bnet_NetworkLoop_bnet_NetworkLoop_Call {
struct Caller {
  void *unk00;
  void (*callback)(void *context);
  void *context;
};

void bnet_Caller_void_cdecl_bnet_NetworkLoop_bnet_NetworkLoop_Call(Caller *caller) { caller->callback(caller->context); }
}   // namespace ns_bnet_Caller_void_cdecl_bnet_NetworkLoop_bnet_NetworkLoop_Call

// @f4 0x1425f9cd0
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char bnet_BaseCallback_vftable[];
}

void bnet_Caller_void_cdecl_bnet_InternalBNet_bnet_InternalBNet_dtor(void* self)
{
    *(void**)self = bnet_BaseCallback_vftable;
}

// @f4 0x1425faa10
namespace ns_bnet_Caller_void_cdecl_bnet_InternalBNet_bnet_InternalBNet_BaseClone {
struct UniquePtr
{
    uint64_t m_pObject;
    uint64_t m_pDeleter;
};

struct Local
{
    volatile uint32_t value;
    uint32_t a;
    uint64_t b;
};

struct Caller
{
    UniquePtr BaseClone() const;
};

UniquePtr Caller::BaseClone() const
{
    Local local;
    local.value = 0;

    UniquePtr result;
    result.m_pObject = 0;
    result.m_pDeleter = 0;
    return result;
}
}   // namespace ns_bnet_Caller_void_cdecl_bnet_InternalBNet_bnet_InternalBNet_BaseClone

// @f4 0x1425faa40
struct Object
{
    void bnet_Caller_void_cdecl_bnet_InternalBNet_bnet_InternalBNet_Call();

    uint8_t unk00[0x8];
    void (*callback)(void* context); // 0x08
    void* context; // 0x10
};

// Calls the callback with the context.
void Object::bnet_Caller_void_cdecl_bnet_InternalBNet_bnet_InternalBNet_Call()
{
    callback(context);
}
