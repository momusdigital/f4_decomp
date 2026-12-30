// Functions of Havok/physics/physics/collide/broadphase/hknpBroadPhaseConfig in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include <stddef.h>
#include <stdint.h>
#include "shared/ConstructedObject.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"

// @f4 0x141769dc0  Havok/physics/physics/collide/broadphase/hknpBroadPhaseConfig.cpp:16
namespace ns_hknpBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag {
struct hknpBroadPhaseConfig;

struct hknpBroadPhaseConfig
{
    void* m0; // +0x0
};

extern unsigned char hknpBroadPhaseConfig_vftable[];

hknpBroadPhaseConfig* hknpBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(hknpBroadPhaseConfig* apArg1)
{
    apArg1->m0 = hknpBroadPhaseConfig_vftable;
    return apArg1;
}
}   // namespace ns_hknpBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag

// @f4 0x141769de0  Havok/physics/physics/collide/broadphase/hknpBroadPhaseConfig.cpp:27
namespace ns_hknpDefaultBroadPhaseConfig_ctor_hknpBroadPhaseConfig {
extern "C" {
extern uint8_t hknpDefaultBroadPhaseConfig_vftable[];
}

struct hknpBroadPhaseConfig
{
    struct Layer
    {
        uint32_t volatile m_collisionFilterInfo;
        uint8_t volatile m_enabled;
    };

    void* volatile vftable;
    uint32_t volatile m_memSizeAndFlags;
};

struct hknpDefaultBroadPhaseConfig : hknpBroadPhaseConfig
{
    Layer m_layers[4];

    hknpDefaultBroadPhaseConfig* hknpDefaultBroadPhaseConfig_ctor_hknpBroadPhaseConfig();
};

hknpDefaultBroadPhaseConfig* hknpDefaultBroadPhaseConfig::hknpDefaultBroadPhaseConfig_ctor_hknpBroadPhaseConfig()
{
    m_memSizeAndFlags = 0xffff0001u;
    vftable = hknpDefaultBroadPhaseConfig_vftable;
    m_layers[3].m_collisionFilterInfo = 1u;
    m_layers[3].m_enabled = (uint8_t)0;
    m_layers[0].m_collisionFilterInfo = 1u;
    m_layers[0].m_enabled = (uint8_t)1;
    m_layers[2].m_collisionFilterInfo = 1u;
    m_layers[2].m_enabled = (uint8_t)0;
    m_layers[1].m_collisionFilterInfo = 0u;
    hknpDefaultBroadPhaseConfig* result = this;
    m_layers[1].m_enabled = (uint8_t)1;
    return result;
}
}   // namespace ns_hknpDefaultBroadPhaseConfig_ctor_hknpBroadPhaseConfig

// @f4 0x141769e30  Havok/physics/physics/collide/broadphase/hknpBroadPhaseConfig.cpp:22
// Base constructor of the object.
void hknpBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object);

extern const char hknpDefaultBroadPhaseConfig_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(ConstructedObject* object)
{
    hknpBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(object);
    object->vtable = &hknpDefaultBroadPhaseConfig_vftable;
    return object;
}

// @f4 0x141769e60  Havok/physics/physics/collide/broadphase/hknpBroadPhaseConfig.cpp:42
// Fixed result: always reports four.
int hknpDefaultBroadPhaseConfig_getNumLayers()
{
    return 4;
}

// @f4 0x141769e70  Havok/physics/physics/collide/broadphase/hknpBroadPhaseConfig.cpp:47
uint64_t* hknpDefaultBroadPhaseConfig_getLayer(uint64_t* base, uint8_t index)
{
    return base + (uint64_t)index + 2;
}

// @f4 0x141769e90  Havok/physics/physics/collide/broadphase/hknpBroadPhaseConfig.cpp:54
struct TableEntry
{
    uint8_t unk00[0x40];
    uint32_t flags;
    uint8_t unk44[0x4c];
};

void hknpDefaultBroadPhaseConfig_getLayerIndices(void* context, const uint32_t* indices, int32_t count, const TableEntry* table, uint8_t* output)
{
    for (int64_t i = 0; i < count; ++i)
    {
        uint32_t index = *indices;
        uint32_t flags = table[index].flags;
        if (flags & 0x100)
            *output = 1;
        else if (flags & 8)
            *output = 0;
        else
            *output = static_cast<uint8_t>((flags & 1) | 2);
        ++indices;
        ++output;
    }
}

// @f4 0x141769ee0
// src: PC_PDB_2019 0x141769ee0  hknpBroadPhaseConfig::Layer::Layer()
struct hknpBroadPhaseConfig_Layer_ctor
{
    hknpBroadPhaseConfig_Layer_ctor();
};

hknpBroadPhaseConfig_Layer_ctor::hknpBroadPhaseConfig_Layer_ctor()
{
}

// @f4 0x141769ef0  Havok/physics/physics/collide/broadphase/hknpBroadPhaseConfig.h:44
namespace ns_hknpBroadPhaseConfig_ctor {
struct hknpBroadPhaseConfig;

struct hknpBroadPhaseConfig
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
};

extern unsigned char hknpBroadPhaseConfig_vftable[];

hknpBroadPhaseConfig* hknpBroadPhaseConfig_ctor(hknpBroadPhaseConfig* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hknpBroadPhaseConfig_vftable;
    return apArg1;
}
}   // namespace ns_hknpBroadPhaseConfig_ctor

// @f4 0x141769f10  Havok/physics/physics/collide/broadphase/hknpBroadPhaseConfig.h:50
namespace ns_hknpBroadPhaseConfig_dtor {
struct hknpBroadPhaseConfig;

struct hknpBroadPhaseConfig
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpBroadPhaseConfig_dtor(hknpBroadPhaseConfig* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpBroadPhaseConfig_dtor

// @f4 0x141769f20
namespace ns_hknpDefaultBroadPhaseConfig_dtor {
struct hknpDefaultBroadPhaseConfig;

struct hknpDefaultBroadPhaseConfig
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpDefaultBroadPhaseConfig_dtor(hknpDefaultBroadPhaseConfig* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpDefaultBroadPhaseConfig_dtor

// @f4 0x141769f30  Havok/physics/physics/collide/broadphase/hknpBroadPhaseConfig.h:40
namespace ns_hknpBroadPhaseConfig_operator_delete {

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

class hknpBroadPhaseConfig : public hkReferencedObject
{
public:
	static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141769f30
void hknpBroadPhaseConfig::operator delete(void* p, size_t nbytes)
{
	hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
	const int numBytes = (b->m_memSizeAndFlags == 0xFFFF) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags;
	hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	router->heap->blockFree(p, numBytes);
}
}   // namespace ns_hknpBroadPhaseConfig_operator_delete

// @f4 0x141769f80  Havok/physics/physics/collide/broadphase/hknpBroadPhaseConfig.h:95
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpDefaultBroadPhaseConfig_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141769fd0
namespace ns_hknpBroadPhaseConfig_scalar_deleting_dtor {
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
}   // namespace ns_hknpBroadPhaseConfig_scalar_deleting_dtor

// @f4 0x14176a030
namespace ns_hknpDefaultBroadPhaseConfig_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpDefaultBroadPhaseConfig_scalar_deleting_dtor
