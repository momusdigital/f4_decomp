// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPrimitivesCollectionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9950  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPrimitivesCollectionReflection.cpp:71
namespace ns_finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkcdPlanarGeometryPrimitives_Collection_28_vftable;

void finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkcdPlanarGeometryPrimitives_Collection_28_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28

// @f4 0x141de9970  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPrimitivesCollectionReflection.cpp:77
namespace ns_cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28(Object* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28

// @f4 0x141de9980  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPrimitivesCollectionReflection.cpp:81
namespace ns_getVtablehkcdPlanarGeometryPrimitivesCollection28 {
extern unsigned char hkcdPlanarGeometryPrimitives_Collection_28_vftable[];

void* getVtablehkcdPlanarGeometryPrimitivesCollection28()
{
    return hkcdPlanarGeometryPrimitives_Collection_28_vftable;
}
}   // namespace ns_getVtablehkcdPlanarGeometryPrimitivesCollection28

// @f4 0x141de9990  Havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h:92
namespace ns_hkcdPlanarGeometryPrimitives_Collection_28_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkcdPlanarGeometryPrimitives_Collection_28_vftable[];

Object* hkcdPlanarGeometryPrimitives_Collection_28_ctor(Object* apArg1)
{
    apArg1->m0 = hkcdPlanarGeometryPrimitives_Collection_28_vftable;
    return apArg1;
}
}   // namespace ns_hkcdPlanarGeometryPrimitives_Collection_28_ctor

// @f4 0x141de99a0
namespace ns_hkcdPlanarGeometryPrimitives_Collection_28_dtor {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct IntBuffer {
    const void* const* vtable;
    uint64_t unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};

void hkcdPlanarGeometryPrimitives_Collection_28_dtor(IntBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkcdPlanarGeometryPrimitives_Collection_28_dtor

// @f4 0x141de9a00
namespace ns_hkcdPlanarGeometryPrimitives_Collection_28_scalar_deleting_dtor {
// src: placeholder name hkcdPlanarGeometryPrimitives_Collection_28_scalar_deleting_dtor (scalar deleting destructor of an hkReferencedObject-derived class; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree(); virtual void bufAlloc();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkMemoryAllocator { virtual void v0(); virtual void blockAlloc(); virtual void blockFree(void *p, int numBytes); };
struct hkRouterStub { char pad[0x58]; hkMemoryAllocator *heap; };
class hkBaseObject { public: virtual ~hkBaseObject() {} };
struct hkDerivedStub {
    void *vtable; short pad8; unsigned short memSizeAndFlags;
    char *m_data; int m_size; int m_capacityAndFlags;
};
void *hkcdPlanarGeometryPrimitives_Collection_28_scalar_deleting_dtor(hkDerivedStub *self, unsigned int flags)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * (int)sizeof(int));
    ::new (self) hkBaseObject();
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    if (flags & 1) {
        int size = self->memSizeAndFlags == 0xffff ? 0xd90 : self->memSizeAndFlags;
        ((hkRouterStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkcdPlanarGeometryPrimitives_Collection_28_scalar_deleting_dtor

// @f4 0x142b01950  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPrimitivesCollectionReflection.cpp:65
extern unsigned char hkcdPlanarGeometryPrimitives_Collection_28_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkcdPlanarGeometryPrimitivesCollection28Class[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarGeometryPrimitivesCollection28Class()
{
    hkClass_ctor(hkcdPlanarGeometryPrimitivesCollection28Class, "hkcdPlanarGeometryPrimitivesCollection28", hkReferencedObjectClass_2, 3472, 0, 0, 0, 0, hkcdPlanarGeometryPrimitives_Collection_28_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b019c0  Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPrimitivesCollectionReflection.cpp:103
namespace ns_init_hkcdPlanarGeometryPrimitivesCollection28TypeInfo {
extern const void* hkcdPlanarGeometryPrimitivesCollection28TypeInfo;
extern const void* hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_scopedName;
extern void (*hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_vtable;
extern unsigned __int64 hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_size;
extern char str_hkcdPlanarGeometryPrimitivesCollection28[];
extern char str_hkcdPlanarGeometryPrimitivesCollection28_2[];
void* getVtablehkcdPlanarGeometryPrimitivesCollection28();
void finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28();
void cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28();

void init_hkcdPlanarGeometryPrimitivesCollection28TypeInfo()
{
	void* pResult = getVtablehkcdPlanarGeometryPrimitivesCollection28();
	hkcdPlanarGeometryPrimitivesCollection28TypeInfo = str_hkcdPlanarGeometryPrimitivesCollection28;
	hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_scopedName = str_hkcdPlanarGeometryPrimitivesCollection28_2;
	hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28;
	hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28;
	hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_vtable = pResult;
	hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_size = 0xd90;
}
}   // namespace ns_init_hkcdPlanarGeometryPrimitivesCollection28TypeInfo
