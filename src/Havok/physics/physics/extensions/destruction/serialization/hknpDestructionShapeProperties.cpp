// Functions of Havok/physics/physics/extensions/destruction/serialization/hknpDestructionShapeProperties in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/DispatchObject.h"
#include "shared/hkObj.h"

// @f4 0x141f927b0  Havok/physics/physics/extensions/destruction/serialization/hknpDestructionShapeProperties.cpp:28
extern const char hknpDestructionShapeProperties_vftable[];

DispatchObject* hknpDestructionShapeProperties_ctor(DispatchObject* self)
{
    self->dispatch = hknpDestructionShapeProperties_vftable;
    return self;
}

// @f4 0x141f927d0  Havok/physics/physics/extensions/destruction/serialization/hknpDestructionShapeProperties.cpp:34
namespace ns_hknpDestructionShapeProperties_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char hkBaseObject_vftable[];
}

void hknpDestructionShapeProperties_dtor(void* self)
{
    *(void**)self = hkBaseObject_vftable;
}
}   // namespace ns_hknpDestructionShapeProperties_dtor

// @f4 0x141f927e0  Havok/physics/physics/extensions/destruction/serialization/hknpDestructionShapeProperties.h:18
namespace ns_hknpDestructionShapeProperties_operator_delete {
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
void hknpDestructionShapeProperties_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpDestructionShapeProperties_operator_delete

// @f4 0x141f92830
namespace ns_hknpDestructionShapeProperties_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpDestructionShapeProperties_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpDestructionShapeProperties_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpDestructionShapeProperties_scalar_deleting_dtor
