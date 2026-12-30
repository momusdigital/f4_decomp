// Functions of Havok/cloth/cloth/classes/reflections/hclBlendSomeVerticesOperatorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141df5620  Havok/cloth/cloth/classes/reflections/hclBlendSomeVerticesOperatorReflection.cpp:81
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBlendSomeVerticesOperatorBlendEntry()
{
}

// @f4 0x141df5670  Havok/cloth/cloth/classes/reflections/hclBlendSomeVerticesOperatorReflection.cpp:141
namespace ns_cleanupLoadedObjecthclBlendSomeVerticesOperator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclBlendSomeVerticesOperator;

struct hclBlendSomeVerticesOperator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBlendSomeVerticesOperator(hclBlendSomeVerticesOperator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBlendSomeVerticesOperator

// @f4 0x141df5680  Havok/cloth/cloth/classes/reflections/hclBlendSomeVerticesOperatorReflection.cpp:145
namespace ns_getVtablehclBlendSomeVerticesOperator {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclOperator_vftable[];
extern const void* const hclBlendSomeVerticesOperator_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclBlendSomeVerticesOperator()
{
    ConstraintSet u;
    u.vftable = hclOperator_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.name, 0);
    return hclBlendSomeVerticesOperator_vftable;
}
}   // namespace ns_getVtablehclBlendSomeVerticesOperator

// @f4 0x141df56f0  Havok/cloth/cloth/operator/blend/hclBlendSomeVerticesOperator.h:128
// The default constructor of hclBlendSomeVerticesOperator: the hclOperator part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (10).  src: RTTI (the vtables it stores); Havok SDK class names

// The name string of a Havok object. Its out-of-line constructor (0x1414b01b0) has no bound name yet, so this
// stand-in only forwards to it.
struct NameString {
    NameString() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(); }

    void hkStringPtr_ctor_hkFinishLoadedObjectFlag();  // the string's constructor body

    const char* text;  // 00
};

// src: RTTI (Havok cloth)
class hclOperator {
public:
    hclOperator() {}
    virtual ~hclOperator();

    uint64_t           unk08;  // 08
    NameString   name;   // 10
    uint32_t           type;   // 18
};

// src: RTTI (Havok cloth)
class hclBlendSomeVerticesOperator : public hclOperator {
public:
    hclBlendSomeVerticesOperator();
    virtual ~hclBlendSomeVerticesOperator();
};

hclBlendSomeVerticesOperator::hclBlendSomeVerticesOperator()
{
    type = 10;
}

// @f4 0x141df5730  Havok/cloth/cloth/operator/hclOperator.h:79
namespace ns_hclOperator_ctor_hkFinishLoadedObjectFlag {
struct hkStringPtr
{
	char data[0x8];
};

struct hclOperator
{
	void** pVtable;
	char pad08[0x8];
	hkStringPtr m_name;
	unsigned int m_type;
};
extern void* hclOperator_vftable[];
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* apThis);

hclOperator* hclOperator_ctor_hkFinishLoadedObjectFlag(hclOperator* apThis)
{
	apThis->pVtable = hclOperator_vftable;
	hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apThis->m_name);
	apThis->m_type = 0;
	return apThis;
}
}   // namespace ns_hclOperator_ctor_hkFinishLoadedObjectFlag

// @f4 0x141df5760  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclBlendSomeVerticesOperator {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_hclBlendSomeVerticesOperator(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hclBlendSomeVerticesOperator

// @f4 0x141df57d0  Havok/cloth/cloth/operator/blend/hclBlendSomeVerticesOperator.h:35
namespace ns_hclBlendSomeVerticesOperator_dtor {
// src: RTTI vtables ??_7hclBlendSomeVerticesOperator@@6B@, ??_7hclOperator@@6B@, ??_7hkBaseObject@@6B@
extern const void* hclBlendSomeVerticesOperator_vftable[];
extern const void* hclOperator_vftable[];
extern const void* hkBaseObject_vftable[];

// Container heap allocator (vtable ??_7Allocator@hkContainerHeapAllocator@@6B@).
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkStringPtr
{
    const char* stringAndFlag;

    // Releases the owned string.
    void hkStringPtr_dtor();
};

struct hkArrayEntries
{
    void* data;
    int size;
    int capacityAndFlags;

