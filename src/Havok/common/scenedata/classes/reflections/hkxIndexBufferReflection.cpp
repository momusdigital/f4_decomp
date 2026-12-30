// Functions of Havok/common/scenedata/classes/reflections/hkxIndexBufferReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141a97740  Havok/common/scenedata/classes/reflections/hkxIndexBufferReflection.cpp:83
namespace ns_hkxIndexBuffer_staticClass {
extern unsigned char hkxIndexBufferClass[];

void* hkxIndexBuffer_staticClass()
{
    return hkxIndexBufferClass;
}
}   // namespace ns_hkxIndexBuffer_staticClass

// @f4 0x141a97750  Havok/common/scenedata/classes/reflections/hkxIndexBufferReflection.cpp:90
extern uint8_t hkxIndexBuffer_vftable;

void finishLoadedObjecthkxIndexBuffer(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxIndexBuffer_vftable;
    }
}

// @f4 0x141a97770  Havok/common/scenedata/classes/reflections/hkxIndexBufferReflection.cpp:96
namespace ns_cleanupLoadedObjecthkxIndexBuffer {
struct hkxIndexBuffer;

struct hkxIndexBuffer
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxIndexBuffer(hkxIndexBuffer* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxIndexBuffer

// @f4 0x141a97780  Havok/common/scenedata/classes/reflections/hkxIndexBufferReflection.cpp:100
namespace ns_getVtablehkxIndexBuffer {
extern unsigned char hkxIndexBuffer_vftable[];

void* getVtablehkxIndexBuffer()
{
    return hkxIndexBuffer_vftable;
}
}   // namespace ns_getVtablehkxIndexBuffer

// @f4 0x141a97790  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x141a97790  hkEnum<hkxIndexBuffer::IndexType,signed char>::hkEnum<hkxIndexBuffer::IndexType,signed char>()
struct hkEnum_hkxIndexBuffer_IndexType_signed_char_ctor
{
    hkEnum_hkxIndexBuffer_IndexType_signed_char_ctor();
};

hkEnum_hkxIndexBuffer_IndexType_signed_char_ctor::hkEnum_hkxIndexBuffer_IndexType_signed_char_ctor()
{
}

// @f4 0x141a977a0  Havok/common/scenedata/mesh/hkxIndexBuffer.h:30
namespace ns_hkxIndexBuffer_ctor {
struct hkxIndexBuffer;

struct hkxIndexBuffer
{
    void* m0; // +0x0
};

extern unsigned char hkxIndexBuffer_vftable[];

hkxIndexBuffer* hkxIndexBuffer_ctor(hkxIndexBuffer* apArg1)
{
    apArg1->m0 = hkxIndexBuffer_vftable;
    return apArg1;
}
}   // namespace ns_hkxIndexBuffer_ctor

// @f4 0x141a97860  Havok/common/scenedata/mesh/hkxIndexBuffer.h:26
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkxIndexBuffer_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141a978b0
namespace ns_hkxIndexBuffer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxIndexBuffer_dtor(void* self);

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
    hkxIndexBuffer_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkxIndexBuffer_scalar_deleting_dtor

// @f4 0x142ae9b00  Havok/common/scenedata/classes/reflections/hkxIndexBufferReflection.cpp:80
namespace ns_init_hkxIndexBufferClass {
extern unsigned char hkxIndexBufferEnums[];
extern unsigned char hkxIndexBufferClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxIndexBufferClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxIndexBufferClass()
{
    hkClass_ctor(hkxIndexBufferClass, "hkxIndexBuffer", hkReferencedObjectClass_2, 64, 0, 0, hkxIndexBufferEnums, 1, hkxIndexBufferClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace ns_init_hkxIndexBufferClass

// @f4 0x142ae9b70  Havok/common/scenedata/classes/reflections/hkxIndexBufferReflection.cpp:59
extern uint64_t hkxIndexBufferIndexTypeEnum;
extern uint64_t hkxIndexBufferClass_Members_0_m_enum;

void init_hkxIndexBufferClass_Members()
{
    hkxIndexBufferClass_Members_0_m_enum = hkxIndexBufferIndexTypeEnum;
}

// @f4 0x142ae9b80  Havok/common/scenedata/classes/reflections/hkxIndexBufferReflection.cpp:122
namespace ns_init_hkxIndexBufferTypeInfo {
extern const char* hkxIndexBufferTypeInfo;
extern const char* hkxIndexBufferTypeInfo_m_scopedName;
extern void* hkxIndexBufferTypeInfo_m_finishLoadedObjectFunction;
extern void* hkxIndexBufferTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkxIndexBufferTypeInfo_m_vtable;
extern unsigned __int64 hkxIndexBufferTypeInfo_m_size;
void* getVtablehkxIndexBuffer();
void finishLoadedObjecthkxIndexBuffer(void* apObject);
void cleanupLoadedObjecthkxIndexBuffer(void* apObject);

void init_hkxIndexBufferTypeInfo()
{
	void* pType = getVtablehkxIndexBuffer();
	hkxIndexBufferTypeInfo = "hkxIndexBuffer";
	hkxIndexBufferTypeInfo_m_scopedName = "!hkxIndexBuffer";
	hkxIndexBufferTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxIndexBuffer;
	hkxIndexBufferTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxIndexBuffer;
	hkxIndexBufferTypeInfo_m_vtable = pType;
	hkxIndexBufferTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkxIndexBufferTypeInfo
