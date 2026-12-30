// Functions of Scaleform/render/Render_TreeText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include "shared/ConstructedObject.h"
#include "shared/Matrix3x4.h"
#include "shared/ObjectSlot.h"

// @f4 0x1423f1750  Scaleform/kernel/sf_allocator.h:80
namespace ns_Scaleform_ConstructAlt_TreeText {
uint64_t Scaleform_Render_TreeText_NodeData_ctor_ContextImpl(uint64_t, uint64_t);

uint64_t Scaleform_ConstructAlt_TreeText(uint64_t p, uint64_t source)
{
    uint64_t outputValue1;
    if (!(p == 0)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(source);
        outputValue1 = value1;
        const uint64_t callResult1 = Scaleform_Render_TreeText_NodeData_ctor_ContextImpl(p, reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult1;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_Scaleform_ConstructAlt_TreeText

// @f4 0x1423f1790  Scaleform/render/Render_Context.h:755
namespace ns_Scaleform_Render_ContextImpl_Context_CreateEntry_TreeText_NonlocalCloneArg {
struct MemoryHeap;

// The factory's virtual interface; the allocation entry point is at +0x50.
// src: reasoned name
struct FactoryVtable {
    void* unused00[10];
    void* (*allocate)(MemoryHeap* self, uint32_t size, uint32_t flags);  // +0x50
};

// A factory object.  src: reasoned name
struct MemoryHeap {
    FactoryVtable* vtable;  // +0x00
};

// An owner whose first member is the factory.  src: reasoned name
struct Context {
    MemoryHeap* pHeap;  // +0x00
};

// The argument record the new object is initialised from.  src: reasoned name
struct CreationArg {
    void* value;  // +0x00
};

// Initialises the newly allocated object from the argument.  src: reasoned name
extern "C" void Scaleform_Render_TreeText_NodeData_ctor_ContextImpl(void* created, void** value);

// Finishes the creation through the owner.  src: reasoned name
extern "C" void Scaleform_Render_ContextImpl_Context_createEntryHelper(Context* self, void* created);

// Allocates a 0xb0-byte object and initialises it.  src: reasoned name
void CreateObject(Context* self, CreationArg* source)
{
    MemoryHeap* factory = self->pHeap;
    void* created = factory->vtable->allocate(factory, 0xB0, 0);

    if (created != NULL) {
        void* value = source->value;
        Scaleform_Render_TreeText_NodeData_ctor_ContextImpl(created, &value);
    }

    Scaleform_Render_ContextImpl_Context_createEntryHelper(self, created);
}
}   // namespace ns_Scaleform_Render_ContextImpl_Context_CreateEntry_TreeText_NonlocalCloneArg

// @f4 0x1423f17f0
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeText_ContextData_ImplMixin {
// Scaleform copy constructor: calls base ctor, sets vftable, returns this // src: PDB 1.10.155

struct TreeNode_NodeData { // src: PDB 1.10.155
    void *vftable;
};

void *Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(void *thisptr, const void *that); // TreeNode::NodeData::NodeData // src: PDB 1.10.155

extern const unsigned char Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeText[];

void *Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeText_ContextData_ImplMixin(void *thisptr, const void *that) { // ContextData_ImplMixin copy ctor // src: PDB 1.10.155
    Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(thisptr, that);
    *(void **)thisptr = (void *)&Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeText;
    return thisptr;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeText_ContextData_ImplMixin

// @f4 0x1423f1820  Scaleform/render/Render_Context.h:962
uint64_t Scaleform_Render_TreeNode_NodeData_ctor_NonlocalCloneArg(uint64_t, uint64_t);

extern unsigned char Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeText[];

uint64_t Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeText_NonlocalCloneArg(uint64_t self, uint64_t src)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(src);
    outputValue1 = value1;
    Scaleform_Render_TreeNode_NodeData_ctor_NonlocalCloneArg(self, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeText);
    return self;
}

// @f4 0x1423f1850  Scaleform/render/Render_Context.h:960
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeText_EntryData {
// Base constructor of the object.
void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(ConstructedObject* object);

extern const char Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeText;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeText_EntryData(ConstructedObject* object)
{
    Scaleform_Render_TreeNode_NodeData_ctor_EntryData(object);
    object->vtable = &Scaleform_Render_ContextImpl_ContextData_ImplMixin_vftable_TreeText;
    return object;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_ctor_TreeText_EntryData

// @f4 0x1423f18b0  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_DocView_ctor_Render_TreeText {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Text_DocView_ctor_Render_TreeText(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Text_DocView_ctor_Render_TreeText(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_RefCountImpl_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_DocView_ctor_Render_TreeText

// @f4 0x1423f18f0  Scaleform/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_Render_TextLayout_ctor {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_TextLayout_ctor(const ObjectPtr& other);
};

// Copies the other pointer, taking a reference.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_TextLayout_ctor(const ObjectPtr& src)
{
    if (src.object)
        Scaleform_RefCountImpl_AddRef(src.object);
    object = src.object;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TextLayout_ctor

// @f4 0x1423f1940
namespace ns_Scaleform_Render_TreeText_NodeData_ctor {
// A reference-counted object: the base subobject, two smart pointers and a flag.
// src: reasoned name
struct NodeData {
    void** m_pVtable;           // 0x00
    uint8_t m_pad08[0x88];      // 0x08
    void* m_pRef90;             // 0x90
    void* m_pRef98;             // 0x98
    uint8_t m_bFlagA0;          // 0xa0
};

// Copies the base subobject.  src: traced callee
extern "C" void Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(void* self, const void* other);

// Takes a reference on the object.  src: traced callee
extern "C" void Scaleform_RefCountImpl_AddRef(void* object);

// The vtable of the copy.  src: RTTI
extern "C" char Scaleform_Render_TreeText_NodeData_vftable[];

// Copies the object, keeping references on the two smart pointers.
// src: reasoned name
NodeData* Scaleform_Render_TreeText_NodeData_ctor(NodeData* self, const NodeData* other)
{
    Scaleform_Render_TreeNode_NodeData_ctor_AS3_All(self, other);
    self->m_pVtable = (void**)Scaleform_Render_TreeText_NodeData_vftable;

    if (other->m_pRef90)
        Scaleform_RefCountImpl_AddRef(other->m_pRef90);
    self->m_pRef90 = other->m_pRef90;

    if (other->m_pRef98)
        Scaleform_RefCountImpl_AddRef(other->m_pRef98);
    self->m_pRef98 = other->m_pRef98;

    self->m_bFlagA0 = other->m_bFlagA0;
    return self;
}
}   // namespace ns_Scaleform_Render_TreeText_NodeData_ctor

// @f4 0x1423f19c0  Scaleform/render/Render_TreeText.cpp:38
uint64_t Scaleform_Render_TreeNode_NodeData_ctor_NonlocalCloneArg(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_RefCountImpl_AddRef(uint64_t);

extern unsigned char Scaleform_Render_TreeText_NodeData_vftable[];

uint64_t Scaleform_Render_TreeText_NodeData_ctor_ContextImpl(uint64_t self, uint64_t src, uint64_t arg3, uint64_t arg4)
{
    uint64_t outputValue1;
    uint64_t result;
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(src);
    outputValue1 = value151;
    Scaleform_Render_TreeNode_NodeData_ctor_NonlocalCloneArg(self, reinterpret_cast<uintptr_t>(&outputValue1), arg3, arg4);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(Scaleform_Render_TreeText_NodeData_vftable);
    const uint64_t value491 = *reinterpret_cast<const uint64_t*>(src);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value491 + 0x90);
    if (!(value521 == 0)) {
        Scaleform_RefCountImpl_AddRef(value521);
    }
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value491 + 0x90);
    *reinterpret_cast<uint64_t*>(self + 0x90) = value691;
    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(src);
    const uint64_t value861 = *reinterpret_cast<const uint64_t*>(value831 + 0x98);
    if (!(value861 == 0)) {
        Scaleform_RefCountImpl_AddRef(value861);
    }
    const uint64_t value1031 = *reinterpret_cast<const uint64_t*>(value831 + 0x98);
    *reinterpret_cast<uint64_t*>(self + 0x98) = value1031;
    const uint64_t value1171 = *reinterpret_cast<const uint64_t*>(src);
    const uint8_t value1251 = *reinterpret_cast<const uint8_t*>(value1171 + 0xa0);
    *reinterpret_cast<uint8_t*>(self + 0xa0) = static_cast<uint8_t>(static_cast<uint32_t>(value1251));
    result = self;
    return result;
}

// @f4 0x1423f1a60  Scaleform/render/Render_TreeText.cpp:32
namespace ns_Scaleform_Render_TreeText_NodeData_ctor_2 {
struct NodeData;

struct NodeData
{
	char* p0;
	char pad08[0x88];
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned char ua0;
};

extern char Scaleform_Render_TreeText_NodeData_vftable[];
void Scaleform_Render_TreeNode_NodeData_ctor_EntryData(NodeData*, unsigned int);

NodeData* Scaleform_Render_TreeText_NodeData_ctor_2(NodeData* apThis)
{
	Scaleform_Render_TreeNode_NodeData_ctor_EntryData(apThis, 5);
	apThis->p0 = Scaleform_Render_TreeText_NodeData_vftable;
	apThis->u90 = 0;
	apThis->u98 = 0;
	apThis->ua0 = 0;
	return apThis;
}
}   // namespace ns_Scaleform_Render_TreeText_NodeData_ctor_2

// @f4 0x1423f1aa0
extern "C" {
    void Scaleform_Render_StateData_destroyBag_NotEmpty(void* param);
    void Scaleform_Render_ContextImpl_EntryData_dtor(void* param);
}

void Scaleform_Render_ContextImpl_ContextData_ImplMixin_dtor_TreeText(void* param) {
    void* rcx_ptr = (uint8_t*)param + 0x40;
    if (*(uint64_t*)rcx_ptr != 0) {
        Scaleform_Render_StateData_destroyBag_NotEmpty(rcx_ptr);
    }
    Scaleform_Render_ContextImpl_EntryData_dtor(param);
}

// @f4 0x1423f1ae0  Scaleform/render/Render_TreeText.cpp:43
namespace ns_Scaleform_Render_TreeText_NodeData_dtor {
extern "C" void* Scaleform_Render_TreeText_NodeData_vftable;
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Scaleform_Render_StateData_destroyBag_NotEmpty(void* self);
extern "C" void Scaleform_Render_ContextImpl_EntryData_dtor(void* self);

struct NodeData {
    void* vtable;
    uint8_t unk08[0x38];
    void* ptr40;
    uint8_t unk48[0x48];
    void* ptr90;
    void* ptr98;
};

extern "C" void Scaleform_Render_TreeText_NodeData_dtor(NodeData* self)
{
    self->vtable = &Scaleform_Render_TreeText_NodeData_vftable;
    if (self->ptr98 != nullptr) {
        Scaleform_RefCountImpl_Release(self->ptr98);
    }
    if (self->ptr90 != nullptr) {
        Scaleform_RefCountImpl_Release(self->ptr90);
    }
    if (self->ptr40 != nullptr) {
        Scaleform_Render_StateData_destroyBag_NotEmpty(&self->ptr40);
    }
    Scaleform_Render_ContextImpl_EntryData_dtor(self);
}
}   // namespace ns_Scaleform_Render_TreeText_NodeData_dtor

// @f4 0x1423f1b40
void Scaleform_Render_TreeNode_NodeData_operator_assign(void* apThis);

void* Scaleform_Render_ContextImpl_ContextData_ImplMixin_operator_assign_TreeText(void* apThis)
{
	Scaleform_Render_TreeNode_NodeData_operator_assign(apThis);
	return apThis;
}

// @f4 0x1423f1b60  Scaleform/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_DocView_operator_assign_Render_TreeText {
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_Text_DocView_operator_assign_Render_TreeText(ObjectSlot* destination, ObjectSlot* src)
{
    void* sourceObject = src->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = src->object;
    return destination;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_DocView_operator_assign_Render_TreeText

// @f4 0x1423f1ba0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Text_DocView_operator_assign_Render_TreeText_2 {
struct Object;
void Scaleform_RefCountImpl_AddRef(Object* object);
void Scaleform_RefCountImpl_Release(Object* object);
// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_Text_DocView_operator_assign_Render_TreeText_2(Object* other);
};

// Takes a reference to the new object and drops the old one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_Text_DocView_operator_assign_Render_TreeText_2(Object* psrc)
{
    if (psrc)
        Scaleform_RefCountImpl_AddRef(psrc);
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = psrc;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Text_DocView_operator_assign_Render_TreeText_2

// @f4 0x1423f1be0  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_TextLayout_operator_assign_Render_TreeText {
struct Object;
void Scaleform_RefCountImpl_Release(Object* object);

// An owning pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_Render_TextLayout_operator_assign_Render_TreeText(Object* other);
};

// Releases the current object and takes the new one.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_Render_TextLayout_operator_assign_Render_TreeText(Object* src)
{
    if (object)
        Scaleform_RefCountImpl_Release(object);
    object = src;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_TextLayout_operator_assign_Render_TreeText

// @f4 0x1423f1c20  Scaleform/kernel/SF_RefCount.h:447
void Scaleform_RefCountImpl_AddRef(void* object);
void Scaleform_RefCountImpl_Release(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_Render_TextLayout_operator_assign_Render_TreeText_2(ObjectSlot* destination, ObjectSlot* source)
{
    void* sourceObject = source->object;
    if (sourceObject)
        Scaleform_RefCountImpl_AddRef(sourceObject);
    void* destinationObject = destination->object;
    if (destinationObject)
        Scaleform_RefCountImpl_Release(destinationObject);
    destination->object = source->object;
    return destination;
}

// @f4 0x1423f1c60
namespace ns_Scaleform_Render_TreeText_NodeData_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x90];
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned char ua0;
};

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
	unsigned __int64 u98;
	unsigned char ua0;
};

void Scaleform_Render_TreeNode_NodeData_operator_assign();
void Scaleform_RefCountImpl_AddRef(unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);

Object* Scaleform_Render_TreeText_NodeData_operator_assign(Object* apThis, Arg1* apArg1)
{
	Scaleform_Render_TreeNode_NodeData_operator_assign();
	unsigned __int64 u902 = apArg1->u90;
	if (u902)
	{
	Scaleform_RefCountImpl_AddRef(u902);
	}
	unsigned __int64 u903 = apThis->u90;
	if (u903)
	{
	Scaleform_RefCountImpl_Release(u903);
	}
	apThis->u90 = apArg1->u90;
	unsigned __int64 u982 = apArg1->u98;
	if (u982)
	{
	Scaleform_RefCountImpl_AddRef(u982);
	}
	unsigned __int64 u983 = apThis->u98;
	if (u983)
	{
	Scaleform_RefCountImpl_Release(u983);
	}
	apThis->u98 = apArg1->u98;
	apThis->ua0 = (unsigned char)apArg1->ua0;
	return apThis;
}
}   // namespace ns_Scaleform_Render_TreeText_NodeData_operator_assign

// @f4 0x1423f1d20
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_TreeText {
extern "C" void Scaleform_Render_StateData_destroyBag_NotEmpty(void* self);
extern "C" void Scaleform_Render_ContextImpl_EntryData_dtor(void* self);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct Cls {
    uint8_t unk00[0x40];
    void* unk40;
};

extern "C" Cls* Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_TreeText(Cls* self, uint32_t flags)
{
    if (self->unk40 != nullptr) {
        Scaleform_Render_StateData_destroyBag_NotEmpty(&self->unk40);
    }
    Scaleform_Render_ContextImpl_EntryData_dtor(self);
    if (flags & 1) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_scalar_deleting_dtor_TreeText

// @f4 0x1423f1d70
namespace ns_Scaleform_Render_TreeText_NodeData_scalar_deleting_dtor {
struct ReferenceCounted;
struct NodeData;

struct StateBag
{
    uintptr_t payload;
    void* pData;
};

extern const void* const Scaleform_Render_TreeText_NodeData_vftable[];
void Scaleform_RefCountImpl_Release(ReferenceCounted* value);
void Scaleform_Render_StateData_destroyBag_NotEmpty(StateBag* value);
void Scaleform_Render_ContextImpl_EntryData_dtor(NodeData* object);
void operator_delete_BGSAIWorldLocation(void* memory);

struct NodeData
{
    const void* const* vtable;
    uintptr_t baseState[7];
    StateBag managedValue;
    uintptr_t containerState[8];
    ReferenceCounted* source;
    ReferenceCounted* destination;

    NodeData* Scaleform_Render_TreeText_NodeData_scalar_deleting_dtor(unsigned int destructionFlags);
};

NodeData* NodeData::Scaleform_Render_TreeText_NodeData_scalar_deleting_dtor(unsigned int destructionFlags)
{
    vtable = Scaleform_Render_TreeText_NodeData_vftable;
    if (destination)
        Scaleform_RefCountImpl_Release(destination);
    if (source)
        Scaleform_RefCountImpl_Release(source);
    if (managedValue.payload)
        Scaleform_Render_StateData_destroyBag_NotEmpty(&managedValue);
    Scaleform_Render_ContextImpl_EntryData_dtor(this);

    if (destructionFlags & 1)
        operator_delete_BGSAIWorldLocation(this);
    return this;
}
}   // namespace ns_Scaleform_Render_TreeText_NodeData_scalar_deleting_dtor

// @f4 0x1423f1de0  Scaleform/render/Render_TreeText.cpp:742
extern "C" void Scaleform_Render_TreeText_Filter_InitByDefaultValues(void* self);
extern "C" void Scaleform_Render_TreeText_SetFilters(void* self, void* ptr, uint32_t flag);

extern "C" void Scaleform_Render_TreeText_ClearFilters(void* self)
{
    uint8_t local[0x20];
    *reinterpret_cast<uint32_t*>(local) = 0;
    Scaleform_Render_TreeText_Filter_InitByDefaultValues(local);
    Scaleform_Render_TreeText_SetFilters(self, local, 1);
}

// @f4 0x1423f1e80  Scaleform/render/Render_Context.h:966
extern uint32_t Scaleform_Render_ContextImpl_ConstructCopyCalls;

void* Scaleform_Render_LinearHeap_Alloc(void*, int);
void Scaleform_Render_TreeText_NodeData_ctor(void*, void*);

void Scaleform_Render_ContextImpl_ContextData_ImplMixin_ConstructCopy_TreeText(void* object, void* object2)
{
    Scaleform_Render_ContextImpl_ConstructCopyCalls++;
    void* result = Scaleform_Render_LinearHeap_Alloc(object2, 176);
    if (result != 0) {
        Scaleform_Render_TreeText_NodeData_ctor(result, object);
    }
}

// @f4 0x1423f1ec0  Scaleform/render/Render_Context.h:971
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_CopyTo_TreeText {
extern uint32_t Scaleform_Render_ContextImpl_CopyCalls;

void Scaleform_Render_TreeText_NodeData_operator_assign(void*, void*);

void Scaleform_Render_ContextImpl_ContextData_ImplMixin_CopyTo_TreeText(void* object, void* pdest)
{
    Scaleform_Render_TreeText_NodeData_operator_assign(pdest, object);
    Scaleform_Render_ContextImpl_CopyCalls++;
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_CopyTo_TreeText

// @f4 0x1423f1ee0  Scaleform/render/Render_Context.h:976
namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_Destroy_TreeText {
class Object;

class Object
{

public:
	virtual void V0(unsigned int);
};

extern unsigned int Scaleform_Render_ContextImpl_DestroyCalls;

void Scaleform_Render_ContextImpl_ContextData_ImplMixin_Destroy_TreeText(Object* apThis)
{
	++Scaleform_Render_ContextImpl_DestroyCalls;
	apThis->V0(0);
}
}   // namespace ns_Scaleform_Render_ContextImpl_ContextData_ImplMixin_Destroy_TreeText

// @f4 0x1423f1ef0  Scaleform/render/Render_TreeText.cpp:607
namespace ns_Scaleform_Render_TreeText_GetAAMode {
struct Node;

struct ChunkHeader
{
    uint64_t m_flags;
    uint64_t m_next;
    uint64_t unk10;
    uint64_t unk18;
    struct ChunkTable* table;
};

struct ChunkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Node* slots[1];
};

struct Config
{
    uint8_t unk00[0x148];
    uint8_t flags148;
};

struct Node
{
    uint8_t unk00[0x38];
    uint8_t unk38[0x58];
    Config* config;
};

bool Scaleform_Render_TreeText_GetAAMode(Node* node)
{
    uintptr_t address = (uintptr_t)node;
    ChunkHeader* chunk = (ChunkHeader*)(address & 0xfffffffffffff000);
    int64_t offset = (int64_t)(address - (uintptr_t)chunk - 0x38);
    int64_t index = offset / 56;
    Node* entry = chunk->table->slots[(uint32_t)index];
    Config* config = entry->config;
    if (config != 0)
        return ((config->flags148 >> 6) & 1) != 0;
    return false;
}
}   // namespace ns_Scaleform_Render_TreeText_GetAAMode

// @f4 0x1423f2030  Scaleform/render/Render_TreeText.cpp:582
uint32_t * Scaleform_Render_TreeText_GetBackgroundColor(uint64_t argument1,uint32_t *argument2)

{

  int64_t value1;

  value1 = *(int64_t *)

           (*(int64_t *)

             (*(int64_t *)((argument1 & 0xfffffffffffff000) + 0x20) + 0x28 +

             ((int64_t)((argument1 - (argument1 & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *

             8) + 0x90);

  if (value1 != 0) {

    *argument2 = *(uint32_t *)(value1 + 0x13c);

    return argument2;

  }

  *argument2 = 0;

  return argument2;

}

// @f4 0x1423f2090  Scaleform/render/Render_TreeText.cpp:555
namespace ns_Scaleform_Render_TreeText_GetBorderColor {
struct HeapPageLookup;

struct HeapRegion {
    uint8_t unk00[0x20];
    HeapPageLookup* lookup;
};

struct HeapPageLookup {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct HeapSlotOwner {
    uint8_t unk00[0x90];
    struct HeapSlotInfo* info;
};

struct HeapSlotInfo {
    uint8_t unk00[0x138];
    uint32_t value;
};

uint32_t* Scaleform_Render_TreeText_GetBorderColor(void* block, uint32_t* result)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner* owner = (HeapSlotOwner*)region->lookup->slots[(uint32_t)(index)];
    if (owner->info != 0)
        *result = owner->info->value;
    else
        *result = 0;
    return result;
}
}   // namespace ns_Scaleform_Render_TreeText_GetBorderColor

// @f4 0x1423f20f0  Scaleform/render/Render_TextLayout.h:284
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t unk50;
};

void* Scaleform_Render_TextLayout_GetBounds(UnkObject* self) {
    return &self->unk50;
}

// @f4 0x1423f2100  Scaleform/render/Render_TreeText.cpp:269
namespace ns_Scaleform_Render_TreeText_GetBounds {
// A record slot inside a page-backed table; the object it describes hangs off 0x90.
struct Slot {
    char pad0[0x90];
    void* object;   // 0x90
};

// Per-page bookkeeping: the page's table of record slots.
struct PageInfo {
    char pad0[0x28];
    Slot* records[1];   // 0x28
};

// A page of memory; the page header points at the page's record table.
struct Page {
    char pad0[0x20];
    PageInfo* info;   // 0x20
};

// A four-component value copied out by the getter.
struct Quad {
    int x;   // 0x00
    int y;   // 0x04
    int z;   // 0x08
    int w;   // 0x0c
};

void* Scaleform_Render_Text_DocView_GetViewRect(void* object);

// Finds the record slot that holds the given page-relative address and copies the record's value out.
// src: reasoned name
Quad* Page_GetValue(void* field, Quad* out)
{
    Page* page = (Page*)((uintptr_t)field & ~(uintptr_t)0xfff);
    unsigned int index = (unsigned int)(((char*)field - (char*)page - 0x38) / 56);
    void* object = page->info->records[index]->object;
    if (object != 0) {
        Quad* value = (Quad*)Scaleform_Render_Text_DocView_GetViewRect(object);
        out->x = value->x;
        out->y = value->y;
        int z = value->z;
        out->w = value->w;
        out->z = z;
        return out;
    }
    out->x = 0;
    out->y = 0;
    out->z = 0;
    out->w = 0;
    return out;
}
}   // namespace ns_Scaleform_Render_TreeText_GetBounds

// @f4 0x1423f2190  Scaleform/render/Render_TreeText.cpp:171
namespace ns_Scaleform_Render_TreeText_GetDocView {
struct PageTable {
    uint64_t pStarter;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* entries[1];   // +0x28
};

struct Page {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    PageTable* table;   // +0x20
};

struct Entry {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88;
    void* value;        // +0x90
};

// src: reasoned name - finds the page-table entry for an address
void* Scaleform_Render_TreeText_GetDocView(uintptr_t address) {
    Page* page = (Page*)(address & ~(uintptr_t)0xfff);
    int64_t offset = (int64_t)(address - (uintptr_t)page - 0x38);
    uint32_t index = (uint32_t)(offset / 0x38);
    PageTable* table = page->table;
    Entry* entry = (Entry*)table->entries[index];
    return entry->value;
}
}   // namespace ns_Scaleform_Render_TreeText_GetDocView

// @f4 0x1423f21d0  Scaleform/render/text/Text_DocView.h:550
struct Obj { char m_pad[1]; };
Obj* Scaleform_Render_Text_DocView_GetFilters(Obj* self) { return (Obj*)(self + 0xe0); }

// @f4 0x1423f21e0  Scaleform/render/Render_TreeText.cpp:693
namespace ns_Scaleform_Render_TreeText_GetFilters {
// src: Scaleform GFx 4.3.28, Src/Render/Render_TreeText.cpp, TreeText::GetFilters
// src: PC_PDB_2019 0x1423f21e0

namespace Scaleform {
namespace Render {

namespace Text {

struct TextFilter
{
    float BlurX;
    float BlurY;
    float BlurStrength;
    unsigned char pad0[0x104 - 0xfc];
    float ShadowBlurX;
    float ShadowBlurY;
    unsigned char pad1[0x114 - 0x10c];
    float ShadowStrength;
    uint32_t ShadowColor;
    unsigned char pad2[0x120 - 0x11c];
    unsigned char ShadowFlags;
    unsigned char pad3[3];
    float ShadowAngle;
    float ShadowDistance;
    unsigned char ShadowAlpha;
};

struct DocView
{
    unsigned char reserved[0xf0];
    TextFilter filters;
};

} // namespace Text

struct NodeRecord
{
    unsigned char reserved[0x90];
    Text::DocView* docView;
};

struct NodeTable
{
    unsigned char reserved[0x28];
    NodeRecord* records[1];
};

struct NodePage
{
    unsigned char reserved[0x20];
    NodeTable* table;
};

struct TreeText
{
    unsigned char reserved[0x38];

    enum FilterType { Filter_Blur = 1 };

    struct Filter
    {
        int Type;
        float BlurX;
        float BlurY;
        float Strength;
        uint32_t Color;
        unsigned char Flags;
        unsigned char pad[3];
        float Angle;
        float Distance;
    };

    unsigned __int64 GetFilters(Filter* filtersBuf, unsigned __int64 filtersCntInBuf);
};

unsigned __int64 TreeText::GetFilters(Filter* filtersBuf, unsigned __int64 filtersCntInBuf)
{
    NodePage* page = reinterpret_cast<NodePage*>(
        reinterpret_cast<uintptr_t>(this) & static_cast<uintptr_t>(0xfffffffffffff000ULL));
    intptr_t offset = reinterpret_cast<char*>(this) - reinterpret_cast<char*>(page) - 0x38;
    unsigned int index = static_cast<unsigned int>(offset / 0x38);
    Text::DocView* docView = page->table->records[index]->docView;
    if (docView)
    {
        const Text::TextFilter& tf = docView->filters;
        unsigned __int64 i = 0;
        if ((tf.BlurX != 0 || tf.BlurY != 0) && i < filtersCntInBuf)
        {
            filtersBuf[i].Type = 2;
            filtersBuf[i].BlurX = tf.BlurX * 0.05f;
            filtersBuf[i].BlurY = tf.BlurY * 0.05f;
            filtersBuf[i].Strength = tf.BlurStrength * 100.f;
            ++i;
        }
        if ((tf.ShadowBlurX != 0 || tf.ShadowBlurY != 0) && i < filtersCntInBuf)
        {
            if (tf.ShadowAngle != 0 || tf.ShadowDistance != 0)
            {
                filtersBuf[i].Type = 1;
                filtersBuf[i].Flags = tf.ShadowFlags;
                filtersBuf[i].BlurX = tf.ShadowBlurX * 0.05f;
                filtersBuf[i].BlurY = tf.ShadowBlurY * 0.05f;
                filtersBuf[i].Strength = tf.ShadowStrength * 100.f;
                filtersBuf[i].Color = (tf.ShadowColor & 0xFFFFFF) | (((uint32_t)tf.ShadowAlpha) << 24);
                filtersBuf[i].Angle = float(tf.ShadowAngle * 180.0 / 3.14159265358979323846);
                filtersBuf[i].Distance = tf.ShadowDistance * 0.05f;
                ++i;
            }
            else
            {
                filtersBuf[i].Type = 3;
                filtersBuf[i].Flags = tf.ShadowFlags;
                filtersBuf[i].BlurX = tf.ShadowBlurX * 0.05f;
                filtersBuf[i].BlurY = tf.ShadowBlurY * 0.05f;
                filtersBuf[i].Strength = tf.ShadowStrength * 100.f;
                filtersBuf[i].Color = (tf.ShadowColor & 0xFFFFFF) | (((uint32_t)tf.ShadowAlpha) << 24);
                ++i;
            }
        }
        return i;
    }
    return 0;
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeText_GetFilters

// @f4 0x1423f2440  Scaleform/render/Render_TreeText.cpp:249
namespace ns_Scaleform_Render_TreeText_GetHtmlText {
extern unsigned char str_empty[];

struct Entry
{
    uint8_t unknown000[0x90];
    void* unknown090;
};

struct Table
{
    uint8_t unknown000[0x28];
    Entry* entries[1];
};

struct Page
{
    uint8_t unknown000[0x20];
    Table* table;
};

void Scaleform_Render_Text_DocView_GetHtml(void* value, void* entry);
void Scaleform_String_ctor_char_SF_String_2(void* entry, unsigned char* name);

void* Scaleform_Render_TreeText_GetHtmlText(void* object, void* entry)
{
    uint64_t base = (uint64_t)object & 0xfffffffffffff000ull;
    int64_t offset = (int64_t)((uint64_t)object - base - 0x38);
    uint32_t index = (uint32_t)(offset / 0x38);
    Page* page = (Page*)base;
    Table* table = page->table;
    Entry* found = table->entries[index];
    void* value = found->unknown090;
    if (value != NULL)
    {
        Scaleform_Render_Text_DocView_GetHtml(value, entry);
        return entry;
    }
    Scaleform_String_ctor_char_SF_String_2(entry, str_empty);
    return entry;
}
}   // namespace ns_Scaleform_Render_TreeText_GetHtmlText

// @f4 0x1423f2500  Scaleform/render/Render_TreeText.cpp:207
namespace ns_Scaleform_Render_TreeText_GetText {
extern unsigned char str_empty[];

struct Entry
{
    uint8_t unknown000[0x90];
    void* unknown090;
};

struct Table
{
    uint8_t unknown000[0x28];
    Entry* entries[1];
};

struct Page
{
    uint8_t unknown000[0x20];
    Table* table;
};

void Scaleform_Render_Text_DocView_GetText(void* value, void* entry);
void Scaleform_String_ctor_char_SF_String_2(void* entry, unsigned char* name);

void* Scaleform_Render_TreeText_GetText(void* object, void* entry)
{
    uint64_t base = (uint64_t)object & 0xfffffffffffff000ull;
    int64_t offset = (int64_t)((uint64_t)object - base - 0x38);
    uint32_t index = (uint32_t)(offset / 0x38);
    Page* page = (Page*)base;
    Table* table = page->table;
    Entry* found = table->entries[index];
    void* value = found->unknown090;
    if (value != NULL)
    {
        Scaleform_Render_Text_DocView_GetText(value, entry);
        return entry;
    }
    Scaleform_String_ctor_char_SF_String_2(entry, str_empty);
    return entry;
}
}   // namespace ns_Scaleform_Render_TreeText_GetText

// @f4 0x1423f2580  Scaleform/render/Render_TreeText.cpp:755
namespace ns_Scaleform_Render_TreeText_GetTextSize {
struct HeapPageLookup;

struct HeapRegion {
    uint8_t unk00[0x20];
    HeapPageLookup* lookup;
};

struct HeapPageLookup {
    uint8_t unk00[0x28];
    void* slots[1];
};

struct DocView {
    uint8_t unk00[0x138];
    uint32_t value;
};

struct HeapSlotOwner {
    uint8_t unk00[0x90];
    DocView* info;
};

struct Result {
    float unk00;
    float unk04;
};

float Scaleform_Render_Text_DocView_GetTextHeight(DocView* info);
float Scaleform_Render_Text_DocView_GetTextWidth(DocView* info);

Result* Scaleform_Render_TreeText_GetTextSize(void* block, Result* result)
{
    uintptr_t address = (uintptr_t)block;
    HeapRegion* region = (HeapRegion*)(address & 0xfffffffffffff000ULL);
    int64_t offset = (int64_t)(address - (uintptr_t)region - 0x38);
    int64_t index = offset / 56;
    HeapSlotOwner* owner = (HeapSlotOwner*)region->lookup->slots[(uint32_t)index];
    DocView* info = owner->info;
    if (info != 0) {
        float first = Scaleform_Render_Text_DocView_GetTextHeight(info);
        float second = Scaleform_Render_Text_DocView_GetTextWidth(info);
        result->unk04 = first + 80.0f;
        result->unk00 = second + 80.0f;
    } else {
        result->unk00 = 0.0f;
        result->unk04 = 0.0f;
    }
    return result;
}
}   // namespace ns_Scaleform_Render_TreeText_GetTextSize

// @f4 0x1423f2630  Scaleform/render/Render_TreeText.cpp:519
namespace ns_Scaleform_Render_TreeText_GetVAlignment {
struct Sub90 {
    uint8_t unk00[0x149];
    uint8_t flags;
};

struct Elem {
    uint8_t unk00[0x90];
    Sub90* sub;
};

struct PageHeader {
    uint8_t unk00[0x20];
    struct {
        uint8_t unk00[0x28];
        Elem* arr[1];
    } *table;
    uint8_t unk28[0x10];
};

struct TreeText {
    uint8_t unk00[0x38];
    uint32_t GetVAlignment();
};

// src: reasoned from disassembly
uint32_t TreeText::GetVAlignment() {
    PageHeader* hdr = (PageHeader*)((uintptr_t)this & ~0xFFFULL);
    ptrdiff_t idx = this - (TreeText*)((uint8_t*)hdr + sizeof(PageHeader));
    Elem* e = hdr->table->arr[(uint32_t)idx];
    Sub90* s = e->sub;
    if (s) {
        switch ((s->flags >> 2) & 3) {
        case 2:
            return 2;
        case 3:
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_Scaleform_Render_TreeText_GetVAlignment

// @f4 0x1423f26a0  Scaleform/render/Render_TreeText.h:73
namespace ns_Scaleform_Render_TreeText_GetWritableData {
void Scaleform_Render_ContextImpl_Entry_getWritableData();

void Scaleform_Render_TreeText_GetWritableData(void)
{
    Scaleform_Render_ContextImpl_Entry_getWritableData();
    return;
}
}   // namespace ns_Scaleform_Render_TreeText_GetWritableData

// @f4 0x1423f26b0  Scaleform/render/Render_TreeText.cpp:140
namespace ns_Scaleform_Render_TreeText_Init_Allocator {
struct Allocator;
struct FontManager;
struct Log;
struct TextFormat;
struct ParagraphFormat;

struct StyledText
{
    void Scaleform_Render_Text_StyledText_SetDefaultTextFormat(const TextFormat* format);
    void Scaleform_Render_Text_StyledText_SetDefaultParagraphFormat(const ParagraphFormat* format);
};

struct DocView
{
    uint8_t unk00[0x10];
    StyledText* styledText;
    uint8_t unk18[0x130];
    uint8_t flag148;

    void Scaleform_RefCountImpl_Release();
};

struct EntryData
{
    uint8_t unk00[0x90];
    DocView* docView;
    uint8_t unk98[0x08];
    uint8_t flagA0;
};

struct TreeText
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;

    EntryData* Scaleform_Render_ContextImpl_Entry_getWritableData(uint32_t selector);
    void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl();
    void Init(Allocator* allocator, FontManager* fontManager, Log* log);
};

struct EntryTable;

struct PageHeader
{
    uint8_t unk00[0x20];
    EntryTable* table;
};

struct EntryTable
{
    uint8_t unk00[0x28];
    EntryData* entries[1];
};

struct MemoryHeap
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void* unk70(void* context, uint32_t size, uint32_t* info) = 0;
    virtual void* unk78(void* context) = 0;
};

struct TextFormat
{
    uint8_t unk00[0x50];

    void Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(void* heap);
    void Scaleform_Render_Text_TextFormat_InitByDefaultValues();
    void Scaleform_Render_Text_TextFormat_dtor();
};

struct ParagraphFormat
{
    uint64_t pAllocator;
    uint32_t value08;
    uint32_t unk0c;
    uint64_t pTabStops;
    uint64_t unk18;
    uint32_t unk20;

    void Scaleform_Render_Text_ParagraphFormat_InitByDefaultValues();
    void Scaleform_Render_Text_ParagraphFormat_dtor();
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

DocView* Scaleform_Render_Text_DocView_ctor(void* memory, Allocator* allocator,
                                 FontManager* fontManager, Log* log);

void TreeText::Init(Allocator* pallocator,
                   FontManager* fntMgr, Log* log)
{
    EntryData* data = Scaleform_Render_ContextImpl_Entry_getWritableData(0x400);
    if (data->docView != 0)
        return;

    uint32_t allocationInfo = 0x4a;
    ParagraphFormat pfmt;
    TextFormat tfmt;

    void* memory = Scaleform_Memory_pGlobalHeap->unk70(this, 0x150, &allocationInfo);
    DocView* newView = memory != 0 ? Scaleform_Render_Text_DocView_ctor(memory, pallocator, fntMgr, log) : 0;

    DocView* previousView = data->docView;
    if (previousView != 0)
        previousView->Scaleform_RefCountImpl_Release();
    data->docView = newView;

    tfmt.Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(Scaleform_Memory_pGlobalHeap->unk78(this));
    tfmt.Scaleform_Render_Text_TextFormat_InitByDefaultValues();
    data->docView->styledText->Scaleform_Render_Text_StyledText_SetDefaultTextFormat(&tfmt);

    pfmt.pAllocator = 0;
    pfmt.value08 = 1;
    pfmt.pTabStops = 0;
    pfmt.unk18 = 0;
    pfmt.unk20 = 0;
    pfmt.Scaleform_Render_Text_ParagraphFormat_InitByDefaultValues();
    data->docView->styledText->Scaleform_Render_Text_StyledText_SetDefaultParagraphFormat(&pfmt);

    uintptr_t entryAddress = reinterpret_cast<uintptr_t>(this);
    uintptr_t pageAddress = entryAddress & 0xfffffffffffff000ULL;
    int64_t slotOffset = static_cast<int64_t>(entryAddress - pageAddress) - 0x38;
    int64_t quotient = slotOffset / 56;
    EntryTable* table = reinterpret_cast<PageHeader*>(pageAddress)->table;
    uint32_t index = static_cast<uint32_t>(quotient);
    EntryData* otherData = table->entries[index];
    DocView* otherView = otherData->docView;
    if (otherView != 0)
        otherView->flag148 &= 0xbf;

    Scaleform_Render_ContextImpl_Entry_getWritableData(0x400)->flagA0 |= 1;
    if (unk28 == 0)
        Scaleform_Render_ContextImpl_Entry_addToPropagateImpl();

    pfmt.Scaleform_Render_Text_ParagraphFormat_dtor();
    tfmt.Scaleform_Render_Text_TextFormat_dtor();
}
}   // namespace ns_Scaleform_Render_TreeText_Init_Allocator

// @f4 0x1423f2870  Scaleform/render/Render_TreeText.cpp:165
namespace ns_Scaleform_Render_TreeText_Init_DocView {
extern "C" void* Scaleform_Render_ContextImpl_Entry_getWritableData(void* self, uint32_t size);
extern "C" void Scaleform_RefCountImpl_AddRef(void* ptr);
extern "C" void Scaleform_RefCountImpl_Release(void* ptr);

struct Cls {
    uint8_t unk00[0x90];
    void* ptr90;
};

extern "C" void Scaleform_Render_TreeText_Init_DocView(Cls* self, void* docView)
{
    void* obj = Scaleform_Render_ContextImpl_Entry_getWritableData(self, 0x400);
    Cls* p = static_cast<Cls*>(obj);
    if (docView != nullptr) {
        Scaleform_RefCountImpl_AddRef(docView);
    }
    void* old = p->ptr90;
    if (old != nullptr) {
        Scaleform_RefCountImpl_Release(old);
    }
    p->ptr90 = docView;
}
}   // namespace ns_Scaleform_Render_TreeText_Init_DocView

// @f4 0x1423f29d0  Scaleform/render/Render_TreeText.cpp:416
uint8_t Scaleform_Render_TreeText_IsMultiline(uint64_t self)

{

  int64_t value1;

  value1 = *(int64_t *)

           (*(int64_t *)

             (*(int64_t *)((self & 0xfffffffffffff000) + 0x20) + 0x28 +

             ((int64_t)((self - (self & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *

             8) + 0x90);

  if (value1 != 0) {

    return *(uint8_t *)(value1 + 0x148) >> 2 & 1;

  }

  return 0;

}

// @f4 0x1423f2a30  Scaleform/render/Render_TreeText.cpp:443
uint8_t Scaleform_Render_TreeText_IsWordWrap(uint64_t self)

{

  int64_t value1;

  value1 = *(int64_t *)

           (*(int64_t *)

             (*(int64_t *)((self & 0xfffffffffffff000) + 0x20) + 0x28 +

             ((int64_t)((self - (self & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *

             8) + 0x90);

  if (value1 != 0) {

    return *(uint8_t *)(value1 + 0x148) >> 3 & 1;

  }

  return 0;

}

// @f4 0x1423f2a90  Scaleform/render/Render_TreeText.cpp:748
extern "C" void* Scaleform_Render_ContextImpl_Entry_getWritableData(void* self, uint32_t flags);
extern "C" void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(void* self);

extern "C" void Scaleform_Render_TreeText_NotifyLayoutChanged(void* self)
{
    uint8_t* obj = static_cast<uint8_t*>(Scaleform_Render_ContextImpl_Entry_getWritableData(self, 0x400));
    obj[0xA0] |= 1;
    if (*reinterpret_cast<void**>(static_cast<uint8_t*>(self) + 0x28) == nullptr) {
        Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(self);
    }
}

// @f4 0x1423f2d90  Scaleform/render/Render_TreeText.cpp:592
namespace ns_Scaleform_Render_TreeText_SetAAMode {
extern void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(uint64_t);
extern uint64_t Scaleform_Render_ContextImpl_Entry_getWritableData(uint64_t, uint64_t);

void Scaleform_Render_TreeText_SetAAMode(uint64_t self,int aa)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)((self & 0xfffffffffffff000) + 0x20) + 0x28 +
             ((int64_t)((self - (self & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *
             8) + 0x90);
  if (value1 != 0) {
    if (aa == 1) {
      *(uint8_t *)(value1 + 0x148) = *(uint8_t *)(value1 + 0x148) | 0x40;
    }
    else {
      *(uint8_t *)(value1 + 0x148) = *(uint8_t *)(value1 + 0x148) & 0xbf;
    }
  }
  value1 = Scaleform_Render_ContextImpl_Entry_getWritableData((uint64_t)(self), (uint64_t)(0x400));
  *(uint8_t *)(value1 + 0xa0) = *(uint8_t *)(value1 + 0xa0) | 1;
  if (*(int64_t *)(self + 0x28) == 0) {
    Scaleform_Render_ContextImpl_Entry_addToPropagateImpl((uint64_t)(self));
    return;
  }
  return;
}
}   // namespace ns_Scaleform_Render_TreeText_SetAAMode

// @f4 0x1423f2f60  Scaleform/render/Render_TreeText.cpp:565
void Scaleform_Render_TreeText_SetBackgroundColor_ulong(void* block, uint32_t value);

// Forwards the value pointed to by the second argument to the block handler.
void Scaleform_Render_TreeText_SetBackgroundColor_Color(void* block, uint32_t* value)
{
    Scaleform_Render_TreeText_SetBackgroundColor_ulong(block, *value);
}

// @f4 0x1423f2f70  Scaleform/render/Render_TreeText.cpp:570
namespace ns_Scaleform_Render_TreeText_SetBackgroundColor_ulong {
struct ChunkHeader;

struct PageHeader {
    uint8_t unk00[0x20];
    struct ChunkTable* table;
};

struct ChunkTable {
    uint8_t unk00[0x28];
    struct PoolSlot* slots[1];
};

struct PoolSlot {
    uint8_t unk00[0x90];
    uint32_t* counter;
};

struct TreeText {
    uint8_t unk00[0x28];
    void* payload;
    void SetBackgroundColor(unsigned long index);
};

extern "C" {
    void* Scaleform_Render_ContextImpl_Entry_getWritableData(void* object, uint32_t size);
    void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(void* object);
}

void TreeText::SetBackgroundColor(unsigned long bkgColor)
{
    int64_t address = (int64_t)this;
    PageHeader* page = (PageHeader*)(address & 0xFFFFFFFFFFFFF000LL);
    int64_t offset = address - (int64_t)page - 0x38;
    int64_t slotIndex = offset / 0x38;
    PoolSlot* slot = page->table->slots[(uint32_t)slotIndex];

    if (slot->counter != 0)
        *(uint32_t*)((uint8_t*)slot->counter + 0x13C) = bkgColor;

    uint8_t* block = (uint8_t*)Scaleform_Render_ContextImpl_Entry_getWritableData(this, 0x400);
    block[0xA0] |= 1;

    if (payload == 0)
        Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(this);
}
}   // namespace ns_Scaleform_Render_TreeText_SetBackgroundColor_ulong

// @f4 0x1423f3000  Scaleform/render/Render_TreeText.cpp:538
namespace ns_Scaleform_Render_TreeText_SetBorderColor_Color {
extern void Scaleform_Render_TreeText_SetBorderColor_ulong(void* context, unsigned int value);
void Scaleform_Render_TreeText_SetBorderColor_Color(void* context, const unsigned int* borderColor)
{
    Scaleform_Render_TreeText_SetBorderColor_ulong(context, *borderColor);
}
}   // namespace ns_Scaleform_Render_TreeText_SetBorderColor_Color

// @f4 0x1423f3010  Scaleform/render/Render_TreeText.cpp:543
extern void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(uint64_t);
extern uint64_t Scaleform_Render_ContextImpl_Entry_getWritableData(uint64_t, uint64_t);

void Scaleform_Render_TreeText_SetBorderColor_ulong(uint64_t self,uint32_t borderColor)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)((self & 0xfffffffffffff000) + 0x20) + 0x28 +
             ((int64_t)((self - (self & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *
             8) + 0x90);
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x138) = borderColor;
  }
  value1 = Scaleform_Render_ContextImpl_Entry_getWritableData((uint64_t)(self), (uint64_t)(0x400));
  *(uint8_t *)(value1 + 0xa0) = *(uint8_t *)(value1 + 0xa0) | 1;
  if (*(int64_t *)(self + 0x28) == 0) {
    Scaleform_Render_ContextImpl_Entry_addToPropagateImpl((uint64_t)(self));
    return;
  }
  return;
}

// @f4 0x1423f30a0  Scaleform/render/Render_TreeText.cpp:257
namespace ns_Scaleform_Render_TreeText_SetBounds {
extern "C" void Scaleform_Render_Text_DocView_SetViewRect(void* self, void* a, uint32_t b);
extern "C" void* Scaleform_Render_ContextImpl_Entry_getWritableData(void* self, uint32_t flags);
extern "C" void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(void* self);

struct TreeText {
    uint8_t unk00[0x28];
    void* PNode_pPrev;
};

extern "C" void Scaleform_Render_TreeText_SetBounds(TreeText* self, void* r)
{
    uint64_t r9 = reinterpret_cast<uint64_t>(self) & 0xfffffffffffff000ULL;
    uint64_t r8 = reinterpret_cast<uint64_t>(self) - r9 - 0x38;
    int64_t idx = static_cast<int64_t>(r8) / 0x38;
    uint32_t ecx = static_cast<uint32_t>(idx);
    uint8_t* table = *reinterpret_cast<uint8_t**>(r9 + 0x20);
    void* entry = *reinterpret_cast<void**>(table + static_cast<uint64_t>(ecx) * 8 + 0x28);
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 0x90);
    if (target != nullptr) {
        Scaleform_Render_Text_DocView_SetViewRect(target, r, 1);
    }
    uint8_t* obj = static_cast<uint8_t*>(Scaleform_Render_ContextImpl_Entry_getWritableData(self, 0x400));
    obj[0xa0] |= 1;
    if (self->PNode_pPrev == nullptr) {
        Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(self);
    }
}
}   // namespace ns_Scaleform_Render_TreeText_SetBounds

// @f4 0x1423f3ba0  Scaleform/render/Render_TreeText.cpp:239
namespace ns_Scaleform_Render_TreeText_SetHtmlText_String {
struct Target
{
    char pad00[0xa0];
    uint8_t flags;                      // 0xa0
};

struct Slot
{
    char pad00[0x90];
    void* handler;                      // 0x90
};

struct Owner
{
    char pad00[0x28];
    Slot* slots[1];           // 0x28
};

struct PageHeader
{
    char pad00[0x20];
    Owner* owner;             // 0x20
};

struct String
{
    uint64_t pData;                      // 0x00, low 2 bits are flags
};

class TreeText
{
public:
    void Scaleform_Render_TreeText_SetHtmlText_String(String* text, void* arg);

    char pad00[0x28];
    void* field28;                      // 0x28
    char pad30[8];
};

void* Scaleform_String_GetLength(String* text);
void Scaleform_Render_Text_DocView_ParseHtml_char(void* handler, void* text, void* a, void* b, void* c, void* d, void* e, void* f);
Target* Scaleform_Render_ContextImpl_Entry_getWritableData(TreeText* self, uint32_t value);
void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(TreeText* self);

void TreeText::Scaleform_Render_TreeText_SetHtmlText_String(String* str, void* pimgInfoArr)
{
    PageHeader* page = (PageHeader*)((uintptr_t)this & ~(uintptr_t)0xfff);
    int64_t offset = (char*)this - (char*)page - 0x38;
    uint32_t index = (uint32_t)(offset / 0x38);
    void* handler = page->owner->slots[index]->handler;
    if (handler)
    {
        char* data = (char*)(str->pData & ~(uint64_t)3);
        Scaleform_Render_Text_DocView_ParseHtml_char(handler, data + 0xc, Scaleform_String_GetLength(str), 0, pimgInfoArr, 0, 0, 0);
    }
    Scaleform_Render_ContextImpl_Entry_getWritableData(this, 0x400)->flags |= 1;
    if (!field28)
        Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(this);
}
}   // namespace ns_Scaleform_Render_TreeText_SetHtmlText_String

// @f4 0x1423f3c80  Scaleform/render/Render_TreeText.cpp:217
namespace ns_Scaleform_Render_TreeText_SetHtmlText_char {
void Scaleform_Render_Text_DocView_ParseHtml_char(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_Render_ContextImpl_Entry_getWritableData(uint64_t, uint64_t);
void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(uint64_t);

void Scaleform_Render_TreeText_SetHtmlText_char(uint64_t self,uint64_t putf8Str,uint64_t lengthInBytes,uint64_t pimgInfoArr)

{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)((self & 0xfffffffffffff000) + 0x20) + 0x28 +
             ((int64_t)((self - (self & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *
             8) + 0x90);
  if (value1 != 0) {
    Scaleform_Render_Text_DocView_ParseHtml_char((uint64_t)(value1),(uint64_t)(putf8Str),(uint64_t)(lengthInBytes),(uint64_t)(0),(uint64_t)(pimgInfoArr),(uint64_t)(0),(uint64_t)(0),(uint64_t)(0));
  }
  value1 = Scaleform_Render_ContextImpl_Entry_getWritableData((uint64_t)(self),(uint64_t)(0x400));
  *(uint8_t *)(value1 + 0xa0) = *(uint8_t *)(value1 + 0xa0) | 1;
  if (*(int64_t *)(self + 0x28) == 0) {
    Scaleform_Render_ContextImpl_Entry_addToPropagateImpl((uint64_t)(self));
  }
  return;
}
}   // namespace ns_Scaleform_Render_TreeText_SetHtmlText_char

// @f4 0x1423f3d30  Scaleform/render/Render_TreeText.cpp:229
void Scaleform_Render_Text_DocView_ParseHtml_wchar_t(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t Scaleform_Render_ContextImpl_Entry_getWritableData(uint64_t, uint64_t);
void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(uint64_t);

void Scaleform_Render_TreeText_SetHtmlText_wchar_t(uint64_t self,uint64_t pstr,uint64_t lengthInChars,uint64_t pimgInfoArr)

{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)
             (*(int64_t *)((self & 0xfffffffffffff000) + 0x20) + 0x28 +
             ((int64_t)((self - (self & 0xfffffffffffff000)) + -0x38) / 0x38 & 0xffffffffU) *
             8) + 0x90);
  if (value1 != 0) {
    Scaleform_Render_Text_DocView_ParseHtml_wchar_t((uint64_t)(value1),(uint64_t)(pstr),(uint64_t)(lengthInChars),(uint64_t)(0),(uint64_t)(pimgInfoArr),(uint64_t)(0),(uint64_t)(0),(uint64_t)(0));
  }
  value1 = Scaleform_Render_ContextImpl_Entry_getWritableData((uint64_t)(self),(uint64_t)(0x400));
  *(uint8_t *)(value1 + 0xa0) = *(uint8_t *)(value1 + 0xa0) | 1;
  if (*(int64_t *)(self + 0x28) == 0) {
    Scaleform_Render_ContextImpl_Entry_addToPropagateImpl((uint64_t)(self));
  }
  return;
}

// @f4 0x1423f3de0  Scaleform/render/Render_TreeText.cpp:133
namespace ns_Scaleform_Render_TreeText_SetLayout {
struct Local8;
class MemoryHeap;
struct Result0;
struct TreeText;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

class MemoryHeap
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual unsigned __int64 V14(TreeText*, unsigned int, void*);
};

struct Result0
{
	char pad00[0x98];
	unsigned __int64 u98;
};

struct TreeText
{
	char pad00[0x28];
	unsigned __int64 u28;
    void SetLayout(unsigned __int64 auiArg1);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
Result0* Scaleform_Render_ContextImpl_Entry_getWritableData(TreeText*, unsigned int);
unsigned __int64 Scaleform_Render_TextLayout_ctor(unsigned __int64, unsigned __int64);
void Scaleform_RefCountImpl_Release(unsigned __int64);
void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(TreeText*);

void TreeText::SetLayout(unsigned __int64 b)
{
	Local8 kLocal8;
	Result0* writableData = Scaleform_Render_ContextImpl_Entry_getWritableData(this, 0x400);
	MemoryHeap* v0 = Scaleform_Memory_pGlobalHeap;
	kLocal8.u0 = 0x4a;
	unsigned __int64 r1 = v0->V14(this, 0xc0, &kLocal8);
	unsigned __int64 v1;
	if (r1)
	{
	unsigned __int64 r2 = Scaleform_Render_TextLayout_ctor(r1, b);
	v1 = r2;
	}
	else
	{
	v1 = 0;
	}
	unsigned __int64 u982 = writableData->u98;
	if (u982)
	{
	Scaleform_RefCountImpl_Release(u982);
	}
	writableData->u98 = v1;
	if (!u28)
	{
	Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(this);
	}
}
}   // namespace ns_Scaleform_Render_TreeText_SetLayout

// @f4 0x1423f3e80  Scaleform/render/Render_TreeText.cpp:371
namespace ns_Scaleform_Render_TreeText_SetLetterSpacing {
// Scaleform render tree, text setters. The tree keeps its entries in 4 KB pages and the
// snapshot of a page maps an entry slot to the data of the node that owns the entry.

namespace Scaleform
{
class MemoryHeap;

struct MemoryHeapVtbl
{
    unsigned char reserved00[0x78];                                          // destructor, arena, heap and allocation slots
    MemoryHeap* (*pGetAllocHeap)(MemoryHeap* pthis, const void* pallocated);  // 0x78
};

class MemoryHeap
{
public:
    MemoryHeapVtbl* pVtbl;               // 0x00
};

// src: reasoned
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;        // pGlobalHeap

namespace Render
{
namespace Text
{
class StyledText;
class TextAllocator;
class TextFormat;

class TextFormatPtr
{
public:
    TextFormat* operator->() const
    {
        return pObject;
    }

    TextFormat* pObject;
};

class TextFormat
{
public:
    TextFormat Merge(const TextFormat& other) const;

    enum
    {
        Present_LetterSpacing = 0x2,
    };

    void* pAllocator;                    // 0x00
    unsigned int RefCount;               // 0x08
    unsigned int reserved0C;             // 0x0C
    unsigned char TextSources[0x34];     // 0x10 font list, url, image tag, font handle, color
    __int16 LetterSpacing;               // 0x44
    unsigned __int16 FontSize;           // 0x46
    unsigned __int8 FormatFlags;         // 0x48
    unsigned __int8 reserved49;          // 0x49
    unsigned __int16 PresentMask;        // 0x4A
};

class DocView
{
public:
    void SetTextFormat(const TextFormat& fmt, unsigned __int64 startPos, unsigned __int64 endPos);

    unsigned char reserved00[0x10];      // reference counted base
    StyledText* pText;                   // 0x10
};

// Text::Allocator: the format store a styled text borrows
class TextAllocator
{
public:
    unsigned char reserved00[0x30];      // format stores and counters
    MemoryHeap* pHeap;                   // 0x30
};

class StyledText
{
public:
    void SetDefaultTextFormat(const TextFormat& fmt);

    MemoryHeap* GetHeap() const
    {
        if (!pTextAllocator)
            return Scaleform_Memory_pGlobalHeap->pVtbl->pGetAllocHeap(Scaleform_Memory_pGlobalHeap, this);
        return pTextAllocator->pHeap;
    }

    unsigned char reserved00[0x10];      // reference counted base
    TextAllocator* pTextAllocator;       // 0x10
    unsigned char reserved18[0x20];      // paragraph array and the default paragraph format
    TextFormatPtr pDefaultTextFormat;    // 0x38
};
}

namespace ContextImpl
{
class EntryData;
struct SnapshotPage;

struct PropagateNode
{
    PropagateNode* pPrev;                // 0x00
    PropagateNode* pNext;                // 0x08
};

class Entry
{
public:
    Entry* pPrev;                        // 0x00
    Entry* pNext;                        // 0x08
    EntryData* pNative;                  // 0x10
    void* pRenderer;                     // 0x18
    Entry* pParent;                      // 0x20
    PropagateNode PNode;                 // 0x28

protected:
    EntryData* getWritableData(unsigned int flags);
    void addToPropagateImpl();
};

struct EntryPageBase
{
    EntryPageBase* pPrev;                // 0x00
    EntryPageBase* pNext;                // 0x08
    unsigned int UseCount;               // 0x10
    unsigned int reserved14;             // 0x14
    void* pSnapshot;                     // 0x18
    SnapshotPage* pSnapshotPage;         // 0x20
    void* pDisplaySnapshotPage;          // 0x28
    void* pTempPage;                     // 0x30
};

struct SnapshotPage
{
    SnapshotPage* pPrev;                 // 0x00
    SnapshotPage* pNext;                 // 0x08
    void* pEntryPage;                    // 0x10
    SnapshotPage* pOlderSnapshotPage;    // 0x18
    SnapshotPage* pNewerSnapshotPage;    // 0x20
    EntryData* pData[72];                // 0x28
};

struct EntryPage : EntryPageBase
{
    Entry Entries[72];                   // 0x38
};
}

class TreeNode : public ContextImpl::Entry
{
};

class TreeText : public TreeNode
{
public:
    class NodeData
    {
    public:
        enum
        {
            TextFlags_RebuildLayout = 0x1,
        };

        unsigned char reserved00[0x90];  // transform, state bag, cxform and bounds of the node data
        Text::DocView* pDocView;         // 0x90
        void* pLayout;                   // 0x98
        unsigned __int8 TextFlags;       // 0xA0
    };

    void SetLetterSpacing(float letterSpacing, unsigned __int64 startPos, unsigned __int64 endPos);
};
}
}

extern "C" void Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(Scaleform::Render::Text::TextFormat* fmt, Scaleform::MemoryHeap* pheap);  // TextFormat::TextFormat
extern "C" void Scaleform_Render_Text_TextFormat_dtor(Scaleform::Render::Text::TextFormat* fmt);                                 // TextFormat::~TextFormat
// TextFormat::Merge, returning the merged format it wrote
extern "C" Scaleform::Render::Text::TextFormat* Scaleform_Render_Text_TextFormat_Merge(Scaleform::Render::Text::TextFormat* pthis,
                                                             Scaleform::Render::Text::TextFormat* pmerged,
                                                             const Scaleform::Render::Text::TextFormat* pother);

// src: PC_PDB_2019 0x1423f3e80
void Scaleform::Render::TreeText::SetLetterSpacing(float letterSpacing, unsigned __int64 startPos, unsigned __int64 endPos)
{
    ContextImpl::EntryPage* ppage = (ContextImpl::EntryPage*)((uintptr_t)this & ~(uintptr_t)0xFFF);
    unsigned int index = (unsigned int)((ContextImpl::Entry*)this - ppage->Entries);
    NodeData* pnode = (NodeData*)ppage->pSnapshotPage->pData[index];

    if (pnode->pDocView)
    {
        Text::TextFormat fmt;
        Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(&fmt, pnode->pDocView->pText->GetHeap());

        fmt.PresentMask |= Text::TextFormat::Present_LetterSpacing;
        fmt.LetterSpacing = (__int16)(letterSpacing * 20.0f);
        pnode->pDocView->SetTextFormat(fmt, startPos, endPos);
        Text::DocView* pdocView = pnode->pDocView;
        Text::TextFormat result;
        pdocView->pText->SetDefaultTextFormat(
            *Scaleform_Render_Text_TextFormat_Merge(pdocView->pText->pDefaultTextFormat.operator->(), &result, &fmt));

        Scaleform_Render_Text_TextFormat_dtor(&result);
        Scaleform_Render_Text_TextFormat_dtor(&fmt);
    }

    NodeData* pdata = (NodeData*)getWritableData(0x400);
    pdata->TextFlags |= NodeData::TextFlags_RebuildLayout;
    if (!PNode.pPrev)
        addToPropagateImpl();
}
}   // namespace ns_Scaleform_Render_TreeText_SetLetterSpacing

// @f4 0x1423f3fd0  Scaleform/render/Render_TreeText.cpp:401
namespace ns_Scaleform_Render_TreeText_SetMultiline {
// src: RTTI / symbols in the executable
extern "C" void* Scaleform_Render_ContextImpl_Entry_getWritableData(void* self, uint32_t flags);
extern "C" void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(void* self);

void Scaleform_Render_TreeText_SetMultiline(void* self, bool multiline)
{
    char* page = (char*)((uintptr_t)self & ~(uintptr_t)0xfff);
    int64_t off = (char*)self - page - 0x38;
    uint32_t idx = (uint32_t)(off / 56);
    void** table = *(void***)(page + 0x20);
    void* entry = *((void**)((char*)table + (uint64_t)idx * 8 + 0x28));
    void* data = *(void**)((char*)entry + 0x90);
    if (data) {
        if (multiline)
            *(uint8_t*)((char*)data + 0x148) |= 4;
        else
            *(uint8_t*)((char*)data + 0x148) &= ~4;
    }
    void* writable = Scaleform_Render_ContextImpl_Entry_getWritableData(self, 0x400);
    *(uint8_t*)((char*)writable + 0xa0) |= 1;
    if (*(void**)((char*)self + 0x28) == 0)
        Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(self);
}
}   // namespace ns_Scaleform_Render_TreeText_SetMultiline

// @f4 0x1423f4070  Scaleform/render/Render_TreeText.cpp:197
namespace ns_Scaleform_Render_TreeText_SetText_String {
struct String {
    uint64_t pData;
};

struct Block {
    uint8_t unk00[0x90];
    void* unk90;
};

struct BlockTable {
    uint8_t unk00[0x28];
    Block* blocks[1];
};

struct PageHeader {
    uint8_t unk00[0x20];
    BlockTable* table;
};

struct TreeText {
    uint8_t unk00[0x28];
    uint64_t unk28;
};

struct Result {
    uint8_t unk00[0xa0];
    uint8_t unkA0;
};

void* Scaleform_String_GetLength(String* source);
void Scaleform_Render_Text_DocView_SetText_char(void* target, uint8_t* data, void* value);
Result* Scaleform_Render_ContextImpl_Entry_getWritableData(TreeText* object, uint32_t flags);
Result* Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(TreeText* object);

Result* Scaleform_Render_TreeText_SetText_String(TreeText* object, String* str)
{
    PageHeader* page = (PageHeader*)((uintptr_t)object & ~(uintptr_t)0xfff);
    uint32_t index = (uint32_t)(((char*)object - (char*)page - 0x38) / 0x38);
    void* allocator = page->table->blocks[index]->unk90;

    if (allocator != 0) {
        uint8_t* aligned = (uint8_t*)(str->pData & ~(uint64_t)3);
        void* extra = Scaleform_String_GetLength(str);
        Scaleform_Render_Text_DocView_SetText_char(allocator, aligned + 0xc, extra);
    }

    Result* result = Scaleform_Render_ContextImpl_Entry_getWritableData(object, 0x400);
    result->unkA0 |= 1;
    if (object->unk28 == 0)
        return Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(object);
    return result;
}
}   // namespace ns_Scaleform_Render_TreeText_SetText_String

// @f4 0x1423f4130  Scaleform/render/Render_TreeText.cpp:177
namespace ns_Scaleform_Render_TreeText_SetText_char {
// src: PC_PDB_2019 0x1423f4130
// void Scaleform::Render::TreeText::SetText(char const* putf8Str, unsigned __int64 lengthInBytes)
// (Scaleform/Render/Render_TreeText.cpp): hands the text to the node's document view, then marks the text layout
// as changed and queues the node for propagation.

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    namespace Render
    {
        namespace Text
        {
            class DocView;
        }
    }
}

// src: PC_PDB_2019 (Scaleform::Render::Text::DocView::SetText; not bound in the symbol map yet)
void Scaleform_Render_Text_DocView_SetText_char(Scaleform::Render::Text::DocView* apView, const char* putf8Str, Scaleform::UPInt lengthInBytes);

namespace Scaleform
{
    namespace Render
    {
        namespace Text
        {
            // src: PC_PDB_2019 (Scaleform::Render::Text::DocView)
            class DocView
            {
            public:
                void SetText(const char* putf8Str, UPInt lengthInBytes) { Scaleform_Render_Text_DocView_SetText_char(this, putf8Str, lengthInBytes); }
            };
        }

        namespace ContextImpl
        {
            // src: Scaleform SDK (ContextImpl::EntryData, reduced)
            class EntryData
            {
            };

            // src: Scaleform SDK (ContextImpl::SnapshotPage, reduced: the entries' data pointers of the snapshot)
            struct SnapshotPage
            {
                char unk00[0x28];
                EntryData* pData[1];    // 28
            };

            class Entry;

            // src: Scaleform SDK (ContextImpl::EntryPage, reduced: 4 KB aligned page of 0x38-byte entries)
            struct EntryPage
            {
                enum { PageSize = 0x1000 };

                char unk00[0x20];
                SnapshotPage* pSnapshotPage;    // 20
                char unk28[0x38 - 0x28];
            };

            // src: Scaleform SDK (ContextImpl::Entry, reduced)
            class Entry
            {
            public:
                EntryPage* GetEntryPage() const
                {
                    return (EntryPage*)((UPInt)this & ~(UPInt)(EntryPage::PageSize - 1));
                }
                unsigned GetEntryIndex() const
                {
                    return (unsigned)(this - (const Entry*)(GetEntryPage() + 1));
                }
                const EntryData* GetDisplayDataBase() const
                {
                    return GetEntryPage()->pSnapshotPage->pData[GetEntryIndex()];
                }

            protected:
                EntryData* getWritableData(unsigned changeBits);
                void addToPropagateImpl();

                void AddToPropagate()
                {
                    if (!pPropagateNext)
                        addToPropagateImpl();
                }

                char unk00[0x28];
                Entry* pPropagateNext;      // 28
                char unk30[0x38 - 0x30];
            };
        }

        // src: Scaleform SDK (Render::Change_TextLayout)
        enum { Change_TextLayout = 0x400 };

        // src: PC_PDB_2019 (Scaleform::Render::TreeNode)
        class TreeNode : public ContextImpl::Entry
        {
        };

        // src: PC_PDB_2019 (Scaleform::Render::TreeText)
        class TreeText : public TreeNode
        {
        public:
            // src: Scaleform SDK (TreeText::NodeData, reduced)
            struct NodeData : public ContextImpl::EntryData
            {
                enum { Flag_LayoutChanged = 1 };

                char unk00[0x90];
                Text::DocView* pDocView;    // 90
                char unk98[0xa0 - 0x98];
                unsigned char LayoutFlags;  // a0
            };

            const NodeData* GetDisplayData() const { return (const NodeData*)GetDisplayDataBase(); }
            NodeData* GetWritableData(unsigned changeBits) { return (NodeData*)getWritableData(changeBits); }

            void NotifyLayoutChanged()
            {
                NodeData* pdata = GetWritableData(Change_TextLayout);
                pdata->LayoutFlags |= NodeData::Flag_LayoutChanged;
                AddToPropagate();
            }

            void SetText(const char* putf8Str, UPInt lengthInBytes);
        };

        void TreeText::SetText(const char* putf8Str, UPInt lengthInBytes)
        {
            const NodeData* pdata = GetDisplayData();
            if (pdata->pDocView)
                pdata->pDocView->SetText(putf8Str, lengthInBytes);
            NotifyLayoutChanged();
        }
    }
}
}   // namespace ns_Scaleform_Render_TreeText_SetText_char

// @f4 0x1423f41c0  Scaleform/render/Render_TreeText.cpp:187
namespace ns_Scaleform_Render_TreeText_SetText_wchar_t {
struct Target
{
    char pad00[0xa0];
    uint8_t flags;                      // 0xa0
};

struct Slot
{
    char pad00[0x90];
    void* handler;                      // 0x90
};

struct Owner
{
    char pad00[0x28];
    Slot* slots[1];           // 0x28
};

struct PageHeader
{
    char pad00[0x20];
    Owner* owner;             // 0x20
};

class TreeText
{
public:
    void Scaleform_Render_TreeText_SetText_wchar_t(void* arg, void* arg2);

    char pad00[0x28];
    void* field28;                      // 0x28
    char pad30[8];
};

void Scaleform_Render_Text_DocView_SetText_wchar_t(void* handler, void* arg, void* arg2);
Target* Scaleform_Render_ContextImpl_Entry_getWritableData(TreeText* self, uint32_t value);
void Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(TreeText* self);

void TreeText::Scaleform_Render_TreeText_SetText_wchar_t(void* pstr, void* lengthInChars)
{
    PageHeader* page = (PageHeader*)((uintptr_t)this & ~(uintptr_t)0xfff);
    int64_t offset = (char*)this - (char*)page - 0x38;
    uint32_t index = (uint32_t)(offset / 0x38);
    void* handler = page->owner->slots[index]->handler;
    if (handler)
        Scaleform_Render_Text_DocView_SetText_wchar_t(handler, pstr, lengthInChars);
    Scaleform_Render_ContextImpl_Entry_getWritableData(this, 0x400)->flags |= 1;
    if (!field28)
        Scaleform_Render_ContextImpl_Entry_addToPropagateImpl(this);
}
}   // namespace ns_Scaleform_Render_TreeText_SetText_wchar_t

// @f4 0x1423f43a0  Scaleform/render/Render_TreeText.cpp:500
namespace ns_Scaleform_Render_TreeText_SetVAlignment {
// src: PC_PDB_2019 0x1423f43a0
namespace Scaleform { namespace Render {
struct TextDocument {
    char layoutState[0x149];
    unsigned char format;
    unsigned char state;
    unsigned char dirty;
};
namespace ContextImpl {
class EntryData {
public:
    char renderState[0x90];
    TextDocument* document;
    char layout[8];
    unsigned char flags;
};
struct DataPage { char header[0x28]; EntryData* entries[72]; };
class Entry {
    char nodeState[0x28];
protected:
    Entry* propagate;
    uintptr_t references;
    EntryData* getWritableData(unsigned changes);
    void addToPropagateImpl();
};
struct EntryPage {
    char listState[0x20];
    DataPage* data;
    char pageState[16];
    Entry entries[72];
};
}
class TreeText : public ContextImpl::Entry {
public:
    enum VAlignment { Top, Center, Bottom };
    void SetVAlignment(VAlignment alignment);
};
void TreeText::SetVAlignment(VAlignment a) {
    using namespace ContextImpl;
    EntryPage* page = reinterpret_cast<EntryPage*>(reinterpret_cast<uintptr_t>(this) & ~uintptr_t(4095));
    unsigned index = static_cast<unsigned>(static_cast<Entry*>(this) - page->entries);
    TextDocument* doc = page->data->entries[index]->document;
    if (doc) {
        unsigned value;
        switch (a) {
        case Center: value = 3; break;
        case Bottom: value = 2; break;
        default: value = 1; break;
        }
        doc->format &= ~12;
        doc->format |= (value & 3) << 2;
        doc->dirty |= 1;
    }
    getWritableData(0x400)->flags |= 1;
    if (!propagate) addToPropagateImpl();
}
} }
}   // namespace ns_Scaleform_Render_TreeText_SetVAlignment

// @f4 0x1423f4460  Scaleform/render/Render_TreeText.cpp:427
namespace ns_Scaleform_Render_TreeText_SetWordWrap {
// src: PDB 1.10.155

namespace Scaleform {
namespace Render {

namespace ContextImpl {

class EntryData
{
public:
    unsigned char reserved[0xa0];
    unsigned char flags;
};

struct Entry
{
protected:
    EntryData* getWritableData(unsigned int mask);
    void addToPropagateImpl();
};

} // namespace ContextImpl

namespace Text {

struct DocView
{
    void SetWordWrap();
    void ClearWordWrap();
};

} // namespace Text

struct NodeRecord
{
    unsigned char reserved[0x90];
    Text::DocView* docView;
};

struct NodeTable
{
    unsigned char reserved[0x28];
    NodeRecord* records[1];
};

struct NodePage
{
    unsigned char reserved[0x20];
    NodeTable* table;
};

struct TreeText : ContextImpl::Entry
{
    unsigned char reserved[0x28];
    void* propagationLink;

public:
    void SetWordWrap(bool set);
};

void TreeText::SetWordWrap(bool wordWrap)
{
    NodePage* page = reinterpret_cast<NodePage*>(
        reinterpret_cast<uintptr_t>(this) & static_cast<uintptr_t>(0xfffffffffffff000ULL));
    intptr_t offset = reinterpret_cast<char*>(this) - reinterpret_cast<char*>(page) - 0x38;
    unsigned int index = static_cast<unsigned int>(offset / 0x38);
    NodeRecord* record = page->table->records[index];
    Text::DocView* docView = record->docView;

    if (docView)
    {
        if (wordWrap)
            docView->SetWordWrap();
        else
            docView->ClearWordWrap();
    }

    ContextImpl::EntryData* data = getWritableData(0x400);
    data->flags |= 1;

    if (!propagationLink)
        addToPropagateImpl();
}

} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_TreeText_SetWordWrap

// @f4 0x1423f4500  Scaleform/render/Render_TreeText.cpp:287
namespace ns_Scaleform_Render_TreeText_UpdateDefaultParagraphFormat {
extern "C" void* Scaleform_Render_Text_ParagraphFormat_Merge(void* self, void* out);
extern "C" void Scaleform_Render_Text_StyledText_SetDefaultParagraphFormat(void* self, void* in);
extern "C" void Scaleform_Render_Text_ParagraphFormat_dtor(void* self);

struct DocView {
    uint8_t unk00[0x10];
    void* pDocument;
};

extern "C" void Scaleform_Render_TreeText_UpdateDefaultParagraphFormat(void* self, DocView* pdoc)
{
    uint8_t buf[0x30];
    void* p = pdoc->pDocument;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x30);
    void* r = Scaleform_Render_Text_ParagraphFormat_Merge(q, buf);
    Scaleform_Render_Text_StyledText_SetDefaultParagraphFormat(pdoc->pDocument, r);
    Scaleform_Render_Text_ParagraphFormat_dtor(buf);
}
}   // namespace ns_Scaleform_Render_TreeText_UpdateDefaultParagraphFormat

// @f4 0x1423f4540  Scaleform/render/Render_TreeText.cpp:281
namespace ns_Scaleform_Render_TreeText_UpdateDefaultTextFormat {
extern "C" void* Scaleform_Render_Text_TextFormat_Merge(void* self, void* out);
extern "C" void Scaleform_Render_Text_StyledText_SetDefaultTextFormat(void* self, void* in);
extern "C" void Scaleform_Render_Text_TextFormat_dtor(void* self);

struct DocView {
    uint8_t unk00[0x10];
    void* pDocument;
};

extern "C" void Scaleform_Render_TreeText_UpdateDefaultTextFormat(void* self, DocView* pdoc)
{
    uint8_t buf[0x50];
    void* p = pdoc->pDocument;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x38);
    void* r = Scaleform_Render_Text_TextFormat_Merge(q, buf);
    Scaleform_Render_Text_StyledText_SetDefaultTextFormat(pdoc->pDocument, r);
    Scaleform_Render_Text_TextFormat_dtor(buf);
}
}   // namespace ns_Scaleform_Render_TreeText_UpdateDefaultTextFormat

// @f4 0x142b364f0  Scaleform/kernel/sf_array.h:61
extern Matrix3x4 Scaleform_Render_Matrix3x4_float_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.rows[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.rows[2][2] = 1.0f;
}
