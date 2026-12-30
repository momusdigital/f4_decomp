// Functions of Havok/cloth/cloth/buffer/staticshadow/hclStaticShadowBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/DispatchObject.h"

// @f4 0x141fae280  Havok/cloth/cloth/buffer/staticshadow/hclStaticShadowBuffer.cpp:17
namespace ns_hclStaticShadowBuffer_ctor {
struct hclStaticShadowBuffer;
struct hclStaticShadowBufferDefinition;

struct hclStaticShadowBuffer
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 m_positions_m_bufferStart;
	unsigned int m_positions_m_numElements;
	unsigned char m_positions_m_stride;
	char pad1d[0x3];
	unsigned int m_positions_m_flags;
	char pad24[0x4];
	unsigned __int64 m_triangles_m_bufferStart;
	unsigned int m_triangles_m_numElements;
	unsigned char m_triangles_m_stride;
	unsigned char m_triangles_m_use16BitsIndices;
	char pad36[0x2];
	unsigned __int64 m_normals_m_bufferStart;
	unsigned int m_normals_m_numElements;
	unsigned char m_normals_m_stride;
	char pad45[0x3];
	unsigned int m_normals_m_flags;
	char pad4c[0x4];
	unsigned __int64 m_tangents_m_bufferStart;
	unsigned int m_tangents_m_numElements;
	unsigned char m_tangents_m_stride;
	char pad5d[0x3];
	unsigned int m_tangents_m_flags;
	char pad64[0x4];
	unsigned __int64 m_biTangents_m_bufferStart;
	unsigned int m_biTangents_m_numElements;
	unsigned char m_biTangents_m_stride;
	char pad75[0x3];
	unsigned int m_biTangents_m_flags;
};

struct hclStaticShadowBufferDefinition
{
	char pad00[0x24];
	unsigned int m_numTriangles;
	char pad28[0x20];
	unsigned __int64 m_staticPositions_m_data;
	unsigned int m_staticPositions_m_size;
	char pad54[0x4];
	unsigned __int64 m_staticNormals_m_data;
	unsigned int m_staticNormals_m_size;
	char pad64[0x4];
	unsigned __int64 m_staticTangents_m_data;
	unsigned int m_staticTangents_m_size;
	char pad74[0x4];
	unsigned __int64 m_staticBiTangents_m_data;
	unsigned int m_staticBiTangents_m_size;
	char pad84[0x4];
	unsigned __int64 m_triangleIndices_m_data;
};

extern void* hclStaticShadowBuffer_vftable[];
void hclBuffer_ctor();

hclStaticShadowBuffer* hclStaticShadowBuffer_ctor(hclStaticShadowBuffer* apThis, const hclStaticShadowBufferDefinition* bufferDefinition)
{
	hclBuffer_ctor();
	apThis->pVtable = hclStaticShadowBuffer_vftable;
	apThis->m_positions_m_numElements = bufferDefinition->m_staticPositions_m_size;
	unsigned __int64 u482 = bufferDefinition->m_staticPositions_m_data;
	apThis->m_positions_m_stride = 0x10;
	apThis->m_positions_m_bufferStart = u482;
	apThis->m_positions_m_flags = 1;
	apThis->m_normals_m_numElements = bufferDefinition->m_staticNormals_m_size;
	unsigned __int64 u582 = bufferDefinition->m_staticNormals_m_data;
	apThis->m_normals_m_stride = 0x10;
	apThis->m_normals_m_bufferStart = u582;
	apThis->m_normals_m_flags = 1;
	apThis->m_tangents_m_numElements = bufferDefinition->m_staticTangents_m_size;
	unsigned __int64 u682 = bufferDefinition->m_staticTangents_m_data;
	apThis->m_tangents_m_stride = 0x10;
	apThis->m_tangents_m_bufferStart = u682;
	apThis->m_tangents_m_flags = 1;
	apThis->m_biTangents_m_numElements = bufferDefinition->m_staticBiTangents_m_size;
	unsigned __int64 u782 = bufferDefinition->m_staticBiTangents_m_data;
	apThis->m_biTangents_m_stride = 0x10;
	apThis->m_biTangents_m_bufferStart = u782;
	apThis->m_biTangents_m_flags = 1;
	apThis->m_triangles_m_bufferStart = bufferDefinition->m_triangleIndices_m_data;
	apThis->m_triangles_m_stride = 6;
	apThis->m_triangles_m_numElements = bufferDefinition->m_numTriangles;
	apThis->m_triangles_m_use16BitsIndices = 1;
	return apThis;
}
}   // namespace ns_hclStaticShadowBuffer_ctor

// @f4 0x141fae340  Havok/cloth/cloth/buffer/staticshadow/hclStaticShadowBuffer.cpp:47
extern const char hclStaticShadowBuffer_vftable[];
void hclBuffer_dtor(DispatchObject* self);

void hclStaticShadowBuffer_dtor(DispatchObject* self)
{
    self->dispatch = hclStaticShadowBuffer_vftable;
    hclBuffer_dtor(self);
}

// @f4 0x141fae350  Havok/cloth/cloth/buffer/staticshadow/hclStaticShadowBuffer.h:22
namespace ns_hclStaticShadowBuffer_operator_delete {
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
void hclStaticShadowBuffer_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclStaticShadowBuffer_operator_delete

// @f4 0x141fae3a0
namespace ns_hclStaticShadowBuffer_scalar_deleting_dtor {
void hclStaticShadowBuffer_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclStaticShadowBuffer; REASONED destroys the object and conditionally releases its storage.
void* DeletehclStaticShadowBuffer(void* object, uint32_t flags) {
    hclStaticShadowBuffer_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 272 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclStaticShadowBuffer_scalar_deleting_dtor
