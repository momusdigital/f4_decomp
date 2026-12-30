// Functions of Havok/cloth/cloth/classes/reflections/hclVolumeConstraintReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e04ae0  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintReflection.cpp:70
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintFrameData()
{
}

// @f4 0x141e04af0  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintReflection.cpp:117
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclVolumeConstraintApplyData()
{
}

// @f4 0x141e04b40  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintReflection.cpp:172
namespace ns_cleanupLoadedObjecthclVolumeConstraint {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclVolumeConstraint;

struct hclVolumeConstraint
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclVolumeConstraint(hclVolumeConstraint* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclVolumeConstraint

// @f4 0x141e04b50  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintReflection.cpp:176
namespace ns_getVtablehclVolumeConstraint {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclConstraintSet_vftable[];
extern const void* const hclVolumeConstraint_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclVolumeConstraint()
{
    ConstraintSet u;
    u.vftable = hclConstraintSet_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.name, 0);
    return hclVolumeConstraint_vftable;
}
}   // namespace ns_getVtablehclVolumeConstraint

// @f4 0x141e04be0  Havok/cloth/cloth/constraint/volume/hclVolumeConstraint.h:115
// The default constructor of hclVolumeConstraint: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (6).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclVolumeConstraint : public hclConstraintSet {
public:
    hclVolumeConstraint();
    virtual ~hclVolumeConstraint();
};

hclVolumeConstraint::hclVolumeConstraint()
{
    type = 6;
}

// @f4 0x141e04c20  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclVolumeConstraint_ApplyData_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclVolumeConstraint_ApplyData_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclVolumeConstraint_ApplyData_hkContainerHeapAllocator_dtor

// @f4 0x141e04c80  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclVolumeConstraint_FrameData_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclVolumeConstraint_FrameData_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclVolumeConstraint_FrameData_hkContainerHeapAllocator_dtor

// @f4 0x141e04d00
namespace ns_hclVolumeConstraint_dtor {
// Reference: saved FNV hkxattributeholder.cpp two-array cleanup; own task0949 allocator helper; target strides32/32 independently verified and global allocator.
struct hkMemoryAllocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void ReturnMemory(void*,unsigned);};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
template<class T>struct Array {T* data;int count;unsigned capacity;void Clear(hkMemoryAllocator* allocator){count=0;if((capacity&0x80000000)==0)allocator->ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct Entry {unsigned __int64 field0,field8,field10,field18;};
struct hclVolumeConstraint {void* field0;void* field8;void* field10;void* field18;Array<Entry> first;Array<Entry> second;void hclConstraintSet_dtor();void hclVolumeConstraint_dtor();};
void hclVolumeConstraint::hclVolumeConstraint_dtor(){second.Clear(&hkContainerHeapAllocator_s_alloc);first.Clear(&hkContainerHeapAllocator_s_alloc);hclConstraintSet_dtor();}
}   // namespace ns_hclVolumeConstraint_dtor

// @f4 0x141e04da0  Havok/cloth/cloth/constraint/volume/hclVolumeConstraint.h:43
namespace ns_hclVolumeConstraint_operator_delete {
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
void hclVolumeConstraint_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclVolumeConstraint_operator_delete

// @f4 0x141e04df0
namespace ns_hclVolumeConstraint_scalar_deleting_dtor {
void hclVolumeConstraint_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclVolumeConstraint; REASONED destroys the object and conditionally releases its storage.
void* DeletehclVolumeConstraint(void* object, uint32_t flags) {
    hclVolumeConstraint_dtor(object);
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
}   // namespace ns_hclVolumeConstraint_scalar_deleting_dtor

// @f4 0x141e04e50  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclVolumeConstraint_ApplyData_clearAndDeallocate {
struct ApplyData { const char* name; int type; const char* valueClass; int flags; };
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    ApplyData* data;
    int count;
    int capacity;
    void hkArrayBase_hclVolumeConstraint_ApplyData_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclVolumeConstraint_ApplyData_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(ApplyData));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclVolumeConstraint_ApplyData_clearAndDeallocate

// @f4 0x141e04eb0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclVolumeConstraint_FrameData_clearAndDeallocate {
struct FrameData { const char* name; int type; const char* valueClass; int flags; };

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
    FrameData* data;
    int count;
    int capacity;
    void hkArrayBase_hclVolumeConstraint_FrameData_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclVolumeConstraint_FrameData_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(FrameData));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclVolumeConstraint_FrameData_clearAndDeallocate

// @f4 0x141e04f30  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ApplyData {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_ApplyData(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_ApplyData

// @f4 0x141e04f90  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_FrameData {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_FrameData(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_FrameData

// @f4 0x142b0feb0  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintReflection.cpp:107
extern unsigned char hclVolumeConstraint_ApplyDataClass_Members[];
extern unsigned char hclVolumeConstraintApplyDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclVolumeConstraintApplyDataClass()
{
    hkClass_ctor(hclVolumeConstraintApplyDataClass, "hclVolumeConstraintApplyData", 0, 32, 0, 0, 0, 0, hclVolumeConstraint_ApplyDataClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b0ff10  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintReflection.cpp:156
extern unsigned char hclVolumeConstraintClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclVolumeConstraintClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclVolumeConstraintClass()
{
    hkClass_ctor(hclVolumeConstraintClass, "hclVolumeConstraint", hclConstraintSetClass, 64, 0, 0, 0, 0, hclVolumeConstraintClass_Members, 2, 0, 0, 0, 2);
}

// @f4 0x142b0ff80  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintReflection.cpp:60
extern unsigned char hclVolumeConstraint_FrameDataClass_Members[];
extern unsigned char hclVolumeConstraintFrameDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclVolumeConstraintFrameDataClass()
{
    hkClass_ctor(hclVolumeConstraintFrameDataClass, "hclVolumeConstraintFrameData", 0, 32, 0, 0, 0, 0, hclVolumeConstraint_FrameDataClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b0ffe0  Havok/cloth/cloth/classes/reflections/hclVolumeConstraintReflection.cpp:198
extern const char* hclVolumeConstraintTypeInfo;
extern const char* hclVolumeConstraintTypeInfo_m_scopedName;
extern void* hclVolumeConstraintTypeInfo_m_finishLoadedObjectFunction;
extern void* hclVolumeConstraintTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclVolumeConstraintTypeInfo_m_vtable;
extern unsigned __int64 hclVolumeConstraintTypeInfo_m_size;
void* getVtablehclVolumeConstraint();
void finishLoadedObjecthclVolumeConstraint(void* apObject);
void cleanupLoadedObjecthclVolumeConstraint(void* apObject);

void init_hclVolumeConstraintTypeInfo()
{
	void* pType = getVtablehclVolumeConstraint();
	hclVolumeConstraintTypeInfo = "hclVolumeConstraint";
	hclVolumeConstraintTypeInfo_m_scopedName = "!hclVolumeConstraint";
	hclVolumeConstraintTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclVolumeConstraint;
	hclVolumeConstraintTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclVolumeConstraint;
	hclVolumeConstraintTypeInfo_m_vtable = pType;
	hclVolumeConstraintTypeInfo_m_size = 0x40;
}
