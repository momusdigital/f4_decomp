// Functions of Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>
#include "shared/Alloc.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e050d0  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection.cpp:72
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxFrameBatchData()
{
}

// @f4 0x141e050e0  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection.cpp:119
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxFrameSingleData()
{
}

// @f4 0x141e050f0  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection.cpp:166
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxApplyBatchData()
{
}

// @f4 0x141e05100  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection.cpp:213
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintMxApplySingleData()
{
}

// @f4 0x141e05150  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection.cpp:270
namespace ns_cleanupLoadedObjecthclVolumeConstraintMx {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclVolumeConstraintMx;

struct hclVolumeConstraintMx
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclVolumeConstraintMx(hclVolumeConstraintMx* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclVolumeConstraintMx

// @f4 0x141e05250  Havok/cloth/cloth/constraint/volume/hclVolumeConstraintMx.h:148
// The default constructor of hclVolumeConstraintMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (17).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual ~hclConstraintSet();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclVolumeConstraintMx : public hclConstraintSet {
public:
    hclVolumeConstraintMx();
    virtual ~hclVolumeConstraintMx();
};

hclVolumeConstraintMx::hclVolumeConstraintMx()
{
    type = 17;
}

// @f4 0x141e05290  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_ApplyBatchData {
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x160);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_dtor_ApplyBatchData

// @f4 0x141e05300  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_ApplySingleData {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_ApplySingleData(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_ApplySingleData

// @f4 0x141e05360  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_FrameBatchData {
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x160);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_dtor_FrameBatchData

// @f4 0x141e053d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_FrameSingleData {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_FrameSingleData(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_FrameSingleData

// @f4 0x141e05470
namespace ns_hclVolumeConstraintMx_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct hclVolumeConstraintMx{unsigned char base[0x20];ArrayStorage d,c,b,a;void hclConstraintSet_dtor();void hclVolumeConstraintMx_dtor();};
void hclVolumeConstraintMx::hclVolumeConstraintMx_dtor(){a.release(32);b.release(352);c.release(32);d.release(352);hclConstraintSet_dtor();}
}   // namespace ns_hclVolumeConstraintMx_dtor

// @f4 0x141e05590  Havok/cloth/cloth/constraint/volume/hclVolumeConstraintMx.h:42
namespace ns_hclVolumeConstraintMx_operator_delete {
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
void hclVolumeConstraintMx_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclVolumeConstraintMx_operator_delete

// @f4 0x141e055e0
namespace ns_hclVolumeConstraintMx_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkMemoryAllocator
{
    virtual void* Allocate(int32_t size);
    virtual void* AllocateAligned(int32_t size);
    virtual void Free(void* memory, int32_t size);
};

struct HavokMemoryRouter
{
    struct AllocatorState { void* allocator; void* start; void* cursor; void* end; };
    AllocatorState stack;
    AllocatorState temporary;
    hkMemoryAllocator* debugAllocator;
    hkMemoryAllocator* solverAllocator;
    hkMemoryAllocator* timerAllocator;
    hkMemoryAllocator* heap;
};

struct hclVolumeConstraintMx
{
    void* dispatch;
    uint16_t references;
    uint16_t allocationSize;
    hclVolumeConstraintMx* hclVolumeConstraintMx_scalar_deleting_dtor(uint32_t flags);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
void hclVolumeConstraintMx_dtor(hclVolumeConstraintMx* constraint);

hclVolumeConstraintMx* hclVolumeConstraintMx::hclVolumeConstraintMx_scalar_deleting_dtor(uint32_t flags)
{
    hclVolumeConstraintMx_dtor(this);
    if (flags & 1)
    {
        const uint16_t allocation = allocationSize;
        int32_t size = 0x60;
        if (allocation != 0xffff)
            size = allocation;
        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->Free(this, size);
    }
    return this;
}
}   // namespace ns_hclVolumeConstraintMx_scalar_deleting_dtor

// @f4 0x141e05640  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclVolumeConstraintMx_ApplyBatchData_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual void Method0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *memory, int size);
};

struct ArrayStorage
{
    void *data;
    int size;
    int capacity;
};

