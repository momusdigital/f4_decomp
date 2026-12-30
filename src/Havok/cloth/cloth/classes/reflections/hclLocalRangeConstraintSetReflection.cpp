// Functions of Havok/cloth/cloth/classes/reflections/hclLocalRangeConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <limits.h>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x141dfbfd0  Havok/cloth/cloth/classes/reflections/hclLocalRangeConstraintSetReflection.cpp:95
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclLocalRangeConstraintSetLocalConstraint()
{
}

// @f4 0x141dfbfe0  Havok/cloth/cloth/classes/reflections/hclLocalRangeConstraintSetReflection.cpp:147
namespace ns_finishLoadedObjecthclLocalRangeConstraintSet {
struct Sub10 { int unk00; int unk04; }; // +0x10 subobject
extern "C" void hkStringPtr_ctor_hkFinishLoadedObjectFlag(Sub10* p);

// hclConstraintSet: Havok constraint container base (// src: RTTI ??_R0?AVhclConstraintSet@@@8)
struct hclConstraintSet
{
    virtual void vf();
    int m_memSizeAndRefCount;
    int unk0c;
    Sub10 sub10; // +0x10
    hclConstraintSet() { hkStringPtr_ctor_hkFinishLoadedObjectFlag(&sub10); }
};

// hclLocalRangeConstraintSet: local-range constraint set (// src: RTTI ??_R0?AVhclLocalRangeConstraintSet@@@8)
struct hclLocalRangeConstraintSet : hclConstraintSet
{
    int m_type_m_storage; // +0x18
    hclLocalRangeConstraintSet() : m_type_m_storage(5) {}
};

void finishLoadedObjecthclLocalRangeConstraintSet(hclLocalRangeConstraintSet* p)
{
    if (p)
        new (p) hclLocalRangeConstraintSet();
}
}   // namespace ns_finishLoadedObjecthclLocalRangeConstraintSet

// @f4 0x141dfc020  Havok/cloth/cloth/classes/reflections/hclLocalRangeConstraintSetReflection.cpp:153
namespace ns_cleanupLoadedObjecthclLocalRangeConstraintSet {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclLocalRangeConstraintSet;

struct hclLocalRangeConstraintSet
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclLocalRangeConstraintSet(hclLocalRangeConstraintSet* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclLocalRangeConstraintSet

// @f4 0x141dfc030  Havok/cloth/cloth/classes/reflections/hclLocalRangeConstraintSetReflection.cpp:157
namespace ns_getVtablehclLocalRangeConstraintSet {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclConstraintSet_vftable[];
extern const void* const hclLocalRangeConstraintSet_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclLocalRangeConstraintSet()
{
    ConstraintSet u;
    u.vftable = hclConstraintSet_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.name, 0);
    return hclLocalRangeConstraintSet_vftable;
}
}   // namespace ns_getVtablehclLocalRangeConstraintSet

// @f4 0x141dfc0a0  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.h:137
// The default constructor of hclLocalRangeConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (5).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclLocalRangeConstraintSet : public hclConstraintSet {
public:
    hclLocalRangeConstraintSet();
    virtual ~hclLocalRangeConstraintSet();
};

hclLocalRangeConstraintSet::hclLocalRangeConstraintSet()
{
    type = 5;
}

