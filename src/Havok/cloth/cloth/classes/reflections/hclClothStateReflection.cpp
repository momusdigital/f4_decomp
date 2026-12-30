// Functions of Havok/cloth/cloth/classes/reflections/hclClothStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <limits.h>
#include <xmmintrin.h>
#include "shared/ContainerAllocator.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141df9800  Havok/cloth/cloth/classes/reflections/hclClothStateReflection.cpp:72
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclClothStateBufferAccess()
{
}

// @f4 0x141df9810  Havok/cloth/cloth/classes/reflections/hclClothStateReflection.cpp:118
// Does nothing (an empty override or callback).
void finishLoadedObjecthclClothStateTransformSetAccess()
{
}

// @f4 0x141df9820  Havok/cloth/cloth/classes/reflections/hclClothStateReflection.cpp:124
namespace ns_cleanupLoadedObjecthclClothStateTransformSetAccess {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hclTransformSetUsage_dtor(void*);

void cleanupLoadedObjecthclClothStateTransformSetAccess(Object* p)
{
    hclTransformSetUsage_dtor(&p->m8);
}
}   // namespace ns_cleanupLoadedObjecthclClothStateTransformSetAccess

// @f4 0x141df9830  Havok/cloth/cloth/classes/reflections/hclClothStateReflection.cpp:176
namespace ns_finishLoadedObjecthclClothState {
uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hclClothState_vftable[];

void finishLoadedObjecthclClothState(uint64_t p)
{
    if (!(p == 0)) {
        *reinterpret_cast<uint64_t*>((p + 16) - 0x10) = reinterpret_cast<uintptr_t>(hclClothState_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((p + 16));
    }
}
}   // namespace ns_finishLoadedObjecthclClothState

// @f4 0x141df9860  Havok/cloth/cloth/classes/reflections/hclClothStateReflection.cpp:182
namespace ns_cleanupLoadedObjecthclClothState {
struct hclClothState
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthclClothState();
};

// Calls virtual function 0 with 0.
void hclClothState::cleanupLoadedObjecthclClothState()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthclClothState

// @f4 0x141df9870  Havok/cloth/cloth/classes/reflections/hclClothStateReflection.cpp:186
namespace ns_getVtablehclClothState {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object, int value);

class hclClothState
{
public:
    virtual void unknown000();
    uint8_t unknown008[0x08];
    uint8_t unknown010[0x50];
};

const void* getVtablehclClothState()
{
    hclClothState u;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.unknown010, 0);
    return *(const void**)&u;
}
}   // namespace ns_getVtablehclClothState

// @f4 0x141df98b0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hclClothState_TransformSetAccess {
// src: modding community (hkMemoryAllocator: blockFree in slot 4)
class hkMemoryAllocator
{
public:
    virtual void Unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BlockFree(void* block, int32_t bytes); // slot 4
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // the heap allocator

// The heap allocator (through a reference, so calls stay virtual).
inline hkMemoryAllocator& GetHeapAllocator() { return hkContainerHeapAllocator_s_alloc; }

// src: reasoned (a 72-byte element)
struct Element
{
    uint8_t data[0x48];
};

void hclTransformSetUsage_TransformTracker_dtor(Element* element); // destroys an element

// src: modding community (hkArray: data, size, capacity and flags)
struct LocalHkArray
{
    Element* data;             // 0x00
    int32_t            size;             // 0x08
    int32_t            capacityAndFlags; // 0x0C
    uint64_t           unk10[2];
};

// src: reasoned
struct TransformSetAccess
{
    void hkArrayUtil_destruct_hclClothState_TransformSetAccess(int32_t count);

