// Functions of bsdevices/pc/BSInputDeviceFactory_PC in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "shared/ConstructedObject.h"
#include "enums/INPUT_DEVICE.h"

// @f4 0x141b2f5e0  bsdevices/pc/BSInputDeviceFactory_PC.cpp:21
namespace ns_BSInputDeviceFactory_CreateInputDevice {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern __declspec(thread) int32_t etMemContextS;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);
void* BSPCVirtualKeyboardDevice_ctor(void* device);
void* BSPCGamepadDeviceHandler_ctor(void* device);
void* BSMouseDevice_ctor(void* device);
void* BSKeyboardDevice_ctor(void* device);

extern "C" { extern void* BSPCMouseDevice_vftable[]; extern void* BSPCKeyboardDevice_vftable[]; }

struct InputDevice
{
    void* vtable;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

static inline void EnsureInitState()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
}

void* BSInputDeviceFactory_CreateInputDevice(uint32_t aeDeviceID)
{
    AllocationContextScope scope;
    void* result = 0;
    scope.Enter(0x56);

    switch (aeDeviceID)
    {
    case ID_VIRTUAL_KEYBOARD:
        EnsureInitState();
        {
            void* device = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x70, 0, false);
            if (device)
                result = BSPCVirtualKeyboardDevice_ctor(device);
        }
        break;

    case ID_GAMEPAD:
        EnsureInitState();
        {
            void* device = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb8, 0, false);
            if (device)
                result = BSPCGamepadDeviceHandler_ctor(device);
        }
        break;

    case ID_MOUSE:
        EnsureInitState();
        {
            void* device = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x88, 0, false);
            if (device)
            {
                BSMouseDevice_ctor(device);
                void* vtable = BSPCMouseDevice_vftable;
                static_cast<InputDevice*>(device)->vtable = vtable;
                result = device;
            }
        }
        break;

    case ID_KEYBOARD:
        EnsureInitState();
        {
            void* device = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x270, 0, false);
            if (device)
            {
                BSKeyboardDevice_ctor(device);
                void* vtable = BSPCKeyboardDevice_vftable;
                static_cast<InputDevice*>(device)->vtable = vtable;
                result = device;
            }
        }
        break;
    }

    scope.Leave();
    return result;
}
}   // namespace ns_BSInputDeviceFactory_CreateInputDevice

// @f4 0x141b2f790
// Base constructor of the object.
void BSKeyboardDevice_ctor(ConstructedObject* object);

extern const char BSPCKeyboardDevice_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSPCKeyboardDevice_ctor(ConstructedObject* object)
{
    BSKeyboardDevice_ctor(object);
    object->vtable = &BSPCKeyboardDevice_vftable;
    return object;
}

// @f4 0x141b2f7c0
namespace ns_BSPCMouseDevice_ctor {
class BSInputDevice;

void BSMouseDevice_ctor(BSInputDevice* device) throw();

// Base of every input device; its constructor sets up the shared device state.  src: RTTI
class __declspec(novtable) BSInputDevice
{
public:
    BSInputDevice() { BSMouseDevice_ctor(this); }

    virtual ~BSInputDevice();
};

// The PC mouse.  src: RTTI
class BSPCMouseDevice : public BSInputDevice
{
public:
    BSPCMouseDevice* BSPCMouseDevice_ctor();

    virtual ~BSPCMouseDevice();
};

// Constructor: builds the device base, then becomes a mouse device.
BSPCMouseDevice* BSPCMouseDevice::BSPCMouseDevice_ctor()
{
    this->BSPCMouseDevice::BSPCMouseDevice();
    return this;
}
}   // namespace ns_BSPCMouseDevice_ctor

// @f4 0x141b2f7f0
extern void* BSInputDevice_vftable[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* apThis);
void BSTScatterTableBase_dtor_BSInputDevice(void* apThis);

void BSKeyboardDevice_dtor(void** apThis)
{
	*apThis = BSInputDevice_vftable;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor_BSFixedStringCS_uint(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_BSInputDevice(reinterpret_cast<char*>(apThis) + 0x18);
}

// @f4 0x141b2f820
extern void* BSInputDevice_vftable[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* apThis);
void BSTScatterTableBase_dtor_BSInputDevice(void* apThis);

void BSMouseDevice_dtor(void** apThis)
{
	*apThis = BSInputDevice_vftable;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor_BSFixedStringCS_uint(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_BSInputDevice(reinterpret_cast<char*>(apThis) + 0x18);
}

// @f4 0x141b2f850
extern void* BSInputDevice_vftable[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* apThis);
void BSTScatterTableBase_dtor_BSInputDevice(void* apThis);

void BSPCKeyboardDevice_dtor(void** apThis)
{
	*apThis = BSInputDevice_vftable;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor_BSFixedStringCS_uint(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_BSInputDevice(reinterpret_cast<char*>(apThis) + 0x18);
}

// @f4 0x141b2f880
extern void* BSInputDevice_vftable[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* apThis);
void BSTScatterTableBase_dtor_BSInputDevice(void* apThis);

void BSPCMouseDevice_dtor(void** apThis)
{
	*apThis = BSInputDevice_vftable;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor_BSFixedStringCS_uint(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_BSInputDevice(reinterpret_cast<char*>(apThis) + 0x18);
}

// @f4 0x141b2f8b0
namespace ns_BSPCKeyboardDevice_scalar_deleting_dtor {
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

struct BSPCKeyboardDevice {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

BSPCKeyboardDevice* BSPCKeyboardDevice_scalar_deleting_dtor(BSPCKeyboardDevice* self, uint32_t flags) {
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
}   // namespace ns_BSPCKeyboardDevice_scalar_deleting_dtor

// @f4 0x141b2f930
namespace ns_BSPCMouseDevice_scalar_deleting_dtor {
struct MemoryManager;

struct InputBindingTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    void* chainEnd;
    void* allocator;
    void* entries;
    size_t allocationSize;
};

struct BSInputDevice
{
    const void* dispatch;
    uint32_t deviceType;
    uint32_t deviceIndex;
    const char* deviceName;
    InputBindingTable bindings;
    InputBindingTable namedBindings;
};

extern const void* BSInputDevice_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSInputDevice_ClearButtonMap(BSInputDevice* device);
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(InputBindingTable* table);
void BSTScatterTableBase_dtor_BSInputDevice(InputBindingTable* table);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BSInputDevice* BSPCMouseDevice_scalar_deleting_dtor(BSInputDevice* device, uint32_t flags)
{
    device->dispatch = BSInputDevice_vftable;
    BSInputDevice_ClearButtonMap(device);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint(&device->namedBindings);
    BSTScatterTableBase_dtor_BSInputDevice(&device->bindings);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, device, false);
    }
    return device;
}
}   // namespace ns_BSPCMouseDevice_scalar_deleting_dtor
