// Functions of Scaleform/gfx/GFx_ButtonDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "shared/ObjectSlot.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/RefCounted.h"

// @f4 0x14231e1d0  Scaleform/kernel/SF_RefCount.h:402
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ButtonActionBase_ctor_GFx_ButtonDef(ObjectSlot* destination, ObjectSlot* source)
{
    void* object = source->object;
    if (object)
        Scaleform_RefCountImpl_AddRef(object);
    destination->object = source->object;
    return destination;
}

// @f4 0x14231e210  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_ButtonActionBase_ctor_GFx_ButtonDef_2(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x14231e250  Scaleform/gfx/GFx_ButtonDef.cpp:129
namespace ns_Scaleform_GFx_ButtonDef_ctor {
// src: PC_PDB_2019 0x14231e250 (declaration types; members are read and written at byte offsets)
// Constructor of Scaleform::GFx::ButtonDef (??0ButtonDef@GFx@Scaleform@@QEAA@XZ): Resource and CharacterDef bases inline.

extern uint8_t Scaleform_GFx_Resource_vftable[];
extern uint8_t Scaleform_GFx_ButtonDef_vftable[];

struct AtomicInt
{
    volatile int32_t Value;

    void Store_Release(int32_t val)
    {
        Value;
        Value;
        Value = val;
    }
};

class LocalResource
{
public:
    LocalResource()
    {
        vtbl = Scaleform_GFx_Resource_vftable;
        RefCount.Store_Release(1);
        pLib = 0;
    }

    void* vtbl;
    AtomicInt RefCount;
    void* pLib;
};

class LocalCharacterDef : public LocalResource
{
public:
    LocalCharacterDef() { Id = 0x40000; }

    uint32_t Id;
};

template <class T>
struct ArrayLH
{
    void Init()
    {
        Data = 0;
        Size = 0;
        Capacity = 0;
    }

    T* Data;
    size_t Size;
    size_t Capacity;
};

struct ButtonRecord;
struct ButtonAction;
struct ButtonSoundDef;

class Scaleform_GFx_ButtonDef_ctor : public LocalCharacterDef
{
public:
    Scaleform_GFx_ButtonDef_ctor();

    ArrayLH<ButtonRecord> ButtonRecords;
    ArrayLH<ButtonAction> ButtonActions;
    ButtonSoundDef* pSound;
    bool Menu;
};

Scaleform_GFx_ButtonDef_ctor::Scaleform_GFx_ButtonDef_ctor()
{
    vtbl = Scaleform_GFx_ButtonDef_vftable;
    ButtonRecords.Init();
    ButtonActions.Init();
    pSound = 0;
    Menu = false;
}
}   // namespace ns_Scaleform_GFx_ButtonDef_ctor

// @f4 0x14231e2b0
namespace ns_Scaleform_GFx_ButtonRecord_ctor_GFx_ButtonDef {
struct Arg1;
struct ButtonRecord;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
	unsigned short u4c;
	char pad4e[0x2];
	unsigned int u50;
	unsigned char u54;
};

struct ButtonRecord
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
	unsigned short u4c;
	char pad4e[0x2];
	unsigned int u50;
	unsigned char u54;
};

void Scaleform_RefCountImpl_AddRef(unsigned __int64);

ButtonRecord* Scaleform_GFx_ButtonRecord_ctor(ButtonRecord* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	apThis->u8 = apArg1->u8;
	apThis->uc = apArg1->uc;
	apThis->u10 = apArg1->u10;
	apThis->u14 = apArg1->u14;
	apThis->u18 = apArg1->u18;
	apThis->u1c = apArg1->u1c;
	apThis->u20 = apArg1->u20;
	apThis->u28 = apArg1->u28;
	apThis->u30 = apArg1->u30;
	apThis->u38 = apArg1->u38;
	unsigned __int64 u402 = apArg1->u40;
	if (u402)
	{
	Scaleform_RefCountImpl_AddRef(u402);
	}
	apThis->u40 = apArg1->u40;
	apThis->u48 = apArg1->u48;
	apThis->u4c = (unsigned short)apArg1->u4c;
	apThis->u50 = apArg1->u50;
	apThis->u54 = (unsigned char)apArg1->u54;
	return apThis;
}
}   // namespace ns_Scaleform_GFx_ButtonRecord_ctor_GFx_ButtonDef

