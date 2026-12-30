// Functions of Havok/cloth/cloth/classes/reflections/hclBonePlanesConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141df5b20  Havok/cloth/cloth/classes/reflections/hclBonePlanesConstraintSetReflection.cpp:70
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBonePlanesConstraintSetBonePlane()
{
}

// @f4 0x141df5b70  Havok/cloth/cloth/classes/reflections/hclBonePlanesConstraintSetReflection.cpp:125
namespace ns_cleanupLoadedObjecthclBonePlanesConstraintSet {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclBonePlanesConstraintSet;

struct hclBonePlanesConstraintSet
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBonePlanesConstraintSet(hclBonePlanesConstraintSet* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBonePlanesConstraintSet

// @f4 0x141df5b80  Havok/cloth/cloth/classes/reflections/hclBonePlanesConstraintSetReflection.cpp:129
namespace ns_getVtablehclBonePlanesConstraintSet {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclConstraintSet_vftable[];
extern const void* const hclBonePlanesConstraintSet_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclBonePlanesConstraintSet()
{
    ConstraintSet u;
    u.vftable = hclConstraintSet_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.name, 0);
    return hclBonePlanesConstraintSet_vftable;
}
}   // namespace ns_getVtablehclBonePlanesConstraintSet

// @f4 0x141df5be0  Havok/cloth/cloth/constraint/boneplanes/hclBonePlanesConstraintSet.h:96
// The default constructor of hclBonePlanesConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (10).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclBonePlanesConstraintSet : public hclConstraintSet {
public:
    hclBonePlanesConstraintSet();
    virtual ~hclBonePlanesConstraintSet();
};

hclBonePlanesConstraintSet::hclBonePlanesConstraintSet()
{
    type = 10;
}

// @f4 0x141df5c20  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hclBonePlanesConstraintSet {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_hclBonePlanesConstraintSet(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hclBonePlanesConstraintSet

// @f4 0x141df5ca0  Havok/cloth/cloth/constraint/boneplanes/hclBonePlanesConstraintSet.h:29
namespace ns_hclBonePlanesConstraintSet_operator_delete {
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
void hclBonePlanesConstraintSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBonePlanesConstraintSet_operator_delete

// @f4 0x141df5cf0
namespace ns_hclBonePlanesConstraintSet_scalar_deleting_dtor {
void hclBonePlanesConstraintSet_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBonePlanesConstraintSet; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBonePlanesConstraintSet(void* object, uint32_t flags) {
    hclBonePlanesConstraintSet_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 56 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclBonePlanesConstraintSet_scalar_deleting_dtor

// @f4 0x141df5d50  Havok/common/base/container/array/hkarray.inl:169
struct Element { const char* name; int type; const char* valueClass; int flags; };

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
    void hkArrayBase_hclBonePlanesConstraintSet_BonePlane_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclBonePlanesConstraintSet_BonePlane_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}

// @f4 0x141df5dc0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBonePlanesConstraintSet {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hclBonePlanesConstraintSet(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBonePlanesConstraintSet

// @f4 0x142b0b2b0  Havok/cloth/cloth/classes/reflections/hclBonePlanesConstraintSetReflection.cpp:60
extern unsigned char hclBonePlanesConstraintSet_BonePlaneClass_Members[];
extern unsigned char hclBonePlanesConstraintSetBonePlaneClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBonePlanesConstraintSetBonePlaneClass()
{
    hkClass_ctor(hclBonePlanesConstraintSetBonePlaneClass, "hclBonePlanesConstraintSetBonePlane", 0, 32, 0, 0, 0, 0, hclBonePlanesConstraintSet_BonePlaneClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b0b310  Havok/cloth/cloth/classes/reflections/hclBonePlanesConstraintSetReflection.cpp:109
extern unsigned char hclBonePlanesConstraintSetClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclBonePlanesConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBonePlanesConstraintSetClass()
{
    hkClass_ctor(hclBonePlanesConstraintSetClass, "hclBonePlanesConstraintSet", hclConstraintSetClass, 56, 0, 0, 0, 0, hclBonePlanesConstraintSetClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b0b380  Havok/cloth/cloth/classes/reflections/hclBonePlanesConstraintSetReflection.cpp:151
extern const void* hclBonePlanesConstraintSetTypeInfo;
extern const void* hclBonePlanesConstraintSetTypeInfo_m_scopedName;
extern void (*hclBonePlanesConstraintSetTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclBonePlanesConstraintSetTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclBonePlanesConstraintSetTypeInfo_m_vtable;
extern unsigned __int64 hclBonePlanesConstraintSetTypeInfo_m_size;
extern char str_hclBonePlanesConstraintSet[];
extern char str_hclBonePlanesConstraintSet_2[];
void* getVtablehclBonePlanesConstraintSet();
void finishLoadedObjecthclBonePlanesConstraintSet();
void cleanupLoadedObjecthclBonePlanesConstraintSet();

void init_hclBonePlanesConstraintSetTypeInfo()
{
	void* pResult = getVtablehclBonePlanesConstraintSet();
	hclBonePlanesConstraintSetTypeInfo = str_hclBonePlanesConstraintSet;
	hclBonePlanesConstraintSetTypeInfo_m_scopedName = str_hclBonePlanesConstraintSet_2;
	hclBonePlanesConstraintSetTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBonePlanesConstraintSet;
	hclBonePlanesConstraintSetTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBonePlanesConstraintSet;
	hclBonePlanesConstraintSetTypeInfo_m_vtable = pResult;
	hclBonePlanesConstraintSetTypeInfo_m_size = 0x38;
}
