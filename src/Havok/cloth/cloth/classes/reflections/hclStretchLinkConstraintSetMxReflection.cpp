// Functions of Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetMxReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "shared/Alloc.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e032d0  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetMxReflection.cpp:71
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclStretchLinkConstraintSetMxBatch()
{
}

// @f4 0x141e032e0  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetMxReflection.cpp:119
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclStretchLinkConstraintSetMxSingle()
{
}

// @f4 0x141e032f0  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetMxReflection.cpp:168
namespace ns_finishLoadedObjecthclStretchLinkConstraintSetMx {
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* p);

// src: RTTI (vtable of the cloth constraint-set base)
class hclConstraintSet {
public:
    hclConstraintSet() {}
    virtual void update() {}
    uint64_t m_padding;
};

// src: RTTI (secondary base of the stretch-link constraint set)
class EmptyBase {
public:
    EmptyBase() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(this); }
    uint64_t m_padding;
};

// src: RTTI (stretch-link constraint set with per-link maximums)
class hclStretchLinkConstraintSetMx : public hclConstraintSet, public EmptyBase {
public:
    hclStretchLinkConstraintSetMx();
    virtual void update() {}
    uint32_t m_linkCount;
};

hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx() {
    m_linkCount = 15;
}

// src: RTTI (in-place construction of an hclStretchLinkConstraintSetMx)
void finishLoadedObjecthclStretchLinkConstraintSetMx(hclStretchLinkConstraintSetMx* p) {
    if (!p) return;
    new (p) hclStretchLinkConstraintSetMx();
}
}   // namespace ns_finishLoadedObjecthclStretchLinkConstraintSetMx

// @f4 0x141e03330  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetMxReflection.cpp:174
namespace ns_cleanupLoadedObjecthclStretchLinkConstraintSetMx {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclStretchLinkConstraintSetMx;

struct hclStretchLinkConstraintSetMx
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclStretchLinkConstraintSetMx(hclStretchLinkConstraintSetMx* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclStretchLinkConstraintSetMx

// @f4 0x141e03340  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetMxReflection.cpp:178
namespace ns_getVtablehclStretchLinkConstraintSetMx {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclConstraintSet_vftable[];
extern const void* const hclStretchLinkConstraintSetMx_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclStretchLinkConstraintSetMx()
{
    ConstraintSet u;
    u.vftable = hclConstraintSet_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.name, 0);
    return hclStretchLinkConstraintSetMx_vftable;
}
}   // namespace ns_getVtablehclStretchLinkConstraintSetMx

// @f4 0x141e033d0  Havok/cloth/cloth/constraint/stretchlink/hclStretchLinkConstraintSetMx.h:96
// The default constructor of hclStretchLinkConstraintSetMx: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (15).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclStretchLinkConstraintSetMx : public hclConstraintSet {
public:
    hclStretchLinkConstraintSetMx();
    virtual ~hclStretchLinkConstraintSetMx();
};

hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx()
{
    type = 15;
}

// @f4 0x141e03410  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclStretchLinkConstraintSetMx_Batch {

extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

struct Arr {
    void* data;
    uint32_t size;
    int32_t capAndFlags;

    // src: reasoned name
    void Clear();
};

void Arr::Clear() {
    int32_t cap = capAndFlags;
    size = 0;
    if (cap >= 0) {
        ((Alloc*)hkContainerHeapAllocator_s_alloc)->Free(data, (uint32_t)(cap & 0x3fffffff) * 0xc0);
    }
    data = 0;
    capAndFlags = (int32_t)0x80000000u;
}
}   // namespace ns_hkArray_dtor_hclStretchLinkConstraintSetMx_Batch