// @f4 0x14231e350  Scaleform/gfx/GFx_ButtonDef.h:86
struct UVTransformBlock {
    float row0[4];
    float row1[4];
    uint8_t member20[0x20];
    void* data;
    uint32_t flags;
    uint32_t unknown4c;
    uint32_t unknown50;
    bool dirty;
};

void Scaleform_Render_Cxform_ctor(void* member);

// src: reasoned name (initializes the two identity rows, the embedded member and the default flags)
UVTransformBlock* UVTransformBlock_Init(UVTransformBlock* block)
{
    block->row0[0] = 1.0f;
    block->row0[1] = 0.0f;
    block->row0[2] = 0.0f;
    block->row0[3] = 0.0f;
    block->row1[0] = 0.0f;
    block->row1[1] = 1.0f;
    block->row1[2] = 0.0f;
    block->row1[3] = 0.0f;
    Scaleform_Render_Cxform_ctor(block->member20);
    block->data = 0;
    block->flags = 0x40000;
    block->dirty = false;
    return block;
}

// @f4 0x14231e3a0
namespace ns_Scaleform_ArrayBase_dtor_ButtonActionBase {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_ButtonActionBase

// @f4 0x14231e410
namespace ns_Scaleform_ArrayData_dtor_ButtonActionBase {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace ns_Scaleform_ArrayData_dtor_ButtonActionBase

// @f4 0x14231e480  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_ButtonActionBase {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_ButtonActionBase

// @f4 0x14231e4e0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_ButtonRecord {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
namespace Scaleform {
class RefCountVImpl { public: virtual ~RefCountVImpl(); void Scaleform_RefCountImpl_Release(); /* Release */ };
template <class C>
class Ptr {
public:
    ~Ptr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    C* pObject;
};
namespace GFx {
class CharacterDef : public RefCountVImpl {};
struct ButtonRecord { uint8_t m_data[0x40]; Ptr<CharacterDef> pCharacterDef; uint64_t m_unk48, m_unk50, m_unk58; };
}
struct ArrayDefaultPolicy { size_t Capacity; };
template <class T, int SID>
struct AllocatorLH {
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T* p, size_t count) {
        p += count - 1;
        for (size_t i = 0; i < count; ++i, --p)
            p->~T();
    }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    ~ArrayDataBase();
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
}

using namespace Scaleform;
typedef GFx::ButtonRecord TFRange;

// src: PC_PDB_2019 0x14231e4e0
template <>
ArrayDataBase<TFRange, AllocatorLH<TFRange, 258>, ArrayDefaultPolicy>::~ArrayDataBase() {
    AllocatorLH<TFRange, 258>::DestructArray(Data, Size);
    AllocatorLH<TFRange, 258>::Free(Data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_ButtonRecord

// @f4 0x14231e550
namespace ns_Scaleform_ArrayLH_dtor_ButtonActionBase {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImpl_Release(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            Scaleform_RefCountImpl_Release(*entry);
        --entry;
        --count;
    }
    Scaleform_Memory_pGlobalHeap->functions[12](Scaleform_Memory_pGlobalHeap, array->data);
}
}   // namespace ns_Scaleform_ArrayLH_dtor_ButtonActionBase

// @f4 0x14231e5d0  Scaleform/gfx/GFx_ButtonDef.cpp:134
namespace ns_Scaleform_GFx_ButtonDef_dtor {
struct MemoryHeap {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(void* ptr);
};

struct ButtonDef {
    void* vtable;
    uint8_t unk08[0x18];
    uint8_t unk20[0x18];
    void** ButtonActions_Data_Data;
    uint64_t ButtonActions_Data_Size;
    uint8_t unk48[8];
    void* pScale9Grid;
};

extern void* Scaleform_GFx_ButtonDef_vftable;
extern void* Scaleform_GFx_Resource_vftable;
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImpl_Release(void* ptr);
void Scaleform_ArrayDataBase_dtor_ButtonRecord(void* obj);

void Scaleform_GFx_ButtonDef_dtor(ButtonDef* obj)
{
    obj->vtable = &Scaleform_GFx_ButtonDef_vftable;
    Scaleform_Memory_pGlobalHeap->unk60(obj->pScale9Grid);

    uint64_t count = obj->ButtonActions_Data_Size;
    void** items = obj->ButtonActions_Data_Data;
    void** end = items + (count - 1);
    for (uint64_t i = count; i != 0; i--)
    {
        void* item = *end;
        if (item != 0)
            Scaleform_RefCountImpl_Release(item);
        end--;
    }

    Scaleform_Memory_pGlobalHeap->unk60(obj->ButtonActions_Data_Data);
    Scaleform_ArrayDataBase_dtor_ButtonRecord(&obj->unk20);
    obj->vtable = &Scaleform_GFx_Resource_vftable;
}
}   // namespace ns_Scaleform_GFx_ButtonDef_dtor

// @f4 0x14231e680
uint64_t operator_delete_BGSAIWorldLocation(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t Scaleform_Ptr_Scaleform_GFx_ButtonActionBase_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_Release(value131);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        operator_delete_BGSAIWorldLocation(arg1);
    }
    return arg1;
}

// @f4 0x14231e6c0
namespace ns_Scaleform_GFx_ButtonDef_scalar_deleting_dtor {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ButtonDef_dtor(void* apThis);

void* Scaleform_GFx_ButtonDef_scalar_deleting_dtor(void* apThis, unsigned int auiFlags)
{
	Scaleform_GFx_ButtonDef_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace ns_Scaleform_GFx_ButtonDef_scalar_deleting_dtor

// @f4 0x14231e700
uint64_t operator_delete_BGSAIWorldLocation(uint64_t);
uint64_t Scaleform_RefCountImpl_Release(uint64_t);

uint64_t Scaleform_GFx_ButtonRecord_scalar_deleting_dtor(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (!(value131 == 0)) {
        Scaleform_RefCountImpl_Release(value131);
    }
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        operator_delete_BGSAIWorldLocation(arg1);
    }
    return arg1;
}

// @f4 0x14231e740  Scaleform/gfx/GFx_ButtonDef.cpp:279
namespace ns_Scaleform_GFx_ButtonDef_AddButtonAction {
struct GFxRefCounted;
void Scaleform_RefCountImpl_AddRef(GFxRefCounted* object) throw();
void Scaleform_RefCountImpl_Release(GFxRefCounted* object) throw();

// A reference-holding pointer: adds a reference on copy and drops it on destruction.
struct GFxRefPtr {
    GFxRefCounted* object;

