// Functions of Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e000b0  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:83
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataLandscapeCollisionData()
{
}

// @f4 0x141e000c0  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:89
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataLandscapeCollisionData()
{
}

// @f4 0x141e000d0  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:140
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataOverridableSimulationInfo()
{
}

// @f4 0x141e000e0  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:146
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataOverridableSimulationInfo()
{
}

// @f4 0x141e000f0  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:194
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataParticleData()
{
}

// @f4 0x141e00100  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:200
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataParticleData()
{
}

// @f4 0x141e00110  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:268
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataCollidableTransformMap()
{
}

// @f4 0x141e00120  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:274
void hclSimClothData_CollidableTransformMap_dtor();

void cleanupLoadedObjecthclSimClothDataCollidableTransformMap(void)
{
    hclSimClothData_CollidableTransformMap_dtor();
    return;
}

// @f4 0x141e00130  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:321
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataCollidablePinchingData()
{
}

// @f4 0x141e00140  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:377
// Does nothing (an empty override or callback).
void finishLoadedObjecthclSimClothDataTransferMotionData()
{
}

// @f4 0x141e00150  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:383
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclSimClothDataTransferMotionData()
{
}

// @f4 0x141e00160  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:454
uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hclSimClothData_vftable[];

void finishLoadedObjecthclSimClothData(uint64_t p)
{
    if (!(p == 0)) {
        *reinterpret_cast<uint64_t*>((p + 0x30) - 0x30) = reinterpret_cast<uintptr_t>(hclSimClothData_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((p + 0x30));
    }
}

// @f4 0x141e00190  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:460
namespace ns_cleanupLoadedObjecthclSimClothData {
struct hclSimClothData
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthclSimClothData();
};

// Calls virtual function 0 with 0.
void hclSimClothData::cleanupLoadedObjecthclSimClothData()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthclSimClothData

// @f4 0x141e001a0  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:464
namespace ns_getVtablehclSimClothData {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object, int value);

class hclSimClothData
{
public:
    virtual void unknown000();
    uint8_t unknown008[0x28];
    uint8_t unknown030[0x150];
};

uint64_t getVtablehclSimClothData()
{
    hclSimClothData u;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.unknown030, 0);
    return *(uint64_t*)&u;
}
}   // namespace ns_getVtablehclSimClothData

// @f4 0x141e00300  Havok/cloth/cloth/simcloth/hclSimClothData.h:384
namespace ns_hclSimClothData_ctor_hkFinishLoadedObjectFlag {
struct hkStringPtr
{
	char data[0x8];
};

struct hclSimClothData
{
	void** pVtable;
	char pad08[0x28];
	hkStringPtr m_name;
};
extern void* hclSimClothData_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

hclSimClothData* hclSimClothData_ctor(hclSimClothData* apThis)
{
	apThis->pVtable = hclSimClothData_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apThis->m_name);
	return apThis;
}
}   // namespace ns_hclSimClothData_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e00330  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclConstraintSet_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclConstraintSet_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclConstraintSet_hkContainerHeapAllocator_dtor

// @f4 0x141e00390  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclSimClothPose_hkContainerHeapAllocator_dtor {
struct TargetArray {
    void* data;
    uint32_t unused;
    int32_t count;
};

struct hkMemoryAllocator {
    virtual void slot0() = 0;
    virtual void blockAlloc() = 0;
    virtual void blockFree() = 0;
    virtual void bufAlloc() = 0;
    virtual void Release(void* block, uint32_t byteCount) = 0;
};

extern char hkContainerHeapAllocator_s_alloc[8];

void hkArray_hclSimClothPose_hkContainerHeapAllocator_dtor(TargetArray* array)
{
    int32_t count = array->count;
    array->unused = 0;

    if (count >= 0) {
        reinterpret_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc).Release(array->data, ((uint32_t)count & 0x3fffffff) * 8);
        array->data = 0;
        array->count = (int32_t)0x80000000;
    } else {
        array->data = 0;
        array->count = (int32_t)0x80000000;
    }
}
}   // namespace ns_hkArray_hclSimClothPose_hkContainerHeapAllocator_dtor

