// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdAdfReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141dea280  Havok/geometry/internal/classes/reflections/InternalhkcdAdfReflection.cpp:86
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkcdAdf() {
}

// @f4 0x141dea290  Havok/geometry/internal/classes/reflections/InternalhkcdAdfReflection.cpp:92
void hkcdAdf_dtor();

void cleanupLoadedObjecthkcdAdf(void)
{
    hkcdAdf_dtor();
    return;
}

// @f4 0x141dea2a0  Havok/geometry/internal/datastructures/adf/hkcdAdf.h:83
class hkcdAdf {
public:
    hkcdAdf(class hkFinishLoadedObjectFlag);
};

hkcdAdf::hkcdAdf(class hkFinishLoadedObjectFlag)
{
}

// @f4 0x141dea350  Havok/geometry/internal/datastructures/adf/hkcdAdf.h:26
namespace ns_hkcdAdf_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

struct hkcdAdf {
    static void operator delete(void* p, size_t nbytes);
    uint8_t m_data[0x80];
};

// src: PC_PDB_2019 0x141dea350 (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR delete)
void hkcdAdf::operator delete(void* p, size_t) {
    if (p)
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkcdAdf));
}
}   // namespace ns_hkcdAdf_operator_delete

// @f4 0x141dea390
namespace ns_hkcdAdf_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdAdf_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkcdAdf_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x80);
    }
    return self;
}
}   // namespace ns_hkcdAdf_scalar_deleting_dtor

// @f4 0x142b022b0  Havok/geometry/internal/classes/reflections/InternalhkcdAdfReflection.cpp:76
extern unsigned char hkcdAdfClass_Members[];
extern unsigned char hkcdAdfClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdAdfClass()
{
    hkClass_ctor(hkcdAdfClass, "hkcdAdf", 0, 128, 0, 0, 0, 0, hkcdAdfClass_Members, 7, 0, 0, 0, 0);
}