    GFxRefPtr(GFxRefCounted* p) : object(p)
    {
        if (p)
            Scaleform_RefCountImpl_AddRef(p);
    }
    GFxRefPtr(const GFxRefPtr& other)
    {
        if (other.object)
            Scaleform_RefCountImpl_AddRef(other.object);
        object = other.object;
    }
    ~GFxRefPtr()
    {
        if (object)
            Scaleform_RefCountImpl_Release(object);
    }
};

struct GFxRefPtrArray;
void Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonActionBase(GFxRefPtrArray* array, const void* heapAddr, uint64_t newSize) throw();

struct GFxRefPtrArray {
    GFxRefPtr* data;
    uint64_t size;
    uint64_t capacity;

    void PushBack(const GFxRefPtr& value)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonActionBase(this, this, size + 1);
        new (&data[size - 1]) GFxRefPtr(value);
    }
};

struct GFxObjectOwner {
    char unk00[0x38];
    GFxRefPtrArray objects;

    void AddObject(GFxRefCounted* object);
};

// src: reasoned name (appends a referenced object to the owner's array)
void GFxObjectOwner::AddObject(GFxRefCounted* act)
{
    GFxRefPtr ref(act);
    objects.PushBack(ref);
}
}   // namespace ns_Scaleform_GFx_ButtonDef_AddButtonAction

// @f4 0x14231e7b0  Scaleform/kernel/sf_allocator.h:326
namespace ns_Scaleform_ConstructorMov_Construct_ButtonActionBase {
void Scaleform_RefCountImpl_AddRef(void* value);

struct ReferenceHolder
{
    void* unknown000;
};

void Scaleform_ConstructorMov_Construct_ButtonActionBase(ReferenceHolder* p, ReferenceHolder* source)
{
    if (p == NULL)
        return;
    void* value = source->unknown000;
    if (value != NULL)
        Scaleform_RefCountImpl_AddRef(value);
    p->unknown000 = source->unknown000;
}
}   // namespace ns_Scaleform_ConstructorMov_Construct_ButtonActionBase

// @f4 0x14231e910  Scaleform/kernel/sf_allocator.h:365
void Scaleform_RefCountImpl_Release(void* p) throw();

void Scaleform_ConstructorMov_DestructArray_ButtonActionBase(void** items, uint64_t count)
{
    uint64_t i = count;
    void** p = items + (count - 1);
    while (i != 0)
    {
        if (*p)
            Scaleform_RefCountImpl_Release(*p);
        --p;
        --i;
    }
}

// @f4 0x14231e960  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_ButtonRecord_DestructArray {
struct Resource;
struct ResourceEntry;

void Scaleform_RefCountImpl_Release(Resource* resource);

struct EntryReference
{
    Resource* resource;
};

void Scaleform_ConstructorMov_Scaleform_GFx_ButtonRecord_DestructArray(ResourceEntry* p, size_t count)
{
    const size_t entrySize = 0x60;
    const size_t referenceOffset = 0x40;

    if (count != 0)
    {
        uintptr_t address = reinterpret_cast<uintptr_t>(p) -
                            (entrySize - referenceOffset) + count * entrySize;
        size_t remaining = count;
        do
        {
            Resource* resource = reinterpret_cast<const EntryReference*>(address)->resource;
            if (resource)
                Scaleform_RefCountImpl_Release(resource);
            address -= entrySize;
        } while (--remaining != 0);
    }
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_GFx_ButtonRecord_DestructArray

// @f4 0x14231e9b0  Scaleform/gfx/GFx_ButtonDef.h:142
namespace ns_Scaleform_GFx_ButtonDef_GetBoundsLocal {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
};

Object* Scaleform_GFx_ButtonDef_GetBoundsLocal(void* context, Object* object)
{
    object->unknown000 = 0;
    object->unknown008 = 0;
    return object;
}
}   // namespace ns_Scaleform_GFx_ButtonDef_GetBoundsLocal

// @f4 0x14231e9c0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x14231e9d0  Scaleform/kernel/sf_array.h:100
// Stand-in for the object this getter reads; only the accessed field is known.
struct Unk {
    void* unk00;
    void* unk08;
    void* unk10;
};

// Returns the pointer-sized field at offset 0x10.
void* Scaleform_ArrayDataBase_GetCapacity_ButtonRecord(Unk* obj) {
    return obj->unk10;
}

// @f4 0x14231e9e0  Scaleform/gfx/GFx_ButtonDef.h:167
int Scaleform_GFx_ButtonDef_GetResourceTypeCode(void* self) { return 33024; }

// @f4 0x14231e9f0  Scaleform/gfx/GFx_ButtonDef.h:138
int Scaleform_GFx_ButtonDef_GetType(void* self) { return 6; }

// @f4 0x14231eae0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_ButtonActionBase {

void Scaleform_RefCountImpl_AddRef(RefCounted* object) throw();

// Counted reference: copying it adds a reference to the target.
struct RefPtr
{
    RefCounted* object;

