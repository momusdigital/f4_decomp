// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDefaultSuspensionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "havok_base.h"
#include "shared/AllocatorVtable.h"

// @f4 0x141e08df0  Havok/physics/physics/classes/reflections/hknpVehicleDefaultSuspensionReflection.cpp:69
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleDefaultSuspensionWheelSpringSuspensionParameters() {
}

// @f4 0x141e08e00  Havok/physics/physics/classes/reflections/hknpVehicleDefaultSuspensionReflection.cpp:117
extern uint8_t hknpVehicleDefaultSuspension_vftable;

void finishLoadedObjecthknpVehicleDefaultSuspension(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpVehicleDefaultSuspension_vftable;
    }
}

// @f4 0x141e08e20  Havok/physics/physics/classes/reflections/hknpVehicleDefaultSuspensionReflection.cpp:123
namespace ns_cleanupLoadedObjecthknpVehicleDefaultSuspension {
struct hknpVehicleDefaultSuspension;

struct hknpVehicleDefaultSuspension
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleDefaultSuspension(hknpVehicleDefaultSuspension* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDefaultSuspension

// @f4 0x141e08e30  Havok/physics/physics/classes/reflections/hknpVehicleDefaultSuspensionReflection.cpp:127
namespace ns_getVtablehknpVehicleDefaultSuspension {
extern unsigned char hknpVehicleDefaultSuspension_vftable[];

void* getVtablehknpVehicleDefaultSuspension()
{
    return hknpVehicleDefaultSuspension_vftable;
}
}   // namespace ns_getVtablehknpVehicleDefaultSuspension

// @f4 0x141e08e40  Havok/common/base/container/array/hkArrayUtil.inl:66
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hknpVehicleSuspension_SuspensionWheelParameters() {
}

// @f4 0x141e08e50  Havok/common/base/container/array/hkArrayUtil.inl:66
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hknpVehicleDefaultSuspension() {
}

// @f4 0x141e08e60  Havok/common/base/container/array/hkarray.h:327
namespace ns_hkArray_ctor_hknpVehicleSuspension {
struct Obj
{
    void* hkArray_ctor_hknpVehicleSuspension();
};

void* Obj::hkArray_ctor_hknpVehicleSuspension()
{
    return this;
}
}   // namespace ns_hkArray_ctor_hknpVehicleSuspension

// @f4 0x141e08e70  Havok/common/base/container/array/hkarray.h:327
namespace ns_hkArray_ctor_hknpVehicleDefaultSuspension {
struct Obj
{
    void* hkArray_ctor_hknpVehicleDefaultSuspension();
};

void* Obj::hkArray_ctor_hknpVehicleDefaultSuspension()
{
    return this;
}
}   // namespace ns_hkArray_ctor_hknpVehicleDefaultSuspension

// @f4 0x141e08e80  Havok/common/base/container/array/hkarray.h:291
namespace ns_hkArrayBase_hknpVehicleSuspension_SuspensionWheelParameters_ctor {
struct Obj
{
    void* hkArrayBase_hknpVehicleSuspension_SuspensionWheelParameters_ctor();
};

void* Obj::hkArrayBase_hknpVehicleSuspension_SuspensionWheelParameters_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hknpVehicleSuspension_SuspensionWheelParameters_ctor

// @f4 0x141e08e90  Havok/common/base/container/array/hkarray.h:291
namespace ns_hkArrayBase_ctor {
struct Obj
{
    void* hkArrayBase_ctor();
};

void* Obj::hkArrayBase_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_ctor

// @f4 0x141e08ea0  Havok/physics/physics/extensions/vehicle/suspension/default/hknpVehicleDefaultSuspension.h:48
namespace ns_hknpVehicleDefaultSuspension_ctor {
struct hknpVehicleDefaultSuspension;

struct hknpVehicleDefaultSuspension
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDefaultSuspension_vftable[];

hknpVehicleDefaultSuspension* hknpVehicleDefaultSuspension_ctor(hknpVehicleDefaultSuspension* apArg1)
{
    apArg1->m0 = hknpVehicleDefaultSuspension_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDefaultSuspension_ctor

// @f4 0x141e08eb0  Havok/physics/physics/extensions/vehicle/suspension/hknpVehicleSuspension.h:53
namespace ns_hknpVehicleSuspension_ctor {
struct hknpVehicleSuspension;

struct hknpVehicleSuspension
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleSuspension_vftable[];

hknpVehicleSuspension* hknpVehicleSuspension_ctor(hknpVehicleSuspension* apArg1)
{
    apArg1->m0 = hknpVehicleSuspension_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleSuspension_ctor

// @f4 0x141e08ec0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpVehicleSuspension {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08ec0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpVehicleSuspension

// @f4 0x141e08f20  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpVehicleDefaultSuspension {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08f20)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpVehicleDefaultSuspension

// @f4 0x141e08fa0
namespace ns_hknpVehicleDefaultSuspension_dtor {
class Allocator;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern char hkBaseObject_vftable;

struct BufferBlock {
    void* data;
    uint32_t field08;
    int32_t count;
};

struct hknpVehicleDefaultSuspension {
    const void* const* vtable;
    uint64_t unk08;
    BufferBlock m_wheelParams;
    BufferBlock m_wheelSpringParams;
};

static void FreeBlock(BufferBlock* block, uint32_t itemSize)
{
    int32_t count = block->count;
    block->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * itemSize;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(block->data, bytes);
    }
    block->data = 0;
    block->count = static_cast<int32_t>(0x80000000u);
}

void hknpVehicleDefaultSuspension_dtor(hknpVehicleDefaultSuspension* object)
{
    FreeBlock(&object->m_wheelSpringParams, 12);
    FreeBlock(&object->m_wheelParams, 48);
    object->vtable = reinterpret_cast<const void* const*>(&hkBaseObject_vftable);
}
}   // namespace ns_hknpVehicleDefaultSuspension_dtor

// @f4 0x141e09040
namespace ns_hknpVehicleSuspension_dtor {
class Allocator;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern char hkBaseObject_vftable;

struct SuspensionWheelParameters {
    uint8_t unk00[16];
};

struct hknpVehicleSuspension {
    const void* const* vtable;
    uint64_t unk08;
    SuspensionWheelParameters* m_wheelParams_m_data;
    uint32_t m_wheelParams_m_size;
    int32_t m_wheelParams_m_capacityAndFlags;
};

void hknpVehicleSuspension_dtor(hknpVehicleSuspension* object)
{
    object->m_wheelParams_m_size = 0;
    if (object->m_wheelParams_m_capacityAndFlags >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->m_wheelParams_m_capacityAndFlags) & 0x3fffffffu;
        uint32_t bytes = entryCount * 48;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(object->m_wheelParams_m_data, bytes);
    }
    object->m_wheelParams_m_data = 0;
    object->m_wheelParams_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    object->vtable = reinterpret_cast<const void* const*>(&hkBaseObject_vftable);
}
}   // namespace ns_hknpVehicleSuspension_dtor

// @f4 0x141e090b0  Havok/physics/physics/extensions/vehicle/suspension/default/hknpVehicleDefaultSuspension.h:41
namespace ns_hknpVehicleDefaultSuspension_operator_delete {
// src: PC_PDB_2019 0x141e090b0
// Havok's memory router keeps its heap allocator in a thread-local router; the allocator hands
// out and takes back raw blocks of memory. The object records the size it was allocated with in
// its header, so delete can return the right number of bytes.

extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);



class hknpVehicleDefaultSuspension
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);

    void* m_vtable;             // +0x00
    unsigned short m_refCount;  // +0x08
    unsigned short m_memSize;   // +0x0a
};

void hknpVehicleDefaultSuspension::operator delete(void* p, unsigned __int64 nbytes)
{
    unsigned int numBytes = (unsigned int)nbytes;
    unsigned short recorded = ((hknpVehicleDefaultSuspension*)p)->m_memSize;
    if (recorded != 0xFFFF)
        numBytes = recorded;
    hkMemoryRouter::getInstance().heap().blockFree(p, numBytes);
}
}   // namespace ns_hknpVehicleDefaultSuspension_operator_delete

// @f4 0x141e09100  Havok/physics/physics/extensions/vehicle/suspension/hknpVehicleSuspension.h:46
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleSuspension_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e09150
namespace ns_hknpVehicleDefaultSuspension_scalar_deleting_dtor {
// hknpVehicleDefaultSuspension::`scalar deleting destructor'  // src: PC_PDB_2019 0x141e09150

extern unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter.m_slotID

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);


// Allocator object (vtable pointer + implementation data)
struct Allocator
{
    AllocatorVtable* vtable;
};

// hknpVehicleDefaultSuspension base layout  // src: PDB 1.10.155
struct hknpVehicleDefaultSuspension
{
    const unsigned char* vftable;           // +0x00
    char pad[2];                            // +0x08
    unsigned short m_memSizeAndFlags;       // +0x0a (high word of the dword at 0x8)
};

hknpVehicleDefaultSuspension* hknpVehicleDefaultSuspension_dtor(hknpVehicleDefaultSuspension* self);  // hknpVehicleDefaultSuspension::~hknpVehicleDefaultSuspension  // src: PDB 1.10.155

// Calls the destructor, then frees the object's storage when the flags ask for it.
hknpVehicleDefaultSuspension* hknpVehicleDefaultSuspension_scalar_deleting_dtor(hknpVehicleDefaultSuspension* self, unsigned int flags)
{
    hknpVehicleDefaultSuspension_dtor(self);
    if ((flags & 1) != 0)
    {
        unsigned int size = 0x30;
        if (self->m_memSizeAndFlags != (unsigned short)0xffff)
            size = self->m_memSizeAndFlags;

        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, size);
    }
    return self;
}
}   // namespace ns_hknpVehicleDefaultSuspension_scalar_deleting_dtor

// @f4 0x141e09250  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleSuspension {
// src: PC_PDB_2019 0x141e09250

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleSuspension

// @f4 0x141e092a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleDefaultSuspension {
// src: PC_PDB_2019 0x141e092a0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 12u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleDefaultSuspension

// @f4 0x141e09310  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpVehicleSuspension {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09310)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpVehicleSuspension

// @f4 0x141e09370  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpVehicleDefaultSuspension {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e09370)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpVehicleDefaultSuspension

// @f4 0x142b128c0  Havok/physics/physics/classes/reflections/hknpVehicleDefaultSuspensionReflection.cpp:107
namespace ns_init_hknpVehicleDefaultSuspensionClass {
extern unsigned char hknpVehicleDefaultSuspensionClass_Members[];
extern unsigned char hknpVehicleDefaultSuspensionClass[];
extern unsigned char hknpVehicleSuspensionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultSuspensionClass()
{
    hkClass_ctor(hknpVehicleDefaultSuspensionClass, "hknpVehicleDefaultSuspension", hknpVehicleSuspensionClass, 48, 0, 0, 0, 0, hknpVehicleDefaultSuspensionClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleDefaultSuspensionClass

// @f4 0x142b12930  Havok/physics/physics/classes/reflections/hknpVehicleDefaultSuspensionReflection.cpp:149
namespace ns_init_hknpVehicleDefaultSuspensionTypeInfo {
void finishLoadedObjecthknpVehicleDefaultSuspension(void* object);
void cleanupLoadedObjecthknpVehicleDefaultSuspension(void* object);
void* getVtablehknpVehicleDefaultSuspension();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hknpVehicleDefaultSuspensionTypeInfo;

// Registers the Havok type info for hknpVehicleDefaultSuspension (src: STRING "hknpVehicleDefaultSuspension").
void init_hknpVehicleDefaultSuspensionTypeInfo()
{
    void* classInfo = getVtablehknpVehicleDefaultSuspension();
    hknpVehicleDefaultSuspensionTypeInfo.name = "hknpVehicleDefaultSuspension";
    hknpVehicleDefaultSuspensionTypeInfo.scopedName = "!hknpVehicleDefaultSuspension";
    hknpVehicleDefaultSuspensionTypeInfo.finishLoaded = finishLoadedObjecthknpVehicleDefaultSuspension;
    hknpVehicleDefaultSuspensionTypeInfo.cleanupLoaded = cleanupLoadedObjecthknpVehicleDefaultSuspension;
    hknpVehicleDefaultSuspensionTypeInfo.classInfo = classInfo;
    hknpVehicleDefaultSuspensionTypeInfo.size = 0x30;
}
}   // namespace ns_init_hknpVehicleDefaultSuspensionTypeInfo

// @f4 0x142b12990  Havok/physics/physics/classes/reflections/hknpVehicleDefaultSuspensionReflection.cpp:59
extern unsigned char hknpVehicleDefaultSuspension_WheelSpringSuspensionParametersClass_Members[];
extern unsigned char hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass()
{
    hkClass_ctor(hknpVehicleDefaultSuspensionWheelSpringSuspensionParametersClass, "hknpVehicleDefaultSuspensionWheelSpringSuspensionParameters", 0, 12, 0, 0, 0, 0, hknpVehicleDefaultSuspension_WheelSpringSuspensionParametersClass_Members, 3, 0, 0, 0, 0);
}
