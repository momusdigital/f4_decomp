// Functions of bsdevices/BSVirtualKeyboardDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/DispatchObject.h"

// @f4 0x141b32460  bsdevices/BSVirtualKeyboardDevice.cpp:14
extern const char BSVirtualKeyboardDevice_vftable[];
void BSKeyboardDevice_ctor(DispatchObject* self);

DispatchObject* BSVirtualKeyboardDevice_ctor(DispatchObject* self)
{
    BSKeyboardDevice_ctor(self);
    self->dispatch = BSVirtualKeyboardDevice_vftable;
    return self;
}

// @f4 0x141b32490
extern "C" {
    extern const void* BSInputDevice_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void BSInputDevice_ClearButtonMap(void* p);
    void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* p);
    void BSTScatterTableBase_dtor_BSInputDevice(void* p);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct BSVirtualKeyboardDevice {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

BSVirtualKeyboardDevice* BSVirtualKeyboardDevice_scalar_deleting_dtor(BSVirtualKeyboardDevice* self, uint32_t flags) {
    self->vptr = BSInputDevice_vftable;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint(&self->m48);
    BSTScatterTableBase_dtor_BSInputDevice(&self->m18);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