    RefPtr(const RefPtr& other)
    {
        if (other.object)
            Scaleform_RefCountImpl_AddRef(other.object);
        object = other.object;
    }
};

// Growable array of counted references.
struct RefPtrArray
{
    RefPtr* data;
    uint64_t size;  // 0x08
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonActionBase(RefPtrArray* array, RefPtrArray* allocator, uint64_t newSize);

// Appends a copy of the reference to the end of the array.
void Scaleform_ArrayBase_PushBack_ButtonActionBase(RefPtrArray* array, const RefPtr& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonActionBase(array, array, array->size + 1);
    new (&array->data[array->size - 1]) RefPtr(val);
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_ButtonActionBase

// @f4 0x14231eb40  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_ButtonActionBase {
struct Object
{
    void** items;
    uint64_t count;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonActionBase(Object* object, Object* target, uint64_t count);
void Scaleform_RefCountImpl_AddRef(void* source);

void Scaleform_ArrayData_PushBack_ButtonActionBase(Object* object, void* const& val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonActionBase(object, object, object->count + 1);
    void** last = &object->items[object->count - 1];
    if (last != NULL)
    {
        if (val != NULL)
            Scaleform_RefCountImpl_AddRef(val);
        *last = val;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_ButtonActionBase

// @f4 0x14231f490  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ButtonActionBase {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
namespace GFx {
class ButtonActionBase;
}
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x14231f490
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>, 258> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::ButtonActionBase>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ButtonActionBase

// @f4 0x14231f530  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ButtonRecord {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	namespace GFx { struct ButtonRecord { char data[96]; }; }

	template <class T, int Stat>
	struct AllocatorLH : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return 0; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x14231f530
	template <>
	void ArrayDataBase<GFx::ButtonRecord, AllocatorLH<GFx::ButtonRecord, 258>, ArrayDefaultPolicy >::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH<GFx::ButtonRecord, 258> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (GFx::ButtonRecord*)Alloc::Realloc(Data, sizeof(GFx::ButtonRecord) * capacity);
			else
				Data = (GFx::ButtonRecord*)Alloc::Alloc(pheapAddr, sizeof(GFx::ButtonRecord) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ButtonRecord

// @f4 0x14231f5d0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_ButtonRecord {
struct DisplayResource;

struct ButtonRecord
{
    float transform[2][4];
    void* resourceState[4];
    DisplayResource* pFilters;
    uint32_t CharacterId;
    uint32_t characterId;
    uint32_t BlendMode;
    bool Flags;
    uintptr_t renderState;
};

struct DisplayEntryArray
{
    ButtonRecord* entries;
    size_t count;
    size_t capacity;

    void Scaleform_ArrayData_Resize_ButtonRecord(size_t newCount);
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonRecord(DisplayEntryArray* array, const void* heapAddress, size_t newCount);
void Scaleform_ConstructorMov_Scaleform_GFx_ButtonRecord_ConstructArray(ButtonRecord* first, size_t count);

void DisplayEntryArray::Scaleform_ArrayData_Resize_ButtonRecord(size_t newSize)
{
    const size_t oldCount = count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonRecord(this, this, newSize);
    if (newSize > oldCount)
        Scaleform_ConstructorMov_Scaleform_GFx_ButtonRecord_ConstructArray(entries + oldCount, newSize - oldCount);
}
}   // namespace ns_Scaleform_ArrayData_Resize_ButtonRecord

// @f4 0x14231f620  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonActionBase {
extern void Scaleform_RefCountImpl_Release(void* ptr);

struct PointerArray;
extern void Scaleform_ArrayDataBase_Reserve_ButtonActionBase(PointerArray* arr, void* allocator, size_t newCapacity);

struct PointerItem {
    void* ptr;

    ~PointerItem() {
        if (ptr) {
            Scaleform_RefCountImpl_Release(ptr);
        }
    }
};

struct PointerArray {
    PointerItem* data;
    size_t size;
    size_t capacity;
};

static void DestructArray(PointerItem* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p) {
        p->~PointerItem();
    }
}

void Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonActionBase(PointerArray* arr, void* pheapAddr, size_t newSize) {
    size_t oldSize = arr->size;
    if (newSize < oldSize) {
        DestructArray(arr->data + newSize, oldSize - newSize);
        if (newSize < (arr->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_ButtonActionBase(arr, pheapAddr, newSize);
        }
    } else if (newSize > arr->capacity) {
        Scaleform_ArrayDataBase_Reserve_ButtonActionBase(arr, pheapAddr, newSize + (newSize >> 2));
    }
    arr->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonActionBase

// @f4 0x14231f6d0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonRecord {
extern "C" void Scaleform_RefCountImpl_Release(void* value);
extern "C" void Scaleform_ArrayDataBase_Reserve_ButtonRecord(void* self, void* arg, size_t capacity);

// One 0x60-byte slot of the table.  src: reasoned name
struct ButtonRecord {
    char pad00[0x40];
    void* pFilters;            // +0x40
    char pad48[0x18];
};

// The growable table.  src: reasoned name
struct Table {
    ButtonRecord* data;             // +0x00
    size_t size;            // +0x08
    size_t capacity;        // +0x10
};

// Resizes the table, tearing down the slots above the new size.  src: reasoned name
void Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonRecord(Table* self, void* pheapAddr, size_t newSize)
{
    size_t oldSize = self->size;
    if (newSize < oldSize) {
        size_t count = oldSize - newSize;
        ButtonRecord* slot = self->data + count + newSize - 1;
        for (; count != 0; --count) {
            if (slot->pFilters != NULL)
                Scaleform_RefCountImpl_Release(slot->pFilters);
            --slot;
        }

        if (newSize < self->capacity / 2)
            Scaleform_ArrayDataBase_Reserve_ButtonRecord(self, pheapAddr, newSize);
        self->size = newSize;
    } else if (newSize > self->capacity) {
        Scaleform_ArrayDataBase_Reserve_ButtonRecord(self, pheapAddr, newSize + newSize / 4);
        self->size = newSize;
    } else {
        self->size = newSize;
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ButtonRecord

// @f4 0x14231f7b0  Scaleform/gfx/GFx_ButtonDef.cpp:142
namespace ns_Scaleform_GFx_SkipButtonSoundDef {
namespace Scaleform
{
namespace GFx
{
// src: PC_PDB_2019 Scaleform::GFx::Stream
class Stream
{
public:
    unsigned int ReadUInt(unsigned int bitcount);  // src: PC_PDB_2019 0x1422fbc20

    void Align()
    {
        UnusedBits = 0;
    }

    void EnsureBufferSize1()
    {
        if (static_cast<int>(DataSize - Pos) < 1)
        {
            PopulateBuffer1();
        }
    }

    void EnsureBufferSize(int size)
    {
        if (static_cast<int>(DataSize - Pos) < size)
        {
            PopulateBuffer(size);
        }
    }

    unsigned char ReadU8()
    {
        Align();
        EnsureBufferSize1();
        return pBuffer[Pos++];
    }

    unsigned short ReadU16()
    {
        Align();
        EnsureBufferSize(2);
        unsigned short value = static_cast<unsigned short>(pBuffer[Pos] | (pBuffer[Pos + 1] << 8));
        Pos += 2;
        return value;
    }

    void SkipU32()
    {
        Align();
        EnsureBufferSize(4);
        Pos += 4;
    }

private:
    bool PopulateBuffer1();  // src: PC_PDB_2019 0x1422fa580
    bool PopulateBuffer(int size);  // src: PC_PDB_2019 0x1422fa590

    char m_pad00[0x29];
    unsigned char UnusedBits;
    char m_pad2A[0x22];
    unsigned int Pos;
    unsigned int DataSize;
    char m_pad54[0xc];
    unsigned char* pBuffer;
};

// src: PC_PDB_2019 Scaleform::GFx::LoadProcess
class LoadProcess
{
public:
    Stream* GetStream()
    {
        return pAltStream ? pAltStream : reinterpret_cast<Stream*>(unk50);
    }

    unsigned short ReadU16()
    {
        return GetStream()->ReadU16();
    }

private:
    char m_pad000[0x50];
    char unk50[0x3c8];
    Stream* pAltStream;
};

// src: PC_PDB_2019 0x14231f7b0
void SkipButtonSoundDef(LoadProcess* p)
{
    Stream* in = p->GetStream();
    for (int i = 0; i < 4; ++i)
    {
        if (p->ReadU16() == 0)
        {
            continue;
        }
        in->ReadUInt(2);
        in->ReadUInt(1);
        in->ReadUInt(1);
        bool hasEnvelope = in->ReadUInt(1) != 0;
        bool hasLoops = in->ReadUInt(1) != 0;
        bool hasOutPoint = in->ReadUInt(1) != 0;
        if (in->ReadUInt(1) != 0)
        {
            in->SkipU32();
        }
        if (hasOutPoint)
        {
            in->SkipU32();
        }
        if (hasLoops)
        {
            in->ReadU16();
        }
        if (hasEnvelope)
        {
            int pointCount = in->ReadU8();
            for (int j = 0; j < pointCount; ++j)
            {
                in->SkipU32();
                in->ReadU16();
                in->ReadU16();
            }
        }
    }
}
}
}
}   // namespace ns_Scaleform_GFx_SkipButtonSoundDef

// @f4 0x142b245b0  Scaleform/kernel/sf_hash.h:518
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_ButtonDef()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
