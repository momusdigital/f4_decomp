// Functions of bsdevices/pc/BSPCVirtualKeyboardDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "shared/ConstructedObject.h"

// @f4 0x141b31990  bsdevices/pc/BSPCVirtualKeyboardDevice.cpp:8
// Base constructor of the object.
void BSVirtualKeyboardDevice_ctor(ConstructedObject* object);

extern const char BSPCVirtualKeyboardDevice_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSPCVirtualKeyboardDevice_ctor(ConstructedObject* object)
{
    BSVirtualKeyboardDevice_ctor(object);
    object->vtable = &BSPCVirtualKeyboardDevice_vftable;
    return object;
}

// @f4 0x141b319c0  bsdevices/pc/BSPCVirtualKeyboardDevice.cpp:12
extern void* BSInputDevice_vftable[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* apThis);
void BSTScatterTableBase_dtor_BSInputDevice(void* apThis);

void BSPCVirtualKeyboardDevice_dtor(void** apThis)
{
	*apThis = BSInputDevice_vftable;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor_BSFixedStringCS_uint(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_BSInputDevice(reinterpret_cast<char*>(apThis) + 0x18);
}

// @f4 0x141b31a00  bsdevices/pc/BSPCVirtualKeyboardDevice.cpp:16
class BSPCVirtualKeyboardDevice;

void BSPCVirtualKeyboardDevice_Initialize(BSPCVirtualKeyboardDevice*)
{
}

// @f4 0x141b31a10  bsdevices/pc/BSPCVirtualKeyboardDevice.cpp:20
class BSPCVirtualKeyboardDevice;

void BSPCVirtualKeyboardDevice_Shutdown(BSPCVirtualKeyboardDevice*)
{
}

// @f4 0x141b31a20  bsdevices/pc/BSPCVirtualKeyboardDevice.cpp:24
class BSPCVirtualKeyboardDevice;

void BSPCVirtualKeyboardDevice_ClearInputState(BSPCVirtualKeyboardDevice*)
{
}

// @f4 0x141b31a30  bsdevices/pc/BSPCVirtualKeyboardDevice.cpp:43
class BSPCVirtualKeyboardDevice;

void BSPCVirtualKeyboardDevice_Poll(BSPCVirtualKeyboardDevice*)
{
}

// @f4 0x141b31a40  bsdevices/pc/BSPCVirtualKeyboardDevice.cpp:29
class BSPCVirtualKeyboardDevice;

void BSPCVirtualKeyboardDevice_Start(BSPCVirtualKeyboardDevice*)
{
}

// @f4 0x141b31a50  bsdevices/pc/BSPCVirtualKeyboardDevice.cpp:35
class BSPCVirtualKeyboardDevice;

void BSPCVirtualKeyboardDevice_Stop(BSPCVirtualKeyboardDevice*)
{
}

// @f4 0x141b31a60  bsdevices/pc/BSPCVirtualKeyboardDevice.cpp:38
class BSPCVirtualKeyboardDevice;

void BSPCVirtualKeyboardDevice_UserCancelled(BSPCVirtualKeyboardDevice*)
{
}

// @f4 0x141b31a70
struct Member
{
    void BSTScatterTableBase_dtor_BSFixedStringCS_uint(); // destructor of the member at 0x48
    void BSTScatterTableBase_dtor_BSInputDevice(); // destructor of the member at 0x18

    uint8_t unk00[0x30];
};

// src: RTTI
class BSInputDevice
{
public:
    BSInputDevice() {}
    virtual ~BSInputDevice() {}

    void BSVirtualKeyboardDevice_dtor();
    void BSInputDevice_ClearButtonMap(); // releases the device's bindings

    uint8_t          unk08[0x10];
    Member first;  // 0x18
    Member second; // 0x48
};

// Destructor.
void BSInputDevice::BSVirtualKeyboardDevice_dtor()
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->BSInputDevice::BSInputDevice();
    BSInputDevice_ClearButtonMap();
    second.BSTScatterTableBase_dtor_BSFixedStringCS_uint();
    first.BSTScatterTableBase_dtor_BSInputDevice();
}

// @f4 0x141b31aa0
namespace ns_BSPCVirtualKeyboardDevice_scalar_deleting_dtor {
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

struct BSPCVirtualKeyboardDevice {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

BSPCVirtualKeyboardDevice* BSPCVirtualKeyboardDevice_scalar_deleting_dtor(BSPCVirtualKeyboardDevice* self, uint32_t flags) {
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
}   // namespace ns_BSPCVirtualKeyboardDevice_scalar_deleting_dtor
