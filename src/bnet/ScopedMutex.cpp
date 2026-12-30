// Functions of bnet/ScopedMutex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <winsock2.h>
#include <new>
#include <memory>
#include <vector>
#include <string.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x1425f2010
struct bnet_impl_ScopedMutex_bnet_impl_Mutex_dtor_Object;
void bnet_impl_Mutex_unlock(bnet_impl_ScopedMutex_bnet_impl_Mutex_dtor_Object* object); // releases a reference

// Reasoned: a smart pointer's release (destructor).
struct bnet_impl_ScopedMutex_bnet_impl_Mutex_dtor_Ptr
{
    bnet_impl_ScopedMutex_bnet_impl_Mutex_dtor_Object* object;
    void bnet_impl_ScopedMutex_bnet_impl_Mutex_dtor();
};

void bnet_impl_ScopedMutex_bnet_impl_Mutex_dtor_Ptr::bnet_impl_ScopedMutex_bnet_impl_Mutex_dtor()
{
    if (object)
        bnet_impl_Mutex_unlock(object);
}

// @f4 0x1425f9640
namespace ns_bnet_impl_ScopedMutex_bnet_impl_WinSRWMutex_ctor {
extern "C" {
    void bnet_impl_WinSRWMutex_lock(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* bnet_impl_ScopedMutex_bnet_impl_WinSRWMutex_ctor(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        bnet_impl_WinSRWMutex_lock(value);
    }
    return self;
}
}   // namespace ns_bnet_impl_ScopedMutex_bnet_impl_WinSRWMutex_ctor

// @f4 0x1425f9ce0
void bnet_impl_WinSRWMutex_unlock(void* apObject);

void bnet_impl_ScopedMutex_bnet_impl_WinSRWMutex_dtor(void** apThis)
{
	if (*apThis)
		bnet_impl_WinSRWMutex_unlock(*apThis);
}

// @f4 0x1425f0da0
namespace ns_bnet_impl_ScopedMutex_bnet_impl_Mutex_ctor {
extern "C" {
    void bnet_impl_Mutex_lock(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* bnet_impl_ScopedMutex_bnet_impl_Mutex_ctor(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        bnet_impl_Mutex_lock(value);
    }
    return self;
}
}   // namespace ns_bnet_impl_ScopedMutex_bnet_impl_Mutex_ctor
