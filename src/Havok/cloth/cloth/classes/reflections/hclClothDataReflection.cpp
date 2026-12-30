// Functions of Havok/cloth/cloth/classes/reflections/hclClothDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x141df8eb0  Havok/cloth/cloth/classes/reflections/hclClothDataReflection.cpp:104
namespace ns_hclClothData_staticClass {
extern char hclClothDataClass;

class BGSProcedureRangeExecState
{
public:
    const void* hclClothData_staticClass() const;
};

const void* BGSProcedureRangeExecState::hclClothData_staticClass() const
{
    return &hclClothDataClass;
}
}   // namespace ns_hclClothData_staticClass

// @f4 0x141df8ec0  Havok/cloth/cloth/classes/reflections/hclClothDataReflection.cpp:111
namespace ns_finishLoadedObjecthclClothData {
uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hclClothData_vftable[];

void finishLoadedObjecthclClothData(uint64_t p)
{
    if (!(p == 0)) {
        *reinterpret_cast<uint64_t*>((p + 16) - 0x10) = reinterpret_cast<uintptr_t>(hclClothData_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((p + 16));
    }
}
}   // namespace ns_finishLoadedObjecthclClothData

// @f4 0x141df8ef0  Havok/cloth/cloth/classes/reflections/hclClothDataReflection.cpp:117
namespace ns_cleanupLoadedObjecthclClothData {
struct hclClothData
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthclClothData();
};

// Calls virtual function 0 with 0.
void hclClothData::cleanupLoadedObjecthclClothData()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthclClothData

// @f4 0x141df8f00  Havok/cloth/cloth/classes/reflections/hclClothDataReflection.cpp:121
namespace ns_getVtablehclClothData {
// src: PC_PDB_2019 0x141df8f00
extern uint8_t hclClothData_vftable[];
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* self, uint32_t flag);

struct Obj
{
    uint64_t vtablePtr;   // 0x00 -> rsp+0x20
    uint8_t pad[0x10];    // 0x08..0x17
    uint8_t tail[0x60];   // 0x18..0x77
};

uint64_t getVtablehclClothData()
{
    Obj u;
    u.vtablePtr = (uint64_t)hclClothData_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.pad[8], 0);
    return u.vtablePtr;
}
}   // namespace ns_getVtablehclClothData

// @f4 0x141df9050  Havok/cloth/cloth/cloth/hclClothData.h:224
extern void* hclClothData_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

void** hclClothData_ctor(void** apThis)
{
	*apThis = hclClothData_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(apThis + 2);
	return apThis;
}

// @f4 0x141df9080  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclBufferDefinition_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclBufferDefinition_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclBufferDefinition_hkContainerHeapAllocator_dtor

// @f4 0x141df90e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclClothState_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclClothState_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclClothState_hkContainerHeapAllocator_dtor

// @f4 0x141df9140  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclOperator_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclOperator_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclOperator_hkContainerHeapAllocator_dtor

// @f4 0x141df91a0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclSimClothData_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclSimClothData_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclSimClothData_hkContainerHeapAllocator_dtor

// @f4 0x141df9200  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclTransformSetDefinition_hkContainerHeapAllocator_dtor {
// hkContainerHeapAllocator::s_alloc — first field is the vtable pointer // src: reasoned
struct hkContainerHeapAllocator_s {
    void* vtable;
};

extern hkContainerHeapAllocator_s hkContainerHeapAllocator_s_alloc;

// hkArray<hclTransformSetDefinition const*,hkContainerHeapAllocator>::~hkArray // src: PDB 1.10.155
void hkArray_hclTransformSetDefinition_hkContainerHeapAllocator_dtor(void* _this) {
    // hkArray layout: m_data (0x0), m_size (0x8), m_capacityAndFlags (0xC) // src: reasoned
    void** m_data = (void**)_this;
    int32_t* m_size = (int32_t*)((uint8_t*)_this + 8);
    int32_t* m_capacityAndFlags = (int32_t*)((uint8_t*)_this + 0xC);

    int32_t capacityAndFlags = *m_capacityAndFlags;
    *m_size = 0;

    if (capacityAndFlags >= 0) {
        void* data = *m_data;
        // bufFree via vtable[4] (offset 0x20), this=&hkContainerHeapAllocator_s_alloc // src: reasoned
        void** vtable = (void**)hkContainerHeapAllocator_s_alloc.vtable;
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(data, (capacityAndFlags & 0x3FFFFFFF) * 8);
        *m_data = 0;
        *m_capacityAndFlags = 0x80000000;
    } else {
        *m_data = 0;
        *m_capacityAndFlags = 0x80000000;
    }
}
}   // namespace ns_hkArray_hclTransformSetDefinition_hkContainerHeapAllocator_dtor

