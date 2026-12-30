// Functions of Scaleform/render/d3d1x/D3D1x_MeshCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <d3d11.h>
#include <string.h>

// @f4 0x142336960  Scaleform/render/Render_MeshCache.h:697
namespace ns_Scaleform_Render_MeshCache_fillMaskEraseVertexBuffer {
namespace Scaleform { namespace Render {

struct VertexXY16fAlpha
{
    float x, y;
    unsigned char Alpha[4];
};

class MeshCache
{
protected:
    template <class VertexType>
    static void fillMaskEraseVertexBuffer(VertexType* pbuffer, unsigned int count);
};

// src: PC_PDB_2019 0x142336960
template <class VertexType>
void MeshCache::fillMaskEraseVertexBuffer(VertexType* pbuffer, unsigned int count)
{
    for (unsigned int i = 0; i < count; i++)
    {
        for (unsigned char j = 0; j < 6; j++)
        {
            VertexType& v = pbuffer[i * 6 + j];
            v.Alpha[0] = (unsigned char)i;
            v.Alpha[1] = (unsigned char)i;
            v.Alpha[2] = (unsigned char)i;
            v.Alpha[3] = (unsigned char)i;
        }
        unsigned int base = i * 6;
        pbuffer[base].x = 0; pbuffer[base].y = 1;
        pbuffer[base + 1].x = 0; pbuffer[base + 1].y = 0;
        pbuffer[base + 2].x = 1; pbuffer[base + 2].y = 0;
        pbuffer[base + 3].x = 0; pbuffer[base + 3].y = 1;
        pbuffer[base + 4].x = 1; pbuffer[base + 4].y = 0;
        pbuffer[base + 5].x = 1; pbuffer[base + 5].y = 1;
    }
}

template void MeshCache::fillMaskEraseVertexBuffer<VertexXY16fAlpha>(VertexXY16fAlpha*, unsigned int);

}}
}   // namespace ns_Scaleform_Render_MeshCache_fillMaskEraseVertexBuffer

// @f4 0x142336b20  Scaleform/render/d3d1x/D3D1x_MeshCache.h:243
namespace ns_Scaleform_Render_D3D1x_MeshBufferSetImpl_ctor_IndexBuffer {
struct AllocAddr
{
    void* source;
    uint64_t offset;
    uint64_t limit;
};

AllocAddr* Scaleform_AllocAddr_ctor(AllocAddr* state, void* source);
extern const void* Scaleform_Render_D3D1x_MeshBufferSet_vftable[];
extern const void* Scaleform_Render_D3D1x_MeshBufferSetImpl_vftable_IndexBuffer[];

struct BufferedStream
{
    const void* const* vtable;
    void* buffer;
    uint64_t position;
    uint64_t size;
    AllocAddr stream;
    void* owner;
    void* pendingBuffer;