void hkArrayBase_hclVolumeConstraintMx_ApplyBatchData_clearAndDeallocate(ArrayStorage *array, hkMemoryAllocator *alloc)
{
    int capacity = array->capacity;
    array->size = 0;
    if (capacity >= 0) {
        alloc->Free(array->data, (capacity & 0x3fffffff) * 0x160);
    }
    array->data = 0;
    array->capacity = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hclVolumeConstraintMx_ApplyBatchData_clearAndDeallocate

// @f4 0x141e056a0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclVolumeConstraintMx_ApplySingleData_clearAndDeallocate {
struct ApplySingleData { const char* name; int type; const char* valueClass; int flags; };
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    ApplySingleData* data;
    int count;
    int capacity;
    void hkArrayBase_hclVolumeConstraintMx_ApplySingleData_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclVolumeConstraintMx_ApplySingleData_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(ApplySingleData));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclVolumeConstraintMx_ApplySingleData_clearAndDeallocate

// @f4 0x141e05700  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclVolumeConstraintMx_FrameBatchData_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* buffer, int32_t numBytes);
};

struct FrameBatchData
{
    unsigned char unknown000[0x160];
};

class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_hclVolumeConstraintMx_FrameBatchData_clearAndDeallocate(hkMemoryAllocator& allocator);

    FrameBatchData* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_hclVolumeConstraintMx_FrameBatchData_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
    {
        alloc.bufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(FrameBatchData));
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
    else
    {
        _data = 0;
        _capacityAndFlags = kDontDeallocate;
    }
}
}   // namespace ns_hkArrayBase_hclVolumeConstraintMx_FrameBatchData_clearAndDeallocate

// @f4 0x141e05760  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclVolumeConstraintMx_FrameSingleData_clearAndDeallocate {
struct FrameSingleData { const char* name; int type; const char* valueClass; int flags; };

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
    FrameSingleData* data;
    int count;
    int capacity;
    void hkArrayBase_hclVolumeConstraintMx_FrameSingleData_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclVolumeConstraintMx_FrameSingleData_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(FrameSingleData));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclVolumeConstraintMx_FrameSingleData_clearAndDeallocate

// @f4 0x141e05800  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ApplyBatchData {
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x160);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_clearAndDeallocate_ApplyBatchData

// @f4 0x141e05870  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ApplySingleData {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_ApplySingleData(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_ApplySingleData

// @f4 0x141e058d0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_FrameBatchData {
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Array {
    void* data;
    int32_t size;
    int32_t capAndFlags;

    // Resets element count to zero and deallocates owned array storage.
    // src: reasoned name
    void ClearAndDeallocate();
};

void Array::ClearAndDeallocate() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (cap & 0x3fffffff) * 0x160);
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    } else {
        data = 0;
        capAndFlags = (int32_t)0x80000000u;
    }
}
}   // namespace ns_hkArray_clearAndDeallocate_FrameBatchData

