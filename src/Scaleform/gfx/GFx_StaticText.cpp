// Functions of Scaleform/gfx/GFx_StaticText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <new>
#include <float.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include "shared/Pointer.h"
#include "shared/TargetStruct.h"
#include "shared/RefCounted.h"
#include "shared/AllocInfo.h"

// @f4 0x1422fd370  Scaleform/render/render_math2d.h:102
// Reasoned: 2D distance between two points.
struct Scaleform_Render_Math2D_Distance_Point
{
    float Scaleform_Render_Math2D_Distance(const Scaleform_Render_Math2D_Distance_Point& other) const;
    float x;
    float y;
};

float Scaleform_Render_Math2D_Distance_Point::Scaleform_Render_Math2D_Distance(const Scaleform_Render_Math2D_Distance_Point& other) const
{
    float dx = other.x - x;
    float dy = other.y - y;
    return sqrtf(dx * dx + dy * dy);
}

// @f4 0x1422fd3a0  Scaleform/render/render_math2d.h:358
struct Point2 {
    float x;
    float y;
};

float Scaleform_Render_Math2D_PointToSegmentPos(const Point2* a, const Point2* b, const Point2* p)
{
    float dx = b->x - a->x;
    float dy = b->y - a->y;
    float result = 0.0f;
    if (dx != 0.0f || dy != 0.0f)
    {
        float px = p->x - a->x;
        float py = p->y - a->y;
        result = (px * dx + py * dy) / (dx * dx + dy * dy);
    }
    return result;
}

// @f4 0x1422fd400  Scaleform/render/render_twips.h:51
// Scaleform_Render_RoundTwips_float: 38 bytes. Rounds a float to the nearest integer, away from
// zero on halves, and truncates the result to int.

extern "C" double real_3fe0000000000000;

int Scaleform_Render_RoundTwips_float(float value)
{
    if (value > 0.0f)
        return (int)((double)value + real_3fe0000000000000);
    return (int)((double)value - real_3fe0000000000000);
}