    void ReleaseMemory()
    {
        if (capacityAndFlags >= 0)
        {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * 8);
        }
    }
    void Destroy()
    {
        size = 0;
        ReleaseMemory();
        data = 0;
        capacityAndFlags = static_cast<int>(0x80000000);
    }
};

struct hclBlendSomeVerticesOperator
{
    const void* const* vtable;  // 00
    uint32_t memSizeAndFlags;   // 08
    uint32_t referenceCount;    // 0c
    hkStringPtr name;           // 10
    uint32_t operatorID;        // 18
    uint32_t type;              // 1c
    hkArrayEntries blendEntries; // 20

    void hclBlendSomeVerticesOperator_dtor();
};

// Destructor body: frees the blend entry array, then the operator name.
void hclBlendSomeVerticesOperator::hclBlendSomeVerticesOperator_dtor()
{
    vtable = hclBlendSomeVerticesOperator_vftable;
    blendEntries.Destroy();
    vtable = hclOperator_vftable;
    name.hkStringPtr_dtor();
    vtable = hkBaseObject_vftable;
}
}   // namespace ns_hclBlendSomeVerticesOperator_dtor

// @f4 0x141df5850  Havok/cloth/cloth/operator/hclOperator.h:38
namespace ns_hclOperator_dtor {
struct hkStringPtr
{
	char data[0x8];
};

struct hclOperator
{
	void** pVtable;
	char pad08[0x8];
	hkStringPtr m_name;
};
extern void* hclOperator_vftable[];
void hkStringPtr_dtor(void* apThis);
extern void* hkBaseObject_vftable[];

void hclOperator_dtor(hclOperator* apThis)
{
	apThis->pVtable = hclOperator_vftable;
	hkStringPtr_dtor(&apThis->m_name);
	apThis->pVtable = hkBaseObject_vftable;
}
}   // namespace ns_hclOperator_dtor

