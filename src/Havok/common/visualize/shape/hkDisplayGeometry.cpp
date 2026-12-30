// Functions of Havok/common/visualize/shape/hkDisplayGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141927fd0  Havok/common/visualize/shape/hkDisplayGeometry.cpp:13
namespace ns_hkDisplayGeometry_dtor {
struct hkDisplayGeometry;
struct hkGeometry;

struct hkDisplayGeometry
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    hkGeometry* m_geometry; // +0x10
};

struct hkGeometry
{
    virtual void vf0(int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkDisplayGeometry_vftable[];

void* hkDisplayGeometry_dtor(hkDisplayGeometry* apArg1)
{
    apArg1->m0 = hkDisplayGeometry_vftable;
    if (apArg1->m_geometry != 0)
    {
        apArg1->m_geometry->vf0(1);
        apArg1->m_geometry = 0;
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkDisplayGeometry_dtor

// @f4 0x141928010  Havok/common/visualize/shape/hkDisplayGeometry.h:23
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDisplayGeometry_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141928060
namespace ns_hkDisplayGeometry_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkDisplayGeometry_dtor(void* self);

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
    hkDisplayGeometry_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkDisplayGeometry_scalar_deleting_dtor