// @f4 0x141e003f0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclSimClothData {
struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* Allocate(uint32_t bytes);
    virtual void Reset();
    virtual void Trim();
    virtual void Release(void* memory, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct ScratchArray
{
    void* entries;
    uint32_t size;
    int32_t capacityAndFlags;

    void hkArray_dtor_hclSimClothData();
};

inline void ReleaseScratchBuffer(void* buffer, uint32_t bytes)
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->Release(buffer, bytes);
}

void ScratchArray::hkArray_dtor_hclSimClothData()
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        ReleaseScratchBuffer(entries, (capacity & 0x3fffffff) * 8u);
    }
    entries = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hclSimClothData

// @f4 0x141e00450  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclSimClothData_ParticleData_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclSimClothData_ParticleData_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclSimClothData_ParticleData_hkContainerHeapAllocator_dtor

// @f4 0x141e004f0
namespace ns_hclSimClothData_CollidableTransformMap_dtor {
struct CollidableTransformMap;
struct hkMemoryAllocator;

struct CollidableTransformMap
{
    uint8_t pad0[0x8];
    void* m_transformIndices_m_data; // +0x8
    int m_transformIndices_m_size; // +0x10
    int m_transformIndices_m_capacityAndFlags; // +0x14
    void* m_offsets_m_data; // +0x18
    int m_offsets_m_size; // +0x20
    int m_offsets_m_capacityAndFlags; // +0x24
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hclSimClothData_CollidableTransformMap_dtor(CollidableTransformMap* apArg1)
{
    int value = apArg1->m_offsets_m_capacityAndFlags;
    apArg1->m_offsets_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_offsets_m_data, (value & 0x3fffffff) * 0x40);
    }
    apArg1->m_offsets_m_data = 0;
    apArg1->m_offsets_m_capacityAndFlags = 0x80000000;
    int value2 = (&apArg1->m_transformIndices_m_capacityAndFlags)[0];
    apArg1->m_transformIndices_m_size = 0;
    if (value2 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_transformIndices_m_data, (value2 & 0x3fffffff) * 4);
    }
    (&apArg1->m_transformIndices_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m_transformIndices_m_data = 0;
}
}   // namespace ns_hclSimClothData_CollidableTransformMap_dtor

// @f4 0x141e005e0  Havok/cloth/cloth/simcloth/hclSimClothData.h:233
namespace ns_hclSimClothData_CollidableTransformMap_operator_delete {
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




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hclSimClothData_CollidableTransformMap_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_hclSimClothData_CollidableTransformMap_operator_delete

// @f4 0x141e00620  Havok/cloth/cloth/simcloth/hclSimClothData.h:47
namespace ns_hclSimClothData_operator_delete {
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
void hclSimClothData_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclSimClothData_operator_delete

// @f4 0x141e00670
namespace ns_hclSimClothData_CollidableTransformMap_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hclSimClothData_CollidableTransformMap_dtor(void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hclSimClothData_CollidableTransformMap_scalar_deleting_dtor(void* p, uint32_t flags) {
    hclSimClothData_CollidableTransformMap_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x28);
    }
    return p;
}
}   // namespace ns_hclSimClothData_CollidableTransformMap_scalar_deleting_dtor

