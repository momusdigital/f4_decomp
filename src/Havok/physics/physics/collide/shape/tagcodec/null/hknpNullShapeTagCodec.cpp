// Functions of Havok/physics/physics/collide/shape/tagcodec/null/hknpNullShapeTagCodec in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"

// @f4 0x14176a6d0  Havok/physics/physics/collide/shape/tagcodec/null/hknpNullShapeTagCodec.cpp:14
namespace ns_hknpNullShapeTagCodec_ctor {
struct hknpNullShapeTagCodec;

struct hknpNullShapeTagCodec
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    unsigned char m_type; // +0x10
};

extern unsigned char hknpNullShapeTagCodec_vftable[];

hknpNullShapeTagCodec* hknpNullShapeTagCodec_ctor(hknpNullShapeTagCodec* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m_type = 0;
    apArg1->m0 = hknpNullShapeTagCodec_vftable;
    return apArg1;
}
}   // namespace ns_hknpNullShapeTagCodec_ctor

// @f4 0x14176a6f0  Havok/physics/physics/collide/shape/tagcodec/null/hknpNullShapeTagCodec.cpp:21
namespace ns_hknpNullShapeTagCodec_decode {
class hkBaseObject {
public:
    virtual void hknpNullShapeTagCodec_decode();
};

// src: PC_PDB_2019 0x14176a6f0
void hkBaseObject::hknpNullShapeTagCodec_decode() {}
}   // namespace ns_hknpNullShapeTagCodec_decode

// @f4 0x14176a700  Havok/common/base/types/hkBaseTypes.h:753
struct Obj { unsigned char f; Obj(int e); };
Obj::Obj(int e) { f = (unsigned char)e; }

// @f4 0x14176a710  Havok/physics/physics/collide/shape/tagcodec/hknpShapeTagCodec.h:44
namespace ns_hknpShapeTagCodec_ctor {
// src: PC_PDB_2019 0x14176a710 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


struct hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char
{
    hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char(uint8_t aunk00) : unk00(aunk00) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0x7];
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};
    hknpShapeTagCodec(hknpShapeTagCodec::Type);

    hkEnum_enum_hknpShapeTagCodec_Type_unsigned_char m_type;   // 10 hkEnum<enum hknpShapeTagCodec::Type,unsigned char>
};

hknpShapeTagCodec::hknpShapeTagCodec(hknpShapeTagCodec::Type type)
    : m_type((uint8_t)type)
{
}
}   // namespace ns_hknpShapeTagCodec_ctor

// @f4 0x14176a730
namespace ns_hknpNullShapeTagCodec_dtor {
struct hknpNullShapeTagCodec;

struct hknpNullShapeTagCodec
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpNullShapeTagCodec_dtor(hknpNullShapeTagCodec* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpNullShapeTagCodec_dtor

// @f4 0x14176a740
namespace ns_hknpShapeTagCodec_dtor {
struct hknpShapeTagCodec;

struct hknpShapeTagCodec
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpShapeTagCodec_dtor(hknpShapeTagCodec* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpShapeTagCodec_dtor

// @f4 0x14176a750  Havok/physics/physics/collide/shape/tagcodec/null/hknpNullShapeTagCodec.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpNullShapeTagCodec_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14176a7a0  Havok/physics/physics/collide/shape/tagcodec/hknpShapeTagCodec.h:41
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpShapeTagCodec_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x14176a7f0
namespace ns_hknpNullShapeTagCodec_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpNullShapeTagCodec_scalar_deleting_dtor

// @f4 0x14176a850
namespace ns_hknpShapeTagCodec_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpShapeTagCodec_scalar_deleting_dtor
