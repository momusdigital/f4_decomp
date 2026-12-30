// Functions of Havok/physics/physics/hknpGlobals in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <stdint.h>
#include <emmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141802e10  Havok/physics/physics/hknpGlobals.cpp:18
namespace ns_hknpGlobalscreate {
extern unsigned long hkMemoryRouter_s_memoryRouter;

void* hknpGlobals_ctor(void* object);

struct ThreadContext2e10 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void* blockAlloc(uint32_t size);
};

void* hknpGlobalscreate()
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext2e10* context = (ThreadContext2e10*)tls;
    hkMemoryAllocator* allocator = (hkMemoryAllocator*)context->unk58;
    void* result = allocator->blockAlloc(0x110);
    if (result != 0)
        return hknpGlobals_ctor(result);
    return 0;
}
}   // namespace ns_hknpGlobalscreate

// @f4 0x141802e60
namespace ns_hknpGlobals_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void* hkBaseObject_vftable;

class hkVector4f;
struct hknpGlobals {
    const void* const* vtable;
    uint8_t blockAlloc[0xf8];
    hkVector4f* m_convexShapeDisplayExpansionNormals_m_data;
    uint32_t m_convexShapeDisplayExpansionNormals_m_size;
    int32_t m_convexShapeDisplayExpansionNormals_m_capacityAndFlags;
};

void hknpGlobals_dtor(hknpGlobals* buffer)
{
    int32_t count = buffer->m_convexShapeDisplayExpansionNormals_m_capacityAndFlags;
    buffer->m_convexShapeDisplayExpansionNormals_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 16;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(buffer->m_convexShapeDisplayExpansionNormals_m_data, bytes);
    }
    buffer->m_convexShapeDisplayExpansionNormals_m_data = 0;
    buffer->m_convexShapeDisplayExpansionNormals_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = &hkBaseObject_vftable;
}
}   // namespace ns_hknpGlobals_dtor

// @f4 0x141802ed0  Havok/physics/physics/hknpGlobals.h:34
namespace ns_hknpGlobals_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpGlobals_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpGlobals_operator_new

// @f4 0x141802f00  Havok/physics/physics/hknpGlobals.h:34
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpGlobals_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141802f50
namespace ns_hknpGlobals_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpGlobals_dtor(void* self);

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
    hknpGlobals_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x110 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpGlobals_scalar_deleting_dtor

// @f4 0x142ae1f10  Havok/physics/physics/hknpGlobals.cpp:18
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhknpGlobals_m_next;
    extern float hkSingletonRegisterhknpGlobals;
}

void init_hkSingletonRegisterhknpGlobals() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhknpGlobals_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhknpGlobals;
}
