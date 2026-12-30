// Functions of Havok/cloth/cloth/classes/reflections/hclBendStiffnessConstraintSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141df4d10  Havok/cloth/cloth/classes/reflections/hclBendStiffnessConstraintSetReflection.cpp:76
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthclBendStiffnessConstraintSetLink()
{
}

// @f4 0x141df4d60  Havok/cloth/cloth/classes/reflections/hclBendStiffnessConstraintSetReflection.cpp:131
namespace ns_cleanupLoadedObjecthclBendStiffnessConstraintSet {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hclBendStiffnessConstraintSet;

struct hclBendStiffnessConstraintSet
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthclBendStiffnessConstraintSet(hclBendStiffnessConstraintSet* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthclBendStiffnessConstraintSet

// @f4 0x141df4d70  Havok/cloth/cloth/classes/reflections/hclBendStiffnessConstraintSetReflection.cpp:135
namespace ns_getVtablehclBendStiffnessConstraintSet {
// vftables (src: RTTI): hclConstraintSet and hclAntiPinchConstraintSet.
extern const void* const hclConstraintSet_vftable[];
extern const void* const hclBendStiffnessConstraintSet_vftable[];

// hkStringPtr finish-loading constructor (hkFinishLoadedObjectFlag).
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* string, int32_t finishing);

// A finish-loaded hclAntiPinchConstraintSet laid out on the stack.
struct ConstraintSet {
    const void* const* vftable;  // 00
    char pad08[8];
    char name[0x30];             // 10
};

// The vftable of hclAntiPinchConstraintSet, found by finish-constructing a temporary (Havok vtable registry helper).
const void* const* getVtablehclBendStiffnessConstraintSet()
{
    ConstraintSet u;
    u.vftable = hclConstraintSet_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(u.name, 0);
    return hclBendStiffnessConstraintSet_vftable;
}
}   // namespace ns_getVtablehclBendStiffnessConstraintSet

// @f4 0x141df4dd0  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSet.h:103
// The default constructor of hclBendStiffnessConstraintSet: the hclConstraintSet part sets its vtable and builds its name string, then the class
// sets its own vtable and its type (4).  src: RTTI (the vtables it stores); Havok SDK class names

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
class hclBendStiffnessConstraintSet : public hclConstraintSet {
public:
    hclBendStiffnessConstraintSet();
    virtual ~hclBendStiffnessConstraintSet();
};

hclBendStiffnessConstraintSet::hclBendStiffnessConstraintSet()
{
    type = 4;
}

// @f4 0x141df4e10  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclBendStiffnessConstraintSet_Link_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclBendStiffnessConstraintSet_Link_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclBendStiffnessConstraintSet_Link_hkContainerHeapAllocator_dtor

// @f4 0x141df4e80
namespace ns_hclBendStiffnessConstraintSet_dtor {
// One element of the Havok array (0x20 bytes).  src: reasoned name
struct HavokElement {
    char pad00[0x20];
};

// A Havok dynamic array: data, element count and the packed
// capacity-and-flags word.  src: reasoned name
struct HavokArray {
    HavokElement* data;    // +0x00
    int32_t size;          // +0x08
    int32_t capacityAndFlags;  // +0x0c
};

// The memory system's virtual interface; slot 4 releases a block.
// src: reasoned name
struct MemorySystemVtable {
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*deallocate)(void* self, void* block, uint32_t bytes);  // +0x20
};

// The global memory system.  src: reasoned name
struct MemorySystem {
    MemorySystemVtable* vtable;
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

// Continues the base class destruction.  src: reasoned name
extern "C" void hclConstraintSet_dtor(void* self);

// An object holding the array at +0x20.  src: reasoned name
struct ArrayOwner {
    char pad00[0x20];
    HavokArray array;  // +0x20
};

// Releases the array's block and resets it to the empty state, then destroys
// the base object.  src: reasoned name
void ReleaseArray(ArrayOwner* self)
{
    self->array.size = 0;

    if (self->array.capacityAndFlags >= 0) {
        int32_t capacity = self->array.capacityAndFlags & 0x3fffffff;
        ((MemorySystem*)hkContainerHeapAllocator_s_alloc)->vtable->deallocate(
            hkContainerHeapAllocator_s_alloc, self->array.data,
            (uint32_t)(capacity * sizeof(HavokElement)));
    }

    self->array.data = NULL;
    self->array.capacityAndFlags = (int32_t)0x80000000;
    hclConstraintSet_dtor(self);
}
}   // namespace ns_hclBendStiffnessConstraintSet_dtor

// @f4 0x141df4ef0  Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSet.h:31
namespace ns_hclBendStiffnessConstraintSet_operator_delete {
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
void hclBendStiffnessConstraintSet_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclBendStiffnessConstraintSet_operator_delete

// @f4 0x141df4f40
namespace ns_hclBendStiffnessConstraintSet_scalar_deleting_dtor {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)hkContainerHeapAllocator_s_alloc.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern unsigned hkMemoryRouter_s_memoryRouter;extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned);
struct hkMemoryAllocator{virtual void v0();virtual void blockAlloc();virtual void Notify(void*,unsigned);};struct ThreadData{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;hkMemoryAllocator* callback;};struct hclBendStiffnessConstraintSet{void* vtable;unsigned short field08,size;unsigned field0c;void* field10;void* field18;ArrayStorage array;void* field30;void hclConstraintSet_dtor();hclBendStiffnessConstraintSet* hclBendStiffnessConstraintSet_scalar_deleting_dtor(unsigned);};hclBendStiffnessConstraintSet* hclBendStiffnessConstraintSet::hclBendStiffnessConstraintSet_scalar_deleting_dtor(unsigned flags){array.release(32);hclConstraintSet_dtor();if(flags&1){unsigned bytes=size==0xffff?0x38:size;ThreadData* thread=(ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);thread->callback->Notify(this,bytes);}return this;}
}   // namespace ns_hclBendStiffnessConstraintSet_scalar_deleting_dtor