// @f4 0x141df5890  Havok/cloth/cloth/operator/blend/hclBlendSomeVerticesOperator.h:28
namespace ns_hclBlendSomeVerticesOperator_operator_delete {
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
void hclBlendSomeVerticesOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBlendSomeVerticesOperator_operator_delete

// @f4 0x141df58e0  Havok/cloth/cloth/operator/hclOperator.h:31
namespace ns_hclOperator_operator_delete {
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
void hclOperator_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclOperator_operator_delete

// @f4 0x141df5940
namespace ns_hclBlendSomeVerticesOperator_scalar_deleting_dtor {
void hclBlendSomeVerticesOperator_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBlendSomeVerticesOperator; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBlendSomeVerticesOperator(void* object, uint32_t flags) {
    hclBlendSomeVerticesOperator_dtor(object);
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
}   // namespace ns_hclBlendSomeVerticesOperator_scalar_deleting_dtor

// @f4 0x141df59a0
namespace ns_hclOperator_scalar_deleting_dtor {
extern "C" {
    extern void* hclOperator_vftable;
    extern void* hkBaseObject_vftable;
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern void* __imp_TlsGetValue;
    void hkStringPtr_dtor(void* self);
}

struct hclOperator {
    void* vtable;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
};

extern "C" void* hclOperator_scalar_deleting_dtor(hclOperator* self, uint32_t flags)
{
    self->vtable = &hclOperator_vftable;
    hkStringPtr_dtor(&self->unk10);
    self->vtable = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t v = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(self) + 0xa);
        uint32_t size = 0x20;
        if (v != 0xffff) {
            size = v;
        }
        void* tls = reinterpret_cast<void*(*)(uint32_t)>(__imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        void* mgr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        reinterpret_cast<hkMemoryAllocator*>(mgr)->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hclOperator_scalar_deleting_dtor

// @f4 0x141df5a20  Havok/common/base/container/array/hkarray.inl:169
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hclBlendSomeVerticesOperator_BlendEntry_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hclBlendSomeVerticesOperator_BlendEntry_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}

// @f4 0x141df5a90  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBlendSomeVerticesOperator {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hclBlendSomeVerticesOperator(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 8);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBlendSomeVerticesOperator

// @f4 0x142b0b180  Havok/cloth/cloth/classes/reflections/hclBlendSomeVerticesOperatorReflection.cpp:71
struct hkClass;
struct hkClassEnum;
struct hkClassInterface;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass hclBlendSomeVerticesOperatorBlendEntryClass;
extern const hkClassMember hclBlendSomeVerticesOperator_BlendEntryClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int32_t objectSize, const hkClassInterface* interfaces, int32_t interfaceCount,
    const hkClassEnum* enums, int32_t enumCount, const hkClassMember* members,
    int32_t memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int32_t version);

void init_hclBlendSomeVerticesOperatorBlendEntryClass()
{
    hkClass_ctor(&hclBlendSomeVerticesOperatorBlendEntryClass, "hclBlendSomeVerticesOperatorBlendEntry",
        0, 8, 0, 0, 0, 0, hclBlendSomeVerticesOperator_BlendEntryClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b0b1e0  Havok/cloth/cloth/classes/reflections/hclBlendSomeVerticesOperatorReflection.cpp:125
extern unsigned char hclBlendSomeVerticesOperatorEnums[];
extern unsigned char hclBlendSomeVerticesOperatorClass_Members[];
extern unsigned char hclOperatorClass[];
extern unsigned char hclBlendSomeVerticesOperatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBlendSomeVerticesOperatorClass()
{
    hkClass_ctor(hclBlendSomeVerticesOperatorClass, "hclBlendSomeVerticesOperator", hclOperatorClass, 64, 0, 0, hclBlendSomeVerticesOperatorEnums, 1, hclBlendSomeVerticesOperatorClass_Members, 7, 0, 0, 0, 1);
}

// @f4 0x142b0b250  Havok/cloth/cloth/classes/reflections/hclBlendSomeVerticesOperatorReflection.cpp:167
extern const char* hclBlendSomeVerticesOperatorTypeInfo;
extern const char* hclBlendSomeVerticesOperatorTypeInfo_m_scopedName;
extern void* hclBlendSomeVerticesOperatorTypeInfo_m_finishLoadedObjectFunction;
extern void* hclBlendSomeVerticesOperatorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hclBlendSomeVerticesOperatorTypeInfo_m_vtable;
extern unsigned __int64 hclBlendSomeVerticesOperatorTypeInfo_m_size;
void* getVtablehclBlendSomeVerticesOperator();
void finishLoadedObjecthclBlendSomeVerticesOperator(void* apObject);
void cleanupLoadedObjecthclBlendSomeVerticesOperator(void* apObject);

void init_hclBlendSomeVerticesOperatorTypeInfo()
{
	void* pType = getVtablehclBlendSomeVerticesOperator();
	hclBlendSomeVerticesOperatorTypeInfo = "hclBlendSomeVerticesOperator";
	hclBlendSomeVerticesOperatorTypeInfo_m_scopedName = "!hclBlendSomeVerticesOperator";
	hclBlendSomeVerticesOperatorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBlendSomeVerticesOperator;
	hclBlendSomeVerticesOperatorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBlendSomeVerticesOperator;
	hclBlendSomeVerticesOperatorTypeInfo_m_vtable = pType;
	hclBlendSomeVerticesOperatorTypeInfo_m_size = 0x40;
}
