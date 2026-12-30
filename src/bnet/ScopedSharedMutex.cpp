// Functions of bnet/ScopedSharedMutex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1425f9670
extern "C" {
    void bnet_impl_WinSRWMutex_lock_shared(void* param);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* bnet_impl_ScopedSharedMutex_bnet_impl_WinSRWMutex_ctor(TargetObject* self, void* value) {
    self->unk_field_0 = value;
    if (value != nullptr) {
        bnet_impl_WinSRWMutex_lock_shared(value);
    }
    return self;
}

// @f4 0x1425f9cf0
void bnet_impl_WinSRWMutex_unlock_shared(void* apObject);

void bnet_impl_ScopedSharedMutex_bnet_impl_WinSRWMutex_dtor(void** apThis)
{
	if (*apThis)
		bnet_impl_WinSRWMutex_unlock_shared(*apThis);
}