// @f4 0x1422fd430  Scaleform/kernel/sf_array.h:430
extern "C" TargetStruct* Scaleform_ArrayBase_ctor_StaticTextRecord_258(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1422fd450  Scaleform/kernel/sf_array.h:430
extern "C" TargetStruct* Scaleform_ArrayBase_ctor_StaticTextSnapshotData(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1422fd470  Scaleform/kernel/sf_array.h:430
extern "C" TargetStruct* Scaleform_ArrayBase_ctor_GlyphEntry(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1422fd490  Scaleform/kernel/sf_array.h:219
extern "C" TargetStruct* Scaleform_ArrayData_ctor_StaticTextRecord_258(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1422fd4b0  Scaleform/kernel/sf_array.h:219
extern "C" TargetStruct* Scaleform_ArrayData_ctor_StaticTextSnapshotData(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1422fd4d0  Scaleform/kernel/sf_array.h:219
extern "C" TargetStruct* Scaleform_ArrayData_ctor_GlyphEntry(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1422fd4f0  Scaleform/kernel/sf_array.h:88
extern "C" TargetStruct* Scaleform_ArrayDataBase_ctor_StaticTextRecord_258(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1422fd510  Scaleform/kernel/sf_array.h:88
extern "C" TargetStruct* Scaleform_ArrayDataBase_ctor_StaticTextSnapshotData(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1422fd530  Scaleform/kernel/sf_array.h:88
extern "C" TargetStruct* Scaleform_ArrayDataBase_ctor_GlyphEntry(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1422fd550  Scaleform/kernel/sf_array.h:873
extern "C" TargetStruct* Scaleform_ArrayLH_ctor_StaticTextRecord_258(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1422fd570  Scaleform/kernel/sf_array.h:873
extern "C" TargetStruct* Scaleform_ArrayLH_ctor_StaticTextSnapshotData(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1422fd590  Scaleform/kernel/sf_array.h:873
extern "C" TargetStruct* Scaleform_ArrayLH_ctor_GlyphEntry(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x1422fd5b0  Scaleform/kernel/SF_RefCount.h:402
struct Scaleform_Ptr_Scaleform_GFx_StaticTextCharacter_ctor_Object
{
    uint64_t unk00;
    uint32_t refCount; // 0x08
};

// Reasoned: a counted pointer; the copy constructor.
struct Scaleform_Ptr_Scaleform_GFx_StaticTextCharacter_ctor_Ptr
{
    Scaleform_Ptr_Scaleform_GFx_StaticTextCharacter_ctor_Ptr* Scaleform_Ptr_Scaleform_GFx_StaticTextCharacter_ctor(const Scaleform_Ptr_Scaleform_GFx_StaticTextCharacter_ctor_Ptr& other);
    Scaleform_Ptr_Scaleform_GFx_StaticTextCharacter_ctor_Object* object;
};

Scaleform_Ptr_Scaleform_GFx_StaticTextCharacter_ctor_Ptr* Scaleform_Ptr_Scaleform_GFx_StaticTextCharacter_ctor_Ptr::Scaleform_Ptr_Scaleform_GFx_StaticTextCharacter_ctor(const Scaleform_Ptr_Scaleform_GFx_StaticTextCharacter_ctor_Ptr& other)
{
    if (other.object)
        ++other.object->refCount;
    object = other.object;
    return this;
}

// @f4 0x1422fd5d0  Scaleform/kernel/SF_RefCount.h:381
Pointer* Scaleform_Ptr_Scaleform_GFx_StaticTextCharacter_ctor_2(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}

// @f4 0x1422fd5e0  Scaleform/kernel/SF_RefCount.h:387
void* Scaleform_Ptr_Scaleform_GFx_StaticTextDef_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1422fd5f0  Scaleform/kernel/SF_RefCount.h:397
namespace ns_Scaleform_Ptr_Scaleform_GFx_StaticTextDef_ctor_2 {
struct Object;
void Scaleform_GFx_Resource_AddRef(Object* object);

// A reference-counted pointer.  src: reasoned name
struct ObjectPtr {
    Object* object;

    ObjectPtr* Scaleform_Ptr_Scaleform_GFx_StaticTextDef_ctor_2(Object* other);
};

// Takes a reference to the new object.
ObjectPtr* ObjectPtr::Scaleform_Ptr_Scaleform_GFx_StaticTextDef_ctor_2(Object* pobj)
{
    if (pobj)
        Scaleform_GFx_Resource_AddRef(pobj);
    object = pobj;
    return this;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_StaticTextDef_ctor_2

// @f4 0x1422fd670
struct ValueHolder;

void Scaleform_Render_Text_Highlighter_ctor(ValueHolder* holder);

// Runs the holder's setup and returns the holder.
ValueHolder* Scaleform_GFx_StaticTextCharacter_HighlightDesc_ctor(ValueHolder* holder)
{
    Scaleform_Render_Text_Highlighter_ctor(holder);
    return holder;
}

// @f4 0x1422fe140  Scaleform/gfx/GFx_StaticText.cpp:486
namespace ns_Scaleform_GFx_StaticTextSnapshotData_ctor {
void Scaleform_StringLH_ctor_SF_String(void* member); // constructor

// A four-byte colour.
struct Color
{
    uint8_t r, g, b, a;
};

struct StaticTextSnapshotData
{
    StaticTextSnapshotData* Scaleform_GFx_StaticTextSnapshotData_ctor(); // constructor

    void*           unk00; // 0x00
    void*           unk08; // 0x08
    void*           unk10; // 0x10
    uint8_t         member[8]; // 0x18
    Color color; // 0x20
};

StaticTextSnapshotData* StaticTextSnapshotData::Scaleform_GFx_StaticTextSnapshotData_ctor()
{
    unk00 = NULL;
    unk08 = NULL;
    unk10 = NULL;
    Scaleform_StringLH_ctor_SF_String(member);
    Color c;
    c.g = 0xff;
    c.b = 0xff;
    c.r = 0;
    c.a = 0xff;
    color = c;
    return this;
}
}   // namespace ns_Scaleform_GFx_StaticTextSnapshotData_ctor

// @f4 0x1422fe250  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_StaticTextSnapshotData {
struct Obj;
void Scaleform_RefCountNTSImpl_Release(Obj*);
struct CharRef { Obj* p; void* extra; ~CharRef() { if (p) Scaleform_RefCountNTSImpl_Release(p); } };
struct MemoryHeap {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void*);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
inline void DestructArray(CharRef* p, unsigned __int64 count) {
    CharRef* e = p + count - 1;
    while (count) { e->~CharRef(); --e; --count; }
}
struct ArrayData {
    CharRef* data; unsigned __int64 size;
    void Scaleform_ArrayDataBase_dtor_StaticTextSnapshotData();
};
void ArrayData::Scaleform_ArrayDataBase_dtor_StaticTextSnapshotData() {
    DestructArray(data, size);
    Scaleform_Memory_pGlobalHeap->Free(data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_StaticTextSnapshotData

// @f4 0x1422fe330  Scaleform/kernel/sf_arraystaticbuff.h:38
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_dtor {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x400];
    void* unknown418;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_dtor(Object* object)
{
    void* current = object->unknown418;
    void* head = &object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown418 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown418 = head;
        object->unknown008 = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_dtor

// @f4 0x1422fe390  Scaleform/kernel/sf_arraystaticbuff.h:38
namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Font_32_2_dtor {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x100];
    void* unknown118;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Font_32_2_dtor(Object* object)
{
    void* current = object->unknown118;
    void* head = object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown118 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown118 = head;
        object->unknown008 = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Font_32_2_dtor

// @f4 0x1422fe3f0  Scaleform/kernel/sf_arraystaticbuff.h:38
namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Image_32_2_dtor {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x100];
    void* unknown118;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Image_32_2_dtor(Object* object)
{
    void* current = object->unknown118;
    void* head = object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown118 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown118 = head;
        object->unknown008 = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Image_32_2_dtor

// @f4 0x1422fe450  Scaleform/kernel/sf_arraystaticbuff.h:38
namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_RefCountImpl_32_2_dtor {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x100];
    void* unknown118;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Scaleform_RefCountImpl_32_2_dtor(Object* object)
{
    void* current = object->unknown118;
    void* head = object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown118 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown118 = head;
        object->unknown008 = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_RefCountImpl_32_2_dtor

// @f4 0x1422fe5e0  Scaleform/gfx/GFx_StaticText.cpp:402
namespace ns_Scaleform_GFx_StaticTextCharacter_dtor {
extern "C" void Scaleform_RefCountNTSImplCore_dtor(void* self);
extern "C" void Scaleform_Render_Text_LineBuffer_dtor(void* self);
extern "C" void Scaleform_GFx_Resource_Release(void* self);
extern "C" void Scaleform_GFx_DisplayObject_dtor(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" uint8_t Scaleform_GFx_StaticTextCharacter_vftable_RefCountBaseWeakSupport[];
extern "C" uint8_t Scaleform_GFx_StaticTextCharacter_vftable_LogBase[];

struct StaticTextCharacter {
    void* unk00;
    uint8_t unk08[0x10];
    void* unk18;
    uint8_t unk20[0x70];
    void* unk90;
    uint8_t unk98[0x28];
    uint8_t unk_c0[0x60];
    uint8_t unk120[0x50];
    void* unk170;
};

extern "C" void Scaleform_GFx_StaticTextCharacter_dtor(StaticTextCharacter* self)
{
    void* rdi = self->unk170;
    void* rax = Scaleform_GFx_StaticTextCharacter_vftable_RefCountBaseWeakSupport;
    self->unk00 = rax;
    rax = Scaleform_GFx_StaticTextCharacter_vftable_LogBase;
    self->unk18 = rax;
    if (rdi != nullptr) {
        void* rcx = Scaleform_Memory_pGlobalHeap;
        void* rdx = *reinterpret_cast<void**>(rdi);
        void** vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, rdx);
        rcx = Scaleform_Memory_pGlobalHeap;
        vtbl = *reinterpret_cast<void***>(rcx);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(rcx, rdi);
    }
    Scaleform_RefCountNTSImplCore_dtor(&self->unk120);
    Scaleform_Render_Text_LineBuffer_dtor(&self->unk_c0);
    void* p = self->unk90;
    if (p != nullptr) {
        Scaleform_GFx_Resource_Release(p);
    }
    Scaleform_GFx_DisplayObject_dtor(self);
}
}   // namespace ns_Scaleform_GFx_StaticTextCharacter_dtor

// @f4 0x1422fe670
namespace ns_Scaleform_GFx_StaticTextDef_dtor {
extern "C" void Scaleform_GFx_StaticTextRecordList_Clear(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_GFx_Resource_vftable;

struct StaticTextDef {
    void* vtable;
    uint8_t unk08[0x48];
    void* TextRecords_Records_Data_Data;
};

extern "C" void Scaleform_GFx_StaticTextDef_dtor(StaticTextDef* self)
{
    Scaleform_GFx_StaticTextRecordList_Clear(reinterpret_cast<uint8_t*>(self) + 0x50);
    void* obj = Scaleform_Memory_pGlobalHeap;
    void* arg = self->TextRecords_Records_Data_Data;
    void** vtbl = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(obj, arg);
    self->vtable = &Scaleform_GFx_Resource_vftable;
}
}   // namespace ns_Scaleform_GFx_StaticTextDef_dtor

// @f4 0x1422fe6b0
namespace ns_Scaleform_GFx_StaticTextRecord_dtor {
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
    virtual void Unknown0A();
    virtual void Unknown0B();
    virtual void Release(void* resource);  // slot 12
};

struct PooledResourceHandle {
    void* resource;
    uint8_t unknown08[0x10];
    uint32_t external;
    uint32_t unknown1c;
    void* ownedData;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_Resource_Release(void* data);

// src: reasoned name (frees owned data unless it is external, then hands the resource back to the releaser)
void ReleasePooledResource(PooledResourceHandle* handle)
{
    if (!handle->external && handle->ownedData)
        Scaleform_GFx_Resource_Release(handle->ownedData);
    Scaleform_Memory_pGlobalHeap->Release(handle->resource);
}
}   // namespace ns_Scaleform_GFx_StaticTextRecord_dtor

// @f4 0x1422fe6f0  Scaleform/gfx/GFx_TextFieldDef.h:194
namespace ns_Scaleform_GFx_StaticTextRecordList_dtor {
class MemoryHeap;
struct StaticTextRecordList;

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
	virtual void V12(unsigned __int64);
};

struct StaticTextRecordList
{
	unsigned __int64 Records_Data_Data;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_StaticTextRecordList_Clear();

void Scaleform_GFx_StaticTextRecordList_dtor(StaticTextRecordList* apThis)
{
	Scaleform_GFx_StaticTextRecordList_Clear();
	Scaleform_Memory_pGlobalHeap->V12(apThis->Records_Data_Data);
}
}   // namespace ns_Scaleform_GFx_StaticTextRecordList_dtor

// @f4 0x1422fe720  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_StaticTextCharacter_operator_assign {

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_StaticTextCharacter_operator_assign(Holder* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_StaticTextCharacter_operator_assign

// @f4 0x1422fe770  Scaleform/gfx/GFx_ResourceHandle.h:150
namespace ns_Scaleform_GFx_ResourcePtr_Scaleform_GFx_FontResource_operator_assign {
extern "C" void Scaleform_GFx_Resource_AddRef(void* p);
extern "C" void Scaleform_GFx_Resource_Release(void* p);

struct Cls {
    uint32_t unk00;
    uint32_t pad04;
    void* ptr08;
};

extern "C" Cls* Scaleform_GFx_ResourcePtr_Scaleform_GFx_FontResource_operator_assign(Cls* self, Cls* other)
{
    if (other->unk00 == 0 && other->ptr08 != nullptr) {
        Scaleform_GFx_Resource_AddRef(other->ptr08);
    }
    if (self->unk00 == 0 && self->ptr08 != nullptr) {
        Scaleform_GFx_Resource_Release(self->ptr08);
    }
    self->unk00 = other->unk00;
    self->ptr08 = other->ptr08;
    return self;
}
}   // namespace ns_Scaleform_GFx_ResourcePtr_Scaleform_GFx_FontResource_operator_assign

// @f4 0x1422fe890
namespace ns_Scaleform_GFx_StaticTextSnapshotData_CharRef_scalar_deleting_dtor {
extern "C" void Scaleform_RefCountNTSImpl_Release(void* ptr);
extern "C" void operator_delete_BGSAIWorldLocation(void* ptr);

struct CharRef {
    void* unk00;
};

extern "C" CharRef* Scaleform_GFx_StaticTextSnapshotData_CharRef_scalar_deleting_dtor(CharRef* self, uint32_t flags)
{
    if (self->unk00 != nullptr) {
        Scaleform_RefCountNTSImpl_Release(self->unk00);
    }
    if ((flags & 1) != 0) {
        operator_delete_BGSAIWorldLocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_StaticTextSnapshotData_CharRef_scalar_deleting_dtor

// @f4 0x1422fe8d0
namespace ns_Scaleform_GFx_StaticTextCharacter_HighlightDesc_scalar_deleting_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

typedef void (*FUN_VTABLE_FUNC)(void*, void*);

struct HighlightDesc
{
    void* unk00;
};

extern "C" HighlightDesc* Scaleform_GFx_StaticTextCharacter_HighlightDesc_scalar_deleting_dtor(HighlightDesc* self, uint32_t flags)
{
    void* mgr = Scaleform_Memory_pGlobalHeap;
    FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(
        reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr))[0xc]);
    func(mgr, self->unk00);

    if ((flags & 1) != 0) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        FUN_VTABLE_FUNC func2 = reinterpret_cast<FUN_VTABLE_FUNC>(
            reinterpret_cast<void**>(*reinterpret_cast<void**>(mgr2))[0xc]);
        func2(mgr2, self);
    }

    return self;
}
}   // namespace ns_Scaleform_GFx_StaticTextCharacter_HighlightDesc_scalar_deleting_dtor

// @f4 0x1422fe920
namespace ns_Scaleform_GFx_StaticTextCharacter_scalar_deleting_dtor {
// The allocator; slot 12 frees an object.
struct MemoryHeap {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(void* object);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct StaticTextCharacter {
    StaticTextCharacter* Scaleform_GFx_StaticTextCharacter_scalar_deleting_dtor(uint32_t flags);
};
// The object's destructor.
void Scaleform_GFx_StaticTextCharacter_dtor(StaticTextCharacter* object);

// Scalar deleting destructor: destroy, then free through the allocator when asked.
StaticTextCharacter* StaticTextCharacter::Scaleform_GFx_StaticTextCharacter_scalar_deleting_dtor(uint32_t flags)
{
    Scaleform_GFx_StaticTextCharacter_dtor(this);
    if (flags & 1)
    {
        Scaleform_Memory_pGlobalHeap->Free(this);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_StaticTextCharacter_scalar_deleting_dtor

// @f4 0x1422fe960
namespace ns_Scaleform_GFx_StaticTextDef_scalar_deleting_dtor {
extern "C" void Scaleform_GFx_StaticTextRecordList_Clear(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;
extern "C" void* Scaleform_GFx_Resource_vftable;

struct StaticTextDef {
    void* vtable;
    uint8_t unk08[0x48];
    void* TextRecords_Records_Data_Data;
};

extern "C" StaticTextDef* Scaleform_GFx_StaticTextDef_scalar_deleting_dtor(StaticTextDef* self, uint32_t flags)
{
    Scaleform_GFx_StaticTextRecordList_Clear(&self->TextRecords_Records_Data_Data);
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* arg = self->TextRecords_Records_Data_Data;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, arg);
    self->vtable = &Scaleform_GFx_Resource_vftable;
    if (flags & 1) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        void** vtbl2 = *reinterpret_cast<void***>(mgr2);
        reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xc])(mgr2, self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_StaticTextDef_scalar_deleting_dtor

// @f4 0x1422fe9d0
namespace ns_Scaleform_GFx_StaticTextRecord_scalar_deleting_dtor {
extern "C" void Scaleform_GFx_Resource_Release(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct StaticTextRecord {
    void* Glyphs_Data_Data;
    uint8_t unk08[0x10];
    uint32_t pFont_HType;
    uint32_t unk1c;
    void* pFont_pResource;
};

extern "C" StaticTextRecord* Scaleform_GFx_StaticTextRecord_scalar_deleting_dtor(StaticTextRecord* self, uint32_t flags)
{
    if (self->pFont_HType == 0) {
        void* p = self->pFont_pResource;
        if (p != nullptr) {
            Scaleform_GFx_Resource_Release(p);
        }
    }
    void* mgr = Scaleform_Memory_pGlobalHeap;
    void* arg = self->Glyphs_Data_Data;
    void** vtbl = *reinterpret_cast<void***>(mgr);
    reinterpret_cast<void(*)(void*, void*)>(vtbl[0xC])(mgr, arg);
    if (flags & 1) {
        void* mgr2 = Scaleform_Memory_pGlobalHeap;
        void** vtbl2 = *reinterpret_cast<void***>(mgr2);
        reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xC])(mgr2, self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_StaticTextRecord_scalar_deleting_dtor

// @f4 0x1422fecc0  Scaleform/gfx/GFx_StaticText.cpp:85
namespace ns_Scaleform_GFx_StaticTextRecordList_AddRecord {
// Creates a new entry on the array's own heap (through the global heap's auto-heap allocation), default-initialises
// it and appends it to the array; returns the entry, or null when the allocation fails.


class MemoryHeap
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void* AllocAutoHeap(const void* a_heapAddr, uint64_t a_size, const AllocInfo* a_info);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct StaticTextRecord
{
	StaticTextRecord() :
		unk00(0),
		unk08(0),
		unk10(0),
		unk18(0),
		unk20(0),
		unk38(0)
	{
	}

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint32_t unk18;  // 18
	uint32_t unk1C;  // 1C
	uint64_t unk20;  // 20
	uint32_t unk28;  // 28
	struct Scale
	{
		Scale() :
			unk00(0),
			unk04(0),
			value(1.0f)
		{
		}

		uint32_t unk00;  // 00
		uint32_t unk04;  // 04
		float value;     // 08
	};

	Scale scale;     // 2C
	uint16_t unk38;  // 38
	uint16_t unk3A;  // 3A
	uint32_t unk3C;  // 3C
};

struct StaticTextRecordList
{
	void Scaleform_ArrayDataBase_Reserve_StaticTextRecord_258(const void* a_heapAddr, uint64_t a_newCapacity);  // reserve
	StaticTextRecord* Scaleform_GFx_StaticTextRecordList_AddRecord();

	void PushBack(StaticTextRecord* const& a_value)
	{
		uint64_t oldSize = size;
		uint64_t newSize = oldSize + 1;
		if (newSize < oldSize) {
			if (newSize < (Records_Data_Policy >> 1))
				Scaleform_ArrayDataBase_Reserve_StaticTextRecord_258(this, newSize);
		} else if (newSize > Records_Data_Policy) {
			Scaleform_ArrayDataBase_Reserve_StaticTextRecord_258(this, newSize + (newSize >> 2));
		}
		size = newSize;
		new (&Records_Data_Data[size - 1]) StaticTextRecord*(a_value);
	}

	StaticTextRecord** Records_Data_Data;       // 00
	uint64_t size;      // 08
	uint64_t Records_Data_Policy;  // 10
};

StaticTextRecord* StaticTextRecordList::Scaleform_GFx_StaticTextRecordList_AddRecord()
{
	AllocInfo info = { 0x102 };
	StaticTextRecord* entry = new (Scaleform_Memory_pGlobalHeap->AllocAutoHeap(this, sizeof(StaticTextRecord), &info)) StaticTextRecord();
	if (entry)
		PushBack(entry);
	return entry;
}
}   // namespace ns_Scaleform_GFx_StaticTextRecordList_AddRecord

// @f4 0x1422feda0  Scaleform/gfx/GFx_StaticText.h:81
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt178Mask2(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[376] |= 0x2;
    } else {
        fields[376] &= ~0x2;
    }
}

// @f4 0x1422fedc0  Scaleform/kernel/sf_allocator.h:154
namespace ns_Scaleform_AllocatorBaseLH_258_Alloc {
// Interface reached through the process-wide dispatcher stored in Scaleform_Memory_pGlobalHeap.
// The vtable slot at 0x70 dispatches a message given two pointer arguments and
// an out parameter; src: reasoned from the executable's vtable layout.
struct MemoryHeap {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void dispatch(void* sender, void* data, int* outCode) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

// State handed to the dispatcher: the first word carries the message code.
struct DispatchState {
    int code;
    int context;
    int flags;
};

void Scaleform_AllocatorBaseLH_258_Alloc(void* pheapAddr, void* size)
{
    DispatchState state;
    state.code = 0x102;
    Scaleform_Memory_pGlobalHeap->dispatch(pheapAddr, size, &state.code);
}
}   // namespace ns_Scaleform_AllocatorBaseLH_258_Alloc

// @f4 0x1422fedf0  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_StaticTextRecord {
struct MemoryHeap
{
    virtual void unknown000();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unknown048();
    virtual void unknown050();
    virtual void Realloc();
    virtual void Free(void* pointer);
};

struct Object
{
    void* pointer;
    uint64_t unknown008;
    uint64_t unknown010;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_Clear_StaticTextRecord(Object* object)
{
    if (object->unknown008 <= 0ull || (object->unknown010 & ~1ull) <= 0ull)
    {
        object->unknown008 = 0ull;
        return;
    }
    if (object->pointer != NULL)
    {
        Scaleform_Memory_pGlobalHeap->Free(object->pointer);
        object->pointer = NULL;
    }
    object->unknown010 = 0ull;
    object->unknown008 = 0ull;
}
}   // namespace ns_Scaleform_ArrayBase_Clear_StaticTextRecord

// @f4 0x1422fee50  Scaleform/kernel/sf_arraystaticbuff.h:43
namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_Clear {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x400];
    void* unknown418;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_Clear(Object* object)
{
    void* current = object->unknown418;
    void* head = &object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown418 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown418 = head;
        object->unknown008 = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_unsigned_char_1024_2_Clear

// @f4 0x1422feeb0  Scaleform/kernel/sf_arraystaticbuff.h:43
namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Font_32_2_Clear {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x100];
    void* unknown118;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Font_32_2_Clear(Object* object)
{
    void* current = object->unknown118;
    void* head = object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown118 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown118 = head;
        object->unknown008 = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Font_32_2_Clear

// @f4 0x1422fef10  Scaleform/kernel/sf_arraystaticbuff.h:43
namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Image_32_2_Clear {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x100];
    void* unknown118;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Image_32_2_Clear(Object* object)
{
    void* current = object->unknown118;
    void* head = object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown118 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown118 = head;
        object->unknown008 = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_Render_Image_32_2_Clear

// @f4 0x1422fef70  Scaleform/kernel/sf_arraystaticbuff.h:43
namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_RefCountImpl_32_2_Clear {
struct Object
{
    uint8_t unknown000[0x8];
    void* unknown008;
    uint8_t unknown010[0x8];
    uint8_t unknown018[0x100];
    void* unknown118;
};

struct MemoryHeap
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060(void* current);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayStaticBuffPOD_Scaleform_RefCountImpl_32_2_Clear(Object* object)
{
    void* current = object->unknown118;
    void* head = object->unknown018;
    if (current != head)
    {
        Scaleform_Memory_pGlobalHeap->unknown060(current);
        object->unknown118 = head;
        object->unknown008 = 0;
    }
    else
    {
        object->unknown118 = head;
        object->unknown008 = 0;
    }
}
}   // namespace ns_Scaleform_ArrayStaticBuffPOD_Scaleform_RefCountImpl_32_2_Clear

// @f4 0x1422fefd0  Scaleform/gfx/GFx_StaticText.cpp:78
namespace ns_Scaleform_GFx_StaticTextRecordList_Clear {
extern "C" void Scaleform_GFx_Resource_Release(void* self);
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct StaticTextRecordList {
    void** Records_Data_Data;
    uint64_t Records_Data_Size;
    uint64_t Records_Data_Policy;
};

struct Elem {
    uint8_t unk00[0x18];
    uint32_t unk18;
    uint8_t unk1c[4];
    void* unk20;
};

extern "C" void Scaleform_GFx_StaticTextRecordList_Clear(StaticTextRecordList* self)
{
    uint64_t count = self->Records_Data_Size;
    uint64_t i = 0;
    if (count != 0) {
        do {
            Elem* elem = reinterpret_cast<Elem*>(self->Records_Data_Data[i]);
            if (elem != nullptr) {
                if (elem->unk18 == 0) {
                    void* p = elem->unk20;
                    if (p != nullptr) {
                        Scaleform_GFx_Resource_Release(p);
                    }
                }
                void* mgr = Scaleform_Memory_pGlobalHeap;
                void** vtbl = *reinterpret_cast<void***>(mgr);
                reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, *reinterpret_cast<void**>(elem));
                void* mgr2 = Scaleform_Memory_pGlobalHeap;
                void** vtbl2 = *reinterpret_cast<void***>(mgr2);
                reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xc])(mgr2, elem);
            }
            ++i;
        } while (i < count);
    }
    if (self->Records_Data_Size > 0 && (self->Records_Data_Policy & ~1ULL) > 0) {
        void* p = self->Records_Data_Data;
        if (p != nullptr) {
            void* mgr = Scaleform_Memory_pGlobalHeap;
            void** vtbl = *reinterpret_cast<void***>(mgr);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(mgr, p);
            self->Records_Data_Data = nullptr;
        }
        self->Records_Data_Policy = 0;
    }
    self->Records_Data_Size = 0;
}
}   // namespace ns_Scaleform_GFx_StaticTextRecordList_Clear

// @f4 0x1422ff0a0  Scaleform/gfx/GFx_StaticText.cpp:820
namespace ns_Scaleform_GFx_ClosestPointOnRectangle {
namespace Scaleform {
namespace Render {

template <class T>
class Point
{
public:
    T x, y;

    Point(T x, T y) : x(x), y(y) {}
};

template <class T>
class Rect
{
public:
    T x1, y1, x2, y2;
};

namespace Math2D {
template <class SegmentPoint, class QueryPoint>
float PointToSegmentPos(const SegmentPoint& start, const SegmentPoint& end,
                        const QueryPoint& point);
}

}
namespace GFx {

using Render::Point;
using Render::Rect;


// src: PC_PDB_2019 0x1422ff0a0
Point<float> ClosestPointOnRectangle(const Rect<float>& r, const Point<float>& p)
{
    const Point<float> topLeft(r.x1, r.y1);
    const Point<float> topRight(r.x2, r.y1);
    const Point<float> bottomLeft(r.x1, r.y2);
    const Point<float> bottomRight(r.x2, r.y2);
    const float left = r.x1;
    const float top = r.y1;
    const float right = r.x2;
    const float bottom = r.y2;

    enum Region
    {
        Left = 0, Middle = 1, Right = 2,
        Top = 0, Center = 0x10, Bottom = 0x20
    };

    unsigned region;
    if (left >= p.x)
        region = Left;
    else if (p.x >= right)
        region = Right;
    else
        region = Middle;
    if (top >= p.y)
        region |= Top;
    else if (p.y >= bottom)
        region |= Bottom;
    else
        region |= Center;

    switch (region)
    {
    case Left | Top:
        return Point<float>(left, top);
    case Left | Center:
    {
        const float t = Render::Math2D::PointToSegmentPos(topLeft, bottomLeft, p);
        return Point<float>((left - left) * t + left,
                            (bottom - top) * t + top);
    }
    case Left | Bottom:
        return Point<float>(left, bottom);
    case Middle | Top:
    {
        const float t = Render::Math2D::PointToSegmentPos(topLeft, topRight, p);
        return Point<float>((right - left) * t + left,
                            (top - top) * t + top);
    }
    case Middle | Center:
    case Middle | Bottom:
    {
        const float t = Render::Math2D::PointToSegmentPos(bottomLeft, bottomRight, p);
        return Point<float>((right - left) * t + left,
                            (bottom - bottom) * t + bottom);
    }
    case Right | Top:
        return Point<float>(right, top);
    case Right | Center:
    {
        const float t = Render::Math2D::PointToSegmentPos(topRight, bottomRight, p);
        return Point<float>((right - right) * t + right,
                            (bottom - top) * t + top);
    }
    case Right | Bottom:
        return Point<float>(right, bottom);
    default:
        return Point<float>(FLT_MAX, FLT_MAX);
    }
}

}
}
}   // namespace ns_Scaleform_GFx_ClosestPointOnRectangle

// @f4 0x1422ff380  Scaleform/gfx/GFx_StaticText.cpp:452
namespace ns_Scaleform_GFx_StaticTextCharacter_CreateRenderNode {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
void Scaleform_Render_TreeText_NodeData_ctor_2(uint64_t);
uint64_t Scaleform_Render_ContextImpl_Context_createEntryHelper(uint64_t, uint64_t);
void Scaleform_Render_ContextImpl_Entry_destroyHelper(uint64_t);

int64_t * Scaleform_GFx_StaticTextCharacter_CreateRenderNode(uint64_t argument1,int64_t *argument2,uint64_t *context)

{

  int64_t *destination1;

  int64_t value2;

  value2 = (*reinterpret_cast<const StoredCallback1*>((*(int64_t *)*context + 0x50)))((uint64_t)((int64_t *)*context), (uint64_t)(0xb0), (uint64_t)(0));

  if (value2 != 0) {

    Scaleform_Render_TreeText_NodeData_ctor_2((uint64_t)(value2));

  }

  value2 = Scaleform_Render_ContextImpl_Context_createEntryHelper((uint64_t)(context),(uint64_t)(value2));

  if (value2 != 0) {

    *(int64_t *)(value2 + 8) = *(int64_t *)(value2 + 8) + 1;

  }

  *argument2 = value2;

  if (value2 != 0) {

    destination1 = (int64_t *)(value2 + 8);

    *destination1 = *destination1 + -1;

    if (*destination1 == 0) {

      Scaleform_Render_ContextImpl_Entry_destroyHelper((uint64_t)(value2));

    }

  }

  return argument2;

}
}   // namespace ns_Scaleform_GFx_StaticTextCharacter_CreateRenderNode

// @f4 0x1422ff400  Scaleform/gfx/GFx_StaticText.cpp:418
namespace ns_Scaleform_GFx_StaticTextCharacter_CreateTextHighlighter {
// src: PC_PDB_2019 0x1422ff400 (declaration types; members are read and written at byte offsets)

struct MemoryHeap
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void* Alloc(size_t size, const void* info);
};

struct MovieImpl
{
    virtual void v00(); virtual void GetMovieDef(); virtual void GetCurrentFrame(); virtual void HasLooped();
    virtual void GotoFrame(); virtual void GotoLabeledFrame(); virtual void SetPlayState(); virtual void GetPlayState();
    virtual void IsValid(); virtual void SetVisible(); virtual void GetVisible(); virtual void GetASTimerMs();
    virtual void SetViewport(); virtual void GetViewport(); virtual void SetViewScaleMode(); virtual void GetViewScaleMode();
    virtual void SetViewAlignment(); virtual void GetViewAlignment(); virtual void GetVisibleFrameRect(); virtual void GetSafeRect();
    virtual void SetSafeRect(); virtual void SetEdgeAAMode(); virtual void GetEdgeAAMode(); virtual void Restart();
    virtual void Advance(); virtual void Capture(); virtual void GetDisplayHandle(); virtual void SetCaptureThread();
    virtual void ShutdownRendering(); virtual void IsShutdownRenderingComplete(); virtual void SetPause(); virtual void IsPaused();
    virtual void SetBackgroundColor(); virtual void SetBackgroundAlpha(); virtual void GetBackgroundAlpha(); virtual void HandleEvent();
    virtual void GetMouseState(); virtual void NotifyMouseState(); virtual void HitTest(); virtual void GetUserData();
    virtual void SetUserData(); virtual void IsMovieFocused(); virtual void GetDirtyFlag(); virtual void SetMouseCursorCount();
    virtual void GetMouseCursorCount(); virtual void SetControllerCount(); virtual void GetControllerCount(); virtual void GetStats();
    virtual MemoryHeap* GetMovieHeap();
};

uint8_t* Scaleform_GFx_DisplayObjectBase_FindMovieImpl(uint8_t*);
uint8_t* Scaleform_Render_Text_Highlighter_ctor(uint8_t*);

struct StaticTextCharacter
{
    uint8_t pad0[0x170];
    uint8_t* pHighlight;
    uint8_t* CreateTextHighlighter();
};

uint8_t* StaticTextCharacter::CreateTextHighlighter()
{
    if (!pHighlight) {
        MemoryHeap* heap = ((MovieImpl*)Scaleform_GFx_DisplayObjectBase_FindMovieImpl((uint8_t*)this))->GetMovieHeap();
        uint8_t* mem = (uint8_t*)heap->Alloc(0x38, 0);
        uint8_t* p;
        if (mem) {
            Scaleform_Render_Text_Highlighter_ctor(mem);
            p = mem;
        } else {
            p = 0;
        }
        pHighlight = p;
    }
    return pHighlight;
}
}   // namespace ns_Scaleform_GFx_StaticTextCharacter_CreateTextHighlighter

// @f4 0x1422ff490  Scaleform/gfx/GFx_StaticText.cpp:232
namespace ns_Scaleform_GFx_StaticTextDef_DefPointTestLocal {
struct Arg1;
struct StaticTextDef;

struct Arg1
{
	float f0;
	float f4;
};

struct StaticTextDef
{
	char pad00[0x20];
	float TextRect_x1;
	float TextRect_y1;
	float TextRect_x2;
	float TextRect_y2;
};

unsigned char Scaleform_GFx_StaticTextDef_DefPointTestLocal(StaticTextDef* apThis, Arg1* pt)
{
	float v0 = pt->f0;
	if (apThis->TextRect_x2 >= v0)
	{
	if (v0 >= apThis->TextRect_x1)
	{
	float f2c2 = apThis->TextRect_y2;
	float v2 = pt->f4;
	if (f2c2 >= v2)
	{
	if (v2 >= apThis->TextRect_y1)
	{
	return 1;
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_Scaleform_GFx_StaticTextDef_DefPointTestLocal

// @f4 0x1422ff4c0  Scaleform/kernel/sf_allocator.h:359
// Does nothing (an empty override or callback).
void Scaleform_ConstructorMov_Scaleform_GFx_StaticTextRecord_Destruct()
{
}

// @f4 0x1422ff4d0  Scaleform/kernel/sf_allocator.h:359
namespace ns_Scaleform_ConstructorMov_Destruct_StaticTextSnapshotData {
struct Scaleform_ConstructorMov_Destruct_StaticTextSnapshotData_Object;
void Scaleform_RefCountNTSImpl_Release(Scaleform_ConstructorMov_Destruct_StaticTextSnapshotData_Object* object); // releases a reference

// Reasoned: a smart pointer's release (destructor).
struct CharRef
{
    Scaleform_ConstructorMov_Destruct_StaticTextSnapshotData_Object* object;
    void Scaleform_ConstructorMov_Destruct_StaticTextSnapshotData();
};

void CharRef::Scaleform_ConstructorMov_Destruct_StaticTextSnapshotData()
{
    if (object)
        Scaleform_RefCountNTSImpl_Release(object);
}
}   // namespace ns_Scaleform_ConstructorMov_Destruct_StaticTextSnapshotData

// @f4 0x1422ff4e0  Scaleform/kernel/sf_allocator.h:359
// Does nothing (an empty override or callback).
void Scaleform_ConstructorMov_Destruct_StaticTextRecord()
{
}

// @f4 0x1422ff4f0  Scaleform/kernel/sf_allocator.h:365
// Does nothing (an empty override or callback).
void Scaleform_ConstructorMov_Scaleform_GFx_StaticTextRecord_DestructArray()
{
}

// @f4 0x1422ff500  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_StaticTextSnapshotData {
class StaticTextCharacter
{
public:
    void Scaleform_RefCountNTSImpl_Release();       // Release
};

// A 16-byte element holding a counted reference.
struct CharRef
{
    ~CharRef()
    {
        if (object)
            object->Scaleform_RefCountNTSImpl_Release();
    }

    StaticTextCharacter* object;
    void* extra;
};

// Destroys count elements, last first (Scaleform DestructArray).
void Scaleform_ConstructorMov_DestructArray_StaticTextSnapshotData(CharRef* p, size_t count)
{
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p)
        p->~CharRef();
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_StaticTextSnapshotData

// @f4 0x1422ff560  Scaleform/gfx/GFx_StaticText.cpp:671
namespace ns_Scaleform_GFx_StaticTextSnapshotData_FindTextA {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_StaticText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422ff560
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
namespace UTF8Util
{
    UInt32   __stdcall DecodeNextChar_Advance0(const char** putf8Buffer);
    inline UInt32 DecodeNextChar(const char** putf8Buffer)
    {
        UInt32 ch = DecodeNextChar_Advance0(putf8Buffer);
        if (ch == 0)
            (*putf8Buffer)--;
        return ch;
    }
}
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
class RefCountWeakSupportImpl : public RefCountNTSImpl
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
inline int __cdecl SFtoupper(int c)
{
    return (c >= 'a' && c <= 'z') ? c - 'a' + 'A' : c;
}
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
        UPInt   Size;
        SInt32 RefCount;
        char    Data[1];
    };
    enum HeapType
    {
        HT_Global   = 0,
        HT_Local    = 1,
        HT_Dynamic  = 2,
        HT_Mask     = 3
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc*   GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    const char* ToCStr() const          { return GetData()->Data; }
};
class StringLH : public String
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
}
namespace Scaleform { namespace GFx {
struct ASStringNodeHolder
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform {
namespace GFx {
class CharacterDef : public Resource
{
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C> class DisplayHandle;
}
    using ContextImpl::Context;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class Entry
{
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
};
}}}
namespace Scaleform { namespace Render {
enum ImageTarget
{
    ImageTarget_Any       = 0,
    ImageTarget_X360      = 0x2000,
    ImageTarget_PS3       = 0x3000,
    ImageTarget_Wii       = 0x4000,
    ImageTarget_3DS       = 0x5000,
    ImageTarget_PSVita    = 0x6000,
    ImageTarget_WiiU      = 0x7000,
    ImageTarget_Adreno    = 0x8000,
    ImageTarget_DX11      = 0x9000,
    ImageTarget_Orbis     = 0xA000,
    ImageTarget_Mask      = 0xF000
};
enum ImageStorage
{
    ImageStorage_Linear   = 0,
    ImageStorage_Swizzle  = 0x10000,
    ImageStorage_Tile     = 0x20000,
    ImageStorage_Mask     = 0x30000
};
}}
namespace Scaleform { namespace Render {
class StateData
{
};
class State : public StateData
{
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
}}
namespace Scaleform { namespace Render {
class MeshProvider
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Render;
}}
namespace Scaleform {
namespace GFx {
class StateBag : public FileTypeConstants
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace GFx {
class StaticTextSnapshotData : public NewOverrideBase<StatMV_Text_Mem>
{
public:
    int             FindTextA(UPInt start, const char* query, bool bcaseSensitive) const;
private:
    struct CharRef
    {
    };
    ArrayLH<CharRef>       StaticTextCharRefs;
    StringLH               SnapshotString;
};
}}
namespace Scaleform {
namespace GFx {
int   StaticTextSnapshotData::FindTextA(UPInt start, const char* query, bool bcaseSensitive) const
{
    int startidx = (int)start;
    UInt32 chr;
    UInt32 first = UTF8Util::DecodeNextChar(&query);
    const char* string = SnapshotString.ToCStr();
    for(int i = 0;
        (chr = UTF8Util::DecodeNextChar(&string)) != 0;
        i++)
    {
        if (i >= startidx &&
            (( (bcaseSensitive && chr == first)) || (!bcaseSensitive && SFtoupper(chr) == SFtoupper(first))))
        {
            const char* s1 = string;
            const char* s2 = query;
            UInt32 c1, c2 = 0;
            int  skipCount;
            for(;;)
            {
                skipCount = -1;
                c2 = UTF8Util::DecodeNextChar(&s2);
                do
                {
                    c1 = UTF8Util::DecodeNextChar(&s1);
                    ++skipCount;
                }
                while (c1 == '\n');
                if (c1 == 0 || c2 == 0) break;
                if (bcaseSensitive)
                {
                    if (c1 != c2)
                        break;
                }
                else
                {
                    if (SFtoupper(c1) != SFtoupper(c2))
                        break;
                }
            }
            if (c2 == 0)
            {
                return i;
            }
            if (c1 == 0)
            {
                return -1;
            }
            i -= skipCount;
        }
        else if (chr == '\n')
            --i;
    }
    return -1;
}
}}
}   // namespace ns_Scaleform_GFx_StaticTextSnapshotData_FindTextA

// @f4 0x1422ff890  Scaleform/gfx/GFx_TextFieldDef.h:237
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword20To0And24To4And28To8And2CToC(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[8];
    dest[1] = src[9];
    dest[2] = src[10];
    dest[3] = src[11];
    return dest;
}

// @f4 0x1422ff8b0  Scaleform/kernel/sf_array.h:100
struct ObjectWithPointer10 {
  void *unk00;
  void *unk08;
  void *pointer10;
};

void *Scaleform_ArrayDataBase_GetCapacity_StaticTextRecord_258(ObjectWithPointer10 *object) { return object->pointer10; }

// @f4 0x1422ff8c0  Scaleform/kernel/sf_array.h:100
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* Scaleform_ArrayDataBase_GetCapacity_StaticTextSnapshotData(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}

// @f4 0x1422ff8d0  Scaleform/kernel/sf_array.h:100
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* Scaleform_ArrayDataBase_GetCapacity_GlyphEntry(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}

// @f4 0x1422ff8e0  Scaleform/gfx/GFx_StaticText.cpp:582
namespace ns_Scaleform_GFx_StaticTextSnapshotData_GetCharCount {
struct CharRef {
    uint64_t key;
    uint64_t CharCount;
};

struct StaticTextSnapshotData {
    CharRef* data;
    uint64_t size;
    uint64_t GetCharCount();
};

uint64_t StaticTextSnapshotData::GetCharCount()
{
    uint64_t total = 0;
    for (uint64_t i = 0; i < size; i++)
    {
        total += data[i].CharCount;
    }
    return total;
}
}   // namespace ns_Scaleform_GFx_StaticTextSnapshotData_GetCharCount

// @f4 0x1422ff970  Scaleform/gfx/GFx_StaticText.h:112
namespace ns_Scaleform_GFx_StaticTextCharacter_GetCharacterDef {
struct StaticTextCharacter {
    char m_pad_0x0[0x90];
    void* m_value;
};

void* Scaleform_GFx_StaticTextCharacter_GetCharacterDef(StaticTextCharacter* self) { return self->m_value; }
}   // namespace ns_Scaleform_GFx_StaticTextCharacter_GetCharacterDef

// @f4 0x1422ff980  Scaleform/gfx/GFx_StaticText.cpp:68
struct Scaleform_GFx_StaticTextRecord_GetCumulativeAdvance_Struct {
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" float Scaleform_GFx_StaticTextRecord_GetCumulativeAdvance(Scaleform_GFx_StaticTextRecord_GetCumulativeAdvance_Struct* self)
{
    uint64_t count = self->unk08;
    float sum = 0.0f;
    if (count != 0) {
        uint8_t* ptr = reinterpret_cast<uint8_t*>(self->unk00);
        do {
            sum += *reinterpret_cast<float*>(ptr + 4);
            ptr += 8;
        } while (--count != 0);
    }
    return sum;
}

// @f4 0x1422ff9b0  Scaleform/gfx/GFx_StaticText.h:64
// Returns its argument unchanged.
void* Scaleform_GFx_StaticTextCharacter_HighlightDesc_GetManager(void* object)
{
    return object;
}

// @f4 0x1422ff9c0  Scaleform/gfx/GFx_StaticText.cpp:433
namespace ns_Scaleform_GFx_StaticTextCharacter_GetMatrix {
struct StaticTextCharacter { char m_pad[1]; };
StaticTextCharacter* Scaleform_GFx_StaticTextCharacter_GetMatrix(StaticTextCharacter* self) { return (StaticTextCharacter*)((char*)self + 0xa0); }
}   // namespace ns_Scaleform_GFx_StaticTextCharacter_GetMatrix

// @f4 0x1422ffa30  Scaleform/gfx/GFx_TextFieldDef.h:244
// Returns the fixed value 0x8200; what the value means is not known yet.
int Scaleform_GFx_StaticTextDef_GetResourceTypeCode()
{
    return 0x8200;
}

// @f4 0x1422ffa40  Scaleform/render/Render_Matrix2x4.h:996
// Reasoned: the angle of a direction from its x (0x00) and y (0x10) components.
struct Scaleform_Render_Matrix2x4_float_GetRotation_Matrix
{
    float Scaleform_Render_Matrix2x4_float_GetRotation() const;

    float x;      // 0x00
    float unk04[3];
    float y;      // 0x10
};

float Scaleform_Render_Matrix2x4_float_GetRotation_Matrix::Scaleform_Render_Matrix2x4_float_GetRotation() const
{
    return atan2f(y, x);
}

// @f4 0x1422ffa50  Scaleform/gfx/GFx_StaticText.cpp:614
namespace ns_Scaleform_GFx_StaticTextSnapshotData_GetSelectedText {
// src: PC_PDB_2019 0x1422ffa50 (function name, class names)
// src: PDB 1.10.155 (member, parameter and local names, layouts, base classes, template arguments, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (members, GetData, ToCStr)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String();
        void AppendChar(unsigned long ch);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)3); }
        const char* ToCStr() const { return GetData()->Data; }

        unsigned __int64 HeapTypeBits;
    };

    class StringLH : public String
    {
    };

    namespace UTF8Util
    {
        unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);

        // src: PDB 1.10.155 (function name, parameter name)
        inline unsigned long DecodeNextChar(const char** putf8Buffer)
        {
            unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
            if (ch == 0)
            {
                --*putf8Buffer;
            }
            return ch;
        }
    }

    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id> struct AllocatorLH;

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        const T& operator[](unsigned __int64 index) const { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id, class Sizing>
    class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members)
            struct HighlightDesc
            {
                unsigned __int64 StartPos;
                unsigned __int64 Length;
                uint8_t unknown010[0x30];
            };

            // src: PDB 1.10.155 (size, operator*, operator++, IsFinished)
            class HighlighterRangeIterator
            {
            public:
                HighlightDesc operator*();
                void operator++(int);
                bool IsFinished() const;

                uint8_t unknown000[0x60];
            };

            class Highlighter
            {
            public:
                HighlighterRangeIterator GetRangeIterator(unsigned __int64 startPos = 0,
                                                          unsigned int flags = ~0u) const;
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, GetTextHighlighter, GetManager)
        class StaticTextCharacter
        {
        public:
            struct HighlightDesc
            {
                Render::Text::Highlighter& GetManager() { return HighlightManager; }

                Render::Text::Highlighter HighlightManager;
            };

            HighlightDesc* GetTextHighlighter() { return pHighlight; }

            uint8_t unknown000[0x170];
            HighlightDesc* pHighlight;
        };

        // src: PDB 1.10.155 (members)
        class StaticTextSnapshotData
        {
        public:
            struct CharRef
            {
                Ptr<StaticTextCharacter> pChar;
                unsigned __int64 CharCount;
            };

            String GetSelectedText(bool binclNewLines) const;

            ArrayLH<CharRef, 2, ArrayDefaultPolicy> StaticTextCharRefs;
            StringLH SnapshotString;
        };

        String StaticTextSnapshotData::GetSelectedText(bool binclNewLines) const
        {
            String result;
            unsigned __int64 base = 0;
            unsigned __int64 done = 0;
            const char* pchar = SnapshotString.ToCStr();
            for (unsigned __int64 i = 0; i < StaticTextCharRefs.GetSize(); ++i)
            {
                StaticTextCharacter::HighlightDesc* highlight = StaticTextCharRefs[i].pChar->GetTextHighlighter();
                if (!highlight)
                {
                    continue;
                }

                Render::Text::HighlighterRangeIterator ranges = highlight->GetManager().GetRangeIterator();
                for (; !ranges.IsFinished(); ranges++)
                {
                    Render::Text::HighlightDesc desc = *ranges;
                    desc.StartPos += base;
                    unsigned __int64& first = desc.StartPos;
                    unsigned __int64 last = first + desc.Length;
                    if (last <= done)
                    {
                        continue;
                    }

                    while (done < first)
                    {
                        unsigned long ch = UTF8Util::DecodeNextChar(&pchar);
                        if (ch == '\n')
                        {
                            --done;
                        }
                        ++done;
                    }

                    for (unsigned __int64 index = done; index < last; ++index)
                    {
                        unsigned long ch;
                        do
                        {
                            ch = UTF8Util::DecodeNextChar(&pchar);
                            if (binclNewLines && ch == '\n')
                            {
                                result.AppendChar(ch);
                            }
                        } while (ch == '\n');
                        result.AppendChar(ch);
                    }
                    done = last;
                }
                base += StaticTextCharRefs[i].CharCount;
            }
            return result;
        }
    }
}
}   // namespace ns_Scaleform_GFx_StaticTextSnapshotData_GetSelectedText

// @f4 0x1422ffc60  Scaleform/gfx/GFx_StaticText.cpp:592
// Forward declarations for Scaleform types

struct GString // src: PDB 1.10.155
{
};

struct GFxStaticTextSnapshotData // src: PDB 1.10.155
{
  char pad_0x0[0x18];
  unsigned __int64 field_18; // offset 0x18
};

extern "C" {
  void Scaleform_String_ctor_SF_String_2(GString* result); // String::String // src: PDB 1.10.155
  void Scaleform_String_AppendChar(GString* str, unsigned int ch); // String::AppendChar // src: PDB 1.10.155
  unsigned int Scaleform_UTF8Util_DecodeNextChar_Advance0(const char** pchar); // UTF8Util::DecodeNextChar_Advance0 // src: PDB 1.10.155
}

GString* Scaleform_GFx_StaticTextSnapshotData_GetSubString(GFxStaticTextSnapshotData* pThis, GString* result, unsigned __int64 start, unsigned __int64 end, bool inclNewLines)
{
  Scaleform_String_ctor_SF_String_2(result);
  const char* pchar = (const char*)((pThis->field_18 & 0xFFFFFFFFFFFFFFFCULL) + 12);
  if (start < end)
  {
    do
    {
      unsigned int ch = Scaleform_UTF8Util_DecodeNextChar_Advance0(&pchar);
      if (ch == 0)
        break;
      if (ch != 0xa)
      {
        Scaleform_String_AppendChar(result, ch);
        ++start;
      }
      else if (inclNewLines)
      {
        Scaleform_String_AppendChar(result, 0xa);
      }
    }
    while (start < end);
  }
  return result;
}

// @f4 0x1422ffd10  Scaleform/gfx/GFx_StaticText.h:136
namespace ns_Scaleform_GFx_StaticTextCharacter_GetTopMostMouseEntity {
// A lookup request: result slot, an opaque handle and a one-byte filter flag.
struct TopMostDescr {
    void*   pResult;                 // +0x00
    uint8_t pad0[0x10 - 0x08];
    void*   pIgnoreMC;                 // +0x10
    uint8_t pad1[0x24 - 0x18];
    uint8_t TestAll;                 // +0x24
};

struct StaticTextCharacter {
    uint8_t pad[0x90];
    void*   source;                 // +0x90
};

extern "C" void* Scaleform_GFx_DisplayObjectBase_GetTopMostMouseEntityDef(void* a1, void* a2, void* a3, uint8_t a4, void* a5);

uint32_t Scaleform_GFx_StaticTextCharacter_GetTopMostMouseEntity(StaticTextCharacter* self, void* pt, TopMostDescr* pdescr)
{
    void* found = Scaleform_GFx_DisplayObjectBase_GetTopMostMouseEntityDef(self, self->source, pt, pdescr->TestAll, pdescr->pIgnoreMC);
    pdescr->pResult = found;
    return found ? 1 : 2;
}
}   // namespace ns_Scaleform_GFx_StaticTextCharacter_GetTopMostMouseEntity

// @f4 0x1422ffd50  Scaleform/gfx/GFx_StaticText.h:88
// Returns the fixed value 0x5; what the value means is not known yet.
int Scaleform_GFx_StaticTextCharacter_GetType()
{
    return 0x5;
}

// @f4 0x1422ffd60  Scaleform/gfx/GFx_TextFieldDef.h:225
// Returns the fixed value 0x5; what the value means is not known yet.
int Scaleform_GFx_StaticTextDef_GetType()
{
    return 0x5;
}

// @f4 0x1422ffd70  Scaleform/gfx/GFx_TextFieldDef.h:233
namespace ns_Scaleform_GFx_StaticTextDef_HasInstances {
struct StaticTextDef
{
    uint32_t Scaleform_GFx_StaticTextDef_HasInstances() const;

    uint8_t unk00[0x68];
    uint8_t unkBits : 1; // 0x68
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t StaticTextDef::Scaleform_GFx_StaticTextDef_HasInstances() const
{
    return flag;
}
}   // namespace ns_Scaleform_GFx_StaticTextDef_HasInstances

// @f4 0x1422ffd80  Scaleform/render/Render_Font.h:313
struct Font
{
    uint32_t Scaleform_Render_Font_HasLayout() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 13; // 0x1C
    uint32_t flag : 1;    // bit 13
};

// Returns flag bit 13.
uint32_t Font::Scaleform_Render_Font_HasLayout() const
{
    return flag;
}

// @f4 0x142300380  Scaleform/gfx/GFx_StaticText.h:130
class DispatchInterface_14 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint64_t, uint8_t, uint64_t) = 0;
};

uint64_t Scaleform_GFx_StaticTextCharacter_PointTestLocal(uint64_t self, uint64_t pt, uint64_t hitTestMask)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x90);
    return reinterpret_cast<DispatchInterface_14*>(value1)->Invoke(pt, (static_cast<uint8_t>(hitTestMask) & 1), self);
}

// @f4 0x1423003a0  Scaleform/render/render_math2d.h:347
// Projects the point (x, y) onto the segment from (x1, y1) to (x2, y2),
// returning the normalized position along the segment. // src: PDB 1.10.155 (Scaleform::Render::Math2D::PointToSegmentPos)
float PointToSegmentPos(float x1, float y1, float x2, float y2, float x, float y)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    if (dx != 0.0f || dy != 0.0f)
        return ((x - x1) * dx + (y - y1) * dy) / (dy * dy + dx * dx);
    return 0.0f;
}

// @f4 0x142300400  Scaleform/kernel/sf_array.h:503
void Scaleform_ArrayData_PushBack_StaticTextRecord();

void Scaleform_ArrayBase_PushBack_StaticTextRecord(void)
{
    Scaleform_ArrayData_PushBack_StaticTextRecord();
    return;
}

// @f4 0x142300410  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_StaticTextSnapshotData {
struct StaticTextCharacter
{
    uint8_t unknown000[8];
    uint32_t RefCount;
};

struct CharRef
{
    StaticTextCharacter* object;
    uint64_t value;
};

struct Container
{
    CharRef* elements;
    uint64_t size;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_StaticTextSnapshotData(Container* container, Container* other, uint64_t newSize);

void Scaleform_ArrayBase_PushBack_StaticTextSnapshotData(Container* container, CharRef* val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_StaticTextSnapshotData(container, container, container->size + 1);
    CharRef* slot = &container->elements[container->size - 1];
    if (slot != NULL)
    {
        StaticTextCharacter* counted = val->object;
        if (counted != NULL)
            ++counted->RefCount;
        slot->object = val->object;
        slot->value = val->value;
    }
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_StaticTextSnapshotData

// @f4 0x142300470  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_StaticTextRecord {
void Scaleform_ArrayDataBase_Reserve_StaticTextRecord_258(void* obj, void* array, uint64_t newCapacity);

struct GrowableArray {
    void** data;        // +0x00
    uint64_t count;     // +0x08
    uint64_t capacity;  // +0x10
};

static inline void Resize(GrowableArray* array, uint64_t newCount)
{
    if (newCount < array->count) {
        if (newCount < (array->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_StaticTextRecord_258(array, array, newCount);
        }
    } else if (newCount > array->capacity) {
        Scaleform_ArrayDataBase_Reserve_StaticTextRecord_258(array, array, newCount + (newCount >> 2));
    }
    array->count = newCount;
}

void Scaleform_ArrayData_PushBack_StaticTextRecord(GrowableArray* array, void** val)
{
    Resize(array, array->count + 1);
    void** slot = &array->data[array->count - 1];
    if (slot != 0) {
        *slot = *val;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_StaticTextRecord

// @f4 0x1423004f0  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_StaticTextSnapshotData {
struct StaticTextCharacter
{
    uint8_t unknown000[8];
    uint32_t count;
};

struct CharRef
{
    StaticTextCharacter* object;
    uint64_t value;
};

struct Container
{
    CharRef* elements;
    uint64_t size;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_StaticTextSnapshotData(Container* container, Container* other, uint64_t newSize);

void Scaleform_ArrayData_PushBack_StaticTextSnapshotData(Container* container, CharRef* val)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_StaticTextSnapshotData(container, container, container->size + 1);
    CharRef* slot = &container->elements[container->size - 1];
    if (slot != NULL)
    {
        StaticTextCharacter* counted = val->object;
        if (counted != NULL)
            ++counted->count;
        slot->object = val->object;
        slot->value = val->value;
    }
}
}   // namespace ns_Scaleform_ArrayData_PushBack_StaticTextSnapshotData

// @f4 0x142300a90  Scaleform/gfx/GFx_StaticText.cpp:57
namespace ns_Scaleform_GFx_StaticTextRecord_Read {
struct GlyphEntry {
    int value;
    float weight;
};

struct StaticTextRecord {
    GlyphEntry* entries;
    void Read(void* source, int count, int index, int extra);
};

void Scaleform_ArrayData_Resize_GlyphEntry(StaticTextRecord* container, int64_t count);
int Scaleform_GFx_Stream_ReadUInt(void* source, int index);
int Scaleform_GFx_Stream_ReadSInt(void* source, int index);

void StaticTextRecord::Read(void* in, int glyphCount, int glyphBits, int advanceBits)
{
    Scaleform_ArrayData_Resize_GlyphEntry(this, glyphCount);

    for (int64_t i = 0; i < glyphCount; ++i)
    {
        GlyphEntry* entries = this->entries;
        entries[i].value = Scaleform_GFx_Stream_ReadUInt(in, glyphBits);

        entries = this->entries;
        entries[i].weight = (float)Scaleform_GFx_Stream_ReadSInt(in, advanceBits);
    }
}
}   // namespace ns_Scaleform_GFx_StaticTextRecord_Read

// @f4 0x142300ca0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_StaticTextRecord_258 {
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
class StaticTextRecord;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142300ca0
template <>
void ArrayDataBase<Scaleform::GFx::StaticTextRecord*, AllocatorLH<Scaleform::GFx::StaticTextRecord*, 258>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::StaticTextRecord*, 258> Allocator;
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
            Data = (Scaleform::GFx::StaticTextRecord**)Allocator::Realloc(Data, sizeof(Scaleform::GFx::StaticTextRecord*) * newCapacity);
        } else {
            Data = (Scaleform::GFx::StaticTextRecord**)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::StaticTextRecord*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_StaticTextRecord_258

// @f4 0x142300d40  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_StaticTextSnapshotData {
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
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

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
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
class StaticTextCharacter;

class StaticTextSnapshotData
{
public:
    struct CharRef
    {
        Scaleform::Ptr<Scaleform::GFx::StaticTextCharacter> pChar;
        unsigned __int64 CharCount;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x142300d40
template <>
void ArrayDataBase<Scaleform::GFx::StaticTextSnapshotData::CharRef, AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::StaticTextSnapshotData::CharRef, 2> Allocator;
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
            Data = (Scaleform::GFx::StaticTextSnapshotData::CharRef*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::StaticTextSnapshotData::CharRef) * newCapacity);
        } else {
            Data = (Scaleform::GFx::StaticTextSnapshotData::CharRef*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::StaticTextSnapshotData::CharRef) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_StaticTextSnapshotData

// @f4 0x142300de0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_GlyphEntry {
// Scaleform::ArrayDataBase<Scaleform::GFx::StaticTextRecord::GlyphEntry,
//     Scaleform::AllocatorLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258>,
//     Scaleform::ArrayDefaultPolicy>::Reserve  // src: PDB 1.10.155
//
// Grows or shrinks the glyph buffer to exactly newCapacity elements (rounded up
// to the policy granularity), reusing the block when it can be reallocated.

namespace Scaleform
{
	// Allocator debug tag stored with every allocation (release build: StatId only).
	struct AllocInfo
	{
		AllocInfo(unsigned a_statId, const char*, unsigned) : statId(a_statId) {}

		unsigned statId;  // 00
	};

	// Global Scaleform memory heap; the virtual slots below are the ones Reserve uses.
	class MemoryHeap
	{
	public:
		virtual void Unk00();
		virtual void Unk01();
		virtual void Unk02();
		virtual void Unk03();
		virtual void Unk04();
		virtual void Unk05();
		virtual void Unk06();
		virtual void Unk07();
		virtual void Unk08();
		virtual void Unk09();
		virtual void Unk0A();
		virtual void* Realloc(void* a_old, size_t a_newSize);  // 58
		virtual void Free(void* a_memory);  // 60
		virtual void Unk0D();
		virtual void* AllocAutoHeap(const void* a_heapAddr, size_t a_size, const AllocInfo* a_info);  // 70
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;  // Scaleform::Memory::pGlobalHeap

struct Memory
{
	static void* AllocAutoHeap(const void* a_heapAddr, size_t a_size, const Scaleform::AllocInfo& a_info)
	{
		return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(a_heapAddr, a_size, &a_info);
	}
	static void* Realloc(void* a_old, size_t a_size) { return Scaleform_Memory_pGlobalHeap->Realloc(a_old, a_size); }
	static void Free(void* a_memory) { Scaleform_Memory_pGlobalHeap->Free(a_memory); }
};

// AllocatorLH<GlyphEntry, 258>: allocates from the global heap and tags the block
// with stat id 258 (0x102).
struct HeapAllocator
{
	static bool IsMovable() { return true; }
	static void* Alloc(const void* a_heapAddr, size_t a_size, const char*, unsigned)
	{
		return Memory::AllocAutoHeap(a_heapAddr, a_size, Scaleform::AllocInfo(0x102, 0, 0));
	}
	static void* Realloc(void* a_old, size_t a_size, const char*, unsigned)
	{
		return Memory::Realloc(a_old, a_size);
	}
	static void Free(void* a_memory) { Memory::Free(a_memory); }
};

// ArrayDefaultPolicy: shrinking is allowed, minimum capacity is zero, granularity 4.
struct ArrayDefaultPolicy
{
	size_t capacity;  // 0
	bool NeverShrinking() const { return false; }
	size_t GetMinCapacity() const { return 0; }
	size_t GetGranularity() const { return 4; }
	void SetCapacity(size_t c) { capacity = c; }
};

struct PointerArrayData
{
	void** data;                // 00
	size_t size;                // 08
	ArrayDefaultPolicy policy;  // 10
};

void Scaleform_ArrayDataBase_Reserve_GlyphEntry(PointerArrayData* a_self, const void* pheapAddr, size_t newCapacity)
{
	if (a_self->policy.NeverShrinking() && newCapacity < a_self->policy.capacity)
		return;
	if (newCapacity < a_self->policy.GetMinCapacity())
		newCapacity = a_self->policy.GetMinCapacity();

	if (newCapacity == 0)
	{
		if (a_self->data)
		{
			HeapAllocator::Free(a_self->data);
			a_self->data = 0;
		}
		a_self->policy.SetCapacity(0);
	}
	else
	{
		size_t gran = a_self->policy.GetGranularity();
		newCapacity = (newCapacity + gran - 1) / gran * gran;
		if (a_self->data)
		{
			if (HeapAllocator::IsMovable())
			{
				a_self->data = static_cast<void**>(HeapAllocator::Realloc(a_self->data, sizeof(void*) * newCapacity, 0, 0));
			}
			else
			{
				// Non-movable allocators allocate a new block, copy the live elements, free the old.
				void** newData = static_cast<void**>(HeapAllocator::Alloc(pheapAddr, sizeof(void*) * newCapacity, 0, 0));
				size_t i, s;
				s = (a_self->size < newCapacity) ? a_self->size : newCapacity;
				for (i = 0; i < s; ++i)
					newData[i] = a_self->data[i];
				HeapAllocator::Free(a_self->data);
				a_self->data = newData;
			}
		}
		else
		{
			a_self->data = static_cast<void**>(HeapAllocator::Alloc(pheapAddr, sizeof(void*) * newCapacity, 0, 0));
		}
		a_self->policy.SetCapacity(newCapacity);
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GlyphEntry

// @f4 0x142300e90  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_StaticTextRecord_258 {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint64_t unknown010;
};

void Scaleform_ArrayDataBase_Reserve_StaticTextRecord_258(Object* object, Object* owner, uint64_t count);

void Scaleform_ArrayData_Resize_StaticTextRecord_258(Object* object, uint64_t newSize)
{
    if (newSize < object->unknown008)
    {
        if (newSize < object->unknown010 / 2)
        {
            Scaleform_ArrayDataBase_Reserve_StaticTextRecord_258(object, object, newSize);
            object->unknown008 = newSize;
            return;
        }
    }
    else if (newSize > object->unknown010)
    {
        Scaleform_ArrayDataBase_Reserve_StaticTextRecord_258(object, object, newSize + newSize / 4);
        object->unknown008 = newSize;
        return;
    }
    object->unknown008 = newSize;
}
}   // namespace ns_Scaleform_ArrayData_Resize_StaticTextRecord_258

// @f4 0x142300f10  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_GlyphEntry {
namespace Scaleform {

typedef size_t UPInt;

template <class T>
inline T* Construct(void* p) { return ::new(p) T(); }

template <class T, int SID>
struct AllocatorLH {
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct<T>(pdata);
    }
};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
};

namespace GFx {

    class StaticTextRecord {
    public:
        // One glyph of a static text record: the glyph index and the advance to the next one.
        class GlyphEntry {
        public:
            GlyphEntry() : Index(~0u), Advance(0.0f) {}

            unsigned Index;
            float Advance;
        };
    };

}

// src: PC_PDB_2019 0x142300f10
template void ArrayData<GFx::StaticTextRecord::GlyphEntry, AllocatorLH<GFx::StaticTextRecord::GlyphEntry, 258>, ArrayDefaultPolicy>::Resize(UPInt);

}
}   // namespace ns_Scaleform_ArrayData_Resize_GlyphEntry

// @f4 0x142300fa0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_StaticTextRecord_258 {
// Sets the element count of a growable buffer, reallocating when it outgrows or shrinks well below its capacity.
struct GrowBuffer
{
    void* data;
    unsigned long long size;
    unsigned long long capacity;
};

void Scaleform_ArrayDataBase_Reserve_StaticTextRecord_258(GrowBuffer* buffer, void* context, unsigned long long newCapacity);

void Scaleform_ArrayDataBase_ResizeNoConstruct_StaticTextRecord(GrowBuffer* buffer, void* pheapAddr, unsigned long long newSize)
{
    if (newSize < buffer->size) {
        if (newSize < (buffer->capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_StaticTextRecord_258(buffer, pheapAddr, newSize);
        }
    } else if (newSize > buffer->capacity) {
        Scaleform_ArrayDataBase_Reserve_StaticTextRecord_258(buffer, pheapAddr, newSize + (newSize >> 2));
    }
    buffer->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_StaticTextRecord_258

// @f4 0x142301000  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_StaticTextSnapshotData {
struct ScaleformResource;
struct MemoryHeap;

struct CharRef
{
    ScaleformResource* resource;
    void* context;
};

void Scaleform_RefCountNTSImpl_Release(ScaleformResource* resource);

inline void ReleaseEntries(CharRef* entries, size_t first, size_t count)
{
    uintptr_t address = reinterpret_cast<uintptr_t>(entries + first + count) - sizeof(CharRef);
    while (count)
    {
        const CharRef& entry = *reinterpret_cast<const CharRef*>(address);
        if (entry.resource)
            Scaleform_RefCountNTSImpl_Release(entry.resource);
        address -= sizeof(CharRef);
        --count;
    }
}

struct ResourceArray
{
    CharRef* entries;
    size_t size;
    size_t capacity;

    void Scaleform_ArrayDataBase_ResizeNoConstruct_StaticTextSnapshotData(MemoryHeap* heap, size_t requested);
};

void Scaleform_ArrayDataBase_Reserve_StaticTextSnapshotData(ResourceArray* array, MemoryHeap* heap, size_t capacity);

void ResourceArray::Scaleform_ArrayDataBase_ResizeNoConstruct_StaticTextSnapshotData(MemoryHeap* pheapAddr, size_t newSize)
{
    if (newSize < size)
    {
        ReleaseEntries(entries, newSize, size - newSize);
        if (newSize < capacity / 2)
            Scaleform_ArrayDataBase_Reserve_StaticTextSnapshotData(this, pheapAddr, newSize);
    }
    else if (newSize > capacity)
    {
        Scaleform_ArrayDataBase_Reserve_StaticTextSnapshotData(this, pheapAddr, newSize + newSize / 4);
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_StaticTextSnapshotData

// @f4 0x1423010c0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GlyphEntry {
struct GFxArrayData;
void Scaleform_ArrayDataBase_Reserve_GlyphEntry(GFxArrayData* array, const void* heapAddr, uint64_t capacity);

struct GFxArrayData {
    void* data;
    uint64_t size;
    uint64_t capacity;

    void ResizeNoConstruct(const void* heapAddr, uint64_t newSize);
};

// src: reasoned name (grows or shrinks the reserved block, then sets the element count)
void GFxArrayData::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
{
    if (newSize < size) {
        if (newSize < (capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_GlyphEntry(this, pheapAddr, newSize);
    } else if (newSize > capacity) {
        Scaleform_ArrayDataBase_Reserve_GlyphEntry(this, pheapAddr, newSize + (newSize >> 2));
    }
    size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GlyphEntry

// @f4 0x142301400  Scaleform/gfx/GFx_StaticText.cpp:806
// permuter: matched under flags: /O2 /GS /MD /GR

extern void Scaleform_Render_Text_Highlighter_SetSelectColor(uint64_t, uint64_t);

void Scaleform_GFx_StaticTextSnapshotData_SetSelectColor(int64_t *self,uint32_t *color)
{
  int64_t value1;
  int64_t value3;
  uint64_t index;

  index = 0;
  *(uint32_t *)(self + 4) = *color;
  if ((uint64_t)self[1] > 0) {
    value3 = 0;
    do {
      int64_t * __restrict ptr = (int64_t *)(*self + value3);
      value1 = *(int64_t *)(*ptr + 0x170);
      if (value1 != 0) {
        Scaleform_Render_Text_Highlighter_SetSelectColor((uint64_t)(value1), (uint64_t)(self + 4));
      }
      index = index + 1;
      value3 = 0x10 + value3;
    } while (index < (uint64_t)self[1]);
  }
  return;
}

// @f4 0x142301470  Scaleform/gfx/GFx_StaticText.cpp:763
namespace ns_Scaleform_GFx_StaticTextSnapshotData_SetSelected {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_StaticText.cpp, StaticTextSnapshotData::SetSelected
// src: PC_PDB_2019 0x142301470

namespace Scaleform {

typedef size_t         UPInt;
typedef unsigned int   UInt32;
typedef unsigned char  UByte;

class Color {
public:
    UInt32 Raw;
    Color() {}
    Color(UInt32 c) { Raw = c; }
    Color(const Color& c) { Raw = c.Raw; }
    Color& operator=(const Color& c) { Raw = c.Raw; return *this; }
};

template<class T> class Ptr {
public:
    T* pObject;
    T* operator->() const { return pObject; }
};

template<class T> inline T Min(T a, T b) { return (a < b) ? a : b; }

template<class T> class ArrayLH {
public:
    T*   Data;
    UPInt Size;
    UPInt Capacity;
    UPInt GetSize() const { return Size; }
    const T& operator[](UPInt index) const { return Data[index]; }
};

namespace Render { namespace Text {

struct HighlightInfo {
    enum { Flag_Background = 0x8 };
    Color BackgroundColor;
    Color TextColor;
    Color UnderlineColor;
    UByte Flags;
    HighlightInfo() { Reset(); }
    void Reset() { BackgroundColor = TextColor = UnderlineColor = 0; Flags = 0; }
    void SetBackgroundColor(const Color& backgr) { Flags |= Flag_Background; BackgroundColor = backgr; }
};

struct HighlightDesc {
    UPInt         StartPos;
    UPInt         Length;
    ptrdiff_t     Offset;
    UPInt         AdjStartPos;
    UPInt         GlyphNum;
    unsigned      Id;
    HighlightInfo Info;
    HighlightDesc() : StartPos((UPInt)-1), Length(0), Offset(-1), AdjStartPos(0), GlyphNum(0), Id(0) {}
};

class Highlighter {
public:
    char pad[8];
    void Add(HighlightDesc& desc);
    void Remove(const HighlightDesc& desc);
};

}}

namespace GFx {

class StaticTextSnapshotData;

class StaticTextCharacter
{
public:
    class HighlightDesc
    {
    public:
        Render::Text::Highlighter HighlightManager;
        Render::Text::Highlighter& GetManager() { return HighlightManager; }
    };

    char           pad[0x170];
    HighlightDesc* pHighlight;
    HighlightDesc* CreateTextHighlighter();
    HighlightDesc* GetTextHighlighter() { return pHighlight; }
    friend class StaticTextSnapshotData;
protected:
    void           RecreateVisibleTextLayout();
};

class StaticTextSnapshotData
{
public:
    typedef Render::Text::HighlightDesc HighlightDesc;
    void SetSelected(UPInt start, UPInt end, bool bselect) const;

private:
    struct CharRef
    {
        Ptr<StaticTextCharacter> pChar;
        UPInt                    CharCount;
    };

    ArrayLH<CharRef> StaticTextCharRefs;
    char             SnapshotString[8];
    Color            SelectColor;
};

void StaticTextSnapshotData::SetSelected(UPInt start, UPInt end, bool bselect) const
{
    UPInt baseIdx = 0, lenUnprocessed = end - start, charStartIdx, charEndIdx;
    for (UPInt i = 0; i < StaticTextCharRefs.GetSize(); i++)
    {
        charStartIdx = baseIdx;
        charEndIdx = baseIdx + StaticTextCharRefs[i].CharCount;
        if ( (charStartIdx >= start && charStartIdx < end) ||
             (start >= charStartIdx && start < charEndIdx) )
        {
            StaticTextCharacter* pstc = StaticTextCharRefs[i].pChar.pObject;
            StaticTextCharacter::HighlightDesc* phighlight = pstc->GetTextHighlighter();
            if (!phighlight)
                phighlight = pstc->CreateTextHighlighter();
            HighlightDesc desc;
            desc.Info.SetBackgroundColor(SelectColor);
            desc.StartPos = (baseIdx > start) ? 0 : (start - baseIdx);
            desc.Length = Min(lenUnprocessed, StaticTextCharRefs[i].CharCount - desc.StartPos);
            desc.GlyphNum = desc.Length;
            desc.AdjStartPos = desc.StartPos;
            if (bselect)
            {
                phighlight->GetManager().Add(desc);
            }
            else
            {
                phighlight->GetManager().Remove(desc);
            }
            lenUnprocessed -= desc.Length;
            pstc->RecreateVisibleTextLayout();
        }
        baseIdx = charEndIdx;
    }
}

}}
}   // namespace ns_Scaleform_GFx_StaticTextSnapshotData_SetSelected

// @f4 0x142301600  Scaleform/gfx/GFx_StaticText.h:95
extern "C" void Scaleform_GFx_StaticTextCharacter_RecreateVisibleTextLayout(void* dst, void* src);

struct CopiedFields {
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    float    f30;
    uint32_t f34;
    uint32_t f38;
    uint32_t f3c;
    uint32_t f40;
    uint32_t f44;
    uint32_t f48;
    uint8_t  f4c;
};

void Scaleform_GFx_StaticTextCharacter_SetTextFilters(void* dst, void* src)
{
    CopiedFields* d = (CopiedFields*)((char*)dst + 0x130);
    CopiedFields* s = (CopiedFields*)((char*)src + 0x10);
    d->f10 = s->f10;
    d->f14 = s->f14;
    d->f18 = s->f18;
    d->f1c = s->f1c;
    d->f20 = s->f20;
    d->f24 = s->f24;
    d->f28 = s->f28;
    uint32_t v2c = s->f2c;
    __m128 f302 = _mm_load_ss(&s->f30);
    d->f2c = v2c;
    _mm_store_ss(&d->f30, f302);
    d->f34 = s->f34;
    d->f38 = s->f38;
    d->f3c = s->f3c;
    d->f40 = s->f40;
    d->f44 = s->f44;
    d->f48 = s->f48;
    d->f4c = s->f4c;
    Scaleform_GFx_StaticTextCharacter_RecreateVisibleTextLayout(dst, src);
}

// @f4 0x1423016a0  Scaleform/gfx/GFx_StaticText.h:67
// Scaleform_GFx_StaticTextCharacter_HighlightDesc_Validate: sets a byte flag at offset 0x30.
// src: reasoned name from the single immediate store (bool field write).
struct Unk {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    bool  f30;
};

void Scaleform_GFx_StaticTextCharacter_HighlightDesc_Validate(Unk* self) {
    self->f30 = true;
}

// @f4 0x142b244a0  Scaleform/kernel/sf_array.h:100
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Scaleform_Render_Matrix3x4_float_Identity;

// Sets the global matrix to identity.
void init_Scaleform_Render_Matrix3x4_float_Identity_GFx_StaticText()
{
    memset(&Scaleform_Render_Matrix3x4_float_Identity, 0, sizeof(Scaleform_Render_Matrix3x4_float_Identity));
    Scaleform_Render_Matrix3x4_float_Identity.entry[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity.entry[2][2] = 1.0f;
}