    BufferedStream* Scaleform_Render_D3D1x_MeshBufferSetImpl_ctor_IndexBuffer(void* source, void* streamOwner);
};

BufferedStream* BufferedStream::Scaleform_Render_D3D1x_MeshBufferSetImpl_ctor_IndexBuffer(void* pheap, void* granularity)
{
    vtable = Scaleform_Render_D3D1x_MeshBufferSet_vftable;
    buffer = 0;
    position = 0;
    size = 0;
    Scaleform_AllocAddr_ctor(&stream, pheap);
    owner = granularity;
    vtable = Scaleform_Render_D3D1x_MeshBufferSetImpl_vftable_IndexBuffer;
    pendingBuffer = 0;
    return this;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferSetImpl_ctor_IndexBuffer

// @f4 0x142336b80  Scaleform/render/d3d1x/D3D1x_MeshCache.h:243
namespace ns_Scaleform_Render_D3D1x_MeshBufferSetImpl_ctor_VertexBuffer {
struct Object;

struct Member20_Object
{
	char data[0x18];
};

struct Object
{
	char* p0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	Member20_Object k20;
	unsigned __int64 u38;
	unsigned __int64 u40;
};

extern char Scaleform_Render_D3D1x_MeshBufferSet_vftable[];
extern char Scaleform_Render_D3D1x_MeshBufferSetImpl_vftable_VertexBuffer[];
void Scaleform_AllocAddr_ctor(void*);

Object* Scaleform_Render_D3D1x_MeshBufferSetImpl_ctor_VertexBuffer(Object* apThis, void*, unsigned __int64 granularity)
{
	apThis->p0 = Scaleform_Render_D3D1x_MeshBufferSet_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	Scaleform_AllocAddr_ctor(&apThis->k20);
	apThis->u38 = granularity;
	apThis->p0 = Scaleform_Render_D3D1x_MeshBufferSetImpl_vftable_VertexBuffer;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferSetImpl_ctor_VertexBuffer

// @f4 0x142336cb0  Scaleform/render/d3d1x/D3D1x_MeshCache.h:174
namespace ns_Scaleform_Render_D3D1x_MeshBufferSet_ctor {
struct Object;

struct Member20_Object
{
	char data[0x18];
};

struct Object
{
	char* p0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
	Member20_Object k20;
	unsigned __int64 u38;
	unsigned __int64 u40;
};

extern char Scaleform_Render_D3D1x_MeshBufferSet_vftable[];
void Scaleform_AllocAddr_ctor(void*);

Object* Scaleform_Render_D3D1x_MeshBufferSet_ctor(Object* apThis, void*, unsigned __int64 granularity)
{
	apThis->p0 = Scaleform_Render_D3D1x_MeshBufferSet_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	Scaleform_AllocAddr_ctor(&apThis->k20);
	apThis->u38 = granularity;
	apThis->u40 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferSet_ctor

// @f4 0x1423370b0
namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_dtor_IndexBuffer {
struct Vtable {
    void* pad00;
    void* pad08;
    void (*method)(void* self);
};

struct Object {
    const Vtable* vtable;
    char unk08[0x38];
    void* unk40;
};

extern const char Scaleform_Render_MeshBuffer_vftable;

void Scaleform_Render_D3D1x_MeshBufferImpl_dtor_IndexBuffer(Object* self)
{
    if (self->unk40 != 0) {
        Vtable* vt = *(Vtable**)self->unk40;
        vt->method(self->unk40);
    }

    self->vtable = (const Vtable*)&Scaleform_Render_MeshBuffer_vftable;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_dtor_IndexBuffer

// @f4 0x1423370e0
namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_dtor_VertexBuffer {
struct Vtable {
    void* pad00;
    void* pad08;
    void (*method)(void* self);
};

struct Object {
    const Vtable* vtable;
    char unk08[0x38];
    void* unk40;
};

extern const char Scaleform_Render_MeshBuffer_vftable;

void Scaleform_Render_D3D1x_MeshBufferImpl_dtor_VertexBuffer(Object* self)
{
    if (self->unk40 != 0) {
        Vtable* vt = *(Vtable**)self->unk40;
        vt->method(self->unk40);
    }

    self->vtable = (const Vtable*)&Scaleform_Render_MeshBuffer_vftable;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_dtor_VertexBuffer

// @f4 0x142337110
extern "C" void Scaleform_AllocAddr_dtor(void* self);
extern "C" void* Scaleform_Render_D3D1x_MeshBufferSet_vftable;
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_Render_D3D1x_MeshBufferSetImpl_dtor_IndexBuffer(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &Scaleform_Render_D3D1x_MeshBufferSet_vftable;
    Scaleform_AllocAddr_dtor(p + 0x20);
    void* obj = Scaleform_Memory_pGlobalHeap;
    void** vtable = *reinterpret_cast<void***>(obj);
    void* arg = *reinterpret_cast<void**>(p + 8);
    reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(obj, arg);
}

// @f4 0x142337150
namespace ns_Scaleform_Render_D3D1x_MeshBufferSetImpl_dtor_VertexBuffer {
// The global service that owns the registered payloads. Its vtable slot at
// 0x60 removes one payload; the remaining slots belong to other operations.
struct MemoryHeap {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slotA() = 0;
    virtual void slotB() = 0;
    virtual void unregister(void* payload) = 0;
};

// A registered entry: a vptr-like header, the payload handed to the service,
// and a trailing sub-object released before the entry is unregistered.
struct Entry {
    unsigned char* header;
    void* payload;
    unsigned char reserved[0x10];
    unsigned char subObject[0x20];
};

extern "C" {
extern unsigned char Scaleform_Render_D3D1x_MeshBufferSet_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_AllocAddr_dtor(void* object);
}

void Scaleform_Render_D3D1x_MeshBufferSetImpl_dtor_VertexBuffer(Entry* entry)
{
    entry->header = Scaleform_Render_D3D1x_MeshBufferSet_vftable;
    Scaleform_AllocAddr_dtor(entry->subObject);
    Scaleform_Memory_pGlobalHeap->unregister(entry->payload);
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferSetImpl_dtor_VertexBuffer

// @f4 0x1423371b0
namespace ns_Scaleform_Render_D3D1x_IndexBuffer_dtor {
struct Vtable {
    void* pad00;
    void* pad08;
    void (*method)(void* self);
};

struct IndexBuffer {
    const Vtable* vtable;
    char unk08[0x38];
    void* unk40;
};

extern const char Scaleform_Render_MeshBuffer_vftable;

void Scaleform_Render_D3D1x_IndexBuffer_dtor(IndexBuffer* self)
{
    if (self->unk40 != 0) {
        Vtable* vt = *(Vtable**)self->unk40;
        vt->method(self->unk40);
    }

    self->vtable = (const Vtable*)&Scaleform_Render_MeshBuffer_vftable;
}
}   // namespace ns_Scaleform_Render_D3D1x_IndexBuffer_dtor

// @f4 0x142337200  Scaleform/render/d3d1x/D3D1x_MeshCache.h:177
extern "C" void Scaleform_AllocAddr_dtor(void* self);
extern "C" void* Scaleform_Render_D3D1x_MeshBufferSet_vftable;
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_Render_D3D1x_MeshBufferSet_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<void**>(p) = &Scaleform_Render_D3D1x_MeshBufferSet_vftable;
    Scaleform_AllocAddr_dtor(p + 0x20);
    void* obj = Scaleform_Memory_pGlobalHeap;
    void** vtable = *reinterpret_cast<void***>(obj);
    void* arg = *reinterpret_cast<void**>(p + 8);
    reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(obj, arg);
}

// @f4 0x142337240  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:58
namespace ns_Scaleform_Render_D3D1x_MeshCache_dtor {
struct MeshCache;
class ID3D11Buffer;
class MemoryHeap;
class ID3D11DeviceContext;
class ID3D11Device;

struct AllocAddr
{
	char data[0x28];
};

struct Member1b8_Object
{
	char data[0x60];
};

struct MeshCache
{
	char* p0;
	char* p8;
	char pad10[0x90];
	ID3D11Device* pa0;
	ID3D11DeviceContext* pa8;
	char padb0[0xa0];
	char* p150;
	unsigned __int64 u158;
	char pad160[0x10];
	AllocAddr k170;
	char* p198;
	unsigned __int64 u1a0;
	char pad1a8[0x10];
	Member1b8_Object k1b8;
	ID3D11Buffer* p218;
};

class ID3D11Buffer
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(unsigned __int64);
};

class ID3D11DeviceContext
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

class ID3D11Device
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
};

extern char Scaleform_Render_D3D1x_MeshCache_vftable_CacheBase[];
extern char Scaleform_Render_D3D1x_MeshCache_vftable_MeshCacheConfig[];
extern char Scaleform_Render_D3D1x_MeshBufferSet_vftable[];
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_Render_D3D1x_MeshCache_Reset();
void Scaleform_AllocAddr_dtor(void*);
void Scaleform_Render_MeshCache_dtor(MeshCache*);

void Scaleform_Render_D3D1x_MeshCache_dtor(MeshCache* apThis)
{
	apThis->p0 = Scaleform_Render_D3D1x_MeshCache_vftable_CacheBase;
	apThis->p8 = Scaleform_Render_D3D1x_MeshCache_vftable_MeshCacheConfig;
	Scaleform_Render_D3D1x_MeshCache_Reset();
	ID3D11Buffer* p2182 = apThis->p218;
	if (p2182)
	{
	p2182->Release();
	}
	apThis->p198 = Scaleform_Render_D3D1x_MeshBufferSet_vftable;
	Scaleform_AllocAddr_dtor(&apThis->k1b8);
	Scaleform_Memory_pGlobalHeap->V12(apThis->u1a0);
	apThis->p150 = Scaleform_Render_D3D1x_MeshBufferSet_vftable;
	Scaleform_AllocAddr_dtor(&apThis->k170);
	Scaleform_Memory_pGlobalHeap->V12(apThis->u158);
	ID3D11DeviceContext* pa82 = apThis->pa8;
	if (pa82)
	{
	pa82->Release();
	}
	ID3D11Device* pa02 = apThis->pa0;
	if (pa02)
	{
	pa02->Release();
	}
	Scaleform_Render_MeshCache_dtor(apThis);
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_dtor

// @f4 0x142337320
namespace ns_Scaleform_Render_D3D1x_VertexBuffer_dtor {
struct Vtable {
    void* pad00;
    void* pad08;
    void (*method)(void* self);
};

struct VertexBuffer {
    const Vtable* vtable;
    char unk08[0x38];
    void* unk40;
};

extern const char Scaleform_Render_MeshBuffer_vftable;

void Scaleform_Render_D3D1x_VertexBuffer_dtor(VertexBuffer* self)
{
    if (self->unk40 != 0) {
        Vtable* vt = *(Vtable**)self->unk40;
        vt->method(self->unk40);
    }

    self->vtable = (const Vtable*)&Scaleform_Render_MeshBuffer_vftable;
}
}   // namespace ns_Scaleform_Render_D3D1x_VertexBuffer_dtor

// @f4 0x1423373c0
namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_scalar_deleting_dtor_IndexBuffer {
// The class's vtable, installed by the deleting destructor.  src: reasoned name
extern "C" uint8_t Scaleform_Render_MeshBuffer_vftable[];

// The allocation manager singleton that frees the object.  src: reasoned name
extern "C" uint8_t* Scaleform_Memory_pGlobalHeap;

// The manager whose twelfth virtual slot frees a block.  src: reasoned name
class MemoryHeap {
public:
    virtual void unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown48();
    virtual void unknown50();
    virtual void Realloc();
    virtual void Free(void* object);  // 0x60
};

// The reference-counted object owning the payload at 0x40.  src: reasoned name
class IUnknown {
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();  // 0x10
};

// The destroyed object: the vtable, padding and the owned payload pointer.  src: reasoned name
struct DestructedObject {
    void* vtable;        // 0x00
    uint8_t pad08[0x38];
    IUnknown* payload;  // 0x40
};

// Tears the object down, releases its payload and frees it when the delete flag is set.
// src: reasoned name
void* DestructedObject_Delete(DestructedObject* self, uint32_t flags)
{
    if (self->payload != NULL)
        self->payload->Release();

    *(void**)self = Scaleform_Render_MeshBuffer_vftable;

    if (flags & 1)
        ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Free(self);

    return self;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_scalar_deleting_dtor_IndexBuffer

// @f4 0x142337410
namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_scalar_deleting_dtor_VertexBuffer {
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_Render_MeshBuffer_vftable;

struct Scaleform_Render_D3D1x_MeshBufferImpl_scalar_deleting_dtor_IndexBuffer_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" Scaleform_Render_D3D1x_MeshBufferImpl_scalar_deleting_dtor_IndexBuffer_Struct* Scaleform_Render_D3D1x_MeshBufferImpl_scalar_deleting_dtor_VertexBuffer(Scaleform_Render_D3D1x_MeshBufferImpl_scalar_deleting_dtor_IndexBuffer_Struct* self, uint32_t flags)
{
    void* obj = self->unk40;
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*FUN_VTBL_10)(void*);
        reinterpret_cast<FUN_VTBL_10>(vtbl[2])(obj);
    }
    self->vtable = &Scaleform_Render_MeshBuffer_vftable;
    if ((flags & 1) != 0) {
        void** mgr = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
        typedef void (*FUN_VTBL_60)(void*, void*);
        reinterpret_cast<FUN_VTBL_60>(mgr[0xc])(Scaleform_Memory_pGlobalHeap, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_scalar_deleting_dtor_VertexBuffer

// @f4 0x142337460
namespace ns_Scaleform_Render_D3D1x_MeshBufferSetImpl_scalar_deleting_dtor_IndexBuffer {
// The class's vtable, whose deleting-destructor slot is installed here.  src: reasoned name
extern "C" uint8_t Scaleform_Render_D3D1x_MeshBufferSet_vftable[];

// Destroys the sub-object embedded at 0x20.  src: reasoned name
extern "C" void Scaleform_AllocAddr_dtor(void* member);

// The allocation manager singleton that tracks the object's payload.  src: reasoned name
extern "C" uint8_t* Scaleform_Memory_pGlobalHeap;

// Releases memory through the game's aligned allocator.  src: shared symbol map
void FreeDefaultAlignedAllocation(void* memory);

// The manager whose twelfth virtual slot detaches a tracked payload.  src: reasoned name
class MemoryHeap {
public:
    virtual void unknown00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown48();
    virtual void unknown50();
    virtual void Realloc();
    virtual void Detach(void* payload);  // 0x60
};

// The destroyed object: the vtable, the tracked payload at 0x08 and a sub-object at 0x20.  src: reasoned name
struct TrackedObject {
    void* vtable;       // 0x00
    void* payload;      // 0x08
    char pad10[0x10];   // 0x10
    char subObject[1];  // 0x20
};

// Tears the object down, detaches its payload and frees it when the delete flag is set.  src: reasoned name
void* TrackedObject_ScalarDelete(TrackedObject* self, uint32_t flags)
{
    *(void**)self = Scaleform_Render_D3D1x_MeshBufferSet_vftable;
    Scaleform_AllocAddr_dtor(self->subObject);

    ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Detach(self->payload);

    if (flags & 1)
        FreeDefaultAlignedAllocation(self);

    return self;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferSetImpl_scalar_deleting_dtor_IndexBuffer

// @f4 0x1423374b0
namespace ns_Scaleform_Render_D3D1x_MeshBufferSetImpl_scalar_deleting_dtor_VertexBuffer {
// The class's vtable, whose deleting-destructor slot is installed here.  src: reasoned name
extern "C" uint8_t Scaleform_Render_D3D1x_MeshBufferSet_vftable[];

// Destroys the sub-object embedded at 0x20.  src: reasoned name
extern "C" void Scaleform_AllocAddr_dtor(void* member);

// The allocation manager singleton that tracks the object's payload.  src: reasoned name
extern "C" uint8_t* Scaleform_Memory_pGlobalHeap;

// Releases memory through the game's aligned allocator.  src: shared symbol map
void FreeDefaultAlignedAllocation(void* memory);

// The manager whose twelfth virtual slot detaches a tracked payload.  src: reasoned name
class MemoryHeap {
public:
    virtual void unknown00();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void unknown30();
    virtual void unknown38();
    virtual void unknown40();
    virtual void unknown48();
    virtual void unknown50();
    virtual void unknown58();
    virtual void Detach(void* payload);  // 0x60
};

// The destroyed object: the vtable, the tracked payload at 0x08 and a sub-object at 0x20.  src: reasoned name
struct TrackedObject {
    void* vtable;       // 0x00
    void* payload;      // 0x08
    char pad10[0x10];   // 0x10
    char subObject[1];  // 0x20
};

// Tears the object down, detaches its payload and frees it when the delete flag is set.  src: reasoned name
void* TrackedObject_Delete(TrackedObject* self, uint32_t flags)
{
    *(void**)self = Scaleform_Render_D3D1x_MeshBufferSet_vftable;
    Scaleform_AllocAddr_dtor(self->subObject);

    ((MemoryHeap*)Scaleform_Memory_pGlobalHeap)->Detach(self->payload);

    if (flags & 1)
        FreeDefaultAlignedAllocation(self);

    return self;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferSetImpl_scalar_deleting_dtor_VertexBuffer

// @f4 0x142337500
namespace ns_Scaleform_Render_D3D1x_IndexBuffer_scalar_deleting_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_Render_MeshBuffer_vftable;

struct IndexBuffer
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" IndexBuffer* Scaleform_Render_D3D1x_IndexBuffer_scalar_deleting_dtor(IndexBuffer* self, uint32_t flags)
{
    void* obj = self->unk40;
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*FUN_VTBL_10)(void*);
        reinterpret_cast<FUN_VTBL_10>(vtbl[2])(obj);
    }
    self->vtable = &Scaleform_Render_MeshBuffer_vftable;
    if ((flags & 1) != 0) {
        void** mgr = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
        typedef void (*FUN_VTBL_60)(void*, void*);
        reinterpret_cast<FUN_VTBL_60>(mgr[0xc])(Scaleform_Memory_pGlobalHeap, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_D3D1x_IndexBuffer_scalar_deleting_dtor

// @f4 0x142337550
extern "C" void* Scaleform_Render_MeshBuffer_vftable;
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void* Scaleform_Render_D3D1x_MeshBuffer_scalar_deleting_dtor(void* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = &Scaleform_Render_MeshBuffer_vftable;
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtable = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(mgr, self);
    }
    return self;
}

// @f4 0x142337590
extern "C" void* Scaleform_Render_MeshBuffer_vftable;
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void* Scaleform_Render_MeshBuffer_scalar_deleting_dtor(void* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = &Scaleform_Render_MeshBuffer_vftable;
    if (flags & 1) {
        void* mgr = Scaleform_Memory_pGlobalHeap;
        void** vtable = *reinterpret_cast<void***>(mgr);
        reinterpret_cast<void(*)(void*, void*)>(vtable[0xC])(mgr, self);
    }
    return self;
}

// @f4 0x1423375d0
namespace ns_Scaleform_Render_D3D1x_MeshBufferSet_scalar_deleting_dtor {
extern "C" void* Scaleform_Render_D3D1x_MeshBufferSet_vftable;
extern "C" void Scaleform_AllocAddr_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct MeshBufferSet {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];
    void* unk20;
};

extern "C" MeshBufferSet* Scaleform_Render_D3D1x_MeshBufferSet_scalar_deleting_dtor(MeshBufferSet* self, uint32_t flags)
{
    self->vtable = &Scaleform_Render_D3D1x_MeshBufferSet_vftable;
    Scaleform_AllocAddr_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    void* obj = Scaleform_Memory_pGlobalHeap;
    void* arg = self->unk08;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(obj, arg);
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferSet_scalar_deleting_dtor

// @f4 0x142337620
void Scaleform_Render_D3D1x_MeshCache_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* Scaleform_Render_D3D1x_MeshCache_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_Render_D3D1x_MeshCache_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}

// @f4 0x142337650
namespace ns_Scaleform_Render_D3D1x_VertexBuffer_scalar_deleting_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_Render_MeshBuffer_vftable;

struct VertexBuffer
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" VertexBuffer* Scaleform_Render_D3D1x_VertexBuffer_scalar_deleting_dtor(VertexBuffer* self, uint32_t flags)
{
    void* obj = self->unk40;
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void (*FUN_VTBL_10)(void*);
        reinterpret_cast<FUN_VTBL_10>(vtbl[2])(obj);
    }
    self->vtable = &Scaleform_Render_MeshBuffer_vftable;
    if ((flags & 1) != 0) {
        void** mgr = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
        typedef void (*FUN_VTBL_60)(void*, void*);
        reinterpret_cast<FUN_VTBL_60>(mgr[0xc])(Scaleform_Memory_pGlobalHeap, self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_D3D1x_VertexBuffer_scalar_deleting_dtor

// @f4 0x1423376b0  Scaleform/render/d3d1x/D3D1x_MeshCache.h:219
uint64_t Scaleform_AllocAddr_Alloc(uint64_t, uint64_t);

uint8_t Scaleform_Render_D3D1x_MeshBufferSet_Alloc(uint64_t self, uint64_t size, uint64_t pbuffer, uint64_t poffset)
{
    const uint64_t callResult1 = Scaleform_AllocAddr_Alloc((self + 0x20), ((size + 15) >> 4));
    if (!(callResult1 != 0xffffffffffffffffULL)) {
        return 0;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + ((callResult1 >> 0x18) * 8));
    *reinterpret_cast<uint64_t*>(pbuffer) = value3;
    *reinterpret_cast<uint64_t*>(poffset) = (static_cast<uint64_t>((static_cast<uint32_t>(callResult1) & 0xffffff)) << 4);
    return 1;
}

// @f4 0x142337730  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:646
namespace ns_Scaleform_Render_D3D1x_MeshCache_AllocCacheItem {
// src: PC_PDB_2019 0x142337730 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enum and member names of the stand-in types; layouts, vtable slot order)
// Written after the Scaleform GFx 4.3 source (MeshCache::AllocCacheItem and allocBuffer), in our own words.
struct ID3D11Device;
struct ID3D11DeviceContext;

namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (class: the allocator of address ranges; only the release is used)
    class AllocAddr
    {
    public:
        unsigned __int64 Alloc(unsigned __int64 size);
        unsigned __int64 Free(unsigned __int64 addr, unsigned __int64 size);

        unsigned char unknownField000[0x18];
    };

    // src: PDB 1.10.155 (the intrusive list of the library: nodes carry their own links)
    template <class NodeT>
    struct ListNode
    {
        NodeT* pPrev;
        NodeT* pNext;
    };

    template <class NodeT>
    struct List
    {
        NodeT* GetNull() { return static_cast<NodeT*>(&Root); }
        NodeT* GetFirst() { return Root.pNext; }
        bool IsNull(const NodeT* pnode) { return pnode == GetNull(); }

        void PushBack(NodeT* pnode)
        {
            pnode->pPrev = Root.pPrev;
            pnode->pNext = GetNull();
            Root.pPrev->pNext = pnode;
            Root.pPrev = pnode;
        }

        ListNode<NodeT> Root;
    };

    namespace Render
    {
        class MeshBase;

        struct VertexFormat
        {
            unsigned Size;
            void* pElements;
            void* pSysFormat;
        };

        // src: PDB 1.10.155 (enum)
        enum FenceType
        {
            FenceType_Vertex = 0,
            FenceType_Fragment = 1
        };

        // src: PDB 1.10.155 (class; the two members of the fence this code calls)
        class FenceImpl
        {
        public:
            bool IsPending(FenceType waitType) const;
            void WaitFence(FenceType waitType) const;

            unsigned char unknownField000[0x20];
        };

        // src: PDB 1.10.155 (class)
        class Fence
        {
        public:
            bool IsPending(FenceType waitType) const { return (HasData && Data) ? Data->IsPending(waitType) : false; }
            void WaitFence(FenceType waitType) const
            {
                if (HasData && Data)
                    Data->WaitFence(waitType);
            }

            FenceImpl* Data;                            // +0x0
            unsigned short RefCount;                    // +0x8
            unsigned char HasData;                      // +0xa
        };

        // src: PDB 1.10.155 (enum)
        enum MeshCacheListType
        {
            MCL_Uncached = 0,
            MCL_InFlight = 1,
            MCL_ThisFrame = 2,
            MCL_PrevFrame = 3,
            MCL_LRUTail = 4,
            MCL_PendingFree = 5,
            MCL_ItemCount = 6
        };

        // src: PDB 1.10.155 (class; the batch of cache items stays in the library)
        class MeshCacheItem : public ListNode<MeshCacheItem>
        {
        public:
            // src: PDB 1.10.155 (enum)
            enum MeshType
            {
                Mesh_Regular = 0,
                Mesh_Complex = 1,
                Mesh_Destroyed = 2
            };

            // src: PDB 1.10.155 (struct)
            struct MeshBaseContent
            {
                void* pData;
                unsigned __int64 Size;
                unsigned __int64 StrideSize;
                unsigned HashKey;
            };

            unsigned char unknownField010[0x40];
            Fence* GPUFence;                            // +0x50
        };

        // src: PDB 1.10.155 (class: the lists of cache items)
        class MeshCacheListSet
        {
        public:
            // src: PDB 1.10.155 (struct)
            struct ListSlot : public List<MeshCacheItem>
            {
                unsigned __int64 Size;
            };

            bool EvictPendingFree(AllocAddr& a, bool force = false);
            bool EvictLRU(ListSlot& list, AllocAddr& a, unsigned __int64 size);
            bool EvictLRUTillLimit(ListSlot& list, AllocAddr& a, unsigned __int64 size, unsigned __int64 limit);

            ListSlot& GetSlot(MeshCacheListType type) { return Slots[type]; }

            void* pCache;                               // +0x0
            ListSlot Slots[MCL_ItemCount];              // +0x8
        };

        // src: PDB 1.10.155 (class: a buffer of the cache; the links and the allocation type are the library's)
        class MeshBuffer : public ListNode<MeshBuffer>
        {
        public:
            // src: PDB 1.10.155 (enum)
            enum AllocType
            {
                AT_None = 0,
                AT_Reserve = 1,
                AT_Chunk = 2,
                AT_Direct = 3
            };

            virtual ~MeshBuffer();

            unsigned Arena;                             // +0x18
            AllocType Type;                             // +0x1c
            unsigned __int64 Size;                      // +0x20
            void* pData;                                // +0x28
        };

        // src: PDB 1.10.155 (struct: the limits the cache runs with)
        struct MeshCacheParams
        {
            unsigned __int64 MemReserve;
            unsigned __int64 MemLimit;
            unsigned __int64 MemGranularity;
            unsigned __int64 LRUTailSize;
            unsigned __int64 StagingBufferSize;
            unsigned __int64 VBLockEvictSizeLimit;
            unsigned MaxBatchInstances;
            unsigned InstancingThreshold;
            unsigned NoBatchVerticesSizeThreshold;
            unsigned MaxVerticesSizeInBatch;
            unsigned MaxIndicesInBatch;
        };

        namespace D3D1x
        {
            class VertexBuffer;
            class IndexBuffer;
            class MeshBuffer;

            // src: PDB 1.10.155 (struct: the singly linked list of buffers locked this frame)
            struct LockList
            {
                inline void Add(MeshBuffer* pbuffer);

                MeshBuffer* pFirst;
            };

            // src: PDB 1.10.155 (class: a mappable vertex or index buffer; the slots are named by offset except the lock)
            class MeshBuffer : public Render::MeshBuffer
            {
            public:
                virtual bool unknown008(void* pdevice);
                virtual bool DoLock(ID3D11DeviceContext* pcontext) = 0;

                unsigned char* Lock(LockList& list, ID3D11DeviceContext* pcontext)
                {
                    if (!pData)
                    {
                        if (!DoLock(pcontext))
                            return 0;
                        list.Add(this);
                    }
                    return (unsigned char*)pData;
                }

                unsigned __int64 Index;                 // +0x30
                MeshBuffer* pNextLock;                  // +0x38
            };

            void LockList::Add(MeshBuffer* pbuffer)
            {
                pbuffer->pNextLock = pFirst;
                pFirst = pbuffer;
            }

            // src: PDB 1.10.155 (class: the cache item of this renderer)
            class MeshCacheItem : public Render::MeshCacheItem
            {
            public:
                static MeshCacheItem* Create(MeshType type, MeshCacheListSet* plist, MeshBaseContent& content,
                                             VertexBuffer* pvb, IndexBuffer* pib, unsigned __int64 vbOffset,
                                             unsigned __int64 vbSize, unsigned vertexCount, unsigned __int64 ibOffset,
                                             unsigned __int64 ibSize, unsigned indexCount);
            };

            // src: PDB 1.10.155 (class: a set of buffers with one address allocator)
            class MeshBufferSet
            {
            public:
                virtual ~MeshBufferSet();
                virtual MeshBuffer* CreateBuffer(unsigned __int64 size, Render::MeshBuffer::AllocType type,
                                                 unsigned arena, MemoryHeap* pheap, ID3D11Device* pdevice);

                bool Alloc(unsigned __int64 size, MeshBuffer** pbuffer, unsigned __int64* poffset);

                // src: PDB 1.10.155 (static: bytes to allocator units of 16 bytes)
                static unsigned __int64 SizeToAllocatorUnit(unsigned __int64 size) { return (size + 15) >> 4; }

                MeshBuffer** pBufferData;               // +0x8 (the data pointer of the buffer array)
                unsigned char unknownField010[0x10];
                AllocAddr Allocator;                    // +0x20
                unsigned __int64 Granularity;           // +0x38
                unsigned __int64 TotalSize;             // +0x40
            };
        }

        // src: PDB 1.10.155 (class; the virtual slots not called here are named by offset)
        class MeshCache
        {
        public:
            // src: PDB 1.10.155 (enum)
            enum AllocResult
            {
                Alloc_Fail = 0,
                Alloc_Fail_TooBig = 1,
                Alloc_Fail_ThisFrame = 2,
                Alloc_Success = 3,
                Alloc_StateError = 4
            };

            virtual ~MeshCache();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual bool LockBuffers();
            virtual bool AreBuffersLocked() const;
            virtual void unknown038();
            // src: PDB 1.10.155 (slot name)
            virtual unsigned __int64 Evict(Render::MeshCacheItem* pitem, AllocAddr* pallocator = 0, MeshBase* pskipMesh = 0);
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual AllocResult AllocCacheItem(MeshCacheItem** pdata, unsigned char** pvertexDataStart,
                                               unsigned short** pindexDataStart, MeshCacheItem::MeshType meshType,
                                               MeshCacheItem::MeshBaseContent& mc, unsigned __int64 vertexBufferSize,
                                               unsigned vertexCount, unsigned indexCount, bool waitForCache,
                                               const VertexFormat* pformat);

            unsigned char unknownField008[0x8];
            MemoryHeap* pHeap;                          // +0x10
            void* pRQCaches;                            // +0x18
            MeshCacheParams Params;                     // +0x20
            unsigned char unknownField068[0xa0 - 0x68];
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (class)
            class MeshCache : public Render::MeshCache
            {
            public:
                virtual AllocResult AllocCacheItem(Render::MeshCacheItem** pdata, unsigned char** pvertexDataStart,
                                                   unsigned short** pindexDataStart, Render::MeshCacheItem::MeshType meshType,
                                                   Render::MeshCacheItem::MeshBaseContent& mc,
                                                   unsigned __int64 vertexBufferSize, unsigned vertexCount,
                                                   unsigned indexCount, bool waitForCache, const VertexFormat* pformat);

            private:
                // src: PDB 1.10.155 (smallest buffer granularity the library supports)
                enum
                {
                    MinSupportedGranularity = 0x4000
                };

                bool allocBuffer(unsigned __int64* poffset, Render::D3D1x::MeshBuffer** pbuffer, MeshBufferSet& mbs,
                                 unsigned __int64 size, bool waitForCache);

                unsigned __int64 getTotalSize() const { return VertexBuffers.TotalSize + IndexBuffers.TotalSize; }

                ID3D11Device* pDevice;                  // +0xa0
                ID3D11DeviceContext* pDeviceContext;    // +0xa8
                void* pShaderManager;                   // +0xb0
                MeshCacheListSet CacheList;             // +0xb8
                MeshBufferSet VertexBuffers;            // +0x150
                MeshBufferSet IndexBuffers;             // +0x198
                bool Locked;                            // +0x1e0
                unsigned __int64 VBSizeEvictedInLock;   // +0x1e8
                LockList LockedBuffers;                 // +0x1f0
                List<Render::MeshBuffer> ChunkBuffers;  // +0x1f8
                List<Render::MeshBuffer> PendingDestructionBuffers; // +0x208
                void* pMaskEraseBatchVertexBuffer;      // +0x218
            };

            // @f4-second-body 0x1423376b0
            // src: PC_PDB_2019 0x1423376b0 (function name, parameter names; written after the Scaleform GFx 4.3 source)
            bool MeshBufferSet::Alloc(unsigned __int64 size, MeshBuffer** pbuffer, unsigned __int64* poffset)
            {
                unsigned __int64 addr = Allocator.Alloc(SizeToAllocatorUnit(size));
                if (addr == (unsigned __int64)-1)
                    return false;

                *pbuffer = pBufferData[addr >> 24];
                *poffset = (addr & 0xffffff) << 4;
                return true;
            }

            // @f4-second-body 0x1423395f0
            // src: PC_PDB_2019 0x1423395f0 (function name, parameter names; written after the Scaleform GFx 4.3 source)
            bool MeshCache::allocBuffer(unsigned __int64* poffset, Render::D3D1x::MeshBuffer** pbuffer, MeshBufferSet& mbs,
                                        unsigned __int64 size, bool waitForCache)
            {
                if (mbs.Alloc(size, pbuffer, poffset))
                    return true;

                // Make room: first from items already destroyed but not freed, then by LRU swapping, growth,
                // MRU swapping of the previous frame and finally by waiting for the current frame's items.
                if (CacheList.EvictPendingFree(mbs.Allocator))
                    return mbs.Alloc(size, pbuffer, poffset) != 0;

                if (getTotalSize() + MinSupportedGranularity <= Params.MemLimit)
                {
                    if (CacheList.EvictLRUTillLimit(CacheList.GetSlot(MCL_LRUTail), mbs.Allocator, size,
                                                    Params.LRUTailSize))
                        return mbs.Alloc(size, pbuffer, poffset) != 0;

                    if (size > mbs.Granularity)
                        return false;

                    unsigned __int64 room = Params.MemLimit - getTotalSize();
                    unsigned __int64 growSize = room < mbs.Granularity ? room : mbs.Granularity;
                    if (size <= growSize)
                    {
                        Render::D3D1x::MeshBuffer* pnew =
                            mbs.CreateBuffer(growSize, Render::MeshBuffer::AT_Chunk, 0, pHeap, pDevice);
                        if (pnew)
                        {
                            ChunkBuffers.PushBack(pnew);
                            return mbs.Alloc(size, pbuffer, poffset) != 0;
                        }
                    }
                }

                if (CacheList.EvictLRU(CacheList.GetSlot(MCL_LRUTail), mbs.Allocator, size))
                    return mbs.Alloc(size, pbuffer, poffset) != 0;

                if (VBSizeEvictedInLock > Params.VBLockEvictSizeLimit)
                    return false;

                {
                    MeshCacheListSet::ListSlot& prevFrameList = CacheList.GetSlot(MCL_PrevFrame);
                    Render::MeshCacheItem* pitem = prevFrameList.GetFirst();
                    while (!prevFrameList.IsNull(pitem))
                    {
                        if (!pitem->GPUFence || !pitem->GPUFence->IsPending(FenceType_Vertex))
                        {
                            if (Evict(pitem, &mbs.Allocator) >= size)
                                return mbs.Alloc(size, pbuffer, poffset) != 0;
                            pitem = prevFrameList.GetFirst();
                        }
                        else
                        {
                            pitem = pitem->pNext;
                        }
                    }

                    MeshCacheListSet::ListSlot& thisFrameList = CacheList.GetSlot(MCL_ThisFrame);
                    pitem = thisFrameList.GetFirst();
                    while (waitForCache && !thisFrameList.IsNull(pitem))
                    {
                        if (pitem->GPUFence)
                            pitem->GPUFence->WaitFence(FenceType_Vertex);
                        if (Evict(pitem, &mbs.Allocator) >= size)
                            return mbs.Alloc(size, pbuffer, poffset) != 0;
                        pitem = thisFrameList.GetFirst();
                    }
                }
                return false;

                return mbs.Alloc(size, pbuffer, poffset) != 0;
            }

            MeshCache::AllocResult MeshCache::AllocCacheItem(Render::MeshCacheItem** pdata, unsigned char** pvertexDataStart,
                                                             unsigned short** pindexDataStart,
                                                             Render::MeshCacheItem::MeshType meshType,
                                                             Render::MeshCacheItem::MeshBaseContent& mc,
                                                             unsigned __int64 vertexBufferSize, unsigned vertexCount,
                                                             unsigned indexCount, bool waitForCache,
                                                             const VertexFormat* pformat)
            {
                if (!AreBuffersLocked() && !LockBuffers())
                    return Alloc_StateError;

                unsigned __int64 vbOffset = 0;
                unsigned __int64 ibOffset = 0;
                MeshBuffer* pvb = 0;
                MeshBuffer* pib = 0;
                AllocResult failType = Alloc_Fail;

                if (!allocBuffer(&vbOffset, &pvb, VertexBuffers, vertexBufferSize, waitForCache))
                    goto handleAllocFail;
                if (!allocBuffer(&ibOffset, &pib, IndexBuffers, indexCount * sizeof(unsigned short), waitForCache))
                    goto handleAllocFail;

                {
                    unsigned char* pvbData = pvb->Lock(LockedBuffers, pDeviceContext);
                    unsigned char* pibData = pib->Lock(LockedBuffers, pDeviceContext);
                    if (!pvbData || !pibData)
                        goto handleAllocFail;

                    *pdata = MeshCacheItem::Create(meshType, &CacheList, mc, (VertexBuffer*)pvb, (IndexBuffer*)pib,
                                                   (unsigned)vbOffset, vertexBufferSize, vertexCount,
                                                   (unsigned)ibOffset, indexCount * sizeof(unsigned short), indexCount);
                    if (!*pdata)
                    {
                        failType = Alloc_StateError;
                        goto handleAllocFail;
                    }

                    *pvertexDataStart = pvbData + vbOffset;
                    *pindexDataStart = (unsigned short*)(pibData + ibOffset);
                    return Alloc_Success;
                }

            handleAllocFail:
                if (pvb)
                    VertexBuffers.Allocator.Free((pvb->Index << 24) | (vbOffset >> 4), (vertexBufferSize + 15) >> 4);
                if (pib)
                    IndexBuffers.Allocator.Free((pib->Index << 24) | (ibOffset >> 4),
                                                (indexCount * sizeof(unsigned short) + 15) >> 4);
                return failType;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_AllocCacheItem

// @f4 0x142337a30  Scaleform/render/d3d1x/D3D1x_MeshCache.h:462
// src: REASONED reads an unsigned field at a fixed offset.
uint8_t ReadByteAt1E0(const uint8_t* fields) {
    return fields[480];
}

// @f4 0x142337a40  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:224
// Does nothing (an empty override or callback).
void Scaleform_Render_D3D1x_MeshCache_BeginFrame()
{
}

// @f4 0x142337a50  Scaleform/kernel/sf_list.h:139
struct Scaleform_List_Clear_Outer;

// Reasoned: the link part (at 0x08 of its record) of an empty circular list: both links point at the record.
struct Scaleform_List_Clear_Link
{
    Scaleform_List_Clear_Outer* next; // 0x00
    Scaleform_List_Clear_Outer* prev; // 0x08
};

void Scaleform_List_Clear(Scaleform_List_Clear_Link* link)
{
    Scaleform_List_Clear_Outer* record = link ? reinterpret_cast<Scaleform_List_Clear_Outer*>(reinterpret_cast<char*>(link) - 8) : NULL;
    link->next = record;
    link->prev = record;
}

// @f4 0x142337a70  Scaleform/kernel/SF_RefCount.h:521
namespace ns_Scaleform_Ptr_ID3D11Buffer_Clear {
// Scaleform_Ptr_ID3D11Buffer_Clear: tells the object it holds to release itself (virtual function 2) and clears the pointer.
// src: reasoned (name unknown)
class ID3D11Buffer {
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();  // 10
};

struct Object {
    ID3D11Buffer* object;  // 00

    void Scaleform_Ptr_ID3D11Buffer_Clear();
};

void Object::Scaleform_Ptr_ID3D11Buffer_Clear()
{
    if (object) {
        object->Release();
    }
    object = 0;
}
}   // namespace ns_Scaleform_Ptr_ID3D11Buffer_Clear

// @f4 0x142337aa0  Scaleform/kernel/SF_RefCount.h:521
namespace ns_Scaleform_Ptr_ID3D11Device_Clear {
// Scaleform_Ptr_ID3D11Device_Clear: tells the object it holds to release itself (virtual function 2) and clears the pointer.
// src: reasoned (name unknown)
class ID3D11Device {
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();  // 10
};

struct Object {
    ID3D11Device* object;  // 00

    void Scaleform_Ptr_ID3D11Device_Clear();
};

void Object::Scaleform_Ptr_ID3D11Device_Clear()
{
    if (object) {
        object->Release();
    }
    object = 0;
}
}   // namespace ns_Scaleform_Ptr_ID3D11Device_Clear

// @f4 0x142337ad0  Scaleform/kernel/SF_RefCount.h:521
namespace ns_Scaleform_Ptr_ID3D11DeviceContext_Clear {
// Scaleform_Ptr_ID3D11DeviceContext_Clear: tells the object it holds to release itself (virtual function 2) and clears the pointer.
// src: reasoned (name unknown)
class ID3D11DeviceContext {
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();  // 10
};

struct Object {
    ID3D11DeviceContext* object;  // 00

    void Scaleform_Ptr_ID3D11DeviceContext_Clear();
};

void Object::Scaleform_Ptr_ID3D11DeviceContext_Clear()
{
    if (object) {
        object->Release();
    }
    object = 0;
}
}   // namespace ns_Scaleform_Ptr_ID3D11DeviceContext_Clear

// @f4 0x142337b00  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:106
namespace ns_Scaleform_Render_D3D1x_MeshCache_ClearCache {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;

    template <class T>
    class ArrayLH
    {
    public:
        UPInt GetSize() const { return Size; }
        T& operator[](UPInt index) { return Data[index]; }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    class AllocAddr
    {
    public:
        void RemoveSegment(UPInt addr, UPInt size);

        void* pNodes[4];
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        void Clear()
        {
            Root.pNext = Root.pPrev = static_cast<T*>(&Root);
        }

        ListNode<B> Root;
    };

    namespace Render
    {
        class MeshBuffer : public ListNode<MeshBuffer>
        {
        public:
            enum AllocType
            {
                AT_None,
                AT_Reserve,
                AT_Chunk
            };

            virtual ~MeshBuffer();

            AllocType GetType() const { return Type; }
            UPInt GetSize() const { return Size; }
            UPInt GetIndex() const { return Index; }

            unsigned Arena;
            AllocType Type;
            UPInt Size;
            void* pData;
            UPInt Index;
        };

        class MeshCacheListSet
        {
        public:
            void EvictAll();

            char pad[0x98];
        };

        class MeshStagingBuffer
        {
        public:
            bool Initialize(MemoryHeap* pheap, UPInt size);
            void Reset();

            char pad[0x50];
        };

        namespace D3D1x
        {
            template <class Buffer>
            class MeshBufferSetImpl
            {
            public:
                virtual ~MeshBufferSetImpl();

                __forceinline void DestroyBuffer(MeshBuffer* pbuffer)
                {
                    Allocator.RemoveSegment(pbuffer->GetIndex() << 24, (pbuffer->GetSize() + 15) >> 4);
                    TotalSize -= pbuffer->GetSize();
                    Buffers[pbuffer->GetIndex()] = 0;
                    delete pbuffer;
                }
                __forceinline void DestroyBuffers(MeshBuffer::AllocType type)
                {
                    for (UPInt i = 0; i < Buffers.GetSize(); i++)
                    {
                        if (Buffers[i] && Buffers[i]->GetType() == type)
                            DestroyBuffer(Buffers[i]);
                    }
                }

                ArrayLH<MeshBuffer*> Buffers;
                AllocAddr Allocator;
                UPInt TotalSize;
            };

            class VertexBuffer : public MeshBuffer
            {
            };

            class IndexBuffer : public MeshBuffer
            {
            };

            class MeshCache
            {
            public:
                virtual ~MeshCache();
                virtual void ClearCache();

                __forceinline void destroyBuffers(MeshBuffer::AllocType type)
                {
                    VertexBuffers.DestroyBuffers(type);
                    IndexBuffers.DestroyBuffers(type);
                }

                MemoryHeap* pHeap;
                char pad10[0x38 - 0x10];
                UPInt StagingBufferSize;
                char pad40[0x60 - 0x40];
                MeshStagingBuffer StagingBuffer;
                MeshCacheListSet CacheList;
                MeshBufferSetImpl<VertexBuffer> VertexBuffers;
                MeshBufferSetImpl<IndexBuffer> IndexBuffers;
                bool Locked;
                UPInt VBSizeEvictedInLock;
                void* LockedBuffers;
                List<MeshBuffer> ChunkBuffers;
            };

            // src: PC_PDB_2019 0x142337b00
            void MeshCache::ClearCache()
            {
                CacheList.EvictAll();
                destroyBuffers(MeshBuffer::AT_Chunk);
                ChunkBuffers.Clear();
                StagingBuffer.Reset();
                StagingBuffer.Initialize(pHeap, StagingBufferSize);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_ClearCache

// @f4 0x142337f70  Scaleform/render/d3d1x/D3D1x_MeshCache.h:68
namespace ns_Scaleform_Render_D3D1x_MeshCacheItem_Create {
struct Context;
struct ChildList;

struct MeshCacheItem
{
    void* dispatch;
    uint64_t referenceState;
    Context* context;
    uint32_t flags;
    uint32_t kind;
    void* links[2];
    uint32_t childFlags;
    uint32_t childCount;
    void** children;
    size_t storageSize;
    uint32_t storageFlags;
    uint32_t storageGroup;
    void* userData;
    void* primaryData;
    void* indexData;
    void* boundsData;
    size_t primarySize;
    void* secondaryData;
    size_t secondarySize;
};

MeshCacheItem* Scaleform_Render_MeshCacheItem_Create(uint32_t kind, Context* context, size_t headerSize,
                            const ChildList* children, size_t storageSize,
                            uint32_t storageFlags, uint32_t storageGroup);

MeshCacheItem* Scaleform_Render_D3D1x_MeshCacheItem_Create(uint32_t type, Context* pcacheList, const ChildList* mc,
                            void* pvb, void* pib, void* vertexOffset,
                            size_t vertexAllocSize, uint32_t vertexCount, void* indexOffset,
                            size_t indexAllocSize, uint32_t indexCount)
{
    MeshCacheItem* shape = Scaleform_Render_MeshCacheItem_Create(type, pcacheList, sizeof(MeshCacheItem), mc,
                                        vertexAllocSize + indexAllocSize, vertexCount, indexCount);
    if (shape)
    {
        shape->primaryData = pvb;
        shape->indexData = pib;
        shape->boundsData = vertexOffset;
        shape->primarySize = vertexAllocSize;
        shape->secondaryData = indexOffset;
        shape->secondarySize = indexAllocSize;
    }
    return shape;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCacheItem_Create

// @f4 0x142338010  Scaleform/render/d3d1x/D3D1x_MeshCache.h:246
extern "C" void Scaleform_Render_D3D1x_MeshBufferImpl_Create_IndexBuffer(void* self, uint32_t a, uint32_t b, void* c, void* d, void* e);

extern "C" void Scaleform_Render_D3D1x_MeshBufferSetImpl_CreateBuffer_IndexBuffer(void* self, void* rdx, uint32_t r8d, uint32_t r9d, void* stack60, void* stack68)
{
    Scaleform_Render_D3D1x_MeshBufferImpl_Create_IndexBuffer(rdx, r8d, r9d, stack60, stack68, self);
}

// @f4 0x142338050  Scaleform/render/d3d1x/D3D1x_MeshCache.h:246
extern "C" void Scaleform_Render_D3D1x_MeshBufferImpl_Create_VertexBuffer(void* self, uint32_t a, uint32_t b, void* c, void* d, void* e);

extern "C" void Scaleform_Render_D3D1x_MeshBufferSetImpl_CreateBuffer_VertexBuffer(void* self, void* rdx, uint32_t r8d, uint32_t r9d, void* stack60, void* stack68)
{
    Scaleform_Render_D3D1x_MeshBufferImpl_Create_VertexBuffer(rdx, r8d, r9d, stack60, stack68, self);
}

// @f4 0x142338090  Scaleform/render/d3d1x/D3D1x_MeshCache.h:205
namespace ns_Scaleform_Render_D3D1x_MeshBufferSet_DestroyBuffer {
uint64_t Scaleform_AllocAddr_RemoveSegment(uint64_t, uint64_t, uint64_t, uint64_t);
class MeshBuffer {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void Scaleform_Render_D3D1x_MeshBufferSet_DestroyBuffer(uint64_t self, uint64_t pbuffer, uint8_t deleteBuffer, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(pbuffer + 0x20);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(pbuffer + 0x30);
    Scaleform_AllocAddr_RemoveSegment((self + 0x20), (value2 << 0x18), ((value1 + 15) >> 4), arg4);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(pbuffer + 0x20);
    *reinterpret_cast<uint64_t*>(self + 0x40) = (*reinterpret_cast<const uint64_t*>(self + 0x40) - value4);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(pbuffer + 0x30);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint64_t*>(value7 + (value6 * 8)) = 0;
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(deleteBuffer)) == 0)) {
        const uint64_t value9 = *reinterpret_cast<const uint64_t*>(pbuffer);
        reinterpret_cast<MeshBuffer*>(pbuffer)->Invoke(1);
        return;
    }
    return;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferSet_DestroyBuffer

// @f4 0x142338100  Scaleform/render/d3d1x/D3D1x_MeshCache.h:191
namespace ns_Scaleform_Render_D3D1x_MeshBufferSet_DestroyBuffers {
namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: PC_PDB_2019 (class name)
class AllocAddr {
public:
    void RemoveSegment(UPInt addr, UPInt size);

    char pad00[0x18];
};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

// src: Scaleform SDK (class shape): a local-heap array.  Reasoned layout.
template <class T, int SID, class SizePolicy>
class ArrayLH {
public:
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt index) { return Data[index]; }

    T* Data;            // 00
    UPInt Size;         // 08
    SizePolicy Policy;  // 10
};

namespace Render {

    class MeshBuffer {
    public:
        enum AllocType { AT_None, AT_Reserve, AT_Chunk };
        // Buffers are addressed in 16-byte units; each buffer's index is the high part of its address.
        enum { AddressShift = 24, GranularityShift = 4 };

        virtual ~MeshBuffer();

        AllocType GetType() const { return Type; }
        UPInt GetSize() const { return Size; }
        UPInt GetIndex() const { return Index; }

        char pad08[0x1c - 0x08];
        AllocType Type;  // 1C
        UPInt Size;      // 20
        char pad28[0x30 - 0x28];
        UPInt Index;     // 30
    };

    namespace D3D1x {

        class MeshBuffer : public Render::MeshBuffer {
        public:
            virtual ~MeshBuffer();
        };

        // src: PC_PDB_2019 (class and member names, layout)
        class MeshBufferSet {
        public:
            virtual ~MeshBufferSet();

            void DestroyBuffers(Render::MeshBuffer::AllocType type);

            void DestroyBuffer(MeshBuffer* pbuffer)
            {
                Allocator.RemoveSegment(pbuffer->GetIndex() << Render::MeshBuffer::AddressShift,
                                        (pbuffer->GetSize() + 15) >> Render::MeshBuffer::GranularityShift);
                TotalSize -= pbuffer->GetSize();
                Buffers[pbuffer->GetIndex()] = 0;
                delete pbuffer;
            }

            ArrayLH<MeshBuffer*, 2, ArrayDefaultPolicy> Buffers;  // 08
            AllocAddr Allocator;                                  // 20
            UPInt Granularity;                                    // 38
            UPInt TotalSize;                                      // 40
        };

        // src: PC_PDB_2019 0x142338100
        void MeshBufferSet::DestroyBuffers(Render::MeshBuffer::AllocType type)
        {
            for (UPInt i = 0; i < Buffers.GetSize(); i++) {
                if (Buffers[i] && ((type == Render::MeshBuffer::AT_None) || (Buffers[i]->GetType() == type)))
                    DestroyBuffer(Buffers[i]);
            }
        }

    }  // namespace D3D1x
}  // namespace Render
}  // namespace Scaleform
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferSet_DestroyBuffers

// @f4 0x1423381d0  Scaleform/render/d3d1x/D3D1x_MeshCache.h:271
namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_DoLock_IndexBuffer {
class ID3D11DeviceContext;
struct Object;

class ID3D11DeviceContext
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void GetDevice();
	virtual void GetPrivateData();
	virtual void SetPrivateData();
	virtual void SetPrivateDataInterface();
	virtual void VSSetConstantBuffers();
	virtual void PSSetShaderResources();
	virtual void PSSetShader();
	virtual void PSSetSamplers();
	virtual void VSSetShader();
	virtual void DrawIndexed();
	virtual void Draw();
	virtual unsigned int Map(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
};

struct D3D11_MAPPED_SUBRESOURCE
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x10];
	unsigned __int64 u40;
	D3D11_MAPPED_SUBRESOURCE k48;
};

unsigned char Scaleform_Render_D3D1x_MeshBufferImpl_DoLock_IndexBuffer(Object* apThis, ID3D11DeviceContext* pcontext)
{
	unsigned int k482 = pcontext->Map(apThis->u40, 0, 5, 0, &apThis->k48);
	if ((int)((unsigned int)k482) >= 0)
	{
	unsigned __int64 k483 = *(unsigned __int64*)&apThis->k48;
	apThis->u28 = k483;
	return 1;
	}
	return 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_DoLock_IndexBuffer

// @f4 0x142338230  Scaleform/render/d3d1x/D3D1x_MeshCache.h:271
namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_DoLock_VertexBuffer {
class ID3D11DeviceContext;
struct Object;

class ID3D11DeviceContext
{

public:
	virtual void QueryInterface();
	virtual void AddRef();
	virtual void Release();
	virtual void GetDevice();
	virtual void GetPrivateData();
	virtual void SetPrivateData();
	virtual void SetPrivateDataInterface();
	virtual void VSSetConstantBuffers();
	virtual void PSSetShaderResources();
	virtual void PSSetShader();
	virtual void PSSetSamplers();
	virtual void VSSetShader();
	virtual void DrawIndexed();
	virtual void Draw();
	virtual unsigned int Map(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
};

struct D3D11_MAPPED_SUBRESOURCE
{
	char data[0x8];
};

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x10];
	unsigned __int64 u40;
	D3D11_MAPPED_SUBRESOURCE k48;
};

unsigned char Scaleform_Render_D3D1x_MeshBufferImpl_DoLock_VertexBuffer(Object* apThis, ID3D11DeviceContext* pcontext)
{
	unsigned int k482 = pcontext->Map(apThis->u40, 0, 5, 0, &apThis->k48);
	if ((int)((unsigned int)k482) >= 0)
	{
	unsigned __int64 k483 = *(unsigned __int64*)&apThis->k48;
	apThis->u28 = k483;
	return 1;
	}
	return 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_DoLock_VertexBuffer

// @f4 0x142338290  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:228
namespace ns_Scaleform_Render_D3D1x_MeshCache_EndFrame {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    class MemoryHeap;

    namespace Alg
    {
        template <class T>
        inline const T Min(const T a, const T b)
        {
            return (a < b) ? a : b;
        }
    }

    template <class T>
    class ArrayLH
    {
    public:
        T& operator[](UPInt index) { return Data[index]; }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    class AllocAddr
    {
    public:
        void RemoveSegment(UPInt addr, UPInt size);

        void* pNodes[4];
    };

    template <class T>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            pNext = pPrev = (T*)(UPInt)-1;
        }

        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        const T* GetListRoot() const { return static_cast<const T*>(&Root); }
        T* GetListRoot() { return &Root; }
        T* GetLast() { return Root.pPrev; }
        bool IsEmpty() const { return Root.pNext == GetListRoot(); }
        void PushBack(T* pnew)
        {
            pnew->pPrev = Root.pPrev;
            pnew->pNext = (T*)((char*)&Root - 8);
            Root.pPrev->pNext = pnew;
            Root.pPrev = pnew;
        }

        ListNode<B> Root;
    };

    namespace Render
    {
        class MeshBuffer : public ListNode<MeshBuffer>
        {
        public:
            enum BufferType
            {
                Buffer_Vertex,
                Buffer_Index
            };

            virtual ~MeshBuffer();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual BufferType GetBufferType() const;

            UPInt GetSize() const { return Size; }
            UPInt GetIndex() const { return Index; }

            unsigned Arena;
            int Type;
            UPInt Size;
            void* pData;
            UPInt Index;
        };

        enum MeshCacheListType
        {
            MCL_Uncached,
            MCL_InFlight,
            MCL_PrevFrame,
            MCL_ThisFrame,
            MCL_LRUTail,
            MCL_PendingFree,
            MCL_ItemCount
        };

        class MeshCacheListSet
        {
        public:
            struct ListSlot
            {
                List<void> Items;
                UPInt Size;
            };

            void EndFrame();
            bool EvictPendingFree(AllocAddr& allocator, bool all = false);
            UPInt GetSlotSize(MeshCacheListType type) const { return Slots[type].Size; }
            ListSlot* GetSlots() { return Slots; }

            void* pCache;
            ListSlot Slots[MCL_ItemCount];
        };

        class MeshBufferSet
        {
        public:
            virtual ~MeshBufferSet();

            AllocAddr& GetAllocator() { return Allocator; }
            UPInt GetTotalSize() const { return TotalSize; }

            void Free(MeshBuffer* pbuffer)
            {
                Allocator.RemoveSegment(pbuffer->GetIndex() << 24, (pbuffer->GetSize() + 15) >> 4);
                TotalSize -= pbuffer->GetSize();
                Buffers[pbuffer->GetIndex()] = 0;
            }

            ArrayLH<MeshBuffer*> Buffers;
            AllocAddr Allocator;
            UPInt TotalSize;
        };

        namespace D3D1x
        {
            class MeshBuffer : public Render::MeshBuffer
            {
            };

            template <class Buffer>
            class MeshBufferSetImpl : public MeshBufferSet
            {
            };

            class VertexBuffer : public D3D1x::MeshBuffer
            {
            };

            class IndexBuffer : public D3D1x::MeshBuffer
            {
            };

            class MeshCache
            {
            public:
                virtual ~MeshCache();
                virtual void EndFrame();

                UPInt getTotalSize() const { return VertexBuffers.GetTotalSize() + IndexBuffers.GetTotalSize(); }

            private:
                void destroyPendingBuffers();
                bool evictMeshesInBuffer(MeshCacheListSet::ListSlot* plist, UPInt slotCount, D3D1x::MeshBuffer* pbuffer);

            public:
                MemoryHeap* pHeap;
                char pad10[0x30 - 0x10];
                UPInt MemGranularity;
                UPInt LRUTailSize;
                char pad40[0xb8 - 0x40];
                MeshCacheListSet CacheList;
                MeshBufferSetImpl<VertexBuffer> VertexBuffers;
                MeshBufferSetImpl<IndexBuffer> IndexBuffers;
                bool Locked;
                UPInt VBSizeEvictedInLock;
                void* LockedBuffers;
                List<Render::MeshBuffer> ChunkBuffers;
                List<Render::MeshBuffer> PendingDestructionBuffers;
            };

            // src: PC_PDB_2019 0x142338290
            void MeshCache::EndFrame()
            {
                CacheList.EndFrame();
                CacheList.EvictPendingFree(IndexBuffers.GetAllocator());
                CacheList.EvictPendingFree(VertexBuffers.GetAllocator());
                destroyPendingBuffers();

                UPInt totalFrameSize = CacheList.GetSlotSize(MCL_ThisFrame);
                UPInt lruTailSize = CacheList.GetSlotSize(MCL_LRUTail);
                UPInt expectedSize = totalFrameSize + Alg::Min(lruTailSize, LRUTailSize);
                expectedSize += expectedSize / 4;

                SPInt extraSpace = (SPInt)getTotalSize() - (SPInt)expectedSize;
                if (extraSpace > (SPInt)MemGranularity)
                {
                    while (!ChunkBuffers.IsEmpty() && (extraSpace > (SPInt)MemGranularity))
                    {
                        D3D1x::MeshBuffer* p = static_cast<D3D1x::MeshBuffer*>(ChunkBuffers.GetLast());
                        p->RemoveNode();
                        extraSpace -= (SPInt)p->GetSize();
                        MeshBufferSet& mbs = (p->GetBufferType() == Render::MeshBuffer::Buffer_Vertex) ? (MeshBufferSet&)VertexBuffers : (MeshBufferSet&)IndexBuffers;
                        bool freeNow = evictMeshesInBuffer(CacheList.GetSlots(), MCL_ItemCount, p);
                        mbs.Free(p);
                        if (freeNow)
                            delete p;
                        else
                            PendingDestructionBuffers.PushBack(p);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_EndFrame

// @f4 0x142338460  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:417
namespace ns_Scaleform_Render_D3D1x_MeshCache_Evict {
struct Member;

struct GroupHandle
{
    void*   object;  // 00
    uint8_t unk08;   // 08
    uint8_t unk09;   // 09
    uint8_t active;  // 0A
};

struct GroupResource
{
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t id;     // 30
};

class Group
{
public:
    void Release(Member* member, bool freeMemory);

    Group*         next;        // 00
    Group*         prev;        // 08
    uint64_t       unk10;       // 10
    uint32_t       state;       // 18
    uint32_t       unk1C;       // 1C
    uint64_t       unk20;       // 20
    uint64_t       unk28;       // 28
    uint64_t       unk30;       // 30
    uint64_t       unk38;       // 38
    uint64_t       size;        // 40
    uint64_t       unk48;       // 48
    GroupHandle*   handle;      // 50
    GroupResource* primary;     // 58
    GroupResource* secondary;   // 60
    uint64_t       primaryOffset;     // 68
    uint64_t       primarySize;       // 70
    uint64_t       secondaryOffset;   // 78
    uint64_t       secondarySize;     // 80
};

struct GroupList
{
    Group* next;  // 00
    Group* prev;  // 08
};

struct AllocAddr
{
    uint64_t pNodeHeap;  // 00
};

bool     Scaleform_Render_FenceImpl_IsPending(void* object, bool wait);
uint64_t Scaleform_AllocAddr_Free(AllocAddr* pool, uint64_t key, uint64_t blocks);

struct MeshCache
{
    uint64_t  unk000;  // 000
    uint64_t  unk008;  // 008
    uint64_t  unk010;  // 010
    uint64_t  unk018;  // 018
    uint64_t  unk020;  // 020
    uint64_t  unk028;  // 028
    uint64_t  unk030;  // 030
    uint64_t  unk038;  // 038
    uint64_t  unk040;  // 040
    uint64_t  unk048;  // 048
    uint64_t  unk050;  // 050
    uint64_t  unk058;  // 058
    uint64_t  unk060;  // 060
    uint64_t  unk068;  // 068
    uint64_t  unk070;  // 070
    uint64_t  unk078;  // 078
    uint64_t  unk080;  // 080
    uint64_t  unk088;  // 088
    uint64_t  unk090;  // 090
    uint64_t  unk098;  // 098
    uint64_t  unk0A0;  // 0A0
    uint64_t  unk0A8;  // 0A8
    uint64_t  unk0B0;  // 0B0
    uint64_t  unk0B8;  // 0B8
    uint64_t  unk0C0;  // 0C0
    uint64_t  unk0C8;  // 0C8
    uint64_t  unk0D0;  // 0D0
    uint64_t  unk0D8;  // 0D8
    uint64_t  unk0E0;  // 0E0
    uint64_t  unk0E8;  // 0E8
    uint64_t  unk0F0;  // 0F0
    uint64_t  unk0F8;  // 0F8
    uint64_t  unk100;  // 100
    uint64_t  unk108;  // 108
    uint64_t  unk110;  // 110
    uint64_t  unk118;  // 118
    uint64_t  unk120;  // 120
    uint64_t  unk128;  // 128
    uint64_t  unk130;  // 130
    GroupList pending;      // 138
    uint64_t  pendingSize;  // 148
    uint64_t  unk150;       // 150
    uint64_t  unk158;       // 158
    uint64_t  unk160;       // 160
    uint64_t  unk168;       // 168
    AllocAddr primaryPool;  // 170
    uint64_t  unk178;  // 178
    uint64_t  unk180;  // 180
    uint64_t  unk188;  // 188
    uint64_t  unk190;  // 190
    uint64_t  unk198;  // 198
    uint64_t  unk1A0;  // 1A0
    uint64_t  unk1A8;  // 1A8
    uint64_t  unk1B0;  // 1B0
    AllocAddr secondaryPool;  // 1B8
    uint64_t  unk1C0;  // 1C0
    uint64_t  unk1C8;  // 1C8
    uint64_t  unk1D0;  // 1D0
    uint64_t  unk1D8;  // 1D8
    uint64_t  unk1E0;  // 1E0
    uint64_t  releasedSize;   // 1E8
};

inline uint64_t FreeBlocks(AllocAddr* pool, GroupResource* resource, uint64_t offset, uint64_t size)
{
    return Scaleform_AllocAddr_Free(pool, (resource->id << 24) | (offset >> 4), (size + 15) >> 4) << 4;
}

uint64_t Scaleform_Render_D3D1x_MeshCache_Evict(MeshCache* manager, Group* pbatch, AllocAddr* pallocator, Member* pskipMesh)
{
    GroupHandle* handle = pbatch->handle;
    if (handle && handle->active && handle->object && Scaleform_Render_FenceImpl_IsPending(handle->object, false)) {
        pbatch->Release(pskipMesh, false);
        pbatch->state = 5;
        GroupList* list = &manager->pending;
        Group* tail = list->prev;
        pbatch->next = reinterpret_cast<Group*>(list);
        pbatch->prev = tail;
        list->prev->next = pbatch;
        list->prev = pbatch;
        manager->pendingSize += pbatch->size;
        return 0;
    }

    uint64_t primaryFreed = pbatch->primary ? FreeBlocks(&manager->primaryPool, pbatch->primary, pbatch->primaryOffset, pbatch->primarySize) : 0;
    uint64_t secondaryFreed = pbatch->secondary ? FreeBlocks(&manager->secondaryPool, pbatch->secondary, pbatch->secondaryOffset, pbatch->secondarySize) : 0;

    uint64_t freed;
    if (pallocator) {
        freed = (&manager->primaryPool == pallocator) ? primaryFreed : secondaryFreed;
    } else {
        freed = primaryFreed + secondaryFreed;
    }
    manager->releasedSize += static_cast<uint32_t>(pbatch->primarySize);
    pbatch->Release(pskipMesh, true);
    return freed;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_Evict

// @f4 0x142338600  Scaleform/render/d3d1x/D3D1x_MeshCache.h:229
namespace ns_Scaleform_Render_D3D1x_MeshBufferSet_Free {
// The descriptor read at +0x30 of the third argument.  src: reasoned name
struct MeshBuffer {
    uint8_t  pad00[0x30];
    uint64_t field30;   // +0x30
};

// The allocation/lookup helper.  src: reasoned name
extern "C" uint64_t Scaleform_AllocAddr_Free(void* owner, uint64_t key, uint64_t count,
                                  uint64_t shift);

// Builds the key and returns the helper's 16-byte-scaled result.
// src: reasoned name
uint64_t Scaleform_Render_D3D1x_MeshBufferSet_Free(void* self, uint64_t size, MeshBuffer* pbuffer, uint64_t offset)
{
    uint64_t hash = pbuffer->field30;
    uint64_t blocks = (size + 15) >> 4;
    uint64_t hi = offset >> 4;
    return Scaleform_AllocAddr_Free((uint8_t*)self + 0x20, (hash << 24) | hi, blocks, hi) << 4;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferSet_Free

// @f4 0x142338650  Scaleform/render/d3d1x/D3D1x_MeshCache.h:363
// Returns the fixed value 0x1; what the value means is not known yet.
int Scaleform_Render_D3D1x_IndexBuffer_GetBufferType()
{
    return 0x1;
}

// @f4 0x142338660  Scaleform/render/d3d1x/D3D1x_MeshCache.h:342
// Returns zero.
int Scaleform_Render_D3D1x_VertexBuffer_GetBufferType() { return 0; }

// @f4 0x142338670  Scaleform/kernel/sf_array.h:100
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNodeB
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
    void* unk18;  // 0x18
};

void* Scaleform_ArrayDataBase_GetCapacity_D3D1x(LinkedNodeB* node)
{
    return node->unk10;
}

// @f4 0x142338680  Scaleform/kernel/sf_list.h:145
// A node of a linked structure; only the leading links are modelled here.
struct LinkedNodeD
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
};

// Returns the second link of the node.
void* Scaleform_List_GetFirst_MeshBuffer(LinkedNodeD* node)
{
    return node->unk08;
}

// @f4 0x142338690  Scaleform/kernel/sf_list.h:145
struct DataPair {
    uintptr_t first;
    uintptr_t second;
};

uintptr_t Scaleform_List_GetFirst_MeshCacheItem(const DataPair* pair)
{
    return pair->second;
}

// @f4 0x1423386a0  Scaleform/render/d3d1x/D3D1x_MeshCache.h:183
namespace ns_Scaleform_Render_D3D1x_MeshBufferSet_GetGranularity {
struct MeshBufferSet {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* value38;
    void* GetGranularity();
};

void* MeshBufferSet::GetGranularity() {
    return value38;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferSet_GetGranularity

// @f4 0x1423386b0  Scaleform/render/d3d1x/D3D1x_MeshCache.h:114
namespace ns_Scaleform_Render_D3D1x_MeshBuffer_GetIndex {
struct MeshBuffer {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* value30;
    void* GetIndex();
};

void* MeshBuffer::GetIndex() {
    return value30;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBuffer_GetIndex

// @f4 0x1423386c0  Scaleform/kernel/sf_list.h:146
__int64 Scaleform_List_GetLast_MeshBuffer(const __int64* value)
{
    return *value;
}

// @f4 0x1423386d0  Scaleform/render/Render_MeshCache.h:178
namespace ns_Scaleform_Render_MeshCacheItem_MeshBaseContent_GetMeshCount {
struct MeshBaseContent
{
    int unk00;
    int unk04;
    int unk08;
    int GetMeshCount() const;
};
int MeshBaseContent::GetMeshCount() const
{
    return unk08;
}
}   // namespace ns_Scaleform_Render_MeshCacheItem_MeshBaseContent_GetMeshCount

// @f4 0x1423386e0  Scaleform/kernel/sf_list.h:159
namespace ns_Scaleform_List_GetNext_MeshCacheItem {
struct MeshCacheItem {
    void* f00;
    void* value08;
};

void* Scaleform_List_GetNext_MeshCacheItem(MeshCacheItem* p) {
    return p->value08;
}
}   // namespace ns_Scaleform_List_GetNext_MeshCacheItem

// @f4 0x1423386f0  Scaleform/render/Render_MeshCache.h:532
namespace ns_Scaleform_Render_MeshCache_GetParams {
struct MeshCache {
    void* f00;
    void* f08;
    void* f10;
    char value18;
};

void* Scaleform_Render_MeshCache_GetParams(MeshCache* self) {
    return &self->value18;
}
}   // namespace ns_Scaleform_Render_MeshCache_GetParams

// @f4 0x142338700  Scaleform/render/Render_Primitive.h:1091
namespace ns_Scaleform_Render_PrimitiveBatch_GetPrimitive {
struct PrimitiveBatch {
    void* pPrev;
    void* pNext;
    void* MeshNode_pPrev;
    void* MeshNode_pNext;
    void* MeshNode_pMeshItem;
    void* f28;
    void* pFormat;
    void* f38;
    void* pPrimitive;
    void* GetPrimitive();
};

void* PrimitiveBatch::GetPrimitive() {
    return pPrimitive;
}
}   // namespace ns_Scaleform_Render_PrimitiveBatch_GetPrimitive

// @f4 0x142338710  Scaleform/render/d3d1x/D3D1x_MeshCache.h:447
// Returns the fixed value 0x1; what the value means is not known yet.
int Scaleform_Render_D3D1x_MeshCache_GetQueueMode()
{
    return 0x1;
}

// @f4 0x142338720  Scaleform/kernel/SF_RefCount.h:527
void* Scaleform_Ptr_ID3D11Buffer_GetRawRef(void* value)
{
    return value;
}

// @f4 0x142338730  Scaleform/kernel/sf_array.h:451
struct Getter {
    void* f00;
    void* value08;
};

void* Scaleform_ArrayBase_GetSize_D3D1x(Getter* self) {
    return self->value08;
}

// @f4 0x142338740  Scaleform/render/render_containers.h:1490
// Object layout used by this accessor; only the field it reads is known.
struct UnkObj {
    void* unk00;
    void* unk08;
};

// Returns the pointer stored at offset 8 of the object.
void* Scaleform_Render_StrideArray_Scaleform_Render_MeshBase_GetSize(UnkObj* obj) {
    return obj->unk08;
}

// @f4 0x142338750  Scaleform/render/Render_MeshCache.h:425
namespace ns_Scaleform_Render_MeshBuffer_GetSize {
struct MeshBuffer {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* value20;
    void* GetSize();
};

void* MeshBuffer::GetSize() {
    return value20;
}
}   // namespace ns_Scaleform_Render_MeshBuffer_GetSize

// @f4 0x142338760  Scaleform/render/Render_MeshCache.h:278
namespace ns_Scaleform_Render_MeshCacheListSet_GetSlot {
// A 24-byte record whose first member is a pointer.
struct MeshCacheListSet
{
	void* m_object;  // 00
	void* m_unk08;   // 08
	void* m_unk10;   // 10
    void** GetSlot(int a_index);
};

// The address of the second member of the record at the index.
void** MeshCacheListSet::GetSlot(int type)
{
	return &this[type].m_unk08;
}
}   // namespace ns_Scaleform_Render_MeshCacheListSet_GetSlot

// @f4 0x142338770  Scaleform/render/Render_MeshCache.h:280
namespace ns_Scaleform_Render_MeshCacheListSet_GetSlotSize {
// A 24-byte record whose first member is a pointer.
struct MeshCacheListSet
{
	void* m_object;  // 00
	void* m_unk08;   // 08
	void* m_unk10;   // 10
    void* GetSlotSize(int a_index);
};

// The object of the record after the one at the index.
void* MeshCacheListSet::GetSlotSize(int type)
{
	return this[type + 1].m_object;
}
}   // namespace ns_Scaleform_Render_MeshCacheListSet_GetSlotSize

// @f4 0x142338780  Scaleform/render/Render_MeshCache.h:279
namespace ns_Scaleform_Render_MeshCacheListSet_GetSlots {
struct MeshCacheListSet {
    void* f00;
    char value08;
    void* GetSlots();
};

void* MeshCacheListSet::GetSlots() {
    return &value08;
}
}   // namespace ns_Scaleform_Render_MeshCacheListSet_GetSlots

// @f4 0x142338910  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:65
namespace ns_Scaleform_Render_D3D1x_MeshCache_Initialize {
// src: PC_PDB_2019 0x142338910
namespace Scaleform {
class MemoryHeap;

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr& operator=(T* p) {
        if (p)
            p->AddRef();
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }
};

namespace Render {

struct MeshCacheParams {
    unsigned __int64 StagingBufferSize;
    unsigned __int64 StagingBufferPrepSize;
    unsigned int MaxDrawCalls;
    unsigned int InstancingThreshold;
    unsigned int f58;
    unsigned int MaxVerticesSizeInBatch;
    unsigned int MaxIndicesSizeInBatch;
};

class MeshStagingBuffer {
public:
    bool Initialize(MemoryHeap*, unsigned __int64);
    char pad[0x38];
};

class MeshBuffer {
public:
    enum AllocType { AllocDefault = 0 };
};

class MeshCache {
public:
    char pad00[0x10];
    MemoryHeap* pHeap;
    char pad18[8];
    unsigned __int64 p20;
    char pad28[0x18];
    MeshCacheParams Params;
    MeshStagingBuffer StagingBuffer;
};

namespace D3D1x {
class ShaderManager {
public:
    bool HasInstancingSupport() const;
};

class MeshCache : public Render::MeshCache {
    Ptr<ID3D11Device> pDevice;
    Ptr<ID3D11DeviceContext> pDeviceContext;
    ShaderManager* pShaderManager;
public:
    void Reset();
private:
    bool createMaskEraseBatchVertexBuffer(ID3D11Device*);
    bool allocCacheBuffers(unsigned __int64, MeshBuffer::AllocType, unsigned int);
public:
    bool Initialize(ID3D11Device*, ID3D11DeviceContext*, ShaderManager*);
    static void fixParams(MeshCacheParams* p);
};


inline void MeshCache::fixParams(MeshCacheParams* p) {
    p->StagingBufferPrepSize = 0x40000;
    p->MaxDrawCalls = (p->MaxDrawCalls < 0x18) ? p->MaxDrawCalls : 0x18;
    if (p->MaxDrawCalls < 1)
        p->MaxDrawCalls = 1;

    unsigned __int64 bytes = ((unsigned __int64)p->MaxVerticesSizeInBatch + (unsigned __int64)p->MaxIndicesSizeInBatch * 2) * 2;
    if (bytes > p->StagingBufferSize)
        p->StagingBufferSize = bytes;
}

bool MeshCache::Initialize(ID3D11Device* pdevice,
                           ID3D11DeviceContext* pcontext,
                           ShaderManager* psm)
{
    pDevice = pdevice;
    pDeviceContext = pcontext;
    pShaderManager = psm;
    fixParams(&Params);

    if (!pShaderManager->HasInstancingSupport())
        Params.InstancingThreshold = 0;

    bool ok = true;
    if (!StagingBuffer.Initialize(pHeap, Params.StagingBufferSize))
        ok = false;
    else if (!createMaskEraseBatchVertexBuffer(pdevice)) {
        Reset();
        ok = false;
    } else if (p20 && !allocCacheBuffers(p20, static_cast<MeshBuffer::AllocType>(ok), 0)) {
        Reset();
        ok = false;
    }
    return ok;
}
} } }
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_Initialize

// @f4 0x142338ac0  Scaleform/render/d3d1x/D3D1x_MeshCache.h:145
namespace ns_Scaleform_Render_D3D1x_MeshBuffer_Lock {
struct ID3D11DeviceContext;
struct ChainHandler {
    virtual void unk00();
    virtual void allocBuffer();
    virtual bool DoLock(void* ctx);
};

struct MeshBuffer {
    char unk00[0x28];
    void* target;
    char unk30[0x08];
    MeshBuffer* next;
};

struct LockList {
    MeshBuffer* head;
};

void* Scaleform_Render_D3D1x_MeshBuffer_Lock(MeshBuffer* owner, LockList* lockedBuffers, ID3D11DeviceContext* pcontext)
{
    if (owner->target == 0) {
        ChainHandler* handler = (ChainHandler*)owner;
        if (!handler->DoLock(pcontext)) {
            return 0;
        }
        owner->next = lockedBuffers->head;
        lockedBuffers->head = owner;
    }
    return owner->target;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBuffer_Lock

// @f4 0x142338b10  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:353
uint8_t Scaleform_Render_D3D1x_MeshCache_LockBuffers(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    *reinterpret_cast<uint8_t*>(self + 0x1e0) = 1;
    *reinterpret_cast<uint64_t*>(self + 0x1e8) = 0;
    if (value1 == 0) {
        return 1;
    }
    *reinterpret_cast<uint32_t*>(value1 + 0x10) = (*reinterpret_cast<const uint32_t*>(value1 + 0x10) | 1);
    return 1;
}

// @f4 0x142338b40  Scaleform/render/Render_MeshCache.h:654
// Does nothing (an empty override or callback).
void Scaleform_Render_MeshCache_PostUpdateMesh()
{
}

// @f4 0x142338dd0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_D3D1x {
void Scaleform_ArrayDataBase_Reserve_D3D1x(void* obj, void* array, uint64_t newCapacity);

struct GrowableArray {
    void** data;        // +0x00
    uint64_t count;     // +0x08
    uint64_t capacity;  // +0x10
};

static inline void Resize(GrowableArray* array, uint64_t newCount)
{
    if (newCount < array->count) {
        if (newCount < (array->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_D3D1x(array, array, newCount);
        }
    } else if (newCount > array->capacity) {
        Scaleform_ArrayDataBase_Reserve_D3D1x(array, array, newCount + (newCount >> 2));
    }
    array->count = newCount;
}

void Scaleform_ArrayData_PushBack_D3D1x(GrowableArray* array, void** val)
{
    Resize(array, array->count + 1);
    void** slot = &array->data[array->count - 1];
    if (slot != 0) {
        *slot = *val;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_D3D1x

// @f4 0x142338f10  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_D3D1x {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace Render {
namespace D3D1x {
class MeshBuffer;
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142338f10
template <>
void ArrayDataBase<Scaleform::Render::D3D1x::MeshBuffer*, AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::D3D1x::MeshBuffer*, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::D3D1x::MeshBuffer**)Allocator::Realloc(Data, sizeof(Scaleform::Render::D3D1x::MeshBuffer*) * newCapacity);
        } else {
            Data = (Scaleform::Render::D3D1x::MeshBuffer**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::D3D1x::MeshBuffer*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_D3D1x

// @f4 0x142338fb0  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:94
namespace ns_Scaleform_Render_D3D1x_MeshCache_Reset {
// Scaleform::Render::D3D1x::MeshCache::Reset
// Frees every cached vertex and index buffer, drops the chunk list and releases the
// D3D objects the cache created.

extern "C" void Scaleform_Render_MeshCacheListSet_EvictAll(void* cacheList);                                  // MeshCacheListSet::EvictAll
extern "C" void Scaleform_AllocAddr_RemoveSegment(void* allocator, uint64_t address, uint64_t size); // AllocAddr::RemoveSegment
extern "C" void Scaleform_Render_MeshStagingBuffer_Reset(void* stagingBuffer);                              // MeshStagingBuffer::Reset

// Minimal COM interface of the objects the cache keeps; only Release (third slot) is used here.
struct IUnknown {
    virtual int32_t QueryInterface(const void* iid, void** object) = 0;
    virtual uint32_t AddRef() = 0;
    virtual uint32_t Release() = 0;
};

// Owning pointer to a COM object; dropping the pointer releases it.  src: PDB 1.10.155 (Scaleform::Ptr)
template <class T>
struct Ptr {
    T* pObject;

    void SetNull()
    {
        if (pObject != nullptr)
            pObject->Release();
        pObject = nullptr;
    }
};

struct MeshBuffer;

// Doubly linked list node.  src: PDB 1.10.155
struct ListNode {
    MeshBuffer* pPrev;
    MeshBuffer* pNext;
};

// A cached D3D buffer; the node it is linked by sits eight bytes into the object.  src: PDB 1.10.155
struct MeshBuffer : ListNode {
    virtual ~MeshBuffer();

    uint32_t Arena;          // +0x18
    uint32_t Type;           // +0x1c
    uint64_t Size;           // +0x20
    void* pData;             // +0x28
    uint64_t Index;          // +0x30
    MeshBuffer* pNextLock;   // +0x38
};

// Intrusive list of buffers; the root's links point at the root node's owner.  src: PDB 1.10.155
struct MeshBufferList {
    ListNode Root;
};

// Element store of a buffer set.  src: PDB 1.10.155
struct MeshBufferArrayData {
    MeshBuffer** Data;       // +0x00
    uint64_t Size;           // +0x08
    uint64_t Capacity;       // +0x10
};

// Address allocator of a buffer set.  src: PDB 1.10.155
struct AllocAddr {
    uint64_t fields[3];
};

// One buffer set: the live buffers, their allocator and the bytes reserved.  src: PDB 1.10.155
struct MeshBufferSet {
    void* __vftable;             // +0x00
    MeshBufferArrayData Buffers; // +0x08
    AllocAddr Allocator;         // +0x20
    uint64_t Granularity;        // +0x38
    uint64_t TotalSize;          // +0x40
};

// Staging buffer the cache copies batch data through.  src: PDB 1.10.155
struct MeshStagingBuffer {
    unsigned char* pBuffer;   // +0x00
    uint64_t BufferSize;      // +0x08
    uint64_t TotalPinnedSize; // +0x10
    uint64_t PinSizeLimit;    // +0x18
    char MeshList[0x10];      // +0x20 staging node list root
};

// List set of the cache items.  src: PDB 1.10.155
struct MeshCacheListSet {
    char data[0x98];
};

struct MeshCache {
    void Reset();

    char Base[0x68];                            // +0x000 Render::MeshCache up to the staging buffer
    MeshStagingBuffer StagingBuffer;            // +0x068
    char pad98[8];                              // +0x098
    Ptr<IUnknown> pDevice;                  // +0x0a0
    Ptr<IUnknown> pDeviceContext;           // +0x0a8
    char padB0[8];                              // +0x0b0 pShaderManager
    MeshCacheListSet CacheList;                 // +0x0b8
    MeshBufferSet VertexBuffers;                // +0x150
    MeshBufferSet IndexBuffers;                 // +0x198
    bool Locked;                                // +0x1e0
    char pad1e1[7];                             // +0x1e1
    uint64_t VBSizeEvictedInLock;               // +0x1e8
    MeshBuffer* pLockedBufferFirst;             // +0x1f0
    MeshBufferList ChunkBuffers;                // +0x1f8
    MeshBufferList PendingDestructionBuffers;   // +0x208
    Ptr<IUnknown> pMaskEraseBatchVertexBuffer; // +0x218
};

// The owner of a list node: the object holding it starts eight bytes before the node.
inline MeshBuffer* ListNodeOwner(ListNode* pNode)
{
    return pNode != nullptr ? (MeshBuffer*)((char*)pNode - 8) : nullptr;
}

void MeshCache::Reset()
{
    if (this->pDevice.pObject != nullptr)
    {
        Scaleform_Render_MeshCacheListSet_EvictAll(&this->CacheList);

        for (uint64_t i = 0; i < this->VertexBuffers.Buffers.Size; ++i)
        {
            MeshBuffer* pBuffer = this->VertexBuffers.Buffers.Data[i];
            if (pBuffer != nullptr)
            {
                Scaleform_AllocAddr_RemoveSegment(&this->VertexBuffers.Allocator, pBuffer->Index << 24, (pBuffer->Size + 15) >> 4);
                this->VertexBuffers.TotalSize -= pBuffer->Size;
                this->VertexBuffers.Buffers.Data[pBuffer->Index] = nullptr;
                delete pBuffer;
            }
        }
        for (uint64_t i = 0; i < this->IndexBuffers.Buffers.Size; ++i)
        {
            MeshBuffer* pBuffer = this->IndexBuffers.Buffers.Data[i];
            if (pBuffer != nullptr)
            {
                Scaleform_AllocAddr_RemoveSegment(&this->IndexBuffers.Allocator, pBuffer->Index << 24, (pBuffer->Size + 15) >> 4);
                this->IndexBuffers.TotalSize -= pBuffer->Size;
                this->IndexBuffers.Buffers.Data[pBuffer->Index] = nullptr;
                delete pBuffer;
            }
        }

        ListNode* pRoot = &this->ChunkBuffers.Root;
        MeshBuffer* pChunkOwner = ListNodeOwner(pRoot);
        pRoot->pPrev = pChunkOwner;
        pRoot->pNext = pChunkOwner;
    }

    this->pMaskEraseBatchVertexBuffer.SetNull();
    this->pDevice.SetNull();
    this->pDeviceContext.SetNull();

    return Scaleform_Render_MeshStagingBuffer_Reset(&this->StagingBuffer);
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_Reset

// @f4 0x142339150  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x {
struct Buffer
{
    void* pad00;
    uint64_t size;              // 0x08
    uint64_t capacity;          // 0x10

    void Scaleform_ArrayDataBase_Reserve_D3D1x(void* arg, uint64_t newCapacity);
    void Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x(void* arg, uint64_t newSize);
};

void Buffer::Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x(void* pheapAddr, uint64_t newSize)
{
    if (newSize < size)
    {
        if (newSize >= (capacity >> 1))
        {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_D3D1x(pheapAddr, newSize);
    }
    else
    {
        if (newSize <= capacity)
        {
            size = newSize;
            return;
        }
        Scaleform_ArrayDataBase_Reserve_D3D1x(pheapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_D3D1x

// @f4 0x1423391f0  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:123
namespace ns_Scaleform_Render_D3D1x_MeshCache_SetParams {
// src: Scaleform GFx 4.3.28 Src/Render/D3D1x/D3D1x_MeshCache.cpp:122 (MeshCache::SetParams), :34 (calcVBGranularity),
//      :38 (calcIBGranularity), :178 (adjustMeshCacheParams); Src/Render/Render_MeshCacheConfig.h:31 (MeshCacheParams),
//      Src/Render/Render_MeshCache.h:327,421; Src/Render/D3D1x/D3D1x_MeshCache.h:152,367; Src/Kernel/SF_Alg.h:37-44
// src: PC_PDB_2019 0x1423391f0

namespace Scaleform {
typedef unsigned __int64 UPInt;
typedef unsigned short   UInt16;

class MemoryHeap;

namespace Alg {
template <typename T> inline const T Min(const T a, const T b)
    { return (a < b) ? a : b; }
template <typename T> inline const T Max(const T a, const T b)
    { return (b < a) ? a : b; }
template <typename T> inline const T Clamp(const T v, const T minVal, const T maxVal)
    { return Max<T>(minVal, Min<T>(v, maxVal)); }
}

namespace Render {

enum { SF_RENDER_MAX_BATCHES = 24 };

struct MeshCacheParams
{
    UPInt    MemReserve;
    UPInt    MemLimit;
    UPInt    MemGranularity;
    UPInt    LRUTailSize;
    UPInt    StagingBufferSize;
    UPInt    VBLockEvictSizeLimit;
    unsigned MaxBatchInstances;
    unsigned InstancingThreshold;
    unsigned NoBatchVerticesSizeThreshold;
    unsigned MaxVerticesSizeInBatch;
    unsigned MaxIndicesInBatch;

    MeshCacheParams(const MeshCacheParams& src)
      : MemReserve(src.MemReserve),
        MemLimit(src.MemLimit),
        MemGranularity(src.MemGranularity),
        LRUTailSize(src.LRUTailSize),
        StagingBufferSize(src.StagingBufferSize),
        VBLockEvictSizeLimit(src.VBLockEvictSizeLimit),
        MaxBatchInstances(src.MaxBatchInstances),
        InstancingThreshold(src.InstancingThreshold),
        NoBatchVerticesSizeThreshold(src.NoBatchVerticesSizeThreshold),
        MaxVerticesSizeInBatch(src.MaxVerticesSizeInBatch),
        MaxIndicesInBatch(src.MaxIndicesInBatch)
    { }
};

class MeshCacheConfig
{
public:
    virtual ~MeshCacheConfig() {}
    virtual bool    SetParams(const MeshCacheParams& params) = 0;
};

class CacheBase
{
public:
    virtual ~CacheBase();
};

class MeshStagingBuffer
{
    unsigned char* pBuffer;
    UPInt   BufferSize;
    UPInt   TotalPinnedSize;
    UPInt   PinSizeLimit;
    void*   MeshListRoot[2];    // List<MeshStagingNode> MeshList
public:
    bool    Initialize(MemoryHeap* pheap, UPInt size);
};

class MeshBuffer
{
public:
    enum AllocType
    {
        AT_None,
        AT_Reserve,
        AT_Chunk,
        AT_Direct
    };
};

class MeshCache : public CacheBase, public MeshCacheConfig
{
public:
    MemoryHeap*         pHeap;
    void*               pRQCaches;
    MeshCacheParams     Params;
    MeshStagingBuffer   StagingBuffer;
    void*               BatchCacheItemHash;     // HashSetLH<MeshCacheItem*,...>: one pointer
};

namespace D3D1x {

class ShaderManager
{
public:
    bool HasInstancingSupport() const;
};

inline UPInt calcVBGranularity(UPInt granularity)
{
    return (((granularity >> 4) * 5) / 9) << 4;
}
inline UPInt calcIBGranularity(UPInt granularity, UPInt vbGranularity)
{
    return (((granularity >> 4) - (vbGranularity >> 4)) << 4);
}

class MeshBufferSet
{
public:
    char    BuffersAndAllocator[0x30];  // ArrayLH<MeshBuffer*> Buffers; AllocAddr Allocator
    UPInt   Granularity;
    UPInt   TotalSize;

    virtual ~MeshBufferSet();

    inline void         SetGranularity(UPInt granularity)
    { Granularity = granularity; }
    inline UPInt        GetGranularity() const  { return Granularity; }
};

class MeshCache : public Render::MeshCache
{
    void*               pDevice;            // Ptr<ID3D11Device>
    void*               pDeviceContext;     // Ptr<ID3D11DeviceContext>
    ShaderManager*      pShaderManager;
    char                CacheList[0x98];    // MeshCacheListSet
    MeshBufferSet       VertexBuffers;
    MeshBufferSet       IndexBuffers;

    bool            allocCacheBuffers(UPInt size, MeshBuffer::AllocType type, unsigned arena = 0);
    void            destroyBuffers(MeshBuffer::AllocType at = MeshBuffer::AT_None);
    void            adjustMeshCacheParams(MeshCacheParams* p);

public:
    virtual bool    SetParams(const MeshCacheParams& params);
};

// Inlined into SetParams in the game (no call in the listing).
inline void MeshCache::adjustMeshCacheParams(MeshCacheParams* p)
{
    p->MaxBatchInstances    = Alg::Clamp<unsigned>(p->MaxBatchInstances, 1, SF_RENDER_MAX_BATCHES);
    p->VBLockEvictSizeLimit = Alg::Clamp<UPInt>(p->VBLockEvictSizeLimit, 0, p->VBLockEvictSizeLimit = 1024 * 256);

    UPInt maxStagingItemSize = p->MaxVerticesSizeInBatch +
                               sizeof(UInt16) * p->MaxIndicesInBatch;
    if (maxStagingItemSize * 2 > p->StagingBufferSize)
        p->StagingBufferSize = maxStagingItemSize * 2;

    if (!pShaderManager->HasInstancingSupport())
        p->InstancingThreshold = 0;
}

bool MeshCache::SetParams(const MeshCacheParams& argParams)
{
    MeshCacheParams params(argParams);
    adjustMeshCacheParams(&params);

    if (pDevice)
    {
        // Q14: the game's build has no CacheList.EvictAll() call here (the listing goes straight to the
        // StagingBufferSize test); 4.3.28 has one.

        if (Params.StagingBufferSize != params.StagingBufferSize)
        {
            if (!StagingBuffer.Initialize(pHeap, params.StagingBufferSize))
            {
                if (!StagingBuffer.Initialize(pHeap, Params.StagingBufferSize))
                {
                    // SF_DEBUG_ERROR: empty in the shipping build
                }
                return false;
            }
        }

        if ((Params.MemReserve != params.MemReserve) ||
            (Params.MemGranularity != params.MemGranularity))
        {
            destroyBuffers();

            if (params.MemReserve &&
                !allocCacheBuffers(params.MemReserve, MeshBuffer::AT_Reserve))
            {
                if (Params.MemReserve &&
                    !allocCacheBuffers(Params.MemReserve, MeshBuffer::AT_Reserve))
                {
                    // SF_DEBUG_ERROR: empty in the shipping build
                }
                return false;
            }

            VertexBuffers.SetGranularity(calcVBGranularity(params.MemGranularity));
            IndexBuffers.SetGranularity(calcIBGranularity(params.MemGranularity,
                                        VertexBuffers.GetGranularity()));
        }
    }
    Params = params;
    return true;
}

}}}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_SetParams

// @f4 0x1423393d0  Scaleform/render/d3d1x/D3D1x_MeshCache.h:282
namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_Unlock_IndexBuffer {
struct Object
{
    uint8_t QueryInterface[0x28];
    uint64_t unknown028;
    uint8_t SetPrivateDataInterface[0x10];
    uint64_t unknown040;
};

struct ID3D11DeviceContext
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void VSSetConstantBuffers();
    virtual void PSSetShaderResources();
    virtual void PSSetShader();
    virtual void PSSetSamplers();
    virtual void VSSetShader();
    virtual void DrawIndexed();
    virtual void Draw();
    virtual void Map();
    virtual void Unmap(uint64_t value, int mode);
};

void Scaleform_Render_D3D1x_MeshBufferImpl_Unlock_IndexBuffer(Object* object, ID3D11DeviceContext* pcontext)
{
    pcontext->Unmap(object->unknown040, 0);
    object->unknown028 = 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBufferImpl_Unlock_IndexBuffer

// @f4 0x142339400  Scaleform/render/d3d1x/D3D1x_MeshCache.h:282
struct VirtualObject {
  virtual void U00();
  virtual void U08();
  virtual void U10();
  virtual void U18();
  virtual void U20();
  virtual void U28();
  virtual void U30();
  virtual void U38();
  virtual void U40();
  virtual void U48();
  virtual void U50();
  virtual void U58();
  virtual void U60();
  virtual void U68();
  virtual void U70();
  virtual void Slot78(void *value, int zero);
};

void Scaleform_Render_D3D1x_MeshBufferImpl_Unlock_VertexBuffer(void *holder, VirtualObject *object) {
  void *value = *reinterpret_cast<void **>(static_cast<char *>(holder) + 0x40);
  object->Slot78(value, 0);
  *reinterpret_cast<void **>(static_cast<char *>(holder) + 0x28) = nullptr;
}

// @f4 0x142339430  Scaleform/render/d3d1x/D3D1x_MeshCache.h:133
namespace ns_Scaleform_Render_D3D1x_MeshBuffer_LockList_UnlockAll {
typedef void (*StoredCallback1)(uint64_t, uint64_t);

void Scaleform_Render_D3D1x_MeshBuffer_LockList_UnlockAll(int64_t *self,uint64_t pcontext)

{

  int64_t *value1;

  value1 = (int64_t *)*self;

  if (value1 != (int64_t *)0x0) {

    do {

      (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x18)))((uint64_t)(value1), (uint64_t)(pcontext));

      value1 = (int64_t *)value1[7];

    } while (value1 != (int64_t *)0x0);

    *self = 0;

    return;

  }

  *self = 0;

  return;

}
}   // namespace ns_Scaleform_Render_D3D1x_MeshBuffer_LockList_UnlockAll

// @f4 0x142339490  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:363
namespace ns_Scaleform_Render_D3D1x_MeshCache_UnlockBuffers {
struct ID3D11DeviceContext;

namespace Scaleform { namespace Render {

struct RenderQueueCaches
{
    char pad00[0x10];
    unsigned CacheLocked;           // 0x10

    void ClearCacheLocked() { CacheLocked &= ~1u; }
};

struct MeshBuffer
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Unlock(ID3D11DeviceContext* context);
    char pad08[0x30];
    MeshBuffer* pNextLock; // 0x38
};

struct LockList
{
    MeshBuffer* pFirst;

    void UnlockAll(ID3D11DeviceContext* context)
    {
        MeshBuffer* p = pFirst;
        while (p)
        {
            p->Unlock(context);
            p = p->pNextLock;
        }
        pFirst = 0;
    }
};

namespace D3D1x {

class MeshCache
{
public:
    char pad08[0x10];
    RenderQueueCaches* pRQCaches;     // 0x18
    char pad20[0x88];
    ID3D11DeviceContext* pDeviceContext;        // 0xa8
    char padb0[0x130];
    bool Locked;                                // 0x1e0
    char pad1e1[0x0f];
    LockList LockedBuffers;           // 0x1f0

    virtual void UnlockBuffers();
};

// src: PC_PDB_2019 0x142339490
void MeshCache::UnlockBuffers()
{
    LockedBuffers.UnlockAll(pDeviceContext);
    Locked = false;
    if (pRQCaches)
        pRQCaches->ClearCacheLocked();
}

} } }
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_UnlockBuffers

// @f4 0x142339510  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:173
namespace ns_Scaleform_Render_D3D1x_MeshCache_adjustMeshCacheParams {
// Normalises a parameter block before use: fixed block size 0x40000 (+0x28), count clamped to 1..24 (+0x30), the
// buffer size (+0x20) raised to at least 2 * (first + 2 * second) (+0x3c, +0x40), and the option at +0x34 cleared
// when the device (+0xb0) doesn't support it (Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport). Real names unknown.

struct Device;
bool Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport(Device* device);

struct Params
{
    char unk00[0x20];
    uint64_t bufferSize;   // 20
    uint64_t blockSize;    // 28
    uint32_t count;        // 30
    uint32_t option;       // 34
    char unk38[0x3c - 0x38];
    uint32_t first;        // 3c
    uint32_t second;       // 40
};

struct Owner
{
    void Normalise(Params* params);

    char unk00[0xb0];
    Device* device;   // b0
};

void Owner::Normalise(Params* p)
{
    p->blockSize = 0x40000;
    uint32_t count = p->count < 24 ? p->count : 24;
    p->count = count < 1 ? 1 : count;
    uint64_t needed = ((uint64_t)p->first + (uint64_t)p->second * 2) * 2;
    if (needed > p->bufferSize)
        p->bufferSize = needed;
    if (!Scaleform_Render_D3D1x_ShaderManager_HasInstancingSupport(device))
        p->option = 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_adjustMeshCacheParams

// @f4 0x1423395f0  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:447
namespace ns_Scaleform_Render_D3D1x_MeshCache_allocBuffer {
// Allocating mesh buffer space: when the buffer set is full, the cache frees pending items, evicts least recently
// used ones, grows by a new chunk while under its memory limit, evicts finished items of the previous frame and,
// if allowed, waits for the GPU to release items of this frame.

struct ID3D11Device;

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

class MemoryHeap;

class AllocAddr
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
};

template <class T, class B = T>
class List
{
public:
    T* GetRoot() const { return (T*)((UByte*)&Root - ((UByte*)&((B*)8)->pPrev - (UByte*)8)); }
    T* GetFirst() const { return Root.pNext; }
    bool IsNull(const T* p) const { return p == GetRoot(); }
    void PushBack(T* p)
    {
        p->pPrev = Root.pPrev;
        p->pNext = GetRoot();
        Root.pPrev->pNext = p;
        Root.pPrev = p;
    }

    struct Node
    {
        T* pPrev;
        T* pNext;
    } Root;
};

namespace Render {

enum FenceType
{
    FenceType_Vertex,
    FenceType_Fragment
};

class FenceImpl
{
public:
    bool IsPending(FenceType waitType) const;
    void WaitFence(FenceType waitType) const;
};

class Fence
{
public:
    bool IsPending(FenceType waitType) const
    {
        if (HasData && Data)
            return Data->IsPending(waitType);
        return false;
    }
    void WaitFence(FenceType waitType) const
    {
        if (HasData && Data)
            Data->WaitFence(waitType);
    }

    FenceImpl* Data;
    short RefCount;
    bool HasData;
};

template <class C>
class Ptr
{
public:
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }

    C* pObject;
};

class MeshBase;

class MeshCacheItem
{
public:
    MeshCacheItem* pPrev;
    MeshCacheItem* pNext;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    Ptr<Fence> GPUFence;
};

enum MeshCacheListType
{
    MCL_Uncached,
    MCL_InCreation,
    MCL_ThisFrame,
    MCL_PrevFrame,
    MCL_LRUTail,
    MCL_PendingFree,
    MCL_ItemCount
};

class MeshCache;

class MeshCacheListSet
{
public:
    struct ListSlot
    {
        List<MeshCacheItem> Items;
        UPInt Size;
    };

    ListSlot& GetSlot(MeshCacheListType type) { return Slots[type]; }

    bool EvictPendingFree(AllocAddr& a, bool waitForGPU = false);
    bool EvictLRUTillLimit(ListSlot& slot, AllocAddr& a, UPInt size, UPInt limit);

    MeshCache* pCache;
    ListSlot Slots[MCL_ItemCount];
};

bool Scaleform_Render_MeshCacheListSet_EvictLRU(MeshCacheListSet* listSet, MeshCacheListSet::ListSlot& slot, AllocAddr& a, UPInt size);

class MeshBuffer
{
public:
    enum AllocType
    {
        AT_None,
        AT_Reserve,
        AT_Chunk
    };

    virtual ~MeshBuffer();

    MeshBuffer* pPrev;
    MeshBuffer* pNext;
};

struct MeshCacheParams
{
    UPInt MemReserve;
    UPInt MemLimit;
    UPInt MemGranularity;
    UPInt LRUTailSize;
    UPInt StagingBufferSize;
    UPInt VBLockEvictSizeLimit;
};

class MeshCache
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual UPInt Evict(MeshCacheItem* p, AllocAddr* pallocator = 0, MeshBase* pskipMesh = 0);

    enum
    {
        MinSupportedGranularity = 16 * 1024
    };

    void* unk08;
    MemoryHeap* pHeap;
    void* unk18;
    MeshCacheParams Params;
    unsigned char unk050[0x50];
};

namespace D3D1x {

class MeshBuffer : public Render::MeshBuffer
{
public:
    void* unk18;
    void* unk20;
    void* unk28;
    UPInt Index;
    MeshBuffer* pNextLock;
};

class MeshBufferSet
{
public:
    virtual ~MeshBufferSet();
    virtual MeshBuffer* CreateBuffer(UPInt size, Render::MeshBuffer::AllocType type, unsigned arena, MemoryHeap* pheap,
                                     ID3D11Device* pdevice);

    bool Alloc(UPInt size, MeshBuffer** pbuffer, UPInt* poffset);
    AllocAddr& GetAllocator() { return Allocator; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetTotalSize() const { return TotalSize; }

    void* Buffers[3];
    AllocAddr Allocator;
    UPInt Granularity;
    UPInt TotalSize;
};

class MeshCache : public Render::MeshCache
{
public:
    bool allocBuffer(UPInt* poffset, MeshBuffer** pbuffer, MeshBufferSet& mbs, UPInt size, bool waitForCache);

    ID3D11Device* pDevice;
    void* pDeviceContext;
    void* pShaderManager;
    MeshCacheListSet CacheList;
    MeshBufferSet VertexBuffers;
    MeshBufferSet IndexBuffers;
    bool Locked;
    UPInt VBSizeEvictedInLock;
    void* LockedBuffers;
    List<Render::MeshBuffer> ChunkBuffers;
    List<Render::MeshBuffer> PendingDestructionBuffers;
    void* pMaskEraseBatchVertexBuffer;
};

// src: PC_PDB_2019 0x1423395f0
bool MeshCache::allocBuffer(UPInt* poffset, MeshBuffer** pbuffer, MeshBufferSet& mbs, UPInt size, bool waitForCache)
{
    if (mbs.Alloc(size, pbuffer, poffset))
        return true;

    if (CacheList.EvictPendingFree(mbs.GetAllocator()))
        goto alloc_size_available;

    if ((VertexBuffers.GetTotalSize() + MinSupportedGranularity + IndexBuffers.GetTotalSize()) <= Params.MemLimit)
    {
        if (CacheList.EvictLRUTillLimit(CacheList.GetSlot(MCL_LRUTail), mbs.GetAllocator(), size, Params.LRUTailSize))
            goto alloc_size_available;

        if (size > mbs.GetGranularity())
            return false;
        UPInt allocSize = mbs.GetGranularity();
        UPInt available = Params.MemLimit - VertexBuffers.GetTotalSize() - IndexBuffers.GetTotalSize();
        if (available < allocSize)
            allocSize = available;
        if (size <= allocSize)
        {
            MeshBuffer* pbuff = mbs.CreateBuffer(allocSize, Render::MeshBuffer::AT_Chunk, 0, pHeap, pDevice);
            if (pbuff)
            {
                ChunkBuffers.PushBack(pbuff);
                goto alloc_size_available;
            }
        }
    }

    if (Scaleform_Render_MeshCacheListSet_EvictLRU(&CacheList, CacheList.GetSlot(MCL_LRUTail), mbs.GetAllocator(), size))
        goto alloc_size_available;

    if (VBSizeEvictedInLock > Params.VBLockEvictSizeLimit)
        return false;

    {
        MeshCacheListSet::ListSlot& prevFrame = CacheList.GetSlot(MCL_PrevFrame);
        MeshCacheItem* pitem = prevFrame.Items.GetFirst();
        while (!prevFrame.Items.IsNull(pitem))
        {
            if (pitem->GPUFence && pitem->GPUFence->IsPending(FenceType_Vertex))
            {
                pitem = pitem->pNext;
                continue;
            }
            if (Evict(pitem, &mbs.GetAllocator()) >= size)
                goto alloc_size_available;
            pitem = prevFrame.Items.GetFirst();
        }
    }

    {
        MeshCacheListSet::ListSlot& thisFrame = CacheList.GetSlot(MCL_ThisFrame);
        MeshCacheItem* pitem = thisFrame.Items.GetFirst();
        while (waitForCache && !thisFrame.Items.IsNull(pitem))
        {
            if (pitem->GPUFence)
                pitem->GPUFence->WaitFence(FenceType_Vertex);
            if (Evict(pitem, &mbs.GetAllocator()) >= size)
                goto alloc_size_available;
            pitem = thisFrame.Items.GetFirst();
        }
    }
    return false;

alloc_size_available:
    return mbs.Alloc(size, pbuffer, poffset) != 0;
}

}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_allocBuffer

// @f4 0x1423398c0  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:298
namespace ns_Scaleform_Render_D3D1x_MeshCache_allocCacheBuffers {
struct ID3D11Device;

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap;

    template <class C>
    class Ptr
    {
    public:
        operator C*() const { return pObject; }

        C* pObject;
    };

    template <class T>
    class ArrayLH
    {
    public:
        T& operator[](UPInt index) { return Data[index]; }

        T* Data;
        UPInt Size;
        UPInt Policy;
    };

    class AllocAddr
    {
    public:
        void RemoveSegment(UPInt addr, UPInt size);

        void* pNodes[4];
    };

    namespace Render
    {
        class MeshBuffer
        {
        public:
            enum AllocType
            {
                AT_None,
                AT_Reserve,
                AT_Chunk
            };

            virtual ~MeshBuffer();

            UPInt GetSize() const { return Size; }
            UPInt GetIndex() const { return Index; }

            void* pPrev;
            void* pNext;
            void* unk18;
            UPInt Size;
            void* unk28;
            UPInt Index;
        };

        namespace D3D1x
        {
            template <class Buffer>
            class MeshBufferSetImpl
            {
            public:
                virtual ~MeshBufferSetImpl();
                virtual Buffer* CreateBuffer(UPInt size, MeshBuffer::AllocType type, unsigned arena, MemoryHeap* pheap, ID3D11Device* pdevice);

                __forceinline void DestroyBuffer(MeshBuffer* pbuffer)
                {
                    Allocator.RemoveSegment(pbuffer->GetIndex() << 24, (pbuffer->GetSize() + 15) >> 4);
                    TotalSize -= pbuffer->GetSize();
                    Buffers[pbuffer->GetIndex()] = 0;
                    delete pbuffer;
                }

                ArrayLH<MeshBuffer*> Buffers;
                AllocAddr Allocator;
                UPInt TotalSize;
            };

            class VertexBuffer : public MeshBuffer
            {
            };

            class IndexBuffer : public MeshBuffer
            {
            };

            class MeshCache
            {
            public:
                virtual ~MeshCache();

                bool allocCacheBuffers(UPInt size, MeshBuffer::AllocType type, unsigned arena);

                void* unk08;
                MemoryHeap* pHeap;
                char pad18[0xa0 - 0x18];
                Ptr<ID3D11Device> pDevice;
                char padA8[0x150 - 0xa8];
                MeshBufferSetImpl<VertexBuffer> VertexBuffers;
                MeshBufferSetImpl<IndexBuffer> IndexBuffers;
            };

            // src: PC_PDB_2019 0x1423398c0
            bool MeshCache::allocCacheBuffers(UPInt size, MeshBuffer::AllocType type, unsigned arena)
            {
                UPInt vbSize = ((size >> 4) * 5 / 9) << 4;
                UPInt ibSize = ((size >> 4) - (vbSize >> 4)) << 4;
                VertexBuffer* pvb = VertexBuffers.CreateBuffer(vbSize, type, arena, pHeap, pDevice);
                if (!pvb)
                    return false;
                IndexBuffer* pib = IndexBuffers.CreateBuffer(ibSize, type, arena, pHeap, pDevice);
                if (!pib)
                {
                    VertexBuffers.DestroyBuffer(pvb);
                    return false;
                }
                return true;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_allocCacheBuffers

// @f4 0x142339b70  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:114
namespace ns_Scaleform_Render_D3D1x_MeshCache_destroyBuffers {
namespace Scaleform {

template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;
};

template <class T>
class List {
public:
    ListNode<T> Root;

    void Clear() {
        Root.pNext = Root.pPrev = static_cast<T*>(&Root);
    }
};

namespace Render {

class MeshBuffer {
public:
    enum AllocType {
        AT_None = 0
    };
};

class MeshCacheListSet {
public:
    void EvictAll();
    uint8_t pad[0x98];
};

namespace D3D1x {

class MeshBuffer : public Scaleform::Render::MeshBuffer, public Scaleform::ListNode<MeshBuffer> {
public:
    virtual ~MeshBuffer();
};

class MeshBufferSet {
public:
    void DestroyBuffers(Scaleform::Render::MeshBuffer::AllocType at);
    uint8_t pad[0x48];
};

class MeshCache {
public:
    uint8_t pad00[0xb8];
    MeshCacheListSet CacheList;          // 0xb8
    MeshBufferSet VertexBuffers;         // 0x150
    MeshBufferSet IndexBuffers;          // 0x198
    uint8_t pad1e0[0x18];
    Scaleform::List<MeshBuffer> ChunkBuffers; // 0x1f8

private:
    void destroyBuffers(Scaleform::Render::MeshBuffer::AllocType at);
};

// src: PC_PDB_2019 0x142339b70
void MeshCache::destroyBuffers(Scaleform::Render::MeshBuffer::AllocType at)
{
    CacheList.EvictAll();
    VertexBuffers.DestroyBuffers(at);
    IndexBuffers.DestroyBuffers(at);
    ChunkBuffers.Clear();
}

}
}
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_destroyBuffers

// @f4 0x142339be0  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:189
namespace ns_Scaleform_Render_D3D1x_MeshCache_destroyPendingBuffers {
// src: PC_PDB_2019 0x142339be0 (function name, class names)
// src: PDB 1.10.155 (members, local and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, RemoveNode)
    template <class Elem>
    struct ListNode
    {
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
            // mark the node as unlinked
            pPrev = reinterpret_cast<Elem*>(~unsigned __int64(0));
            pNext = reinterpret_cast<Elem*>(~unsigned __int64(0));
        }

        union { Elem* pPrev; uint8_t unknown000[0x8]; };
        union { Elem* pNext; uint8_t unknown008[0x8]; };
    };

    // src: PDB 1.10.155 (member, constructor, Clear, GetFirst, GetLast, IsEmpty, IsNull, PushFront, PushListToFront)
    template <class Elem, class Link = Elem>
    class List
    {
    public:
        List() { Root.pNext = Root.pPrev = static_cast<Elem*>(&Root); }

        void Clear() { Root.pNext = Root.pPrev = static_cast<Elem*>(&Root); }

        Elem* GetFirst() { return Root.pNext; }
        Elem* GetLast() { return Root.pPrev; }

        bool IsEmpty() const { return Root.pNext == static_cast<const Elem*>(&Root); }
        bool IsNull(const Elem* item) const { return item == static_cast<const Elem*>(&Root); }

        void PushFront(Elem* item)
        {
            item->pNext = Root.pNext;
            item->pPrev = static_cast<Elem*>(&Root);
            Root.pNext->pPrev = item;
            Root.pNext = item;
        }

        // moves the other list's items, in order, to the front of this one
        void PushListToFront(List<Elem>& other)
        {
            if (!other.IsEmpty())
            {
                Elem* head = other.GetFirst();
                Elem* tail = other.GetLast();
                other.Clear();
                tail->pNext = Root.pNext;
                head->pPrev = static_cast<Elem*>(&Root);
                Root.pNext->pPrev = tail;
                Root.pNext = head;
            }
        }

        ListNode<Elem> Root;
    };

    // src: PDB 1.10.155 (member, conversion, arrow access)
    template <class Elem>
    class Ptr
    {
    public:
        operator Elem*() const { return pObject; }
        Elem* operator->() const { return pObject; }

        Elem* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (enum values)
        enum FenceType
        {
            FenceType_Vertex = 0,
            FenceType_Fragment = 1
        };

        // src: PDB 1.10.155 (enum values)
        enum MeshCacheListType
        {
            MCL_Uncached = 0,
            MCL_InFlight = 1,
            MCL_ThisFrame = 2,
            MCL_PrevFrame = 3,
            MCL_LRUTail = 4,
            MCL_PendingFree = 5,
            MCL_ItemCount = 6
        };

        // src: PDB 1.10.155 (IsPending)
        class FenceImpl
        {
        public:
            bool IsPending(FenceType kind) const;
        };

        // src: PDB 1.10.155 (members, IsPending)
        class Fence
        {
        public:
            bool IsPending(FenceType kind) const { return (HasData && Data) ? Data->IsPending(kind) : false; }

            union { FenceImpl* Data; uint8_t unknown000[0x8]; };
            unsigned short RefCount;
            unsigned char HasData;
        };

        // src: PDB 1.10.155 (base class, virtual destructor, size)
        class MeshBuffer : public ListNode<MeshBuffer>
        {
        public:
            virtual ~MeshBuffer();

            uint8_t unknown018[0x18];
        };

        // src: PDB 1.10.155 (base class, members)
        class MeshCacheItem : public ListNode<MeshCacheItem>
        {
        public:
            uint8_t unknown010[0x40];
            Ptr<Fence> GPUFence;
        };

        // src: PDB 1.10.155 (members, ListSlot, GetSlot)
        class MeshCacheListSet
        {
        public:
            struct ListSlot : public List<MeshCacheItem>
            {
                unsigned __int64 Size;
            };

            ListSlot& GetSlot(MeshCacheListType slot) { return Slots[slot]; }

            void* pCache;
            ListSlot Slots[MCL_ItemCount];
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (base class, member)
            class MeshBuffer : public Render::MeshBuffer
            {
            public:
                unsigned __int64 Index;
            };

            // src: PDB 1.10.155 (base class)
            class VertexBuffer : public MeshBuffer
            {
            };

            // src: PDB 1.10.155 (base class)
            class IndexBuffer : public MeshBuffer
            {
            };

            // src: PDB 1.10.155 (base class, members)
            class MeshCacheItem : public Render::MeshCacheItem
            {
            public:
                VertexBuffer* pVertexBuffer;
                IndexBuffer* pIndexBuffer;
            };

            // src: PDB 1.10.155 (members, destroyPendingBuffers)
            class MeshCache
            {
            private:
                void destroyPendingBuffers();

                uint8_t unknown000[0xb8];
                MeshCacheListSet CacheList;
                uint8_t unknown150[0xb8];
                List<Render::MeshBuffer, Render::MeshBuffer> PendingDestructionBuffers;
            };

            void MeshCache::destroyPendingBuffers()
            {
                // Buffers still used by an item whose fence has not passed go back on the list.
                List<Render::MeshBuffer, Render::MeshBuffer> remainingBuffers;
                MeshBuffer* buffer = static_cast<MeshBuffer*>(PendingDestructionBuffers.GetFirst());
                while (!PendingDestructionBuffers.IsNull(buffer))
                {
                    MeshCacheListSet::ListSlot& freeList = CacheList.GetSlot(MCL_PendingFree);
                    MeshCacheItem* item = static_cast<MeshCacheItem*>(freeList.GetFirst());
                    bool stillUsed = false;
                    MeshBuffer* following = static_cast<MeshBuffer*>(buffer->pNext);
                    buffer->RemoveNode();
                    while (!freeList.IsNull(item))
                    {
                        if (item->pVertexBuffer == buffer || item->pIndexBuffer == buffer)
                        {
                            if (item->GPUFence && item->GPUFence->IsPending(FenceType_Vertex))
                            {
                                stillUsed = true;
                                remainingBuffers.PushFront(buffer);
                                break;
                            }
                        }
                        item = static_cast<MeshCacheItem*>(item->pNext);
                    }
                    if (!stillUsed)
                    {
                        delete buffer;
                    }
                    buffer = following;
                }
                PendingDestructionBuffers.PushListToFront(remainingBuffers);
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_destroyPendingBuffers

// @f4 0x142339d40  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:374
namespace ns_Scaleform_Render_D3D1x_MeshCache_evictMeshesInBuffer {
struct MeshBuffer
{
    char pad00[0x30];
    uint64_t Index;                 // 0x30
};

// A node of an intrusive circular list; the list head is the sentinel.
struct Node
{
    Node* prev;        // 0x00
    Node* next;        // 0x08
    char pad10[0x48];
    MeshBuffer* first;     // 0x58
    MeshBuffer* second;    // 0x60
    uint64_t firstOffset;        // 0x68
    uint64_t firstSize;          // 0x70
    uint64_t secondOffset;       // 0x78
    uint64_t secondSize;         // 0x80
};

// 0x18-byte list head.
struct ListSlot
{
    Node* Root_pPrev;        // 0x00
    Node* Root_pNext;        // 0x08
    void* Size;                 // 0x10
};

struct Pool;
void Scaleform_AllocAddr_Free(Pool* pool, uint64_t key, uint64_t blocks);

class MeshCache
{
public:
    virtual void Unk00();
    virtual void UnlockBuffers();
    virtual void GetQueueMode();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void LockBuffers();
    virtual void AreBuffersLocked();
    virtual void GetItemUseStatus();
    virtual void* Evict(Node* node, void* arg2, void* arg3);

    bool Scaleform_Render_D3D1x_MeshCache_evictMeshesInBuffer(ListSlot* lists, uint64_t listCount, MeshBuffer* target);

    char pad08[0x168];
    char firstPool[0x48];        // 0x170
    char secondPool[0x48];       // 0x1b8
};

// Releases every block of every node that refers to target; returns true when no node had to be released.
bool MeshCache::Scaleform_Render_D3D1x_MeshCache_evictMeshesInBuffer(ListSlot* plist, uint64_t count, MeshBuffer* pbuffer)
{
    bool released = false;
    for (uint32_t i = 0; i < count; ++i)
    {
        Node* head = (Node*)&plist[i];
        Node* node = head->next;
        while (node != head)
        {
            if (node->first != pbuffer && node->second != pbuffer)
            {
                node = node->next;
                continue;
            }
            if (!Evict(node, 0, 0))
            {
                released = true;
                if (node->first == pbuffer)
                {
                    Scaleform_AllocAddr_Free((Pool*)firstPool, (node->first->Index << 24) | (node->firstOffset >> 4), (node->firstSize + 15) >> 4);
                    node->first = 0;
                }
                if (node->second == pbuffer)
                {
                    Scaleform_AllocAddr_Free((Pool*)secondPool, (node->second->Index << 24) | (node->secondOffset >> 4), (node->secondSize + 15) >> 4);
                    node->second = 0;
                }
            }
            node = head->next;
        }
    }
    return !released;
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_evictMeshesInBuffer

// @f4 0x142b24a50  Scaleform/kernel/sf_array.h:100
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_D3D1x_MeshCache()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
