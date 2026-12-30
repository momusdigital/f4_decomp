// Functions of Havok/common/geometryutilities/mesh/hkMeshTexture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/hkObj.h"
#include "havok_base.h"

// @f4 0x141ffff20  Havok/common/geometryutilities/mesh/hkMeshTexture.cpp:19
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkMeshTexture_Sampler_vftable[];

Object* hkMeshTexture_Sampler_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkMeshTexture_Sampler_vftable;
    return apArg1;
}

// @f4 0x141ffff40  Havok/common/geometryutilities/mesh/hkMeshTexture.h:34
namespace ns_hkMeshTexture_Sampler_operator_delete {

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkReferencedObject
{
public:
	virtual void Unk00();
	uint16_t m_referenceCount;   // 08
	uint16_t m_memSizeAndFlags;  // 0A
};

class hkMeshTexture
{
public:
	class Sampler : public hkReferencedObject
	{
	public:
		static void operator delete(void* p, size_t nbytes);
	};
};

// src: PC_PDB_2019 0x141ffff40
void hkMeshTexture::Sampler::operator delete(void* p, size_t nbytes)
{
	hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
	const int numBytes = (b->m_memSizeAndFlags == 0xFFFF) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags;
	hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	router->heap->blockFree(p, numBytes);
}
}   // namespace ns_hkMeshTexture_Sampler_operator_delete

// @f4 0x141ffff90
namespace ns_hkMeshTexture_Sampler_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMeshTexture_Sampler_scalar_deleting_dtor