// @f4 0x141e03470  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclStretchLinkConstraintSetMx_Single {
// Allocator interface; slot 4 frees a block of a given size.
class hkMemoryAllocator
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Free(void* memory, int size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The global allocator the arrays use.
inline hkMemoryAllocator* GetAllocator()
{
    return &hkContainerHeapAllocator_s_alloc;
}

// Array of 16-byte items; the top bit of capacityAndFlags marks storage the array does not own.
struct ItemArray
{
    void* data;                 // 0x00
    uint32_t size;              // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    static const uint32_t kNotOwned = 0x80000000;
    static const uint32_t kCapacityMask = 0x3fffffff;

    int GetCapacity() const { return (int)(capacityAndFlags & kCapacityMask); }

    void hkArray_dtor_hclStretchLinkConstraintSetMx();
};

// Empties the array, freeing owned storage, and leaves it without storage.
void ItemArray::hkArray_dtor_hclStretchLinkConstraintSetMx()
{
    size = 0;
    if (!(capacityAndFlags & kNotOwned))
    {
        GetAllocator()->Free(data, GetCapacity() * 16);
        data = 0;
        capacityAndFlags = kNotOwned;
    }
    else
    {
        data = 0;
        capacityAndFlags = kNotOwned;
    }
}
}   // namespace ns_hkArray_dtor_hclStretchLinkConstraintSetMx_Single

// @f4 0x141e034f0
namespace ns_hclStretchLinkConstraintSetMx_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
struct hclStretchLinkConstraintSetMx{void* field00;void* field08;void* field10;void* field18;ArrayStorage first;ArrayStorage second;void hclConstraintSet_dtor();void hclStretchLinkConstraintSetMx_dtor();};void hclStretchLinkConstraintSetMx::hclStretchLinkConstraintSetMx_dtor(){second.release(16);first.release(192);hclConstraintSet_dtor();}
}   // namespace ns_hclStretchLinkConstraintSetMx_dtor

