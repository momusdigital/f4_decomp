// Functions of bsdevices/BSMouseDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141b32360  bsdevices/BSMouseDevice.cpp:19
extern char BSTScatterTableKernel_deadbeef_BSInputDevice;
extern int8_t BSTScatterTableKernel_deadbeef_BSFixedStringCS_uint;
extern uint64_t MouseMapString;
extern void* __restrict BSMouseDevice_vftable;

struct Stream {
    uint8_t data[0x40];
    Stream(const Stream& rhs_) { memcpy(data, rhs_.data, sizeof(data)); }
    Stream() {}
};

void NiMemStream_ctor_uint64(Stream*, const void*, uint32_t) throw();
void BSInputDevice_LoadButtonInfoFromStream_NiBinaryStream(void*, Stream*);
void NiMemStream_dtor(Stream*) throw();
struct BSMouseDevice {
    void* vtbl;
    volatile int64_t f08;
    uint8_t pad10[0xc];
    uint32_t DeviceButtons_uiSize;
    int32_t f1c_hi;
    uint32_t DeviceButtons_uiLastFree;
    void* volatile f28;
    uint8_t pad30[8];
    uint64_t DeviceButtons_pTable;
    uint8_t pad40[12];
    int32_t ButtonNameIDMap_uiSize;
    int32_t f4c_hi;
    uint16_t f54;
    uint16_t f54_hi;
    void* ButtonNameIDMap_pTerminator;
    uint8_t pad60[8];
    int64_t ButtonNameIDMap_pTable;
    BSMouseDevice& operator=(const BSMouseDevice& rhs_) { vtbl = rhs_.vtbl; f08 = rhs_.f08; DeviceButtons_uiSize = rhs_.DeviceButtons_uiSize; f1c_hi = rhs_.f1c_hi; DeviceButtons_uiLastFree = rhs_.DeviceButtons_uiLastFree; f28 = rhs_.f28; DeviceButtons_pTable = rhs_.DeviceButtons_pTable; ButtonNameIDMap_uiSize = rhs_.ButtonNameIDMap_uiSize; f4c_hi = rhs_.f4c_hi; f54 = rhs_.f54; f54_hi = rhs_.f54_hi; ButtonNameIDMap_pTerminator = rhs_.ButtonNameIDMap_pTerminator; ButtonNameIDMap_pTable = rhs_.ButtonNameIDMap_pTable; memcpy(pad10, rhs_.pad10, sizeof(pad10)); memcpy(pad30, rhs_.pad30, sizeof(pad30)); memcpy(pad40, rhs_.pad40, sizeof(pad40)); memcpy(pad60, rhs_.pad60, sizeof(pad60)); return *this; }
};

BSMouseDevice* BSMouseDevice_ctor(BSMouseDevice* __restrict self)
{

    {
      Stream stream;

      ((uint64_t*)&self->DeviceButtons_uiSize)[0] = 0;
      (&self->f08)[0] = 0x1;
      (&self->f28)[0] = &BSTScatterTableKernel_deadbeef_BSInputDevice;
      (&self->DeviceButtons_uiLastFree)[0] = 0;
      (&self->DeviceButtons_pTable)[0] = 0;
      (&self->ButtonNameIDMap_pTerminator)[0] = &BSTScatterTableKernel_deadbeef_BSFixedStringCS_uint;
      ((uint64_t*)&self->ButtonNameIDMap_uiSize)[0] = 0;
      ((uint32_t*)&self->f54)[0] = 0;
      (&self->ButtonNameIDMap_pTable)[0] = 0;


      auto t1 = (void**)self;
      (((((t1)))))[0] = &BSMouseDevice_vftable;

      NiMemStream_ctor_uint64(&stream, &MouseMapString, 0x9cu);
      BSInputDevice_LoadButtonInfoFromStream_NiBinaryStream(self, &stream);
      NiMemStream_dtor(&stream);
    }
    return (BSMouseDevice*)(self);
}

// @f4 0x141b323e0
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

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* BSMouseDevice_scalar_deleting_dtor(Obj* self, uint32_t flags) {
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