    uint8_t           unk00[0x10];
    LocalHkArray arrays[1]; // 0x10
};

// Destroys the first count arrays, last first: their elements (last first), then their storage.
void TransformSetAccess::hkArrayUtil_destruct_hclClothState_TransformSetAccess(int32_t n)
{
    int32_t last = n - 1;
    int64_t i = last;
    if (last >= 0)
    {
        LocalHkArray* a = &arrays[i];
        do
        {
            Element* data = a->data;
            for (int32_t j = a->size - 1; j >= 0; --j)
            {
                hclTransformSetUsage_TransformTracker_dtor(&data[j]);
            }
            a->size = 0;
            if (a->capacityAndFlags >= 0)
            {
                GetHeapAllocator().BlockFree(a->data, (a->capacityAndFlags & 0x3FFFFFFF) * sizeof(Element));
            }
            a->data = NULL;
            a->capacityAndFlags = 0x80000000;
            --a;
        } while (--i >= 0);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hclClothState_TransformSetAccess

// @f4 0x141df99e0  Havok/cloth/cloth/state/hclClothState.h:104
extern void* hclClothState_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

void** hclClothState_ctor(void** apThis)
{
	*apThis = hclClothState_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(apThis + 2);
	return apThis;
}

// @f4 0x141df9a20  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclClothState_BufferAccess_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclClothState_BufferAccess_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclClothState_BufferAccess_hkContainerHeapAllocator_dtor

// @f4 0x141df9a80  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclClothState_TransformSetAccess_hkContainerHeapAllocator_dtor {

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline ContainerAllocator& GetAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// A 0x48-byte item with a destructor.
struct Item
{
    ~Item() { hclTransformSetUsage_TransformTracker_dtor(); }
    void hclTransformSetUsage_TransformTracker_dtor(); // destructor

    uint8_t unk00[0x48];
};

// A Havok-style array: capacityAndFlags is negative when the storage is not owned.
template <class T>
struct Array
{
    void ClearAndDeallocate()
    {
        T* items = data;
        for (int32_t i = size - 1; i >= 0; --i)
        {
            items[i].~T();
        }
        size = 0;
        if (capacityAndFlags >= 0)
        {
            GetAllocator().Free(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
        }
        data = NULL;
        capacityAndFlags = 0x80000000;
    }

    T*      data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

struct Entry
{
    ~Entry() { items.ClearAndDeallocate(); }

    uint64_t                        unk00;
    uint64_t                        unk08;
    Array<Item> items; // 0x10
};

struct Table
{
    void hkArray_hclClothState_TransformSetAccess_hkContainerHeapAllocator_dtor();

    Array<Entry> entries; // 0x00
};

// Destroys every entry and frees the storage.
void Table::hkArray_hclClothState_TransformSetAccess_hkContainerHeapAllocator_dtor()
{
    Entry* items = entries.data;
    for (int32_t i = entries.size - 1; i >= 0; --i)
    {
        items[i].~Entry();
    }
    entries.size = 0;
    if (entries.capacityAndFlags >= 0)
    {
        GetAllocator().Free(entries.data, (entries.capacityAndFlags & 0x3FFFFFFF) * sizeof(Entry));
    }
    entries.data = NULL;
    entries.capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_hclClothState_TransformSetAccess_hkContainerHeapAllocator_dtor

// @f4 0x141df9bb0  Havok/cloth/cloth/state/hclClothState.inl:15
namespace ns_hclClothState_dtor {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;extern void* hclClothState_vftable[];extern void* hkBaseObject_vftable[];
struct Element72{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void hclTransformSetUsage_TransformTracker_dtor();~Element72(){hclTransformSetUsage_TransformTracker_dtor();}};
template<class T>struct Array{T* data;int count,capacity;void Clear(){T* start=data;for(int i=count-1;i>=0;--i)start[i].~T();count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000u;}};
struct Element32{void* p0;void* p8;Array<Element72> nested;~Element32(){nested.Clear();}};
struct Element16{void* p0;void* p8;};struct Part{void* p;void hkStringPtr_dtor();};struct hclClothState{void* vtable;void* p8;Part part;Array<int> a;Array<Element16> b;Array<Element32> c;Array<int> d;void hclClothState_dtor();};
void hclClothState::hclClothState_dtor(){vtable=hclClothState_vftable;d.Clear();Element32* start=c.data;for(int i=c.count-1;i>=0;--i)start[i].~Element32();c.count=0;if(c.capacity>=0)hkContainerHeapAllocator_s_alloc.Free(c.data,(c.capacity&0x3fffffff)*sizeof(Element32));c.data=0;c.capacity=0x80000000u;b.Clear();a.Clear();part.hkStringPtr_dtor();vtable=hkBaseObject_vftable;}
}   // namespace ns_hclClothState_dtor

// @f4 0x141df9da0  Havok/cloth/cloth/state/hclClothState.h:74
namespace ns_hclClothState_TransformSetAccess_operator_delete {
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
void hclClothState_TransformSetAccess_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hclClothState_TransformSetAccess_operator_delete

// @f4 0x141df9de0  Havok/cloth/cloth/state/hclClothState.h:30
namespace ns_hclClothState_operator_delete {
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
void hclClothState_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclClothState_operator_delete

// @f4 0x141df9e80
namespace ns_hclClothState_scalar_deleting_dtor {
void hclClothState_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclClothState; REASONED destroys the object and conditionally releases its storage.
void* DeletehclClothState(void* object, uint32_t flags) {
    hclClothState_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 88 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclClothState_scalar_deleting_dtor

// @f4 0x141df9ee0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclClothState_BufferAccess_clearAndDeallocate {
struct BufferAccess { void* agent; void* collidable; };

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
    BufferAccess* data;
    int count;
    int capacity;
    void hkArrayBase_hclClothState_BufferAccess_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclClothState_BufferAccess_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(BufferAccess));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclClothState_BufferAccess_clearAndDeallocate

// @f4 0x141df9f40  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclClothState_TransformSetAccess_clearAndDeallocate {
struct hkMemoryAllocator;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(hkMemoryAllocator*,void*,int);};struct hkMemoryAllocator{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;extern void* hclClothState_vftable[];extern void* hkBaseObject_vftable[];
struct Element72{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void hclTransformSetUsage_TransformTracker_dtor();~Element72(){hclTransformSetUsage_TransformTracker_dtor();}};
template<class T>struct Array{T* data;int count,capacity;void Clear(){T* start=data;for(int i=count-1;i>=0;--i)start[i].~T();count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000u;}};
struct TransformSetAccess{void* p0;void* p8;Array<Element72> nested;~TransformSetAccess(){nested.Clear();}};
struct Object{TransformSetAccess* data;int count,capacity;void hkArrayBase_hclClothState_TransformSetAccess_clearAndDeallocate(hkMemoryAllocator*);};
void Object::hkArrayBase_hclClothState_TransformSetAccess_clearAndDeallocate(hkMemoryAllocator*alloc){TransformSetAccess*start=data;for(int i=count-1;i>=0;--i)start[i].~TransformSetAccess();count=0;if(capacity>=0)alloc->Free(data,(capacity&0x3fffffff)*sizeof(TransformSetAccess));data=0;capacity=0x80000000u;}
}   // namespace ns_hkArrayBase_hclClothState_TransformSetAccess_clearAndDeallocate

// @f4 0x141dfa060  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hclClothState_TransformSetAccess_clear {
struct Heap;struct HeapVtable{void* v0;void* v1;void* v2;void* v3;void (*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int n){vtable->Free(this,p,n);}};extern Heap hkContainerHeapAllocator_s_alloc;extern void* hclClothState_vftable[];extern void* hkBaseObject_vftable[];
struct Element72{void* p0;void* p8;void* p10;void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void hclTransformSetUsage_TransformTracker_dtor();~Element72(){hclTransformSetUsage_TransformTracker_dtor();}};
template<class T>struct Array{T* data;int count,capacity;void Clear(){T* start=data;for(int i=count-1;i>=0;--i)start[i].~T();count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000u;}};
struct TransformSetAccess{void* p0;void* p8;Array<Element72> nested;~TransformSetAccess(){nested.Clear();}};
struct Object{TransformSetAccess* data;int count,capacity;void hkArrayBase_hclClothState_TransformSetAccess_clear();};
void Object::hkArrayBase_hclClothState_TransformSetAccess_clear(){TransformSetAccess*start=data;for(int i=count-1;i>=0;--i)start[i].~TransformSetAccess();count=0;}
}   // namespace ns_hkArrayBase_hclClothState_TransformSetAccess_clear

// @f4 0x141dfa140  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_BufferAccess {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_BufferAccess(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_BufferAccess

// @f4 0x141dfa1a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_TransformSetAccess {

extern ContainerAllocator hkContainerHeapAllocator_s_alloc;

inline ContainerAllocator& GetAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// A 0x48-byte item with a destructor.
struct Item
{
    ~Item() { hclTransformSetUsage_TransformTracker_dtor(); }
    void hclTransformSetUsage_TransformTracker_dtor(); // destructor

    uint8_t unk00[0x48];
};

// A Havok-style array: capacityAndFlags is negative when the storage is not owned.
template <class T>
struct Array
{
    void ClearAndDeallocate()
    {
        T* items = data;
        for (int32_t i = size - 1; i >= 0; --i)
        {
            items[i].~T();
        }
        size = 0;
        if (capacityAndFlags >= 0)
        {
            GetAllocator().Free(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
        }
        data = NULL;
        capacityAndFlags = 0x80000000;
    }

    T*      data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C
};

struct Entry
{
    ~Entry() { items.ClearAndDeallocate(); }

    uint64_t                        unk00;
    uint64_t                        unk08;
    Array<Item> items; // 0x10
};

struct Table
{
    void hkArray_clearAndDeallocate_TransformSetAccess();

    Array<Entry> entries; // 0x00
};

// Destroys every entry and frees the storage.
void Table::hkArray_clearAndDeallocate_TransformSetAccess()
{
    Entry* items = entries.data;
    for (int32_t i = entries.size - 1; i >= 0; --i)
    {
        items[i].~Entry();
    }
    entries.size = 0;
    if (entries.capacityAndFlags >= 0)
    {
        GetAllocator().Free(entries.data, (entries.capacityAndFlags & 0x3FFFFFFF) * sizeof(Entry));
    }
    entries.data = NULL;
    entries.capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_TransformSetAccess

// @f4 0x142b0bdc0  Havok/cloth/cloth/classes/reflections/hclClothStateReflection.cpp:62
namespace ns_init_hclClothStateBufferAccessClass {
extern unsigned char hclClothState_BufferAccessClass_Members[];
extern unsigned char hclClothStateBufferAccessClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclClothStateBufferAccessClass()
{
    hkClass_ctor(hclClothStateBufferAccessClass, "hclClothStateBufferAccess", 0, 16, 0, 0, 0, 0, hclClothState_BufferAccessClass_Members, 3, 0, 0, 0, 2);
}
}   // namespace ns_init_hclClothStateBufferAccessClass

// @f4 0x142b0be30  Havok/cloth/cloth/classes/reflections/hclClothStateReflection.cpp:166
extern unsigned char hclClothStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hclClothStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclClothStateClass()
{
    hkClass_ctor(hclClothStateClass, "hclClothState", hkReferencedObjectClass_2, 88, 0, 0, 0, 0, hclClothStateClass_Members, 5, 0, 0, 0, 1);
}

// @f4 0x142b0bea0  Havok/cloth/cloth/classes/reflections/hclClothStateReflection.cpp:108
namespace ns_init_hclClothStateTransformSetAccessClass {
extern unsigned char hclClothState_TransformSetAccessClass_Members[];
extern unsigned char hclClothStateTransformSetAccessClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclClothStateTransformSetAccessClass()
{
    hkClass_ctor(hclClothStateTransformSetAccessClass, "hclClothStateTransformSetAccess", 0, 32, 0, 0, 0, 0, hclClothState_TransformSetAccessClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hclClothStateTransformSetAccessClass

// @f4 0x142b0bf00  Havok/cloth/cloth/classes/reflections/hclClothStateReflection.cpp:208
extern const void* hclClothStateTypeInfo;
extern const void* hclClothStateTypeInfo_m_scopedName;
extern void (*hclClothStateTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclClothStateTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclClothStateTypeInfo_m_vtable;
extern unsigned __int64 hclClothStateTypeInfo_m_size;
extern char str_hclClothState[];
extern char str_hclClothState_2[];
void* getVtablehclClothState();
void finishLoadedObjecthclClothState();
void cleanupLoadedObjecthclClothState();

void init_hclClothStateTypeInfo()
{
	void* pResult = getVtablehclClothState();
	hclClothStateTypeInfo = str_hclClothState;
	hclClothStateTypeInfo_m_scopedName = str_hclClothState_2;
	hclClothStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclClothState;
	hclClothStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclClothState;
	hclClothStateTypeInfo_m_vtable = pResult;
	hclClothStateTypeInfo_m_size = 0x58;
}