// @f4 0x141dfc0e0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclLocalRangeConstraintSet {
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
struct LocalConstraint {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    LocalConstraint* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_dtor_hclLocalRangeConstraintSet();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_dtor_hclLocalRangeConstraintSet()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(LocalConstraint)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_dtor_hclLocalRangeConstraintSet

// @f4 0x141dfc160  Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSet.h:30
namespace ns_hclLocalRangeConstraintSet_operator_delete {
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
void hclLocalRangeConstraintSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclLocalRangeConstraintSet_operator_delete

// @f4 0x141dfc1b0
namespace ns_hclLocalRangeConstraintSet_scalar_deleting_dtor {
void hclLocalRangeConstraintSet_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclLocalRangeConstraintSet; REASONED destroys the object and conditionally releases its storage.
void* DeletehclLocalRangeConstraintSet(void* object, uint32_t flags) {
    hclLocalRangeConstraintSet_dtor(object);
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
}   // namespace ns_hclLocalRangeConstraintSet_scalar_deleting_dtor

// @f4 0x141dfc210  Havok/common/base/container/array/hkarray.inl:169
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
    void hkArrayBase_clearAndDeallocate_hclLocalRangeConstraintSet(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_hclLocalRangeConstraintSet(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}

// @f4 0x141dfc280  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclLocalRangeConstraintSet {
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
struct LocalConstraint {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    LocalConstraint* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_hclLocalRangeConstraintSet();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_hclLocalRangeConstraintSet()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(LocalConstraint)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hclLocalRangeConstraintSet

// @f4 0x142b0c900  Havok/cloth/cloth/classes/reflections/hclLocalRangeConstraintSetReflection.cpp:137
extern unsigned char hclLocalRangeConstraintSetEnums[];
extern unsigned char hclLocalRangeConstraintSetClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclLocalRangeConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclLocalRangeConstraintSetClass()
{
    hkClass_ctor(hclLocalRangeConstraintSetClass, "hclLocalRangeConstraintSet", hclConstraintSetClass, 64, 0, 0, hclLocalRangeConstraintSetEnums, 2, hclLocalRangeConstraintSetClass_Members, 5, 0, 0, 0, 3);
}

// @f4 0x142b0c970  Havok/cloth/cloth/classes/reflections/hclLocalRangeConstraintSetReflection.cpp:119
extern uint64_t hclLocalRangeConstraintSetShapeTypeEnum;
extern uint64_t hclLocalRangeConstraintSetClass_Members_3_m_enum;

// src: REASONED; Copies the static scalar value.
void init_hclLocalRangeConstraintSetClass_Members() {
    hclLocalRangeConstraintSetClass_Members_3_m_enum = hclLocalRangeConstraintSetShapeTypeEnum;
}

// @f4 0x142b0c980  Havok/cloth/cloth/classes/reflections/hclLocalRangeConstraintSetReflection.cpp:85
extern unsigned char hclLocalRangeConstraintSet_LocalConstraintClass_Members[];
extern unsigned char hclLocalRangeConstraintSetLocalConstraintClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclLocalRangeConstraintSetLocalConstraintClass()
{
    hkClass_ctor(hclLocalRangeConstraintSetLocalConstraintClass, "hclLocalRangeConstraintSetLocalConstraint", 0, 16, 0, 0, 0, 0, hclLocalRangeConstraintSet_LocalConstraintClass_Members, 5, 0, 0, 0, 0);
}

// @f4 0x142b0c9e0  Havok/cloth/cloth/classes/reflections/hclLocalRangeConstraintSetReflection.cpp:179
namespace ns_init_hclLocalRangeConstraintSetTypeInfo {
typedef void (*FinishObject)(void*, int);
typedef void (*CleanupObject)(void*);

struct ClothTypeInfo
{
    const char* name;
    const char* scopedName;
    FinishObject finish;
    CleanupObject cleanup;
    const void* vtable;
    size_t size;

    void Initialize(const char* typeName, const char* scopedTypeName, FinishObject finishObject,
                    CleanupObject cleanupObject, const void* virtualTable, size_t objectSize)
    {
        name = typeName;
        scopedName = scopedTypeName;
        finish = finishObject;
        cleanup = cleanupObject;
        vtable = virtualTable;
        size = objectSize;
    }
};

extern ClothTypeInfo hclLocalRangeConstraintSetTypeInfo;
void finishLoadedObjecthclLocalRangeConstraintSet(void* object, int finishing);
void cleanupLoadedObjecthclLocalRangeConstraintSet(void* object);
const void* getVtablehclLocalRangeConstraintSet();

void init_hclLocalRangeConstraintSetTypeInfo()
{
    hclLocalRangeConstraintSetTypeInfo.Initialize("hclLocalRangeConstraintSet", "!hclLocalRangeConstraintSet",
                             finishLoadedObjecthclLocalRangeConstraintSet, cleanupLoadedObjecthclLocalRangeConstraintSet, getVtablehclLocalRangeConstraintSet(), 0x40);
}
}   // namespace ns_init_hclLocalRangeConstraintSetTypeInfo