// @f4 0x141e03590  Havok/cloth/cloth/constraint/stretchlink/hclStretchLinkConstraintSetMx.h:29
namespace ns_hclStretchLinkConstraintSetMx_operator_delete {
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
void hclStretchLinkConstraintSetMx_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclStretchLinkConstraintSetMx_operator_delete

// @f4 0x141e035e0
namespace ns_hclStretchLinkConstraintSetMx_scalar_deleting_dtor {
void hclStretchLinkConstraintSetMx_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclStretchLinkConstraintSetMx; REASONED destroys the object and conditionally releases its storage.
void* DeletehclStretchLinkConstraintSetMx(void* object, uint32_t flags) {
    hclStretchLinkConstraintSetMx_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 64 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclStretchLinkConstraintSetMx_scalar_deleting_dtor

// @f4 0x141e03640  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclStretchLinkConstraintSetMx_Batch_clearAndDeallocate {

// src: RTTI (class key)
class hclStretchLinkConstraintSetMx {
public:
    // class key unknown (no RTTI)
    struct Batch {
        uint8_t data[0xC0];  // src: reasoned (the size the code uses)
    };
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Empties the array and frees its heap block (unless it does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hclStretchLinkConstraintSetMx::Batch>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hclStretchLinkConstraintSetMx::Batch)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hclStretchLinkConstraintSetMx_Batch_clearAndDeallocate

// @f4 0x141e03690  Havok/common/base/container/array/hkarray.inl:169
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclStretchLinkConstraintSetMx_Single_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclStretchLinkConstraintSetMx_Single_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}

// @f4 0x141e03710  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclStretchLinkConstraintSetMx_Batch {
// Havok memory allocator interface; slot 4 frees a buffer of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 192-byte array element.
struct Batch
{
    uint64_t data[24];
};

// hkArray<Element192> (hkArrayBase layout: data, size, capacity with the "don't deallocate" flag in the top bit).
struct Element192Array
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    Batch* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    void hkArray_clearAndDeallocate_hclStretchLinkConstraintSetMx_Batch();
};

// The container heap allocator (hkContainerHeapAllocator::s_alloc).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Empties the array and returns its buffer to the container heap unless the buffer is not owned.
void Element192Array::hkArray_clearAndDeallocate_hclStretchLinkConstraintSetMx_Batch()
{
    hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Batch));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclStretchLinkConstraintSetMx_Batch

// @f4 0x141e03770  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclStretchLinkConstraintSetMx_Single {
// The Havok container heap allocator; slot 4 frees a buffer.
struct hkMemoryAllocator {
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Single {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    Single* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hclStretchLinkConstraintSetMx_Single();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hclStretchLinkConstraintSetMx_Single()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Single)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hclStretchLinkConstraintSetMx_Single

// @f4 0x142b0f430  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetMxReflection.cpp:61
extern unsigned char hclStretchLinkConstraintSetMx_BatchClass_Members[];
extern unsigned char hclStretchLinkConstraintSetMxBatchClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStretchLinkConstraintSetMxBatchClass()
{
    hkClass_ctor(hclStretchLinkConstraintSetMxBatchClass, "hclStretchLinkConstraintSetMxBatch", 0, 192, 0, 0, 0, 0, hclStretchLinkConstraintSetMx_BatchClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b0f490  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetMxReflection.cpp:158
extern unsigned char hclStretchLinkConstraintSetMxClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclStretchLinkConstraintSetMxClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclStretchLinkConstraintSetMxClass()
{
    hkClass_ctor(hclStretchLinkConstraintSetMxClass, "hclStretchLinkConstraintSetMx", hclConstraintSetClass, 64, 0, 0, 0, 0, hclStretchLinkConstraintSetMxClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b0f500  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetMxReflection.cpp:109
struct hkClass;
struct hkClassMember;
struct hkClassEnum;

extern hkClass hclStretchLinkConstraintSetMxSingleClass;
extern const hkClassMember hclStretchLinkConstraintSetMx_SingleClass_Members[];

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces, const hkClassEnum* declaredEnums,
                   int numDeclaredEnums, const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const void* attributes, uint32_t flags, int describedVersion);

// Constructs the reflection class of hclStretchLinkConstraintSetMxSingle at startup.
void init_hclStretchLinkConstraintSetMxSingleClass()
{
    hkClass_ctor(&hclStretchLinkConstraintSetMxSingleClass, "hclStretchLinkConstraintSetMxSingle", 0, 0x10, 0, 0, 0, 0, hclStretchLinkConstraintSetMx_SingleClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b0f560  Havok/cloth/cloth/classes/reflections/hclStretchLinkConstraintSetMxReflection.cpp:200
extern const char* hclStretchLinkConstraintSetMxTypeInfo;
extern const char* hclStretchLinkConstraintSetMxTypeInfo_m_scopedName;
extern void* hclStretchLinkConstraintSetMxTypeInfo_m_finishLoadedObjectFunction;
extern void* hclStretchLinkConstraintSetMxTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclStretchLinkConstraintSetMxTypeInfo_m_vtable;
extern unsigned __int64 hclStretchLinkConstraintSetMxTypeInfo_m_size;
void* getVtablehclStretchLinkConstraintSetMx();
void finishLoadedObjecthclStretchLinkConstraintSetMx(void* apObject);
void cleanupLoadedObjecthclStretchLinkConstraintSetMx(void* apObject);

void init_hclStretchLinkConstraintSetMxTypeInfo()
{
	void* pType = getVtablehclStretchLinkConstraintSetMx();
	hclStretchLinkConstraintSetMxTypeInfo = "hclStretchLinkConstraintSetMx";
	hclStretchLinkConstraintSetMxTypeInfo_m_scopedName = "!hclStretchLinkConstraintSetMx";
	hclStretchLinkConstraintSetMxTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclStretchLinkConstraintSetMx;
	hclStretchLinkConstraintSetMxTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclStretchLinkConstraintSetMx;
	hclStretchLinkConstraintSetMxTypeInfo_m_vtable = pType;
	hclStretchLinkConstraintSetMxTypeInfo_m_size = 0x40;
}