// @f4 0x141df92c0  Havok/cloth/cloth/cloth/hclClothData.h:36
namespace ns_hclClothData_operator_delete {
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
void hclClothData_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclClothData_operator_delete

// @f4 0x141df9310
namespace ns_hclClothData_scalar_deleting_dtor {
void hclClothData_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclClothData; REASONED destroys the object and conditionally releases its storage.
void* DeletehclClothData(void* object, uint32_t flags) {
    hclClothData_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 128 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclClothData_scalar_deleting_dtor

// @f4 0x141df9370  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclBufferDefinition_clearAndDeallocate {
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
    void hkArrayBase_hclBufferDefinition_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclBufferDefinition_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclBufferDefinition_clearAndDeallocate

// @f4 0x141df93d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclClothState_clearAndDeallocate {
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
    void hkArrayBase_hclClothState_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclClothState_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclClothState_clearAndDeallocate

// @f4 0x141df9430  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclOperator_clearAndDeallocate {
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
    void hkArrayBase_hclOperator_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclOperator_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclOperator_clearAndDeallocate

// @f4 0x141df9490  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclSimClothData_clearAndDeallocate {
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
    void hkArrayBase_hclSimClothData_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclSimClothData_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclSimClothData_clearAndDeallocate

// @f4 0x141df94f0  Havok/common/base/container/array/hkarray.inl:169
// The heap interface the array frees its block through.
struct MemoryHeap
{
    virtual ~MemoryHeap();
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void* Reallocate(void* block, size_t size, uint32_t alignment);
    virtual void ContainsBlockImpl();
    virtual void Deallocate(void* block, uint32_t size);
};

// A dynamic array of pointers whose block comes from a caller-supplied heap. The top bit of the
// capacity word marks a block the array does not own.
struct HeapPointerArray
{
    void** data;        // 00
    uint32_t size;      // 08
    int32_t capacity;   // 0C

    void hkArrayBase_hclTransformSetDefinition_clearAndDeallocate(MemoryHeap* heap);
};

// Empties the array and returns its block to the heap when the array owns it.
void HeapPointerArray::hkArrayBase_hclTransformSetDefinition_clearAndDeallocate(MemoryHeap* heap)
{
    size = 0;
    if (capacity >= 0) {
        heap->Deallocate(data, static_cast<uint32_t>(capacity & 0x3fffffff) * 8u);
    }
    data = 0;
    capacity = static_cast<int32_t>(0x80000000);
}

// @f4 0x141df95a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hclBufferDefinition_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclBufferDefinition_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclBufferDefinition_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141df9600  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hclClothState_hkContainerHeapAllocator_clearAndDeallocate {
// hkArray of 8-byte elements: clears the size and, when the storage is heap-allocated (capacity flag clear), frees
// it through the container heap allocator; leaves the array empty with the "don't free" flag set.

class hkContainerHeapAllocator
{
public:
	virtual void Unk00() = 0;
	virtual void blockAlloc() = 0;
	virtual void blockFree() = 0;
	virtual void bufAlloc() = 0;
	virtual void BufFree(void* a_ptr, int32_t a_numBytes) = 0;  // 0x20
};

extern uint64_t hkContainerHeapAllocator_s_alloc;

struct Element8
{
	uint64_t unk00;  // 00
};

struct hkArray8
{
	void hkArray_hclClothState_hkContainerHeapAllocator_clearAndDeallocate();

	Element8* data;                 // 00
	int32_t size;                    // 08
	int32_t capacityAndFlags;        // 0C
};

void hkArray8::hkArray_hclClothState_hkContainerHeapAllocator_clearAndDeallocate()
{
	size = 0;
	if (capacityAndFlags >= 0)
		reinterpret_cast<hkContainerHeapAllocator*>(&hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(Element8));
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hclClothState_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141df9660  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hclOperator_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclOperator_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclOperator_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141df96c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hclSimClothData_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclSimClothData_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclSimClothData_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141df9720  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclTransformSetDefinition {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hclTransformSetDefinition(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclTransformSetDefinition

// @f4 0x142b0bcd0  Havok/cloth/cloth/classes/reflections/hclClothDataReflection.cpp:101
namespace ns_init_hclClothDataClass {
extern unsigned char hclClothDataEnums[];
extern unsigned char hclClothDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hclClothDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclClothDataClass()
{
    hkClass_ctor(hclClothDataClass, "hclClothData", hkReferencedObjectClass_2, 128, 0, 0, hclClothDataEnums, 1, hclClothDataClass_Members, 8, 0, 0, 0, 1);
}
}   // namespace ns_init_hclClothDataClass

// @f4 0x142b0bd50  Havok/cloth/cloth/classes/reflections/hclClothDataReflection.cpp:84
extern uint64_t hclClothDataPlatformEnum;
extern uint64_t hclClothDataClass_Members_7_m_enum;

// src: REASONED; Copies the static scalar value.
void init_hclClothDataClass_Members() {
    hclClothDataClass_Members_7_m_enum = hclClothDataPlatformEnum;
}

// @f4 0x142b0bd60  Havok/cloth/cloth/classes/reflections/hclClothDataReflection.cpp:143
namespace ns_init_hclClothDataTypeInfo {
extern const void* hclClothDataTypeInfo;
extern const void* hclClothDataTypeInfo_m_scopedName;
extern void (*hclClothDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclClothDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclClothDataTypeInfo_m_vtable;
extern unsigned __int64 hclClothDataTypeInfo_m_size;
extern char str_hclClothData[];
extern char str_hclClothData_2[];
void* getVtablehclClothData();
void finishLoadedObjecthclClothData();
void cleanupLoadedObjecthclClothData();

void init_hclClothDataTypeInfo()
{
	void* pResult = getVtablehclClothData();
	hclClothDataTypeInfo = str_hclClothData;
	hclClothDataTypeInfo_m_scopedName = str_hclClothData_2;
	hclClothDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclClothData;
	hclClothDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclClothData;
	hclClothDataTypeInfo_m_vtable = pResult;
	hclClothDataTypeInfo_m_size = 0x80;
}
}   // namespace ns_init_hclClothDataTypeInfo
