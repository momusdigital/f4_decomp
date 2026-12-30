// Functions of Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "havok_base.h"

// @f4 0x141e02e90  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetReflection.cpp:70
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclStretchLinkConstraintSetLink()
{
}

// @f4 0x141e02ee0  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetReflection.cpp:124
namespace ns_cleanupLoadedObjecthclStretchLinkConstraintSet {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclStretchLinkConstraintSet;

struct hclStretchLinkConstraintSet
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclStretchLinkConstraintSet(hclStretchLinkConstraintSet* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclStretchLinkConstraintSet

// @f4 0x141e02f50  Havok/cloth/cloth/constraint/stretchlink/hclStretchLinkConstraintSet.h:81
// The default constructor of hclStretchLinkConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (2).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclStretchLinkConstraintSet : public hclConstraintSet {
public:
    hclStretchLinkConstraintSet();
    virtual ~hclStretchLinkConstraintSet();
};

hclStretchLinkConstraintSet::hclStretchLinkConstraintSet()
{
    type = 2;
}

// @f4 0x141e02f90  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclStretchLinkConstraintSet_Link_hkContainerHeapAllocator_dtor {
// hkArray<hclStretchLinkConstraintSet::Link, hkContainerHeapAllocator>::~hkArray  // src: PDB 1.10.155
// Frees the backing block (if owned) and returns the array to its empty state.

// The heap allocator singleton; its first member is its vtable.  // src: PDB 1.10.155
struct hkContainerHeapAllocator {
    void* vtable;
};
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

// An hkArray of 12-byte elements.  // src: PDB 1.10.155
struct hclStretchLinkConstraintSet_LinkArray {
    void* m_data;
    uint32_t m_size;
    int32_t m_capacityAndFlags;
};

// bufFree(allocator, data, byteCount) is vtable slot 4 (offset 0x20).
typedef void (*BufFreeFn)(void* allocator, void* data, uint32_t byteCount);

void hkArray_hclStretchLinkConstraintSet_Link_hkContainerHeapAllocator_dtor(hclStretchLinkConstraintSet_LinkArray* array)
{
    int capacity = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacity >= 0) {
        ((BufFreeFn*)hkContainerHeapAllocator_s_alloc.vtable)[4](&hkContainerHeapAllocator_s_alloc, array->m_data, 12u * (capacity & 0x3FFFFFFF));
        array->m_data = nullptr;
        array->m_capacityAndFlags = (int)0x80000000;
    } else {
        array->m_data = nullptr;
        array->m_capacityAndFlags = (int)0x80000000;
    }
}
}   // namespace ns_hkArray_hclStretchLinkConstraintSet_Link_hkContainerHeapAllocator_dtor

// @f4 0x141e03000
namespace ns_hclStretchLinkConstraintSet_dtor {
extern "C" void hclConstraintSet_dtor(void* self);
extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hclStretchLinkConstraintSet {
    uint8_t unk00[0x20];
    void* m_links_m_data;
    uint32_t m_links_m_size;
    int32_t m_links_m_capacityAndFlags;
};

extern "C" void hclStretchLinkConstraintSet_dtor(hclStretchLinkConstraintSet* self)
{
    int32_t cap = self->m_links_m_capacityAndFlags;
    self->m_links_m_size = 0;
    if (cap >= 0) {
        void* data = self->m_links_m_data;
        uint32_t count = static_cast<uint32_t>(cap & 0x3FFFFFFF);
        void** vtbl = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
        typedef void (*FreeFn)(void*, void*, uint32_t);
        FreeFn fn = reinterpret_cast<FreeFn>(vtbl[4]);
        fn(&hkContainerHeapAllocator_s_alloc, data, count * 12);
    }
    self->m_links_m_data = nullptr;
    self->m_links_m_capacityAndFlags = static_cast<int32_t>(0x80000000U);
    hclConstraintSet_dtor(self);
}
}   // namespace ns_hclStretchLinkConstraintSet_dtor