// @f4 0x141e006c0
namespace ns_hclSimClothData_scalar_deleting_dtor {
void hclSimClothData_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclSimClothData; REASONED destroys the object and conditionally releases its storage.
void* DeletehclSimClothData(void* object, uint32_t flags) {
    hclSimClothData_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 384 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclSimClothData_scalar_deleting_dtor

// @f4 0x141e00720  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclConstraintSet_clearAndDeallocate {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclConstraintSet_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclConstraintSet_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclConstraintSet_clearAndDeallocate

// @f4 0x141e00780  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclSimClothPose_clearAndDeallocate {
typedef void* Element;

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclSimClothPose_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclSimClothPose_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclSimClothPose_clearAndDeallocate

// @f4 0x141e007e0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclSimClothData_CollidablePinchingData_clearAndDeallocate {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclSimClothData_CollidablePinchingData_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclSimClothData_CollidablePinchingData_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclSimClothData_CollidablePinchingData_clearAndDeallocate

// @f4 0x141e00840  Havok/common/base/container/array/hkarray.inl:169
class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

struct ArrayStorage
{
    void* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArrayBase_hclSimClothData_ParticleData_clearAndDeallocate(ArrayStorage* array, MemoryAllocator* allocator)
{
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->count = 0;
    if (capacityAndFlags >= 0)
        allocator->BufferFree(array->entries, (capacityAndFlags & 0x3fffffff) * 16);

    array->entries = 0;
    array->capacityAndFlags = INT32_MIN;
}

// @f4 0x141e008e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hclConstraintSet_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclConstraintSet_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclConstraintSet_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141e00940  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hclSimClothPose_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclSimClothPose_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclSimClothPose_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141e009a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_CollidablePinchingData {
// The engine's memory manager virtual table; Deallocate is its fifth slot.  src: reasoned name
struct MemoryManagerVtbl {
    void (*unknown00)();  // 0x00
    void (*unknown08)();  // 0x08
    void (*unknown10)();  // 0x10
    void (*unknown18)();  // 0x18
    void (*Deallocate)(void* self, void* block, uint32_t size);  // 0x20
};

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];  // the memory manager object (its vtable pointer comes first)

// A heap block with its element count and a capacity whose top bit marks an owned block.  src: reasoned name
struct Buffer {
    void* data;        // 0x00
    int32_t count;     // 0x08
    int32_t capacity;  // 0x0c
};

// Releases the block when the capacity says it is owned.  src: reasoned name
void Buffer_Clear(Buffer* self)
{
    self->count = 0;
    if (self->capacity >= 0) {
        uint32_t elements = (uint32_t)self->capacity & 0x3fffffff;
        (*(MemoryManagerVtbl**)hkContainerHeapAllocator_s_alloc)->Deallocate(hkContainerHeapAllocator_s_alloc, self->data, elements * 8);
        self->data = NULL;
        self->capacity = (int32_t)0x80000000u;
        return;
    }
    self->data = NULL;
    self->capacity = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_clearAndDeallocate_CollidablePinchingData

// @f4 0x141e00a00  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ParticleData {
struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void* block, int32_t size); // slot 4
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& GetAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// An array of 16-byte items.
struct Array
{
    void hkArray_clearAndDeallocate_hclSimClothData();

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C, negative when the storage is not owned
};

// Empties the array and frees its storage.
void Array::hkArray_clearAndDeallocate_hclSimClothData()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        GetAllocator().Free(data, (capacityAndFlags & 0x3FFFFFFF) * 16);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_ParticleData

// @f4 0x142b0dd80  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:444
namespace ns_init_hclSimClothDataClass {
extern unsigned char hclSimClothDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hclSimClothDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSimClothDataClass()
{
    hkClass_ctor(hclSimClothDataClass, "hclSimClothData", hkReferencedObjectClass_2, 384, 0, 0, 0, 0, hclSimClothDataClass_Members, 24, 0, 0, 0, 11);
}
}   // namespace ns_init_hclSimClothDataClass

// @f4 0x142b0ddf0  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:311
extern unsigned char hclSimClothData_CollidablePinchingDataClass_Members[];
extern unsigned char hclSimClothDataCollidablePinchingDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSimClothDataCollidablePinchingDataClass()
{
    hkClass_ctor(hclSimClothDataCollidablePinchingDataClass, "hclSimClothDataCollidablePinchingData", 0, 8, 0, 0, 0, 0, hclSimClothData_CollidablePinchingDataClass_Members, 3, 0, 0, 0, 1);
}

// @f4 0x142b0de60  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:258
namespace ns_init_hclSimClothDataCollidableTransformMapClass {
extern unsigned char hclSimClothData_CollidableTransformMapClass_Members[];
extern unsigned char hclSimClothDataCollidableTransformMap_Default[];
extern unsigned char hclSimClothDataCollidableTransformMapClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hclSimClothDataCollidableTransformMapClass()
{
    hkClass_ctor(hclSimClothDataCollidableTransformMapClass, "hclSimClothDataCollidableTransformMap", 0, 40, 0, 0, 0, 0, hclSimClothData_CollidableTransformMapClass_Members, 3, hclSimClothDataCollidableTransformMap_Default, 0, 0, 0);
}
}   // namespace ns_init_hclSimClothDataCollidableTransformMapClass

// @f4 0x142b0ded0  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:73
extern unsigned char hclSimClothData_LandscapeCollisionDataClass_Members[];
extern unsigned char hclSimClothDataLandscapeCollisionDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimClothDataLandscapeCollisionDataClass()
{
    hkClass_ctor(hclSimClothDataLandscapeCollisionDataClass, "hclSimClothDataLandscapeCollisionData", 0, 20, 0, 0, 0, 0, hclSimClothData_LandscapeCollisionDataClass_Members, 6, 0, 0, 0, 0);
}

// @f4 0x142b0df30  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:130
namespace ns_init_hclSimClothDataOverridableSimulationInfoClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

extern hkClass hclSimClothDataOverridableSimulationInfoClass;
extern const hkClassMember hclSimClothData_OverridableSimulationInfoClass_Members[];

void init_hclSimClothDataOverridableSimulationInfoClass()
{
    hkClass_ctor(&hclSimClothDataOverridableSimulationInfoClass, "hclSimClothDataOverridableSimulationInfo", 0, 0x20,
        0, 0, 0, 0, hclSimClothData_OverridableSimulationInfoClass_Members, 7, 0, 0, 0, 1);
}
}   // namespace ns_init_hclSimClothDataOverridableSimulationInfoClass

// @f4 0x142b0dfa0  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:184
extern unsigned char hclSimClothData_ParticleDataClass_Members[];
extern unsigned char hclSimClothDataParticleDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclSimClothDataParticleDataClass()
{
    hkClass_ctor(hclSimClothDataParticleDataClass, "hclSimClothDataParticleData", 0, 16, 0, 0, 0, 0, hclSimClothData_ParticleDataClass_Members, 4, 0, 0, 0, 2);
}

// @f4 0x142b0e010  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:367
namespace ns_init_hclSimClothDataTransferMotionDataClass {
extern unsigned char hclSimClothData_TransferMotionDataClass_Members[];
extern unsigned char hclSimClothDataTransferMotionDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclSimClothDataTransferMotionDataClass()
{
    hkClass_ctor(hclSimClothDataTransferMotionDataClass, "hclSimClothDataTransferMotionData", 0, 48, 0, 0, 0, 0, hclSimClothData_TransferMotionDataClass_Members, 12, 0, 0, 0, 0);
}
}   // namespace ns_init_hclSimClothDataTransferMotionDataClass

// @f4 0x142b0e070  Havok/cloth/cloth/classes/reflections/hclSimClothDataReflection.cpp:486
namespace ns_init_hclSimClothDataTypeInfo {
struct hkClass;

// Registration record of one serializable Havok type.
struct TypeRegistration
{
    const char* name;
    const char* finishName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    const hkClass* typeClass;             // 0x20
    uint64_t size;                        // 0x28
};

extern TypeRegistration hclSimClothDataTypeInfo;

const hkClass* getVtablehclSimClothData();
void finishLoadedObjecthclSimClothData(void* object);
void cleanupLoadedObjecthclSimClothData(void* object);

// Static initializer: fills in the hclSimClothData type registration.
void init_hclSimClothDataTypeInfo()
{
    const hkClass* typeClass = getVtablehclSimClothData();
    hclSimClothDataTypeInfo.name = "hclSimClothData";
    hclSimClothDataTypeInfo.finishName = "!hclSimClothData";
    hclSimClothDataTypeInfo.finishLoaded = finishLoadedObjecthclSimClothData;
    hclSimClothDataTypeInfo.cleanupLoaded = cleanupLoadedObjecthclSimClothData;
    hclSimClothDataTypeInfo.typeClass = typeClass;
    hclSimClothDataTypeInfo.size = 0x180;
}
}   // namespace ns_init_hclSimClothDataTypeInfo
