// Functions of Havok/physics/physics/dynamics/material/hknpMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x1414b0950  Havok/physics/physics/dynamics/material/hknpMaterial.cpp:38
namespace ns_hknpMaterial_ctor_hkFinishLoadedObjectFlag {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

void* hknpMaterial_ctor_hkFinishLoadedObjectFlag(void* apThis)
{
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(apThis);
	return apThis;
}
}   // namespace ns_hknpMaterial_ctor_hkFinishLoadedObjectFlag

// @f4 0x1414b0970  Havok/physics/physics/dynamics/material/hknpMaterial.cpp:43
extern "C" void hkStringPtr_ctor(void* self, void* src);
extern "C" void hkStringPtr_operator_assign(void* self, void* src);
extern "C" void hkString_memCpy(void* dst, void* src, uint64_t size);

extern "C" void* hknpMaterial_ctor_2(void* self, void* src)
{
    hkStringPtr_ctor(self, src);
    hkStringPtr_operator_assign(self, src);
    hkString_memCpy(reinterpret_cast<uint8_t*>(self) + 8, reinterpret_cast<uint8_t*>(src) + 8, 0x48);
    return self;
}

// @f4 0x1414b0e10  Havok/physics/physics/dynamics/material/hknpMaterial.cpp:140
namespace ns_hknpRefMaterial_ctor {
extern void* hknpRefMaterial_vftable[];
void hknpMaterial_ctor_hkFinishLoadedObjectFlag(void* apThis);

void** hknpRefMaterial_ctor(void** apThis)
{
	*apThis = hknpRefMaterial_vftable;
	hknpMaterial_ctor_hkFinishLoadedObjectFlag(apThis + 2);
	return apThis;
}
}   // namespace ns_hknpRefMaterial_ctor

// @f4 0x1414b0e40  Havok/physics/physics/dynamics/material/hknpMaterial.cpp:148
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

void* hknpMaterialDescriptor_ctor(void* apThis)
{
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(apThis);
	return apThis;
}

// @f4 0x1414b1070  Havok/common/base/types/hkrefptr.inl:61

// src: reasoned name (releases a Havok reference held through a pointer slot, then clears the slot)
void hkRefPtr_Release(hkReferencedObject** slot)
{
    if (*slot)
        (*slot)->removeReference();
    *slot = 0;
}

// @f4 0x1414b10d0
extern void* hkBaseObject_vftable[];
void hkStringPtr_dtor(void* apThis);

void hknpRefMaterial_dtor(void** apThis)
{
	hkStringPtr_dtor(apThis + 2);
	*apThis = hkBaseObject_vftable;
}

// @f4 0x1414b1100  Havok/physics/physics/dynamics/material/hknpMaterial.h:278
namespace ns_hknpRefMaterial_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpRefMaterial_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpRefMaterial_operator_delete

// @f4 0x1414b11d0  Havok/common/base/types/hkUFloat8.h:86
uint16_t hkUFloat8_getEncodedFloat(uint8_t v);

union FloatBits { uint32_t u; float f; };

struct Src { uint8_t v; float hkUFloat8_operator_cast_float(); };
float Src::hkUFloat8_operator_cast_float()
{
    uint16_t h = hkUFloat8_getEncodedFloat(v);
    FloatBits b;
    b.u = ((uint32_t)h + 0x3b800) << 12;
    return h ? b.f : 0.0f;
}

// @f4 0x1414b1210
namespace ns_hknpRefMaterial_scalar_deleting_dtor {
void hkStringPtr_dtor(void* self);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern char hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* ptr, uint32_t size);
};

struct TlsBlock {
    char pad00[0x58];
    hkMemoryAllocator* allocator;
};

struct hknpRefMaterial {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
    char pad0c[0x4];
};

hknpRefMaterial* hknpRefMaterial_scalar_deleting_dtor(hknpRefMaterial* self, int flags)
{
    char* base = (char*)self;
    hkStringPtr_dtor(base + 0x10);

    *(char**)base = &hkBaseObject_vftable;

    if ((flags & 1) == 0)
        return self;

    uint16_t stored = *(uint16_t*)(base + 0xa);
    uint32_t size;
    if (stored == 0xffff)
        size = 0x60;
    else
        size = stored;

    void* tls = TlsGetValue(*(DWORD*)&hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* allocator = *(hkMemoryAllocator**)((char*)tls + 0x58);
    allocator->blockFree(base, size);

    return self;
}
}   // namespace ns_hknpRefMaterial_scalar_deleting_dtor