// @f4 0x141e03070  Havok/cloth/cloth/constraint/stretchlink/hclStretchLinkConstraintSet.h:28
namespace ns_hclStretchLinkConstraintSet_operator_delete {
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
void hclStretchLinkConstraintSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclStretchLinkConstraintSet_operator_delete

// @f4 0x141e030c0
namespace ns_hclStretchLinkConstraintSet_scalar_deleting_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct hkMemoryAllocator{virtual void v0();virtual void blockAlloc();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;hkMemoryAllocator* callback;};struct hclStretchLinkConstraintSet{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;void* field18;ArrayStorage array;void hclConstraintSet_dtor();hclStretchLinkConstraintSet* hclStretchLinkConstraintSet_scalar_deleting_dtor(unsigned);};hclStretchLinkConstraintSet* hclStretchLinkConstraintSet::hclStretchLinkConstraintSet_scalar_deleting_dtor(unsigned flags){array.release(12);hclConstraintSet_dtor();if(flags&1){unsigned bytes=size==0xffff?0x30:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace ns_hclStretchLinkConstraintSet_scalar_deleting_dtor

// @f4 0x141e03160  Havok/common/base/container/array/hkarray.inl:169
// Allocator interface that frees a block of a known size.
class SizedBlockAllocator {
public:
    virtual ~SizedBlockAllocator();
    virtual void* Allocate(uint32_t size);
    virtual void* Reallocate(void* block, uint32_t oldSize, uint32_t newSize);
    virtual void Unknown3();
    virtual void Deallocate(void* block, uint32_t size);
};

struct Point3Element {
    float x;
    float y;
    float z;
};

// An array of 12-byte elements; the capacity's top bit marks storage the array does not own.
struct Point3Array {
    Point3Element* data;
    uint32_t size;
    uint32_t capacity;
};

// src: reasoned name (empties the array and returns an owned block to the allocator)
void Point3Array_Free(Point3Array* array, SizedBlockAllocator* allocator)
{
    array->size = 0;
    if (!(array->capacity & 0x80000000)) {
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * sizeof(Point3Element));
    }
    array->data = nullptr;
    array->capacity = 0x80000000;
}

// @f4 0x141e031c0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclStretchLinkConstraintSet {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_hclStretchLinkConstraintSet(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 12);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclStretchLinkConstraintSet

// @f4 0x142b0f230  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetReflection.cpp:108
extern unsigned char hclStretchLinkConstraintSetClass_Members[];
extern unsigned char hclStretchLinkConstraintSetClass[];
extern unsigned char hclConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStretchLinkConstraintSetClass()
{
    hkClass_ctor(hclStretchLinkConstraintSetClass, "hclStretchLinkConstraintSet", hclConstraintSetClass, 48, 0, 0, 0, 0, hclStretchLinkConstraintSetClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b0f2a0  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetReflection.cpp:60
extern unsigned char hclStretchLinkConstraintSet_LinkClass_Members[];
extern unsigned char hclStretchLinkConstraintSetLinkClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStretchLinkConstraintSetLinkClass()
{
    hkClass_ctor(hclStretchLinkConstraintSetLinkClass, "hclStretchLinkConstraintSetLink", 0, 12, 0, 0, 0, 0, hclStretchLinkConstraintSet_LinkClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b0f300  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetReflection.cpp:150
extern const char* hclStretchLinkConstraintSetTypeInfo;
extern const char* hclStretchLinkConstraintSetTypeInfo_m_scopedName;
extern void* hclStretchLinkConstraintSetTypeInfo_m_finishLoadedObjectFunction;
extern void* hclStretchLinkConstraintSetTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclStretchLinkConstraintSetTypeInfo_m_vtable;
extern unsigned __int64 hclStretchLinkConstraintSetTypeInfo_m_size;
void* getVtablehclStretchLinkConstraintSet();
void finishLoadedObjecthclStretchLinkConstraintSet(void* apObject);
void cleanupLoadedObjecthclStretchLinkConstraintSet(void* apObject);

void init_hclStretchLinkConstraintSetTypeInfo()
{
	void* pType = getVtablehclStretchLinkConstraintSet();
	hclStretchLinkConstraintSetTypeInfo = "hclStretchLinkConstraintSet";
	hclStretchLinkConstraintSetTypeInfo_m_scopedName = "!hclStretchLinkConstraintSet";
	hclStretchLinkConstraintSetTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclStretchLinkConstraintSet;
	hclStretchLinkConstraintSetTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclStretchLinkConstraintSet;
	hclStretchLinkConstraintSetTypeInfo_m_vtable = pType;
	hclStretchLinkConstraintSetTypeInfo_m_size = 0x30;
}