// @f4 0x141e05940  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_FrameSingleData {
struct hkMemoryAllocator
{
    virtual void ReservedSlot0();
    virtual void ReservedSlot1();
    virtual void ReservedSlot2();
    virtual void ReservedSlot3();
    virtual void FreeBlock(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct EntryBuffer
{
    void* entries;
    uint32_t count;
    int32_t capacityFlags;

    void hkArray_clearAndDeallocate_FrameSingleData();
};

inline void FreeEntries(void* entries, uint32_t bytes)
{
    hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
    allocator->FreeBlock(entries, bytes);
}

void EntryBuffer::hkArray_clearAndDeallocate_FrameSingleData()
{
    const int32_t flags = capacityFlags;
    count = 0;
    if (flags >= 0)
    {
        const uint32_t capacity = flags & 0x3fffffffu;
        FreeEntries(entries, capacity * 32);
    }
    entries = 0;
    capacityFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_FrameSingleData

// @f4 0x142b10110  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection.cpp:156
namespace ns_init_hclVolumeConstraintMxApplyBatchDataClass {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass hclVolumeConstraintMxApplyBatchDataClass;
extern const HkClassMember hclVolumeConstraintMx_ApplyBatchDataClass_Members[];

HkClass* hkClass_ctor(HkClass* descriptor, const char* name, const HkClass* parent,
                      int32_t objectSize, const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hclVolumeConstraintMxApplyBatchDataClass()
{
    hkClass_ctor(&hclVolumeConstraintMxApplyBatchDataClass, "hclVolumeConstraintMxApplyBatchData", 0, 0x160,
                  0, 0, 0, 0, hclVolumeConstraintMx_ApplyBatchDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclVolumeConstraintMxApplyBatchDataClass

// @f4 0x142b10170  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection.cpp:203
namespace ns_init_hclVolumeConstraintMxApplySingleDataClass {
extern unsigned char hclVolumeConstraintMx_ApplySingleDataClass_Members[];
extern unsigned char hclVolumeConstraintMxApplySingleDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclVolumeConstraintMxApplySingleDataClass()
{
    hkClass_ctor(hclVolumeConstraintMxApplySingleDataClass, "hclVolumeConstraintMxApplySingleData", 0, 32, 0, 0, 0, 0, hclVolumeConstraintMx_ApplySingleDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclVolumeConstraintMxApplySingleDataClass

// @f4 0x142b101d0  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection.cpp:254
namespace ns_init_hclVolumeConstraintMxClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hclVolumeConstraintMxClass;
extern const hkClass hclConstraintSetClass;
extern const hkClassMember hclVolumeConstraintMxClass_Members;

hkClass* hkClass_ctor(hkClass* destination, const char* name, const hkClass* parent, int objectSize,
                     const hkClass* const* interfaces, int interfaceCount, const hkClassEnum* enums,
                     int enumCount, const hkClassMember* members, int memberCount, const void* defaults,
                     const hkCustomAttributes* attributes, unsigned int flags, int version);

// src: string "hclVolumeConstraintMx" in the reflection descriptor.
void InitializeHclVolumeConstraintMxClass()
{
    hkClass_ctor(&hclVolumeConstraintMxClass, "hclVolumeConstraintMx", &hclConstraintSetClass, 0x60,
                 nullptr, 0, nullptr, 0, &hclVolumeConstraintMxClass_Members, 4, nullptr, nullptr, 0, 0);
}
}   // namespace ns_init_hclVolumeConstraintMxClass

// @f4 0x142b10240  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection.cpp:62
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hclVolumeConstraintMx_FrameBatchDataClass_Members[];
extern unsigned char hclVolumeConstraintMxFrameBatchDataClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hclVolumeConstraintMxFrameBatchDataClass()
{
    hkClass_ctor(hclVolumeConstraintMxFrameBatchDataClass, "hclVolumeConstraintMxFrameBatchData", 0, 352,
                  0, 0, 0, 0, hclVolumeConstraintMx_FrameBatchDataClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b102a0  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection.cpp:109
namespace ns_init_hclVolumeConstraintMxFrameSingleDataClass {
extern unsigned char hclVolumeConstraintMx_FrameSingleDataClass_Members[];
extern unsigned char hclVolumeConstraintMxFrameSingleDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclVolumeConstraintMxFrameSingleDataClass()
{
    hkClass_ctor(hclVolumeConstraintMxFrameSingleDataClass, "hclVolumeConstraintMxFrameSingleData", 0, 32, 0, 0, 0, 0, hclVolumeConstraintMx_FrameSingleDataClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclVolumeConstraintMxFrameSingleDataClass

// @f4 0x142b10300  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintMxReflection.cpp:296
namespace ns_init_hclVolumeConstraintMxTypeInfo {
extern const char* hclVolumeConstraintMxTypeInfo;
extern const char* hclVolumeConstraintMxTypeInfo_m_scopedName;
extern void* hclVolumeConstraintMxTypeInfo_m_finishLoadedObjectFunction;
extern void* hclVolumeConstraintMxTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclVolumeConstraintMxTypeInfo_m_vtable;
extern unsigned __int64 hclVolumeConstraintMxTypeInfo_m_size;
void* getVtablehclVolumeConstraintMx();
void finishLoadedObjecthclVolumeConstraintMx(void* apObject);
void cleanupLoadedObjecthclVolumeConstraintMx(void* apObject);

void init_hclVolumeConstraintMxTypeInfo()
{
	void* pType = getVtablehclVolumeConstraintMx();
	hclVolumeConstraintMxTypeInfo = "hclVolumeConstraintMx";
	hclVolumeConstraintMxTypeInfo_m_scopedName = "!hclVolumeConstraintMx";
	hclVolumeConstraintMxTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclVolumeConstraintMx;
	hclVolumeConstraintMxTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclVolumeConstraintMx;
	hclVolumeConstraintMxTypeInfo_m_vtable = pType;
	hclVolumeConstraintMxTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hclVolumeConstraintMxTypeInfo