// @f4 0x141df4fe0  Havok/common/base/container/array/hkarray.inl:169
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
    void hkArrayBase_hclBendStiffnessConstraintSet_Link_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclBendStiffnessConstraintSet_Link_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}

// @f4 0x141df5050  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hclBendStiffnessConstraintSet {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_hclBendStiffnessConstraintSet(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_hclBendStiffnessConstraintSet

// @f4 0x142b0aeb0  Havok/cloth/cloth/classes/reflections/hclBendStiffnessConstraintSetReflection.cpp:115
extern unsigned char hclBendStiffnessConstraintSetClass_Members[];
extern unsigned char hclConstraintSetClass[];
extern unsigned char hclBendStiffnessConstraintSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclBendStiffnessConstraintSetClass()
{
    hkClass_ctor(hclBendStiffnessConstraintSetClass, "hclBendStiffnessConstraintSet", hclConstraintSetClass, 56, 0, 0, 0, 0, hclBendStiffnessConstraintSetClass_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142b0af20  Havok/cloth/cloth/classes/reflections/hclBendStiffnessConstraintSetReflection.cpp:66
struct HavokClass;
struct HavokMember;

extern HavokClass hclBendStiffnessConstraintSetLinkClass;
extern const HavokMember hclBendStiffnessConstraintSet_LinkClass_Members[];

void hkClass_ctor(HavokClass* type, const char* name, const HavokClass* parent,
    int32_t objectSize, const void* implementedInterfaces, int32_t interfaceCount,
    const void* enums, int32_t enumCount, const HavokMember* members, int32_t memberCount,
    const void* defaults, const void* attributes, uint32_t flags, int32_t version);

void init_hclBendStiffnessConstraintSetLinkClass()
{
    hkClass_ctor(&hclBendStiffnessConstraintSetLinkClass, "hclBendStiffnessConstraintSetLink",
        0, 32, 0, 0, 0, 0, hclBendStiffnessConstraintSet_LinkClass_Members, 10, 0, 0, 0, 1);
}

// @f4 0x142b0af90  Havok/cloth/cloth/classes/reflections/hclBendStiffnessConstraintSetReflection.cpp:157
extern const void* hclBendStiffnessConstraintSetTypeInfo;
extern const void* hclBendStiffnessConstraintSetTypeInfo_m_scopedName;
extern void (*hclBendStiffnessConstraintSetTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hclBendStiffnessConstraintSetTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hclBendStiffnessConstraintSetTypeInfo_m_vtable;
extern unsigned __int64 hclBendStiffnessConstraintSetTypeInfo_m_size;
extern char str_hclBendStiffnessConstraintSet[];
extern char str_hclBendStiffnessConstraintSet_2[];
void* getVtablehclBendStiffnessConstraintSet();
void finishLoadedObjecthclBendStiffnessConstraintSet();
void cleanupLoadedObjecthclBendStiffnessConstraintSet();

void init_hclBendStiffnessConstraintSetTypeInfo()
{
	void* pResult = getVtablehclBendStiffnessConstraintSet();
	hclBendStiffnessConstraintSetTypeInfo = str_hclBendStiffnessConstraintSet;
	hclBendStiffnessConstraintSetTypeInfo_m_scopedName = str_hclBendStiffnessConstraintSet_2;
	hclBendStiffnessConstraintSetTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthclBendStiffnessConstraintSet;
	hclBendStiffnessConstraintSetTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthclBendStiffnessConstraintSet;
	hclBendStiffnessConstraintSetTypeInfo_m_vtable = pResult;
	hclBendStiffnessConstraintSetTypeInfo_m_size = 0x38;
}
