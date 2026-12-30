// Functions of Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <string.h>
#include <new>
#include "shared/ArrData.h"
#include "shared/CreatedObject.h"
#include "shared/RCntPtr.h"
#include "shared/ScaleformHeap.h"
#include "shared/Local.h"
#include "shared/RefCounted.h"
#include "shared/Resource.h"
#include "shared/ASStringNode.h"

// @f4 0x142247e70  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:151
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_ctor {
// src: PC_PDB_2019 0x142247e70
// Constructs the AS3 Stage object over the given instance traits.

extern void* Scaleform_GFx_AS3_Instances_fl_display_Stage_vftable;
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void* self, void* traits);

struct Stage
{
    void* vtable;
    char between[0x68];
    unsigned __int64 field70;
};

Stage* Scaleform_GFx_AS3_Instances_fl_display_Stage_ctor(Stage* self, void* t)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(self, t);
    void* vtable = &Scaleform_GFx_AS3_Instances_fl_display_Stage_vftable;
    unsigned __int64* field = &self->field70;
    *field = 0;
    self->vtable = vtable;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_ctor

// @f4 0x142247ea0  Scaleform/gfx/as3/obj/display/as3_obj_display_stagealign.cpp:69
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_ctor {
struct StageAlign;

struct StageAlign
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_ctor(StageAlign* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_ctor

// @f4 0x142247ed0  Scaleform/gfx/as3/obj/display/as3_obj_display_stagealign.cpp:43
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageAlign_ctor {
extern uint8_t str_L[];
extern uint8_t str_R[];
extern uint8_t str_B[];
extern uint8_t str_T[];
extern uint8_t str_TR[];
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_StageAlign_vftable[];
extern uint8_t str_BL[];
extern uint8_t str_BR[];
extern uint8_t str_TL[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_StageAlign_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_StageAlign_vftable);
  self[10] = reinterpret_cast<uint64_t>(str_B);
  self[0xb] = reinterpret_cast<uint64_t>(str_BL);
  self[0xc] = reinterpret_cast<uint64_t>(str_BR);
  self[0xd] = reinterpret_cast<uint64_t>(str_L);
  self[0xe] = reinterpret_cast<uint64_t>(str_R);
  self[0xf] = reinterpret_cast<uint64_t>(str_T);
  self[0x10] = reinterpret_cast<uint64_t>(str_TL);
  self[0x11] = reinterpret_cast<uint64_t>(str_TR);
  return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageAlign_ctor

// @f4 0x142247f50  Scaleform/gfx/as3/obj/display/as3_obj_display_stagedisplaystate.cpp:59
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_ctor {
struct StageDisplayState;

struct StageDisplayState
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_ctor(StageDisplayState* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_ctor

// @f4 0x142247f80  Scaleform/gfx/as3/obj/display/as3_obj_display_stagedisplaystate.cpp:38
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageDisplayState_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_StageDisplayState_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_StageDisplayState_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_StageDisplayState_vftable);
  self[10] = (uint64_t)"fullScreen";
  self[0xb] = (uint64_t)"fullScreenInteractive";
  self[0xc] = (uint64_t)"normal";
  return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageDisplayState_ctor

// @f4 0x142247fd0  Scaleform/gfx/as3/obj/display/as3_obj_display_stagequality.cpp:61
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_ctor {
struct StageQuality;

struct StageQuality
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_ctor(StageQuality* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_ctor

// @f4 0x142248000  Scaleform/gfx/as3/obj/display/as3_obj_display_stagequality.cpp:39
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageQuality_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_StageQuality_vftable[];
extern uint8_t str_best[];
extern uint8_t str_high[];
extern uint8_t str_low[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_StageQuality_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_StageQuality_vftable);
  self[10] = reinterpret_cast<uint64_t>(str_best);
  self[0xb] = reinterpret_cast<uint64_t>(str_high);
  self[0xc] = reinterpret_cast<uint64_t>(str_low);
  self[0xd] = (uint64_t)"medium";
  return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageQuality_ctor

// @f4 0x142248050  Scaleform/gfx/as3/obj/display/as3_obj_display_stagescalemode.cpp:61
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_ctor {
struct StageScaleMode;

struct StageScaleMode
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_ctor(StageScaleMode* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_ctor

// @f4 0x142248080  Scaleform/gfx/as3/obj/display/as3_obj_display_stagescalemode.cpp:39
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageScaleMode_ctor {
extern uint8_t Scaleform_GFx_AS3_Classes_fl_display_StageScaleMode_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_display_StageScaleMode_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_display_StageScaleMode_vftable);
  self[10] = (uint64_t)"exactFit";
  self[0xb] = (uint64_t)"noBorder";
  self[0xc] = (uint64_t)"noScale";
  self[0xd] = (uint64_t)"showAll";
  return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageScaleMode_ctor

// @f4 0x142248100
namespace ns_Scaleform_ArrayBase_dtor_DisplayObjectBase {
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
inline MemoryHeap& GetAllocator() { return *Scaleform_Memory_pGlobalHeap; }

void Scaleform_RefCountNTSImpl_Release(void* object) throw();

struct ArrayBase
{
    void** Data;
    uint64_t Size;
    uint64_t Policy;
    uint64_t Pad;

    ~ArrayBase() throw();
};

// src: PC_PDB_2019 0x142248100
ArrayBase::~ArrayBase() throw()
{
    void** p = Data + Size - 1;
    for (uint64_t i = Size; i > 0; i--)
    {
        if (*p)
            Scaleform_RefCountNTSImpl_Release(*p);
        p--;
    }
    GetAllocator().Free(Data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_DisplayObjectBase

// @f4 0x142248170
namespace ns_Scaleform_ArrayDH_dtor_DisplayObjectBase {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImpl_Release(void*);

void Scaleform_ArrayDH_dtor_DisplayObjectBase(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            Scaleform_RefCountNTSImpl_Release(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayDH_dtor_DisplayObjectBase

// @f4 0x1422481f0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_fl_display {
namespace Scaleform {
    class MemoryHeap {
    public:
        virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
        virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
        virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
        virtual void Free(void* ptr);
    };
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    struct Extra { void* p; };
    struct VU { void* pPtr; void* pExtra; };

    void Scaleform_GFx_AS3_Value_ReleaseInternal_() throw();
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    int GetKind() const { return (int)(Flags & 0x1f); }

    ~Value()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal_();
        }
    }

private:
    void ReleaseWeakRef() throw();
public:
    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances { namespace fl_display {
class MovieClip
{
public:
    class FrameScript
    {
    public:
        struct Descr
        {
            Value v;
            void* extra;
        };
    };
};
}}

}}}

struct LocalDescr
{
    Scaleform::GFx::AS3::Value v;
    void* extra;
};

struct ArrayData
{
    LocalDescr* data;
    uint64_t size;

    ~ArrayData() throw();
};

// src: PC_PDB_2019 0x1422481f0
ArrayData::~ArrayData() throw()
{
    uint64_t n = size;
    LocalDescr* p = data + n - 1;
    for (; n != 0; --n, --p)
        p->v.~Value();
    if (data)
        Scaleform_Memory_pGlobalHeap->Free(data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_fl_display

// @f4 0x142248270  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_DisplayObjectBase {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountNTSImpl_Release(void*);

void Scaleform_ArrayDataBase_dtor_DisplayObjectBase(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            Scaleform_RefCountNTSImpl_Release(cur->m0);
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_DisplayObjectBase

// @f4 0x1422482d0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_String {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern "C" long _InterlockedDecrement(long* value);

struct String
{
    uint64_t data;
};

struct StringData
{
    uint8_t unknown000[8];
    long refCount;
};

struct ArrayDataBase
{
    String* elements;
    uint64_t count;
};

struct MemoryManager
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
    virtual void Free(void* memory);
};

extern MemoryManager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_String(ArrayDataBase* object)
{
    uint64_t count = object->count;
    String* last = object->elements + (count - 1);
    for (uint64_t remaining = count; remaining != 0; --remaining)
    {
        StringData* data = (StringData*)(last->data & 0xfffffffffffffffcull);
        if (_InterlockedDecrement(&data->refCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(data);
        --last;
    }
    if (object->elements != NULL)
        Scaleform_Memory_pGlobalHeap->Free(object->elements);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_String

// @f4 0x142248350
namespace ns_Scaleform_ArrayDataDH_dtor_DisplayObjectBase {
namespace Scaleform {

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {

class DisplayObjectBase : public RefCountNTSImpl {
};

}  // namespace GFx

template <class T>
class Ptr {
public:
    T* pObject;
};

template <class T, int N>
struct AllocatorDH;

struct ArrayDefaultPolicy;

template <class T, class Allocator, class Policy>
class ArrayDataDH {
public:
    // src: PC_PDB_2019 0x142248350
    ~ArrayDataDH() {
        size_t count = Size;
        T* element = Data + (count - 1);
        while (count != 0) {
            if (element->pObject) {
                element->pObject->Release();
            }
            --element;
            --count;
        }
        void* heap = Scaleform_Memory_pGlobalHeap;
        void** vtable = *reinterpret_cast<void***>(heap);
        reinterpret_cast<void (*)(void*, void*)>(vtable[12])(heap, Data);
    }

    T* Data;
    size_t Size;
};

}  // namespace Scaleform

extern void* Scaleform_Memory_pGlobalHeap;

template class Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,
                                      Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>, 2>,
                                      Scaleform::ArrayDefaultPolicy>;
}   // namespace ns_Scaleform_ArrayDataDH_dtor_DisplayObjectBase

// @f4 0x142248530
namespace ns_Scaleform_GFx_AS3_PtrReleaseProxy_328_dtor {
struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    void* field10;
    void* field18;
    void* field20;
};

void Scaleform_RefCountImpl_Release(void* p);
void Scaleform_RefCountNTSImpl_Release(void* p);
void Scaleform_RefCountImplCore_dtor(Holder* self);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void Scaleform_GFx_AS3_PtrReleaseProxy_328_dtor(Holder* self)
{
    if (self->field20 != 0)
        Scaleform_RefCountImpl_Release(self->field20);

    void* field18 = self->field18;
    if (field18 != 0)
    {
        if (((uintptr_t)field18 & 1) != 0)
        {
            self->field18 = (void*)((uintptr_t)field18 - 1);
        }
        else
        {
            RefCounted* ref = (RefCounted*)field18;
            uint32_t count = ref->refCount;
            if ((count & 0x3fffff) != 0)
            {
                ref->refCount = count - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ref);
            }
        }
    }

    if (self->field10 != 0)
        Scaleform_RefCountNTSImpl_Release(self->field10);

    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_PtrReleaseProxy_328_dtor

// @f4 0x1422488d0  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_accessibility {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_fl_accessibility

// @f4 0x142248970  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_ApplicationDomain {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_ApplicationDomain

// @f4 0x142248a10  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_BitmapData {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_BitmapData

// @f4 0x142248b50  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_DisplayObject {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_DisplayObject

// @f4 0x142248bf0  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_DisplayObjectContainer {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_DisplayObjectContainer

// @f4 0x142248c90  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_EventDispatcher {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_EventDispatcher

// @f4 0x142248d30  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Graphics {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Graphics

// @f4 0x142248dd0  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Loader {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Loader

// @f4 0x142248e70  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_LoaderInfo {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_LoaderInfo

// @f4 0x142248f10  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Point {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Point

// @f4 0x142249050  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Scene {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Scene

// @f4 0x142249190  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Sprite {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Sprite

// @f4 0x142249230  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Stage {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Stage

// @f4 0x1422492d0  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_TextSnapshot {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_TextSnapshot

// @f4 0x142249370  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Transform {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Transform

// @f4 0x142249410  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Vector3D {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Vector3D

// @f4 0x1422494b0  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Vector_uint {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Vector_uint

// @f4 0x1422495f0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_BitmapData {
// src: PC_PDB_2019 0x1422495f0

struct LocalVM {
    uint8_t unk00[0xA8];
    uint8_t m_exception;
};

union LocalVU {
    int32_t VInt;
    struct {
        uint64_t lo;
        uint64_t hi;
    };
};

struct Value {
    uint32_t Flags;
    uint8_t unk04[0xC];
    LocalVU value;
};

struct Unbox {
    LocalVM* vm;
    Value* result;
    int32_t val;
};

void target(Unbox* self) {
    if (!self->vm->m_exception) {
        Value* r = self->result;
        int32_t v = self->val;
        r->Flags = (r->Flags & 0xFFFFFFE2u) | 2u;
        LocalVU vu;
        vu.VInt = v;
        r->value = vu;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_BitmapData

// @f4 0x142249630
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_long_DisplayObject {
// src: PC_PDB_2019 0x142249630
struct VM { char m_gap[0xa8]; unsigned char m_flag; };
struct Value
{
    unsigned int m_flags;
    char m_gap0[0xc];
    unsigned __int64 m_a;
    unsigned __int64 m_b;
};
struct Source
{
    VM* m_obj;
    Value* m_target;
    unsigned int m_value;
};

void Scaleform_GFx_AS3_UnboxArgV1_dtor_long_DisplayObject(Source* s)
{
    if (s->m_obj->m_flag != 0) return;
    Value* t = s->m_target;
    unsigned int v = s->m_value;
    t->m_flags = (t->m_flags & 0xffffffe2u) | 2u;
    unsigned __int64 raw[2];
    *(unsigned int*)raw = v;
    t->m_a = raw[0];
    t->m_b = raw[1];
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_long_DisplayObject

// @f4 0x142249670
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_unsigned_long_long_dtor {
// src: PC_PDB_2019 0x142249670
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1(); };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2(); };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3(); };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4(); };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5(); };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6(); };

}}}

template <> Scaleform::GFx::AS3::UnboxArgV1<unsigned long,long>::~UnboxArgV1()
{
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_unsigned_long_long_dtor

// @f4 0x1422496b0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Array_Point {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Array_Point

// @f4 0x1422498a0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_DisplayObject_long {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_DisplayObject_long

// @f4 0x142249940
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_display_DisplayObject {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_display_DisplayObject

// @f4 0x142249a80
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_Object_Rectangle {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_Object_Rectangle

// @f4 0x142249b20
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_geom_Point {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_geom_Point

// @f4 0x142249bc0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Point_Vector3D {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Point_Vector3D

// @f4 0x142249d00
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Rectangle_DisplayObject {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Rectangle_DisplayObject

// @f4 0x142249da0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_geom_Rectangle {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_geom_Rectangle

// @f4 0x142249e40
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Vector3D_Point {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Vector3D_Point

// @f4 0x142249ee0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_vec_Vector_uint_Rectangle {
struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct UnboxArgV0 {
    VM* vm00;
    void* dest08;
    RCntPtr* ptr10;
};

extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* dest, RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

void target(UnboxArgV0* self) {
    if (self->vm00->flagA8 == 0) {
        void* dest = self->dest08;
        RCntPtr* p = self->ptr10;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(dest, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1) && (p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    RCntPtr* q = self->ptr10;
    if (q) {
        if (reinterpret_cast<uintptr_t>(q) & 1) {
            self->ptr10 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(q) - 1);
        } else if ((q->refCount20 & 0x3fffff) != 0) {
            --q->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(q);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_vec_Vector_uint_Rectangle

// @f4 0x142249f90
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_bool_DisplayObject {
// src: PC_PDB_2019 0x142249f90 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
// Destructor: unless the VM is in exception state, store the converted boolean into the result Value.
namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(bool v) { VBool = v; }
    union { bool VBool; unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetBool(bool b)
    {
        Flags = (Flags & ~0x1eu) | 1;
        value = ValueUnion(b);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct UnboxArgV1Bool {
    VM *vm;
    Value *result;
    bool r;
};
} } }
using namespace Scaleform::GFx::AS3;

void Scaleform_GFx_AS3_UnboxArgV1_dtor_bool_DisplayObject(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_bool_DisplayObject

// @f4 0x142249fd0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_bool_Point {
// src: PC_PDB_2019 0x142249fd0
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1(); };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2(); };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3(); };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4(); };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5(); };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6(); };

}}}

template <> Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*>::~UnboxArgV1()
{
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_bool_Point

// @f4 0x14224a140
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_long {
namespace Scaleform { namespace GFx { namespace AS3 {
struct VM { char unk00[0xa8]; bool bHandleException; };
struct VUnion { int VInt; int u4; long long u8; };
struct Value
{
    unsigned int Flags;
    unsigned int unk04;
    unsigned long long unk08;
    VUnion value;
};
struct UnboxArgV0long
{
    VM* vm;
    Value* pResult;
    int Result;
    void Scaleform_GFx_AS3_UnboxArgV2_dtor_long();
};
void UnboxArgV0long::Scaleform_GFx_AS3_UnboxArgV2_dtor_long()
{
    if (!vm->bHandleException)
    {
        Value* p = pResult;
        int r = Result;
        p->Flags = (p->Flags & ~0x1du) | 2;
        VUnion u;
        u.VInt = r;
        p->value = u;
    }
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_long

// @f4 0x14224a180
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_unsigned_long_long_long_dtor {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class VM
            {
            public:
                bool IsException() const { return HandleException; }

                uint8_t unk00[0xa8];
                bool HandleException;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUInt = 3,
                    kKindMask = 0x1F
                };

                union V1U
                {
                    uint32_t VUInt;
                    int32_t VInt;
                    double VNumber;
                    void* VObj;
                };

                union VU
                {
                    V1U _1;
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                    VU() {}
                    VU(uint32_t v) { _1.VUInt = v; }
                };

                void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
                void SetUInt32(uint32_t v)
                {
                    SetKind(kUInt);
                    value = VU(v);
                }

                uint32_t Flags;
                void* Bonus;
                VU value;
            };

            inline void ToValue(uint32_t v, Value& result) { result.SetUInt32(v); }

            template <class R>
            class UnboxArgV0
            {
            public:
                ~UnboxArgV0()
                {
                    if (!vm.IsException())
                        ToValue(r, result);
                }

                VM& vm;
                Value& result;
                R r;
            };

            template <class R, class A0>
            class UnboxArgV1 : public UnboxArgV0<R>
            {
            public:
                A0 a0;
            };

            template <class R, class A0, class A1>
            class UnboxArgV2 : public UnboxArgV1<R, A0>
            {
            public:
                ~UnboxArgV2();

                A1 a1;
            };

            // src: PC_PDB_2019 0x14224a180
            template <>
            UnboxArgV2<unsigned long, long, long>::~UnboxArgV2()
            {
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_unsigned_long_long_long_dtor

// @f4 0x14224a1f0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_bool_double_double_dtor {
// src: PC_PDB_2019 0x14224a1f0 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
// Destructor: unless the VM is in exception state, store the converted boolean into the result Value.
namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(bool v) { VBool = v; }
    union { bool VBool; unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetBool(bool b)
    {
        Flags = (Flags & ~0x1eu) | 1;
        value = ValueUnion(b);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct UnboxArgV1Bool {
    VM *vm;
    Value *result;
    bool r;
};
} } }
using namespace Scaleform::GFx::AS3;

void Scaleform_GFx_AS3_UnboxArgV2_bool_double_double_dtor(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_bool_double_double_dtor

// @f4 0x14224a230
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_Point_ulong {
// src: PC_PDB_2019 0x14224a230
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void Scaleform_GFx_AS3_UnboxArgV2_dtor_Point(Scaleform::GFx::AS3::UnboxArgV2<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long>* p)
{
    p->~UnboxArgV2();
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_Point_ulong

// @f4 0x14224a2f0
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_dtor_long {
// src: PC_PDB_2019 0x14224a2f0
// Scaleform AS3 UnboxArgV3<long, Scaleform::GFx::AS3::Instances::fl_display::BitmapData*, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*, Scaleform::GFx::AS3::Instances::fl_geom::Point*>'s destructor: unless the VM is handling an exception, stores the returned long into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class BitmapData;
}
}

namespace Instances
{
namespace fl_geom
{
class Point;
}
}

namespace Instances
{
namespace fl_geom
{
class Rectangle;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 2,
        kKindMask = 0x1f
    };

    struct VU
    {
        long V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : public UnboxArgV0<R>
{
    ~UnboxArgV3();

    A0 a0;
    A1 a1;
    A2 a2;
};

template <>
UnboxArgV3<long, Scaleform::GFx::AS3::Instances::fl_display::BitmapData*, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*, Scaleform::GFx::AS3::Instances::fl_geom::Point*>::~UnboxArgV3()
{
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_dtor_long

// @f4 0x14224a340
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_bool_double_double_bool_dtor {
// src: PC_PDB_2019 0x14224a340 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
// Destructor: unless the VM is in exception state, store the converted boolean into the result Value.
namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(bool v) { VBool = v; }
    union { bool VBool; unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetBool(bool b)
    {
        Flags = (Flags & ~0x1eu) | 1;
        value = ValueUnion(b);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct UnboxArgV1Bool {
    VM *vm;
    Value *result;
    bool r;
};
} } }
using namespace Scaleform::GFx::AS3;

void Scaleform_GFx_AS3_UnboxArgV3_bool_double_double_bool_dtor(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_bool_double_double_bool_dtor

// @f4 0x14224a380
namespace ns_Scaleform_GFx_AS3_UnboxArgV3_dtor_ulong {
// src: PC_PDB_2019 0x14224a380
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void Scaleform_GFx_AS3_UnboxArgV3_dtor_Point(Scaleform::GFx::AS3::UnboxArgV3<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long,Scaleform::GFx::AS3::Value const &>* p)
{
    p->~UnboxArgV3();
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV3_dtor_ulong

// @f4 0x14224a430
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_dtor_long {
// src: PC_PDB_2019 0x14224a430
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void Scaleform_GFx_AS3_UnboxArgV4_dtor_long(Scaleform::GFx::AS3::UnboxArgV4<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData*,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*,Scaleform::GFx::AS3::Instances::fl_geom::Point*,long>* p)
{
    p->~UnboxArgV4();
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_dtor_long

// @f4 0x14224a470
namespace ns_Scaleform_GFx_AS3_UnboxArgV4_dtor_ulong {
// src: PC_PDB_2019 0x14224a470
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void Scaleform_GFx_AS3_UnboxArgV4_dtor_bool(Scaleform::GFx::AS3::UnboxArgV4<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point*>* p)
{
    p->~UnboxArgV4();
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV4_dtor_ulong

// @f4 0x14224a500
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_dtor_long {
// src: PC_PDB_2019 0x14224a500
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void Scaleform_GFx_AS3_UnboxArgV5_dtor_long(Scaleform::GFx::AS3::UnboxArgV5<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData*,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*,Scaleform::GFx::AS3::Instances::fl_geom::Point*,long,long>* p)
{
    p->~UnboxArgV5();
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_dtor_long

// @f4 0x14224a540
namespace ns_Scaleform_GFx_AS3_UnboxArgV5_dtor_bool {
// src: PC_PDB_2019 0x14224a540
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void Scaleform_GFx_AS3_UnboxArgV5_dtor_bool(Scaleform::GFx::AS3::UnboxArgV5<bool,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long,Scaleform::GFx::AS3::Value const &,Scaleform::GFx::AS3::Instances::fl_geom::Point*,unsigned long>* p)
{
    p->~UnboxArgV5();
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV5_dtor_bool

// @f4 0x14224a5b0
namespace ns_Scaleform_GFx_AS3_UnboxArgV6_dtor {
// src: PC_PDB_2019 0x14224a5b0
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_display { class BitmapData; } namespace fl_geom { class Rectangle; class Point; } }

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
    bool IsException() const { return HandleException; }
};

class Value
{
public:
    union VU
    {
        bool VBool;
        int VS32;
        unsigned int VU32;
        double VNumber;
        struct { void* p1; void* p2; } VPair;
        VU() {}
        VU(bool v) { VBool = v; }
        VU(int v) { VS32 = v; }
        VU(unsigned int v) { VU32 = v; }
    };
    unsigned int Flags;
    void* Bonus;
    VU value;

    void SetBool(bool v) { Flags = (Flags & ~0x1Fu) | 1; value = VU(v); }
    void SetSInt32(int v) { Flags = (Flags & ~0x1Fu) | 2; value = VU(v); }
    void SetUInt32(unsigned int v) { Flags = (Flags & ~0x1Fu) | 3; value = VU(v); }
    void Set(bool v) { SetBool(v); }
    void Set(long v) { SetSInt32(v); }
    void Set(unsigned long v) { SetUInt32(v); }
};

template <typename R> class UnboxArgV0
{
public:
    VM& vm;
    Value& result;
    R r;
    ~UnboxArgV0()
    {
        if (!vm.IsException())
        {
            Value& res = result;
            res.Set(r);
        }
    }
};

template <typename R, typename A0> class UnboxArgV1 : public UnboxArgV0<R> { public: A0 a0; ~UnboxArgV1() {} };
template <typename R, typename A0, typename A1> class UnboxArgV2 : public UnboxArgV1<R, A0> { public: A1 a1; ~UnboxArgV2() {} };
template <typename R, typename A0, typename A1, typename A2> class UnboxArgV3 : public UnboxArgV2<R, A0, A1> { public: A2 a2; ~UnboxArgV3() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3> class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> { public: A3 a3; ~UnboxArgV4() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4> class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> { public: A4 a4; ~UnboxArgV5() {} };
template <typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5> class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> { public: A5 a5; ~UnboxArgV6() {} };

}}}

void Scaleform_GFx_AS3_UnboxArgV6_dtor(Scaleform::GFx::AS3::UnboxArgV6<long,Scaleform::GFx::AS3::Instances::fl_display::BitmapData*,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*,Scaleform::GFx::AS3::Instances::fl_geom::Point*,long,long,unsigned long>* p)
{
    p->~UnboxArgV6();
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV6_dtor

// @f4 0x14224a610
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_AVM1Movie_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_AVM1Movie_dtor

// @f4 0x14224a690
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_dtor

// @f4 0x14224a770
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_dtor {
struct Bitmap;
struct BitmapData;

struct Bitmap
{
    uint8_t pad0[0x70];
    BitmapData* pBitmapData; // +0x70
};

struct BitmapData
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void*);

void Scaleform_GFx_AS3_Instances_fl_display_Bitmap_dtor(Bitmap* apArg1)
{
    if (apArg1->pBitmapData != 0)
    {
        if ((((unsigned __int64)apArg1->pBitmapData) & 1) != 0)
        {
            apArg1->pBitmapData = (BitmapData*)((uint8_t*)apArg1->pBitmapData - 1);
            Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1);
            return;
        }
        if ((apArg1->pBitmapData->m20 & 0x3fffff) != 0)
        {
            void* value = apArg1->pBitmapData;
            apArg1->pBitmapData->m20 = apArg1->pBitmapData->m20 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value);
        }
    }
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_dtor

// @f4 0x14224a7c0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapData_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapData_dtor

// @f4 0x14224a830  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:1122
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_dtor {
struct BitmapData;
struct RefCountVImpl;

struct BitmapData
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    RefCountVImpl* m48; // +0x48
    void* m50; // +0x50
};

struct RefCountVImpl
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_BitmapData_vftable[];
void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_GFx_Resource_Release(void*);

void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_dtor(BitmapData* apArg1)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_BitmapData_vftable;
    if (apArg1->m50 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m50);
    }
    if (apArg1->m48 != 0)
    {
        apArg1->m48->vf2();
    }
    if (apArg1->m40 != 0)
    {
        Scaleform_GFx_Resource_Release(apArg1->m40);
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_dtor

// @f4 0x14224a880
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_dtor

// @f4 0x14224a8f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_dtor

// @f4 0x14224aa00
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_dtor

// @f4 0x14224aa70  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1173
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor {
struct DisplayObject;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct DisplayObject
{
    void* m0;
    uint8_t pad8[0x20];
    void* m28;
    uint8_t pad30[0x28];
    Object7* m58;
    Object2* m60;
    Object6* m68;
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
    uint8_t padc[0x61];
    unsigned char m6d;
};

struct Object3
{
    uint8_t pad0[0x30];
    Object4* m30;
    uint8_t pad38[0x48];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x18];
    Object5* m18;
};

struct Object5
{
    uint8_t pad0[0x94];
    unsigned char m94;
};

struct Object6
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object7
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_vftable[];
extern "C" void Scaleform_GFx_AS3_AvmDisplayObj_ReleaseAS3Obj(void*);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
extern "C" void Scaleform_RefCountImpl_Release(void*);
extern "C" void Scaleform_RefCountNTSImpl_Release(void*);
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(void*);
extern "C" void Scaleform_GFx_AS3_RefCountCollector_328_AddDelayedReleaseProxy(void*, void*);

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(DisplayObject* apArg1)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_vftable;
    if (apArg1->m60 != 0)
    {
        Scaleform_GFx_AS3_AvmDisplayObj_ReleaseAS3Obj((uint8_t*)apArg1->m60 + ((unsigned __int64)(unsigned int)apArg1->m60->m6d) * 4);
        Object3* sub = (Object3*)(((unsigned __int64)apArg1->m28) & 0xfffffffffffffffe);
        if ((sub->m80->m18->m94 & 4) != 0)
        {
            Object6* value6 = apArg1->m68;
            if (apArg1->m60 != 0)
            {
                ++apArg1->m60->m8;
            }
            if (value6->m10 != 0)
            {
                Scaleform_RefCountNTSImpl_Release(value6->m10);
            }
            value6->m10 = apArg1->m60;
            Object3* sub2 = (Object3*)(((unsigned __int64)apArg1->m28) & 0xfffffffffffffffe);
            Scaleform_GFx_AS3_RefCountCollector_328_AddDelayedReleaseProxy(sub2->m80->m18, apArg1->m68);
        }
    }
    if (apArg1->m68 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m68);
    }
    if (apArg1->m60 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m60);
    }
    if (apArg1->m58 != 0)
    {
        if ((((unsigned __int64)apArg1->m58) & 1) != 0)
        {
            apArg1->m58 = (Object7*)((uint8_t*)apArg1->m58 - 1);
        }
        else
        {
            if ((apArg1->m58->m20 & 0x3fffff) != 0)
            {
                void* value11 = apArg1->m58;
                apArg1->m58->m20 = apArg1->m58->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value11);
            }
        }
    }
    return Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor

// @f4 0x14224ab70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObjectContainer_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObjectContainer_dtor

// @f4 0x14224abe0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:493
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_dtor {
extern void* Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);

struct DisplayObjectContainer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_dtor(DisplayObjectContainer* object)
{
    *(void**)object = &Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;

    uint64_t handle = object->unk70;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk70 = handle - 1;
            Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(object);
            return;
        }

        DisplayObjectContainer* inner = (DisplayObjectContainer*)handle;
        uint32_t count = inner->flags;
        if ((count & 0x3fffff) != 0)
        {
            inner->flags = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(inner);
        }
    }

    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_dtor

// @f4 0x14224ac40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_FrameLabel_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_FrameLabel_dtor

// @f4 0x14224acb0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_dtor {

struct FrameLabel
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t unk40;
    ASStringNode* ref;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* ref);
void Scaleform_GFx_AS3_Instance_dtor(FrameLabel* self);

void Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_dtor(FrameLabel* self)
{
    ASStringNode* ref = self->ref;
    if (--ref->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(ref);
    Scaleform_GFx_AS3_Instance_dtor(self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_dtor

// @f4 0x14224acf0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_dtor

// @f4 0x14224ad60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Graphics_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Graphics_dtor

// @f4 0x14224add0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_dtor {
struct Graphics;

struct Graphics
{
    uint8_t pad0[0x40];
    void* pDrawing; // +0x40
};

void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_RefCountNTSImpl_Release(void*);

void Scaleform_GFx_AS3_Instances_fl_display_Graphics_dtor(Graphics* apArg1)
{
    if (apArg1->pDrawing != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->pDrawing);
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_dtor

// @f4 0x14224ae00
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPath_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPath_dtor

// @f4 0x14224ae70
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_dtor {
struct GraphicsPath;
struct Object2;
struct Object3;
struct Object4;

struct GraphicsPath
{
    uint8_t pad0[0x40];
    Object4* m40; // +0x40
    Object3* m48; // +0x48
    Object2* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_dtor(GraphicsPath* apArg1)
{
    void* value = apArg1->m50;
    if (--apArg1->m50->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value);
    }
    if (apArg1->m48 != 0)
    {
        if ((((unsigned __int64)apArg1->m48) & 1) != 0)
        {
            apArg1->m48 = (Object3*)((uint8_t*)apArg1->m48 - 1);
        }
        else
        {
            if ((apArg1->m48->m20 & 0x3fffff) != 0)
            {
                void* value4 = apArg1->m48;
                apArg1->m48->m20 = apArg1->m48->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value4);
            }
        }
    }
    if (apArg1->m40 != 0)
    {
        if ((((unsigned __int64)apArg1->m40) & 1) != 0)
        {
            apArg1->m40 = (Object4*)((uint8_t*)apArg1->m40 - 1);
            Scaleform_GFx_AS3_Instance_dtor(apArg1);
            return;
        }
        if ((apArg1->m40->m20 & 0x3fffff) != 0)
        {
            void* value6 = apArg1->m40;
            apArg1->m40->m20 = apArg1->m40->m20 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value6);
        }
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_dtor

// @f4 0x14224af00
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_dtor

// @f4 0x14224af70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_dtor

// @f4 0x14224afe0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_dtor

// @f4 0x14224b040
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_dtor

// @f4 0x14224b0a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_dtor

// @f4 0x14224b100
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_dtor

// @f4 0x14224b170  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:198
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_dtor {
extern void* Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);

struct InteractiveObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
};

void Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_dtor(InteractiveObject* object)
{
    *(void**)object = &Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;

    uint64_t handle = object->unk70;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk70 = handle - 1;
            Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(object);
            return;
        }

        InteractiveObject* inner = (InteractiveObject*)handle;
        uint32_t count = inner->flags;
        if ((count & 0x3fffff) != 0)
        {
            inner->flags = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(inner);
        }
    }

    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_dtor

// @f4 0x14224b1d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_dtor

// @f4 0x14224b240
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_dtor

// @f4 0x14224b2b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_dtor

// @f4 0x14224b320
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Loader_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Loader_dtor

// @f4 0x14224b390  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:202
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_dtor {
struct Loader;
struct Object2;
struct Object3;
struct ObjectV;

struct Loader
{
    void* volatile m0;
    uint8_t pad8[0x68];
    Object3* m70;
    Object2* m78;
};

struct ObjectV
{
    uint8_t pad0[0x70];
    void* volatile m70;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_Loader_vftable[];
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void*);

void Scaleform_GFx_AS3_Instances_fl_display_Loader_dtor(Loader* apArg1)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_Loader_vftable;
    if (apArg1->m78 != 0)
    {
        if ((((unsigned __int64)apArg1->m78) & 1) != 0)
        {
            apArg1->m78 = (Object2*)((uint8_t*)apArg1->m78 - 1);
        }
        else
        {
            if ((apArg1->m78->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m78;
                apArg1->m78->m20 = apArg1->m78->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2);
            }
        }
    }
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;
    Object3* value3 = (Object3*)((ObjectV*)apArg1)->m70;
    if (value3 != 0)
    {
        if ((((unsigned __int64)value3) & 1) != 0)
        {
            apArg1->m70 = (Object3*)((uint8_t*)value3 - 1);
            Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1);
            return;
        }
        if ((value3->m20 & 0x3fffff) != 0)
        {
            void* value4 = value3;
            value3->m20 = value3->m20 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value4);
        }
    }
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_dtor

// @f4 0x14224b420
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LoaderInfo_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LoaderInfo_dtor

// @f4 0x14224b4a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_dtor {
struct LoaderInfo;
struct Object2;
struct Object3;
struct Object4;

struct LoaderInfo
{
    uint8_t pad0[0x60];
    Object4* m60; // +0x60
    Object3* m68; // +0x68
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(void*);

void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_dtor(LoaderInfo* apArg1)
{
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
        }
        else
        {
            if ((apArg1->m70->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m70;
                apArg1->m70->m20 = apArg1->m70->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2);
            }
        }
    }
    if (apArg1->m68 != 0)
    {
        if ((((unsigned __int64)apArg1->m68) & 1) != 0)
        {
            apArg1->m68 = (Object3*)((uint8_t*)apArg1->m68 - 1);
        }
        else
        {
            if ((apArg1->m68->m20 & 0x3fffff) != 0)
            {
                void* value5 = apArg1->m68;
                apArg1->m68->m20 = apArg1->m68->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value5);
            }
        }
    }
    if (apArg1->m60 != 0)
    {
        if ((((unsigned __int64)apArg1->m60) & 1) != 0)
        {
            apArg1->m60 = (Object4*)((uint8_t*)apArg1->m60 - 1);
            Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(apArg1);
            return;
        }
        if ((apArg1->m60->m20 & 0x3fffff) != 0)
        {
            void* value7 = apArg1->m60;
            apArg1->m60->m20 = apArg1->m60->m20 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value7);
        }
    }
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_dtor

// @f4 0x14224b550
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MorphShape_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MorphShape_dtor

// @f4 0x14224b5d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MovieClip_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MovieClip_dtor

// @f4 0x14224b640
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_dtor {
extern void Scaleform_GFx_AS3_Instances_fl_display_Sprite_dtor(uint64_t);
extern void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Clear(uint64_t);

void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_dtor(int64_t self)
{
  Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Clear((uint64_t)(self + 0x80));
  Scaleform_GFx_AS3_Instances_fl_display_Sprite_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_dtor

// @f4 0x14224b660
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_dtor

// @f4 0x14224b740
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Scene_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Scene_dtor

// @f4 0x14224b7b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Scene_dtor {
struct Scene;

struct Scene
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_RefCountNTSImpl_Release(void*);

void Scaleform_GFx_AS3_Instances_fl_display_Scene_dtor(Scene* apArg1)
{
    if (apArg1->m48 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m48);
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Scene_dtor

// @f4 0x14224b7e0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_dtor

// @f4 0x14224b840
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_dtor

// @f4 0x14224b8a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shape_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shape_dtor

// @f4 0x14224b910  Scaleform/gfx/as3/obj/display/as3_obj_display_shape.cpp:75
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Shape_dtor {
extern void* Scaleform_GFx_AS3_Instances_fl_display_Shape_vftable;

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);

struct Shape
{
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint32_t flags;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t VMRef;
    uint64_t pImpl_pObject;
    uint64_t unk50;
    uint64_t pLoaderInfo;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
};

void Scaleform_GFx_AS3_Instances_fl_display_Shape_dtor(Shape* object)
{
    *(void**)object = &Scaleform_GFx_AS3_Instances_fl_display_Shape_vftable;

    uint64_t handle = object->unk70;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk70 = handle - 1;
            Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(object);
            return;
        }

        Shape* inner = (Shape*)handle;
        uint32_t count = inner->flags;
        if ((count & 0x3fffff) != 0)
        {
            inner->flags = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(inner);
        }
    }

    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Shape_dtor

// @f4 0x14224b970
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SimpleButton_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SimpleButton_dtor

// @f4 0x14224b9e0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_dtor {
struct SimpleButton;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct SimpleButton
{
    uint8_t pad0[0x70];
    Object6* m70;
    Object5* m78;
    Object4* m80;
    Object3* m88;
    Object2* m90;
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object5
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object6
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable[];
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void*);

void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_dtor(SimpleButton* apArg1)
{
    if (apArg1->m90 != 0)
    {
        if ((((unsigned __int64)apArg1->m90) & 1) != 0)
        {
            apArg1->m90 = (Object2*)((uint8_t*)apArg1->m90 - 1);
        }
        else
        {
            if ((apArg1->m90->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m90;
                apArg1->m90->m20 = apArg1->m90->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2);
            }
        }
    }
    if (apArg1->m88 != 0)
    {
        if ((((unsigned __int64)apArg1->m88) & 1) != 0)
        {
            apArg1->m88 = (Object3*)((uint8_t*)apArg1->m88 - 1);
        }
        else
        {
            if ((apArg1->m88->m20 & 0x3fffff) != 0)
            {
                void* value5 = apArg1->m88;
                apArg1->m88->m20 = apArg1->m88->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value5);
            }
        }
    }
    if (apArg1->m80 != 0)
    {
        if ((((unsigned __int64)apArg1->m80) & 1) != 0)
        {
            apArg1->m80 = (Object4*)((uint8_t*)apArg1->m80 - 1);
        }
        else
        {
            if ((apArg1->m80->m20 & 0x3fffff) != 0)
            {
                void* value8 = apArg1->m80;
                apArg1->m80->m20 = apArg1->m80->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value8);
            }
        }
    }
    if (apArg1->m78 != 0)
    {
        if ((((unsigned __int64)apArg1->m78) & 1) != 0)
        {
            apArg1->m78 = (Object5*)((uint8_t*)apArg1->m78 - 1);
        }
        else
        {
            if ((apArg1->m78->m20 & 0x3fffff) != 0)
            {
                void* value11 = apArg1->m78;
                apArg1->m78->m20 = apArg1->m78->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value11);
            }
        }
    }
    ((void**)apArg1)[0] = Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object6*)((uint8_t*)apArg1->m70 - 1);
            Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1);
            return;
        }
        if ((apArg1->m70->m20 & 0x3fffff) != 0)
        {
            void* value13 = apArg1->m70;
            apArg1->m70->m20 = apArg1->m70->m20 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value13);
        }
    }
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_dtor

// @f4 0x14224bb00
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_dtor

// @f4 0x14224bbe0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:335
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_dtor {
struct Sprite;
struct Object2;
struct Object3;

struct Sprite
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    Object3* m70; // +0x70
    Object2* m78; // +0x78
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    uint32_t m20; // +0x20
};

extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_Sprite_vftable[];
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*) throw();
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void*);

void Scaleform_GFx_AS3_Instances_fl_display_Sprite_dtor(Sprite* __restrict apArg1)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_Sprite_vftable;
    if (apArg1->m78 != 0)
    {
        if (0 != (((unsigned __int64)apArg1->m78) & 1))
        {
            apArg1->m78 = (Object2*)((uint8_t*)apArg1->m78 - 1);
        }
        else
        {
            if ((0x3fffff & apArg1->m78->m20) != 0)
            {
                apArg1->m78->m20 = (apArg1->m78->m20) - 1;
                void* value2;
                value2 = apArg1->m78;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2);
            }
        }
    }
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;
    if ((&apArg1->m70)[0] != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            auto t1 = (uint8_t*)apArg1->m70;
            apArg1->m70 = (Object3*)(t1 - 1);
            Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1);
            return;
        }
        if ((apArg1->m70->m20 & 0x3fffff) != 0)
        {
            apArg1->m70->m20 = apArg1->m70->m20 - 1;
            void* value4;
            value4 = apArg1->m70;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value4);
        }
    }
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_dtor

// @f4 0x14224bc70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Stage_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Stage_dtor

// @f4 0x14224bcf0  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:665
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_dtor {
extern void* Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void* object);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);

struct Stage
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
};

void Scaleform_GFx_AS3_Instances_fl_display_Stage_dtor(Stage* object)
{
    *(void**)object = &Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;

    uint64_t handle = object->unk70;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->unk70 = handle - 1;
            Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(object);
            return;
        }

        Stage* inner = (Stage*)handle;
        uint32_t count = inner->flags;
        if ((count & 0x3fffff) != 0)
        {
            inner->flags = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(inner);
        }
    }

    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_dtor

// @f4 0x14224bd50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_dtor

// @f4 0x14224bdc0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_dtor

// @f4 0x14224be30
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_dtor

// @f4 0x14224bea0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_dtor {
extern "C" void __fastcall Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
struct RefCountBaseGC {
    uint8_t unk00[0x20];
    uint32_t RefCount;
};

struct Traits {
    virtual ~Traits();
    uint8_t unk08[0xC0];
    uintptr_t pTraits;
};

namespace ClassTraits {
namespace fl_events {

struct __declspec(novtable) TraitsSub : public Traits {
    virtual ~TraitsSub();
};

TraitsSub::~TraitsSub() {
    uintptr_t p = pTraits;
    if (p) {
        if (p & 1) {
            pTraits = p - 1;
        } else {
            RefCountBaseGC<328>* obj = (RefCountBaseGC<328>*)p;
            uint32_t rc = obj->RefCount;
            if (rc & 0x3FFFFF) {
                obj->RefCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_dtor

// @f4 0x14224bf30  Scaleform/kernel/SF_RefCount.h:223
namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_328_operator_new {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free();
    virtual void vf13();
    virtual void vf14(void*, void*, void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_328_operator_new(void* sz, void* adr)
{
    int tmp;
    tmp = 0x148;
    Scaleform_Memory_pGlobalHeap->vf14(adr, sz, &tmp);
}
}   // namespace ns_Scaleform_RefCountBaseStatImpl_Scaleform_RefCountImpl_328_operator_new

// @f4 0x14224c000  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_operator_assign_AS3_Obj_Display_All {
// src: PC_PDB_2019 0x14224c000
namespace Scaleform
{
	class Unnamed;
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_AS3_PtrReleaseProxy_328_operator_assign_AS3_Obj_Display_All

// @f4 0x14224c040  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_AS3_Obj_Display_All {
// src: PC_PDB_2019 0x14224c040
namespace Scaleform
{
	class Unnamed;
	void Scaleform_RefCountNTSImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountNTSImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Unnamed>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DisplayObject_operator_assign_AS3_Obj_Display_All

// @f4 0x14224c080  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawingContext_operator_assign_AS3_Obj_Display_All {

struct Holder
{
    RefCounted* object;
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* object);

Holder* Scaleform_Ptr_Scaleform_GFx_DrawingContext_operator_assign_AS3_Obj_Display_All(Holder* holder, RefCounted* psrc)
{
    if (psrc != NULL)
        ++psrc->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        Scaleform_RefCountNTSImpl_Release(previous);

    holder->object = psrc;
    return holder;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_GFx_DrawingContext_operator_assign_AS3_Obj_Display_All

// @f4 0x14224c0d0  Scaleform/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Filter_operator_assign_AS3_Obj_Display_All {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_Filter_operator_assign_AS3_Obj_Display_All(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Filter_operator_assign_AS3_Obj_Display_All

// @f4 0x14224c110  Scaleform/kernel/SF_RefCount.h:462
namespace ns_Scaleform_Ptr_Scaleform_Render_GradientData_operator_assign {
// src: PC_PDB_2019 0x14224c110
namespace Scaleform
{
	namespace Render
	{
		class GradientData;
	}
	void Scaleform_RefCountImpl_Release(void* apObject);

	template <typename T>
	class Ptr
	{
	public:
		T* m_p;

		const Ptr& operator=(T& arObject);
	};

	template <typename T>
	const Ptr<T>& Ptr<T>::operator=(T& arObject)
	{
		if (m_p != 0)
			Scaleform_RefCountImpl_Release(m_p);
		m_p = &arObject;
		return *this;
	}

	template class Ptr<Render::GradientData>;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_GradientData_operator_assign

// @f4 0x14224c150  Scaleform/kernel/SF_RefCount.h:462
struct RefTarget {
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct RefHolder {
    RefTarget* target;
};

RefHolder* Scaleform_Ptr_Scaleform_Render_ImageBase_operator_assign_AS3_Obj_Display_All(RefHolder* holder, RefTarget* value)
{
    RefTarget* current = holder->target;
    if (current)
        current->Release();
    holder->target = value;
    return holder;
}

// @f4 0x14224c190  Scaleform/kernel/SF_RefCount.h:455
struct ManagedObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
};

struct ObjectSlot
{
    ManagedObject* object;
};

ObjectSlot* Scaleform_Ptr_Scaleform_Render_ImageBase_operator_assign_AS3_Obj_Display_All_2(ObjectSlot* slot, ManagedObject* object)
{
    if (object)
        object->unknown008();
    ManagedObject* previous = slot->object;
    if (previous)
        previous->unknown010();
    slot->object = object;
    return slot;
}

// @f4 0x14224c1f0  Scaleform/gfx/as3/abc/as3_abc_type.h:201
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_fl_system_ApplicationDomain_Pickable {
// src: PC_PDB_2019 0x14224c1f0
// Scaleform AS3 SPtr<ApplicationDomain>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_system
{
class ApplicationDomain : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl_system::ApplicationDomain>& SPtr<Instances::fl_system::ApplicationDomain>::operator=(Pickable<Instances::fl_system::ApplicationDomain> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_fl_system_ApplicationDomain_Pickable

// @f4 0x14224c250  Scaleform/gfx/as3/abc/as3_abc_type.h:193
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Instances_fl_display_BitmapData {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Instances_fl_display_BitmapData

// @f4 0x14224c2c0  Scaleform/gfx/as3/abc/as3_abc_type.h:201
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_fl_display_BitmapData_Pickable {
// src: PC_PDB_2019 0x14224c2c0
// Scaleform AS3 SPtr<BitmapData>::operator=(Pickable): takes over the picked pointer, releasing the current one first
// (a tagged pointer only loses its tag).

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }

    T* pV;
};

namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void Release() const
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    mutable unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_display
{
class BitmapData : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr& operator=(Pickable<T> v);

    SPtr& Pick(Pickable<T> v)
    {
        if (v.GetPtr() != pObject)
        {
            if (pObject)
            {
                if ((uintptr_t)pObject & 1)
                    pObject = (T*)((uintptr_t)pObject - 1);
                else
                    pObject->Release();
            }
            pObject = v.GetPtr();
        }
        return *this;
    }

    T* pObject;
};

template <>
SPtr<Instances::fl_display::BitmapData>& SPtr<Instances::fl_display::BitmapData>::operator=(Pickable<Instances::fl_display::BitmapData> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_fl_display_BitmapData_Pickable

// @f4 0x14224c340  Scaleform/gfx/as3/abc/as3_abc_type.h:193
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Graphics {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Graphics

// @f4 0x14224c3b0  Scaleform/gfx/as3/abc/as3_abc_type.h:193
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Loader {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Loader

// @f4 0x14224c420  Scaleform/gfx/as3/abc/as3_abc_type.h:193
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_LoaderInfo {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_LoaderInfo

// @f4 0x14224c4c0  Scaleform/gfx/as3/abc/as3_abc_type.h:193
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scene {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Scene

// @f4 0x14224c560  Scaleform/gfx/as3/abc/as3_abc_type.h:193
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_TextSnapshot {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int Stat>
			class RefCountBaseGC
			{
			public:
				void AddRef() { RefCount = (RefCount + 1) & 0x8FBFFFFF; }
				void Release()
				{
					if ((RefCount & 0x3FFFFF) != 0) {
						--RefCount;
						ReleaseInternal();
					}
				}
				uint8_t unk00[0x20];
				uint32_t RefCount;  // 20

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl { class Object : public RefCountBaseGC<328> {}; }
				namespace fl_text { class TextSnapshot : public fl::Object {}; }
			}

			template <class T>
			class SPtr
			{
			public:
				SPtr(const SPtr& other) : pObject(other.pObject)
				{
					if (pObject)
						pObject->AddRef();
				}
				~SPtr()
				{
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
				T* GetPtr() const { return pObject; }
				SPtr& operator=(const SPtr& other);
				T* pObject;
			};

			// src: PC_PDB_2019 0x14224c560
			template <>
			SPtr<Instances::fl_text::TextSnapshot>& SPtr<Instances::fl_text::TextSnapshot>::operator=(const SPtr<Instances::fl_text::TextSnapshot>& other)
			{
				if (&other != this) {
					if (other.pObject)
						other.pObject->AddRef();
					if (pObject) {
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<Instances::fl_text::TextSnapshot*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
					pObject = other.pObject;
				}
				return *this;
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_TextSnapshot

// @f4 0x14224c5d0  Scaleform/gfx/as3/abc/as3_abc_type.h:193
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Transform {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Transform

// @f4 0x14224c680
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_operator_assign {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_Value_Assign_AS3_All(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_operator_assign(Object2* apArg1, Object* apArg2)
{
    Scaleform_GFx_AS3_Value_Assign_AS3_All(apArg1, apArg2);
    apArg1->m20 = apArg2->m20;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_operator_assign

// @f4 0x14224c8e0
namespace ns_Scaleform_GFx_AS3_PtrReleaseProxy_328_scalar_deleting_dtor {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    Object2* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void* Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void* Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*, int);
void* Scaleform_RefCountNTSImpl_Release(void*);

void* Scaleform_GFx_AS3_PtrReleaseProxy_328_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m20, apArg2);
    }
    if (apArg1->m18 != 0)
    {
        if ((((unsigned __int64)apArg1->m18) & 1) != 0)
        {
            apArg1->m18 = (Object2*)((uint8_t*)apArg1->m18 - 1);
        }
        else
        {
            if ((apArg1->m18->m20 & 0x3fffff) != 0)
            {
                void* value3 = apArg1->m18;
                apArg1->m18->m20 = apArg1->m18->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3);
            }
        }
    }
    if (apArg1->m10 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m10);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_PtrReleaseProxy_328_scalar_deleting_dtor

// @f4 0x14224c970
namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_PtrReleaseProxy {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(void*, int);

void* Scaleform_RefCountBase_scalar_deleting_dtor_PtrReleaseProxy(void* apArg1, int apArg2)
{
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_RefCountBase_scalar_deleting_dtor_PtrReleaseProxy

// @f4 0x14224c9b0
namespace ns_Scaleform_GFx_AS3_AS3ByteArray_DIPixelProvider_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_Render_DIPixelProvider_vftable;

struct AS3ByteArray_DIPixelProvider {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
AS3ByteArray_DIPixelProvider *Scaleform_GFx_AS3_AS3ByteArray_DIPixelProvider_scalar_deleting_dtor(AS3ByteArray_DIPixelProvider *object, unsigned char flags)
{
    object->vftable = &Scaleform_Render_DIPixelProvider_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_AS3ByteArray_DIPixelProvider_scalar_deleting_dtor

// @f4 0x14224c9e0
namespace ns_Scaleform_GFx_AS3_AS3Vectoruint_DIPixelProvider_scalar_deleting_dtor {
struct AS3Vectoruint_DIPixelProvider;

struct AS3Vectoruint_DIPixelProvider
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DIPixelProvider_vftable[];
void operator_delete_BGSAIWorldLocation(AS3Vectoruint_DIPixelProvider*, unsigned char);

void* Scaleform_GFx_AS3_AS3Vectoruint_DIPixelProvider_scalar_deleting_dtor(AS3Vectoruint_DIPixelProvider* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_DIPixelProvider_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_AS3Vectoruint_DIPixelProvider_scalar_deleting_dtor

// @f4 0x14224ca10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_AVM1Movie_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_AVM1Movie_scalar_deleting_dtor

// @f4 0x14224ca80
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_scalar_deleting_dtor

// @f4 0x14224cac0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_scalar_deleting_dtor

// @f4 0x14224cb00
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ActionScriptVersion_scalar_deleting_dtor

// @f4 0x14224cb70
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_ActionScriptVersion_scalar_deleting_dtor

// @f4 0x14224cbb0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Bitmap_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Bitmap_scalar_deleting_dtor

// @f4 0x14224cc20
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_scalar_deleting_dtor

// @f4 0x14224ccd0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapData_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapData_scalar_deleting_dtor

// @f4 0x14224cd40
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_scalar_deleting_dtor

// @f4 0x14224cd80
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_scalar_deleting_dtor {

struct RefCountVImpl
{
    virtual void first();
    virtual void second();
    virtual void third();
};

struct GlobalVTable
{
    char m_pad[0x60];
    void (*m_method)(void* self, void* arg);
};

struct GlobalObj
{
    GlobalVTable* m_vtable;
};

extern char Scaleform_GFx_AS3_Instances_fl_display_BitmapData_vftable[];
extern GlobalObj* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_Resource_Release(Resource* resource);
extern "C" void Scaleform_GFx_AS3_Instance_dtor(void* value);

class BitmapData
{
public:
    void* destroy(unsigned int flags);

    void** m_vtable;
    char m_pad8[0x38];
    Resource* m_40;
    Resource* m_48;
    Resource* m_50;
};

// src: PC_PDB_2019 0x14224cd80
void* BitmapData::destroy(unsigned int flags)
{
    m_vtable = (void**)Scaleform_GFx_AS3_Instances_fl_display_BitmapData_vftable;
    if (m_50)
        Scaleform_GFx_Resource_Release(m_50);
    if (m_48)
        ((RefCountVImpl*)m_48)->third();
    if (m_40)
        Scaleform_GFx_Resource_Release(m_40);
    Scaleform_GFx_AS3_Instance_dtor(this);
    if (flags & 1)
    {
        GlobalObj* global = Scaleform_Memory_pGlobalHeap;
        global->m_vtable->m_method(global, this);
    }
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_BitmapData_scalar_deleting_dtor

// @f4 0x14224cdf0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BitmapDataChannel_scalar_deleting_dtor

// @f4 0x14224ce60
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_BitmapDataChannel_scalar_deleting_dtor

// @f4 0x14224cea0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_BlendMode_scalar_deleting_dtor

// @f4 0x14224cf10
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_BlendMode_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_BlendMode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_BlendMode_scalar_deleting_dtor

// @f4 0x14224cf50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_CapsStyle_scalar_deleting_dtor

// @f4 0x14224cfc0
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_CapsStyle_scalar_deleting_dtor

// @f4 0x14224d000
namespace ns_Scaleform_Render_DIPixelProvider_scalar_deleting_dtor {
struct DIPixelProvider;

struct DIPixelProvider
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_Render_DIPixelProvider_vftable[];
void operator_delete_BGSAIWorldLocation(DIPixelProvider*, unsigned char);

void* Scaleform_Render_DIPixelProvider_scalar_deleting_dtor(DIPixelProvider* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_Render_DIPixelProvider_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_Render_DIPixelProvider_scalar_deleting_dtor

// @f4 0x14224d030
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_scalar_deleting_dtor {
void FreeDefaultAlignedAllocation(void* apMemory);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class MovieClip
{
public:
    class FrameScript
    {
    public:
        class Descr
        {
        public:
            ~Descr();
            static void operator delete(void* apMemory) { FreeDefaultAlignedAllocation(apMemory); }

            Value Method;                   // +0x00
            unsigned int Frame;             // +0x20
        };
    };
};
}
}
}
}
}

// src: PC_PDB_2019 0x14224d030
Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr::~Descr()
{
    if ((Method.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Method.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&Method);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&Method);
    }
}

void DeleteDescr(Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr* apDescr)
{
    delete apDescr;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Descr_scalar_deleting_dtor

// @f4 0x14224d080
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObject_scalar_deleting_dtor

// @f4 0x14224d0f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_scalar_deleting_dtor

// @f4 0x14224d130
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_scalar_deleting_dtor

// @f4 0x14224d170
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObjectContainer_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_DisplayObjectContainer_scalar_deleting_dtor

// @f4 0x14224d1e0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_scalar_deleting_dtor

// @f4 0x14224d220
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_scalar_deleting_dtor {
struct DisplayObjectContainer;
struct Object2;
struct MemoryHeap;

struct DisplayObjectContainer
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable[];
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_scalar_deleting_dtor(DisplayObjectContainer* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
        }
        else
        {
            if ((apArg1->m70->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m70;
                apArg1->m70->m20 = apArg1->m70->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_scalar_deleting_dtor

// @f4 0x14224d2a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_FrameLabel_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_FrameLabel_scalar_deleting_dtor

// @f4 0x14224d310
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_scalar_deleting_dtor

// @f4 0x14224d350
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_scalar_deleting_dtor {
struct Owner;

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t count;
};

struct FrameLabel
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    ASStringNode* sub;
};

struct MemoryHeap
{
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
    virtual void unk60(void* object);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);
void Scaleform_GFx_AS3_Instance_dtor(Owner*);

FrameLabel* Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_scalar_deleting_dtor(FrameLabel* object, uint32_t flags)
{
    ASStringNode* sub = object->sub;
    if (--sub->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)sub);
    Scaleform_GFx_AS3_Instance_dtor((Owner*)object);
    if ((uint8_t)flags & 1)
        Scaleform_Memory_pGlobalHeap->unk60(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_scalar_deleting_dtor

// @f4 0x14224d3a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GradientType_scalar_deleting_dtor

// @f4 0x14224d410
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_GradientType_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_GradientType_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_GradientType_scalar_deleting_dtor

// @f4 0x14224d450
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Graphics_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Graphics_scalar_deleting_dtor

// @f4 0x14224d4c0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_scalar_deleting_dtor

// @f4 0x14224d500
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_scalar_deleting_dtor {
struct Graphics;
struct MemoryHeap;

struct Graphics
{
    uint8_t pad0[0x40];
    void* pDrawing; // +0x40
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_RefCountNTSImpl_Release(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_display_Graphics_scalar_deleting_dtor(Graphics* apArg1, int apArg2)
{
    if (apArg1->pDrawing != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->pDrawing, apArg2);
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Graphics_scalar_deleting_dtor

// @f4 0x14224d550
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPath_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPath_scalar_deleting_dtor

// @f4 0x14224d5c0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_scalar_deleting_dtor

// @f4 0x14224d600
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_scalar_deleting_dtor

// @f4 0x14224d640
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathCommand_scalar_deleting_dtor

// @f4 0x14224d6b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathCommand_scalar_deleting_dtor

// @f4 0x14224d6f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_GraphicsPathWinding_scalar_deleting_dtor

// @f4 0x14224d760
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_GraphicsPathWinding_scalar_deleting_dtor

// @f4 0x14224d7a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IBitmapDrawable_scalar_deleting_dtor

// @f4 0x14224d810
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsData_scalar_deleting_dtor

// @f4 0x14224d880
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_IGraphicsPath_scalar_deleting_dtor

// @f4 0x14224d8f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InteractiveObject_scalar_deleting_dtor

// @f4 0x14224d960
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_scalar_deleting_dtor

// @f4 0x14224d9a0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_scalar_deleting_dtor {
struct InteractiveObject;
struct Object2;
struct MemoryHeap;

struct InteractiveObject
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable[];
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_scalar_deleting_dtor(InteractiveObject* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
        }
        else
        {
            if ((apArg1->m70->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m70;
                apArg1->m70->m20 = apArg1->m70->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_scalar_deleting_dtor

// @f4 0x14224da20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_InterpolationMethod_scalar_deleting_dtor

// @f4 0x14224da90
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_InterpolationMethod_scalar_deleting_dtor

// @f4 0x14224dad0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_JointStyle_scalar_deleting_dtor

// @f4 0x14224db40
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_JointStyle_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_JointStyle_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_JointStyle_scalar_deleting_dtor

// @f4 0x14224db80
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LineScaleMode_scalar_deleting_dtor

// @f4 0x14224dbf0
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_LineScaleMode_scalar_deleting_dtor

// @f4 0x14224dc30
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Loader_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Loader_scalar_deleting_dtor

// @f4 0x14224dca0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_scalar_deleting_dtor

// @f4 0x14224dce0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_display_Loader_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_display_Loader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_display_Loader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_scalar_deleting_dtor

// @f4 0x14224dd20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LoaderInfo_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_LoaderInfo_scalar_deleting_dtor

// @f4 0x14224dd90
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_LoaderInfo_scalar_deleting_dtor

// @f4 0x14224ddd0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_scalar_deleting_dtor

// @f4 0x14224de10
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_scalar_deleting_dtor

// @f4 0x14224de50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MorphShape_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MorphShape_scalar_deleting_dtor

// @f4 0x14224dec0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_scalar_deleting_dtor

// @f4 0x14224df00
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MorphShape_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_display_MorphShape_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MorphShape_scalar_deleting_dtor

// @f4 0x14224df40
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MovieClip_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_MovieClip_scalar_deleting_dtor

// @f4 0x14224dfb0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_scalar_deleting_dtor

// @f4 0x14224dff0
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_scalar_deleting_dtor {
extern "C" void* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Clear(void* object);
extern "C" void Scaleform_GFx_AS3_Instances_fl_display_Sprite_dtor(void* object);

struct MemoryHeap
{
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
    virtual void unk60(void* object);
};

void* Scaleform_GFx_AS3_Instances_fl_display_MovieClip_scalar_deleting_dtor(void* object, uint32_t flags)
{
    Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Clear((uint8_t*)object + 0x80);
    Scaleform_GFx_AS3_Instances_fl_display_Sprite_dtor(object);
    if (flags & 1)
    {
        MemoryHeap* manager = (MemoryHeap*)Scaleform_Memory_pGlobalHeap;
        manager->unk60(object);
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_scalar_deleting_dtor

// @f4 0x14224e040
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_PixelSnapping_scalar_deleting_dtor

// @f4 0x14224e0b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_PixelSnapping_scalar_deleting_dtor

// @f4 0x14224e0f0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SWFVersion_scalar_deleting_dtor

// @f4 0x14224e160
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_SWFVersion_scalar_deleting_dtor

// @f4 0x14224e1a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Scene_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Scene_scalar_deleting_dtor

// @f4 0x14224e210
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_scalar_deleting_dtor

// @f4 0x14224e250
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Scene_scalar_deleting_dtor {
struct Scene;
struct MemoryHeap;

struct Scene
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_RefCountNTSImpl_Release(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_display_Scene_scalar_deleting_dtor(Scene* apArg1, int apArg2)
{
    if (apArg1->m48 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(apArg1->m48, apArg2);
    }
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Scene_scalar_deleting_dtor

// @f4 0x14224e2a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shader_scalar_deleting_dtor

// @f4 0x14224e310
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_ShaderData_scalar_deleting_dtor

// @f4 0x14224e380
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shape_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Shape_scalar_deleting_dtor

// @f4 0x14224e3f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_scalar_deleting_dtor

// @f4 0x14224e430
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Shape_scalar_deleting_dtor {
struct Object;
struct Object2;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_Shape_vftable[];
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_Shape_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_Shape_vftable;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
        }
        else
        {
            if ((apArg1->m70->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m70;
                apArg1->m70->m20 = apArg1->m70->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Shape_scalar_deleting_dtor

// @f4 0x14224e4b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SimpleButton_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SimpleButton_scalar_deleting_dtor

// @f4 0x14224e520
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_scalar_deleting_dtor

// @f4 0x14224e560
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_scalar_deleting_dtor

// @f4 0x14224e5a0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_SpreadMethod_scalar_deleting_dtor

// @f4 0x14224e610
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_SpreadMethod_scalar_deleting_dtor

// @f4 0x14224e650
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Sprite_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Sprite_scalar_deleting_dtor

// @f4 0x14224e6c0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_scalar_deleting_dtor

// @f4 0x14224e700
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Instances_fl_display_Sprite_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_display_Sprite_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Instances_fl_display_Sprite_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_scalar_deleting_dtor

// @f4 0x14224e740
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Stage_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct StageClassTraits;
struct Object2;
struct MemoryHeap;

struct StageClassTraits
{
    uint8_t pad0[0xc8];
    Object2* mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void* Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void* Scaleform_GFx_AS3_Traits_dtor(void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);

// src: PC_PDB_2019 0x14224e740 (Scaleform::GFx::AS3::ClassTraits::fl_display::Stage scalar deleting destructor)
void* StageClassTraits_ScalarDeletingDestructor(StageClassTraits* self, int flags)
{
    if (self->mc8 != 0)
    {
        if ((((unsigned __int64)self->mc8) & 1) != 0)
        {
            self->mc8 = (Object2*)((uint8_t*)self->mc8 - 1);
        }
        else
        {
            if ((self->mc8->m20 & 0x3fffff) != 0)
            {
                void* value2 = self->mc8;
                self->mc8->m20 = self->mc8->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, flags);
            }
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if ((flags & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_Stage_scalar_deleting_dtor

// @f4 0x14224e7b0
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_Stage_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_Stage_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_Stage_scalar_deleting_dtor

// @f4 0x14224e7f0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_scalar_deleting_dtor

// @f4 0x14224e830
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_scalar_deleting_dtor {
struct Stage;
struct Object2;
struct MemoryHeap;

struct Stage
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    Object2* m70; // +0x70
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable[];
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*, int);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_Stage_scalar_deleting_dtor(Stage* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;
    if (apArg1->m70 != 0)
    {
        if ((((unsigned __int64)apArg1->m70) & 1) != 0)
        {
            apArg1->m70 = (Object2*)((uint8_t*)apArg1->m70 - 1);
        }
        else
        {
            if ((apArg1->m70->m20 & 0x3fffff) != 0)
            {
                void* value2 = apArg1->m70;
                apArg1->m70->m20 = apArg1->m70->m20 - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value2, apArg2);
            }
        }
    }
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Stage_scalar_deleting_dtor

// @f4 0x14224e8b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageAlign_scalar_deleting_dtor

// @f4 0x14224e920
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageAlign_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_StageAlign_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageAlign_scalar_deleting_dtor

// @f4 0x14224e960
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageDisplayState_scalar_deleting_dtor

// @f4 0x14224e9d0
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageDisplayState_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_StageDisplayState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageDisplayState_scalar_deleting_dtor

// @f4 0x14224ea10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageQuality_scalar_deleting_dtor

// @f4 0x14224ea80
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageQuality_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_StageQuality_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageQuality_scalar_deleting_dtor

// @f4 0x14224eac0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_scalar_deleting_dtor {
extern "C" ScaleformHeap* Scaleform_Memory_pGlobalHeap;
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t unk00[0xc8];
    RCntPtr* ptrC8;
};

Traits* target(Traits* self, uint32_t flags) {
    RCntPtr* p = self->ptrC8;
    if (p) {
        if (reinterpret_cast<uintptr_t>(p) & 1) {
            self->ptrC8 = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(p) - 1);
        } else if ((p->refCount20 & 0x3fffff) != 0) {
            --p->refCount20;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
        }
    }
    Scaleform_GFx_AS3_Traits_dtor(self);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(self);
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_display_StageScaleMode_scalar_deleting_dtor

// @f4 0x14224eb30
namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageScaleMode_scalar_deleting_dtor {
struct MemoryHeap;

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Scaleform_GFx_AS3_Class_dtor(void*, int);

void* Scaleform_GFx_AS3_Classes_fl_display_StageScaleMode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_display_StageScaleMode_scalar_deleting_dtor

// @f4 0x14224ef30  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:242
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_AS3Constructor {
extern "C" const char str_flash_display_DisplayObject[];  // "flash.display.DisplayObject"

// Type layouts from the project's symbol data; offsets are the ones the code reads.
struct VMAppDomain;

struct VM {
    char pad0[0x1A0];
    VMAppDomain* CurrentDomain;
};

struct Traits {
    char pad0[0x80];
    VM* pVM;
};

struct DisplayObject {
    char pad0[0x6D];
    unsigned char AvmObjOffset;
    char pad6E[0x12];
};

struct AvmButton {
    char opaque;
};

struct StateObject {
    char pad0[0x60];
    DisplayObject* pLower;
};

struct Value {
    char pad0[0x10];
    StateObject* pState;
    char pad18[0x8];
};

struct SimpleButton {
    char pad0[0x28];
    Traits* pTraits;
    char pad30[0x30];
    DisplayObject* pDispObj;
    char pad68[0x38];
};

extern "C" bool Scaleform_GFx_AS3_VM_IsOfType(VM* vm, const Value& value, const char* typeName, VMAppDomain* domain);
extern "C" void Scaleform_GFx_AS3_AvmButton_SetUpStateObject(AvmButton* button, DisplayObject* object);
extern "C" void Scaleform_GFx_AS3_AvmButton_SetOverStateObject(AvmButton* button, DisplayObject* object);
extern "C" void Scaleform_GFx_AS3_AvmButton_SetDownStateObject(AvmButton* button, DisplayObject* object);
extern "C" void Scaleform_GFx_AS3_AvmButton_SetHitStateObject(AvmButton* button, DisplayObject* object);

extern "C" void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_AS3Constructor(SimpleButton* thisPtr, unsigned int argc, const Value* argv)
{
    AvmButton* hitButton = nullptr;

    if (argc >= 1 && Scaleform_GFx_AS3_VM_IsOfType(thisPtr->pTraits->pVM, argv[0], str_flash_display_DisplayObject, thisPtr->pTraits->pVM->CurrentDomain))
    {
        DisplayObject* state = argv[0].pState->pLower;
        DisplayObject* displayObject = thisPtr->pDispObj;
        Scaleform_GFx_AS3_AvmButton_SetUpStateObject(displayObject == nullptr ? nullptr : (AvmButton*)((char*)displayObject + (unsigned __int64)displayObject->AvmObjOffset * 4), state);
    }

    if (argc >= 2 && Scaleform_GFx_AS3_VM_IsOfType(thisPtr->pTraits->pVM, argv[1], str_flash_display_DisplayObject, thisPtr->pTraits->pVM->CurrentDomain))
    {
        DisplayObject* state = argv[1].pState->pLower;
        DisplayObject* displayObject = thisPtr->pDispObj;
        Scaleform_GFx_AS3_AvmButton_SetOverStateObject(displayObject == nullptr ? nullptr : (AvmButton*)((char*)displayObject + (unsigned __int64)displayObject->AvmObjOffset * 4), state);
    }

    if (argc >= 3 && Scaleform_GFx_AS3_VM_IsOfType(thisPtr->pTraits->pVM, argv[2], str_flash_display_DisplayObject, thisPtr->pTraits->pVM->CurrentDomain))
    {
        DisplayObject* state = argv[2].pState->pLower;
        DisplayObject* displayObject = thisPtr->pDispObj;
        Scaleform_GFx_AS3_AvmButton_SetDownStateObject(displayObject == nullptr ? nullptr : (AvmButton*)((char*)displayObject + (unsigned __int64)displayObject->AvmObjOffset * 4), state);
    }

    if (argc >= 4 && Scaleform_GFx_AS3_VM_IsOfType(thisPtr->pTraits->pVM, argv[3], str_flash_display_DisplayObject, thisPtr->pTraits->pVM->CurrentDomain))
    {
        DisplayObject* state = argv[3].pState->pLower;
        DisplayObject* displayObject = thisPtr->pDispObj;
        if (displayObject != nullptr)
            hitButton = (AvmButton*)((char*)displayObject + (unsigned __int64)displayObject->AvmObjOffset * 4);
        Scaleform_GFx_AS3_AvmButton_SetHitStateObject(hitButton, state);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_AS3Constructor

// @f4 0x14224f0a0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:340
extern void Scaleform_GFx_AS3_AvmSprite_CreateChildren(uint64_t);

void Scaleform_GFx_AS3_Instances_fl_display_Sprite_AS3Constructor(int64_t self)
{
  Scaleform_GFx_AS3_AvmSprite_CreateChildren((uint64_t)(*(int64_t *)(self + 0x60) +
                (uint64_t)*(uint8_t *)(*(int64_t *)(self + 0x60) + 0x6d) * 4));
  return;
}

// @f4 0x14224f0c0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:741
void Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(void* self);
void Scaleform_GFx_DisplayObjectBase_InvalidateHitResult(void* self);
void Scaleform_GFx_DrawingContext_AcquirePath(void* self, uint8_t flag);

struct Controller {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* target;
    void* state;
};

void Scaleform_GFx_AS3_Instances_fl_display_Graphics_AcquirePath(Controller* controller, uint8_t flag)
{
    void* state = controller->state;
    uint8_t savedFlag = flag;
    Scaleform_GFx_DisplayObjectBase_SetDirtyFlag(state);
    Scaleform_GFx_DisplayObjectBase_InvalidateHitResult(controller->state);
    Scaleform_GFx_DrawingContext_AcquirePath(controller->target, savedFlag);
}

// @f4 0x14224f100  Scaleform/gfx/as3/as3_gc.h:797
namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_AddDelayedReleaseProxy {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x98];
    void* m98; // +0x98
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void* Scaleform_RefCountImpl_AddRef(void*);
void* Scaleform_RefCountImpl_Release(void*);

void Scaleform_GFx_AS3_RefCountCollector_328_AddDelayedReleaseProxy(Object* apArg1, Object2* preleaseProxy)
{
    if (preleaseProxy != 0)
    {
        if (apArg1->m98 == 0)
        {
            Scaleform_RefCountImpl_AddRef(preleaseProxy);
            if (apArg1->m98 != 0)
            {
                Scaleform_RefCountImpl_Release(apArg1->m98);
            }
            apArg1->m98 = preleaseProxy;
            if (preleaseProxy->m20 != 0)
            {
                Scaleform_RefCountImpl_Release(preleaseProxy->m20);
            }
            preleaseProxy->m20 = 0;
            return;
        }
        Scaleform_RefCountImpl_AddRef(apArg1->m98);
        if (preleaseProxy->m20 != 0)
        {
            Scaleform_RefCountImpl_Release(preleaseProxy->m20);
        }
        preleaseProxy->m20 = apArg1->m98;
        Scaleform_RefCountImpl_AddRef(preleaseProxy);
        if (apArg1->m98 != 0)
        {
            Scaleform_RefCountImpl_Release(apArg1->m98);
        }
        apArg1->m98 = preleaseProxy;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_RefCountCollector_328_AddDelayedReleaseProxy

// @f4 0x14224f3f0  Scaleform/gfx/as3/as3_value.h:519
namespace ns_Scaleform_GFx_AS3_Value_Assign_long {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    void Assign(long v);

private:
    enum Kind
    {
        kInteger = 2,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(long v) : VInt(v) {}
        long VInt;
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x14224f3f0
void Value::Assign(long v)
{
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags = (Flags & ~kKindMask) | kInteger;
    const VU number(v);
    value = number;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_long

// @f4 0x14224f450  Scaleform/gfx/as3/as3_value.h:536
namespace ns_Scaleform_GFx_AS3_Value_Assign_ulong {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    void Assign(unsigned long v);

private:
    enum Kind
    {
        kUnsignedInteger = 3,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(unsigned long v) : VUInt(v) {}
        unsigned long VUInt;
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x14224f450
void Value::Assign(unsigned long v)
{
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags = (Flags & ~kKindMask) | kUnsignedInteger;
    const VU number(v);
    value = number;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_ulong

// @f4 0x14224f4b0  Scaleform/gfx/as3/as3_value.h:572
namespace ns_Scaleform_GFx_AS3_Value_Assign_double {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class Value
{
public:
    void Assign(double v);

private:
    enum Kind
    {
        kNumber = 4,
        kLastPrimitive = 9,
        kKindMask = 0x1f
    };

    union Extra
    {
        void* pointer;
        uint64_t bits;
    };

    union VU
    {
        explicit VU(double number) : VNumber(number) {}
        double VNumber;
        double words[2];
    };

    void ReleaseWeakRef();

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

// src: PC_PDB_2019 0x14224f4b0
void Value::Assign(double v)
{
    const VU number(v);
    const unsigned long flags = Flags;
    const Kind kind = static_cast<Kind>(flags & kKindMask);
    if (kind > kLastPrimitive)
    {
        if (static_cast<unsigned char>(flags >> 9) & 1)
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags = (Flags & ~kKindMask) | kNumber;
    value = number;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Assign_double

// @f4 0x14224f530  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:881
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Clear {
struct FrameScriptEntry {
    uint32_t flags;
    uint8_t pad04[0x24];
};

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
    virtual void onDone(uint8_t* data);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(FrameScriptEntry* entry, uint32_t kind) throw();
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* value) throw();

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value_24f530 {
public:
    void ReleaseWeakRef();
};

namespace Instances {
namespace fl_display {
namespace MovieClip {

class FrameScript {
public:
    void Clear();

    uint8_t* pData;
    uint16_t DescrCnt;
    uint16_t FrameCnt;
};

}}}}}}

// src: PC_PDB_2019 0x14224f530
void Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Clear()
{
    uint8_t* data = pData;
    if (data == 0)
        return;

    int offset = ((FrameCnt + 31) / 32) * 4;
    FrameScriptEntry* entries = (FrameScriptEntry*)(data + offset);

    for (uint32_t index = 0; index < DescrCnt; ++index) {
        FrameScriptEntry* entry = &entries[index];
        uint32_t flags = entry->flags;
        uint32_t kind = flags & 31;
        if ((signed char)kind > 9) {
            uint8_t bit = (uint8_t)(flags >> 9);
            if ((bit & 1) != 0)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(entry);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(entry, kind);
        }
    }

    Scaleform_Memory_pGlobalHeap->onDone(pData);
    pData = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Clear

// @f4 0x14224f600  Scaleform/kernel/sf_alg.h:151
struct Entry { unsigned char unknown[0x20]; unsigned key; };

bool Scaleform_Alg_OperatorLess_Compare(const Entry* left, const Entry* right)
{
    return left->key < right->key;
}

// @f4 0x14224f6c0  Scaleform/kernel/sf_allocator.h:338
namespace ns_Scaleform_ConstructorMov_Scaleform_String_ConstructArray {
extern void Scaleform_String_ctor_SF_String_2(uint64_t);

void Scaleform_ConstructorMov_Scaleform_String_ConstructArray(int64_t p,int64_t count)
{
  if (count != 0) {
    do {
      if (p != 0) {
        Scaleform_String_ctor_SF_String_2((uint64_t)(p));
      }
      p = p + 8;
      count = count + -1;
    } while (count != 0);
  }
  return;
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_String_ConstructArray

// @f4 0x14224f700  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:628
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_CreateFakeScene {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    uint8_t pad30[0x30];
    Object5* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x1a0];
    void* m1a0; // +0x1a0
};

struct Object4
{
    Object6* m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object6
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
};

struct StackObj30
{
    void* m0; // +0x0
    __int64 m8; // +0x8
};

extern unsigned char str_flash_display_Scene[];
void* Scaleform_GFx_AS3_VM_GetClass(void*, void*, void*);
void* Scaleform_GFx_AS3_ASVM_constructInstance(void*, void*, void*, int, __int64);
void* Scaleform_RefCountNTSImpl_Release(void*);

void* Scaleform_GFx_AS3_Instances_fl_display_MovieClip_CreateFakeScene(Object* apArg1, Object4* apArg2)
{
    StackObj30 tmp;
    Object2* value = apArg1->m28;
    tmp.m8 = 0x13;
    Object3* value2 = value->m80;
    tmp.m0 = str_flash_display_Scene;
    void* result = Scaleform_GFx_AS3_VM_GetClass(value2, &tmp, value2->m1a0);
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_ASVM_constructInstance(value2, apArg2, result, 0, 0);
    void* value7 = apArg1->m60;
    Object6* value8 = apArg2->m0;
    if (apArg1->m60 != 0)
    {
        void* value5 = apArg1->m60;
        void* value6 = apArg2->m0;
        ++apArg1->m60->m8;
        value7 = value5;
        value8 = (Object6*)value6;
    }
    if (value8->m48 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(value8->m48);
    }
    value8->m48 = value7;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_CreateFakeScene

// @f4 0x142250350  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:246
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_CreateStageObject {

struct DisplayObject;
struct Traits;
struct ASMovieRootBase;
struct Loader;

struct MemoryHeap {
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
    virtual void* create(uint32_t size, int zero) = 0;
};

struct MovieImpl {
    uint8_t unk00[0x40];
    MemoryHeap* factory;
    void* parameter;
};

struct ASMovieRootBase {
    uint8_t unk00[0x10];
    MovieImpl* accessor;
};

struct Subsystem {
    uint8_t unk00[0x2d0];
    ASMovieRootBase* worker;
};

struct Traits {
    uint8_t unk00[0x80];
    Subsystem* subsystem;
};

struct DisplayObject {
    uint32_t entries[1];
    uint8_t unk04[0x69];
    uint8_t selector;
};

struct Loader {
    uint8_t unk00[0x28];
    Traits* source;
    uint8_t unk30[0x30];
    DisplayObject* cached;
};

DisplayObject* Scaleform_GFx_AS3_AvmLoader_ctor(void* created, ASMovieRootBase* context, void* parameter, int zero, uint32_t* flags);
void Scaleform_RefCountNTSImpl_Release(RefCounted*);
void Scaleform_GFx_AS3_AvmDisplayObj_AssignAS3Obj(void* target, Loader* owner);
void* Scaleform_GFx_AS3_Traits_GetAppDomain(Traits* source);
void Scaleform_GFx_AS3_AvmDisplayObj_SetAppDomain(void* target, void* value);
void Scaleform_GFx_AS3_MovieRoot_AddScriptableMovieClip(ASMovieRootBase* worker, DisplayObject* cached);

DisplayObject* Scaleform_GFx_AS3_Instances_fl_display_Loader_CreateStageObject(Loader* owner)
{
    if (owner->cached != 0)
        goto done;

    ASMovieRootBase* worker = owner->source->subsystem->worker;

    void* target;
    DisplayObject* result;

    void* created = worker->accessor->factory->create(0x160, 0);

    target = 0;
    if (created != 0) {
        uint32_t flags = 0x40000;
        void* parameter = worker->accessor->parameter;
        result = Scaleform_GFx_AS3_AvmLoader_ctor(created, worker, parameter, 0, &flags);
    } else {
        result = (DisplayObject*)target;
    }

    DisplayObject* previous = owner->cached;
    if (previous != 0)
        Scaleform_RefCountNTSImpl_Release((RefCounted*)previous);
    owner->cached = result;

    if (result != 0)
        target = &result->entries[result->selector];

    Scaleform_GFx_AS3_AvmDisplayObj_AssignAS3Obj(target, owner);
    Scaleform_GFx_AS3_AvmDisplayObj_SetAppDomain(target, Scaleform_GFx_AS3_Traits_GetAppDomain(owner->source));
    Scaleform_GFx_AS3_MovieRoot_AddScriptableMovieClip(worker, owner->cached);

done:
    return owner->cached;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_CreateStageObject

// @f4 0x142250440  Scaleform/gfx/as3/obj/display/as3_obj_display_shape.cpp:97
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Shape_CreateStageObject {
namespace Scaleform {

class RefCountNTSImpl {
public:
    void Release() const;
};

namespace GFx {

class ResourceId {
public:
    ResourceId(uint32_t id) : Id(id) {}
    ResourceId(const ResourceId& other) : Id(other.Id) {}
    uint32_t Id;
};

struct CharacterCreateInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class DisplayObject : public RefCountNTSImpl {
public:
    uint32_t unk00[0x1b];
    uint8_t unk6c;
    uint8_t AvmObjOffset;
};

class MovieDefImpl {
public:
    CharacterCreateInfo GetCharacterCreateInfo(ResourceId id);
};

class MovieImpl {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    MovieDefImpl* pMainMovieDef;
};

class ASSupport {
public:
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void v10() = 0;
    virtual void v18() = 0;
    virtual DisplayObject* CreateCharacterInstance(MovieImpl* pmovieImpl, const CharacterCreateInfo& ccinfo, void* pparent, ResourceId rid, uint32_t type) = 0;
};

class ASMovieRootBase {
public:
    uint64_t unk00;
    uint64_t unk08;
    MovieImpl* pMovieImpl;
    ASSupport* pASSupport;
};

namespace AS3 {

class VMAppDomain;
class Traits {
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    struct VM {
        uint64_t unk00[0x5a];
        ASMovieRootBase* pMovieRoot;
    };
    VM* pVM;

    VMAppDomain& GetAppDomain() const;
};

namespace Instances {
namespace fl_display {

class DisplayObject {
public:
    virtual GFx::DisplayObject* CreateStageObject();
    uint64_t unk08, unk10, unk18, unk20;
    Traits* pTraits;
    uint64_t unk30, unk38, unk40, unk48, unk50, unk58;
    GFx::DisplayObject* pDispObj;
};

class Shape : public DisplayObject {
protected:
    virtual GFx::DisplayObject* CreateStageObject();
};

} // namespace fl_display
} // namespace Instances

class AvmDisplayObj {
public:
    void AssignAS3Obj(Instances::fl_display::DisplayObject* pas3obj);
    void SetAppDomain(VMAppDomain& appDomain);
};

namespace Instances {
namespace fl_display {

// src: PC_PDB_2019 0x142250440
GFx::DisplayObject* Shape::CreateStageObject() {
    if (!pDispObj) {
        ASMovieRootBase* proot = pTraits->pVM->pMovieRoot;
        CharacterCreateInfo ccinfo = proot->pMovieImpl->pMainMovieDef->GetCharacterCreateInfo(ResourceId(0x10004));
        GFx::DisplayObject* pobj = proot->pASSupport->CreateCharacterInstance(
            proot->pMovieImpl, ccinfo, 0, ResourceId(0x10001), 1);

        if (pDispObj) {
            pDispObj->Release();
        }
        pDispObj = pobj;

        AvmDisplayObj* pavm = reinterpret_cast<AvmDisplayObj*>(pobj);
        if (pobj) {
            pavm = reinterpret_cast<AvmDisplayObj*>(&pobj->unk00[pobj->AvmObjOffset]);
        }
        pavm->AssignAS3Obj(this);
        pavm->SetAppDomain(pTraits->GetAppDomain());
    }
    return pDispObj;
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Shape_CreateStageObject

// @f4 0x142250520  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:284
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_CreateStageObject {
// src: PC_PDB_2019 0x142250520 (function name)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class template, member pObject, the assignment from a reference, which takes over a
    // reference the caller already holds)
    template <class ObjT>
    class Ptr
    {
    public:
        Ptr& operator=(ObjT& src)
        {
            if (pObject)
                pObject->Release();
            pObject = &src;
            return *this;
        }

        ObjT* GetPtr() const { return pObject; }
        operator ObjT*() const { return pObject; }

        ObjT* pObject;
    };

    // src: PDB 1.10.155 (class, Release)
    class RefCountNTSImpl
    {
    public:
        void Release() const;
    };

    namespace GFx
    {
        class CharacterDef;
        class Resource;
        class MovieImpl;
        class MovieDefImpl;

        // src: PDB 1.10.155 (class, member Id, the constructors; the default id is the invalid-id literal 0x40000)
        class ResourceId
        {
        public:
            ResourceId() : Id(0x40000) {}
            ResourceId(const ResourceId& other) : Id(other.Id) {}
            ResourceId(unsigned long id) : Id(id) {}

            unsigned long Id;
        };

        // src: PDB 1.10.155 (struct, members, the default constructor)
        struct CharacterCreateInfo
        {
            CharacterCreateInfo() : pCharDef(0), pBindDefImpl(0), pResource(0) {}

            CharacterDef* pCharDef;
            MovieDefImpl* pBindDefImpl;
            Resource* pResource;
        };

        // src: PDB 1.10.155 (class, GetCharacterCreateInfo); the members are one gap
        class MovieDefImpl
        {
        public:
            CharacterCreateInfo GetCharacterCreateInfo(ResourceId rid);

        private:
            unsigned char unknown000[0x40];
        };

        // src: PDB 1.10.155 (class, base, member AvmObjOffset); the members before it are one gap
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            unsigned char unknown000[0x6d];
            unsigned char AvmObjOffset;
            unsigned char unknown06e[2];
        };

        // src: PDB 1.10.155 (class, base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (class, base)
        class InteractiveObject : public DisplayObject
        {
        };

        // src: PDB 1.10.155 (class, base, CreateCharacters)
        class Button : public InteractiveObject
        {
        public:
            void CreateCharacters();
        };

        // src: PDB 1.10.155 (class, the virtual slots up to CreateCharacterInstance; the first four named by the PDB, the types of
        // their parameters are incomplete here)
        class ASSupport
        {
        public:
            virtual ~ASSupport();
            virtual void CreateMovie(void* memoryContext) = 0;
            virtual void CreateASIMEManager() = 0;
            virtual void CreateMemoryContext() = 0;
            virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl* proot, const CharacterCreateInfo& ccinfo, InteractiveObject* parent,
                                                               ResourceId rid, int type) = 0;

            unsigned char unknown008[0x10];
        };

        // src: PDB 1.10.155 (class, members pMovieImpl and pASSupport, GetMovieImpl, GetASSupport); the members before them are one gap
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }
            ASSupport* GetASSupport() const { return pASSupport; }

        private:
            unsigned char unknown000[0x10];
            MovieImpl* pMovieImpl;
            ASSupport* pASSupport;
        };

        namespace AS3
        {
            namespace Instances
            {
                namespace fl
                {
                    class Object;
                }
            }

            class Class;
            class VMAppDomain;
            class VMAbcFile;

            namespace Abc
            {
                // src: PDB 1.10.155 (class, the members are one gap)
                class File
                {
                    unsigned char unknown000[0x170];
                };
            }

            template <int Id>
            class RefCountCollector;

            // the character type of a button: a literal, the PDB lacks the enumerator
            namespace CharacterTypes
            {
                enum { Button = 6, EmptyButton = 0x10003 };
            }

            // src: PDB 1.10.155 (class, base)
            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (class template, member RefCount, the first three virtual slots, AddRef, Release); the
            // collector links before the count are one gap
            template <int Id>
            class RefCountBaseGC
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

            private:
                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (class, base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (class template, member pObject, GetPtr)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, the members up to the file pointer, GetFile)
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }

            private:
                unsigned char unknown000[0x28];
                VMAbcFile* pFile;
                unsigned char unknown030[0x58];
            };

            // src: PDB 1.10.155 (class template, members Size and Pages, GetSize, Back, operator[]); the pages hold
            // sixty-four frames each
            template <class Elem, int PageBits>
            class ArrayPagedCC
            {
            public:
                unsigned __int64 GetSize() const { return Size; }
                Elem& operator[](unsigned __int64 i) const { return Pages[i >> PageBits][i & ((1u << PageBits) - 1)]; }
                Elem& Back() const { return (*this)[Size - 1]; }

                unsigned char unknown000[8];
                unsigned __int64 Size;
                unsigned __int64 NumPages;
                unsigned __int64 MaxPages;
                Elem** Pages;
            };

            // src: PDB 1.10.155 (class, member CallStack, GetCallStack, GetCurrCallFrame); the members between are gaps
            class VM
            {
            public:
                const ArrayPagedCC<CallFrame, 6>& GetCallStack() const { return CallStack; }
                const CallFrame& GetCurrCallFrame() const { return CallStack.Back(); }

            private:
                unsigned char unknown000[0xe8];
                ArrayPagedCC<CallFrame, 6> CallStack;
                unsigned char unknown110[0x1c0];
            };

            // src: PDB 1.10.155 (class, base, member pMovieRoot, GetResourceMovieDef, GetMovieRoot)
            class ASVM : public VM
            {
            public:
                // the nested class holding the movie definition of a loaded file
                class AbcFileWithMovieDef : public Abc::File
                {
                public:
                    Ptr<MovieDefImpl> pDefImpl;
                };

                MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* obj) const;
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

            private:
                MovieRoot* pMovieRoot;
                unsigned char unknown2d8[0xf0];
            };

            // src: PDB 1.10.155 (class, member File; the base before it is one gap; GetAbcFile)
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File.GetPtr(); }

            private:
                unsigned char unknown000[0x98];
                Ptr<Abc::File> File;
            };

            // src: PDB 1.10.155 (class, members up to the application domain, SetAppDomain, AssignAS3Obj)
            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObject;
                }
            }

            class AvmDisplayObj
            {
            public:
                void AssignAS3Obj(Instances::fl_display::DisplayObject* obj);
                void SetAppDomain(VMAppDomain& domain);
            };

            // the AS3 object of a stage object: the avm part lives a fixed number of words after the display object
            inline AvmDisplayObj* ToAvmDisplayObj(GFx::DisplayObject* obj)
            {
                if (!obj)
                    return 0;
                return reinterpret_cast<AvmDisplayObj*>(reinterpret_cast<unsigned*>(obj) + obj->AvmObjOffset);
            }

            // src: PDB 1.10.155 (class, base, member pVM, GetVM, GetAppDomain); the members before it are one gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }
                VMAppDomain& GetAppDomain() const;

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, member pTraits, GetVM, GetInstanceTraits)
                    class Object : public GASRefCountBase
                    {
                    public:
                        VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }
                        const Traits& GetInstanceTraits() const { return *pTraits.GetPtr(); }

                        SPtr<Traits> pTraits;

                    private:
                        unsigned char unknown030[0x10];
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (class, base, member pDispObj, FindLibarySymbol, CreateStageObject); the members before
                    // the display object are one gap
                    class DisplayObject : public fl::Object
                    {
                    public:
                        bool FindLibarySymbol(CharacterCreateInfo* ccinfo, MovieDefImpl* pdefImpl) const;

                    protected:
                        virtual GFx::DisplayObject* CreateStageObject();

                        unsigned char unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                        unsigned char unknown068[8];
                    };

                    // src: PDB 1.10.155 (class, base, CreateStageObject)
                    class SimpleButton : public DisplayObject
                    {
                    protected:
                        virtual GFx::DisplayObject* CreateStageObject();
                    };

                    // written after the Scaleform GFx 4.3 source: makes the stage object of a button the first time it is wanted: the
                    // library symbol of the script class, else the empty button, bound to the movie definition of the running call frame (or of the
                    // resource when no code runs), instanced through the script support, tied to this script object and given its application domain
                    GFx::DisplayObject* SimpleButton::CreateStageObject()
                    {
                        if (!pDispObj.GetPtr())
                        {
                            ASVM& asvm = static_cast<ASVM&>(GetVM());
                            MovieRoot* proot = static_cast<const ASVM&>(GetVM()).GetMovieRoot();
                            MovieDefImpl* pdefImpl = asvm.GetResourceMovieDef(this);

                            if (pdefImpl)
                            {
                                CharacterCreateInfo ccinfo;
                                ccinfo.pCharDef = 0;

                                FindLibarySymbol(&ccinfo, pdefImpl);

                                if (!ccinfo.pCharDef)
                                {
                                    ccinfo = pdefImpl->GetCharacterCreateInfo(ResourceId(CharacterTypes::EmptyButton));

                                    if (GetVM().GetCallStack().GetSize() > 0)
                                    {
                                        const VMAbcFile& abcFile = GetVM().GetCurrCallFrame().GetFile();
                                        ccinfo.pBindDefImpl = static_cast<const ASVM::AbcFileWithMovieDef&>(abcFile.GetAbcFile()).pDefImpl.GetPtr();
                                    }
                                    else
                                        ccinfo.pBindDefImpl = pdefImpl;
                                }

                                pDispObj = *static_cast<GFx::DisplayObject*>(proot->GetASSupport()->CreateCharacterInstance(
                                    proot->GetMovieImpl(), ccinfo, 0, ResourceId(), CharacterTypes::Button));
                                AvmDisplayObj* pAvmObj = ToAvmDisplayObj(pDispObj.GetPtr());
                                pAvmObj->AssignAS3Obj(this);
                                pAvmObj->SetAppDomain(GetInstanceTraits().GetAppDomain());
                                static_cast<Button*>(pDispObj.GetPtr())->CreateCharacters();
                            }
                        }
                        return pDispObj.GetPtr();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_CreateStageObject

// @f4 0x1422506f0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:381
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_CreateStageObject {
// src: PC_PDB_2019 0x1422506f0 (function name, local name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and parameter names, layouts, base classes, virtual
// slots, the header helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, the destructor in slot 0)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

    protected:
        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, Release)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void Release() const;
    };

    // src: PDB 1.10.155 (member, the assignment that takes over a reference, operator*, the conversion to a pointer)
    template <class Pointee>
    class Ptr
    {
    public:
        const Ptr& operator=(Pointee& object)
        {
            if (pObject)
                pObject->Release();
            pObject = &object;
            return *this;
        }

        Pointee& operator*() const { return *pObject; }
        operator Pointee*() const { return pObject; }

    private:
        Pointee* pObject;
    };

    // src: PDB 1.10.155 (class); its range is a gap here
    template <class Element, int Id>
    class AllocatorPagedCC
    {
    private:
        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (base, members, GetSize, At, Back)
    template <class Element, int Shift, int Growth, class Allocation>
    class ArrayPagedBase : public Allocation
    {
    public:
        unsigned __int64 GetSize() const { return Size; }

        const Element& At(unsigned __int64 index) const
        {
            return Pages[index >> Shift][index & ((1 << Shift) - 1)];
        }

        const Element& Back() const { return At(Size - 1); }

    private:
        unsigned __int64 Size;
        unsigned __int64 NumPages;
        unsigned __int64 MaxPages;
        Element** Pages;
    };

    // src: PDB 1.10.155 (base)
    template <class Element, int Shift, int Growth, int Id>
    class ArrayPagedCC : public ArrayPagedBase<Element, Shift, Growth, AllocatorPagedCC<Element, Id> >
    {
    };

    namespace GFx
    {
        class MovieImpl;
        class MovieDefImpl;
        class CharacterDef;
        class Resource;
        class InteractiveObject;

        // src: PDB 1.10.155 (member, constructors)
        class ResourceId
        {
        public:
            // InvalidId (src: PDB 1.10.155)
            ResourceId() { Id = 0x40000; }
            explicit ResourceId(unsigned long id) { Id = id; }
            ResourceId(const ResourceId& source) { Id = source.Id; }

        private:
            unsigned long Id;
        };

        // src: PDB 1.10.155 (enumerator)
        class CharacterDef
        {
        public:
            enum CharacterDefType
            {
                Sprite = 3
            };
        };

        // src: PDB 1.10.155 (members, constructor)
        struct CharacterCreateInfo
        {
            CharacterCreateInfo() : pCharDef(0), pBindDefImpl(0), pResource(0) {}

            CharacterDef* pCharDef;
            MovieDefImpl* pBindDefImpl;
            Resource* pResource;
        };

        // src: PDB 1.10.155 (GetCharacterCreateInfo and its parameter)
        class MovieDefImpl
        {
        public:
            CharacterCreateInfo GetCharacterCreateInfo(ResourceId rid);
        };

        class AvmDisplayObjBase;

        // src: PDB 1.10.155 (base, member, GetAvmObjImpl): the Avm object sits AvmObjOffset 32-bit words into the
        // display object; the range this function does not touch is a gap
        class DisplayObjectBase : public RefCountNTSImpl
        {
        public:
            AvmDisplayObjBase* GetAvmObjImpl()
            {
                return reinterpret_cast<AvmDisplayObjBase*>(reinterpret_cast<unsigned long*>(this) + AvmObjOffset);
            }

        private:
            uint8_t unknown010[0x5d];
            unsigned char AvmObjOffset;
        };

        // src: PDB 1.10.155 (base)
        class DisplayObject : public DisplayObjectBase
        {
        };

        // src: PDB 1.10.155 (the destructor in slot 0, slot 4 CreateCharacterInstance); the other slots are named by
        // their vtable offsets
        class ASSupport
        {
        public:
            virtual ~ASSupport();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual DisplayObjectBase* CreateCharacterInstance(MovieImpl* movie, const CharacterCreateInfo& createInfo,
                                                               InteractiveObject* parent, ResourceId resourceId,
                                                               CharacterDef::CharacterDefType defType) = 0;
        };

        // src: PDB 1.10.155 (members, GetMovieImpl, GetASSupport); the base class's range is a gap here
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }
            ASSupport* GetASSupport() const { return pASSupport; }

        private:
            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
            Ptr<ASSupport> pASSupport;
        };

        // src: PDB 1.10.155 (the destructor in slot 0)
        class AvmDisplayObjBase
        {
        public:
            virtual ~AvmDisplayObjBase();
        };

        namespace AS3
        {
            class VMAppDomain;

            namespace Abc
            {
                // src: PDB 1.10.155 (class)
                class File
                {
                };
            }

            // src: PDB 1.10.155 (member, GetAbcFile); the range this function does not touch is a gap
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File; }

            private:
                uint8_t unknown000[0x98];
                Ptr<Abc::File> File;
            };

            // src: PDB 1.10.155 (member, GetFile); the ranges this function does not touch are gaps
            class CallFrame
            {
            public:
                VMAbcFile& GetFile() const { return *pFile; }

            private:
                uint8_t unknown000[0x28];
                VMAbcFile* pFile;
                uint8_t unknown030[0x58];
            };

            // src: PDB 1.10.155 (slots, member); the slots are named by their vtable offsets
            template <int Id> class RefCountBaseGC;

            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

            private:
                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, operator*)
            template <class Pointee>
            class SPtr
            {
            public:
                Pointee& operator*() const { return *pObject; }

            private:
                mutable Pointee* pObject;
            };

            class VM;

            // src: PDB 1.10.155 (base, member, GetVM, GetAppDomain); the range this function does not touch is a gap
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }
                VMAppDomain& GetAppDomain() const;

            private:
                uint8_t unknown028[0x58];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (base)
                class Traits : public AS3::Traits
                {
                };
            }

            // src: PDB 1.10.155 (base, member, both GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                Traits& GetTraits() { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

            private:
                SPtr<Traits> pTraits;
            };

            // src: PDB 1.10.155 (base, GetInstanceTraits)
            class Instance : public Object
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() { return static_cast<InstanceTraits::Traits&>(GetTraits()); }
            };

            // src: PDB 1.10.155 (member, GetCallStack, GetCurrCallFrame); the range this function does not touch is a
            // gap
            class VM
            {
            public:
                typedef ArrayPagedCC<CallFrame, 6, 64, 329> CallStackType;

                const CallStackType& GetCallStack() const { return CallStack; }
                const CallFrame& GetCurrCallFrame() const { return CallStack.Back(); }

            private:
                uint8_t unknown000[0xe8];
                CallStackType CallStack;
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_events
                {
                    // src: PDB 1.10.155 (base)
                    class EventDispatcher : public fl::Object
                    {
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, member, FindLibarySymbol and its parameters, virtual slot 20); the
                    // slots this function does not call are named by their vtable offsets, the range it does not
                    // touch is a gap
                    class DisplayObject : public fl_events::EventDispatcher
                    {
                    public:
                        virtual void unknown018();
                        virtual void unknown020();
                        virtual void unknown028();
                        virtual void unknownVirtual030();
                        virtual void unknown038();
                        virtual void unknown040();
                        virtual void unknown048();
                        virtual void unknown050();
                        virtual void unknown058();
                        virtual void unknown060();
                        virtual void unknown068();
                        virtual void unknown070();
                        virtual void unknown078();
                        virtual void unknown080();
                        virtual void unknown088();
                        virtual void unknown090();
                        virtual void unknown098();
                        virtual GFx::DisplayObject* CreateStageObject();

                        bool FindLibarySymbol(CharacterCreateInfo* pccinfo, MovieDefImpl* pdefImpl) const;

                    protected:
                        uint8_t unknown030[0x30];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };

                    // src: PDB 1.10.155 (base)
                    class InteractiveObject : public DisplayObject
                    {
                    };

                    // src: PDB 1.10.155 (base)
                    class DisplayObjectContainer : public InteractiveObject
                    {
                    };

                    // src: PDB 1.10.155 (base, CreateStageObject)
                    class Sprite : public DisplayObjectContainer
                    {
                    public:
                        virtual GFx::DisplayObject* CreateStageObject();
                    };
                }
            }

            // src: PDB 1.10.155 (base, FindLibrarySymbolInAllABCs and its parameters)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                bool FindLibrarySymbolInAllABCs(const Instances::fl_display::DisplayObject* dobj,
                                                CharacterCreateInfo* pccinfo);
            };

            // src: PDB 1.10.155 (base, member, the nested AbcFileWithMovieDef, GetMovieRoot, GetResourceMovieDef and
            // its parameter); the base class's range is a gap here
            class ASVM : public VM
            {
            public:
                // src: PDB 1.10.155 (base, member); the base class's range is a gap here
                class AbcFileWithMovieDef : public Abc::File
                {
                public:
                    uint8_t unknown000[0x170];
                    Ptr<MovieDefImpl> pDefImpl;
                };

                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* instance) const;

            private:
                uint8_t unknown110[0x1c0];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (base, AssignAS3Obj, SetAppDomain and their parameters)
            class AvmDisplayObj : public AvmDisplayObjBase
            {
            public:
                void AssignAS3Obj(Instances::fl_display::DisplayObject* pas3obj);
                void SetAppDomain(VMAppDomain& appDomain);
            };

            // src: PDB 1.10.155 (ToAvmDisplayObj and its parameter)
            inline AvmDisplayObj* ToAvmDisplayObj(DisplayObject* po)
            {
                if (!po)
                    return 0;
                return static_cast<AvmDisplayObj*>(po->GetAvmObjImpl());
            }

            namespace Instances
            {
                namespace fl_display
                {
                    // The display object of this sprite, created on first use: the library symbol linked to its
                    // class, from its movie or from any movie's code, or else an empty movie clip bound to the movie
                    // of the code now running. It is then tied to this sprite and its application domain.
                    GFx::DisplayObject* Sprite::CreateStageObject()
                    {
                        if (!pDispObj)
                        {
                            ASVM& vm = static_cast<ASVM&>(GetVM());
                            MovieRoot* root = vm.GetMovieRoot();

                            MovieDefImpl* movieDef = vm.GetResourceMovieDef(this);

                            if (movieDef)
                            {
                                CharacterCreateInfo ccinfo;
                                ccinfo.pCharDef = 0;

                                FindLibarySymbol(&ccinfo, movieDef);

                                if (!ccinfo.pCharDef)
                                {
                                    if (!root->FindLibrarySymbolInAllABCs(this, &ccinfo))
                                    {
                                        // the empty movie clip's internal character id
                                        ccinfo = movieDef->GetCharacterCreateInfo(ResourceId(0x10001));
                                        if (GetVM().GetCallStack().GetSize() > 0)
                                        {
                                            const VMAbcFile& file = GetVM().GetCurrCallFrame().GetFile();
                                            ccinfo.pBindDefImpl = static_cast<const ASVM::AbcFileWithMovieDef&>(
                                                file.GetAbcFile()).pDefImpl;
                                        }
                                        else
                                        {
                                            ccinfo.pBindDefImpl = movieDef;
                                        }
                                    }
                                }

                                pDispObj = *static_cast<GFx::DisplayObject*>(root->GetASSupport()->CreateCharacterInstance(
                                    root->GetMovieImpl(), ccinfo, 0, ResourceId(), CharacterDef::Sprite));
                                AvmDisplayObj* avmObject = ToAvmDisplayObj(pDispObj);
                                avmObject->AssignAS3Obj(this);
                                avmObject->SetAppDomain(GetInstanceTraits().GetAppDomain());
                            }
                        }
                        return pDispObj;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_CreateStageObject

// @f4 0x142250910  Scaleform/kernel/sf_allocator.h:438
namespace ns_Scaleform_ConstructorCPP_DestructArray {
struct Descr
{
    uint32_t flags;
    uint8_t unk04[0x24];
};

void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Descr* item);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Descr* item);

void Scaleform_ConstructorCPP_DestructArray(Descr* p, uint64_t count)
{
    Descr* item = &p[count - 1];

    if (count == 0)
        return;

    while (count != 0)
    {
        uint32_t flags = item->flags;
        if ((int)(flags & 0x1F) > 9)
        {
            if (((uint8_t)(flags >> 9) & 1) != 0)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(item);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(item);
        }
        --item;
        --count;
    }
}
}   // namespace ns_Scaleform_ConstructorCPP_DestructArray

// @f4 0x1422509a0  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:271
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ExecuteCompleteEvent {
struct Loader {
    char pad00[0x78];
    void* pTarget;
};

void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ExecuteCompleteEvent(void* target);

void Scaleform_GFx_AS3_Instances_fl_display_Loader_ExecuteCompleteEvent(Loader* object)
{
    void* target = object->pTarget;
    if (target != 0)
        Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ExecuteCompleteEvent(target);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ExecuteCompleteEvent

// @f4 0x1422509b0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:362
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ExecuteCompleteEvent {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(__int64);          // ReleaseInternal
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(__int64, __int64); // SPtr<Object>::SetPtr
void Scaleform_GFx_ASStringNode_ReleaseNode(__int64);          // ASStringNode::ReleaseNode
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject(__int64, __int64, __int64, bool, bool);
void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(__int64, __int64, bool);
bool Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_HasEventHandler(__int64, __int64, bool);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
class ASStringNode  // src: PDB 1.10.155
{
public:
    char pad00[0x18];
    int RefCount;  // 0x18
};

class ASString  // src: PDB 1.10.155
{
public:
    ASStringNode* pNode;
};

template <class T>
class SPtr  // src: PDB 1.10.155
{
public:
    T* pObject;
};

class VM;  // src: PDB 1.10.155

class RefCountBaseGC  // src: PDB 1.10.155
{
public:
    char pad00[0x20];
    unsigned int RefCount;  // 0x20
};

class VM  // src: PDB 1.10.155
{
public:
    char pad00[0x298];
    ASStringNode* pEventName;  // 0x298, vtable slot 83
};

namespace fl
{
class Object : public RefCountBaseGC  // src: PDB 1.10.155
{
public:
    char pad24[0x2C];
    SPtr<Object> Target;  // 0x50
    char pad58[0x278];
    VM* pVM;  // 0x2d0
};
}  // namespace fl

namespace fl_events
{
class Event : public fl::Object  // src: PDB 1.10.155
{
};
}  // namespace fl_events

class VMPTraits  // src: PDB 1.10.155
{
public:
    char pad00[0x80];
    fl::Object* pObject;  // 0x80
};

namespace fl_net
{
class URLLoader  // src: PDB 1.10.155
{
public:
    char pad00[0x28];
    VMPTraits* pTraits;  // 0x28

    void ExecuteCompleteEvent();  // src: PC_PDB_2019 0x1422509b0
};

// Dispatches the complete event when the loader has a listener.
void URLLoader::ExecuteCompleteEvent()
{
    ASString evtName;
    evtName.pNode = this->pTraits->pObject->pVM->pEventName;
    ++evtName.pNode->RefCount;
    if (Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_HasEventHandler((__int64)this, (__int64)&evtName, false))
    {
        SPtr<fl_events::Event> efe;
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateEventObject((__int64)this, (__int64)&efe, (__int64)&evtName, false, false);
        Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr((__int64)&efe.pObject->Target, (__int64)this);
        Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent((__int64)this, (__int64)efe.pObject, false);
        fl_events::Event* pObject = efe.pObject;
        if (pObject != nullptr && ((__int64)pObject & 1) == 0)
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((__int64)pObject);
            }
        }
    }
    ASStringNode* pNode = evtName.pNode;
    if (--evtName.pNode->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((__int64)pNode);
}
}  // namespace fl_net
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ExecuteCompleteEvent

// @f4 0x142250a60  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:276
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_ExecuteCompleteEventCFunc {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_net {
class URLLoader { public: void ExecuteCompleteEvent(); };
}}}}}
struct LoaderContext { unsigned char unknown[0x78]; Scaleform::GFx::AS3::Instances::fl_net::URLLoader* loader; };
struct ActionEntry { unsigned char unknown[0x18]; LoaderContext* context; };

void Scaleform_GFx_AS3_Instances_fl_display_ExecuteCompleteEventCFunc(ActionEntry* ae)
{
    if (ae->context->loader)
        ae->context->loader->ExecuteCompleteEvent();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_ExecuteCompleteEventCFunc

// @f4 0x142250b40  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:374
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ExecuteErrorEvent {
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t flags;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateIOErrorEventObject(void* owner, Node** out, void* arg);
extern "C" void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr(void* ptr, void* owner);
extern "C" void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(void* owner, void* node, uint32_t flags);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ExecuteErrorEvent(void* owner, void* errorStr)
{
    Node* efe;
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_CreateIOErrorEventObject(owner, &efe, errorStr);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_Object_SetPtr((char*)efe + 0x50, owner);
    Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_DispatchSingleEvent(owner, efe, 0);

    Node* last = efe;
    if (last != 0 && ((uint8_t)(uintptr_t)last & 1) == 0)
    {
        uint32_t flags = last->flags;
        if ((flags & 0x3fffff) != 0)
        {
            last->flags = flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(last);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ExecuteErrorEvent

// @f4 0x142250ba0  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:318
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ExecuteInitEvent {
namespace Scaleform
{
namespace GFx
{

class DisplayObject
{
};

namespace AS3
{
namespace Instances
{
namespace fl_display
{

class LoaderPrefix
{
public:
    void* m_unknown00; // 0x00
    void* m_unknown08; // 0x08
    void* m_unknown10; // 0x10
    void* m_unknown18; // 0x18
    void* m_unknown20; // 0x20
    void* m_unknown28; // 0x28
    void* m_unknown30; // 0x30
    void* m_unknown38; // 0x38
    void* m_unknown40; // 0x40
    void* m_unknown48; // 0x48
    void* m_unknown50; // 0x50
    void* m_unknown58; // 0x58
    void* m_unknown60; // 0x60
    void* m_unknown68; // 0x68
    void* m_unknown70; // 0x70
};

class Loader : public LoaderPrefix
{
public:
    // src: PC_PDB_2019 0x142250ba0
    void ExecuteInitEvent(Scaleform::GFx::DisplayObject* apObject);

private:
    void* m_pContentLoaderInfo; // 0x78
};

}
}
}
}
}

void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ExecuteInitEvent(void* apLoaderInfo, Scaleform::GFx::DisplayObject* apObject);

void Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteInitEvent(Scaleform::GFx::DisplayObject* obj)
{
    if (m_pContentLoaderInfo != 0)
        Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ExecuteInitEvent(m_pContentLoaderInfo, obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ExecuteInitEvent

// @f4 0x142250cb0  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:296
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_ExecuteInitEventCFunc {
namespace Scaleform {
namespace GFx {

class DisplayObject;

namespace AS3 {
namespace Instances {
namespace fl_display {

class LoaderInfo {
public:
    void ExecuteInitEvent(DisplayObject* obj);
};

struct CallbackObject {
    virtual void vfunc0() = 0;
    virtual void vfunc1() = 0;
    virtual void Invoke() = 0;
};

struct LoaderHost {
    char pad_00[0x78];
    LoaderInfo* loaderInfo;
};

struct ActionEntry {
    char pad_00[0x10];
    DisplayObject* displayObj;
    LoaderHost* host;
    char pad_20[0x40];
    CallbackObject* callback;
};

// src: PC_PDB_2019 0x142250cb0
void ExecuteInitEventCFunc(ActionEntry* ae) {
    LoaderInfo* loaderInfo = ae->host->loaderInfo;
    if (loaderInfo) {
        loaderInfo->ExecuteInitEvent(ae->displayObj);
    }
    if (ae->callback) {
        ae->callback->Invoke();
    }
}

} // namespace fl_display
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_ExecuteInitEventCFunc

// @f4 0x142250cf0  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:333
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ExecuteOpenEvent {
// src: PC_PDB_2019 0x142250cf0
//
// Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteOpenEvent: when the
// loader already has its loader info, the event is forwarded to it.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			// A reference-counted pointer to an AS3 object.
			template <class T>
			class SPtr
			{
			public:
				T* operator->() const
				{
					return m_pObject;
				}
				operator T*() const
				{
					return m_pObject;
				}

				T* m_pObject;
			};

			namespace Instances
			{
				namespace fl_display
				{
					class LoaderInfo
					{
					public:
						void ExecuteOpenEvent();
					};

					// The inherited half of a display object container.
					class DisplayObjectContainer
					{
					public:
						unsigned char m_reserved[0x78];
					};

					class Loader : public DisplayObjectContainer
					{
					public:
						void ExecuteOpenEvent();

						SPtr<LoaderInfo> pContentLoaderInfo;   // +0x78
					};
				}
			}
		}
	}
}

void Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteOpenEvent()
{
	if (pContentLoaderInfo)
		pContentLoaderInfo->ExecuteOpenEvent();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ExecuteOpenEvent

// @f4 0x142250db0  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:265
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ExecuteProgressEvent {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{

class LoaderInfo
{
public:
    void ExecuteProgressEvent(unsigned __int64 ullBytesLoaded, unsigned __int64 ullTotalBytes);
};

class LoaderPrefix
{
public:
    void* m_unknown00; // 0x00
    void* m_unknown08; // 0x08
    void* m_unknown10; // 0x10
    void* m_unknown18; // 0x18
    void* m_unknown20; // 0x20
    void* m_unknown28; // 0x28
    void* m_unknown30; // 0x30
    void* m_unknown38; // 0x38
    void* m_unknown40; // 0x40
    void* m_unknown48; // 0x48
    void* m_unknown50; // 0x50
    void* m_unknown58; // 0x58
    void* m_unknown60; // 0x60
    void* m_unknown68; // 0x68
    void* m_unknown70; // 0x70
};

class Loader : public LoaderPrefix
{
public:
    // src: PC_PDB_2019 0x142250db0
    void ExecuteProgressEvent(unsigned __int64 ullBytesLoaded, unsigned __int64 ullTotalBytes);

private:
    LoaderInfo* m_pContentLoaderInfo; // 0x78
};

}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_display::Loader::ExecuteProgressEvent(unsigned __int64 bytesLoaded, unsigned __int64 totalBytes)
{
    if (m_pContentLoaderInfo != 0)
        m_pContentLoaderInfo->ExecuteProgressEvent(bytesLoaded, totalBytes);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ExecuteProgressEvent

// @f4 0x142251010  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:142
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_display_Bitmap_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ForEachChild_GC();
  if (*(int64_t *)(self + 0x58) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x58));
  }
  if (*(int64_t *)(self + 0x70) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x70));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_ForEachChild_GC

// @f4 0x142251060  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1211
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ForEachChild_GC();
  if (*(int64_t *)(self + 0x58) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x58));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ForEachChild_GC

// @f4 0x1422510a0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:497
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_ForEachChild_GC {
// src: PC_PDB_2019 0x1422510a0

namespace Scaleform
{
    namespace GFx
    {
        class DisplayObjectBase;
        class DisplayObjContainer;

        namespace AS3
        {
            template <int Stat>
            class RefCountCollector;

            template <int Stat>
            class RefCountBaseGC;

            template <int Stat>
            class RefCountCollector
            {
            public:
                char          m_pad00[0x94];    // +0x00
                unsigned char Flags;            // +0x94
            };

            enum
            {
                CollectorFlag_SkipChildren = 4
            };

            template <int Stat>
            class RefCountBaseGC
            {
            public:
                static void ReleaseCall(RefCountCollector<Stat>* prcc,
                    const RefCountBaseGC<Stat>** ppobj);
            };

            typedef void (*ForEachChildFn)(RefCountCollector<328>*,
                const RefCountBaseGC<328>**);

            namespace Instances
            {
                namespace fl_events
                {
                    class EventDispatcher
                    {
                    protected:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            ForEachChildFn pfnForEach) const;

                    private:
                        char m_padEvent[0x50];  // +0x08
                    };

                    typedef ForEachChildFn ForEachChildFnAlias;
                }
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class DisplayObjectContainer : public fl_events::EventDispatcher
                    {
                    protected:
                        virtual void ForEachChild_GC(RefCountCollector<328>* prcc,
                            ForEachChildFn pfnForEach) const;

                    private:
                        const RefCountBaseGC<328>* m_pChild58;      // +0x58
                        GFx::DisplayObjContainer*  m_pContainer60;  // +0x60
                        char                       m_pad68[0x08];   // +0x68
                        const RefCountBaseGC<328>* m_pChild70;      // +0x70
                    };
                }
            }
        }

        // The player side object an AS3 display object stands for.
        class DisplayObjectBase
        {
        public:
            // The slot in which this object is registered while it takes part
            // in collection.
            const AS3::RefCountBaseGC<328>** GetGCRef() const
            {
                return (const AS3::RefCountBaseGC<328>**)
                    ((const unsigned int*)this + 2 + (unsigned int)m_gcRefIndex);
            }

            char          m_pad00[0x6b];    // +0x00
            unsigned char m_bCollectable;   // +0x6b
            char          m_pad6c;          // +0x6c
            unsigned char m_gcRefIndex;     // +0x6d
        };

        // The container that holds the child display objects.
        class DisplayObjContainer
        {
        public:
            DisplayObjectBase* GetChildAt(unsigned int index) const;

            unsigned int GetNumChildren() const
            {
                return m_numChildren;
            }

            char         m_pad00[0xe0];     // +0x00
            unsigned int m_numChildren;     // +0xe0
        };
    }
}

extern "C" const char Scaleform_GFx_AS3_RefCountBaseGC_328_DisableCall[];

// Hands the object references this container owns to the collector, after the
// references of the base class, and then walks the child display objects.
void Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer::ForEachChild_GC(
    Scaleform::GFx::AS3::RefCountCollector<328>* prcc,
    Scaleform::GFx::AS3::ForEachChildFn op) const
{
    typedef Scaleform::GFx::AS3::ForEachChildFn ForEachChildFn;

    fl_events::EventDispatcher::ForEachChild_GC(prcc, op);

    if (m_pChild58)
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild58);

    if (m_pChild70)
        op(prcc, (const Scaleform::GFx::AS3::RefCountBaseGC<328>**)&m_pChild70);

    Scaleform::GFx::DisplayObjContainer* pcontainer = m_pContainer60;
    if (!pcontainer)
        return;

    unsigned int count = pcontainer->GetNumChildren();
    for (unsigned int i = 0; i < count; ++i)
    {
        Scaleform::GFx::DisplayObjectBase* pchild = pcontainer->GetChildAt(i);

        // Only the children that take part in collection carry a slot.
        Scaleform::GFx::DisplayObjectBase* ptarget =
            (pchild->m_bCollectable & 1) ? pchild : 0;
        if (!ptarget)
            continue;

        const Scaleform::GFx::AS3::RefCountBaseGC<328>** pslot = ptarget->GetGCRef();
        if (!pslot)
            continue;

        if ((prcc->Flags & Scaleform::GFx::AS3::CollectorFlag_SkipChildren) != 0 ||
            (op != (ForEachChildFn)(const void*)Scaleform_GFx_AS3_RefCountBaseGC_328_DisableCall &&
             op != Scaleform::GFx::AS3::RefCountBaseGC<328>::ReleaseCall))
        {
            if (*pslot)
                op(prcc, pslot);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_ForEachChild_GC

// @f4 0x142251180  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:897
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_ForEachChild_GC {
// src: PC_PDB_2019 0x142251180
namespace Scaleform { namespace GFx { namespace AS3 {

template <int Stat> class RefCountBaseGC;
template <int Stat> class RefCountCollector;

class Value
{
public:
    enum KindType { kNamespace = 10 };
    unsigned int Flags;
    char pad04[4];
    void* Bonus;
    char value[0x18];
    KindType GetKind() const { return (KindType)(Flags & 0x1f); }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    bool IsGarbageCollectable() const { return GetKind() > kNamespace && !IsWeakRef(); }
};

void ForEachChild_GC_Internal(RefCountCollector<328>* prcc, const Value& v, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**));

namespace Instances { namespace fl_display {

class MovieClip
{
public:
    class FrameScript
    {
    public:
        void* pData;
        unsigned short Count;      // +0x08
        unsigned short BitCount;   // +0x0a

        const Value* GetValues() const { return (const Value*)((char*)pData + ((BitCount + 31) / 32) * 4); }
        void ForEachChild_GC(RefCountCollector<328>* prcc, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const;
    };
};

void MovieClip::FrameScript::ForEachChild_GC(RefCountCollector<328>* prcc, void (*op)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const
{
    if (pData)
    {
        const Value* values = GetValues();
        for (unsigned int i = 0; i < Count; ++i)
        {
            const Value& v = values[i];
            if (v.IsGarbageCollectable())
                ForEachChild_GC_Internal(prcc, v, op);
        }
    }
}

} }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_ForEachChild_GC

// @f4 0x142251220  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:192
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ForEachChild_GC();
  if (*(int64_t *)(self + 0x58) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x58));
  }
  if (*(int64_t *)(self + 0x70) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x70));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_ForEachChild_GC

// @f4 0x142251270  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:206
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_display_Loader_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_ForEachChild_GC();
  if (*(int64_t *)(self + 0x78) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x78));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ForEachChild_GC

// @f4 0x1422512b0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:431
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ForEachChild_GC();
  if (*(int64_t *)(self + 0x60) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x60));
  }
  if (*(int64_t *)(self + 0x68) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x68));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ForEachChild_GC

// @f4 0x142251300  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:909
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_ForEachChild_GC(void);
extern void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_ForEachChild_GC(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_Instances_fl_display_MovieClip_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_ForEachChild_GC();
  if (*(int64_t *)(self + 0x78) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x78));
  }
  Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_ForEachChild_GC((uint64_t)(self + 0x80), (uint64_t)(prcc), (uint64_t)(op));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_ForEachChild_GC

// @f4 0x142251350  Scaleform/gfx/as3/obj/display/as3_obj_display_shape.cpp:80
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Shape_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_display_Shape_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher_ForEachChild_GC();
  if (*(int64_t *)(self + 0x58) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x58));
  }
  if (*(int64_t *)(self + 0x70) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x70));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Shape_ForEachChild_GC

// @f4 0x1422513a0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:375
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_ForEachChild_GC {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_ForEachChild_GC(void);

void Scaleform_GFx_AS3_Instances_fl_display_Sprite_ForEachChild_GC(int64_t self,uint64_t prcc,Callback2V op)
{
  Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_ForEachChild_GC();
  if (*(int64_t *)(self + 0x78) != 0) {
    (*op)((uint64_t)(prcc), (uint64_t)(self + 0x78));
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_ForEachChild_GC

// @f4 0x1422513e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:451
namespace ns_Scaleform_GFx_AS3_VectorBase_long_Get {
namespace Scaleform { namespace GFx { namespace AS3 {

union ValuePayload {
    uint32_t u;
    uint64_t q[2];
};

struct Value {
    uint32_t Flags;
    uint32_t pad[3];
    ValuePayload payload;

    void Release(uint32_t flags);
private:
    void ReleaseWeakRef();      // src: PDB
public:
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v);   // src: reasoned

inline void Value::Release(uint32_t flags)
{
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VectorU32 {
    char pad[0x18];
    uint32_t* data;     // src: reasoned
    uint32_t size;      // src: reasoned (+0x20)
};

// src: PC_PDB_2019 0x1422513e0
void Scaleform_GFx_AS3_VectorBase_long_Get(const VectorU32* self, uint32_t ind, Value& v)
{
    if (ind < self->size) {
        uint32_t val = self->data[ind];
        v.Release(v.Flags);
        v.Flags = (v.Flags & 0xffffffe2) | 2;
        ValuePayload tmp;
        tmp.u = val;
        v.payload = tmp;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_Get

// @f4 0x142251450  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:451
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Get {
namespace Scaleform { namespace GFx { namespace AS3 {

union ValuePayload {
    uint32_t u;
    uint64_t q[2];
};

struct Value {
    uint32_t Flags;
    uint32_t pad[3];
    ValuePayload payload;

    void Release(uint32_t flags);
private:
    void ReleaseWeakRef();      // src: PDB
public:
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v);   // src: reasoned

inline void Value::Release(uint32_t flags)
{
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VectorU32 {
    char pad[0x18];
    uint32_t* data;     // src: reasoned
    uint32_t size;      // src: reasoned (+0x20)
};

// src: PC_PDB_2019 0x142251450
void Scaleform_GFx_AS3_VectorBase_unsigned_long_Get(const VectorU32* self, uint32_t ind, Value& v)
{
    if (ind < self->size) {
        uint32_t val = self->data[ind];
        v.Release(v.Flags);
        v.Flags = (v.Flags & 0xffffffe3) | 3;
        ValuePayload tmp;
        tmp.u = val;
        v.payload = tmp;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Get

// @f4 0x1422514c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:451
namespace ns_Scaleform_GFx_AS3_VectorBase_double_Get {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    union VU
    {
        double NValue;
        void* VObj[2];
    };

    enum KindType { kNumber = 4, kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();

    void SetNumber(double n)
    {
        if (IsRefCounted())
            Release();
        Flags &= ~0x1b;
        Flags |= kNumber;
        VU v;
        v.NValue = n;
        value = v;
    }

    uint32_t Flags;
    char pad[4];
    void* Bonus;
    VU value;
private:
    void ReleaseWeakRef() throw();
};

class ArrayBase { public: virtual void v0(); char pad[0x10]; };

template <class T>
class VectorBase : public ArrayBase
{
public:
    void Get(unsigned long ind, Value& v) const;

    T* Data;            // 0x18
    uint32_t Size;      // 0x20
};

// src: PC_PDB_2019 0x1422514c0
template <>
void VectorBase<double>::Get(unsigned long ind, Value& v) const
{
    if (ind < Size)
        v.SetNumber(Data[ind]);
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_Get

// @f4 0x142251530  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:866
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Get {
// src: PC_PDB_2019 0x142251530 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts)
namespace Scaleform
{
    namespace Alg
    {
        // src: PDB 1.10.155 (LowerBoundSized)
        // the first position in a sorted run whose element is not less than the key
        template <class Items, class Key>
        unsigned __int64 LowerBoundSized(const Items& items, unsigned __int64 count, const Key& key)
        {
            __int64 first = 0;
            __int64 remaining = count;
            while (remaining > 0)
            {
                __int64 half = remaining >> 1;
                __int64 middle = first + half;
                if (items[middle] < key)
                {
                    first = middle + 1;
                    remaining = remaining - half - 1;
                }
                else
                {
                    remaining = half;
                }
            }
            return first;
        }
    }

    namespace GFx
    {
        namespace AS3
        {
            class WeakProxy;

            // src: PDB 1.10.155 (members, unions, copy constructor, destructor, kind helpers, reference helpers, GetUndefined)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                    uint8_t unknown000[0x8];
                };

                // the value slot is two 8-byte halves
                struct VStruct
                {
                    uint64_t unknown000;
                    uint64_t unknown008;
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        other.AddRef();
                    }
                }
                ~Value() { Release(); }

                static const Value& GetUndefined();

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            Scaleform_GFx_AS3_Value_ReleaseInternal();
                        }
                    }
                }

                void Scaleform_GFx_AS3_Value_ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                VU value;

            private:
                void AddRef() const
                {
                    if (IsWeakRef())
                    {
                        AddRefWeakRef();
                    }
                    else
                    {
                        AddRefInternal();
                    }
                }

                void AddRefWeakRef() const;
                void AddRefInternal() const;
                void ReleaseWeakRef();
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (nested FrameScript with members, GetDescs, Get; Descr with members, constructor, operator<)
                    class MovieClip
                    {
                    public:
                        class FrameScript
                        {
                        public:
                            struct Descr
                            {
                                Descr(unsigned int frame, const Value& method) : Method(method), Frame(frame) {}

                                bool operator<(const Descr& other) const { return Frame < other.Frame; }

                                Value Method;
                                unsigned int Frame;
                            };

                            // the descriptors follow the frame bit set, which is padded to whole 32-bit words
                            Descr* GetDescs() const { return reinterpret_cast<Descr*>(pData + (FrameCnt + 31) / 32 * 4); }

                            const Descr* Get(unsigned int frameNum);

                            unsigned char* pData;
                            unsigned short DescrCnt;
                            unsigned short FrameCnt;
                        };
                    };

                    const MovieClip::FrameScript::Descr* MovieClip::FrameScript::Get(unsigned int frameNum)
                    {
                        // one bit per frame says whether the frame has a script; the scripts are sorted by frame
                        if (frameNum < FrameCnt && (pData[frameNum >> 3] & (1 << (frameNum & 7))))
                        {
                            const Descr* descs = GetDescs();
                            unsigned __int64 index = Alg::LowerBoundSized(descs, DescrCnt, Descr(frameNum, Value::GetUndefined()));
                            if (descs[index].Frame == frameNum)
                            {
                                return &descs[index];
                            }
                        }
                        return 0;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Get

// @f4 0x142251670  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h:128
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_Get {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kNumber = 4,
        kInt = 2,
        kUInt = 3,
        kNamespace = 10
    };

    struct VU { double VNumber; double VPad; };
    unsigned int Flags;
    unsigned int pad04;
    void* Bonus;
    VU value;

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return (Flags & 0x200) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef()) ReleaseWeakRef();
            else ReleaseInternal();
        }
    }
    void SetNumber(double v) {
        Release();
        Flags = (Flags & ~0x1Fu) | kNumber;
        VU u; u.VNumber = v; value = u;
    }
};

struct DoubleVector {
    char pad00[0x58];
    double* Data;
    unsigned int Size;
};

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_Get(DoubleVector* apThis, unsigned long ind, Value& v) {
    if (ind < apThis->Size) {
        v.SetNumber(apThis->Data[ind]);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_Get

// @f4 0x1422516e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.h:129
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_Get {
namespace Scaleform { namespace GFx { namespace AS3 {

union ValuePayload {
    uint32_t u;
    uint64_t q[2];
};

struct Value {
    uint32_t Flags;
    uint32_t pad[3];
    ValuePayload payload;

    void Release(uint32_t flags);
private:
    void ReleaseWeakRef();      // src: PDB
public:
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v);   // src: reasoned

inline void Value::Release(uint32_t flags)
{
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VectorU32 {
    char pad[0x58];
    uint32_t* data;     // src: reasoned
    uint32_t size;      // src: reasoned (+0x20)
};

// src: PC_PDB_2019 0x1422516e0
void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_Get(const VectorU32* self, unsigned long ind, Value& v)
{
    if (ind < self->size) {
        uint32_t val = self->data[ind];
        v.Release(v.Flags);
        v.Flags = (v.Flags & 0xffffffe2) | 2;
        ValuePayload tmp;
        tmp.u = val;
        v.payload = tmp;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_Get

// @f4 0x142251750  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.h:129
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_Get {
namespace Scaleform { namespace GFx { namespace AS3 {

union ValuePayload {
    uint32_t u;
    uint64_t q[2];
};

struct Value {
    uint32_t Flags;
    uint32_t pad[3];
    ValuePayload payload;

    void Release(uint32_t flags);
private:
    void ReleaseWeakRef();      // src: PDB
public:
};

void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v);   // src: reasoned

inline void Value::Release(uint32_t flags)
{
    if ((int)(flags & 0x1f) > 9) {
        if ((uint8_t)(flags >> 9) & 1) {
            ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}

struct VectorU32 {
    char pad[0x58];
    uint32_t* data;     // src: reasoned
    uint32_t size;      // src: reasoned (+0x20)
};

// src: PC_PDB_2019 0x142251750
void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_Get(const VectorU32* self, unsigned long ind, Value& v)
{
    if (ind < self->size) {
        uint32_t val = self->data[ind];
        v.Release(v.Flags);
        v.Flags = (v.Flags & 0xffffffe3) | 3;
        ValuePayload tmp;
        tmp.u = val;
        v.payload = tmp;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_Get

// @f4 0x142251800  Scaleform/gfx/as3/obj/display/as3_obj_display_blendmode.cpp:55
// src: blend mode name strings
int GetBlendMode(const char*** self)
{
    const char* name = **self;
    int mode = 0;
    if (strcmp(name, "normal") == 0)
        mode = 1;
    else if (strcmp(name, "add") == 0)
        mode = 8;
    else if (strcmp(name, "alpha") == 0)
        mode = 11;
    else if (strcmp(name, "multiply") == 0)
        mode = 3;
    else if (strcmp(name, "subtract") == 0)
        mode = 9;
    else if (strcmp(name, "layer") == 0)
        mode = 2;
    else if (strcmp(name, "screen") == 0)
        mode = 4;
    else if (strcmp(name, "lighten") == 0)
        mode = 5;
    else if (strcmp(name, "darken") == 0)
        mode = 6;
    else if (strcmp(name, "difference") == 0)
        mode = 7;
    else if (strcmp(name, "invert") == 0)
        mode = 10;
    else if (strcmp(name, "erase") == 0)
        mode = 12;
    else if (strcmp(name, "overlay") == 0)
        mode = 13;
    else if (strcmp(name, "hardlight") == 0)
        mode = 14;
    return mode;
}

// @f4 0x142251b70  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:340
// Stand-in for the class that owns Scaleform_GFx_AS3_Instances_fl_display_Loader_GetContentLoaderInfo; its layout is not yet in the
// shared headers. Only the slot this getter reads is meaningful here.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;

    void* Scaleform_GFx_AS3_Instances_fl_display_Loader_GetContentLoaderInfo();
};

// Returns the pointer stored at offset 0x78.
void* Unk::Scaleform_GFx_AS3_Instances_fl_display_Loader_GetContentLoaderInfo()
{
    return unk78;
}

// @f4 0x142251b80  Scaleform/gfx/as3/as3_avmstage.h:112
namespace ns_Scaleform_GFx_AS3_Stage_GetCurrentStageOrientation {
namespace Scaleform { namespace GFx {

class ASString
{
public:
    void* pNode;
};

namespace AS3 {

class Stage
{
public:
    const ASString& GetCurrentStageOrientation() const;

    char DisplayObjContainerBase[272];
    void* pRoot;
    void* FrameCounterObj;
    ASString CurrentStageOrientation;
    unsigned int MouseCursorEventCnt;
};

// src: PC_PDB_2019 0x142251b80
// Returns the orientation string kept in the stage.
const ASString& Stage::GetCurrentStageOrientation() const
{
    return CurrentStageOrientation;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Stage_GetCurrentStageOrientation

// @f4 0x142251b90  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:356
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_VectorBase_unsigned_long_GetDefaultValue();
};

int BGSActionData::Scaleform_GFx_AS3_VectorBase_unsigned_long_GetDefaultValue() {
    return 0;
}

// @f4 0x142251ba0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.h:286
struct Header
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint16_t count;
};

int64_t Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_GetDescSize(Header* header, uint32_t index)
{
    int words = (header->count + 31) / 32;
    return (int64_t)(words * 4) + (int64_t)index * 40;
}

// @f4 0x142251bd0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.h:285
// src: PC_PDB_2019 0x142251bd0
void* Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_GetDescs(void* self) {
    unsigned short raw = *(unsigned short*)((char*)self + 0xa);
    int slots = (raw + 31) / 32;
    void* base = *(void**)self;
    return (char*)base + slots * 4;
}

// @f4 0x142251bf0  Scaleform/gfx/GFx_PlayerImpl.h:1219
namespace ns_Scaleform_GFx_MovieImpl_GetDeviceOrientation {
namespace Scaleform
{
namespace GFx
{
// The orientation values the player reports to ActionScript.
namespace OrientationEvent
{
enum OrientationType : int;
}

class MovieImpl
{
public:
    OrientationEvent::OrientationType GetDeviceOrientation() const;
};
}
}

// src: PC_PDB_2019 0x142251bf0
Scaleform::GFx::OrientationEvent::OrientationType Scaleform::GFx::MovieImpl::GetDeviceOrientation() const
{
    // The orientation word sits at 0x3120 of the movie object; its layout is
    // not part of this unit.
    return *(const OrientationEvent::OrientationType*)(this + 0x3120);
}
}   // namespace ns_Scaleform_GFx_MovieImpl_GetDeviceOrientation

// @f4 0x142251c00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.h:118
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_GetEnclosedClassTraits {
struct Vector_uint;
struct Object2;
struct Object3;

struct Vector_uint
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    void* GetEnclosedClassTraits();
};

struct Object2
{
    uint8_t pad0[0x80];
    Object3* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x208];
    void* m208; // +0x208
};


void* Vector_uint::GetEnclosedClassTraits()
{
    return m28->m80->m208;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_GetEnclosedClassTraits

// @f4 0x142251c20  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.h:86
// Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_GetFilterData: returns the 64-bit value stored at offset 0x40 of the object.
uint64_t Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_GetFilterData(const void* self) {
    return *reinterpret_cast<const uint64_t*>(static_cast<const char*>(self) + 0x40);
}

// @f4 0x142251c30  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:148
namespace ns_Scaleform_GFx_AS3_ArrayBase_GetFixed {
struct ArrayBase
{
    unsigned __int64 unk00;
    unsigned char value;
    unsigned char GetFixed() const;
};
unsigned char ArrayBase::GetFixed() const
{
    return value;
}
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_GetFixed

// @f4 0x142251c40  Scaleform/gfx/GFx_Sprite.h:285
namespace ns_Scaleform_GFx_Sprite_GetFrameCount {
struct Sprite;
struct TimelineDef;

struct Sprite
{
    uint8_t pad0[0x110];
    TimelineDef* m110; // +0x110
    void GetFrameCount();
};

struct TimelineDef
{
    virtual void vf0();
    virtual void GetKey();
    virtual void GetResourceTypeCode();
    virtual void GetResourceReport();
    virtual void GetType();
    virtual void Display();
    virtual void DefPointTestLocal();
    virtual void GetBoundsLocal();
    virtual void GetRectBoundsLocal();
    virtual void GetVersion();
    virtual void GetFrameCount();
};


void Sprite::GetFrameCount()
{
    m110->GetFrameCount();
}
}   // namespace ns_Scaleform_GFx_Sprite_GetFrameCount

// @f4 0x142251c50  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:921
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_GetFrameScript {
struct Node
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    void* unk10;
};

void* Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Get(void* base);
void Scaleform_GFx_AS3_Value_Assign_AS3_All(void* target, Node* node);

bool Scaleform_GFx_AS3_Instances_fl_display_MovieClip_GetFrameScript(void* base, void* frame, void* pmethod)
{
    Node* node = static_cast<Node*>(Scaleform_GFx_AS3_Instances_fl_display_MovieClip_FrameScript_Get(static_cast<char*>(base) + 0x80));
    if (node != 0)
    {
        int kind = node->flags & 0x1f;
        if (kind < 0xc)
        {
            if ((uint32_t)(kind - 5) > 2)
                return false;
        }
        if ((uint32_t)(kind - 0xc) <= 3 || kind == 0xa)
        {
            if (node->unk10 == 0)
                return false;
        }
        Scaleform_GFx_AS3_Value_Assign_AS3_All(pmethod, node);
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_GetFrameScript

// @f4 0x142251cb0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.h:123
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_Instances_fl_display_Sprite_GetFrameScript()
{
    return false;
}

// @f4 0x142251cc0  Scaleform/gfx/as3/obj/geom/as3_obj_geom_rectangle.h:105
// A Rectangle's data: an fl::Object base subobject followed by four doubles.
struct RectangleData {
    char base[0x40];
    double height;
    double width;
    double x;
    double y;
};

// Returns the rectangle's height.
double Scaleform_GFx_AS3_Instances_fl_geom_Rectangle_GetHeight(const RectangleData* self) {
    return self->height;
}

// @f4 0x142251cd0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:135
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_GetImageResource {
struct Bitmap
{
    uint8_t unk00[0x70];
    void* pBitmapData;
};

#ifdef __clang__
// RecreateRenderNode consumes the entire image pointer, including the high half.
struct ImageResource;
ImageResource* Scaleform_GFx_AS3_Instances_fl_display_BitmapData_GetImageResource(void*)
    __asm__("?Scaleform_GFx_AS3_Instances_fl_display_BitmapData_GetImageResource@ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_GetImageResource@@YAIPEAX@Z");
ImageResource* Scaleform_GFx_AS3_Instances_fl_display_Bitmap_GetImageResource(Bitmap*)
    __asm__("?Scaleform_GFx_AS3_Instances_fl_display_Bitmap_GetImageResource@ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_GetImageResource@@YAIPEAUBitmap@1@@Z");
ImageResource* Scaleform_GFx_AS3_Instances_fl_display_Bitmap_GetImageResource(Bitmap* obj)
#else
uint32_t Scaleform_GFx_AS3_Instances_fl_display_BitmapData_GetImageResource(void* ptr);

uint32_t Scaleform_GFx_AS3_Instances_fl_display_Bitmap_GetImageResource(Bitmap* obj)
#endif
{
    void* ptr = obj->pBitmapData;
    if (ptr != 0)
        return Scaleform_GFx_AS3_Instances_fl_display_BitmapData_GetImageResource(ptr);
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_GetImageResource

// @f4 0x142251f30  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:62
namespace ns_Scaleform_GFx_AS3_AS3ByteArray_DIPixelProvider_GetLength {
struct AS3ByteArray_DIPixelProvider;
struct ByteArray;

struct AS3ByteArray_DIPixelProvider
{
    uint8_t pad0[0x8];
    ByteArray* PixelArray; // +0x8
};

struct ByteArray
{
    uint8_t pad0[0x48];
    int Length; // +0x48
};


int Scaleform_GFx_AS3_AS3ByteArray_DIPixelProvider_GetLength(AS3ByteArray_DIPixelProvider* apArg1)
{
    return apArg1->PixelArray->Length;
}
}   // namespace ns_Scaleform_GFx_AS3_AS3ByteArray_DIPixelProvider_GetLength

// @f4 0x142251f40  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:86
namespace ns_Scaleform_GFx_AS3_AS3Vectoruint_DIPixelProvider_GetLength {
struct AS3Vectoruint_DIPixelProvider;

struct AS3Vectoruint_DIPixelProvider
{
    uint8_t pad0[0x10];
    void* PixelVector; // +0x10
};

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthGet_ulong(void*, void*);

int Scaleform_GFx_AS3_AS3Vectoruint_DIPixelProvider_GetLength(AS3Vectoruint_DIPixelProvider* apArg1)
{
    int tmp;
    Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthGet_ulong(apArg1->PixelVector, &tmp);
    return tmp;
}
}   // namespace ns_Scaleform_GFx_AS3_AS3Vectoruint_DIPixelProvider_GetLength

// @f4 0x142252250  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:644
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_GetSceneInfo {
namespace Scaleform {
namespace GFx {

namespace MovieDataDef {
struct SceneInfo
{
    uint8_t pad0[0x10];
    uint32_t Offset;
    uint32_t NumFrames;
    uint8_t pad18[0x20];
};
}

namespace AS3 {
namespace Instances {
namespace fl_display {

struct LoadTaskData
{
    uint8_t pad0[0x40];
};

struct MovieClip
{
    uint8_t pad0[0x60];
    void* sub60;

    const MovieDataDef::SceneInfo* GetSceneInfo(unsigned int frameNumber) const;
};

}
}
}
}
}

extern "C" Scaleform::GFx::MovieDataDef::SceneInfo* Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef(Scaleform::GFx::AS3::Instances::fl_display::LoadTaskData* task, uint64_t* cnt);

// src: PC_PDB_2019 0x142252250
const Scaleform::GFx::MovieDataDef::SceneInfo* Scaleform::GFx::AS3::Instances::fl_display::MovieClip::GetSceneInfo(unsigned int frameNumber) const
{
    void** sub = *(void***)((uint8_t*)this + 0x60);
    void* taskObj = *(void**)((uint8_t*)sub + 0x110);
    void*** taskVtbl = (void***)taskObj;
    int state = ((int (*)(void*))(*taskVtbl)[4])(taskObj);
    if (state == 2)
    {
        uint64_t cnt = 0;
        void*** subVtbl = (void***)sub;
        void* movieData = ((void* (*)(void*))(*subVtbl)[66])(sub);
        void* holder = *(void**)((uint8_t*)movieData + 0x38);
        void* data = *(void**)((uint8_t*)holder + 0x18);
        void* task = *(void**)((uint8_t*)data + 0x40);
        Scaleform::GFx::MovieDataDef::SceneInfo* scenes = Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef((LoadTaskData*)task, &cnt);

        if (cnt)
        {
            uint64_t index = 0;
            uint32_t* fields = (uint32_t*)((uint8_t*)scenes + 0x10);
            do
            {
                uint32_t offset = fields[0];
                if (frameNumber >= offset)
                {
                    uint32_t end = fields[1] + offset;
                    if (frameNumber < end)
                        return scenes + index;
                }
                ++index;
                fields = (uint32_t*)((uint8_t*)fields + 0x38);
            } while (index < cnt);
        }
    }
    return nullptr;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_GetSceneInfo

// @f4 0x142252300  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:669
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_GetSceneInfoByName {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class String
    {
    public:
        struct DataDesc
        {
            UPInt Size;
            int RefCount;
            char Data[1];
        };

        DataDesc* GetData() const { return (DataDesc*)(HeapTypeBits & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }

        union
        {
            DataDesc* pData;
            UPInt HeapTypeBits;
        };
    };

    class StringDH : public String
    {
    public:
        void* pHeap;
    };

    namespace GFx
    {
        struct ASStringNode
        {
            const char* pData;
        };

        class ASString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }

            ASStringNode* pNode;
        };

        class MovieDataDef
        {
        public:
            struct SceneInfo
            {
                StringDH Name;
                unsigned long Offset;
                unsigned long NumFrames;
                void* Labels[4];
            };

            class LoadTaskData
            {
            public:
                // GetScenes: unnamed in the symbol map
                SceneInfo* Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef(UPInt* count) const;
            };

            void* unk00[8];
            LoadTaskData* pData;
        };

        // stand-in: the movie def keeps its data def at 0x18
        class MovieDefBindData
        {
        public:
            void* unk00[3];
            MovieDataDef* pDataDef;
        };

        class MovieDefImpl
        {
        public:
            MovieDataDef* GetDataDef() const { return pBindData->pDataDef; }

            void* unk00[7];
            MovieDefBindData* pBindData;
        };

        class CharacterDef
        {
        public:
            enum CharacterDefType
            {
                Sprite = 2
            };

            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual void vf18();
            virtual CharacterDefType GetType() const;
        };

        class Sprite
        {
        public:
                virtual void vf000();
                virtual void vf008();
                virtual void vf010();
                virtual void vf018();
                virtual void vf020();
                virtual void vf028();
                virtual void vf030();
                virtual void vf038();
                virtual void vf040();
                virtual void vf048();
                virtual void vf050();
                virtual void vf058();
                virtual void vf060();
                virtual void vf068();
                virtual void vf070();
                virtual void vf078();
                virtual void vf080();
                virtual void vf088();
                virtual void vf090();
                virtual void vf098();
                virtual void vf0a0();
                virtual void vf0a8();
                virtual void vf0b0();
                virtual void vf0b8();
                virtual void vf0c0();
                virtual void vf0c8();
                virtual void vf0d0();
                virtual void vf0d8();
                virtual void vf0e0();
                virtual void vf0e8();
                virtual void vf0f0();
                virtual void vf0f8();
                virtual void vf100();
                virtual void vf108();
                virtual void vf110();
                virtual void vf118();
                virtual void vf120();
                virtual void vf128();
                virtual void vf130();
                virtual void vf138();
                virtual void vf140();
                virtual void vf148();
                virtual void vf150();
                virtual void vf158();
                virtual void vf160();
                virtual void vf168();
                virtual void vf170();
                virtual void vf178();
                virtual void vf180();
                virtual void vf188();
                virtual void vf190();
                virtual void vf198();
                virtual void vf1a0();
                virtual void vf1a8();
                virtual void vf1b0();
                virtual void vf1b8();
                virtual void vf1c0();
                virtual void vf1c8();
                virtual void vf1d0();
                virtual void vf1d8();
                virtual void vf1e0();
                virtual void vf1e8();
                virtual void vf1f0();
                virtual void vf1f8();
                virtual void vf200();
                virtual void vf208();
                virtual MovieDefImpl* GetResourceMovieDef() const;

                CharacterDef* GetDef() const { return pDef; }

                void* unk08[33];
                CharacterDef* pDef;
        };

        namespace AS3
        {
            namespace Instances
            {
                namespace fl_display
                {
                    // stand-in: the display object is at 0x60
                    class MovieClip
                    {
                    public:
                        Sprite* GetSprite() const { return pDispObj; }
                        const MovieDataDef::SceneInfo* GetSceneInfoByName(const ASString& name) const;

                        void* unk00[12];
                        Sprite* pDispObj;
                    };

                    // src: PC_PDB_2019 0x142252300
                    const MovieDataDef::SceneInfo* MovieClip::GetSceneInfoByName(const ASString& name) const
                    {
                        Sprite* spr = GetSprite();
                        if (spr->GetDef()->GetType() == CharacterDef::Sprite)
                        {
                            UPInt cnt = 0;
                            MovieDataDef::LoadTaskData* pdata = spr->GetResourceMovieDef()->GetDataDef()->pData;
                            const MovieDataDef::SceneInfo* scenes = pdata->Scaleform_GFx_MovieDataDef_LoadTaskData_GetScenes_GFx_MovieDef(&cnt);
                            for (UPInt i = 0; i < cnt; ++i)
                            {
                                if (strcmp(name.ToCStr(), scenes[i].Name.ToCStr()) == 0)
                                    return &scenes[i];
                            }
                        }
                        return NULL;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_GetSceneInfoByName

// @f4 0x142252890  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:916
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_HasFrameScript {
struct MovieClip;

struct MovieClip
{
    uint8_t pad0[0x88];
    unsigned short m88; // +0x88
};


bool Scaleform_GFx_AS3_Instances_fl_display_MovieClip_HasFrameScript(MovieClip* apArg1)
{
    return (apArg1->m88 != 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_MovieClip_HasFrameScript

// @f4 0x1422528a0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.h:122
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_Instances_fl_display_Sprite_HasFrameScript()
{
    return false;
}

// @f4 0x1422528b0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1206
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_HasLoaderInfo {
struct DisplayObject;

struct DisplayObject
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    bool HasLoaderInfo();
};


bool DisplayObject::HasLoaderInfo()
{
    return (m58 != 0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_HasLoaderInfo

// @f4 0x1422528c0  Scaleform/render/render_types2d.h:447
namespace ns_Scaleform_Render_Rect_long_Height {
// src: PC_PDB_2019 0x1422528c0

namespace Scaleform
{
    namespace Render
    {
        // An axis-aligned rectangle.
        template <class T>
        class Rect
        {
        public:
            // src: PC_PDB_2019 0x1422528c0
            T Height() const
            {
                return y2 - y1;
            }

        private:
            T x1;
            T y1;
            T x2;
            T y2;
        };

        template class Rect<long>;
    }
}
}   // namespace ns_Scaleform_Render_Rect_long_Height

// @f4 0x1422528d0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:183
void Scaleform_GFx_AS3_Instances_fl_display_Bitmap_CreateStageObject(void* self);

void Scaleform_GFx_AS3_Instances_fl_display_Bitmap_InitInstance(void* self, uint8_t flag)
{
    if (flag)
        return;
    Scaleform_GFx_AS3_Instances_fl_display_Bitmap_CreateStageObject(self);
}

// @f4 0x1422528e0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:1127
void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_CreateLibraryObject(void* object, int value, int flags);

void Scaleform_GFx_AS3_Instances_fl_display_BitmapData_InitInstance(void* object, uint8_t flag)
{
    if (!flag)
        Scaleform_GFx_AS3_Instances_fl_display_BitmapData_CreateLibraryObject(object, 0, 0);
}

// @f4 0x142252a10  Scaleform/gfx/as3/obj/display/as3_obj_display_shape.cpp:86
void Scaleform_GFx_AS3_Instances_fl_display_Shape_CreateStageObject(void* self);

void Scaleform_GFx_AS3_Instances_fl_display_Shape_InitInstance(void* self, uint8_t flag)
{
    if (flag)
        return;
    Scaleform_GFx_AS3_Instances_fl_display_Shape_CreateStageObject(self);
}

// @f4 0x142252a20  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:278
void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_CreateStageObject(void* self);

void Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_InitInstance(void* self, uint8_t flag)
{
    if (flag)
        return;
    Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_CreateStageObject(self);
}

// @f4 0x142252a30  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:350
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_InitInstance {
typedef uint64_t (*Callback1R)(uint64_t);
extern void Scaleform_GFx_AS3_MovieRoot_AddScriptableMovieClip(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_AS3_AvmDisplayObj_GetAS3Root(uint64_t);
extern void Scaleform_GFx_AS3_Instances_fl_display_Sprite_CreateStageObject(void);

void Scaleform_GFx_AS3_Instances_fl_display_Sprite_InitInstance(int64_t *self,bool extCall)
{
  int64_t value1;
  char value2;
  uint64_t aS3Root;

  if (extCall == '\0') {
    Scaleform_GFx_AS3_Instances_fl_display_Sprite_CreateStageObject();
    value1 = self[0xc];
    aS3Root = Scaleform_GFx_AS3_AvmDisplayObj_GetAS3Root((uint64_t)(value1 + (uint64_t)*(uint8_t *)(value1 + 0x6d) * 4));
    Scaleform_GFx_AS3_MovieRoot_AddScriptableMovieClip((uint64_t)(aS3Root), (uint64_t)(value1));
  }
  value2 = (char)(((Callback1R)(*(uint64_t *)(*self + 0xb8)))((uint64_t)(self)));
  if (value2 != '\0') {
    *(uint16_t *)(self[0xc] + 0x6a) = *(uint16_t *)(self[0xc] + 0x6a) | 0x800;
  }
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Sprite_InitInstance

// @f4 0x142252b20  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.h:122
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_GFx_AS3_Instances_fl_display_MovieClip_IsMovieClip()
{
    return true;
}

// @f4 0x142252b30  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.h:124
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool Scaleform_GFx_AS3_Instances_fl_display_Sprite_IsMovieClip()
{
    return false;
}

// @f4 0x142252b40  Scaleform/gfx/as3/as3_gc.h:559
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseCall();

bool Scaleform_GFx_AS3_RefCountCollector_328_IsReleaseOp(void* ptr)
{
    return ptr == (void*)&Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseCall;
}

// @f4 0x142252b50  Scaleform/gfx/as3/as3_object.h:464
bool Scaleform_GFx_AS3_IsSprite(uint32_t value)
{
    return value - 0x19 <= 1;
}

// @f4 0x142252b60  Scaleform/render/Render_DrawableImage.h:169
struct DrawableImage
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 pTexture;
    unsigned __int64 pUpdateSync;
    unsigned __int64 pInverseMatrix;
    unsigned __int64 pPrev;
    unsigned __int64 pNext;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned char Transparent;
    unsigned char IsTransparent() const;
};
unsigned char DrawableImage::IsTransparent() const
{
    return Transparent;
}

// @f4 0x142252b70  Scaleform/gfx/GFx_InteractiveObject.h:175
namespace ns_Scaleform_GFx_InteractiveObject_IsUseHandCursorFlagTrue {
struct InteractiveObject;

struct InteractiveObject
{
    uint8_t pad0[0xb8];
    int mb8; // +0xb8
    bool IsUseHandCursorFlagTrue();
};


bool InteractiveObject::IsUseHandCursorFlagTrue()
{
    return ((mb8 & 0x600) == 0x600);
}
}   // namespace ns_Scaleform_GFx_InteractiveObject_IsUseHandCursorFlagTrue

// @f4 0x142252b90  Scaleform/gfx/as3/obj/display/as3_obj_display_avm1movie.h:106
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(Object2*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_MakeInstance(Object* apArg1, void* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(result, t);
        apArg1->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_vftable;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_MakeInstance

// @f4 0x142252c00  Scaleform/gfx/as3/obj/system/as3_obj_system_applicationdomain.h:160
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_system_ApplicationDomain_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_system_ApplicationDomain_MakeInstance

// @f4 0x142252c50  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.h:196
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_MakeInstance {
struct Bitmap;
struct Object2;

struct Bitmap
{
    void* m0; // +0x0
    void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_MakeInstance(void* apArg2) throw();
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x68u];
    void* m70; // +0x70
    int m78; // +0x78
    unsigned char m7c; // +0x7c
};

extern bool Scaleform_GFx_AS3_Instances_fl_display_Bitmap_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*) throw();
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(Object2*, void*) throw();
void* Bitmap::Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_MakeInstance(void* t)
{
    Object2* __restrict result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (nullptr != result)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(result, t);
        (&this->m0)[0] = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_display_Bitmap_vftable;
        (&result->m70)[0] = 0;
        result->m78 = 0;
        result->m7c = 1;
        return this;
    }
    this->m0 = result;
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_MakeInstance

// @f4 0x142252cd0  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.h:410
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_display_BitmapData_vftable[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

namespace Instances
{
namespace fl
{
class Object
{
public:
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x38];
};
}
namespace fl_display
{
class BitmapData : public fl::Object
{
public:
    explicit BitmapData(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        vtable = Scaleform_GFx_AS3_Instances_fl_display_BitmapData_vftable;
        x = 0.0;
        y = 0.0;
        z = 0.0;
        w = 0.0;
        bool* flag = &flag60;
        *flag = 1;
        field64 = 0;
    }

private:
    double x;
    double y;
    double z;
    double w;
    bool flag60;
    int field64;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class BitmapData : public fl::Object
{
public:
    static Pickable<Instances::fl_display::BitmapData> MakeInstance(BitmapData& t);
};

// src: PC_PDB_2019 0x142252cd0
Pickable<Instances::fl_display::BitmapData> BitmapData::MakeInstance(BitmapData& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::BitmapData>(
        storage ? new (storage) Instances::fl_display::BitmapData(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_MakeInstance

// @f4 0x142252d50  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.h:583
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_MakeInstance {
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_MakeInstance(void **slot, void *t)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(parent, t);
    else
        *slot = 0;
    return slot;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_MakeInstance

// @f4 0x142252da0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.h:257
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(Object*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_MakeInstance(Object2* apArg1, void* t)
{
    Object* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(result, t);
        result->m70 = 0;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_vftable;
        apArg1->m0 = result;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_MakeInstance

// @f4 0x142252e20  Scaleform/gfx/as3/obj/display/as3_obj_display_framelabel.h:152
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_MakeInstance {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    Object3* m28;
    uint8_t pad30[0x10];
    unsigned int m40;
    uint8_t pad44[0x4];
    void* m48;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* m80;
};

struct Object4
{
    uint8_t pad0[0x10];
    Object5* m10;
};

struct Object5
{
    uint8_t pad0[0x208];
    Object6* m208;
};

struct Object6
{
    uint8_t pad0[0x40];
    uint8_t m40;
};

struct Object7
{
    uint8_t pad0[0x18];
    int m18;
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_MakeInstance(Object2* __restrict apArg1, void* t)
{
    Object* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        Object3* value3 = result->m28;
        result->m40 = 0xffffffff;
        apArg1->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_vftable;
        unsigned char* hoist0 = &value3->m80->m10->m208->m40;
        result->m48 = hoist0;
        Object7* sub = (Object7*)hoist0;
        ++(&sub->m18)[0];
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_MakeInstance

// @f4 0x142252f30  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.h:187
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_vftable[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
struct ASStringNode
{
    char nodeState[0x18];
    volatile int RefCount;
};

class ASStringManager
{
public:
    __declspec(nothrow) ASStringNode* CreateStringNode(const char* str);
};

namespace AS3
{
class MovieRoot
{
public:
    char rootState[0x208];
    ASStringManager* pStringMgr;
};

class VM
{
public:
    char vmState[0x10];
    MovieRoot* pMovieRoot;
};

class Traits
{
public:
    void* Alloc() const;

    char traitsState[0x80];
    VM* pVM;
};

namespace Instances { namespace fl_display { class GraphicsPath; } }

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class GraphicsPath : public fl::Object
{
public:
    static Pickable<Instances::fl_display::GraphicsPath> MakeInstance(GraphicsPath& t);
};
}
}

namespace Instances
{
namespace fl
{
class Object
{
protected:
    __declspec(nothrow) Object(InstanceTraits::Traits& traits);
    const void* const* vtable;

    char objectState[0x20];
    AS3::Traits* pTraits;
    char objectTail[0x10];
};
}

namespace fl_display
{
class GraphicsPath : public fl::Object
{
public:
    __forceinline explicit GraphicsPath(InstanceTraits::Traits& traits) : Object(traits)
    {
        const void* const** vt = (const void* const**)this;
        *vt = Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_vftable;
        field40 = 0;
        field48 = 0;
        ASStringManager* mgr = pTraits->pVM->pMovieRoot->pStringMgr;
        ASStringNode* node = mgr->CreateStringNode("evenOdd");
        field50 = node;
        ++node->RefCount;
    }

private:
    __int64 field40;
    __int64 field48;
    ASStringNode* field50;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x142252f30
Pickable<Instances::fl_display::GraphicsPath> GraphicsPath::MakeInstance(GraphicsPath& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::GraphicsPath>(
        storage ? new (storage) Instances::fl_display::GraphicsPath(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_MakeInstance

// @f4 0x142252fd0  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.h:224
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(Object2*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_MakeInstance(Object* apArg1, void* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(result, t);
        apArg1->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;
        result->m70 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_MakeInstance

// @f4 0x142253050  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.h:219
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_display_Loader_vftable[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class DisplayObject : public fl::Object {};
class DisplayObjectContainer : public DisplayObject {};
}
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
protected:
    __declspec(nothrow) explicit DisplayObject(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x68];
};

class Loader : public DisplayObject
{
public:
    explicit Loader(InstanceTraits::Traits& traits) : DisplayObject(traits)
    {
        field70 = 0;
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_display_Loader_vftable;
        field78 = 0;
    }

private:
    __int64 field70;
    __int64 field78;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class Loader : public DisplayObjectContainer
{
public:
    static Pickable<Instances::fl_display::Loader> MakeInstance(Loader& t);
};

// src: PC_PDB_2019 0x142253050
Pickable<Instances::fl_display::Loader> Loader::MakeInstance(Loader& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::Loader>(
        storage ? new (storage) Instances::fl_display::Loader(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_MakeInstance

// @f4 0x142253160  Scaleform/gfx/as3/obj/display/as3_obj_display_morphshape.h:106
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_MorphShape_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(Object2*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_MakeInstance(Object* apArg1, void* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(result, t);
        apArg1->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_display_MorphShape_vftable;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_MakeInstance

// @f4 0x1422531d0  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.h:328
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_display_MovieClip_vftable[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class DisplayObject : public fl::Object {};
class DisplayObjectContainer : public DisplayObject {};
class Sprite : public DisplayObjectContainer {};
}
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
protected:
    __declspec(nothrow) explicit DisplayObject(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x68];
};

class MovieClip : public DisplayObject
{
public:
    explicit MovieClip(InstanceTraits::Traits& traits) : DisplayObject(traits)
    {
        field70 = 0;
        field78 = 0;
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_display_MovieClip_vftable;
        field80 = 0;
        field88 = 0;
    }

private:
    __int64 field70;
    __int64 field78;
    __int64 field80;
    int field88;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class MovieClip : public Sprite
{
public:
    static Pickable<Instances::fl_display::MovieClip> MakeInstance(MovieClip& t);
};

// src: PC_PDB_2019 0x1422531d0
Pickable<Instances::fl_display::MovieClip> MovieClip::MakeInstance(MovieClip& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::MovieClip>(
        storage ? new (storage) Instances::fl_display::MovieClip(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_MakeInstance

// @f4 0x142253250  Scaleform/gfx/as3/obj/display/as3_obj_display_scene.h:153
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_display_Scene_vftable[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
}

namespace Instances
{
namespace fl
{
class Object
{
public:
protected:
    __declspec(nothrow) explicit Object(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x38];
};
}
namespace fl_display
{
class Scene : public fl::Object
{
public:
    explicit Scene(InstanceTraits::Traits& traits) : fl::Object(traits)
    {
        vtable = Scaleform_GFx_AS3_Instances_fl_display_Scene_vftable;
        x = 0.0;
        y = 0.0;
    }

private:
    double x;
    double y;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class Scene : public fl::Object
{
public:
    static Pickable<Instances::fl_display::Scene> MakeInstance(Scene& t);
};

// src: PC_PDB_2019 0x142253250
Pickable<Instances::fl_display::Scene> Scene::MakeInstance(Scene& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::Scene>(
        storage ? new (storage) Instances::fl_display::Scene(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_MakeInstance

// @f4 0x1422532c0  Scaleform/gfx/as3/obj/display/as3_obj_display_shape.h:131
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_Shape_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(Object2*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_MakeInstance(Object* apArg1, void* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(result, t);
        apArg1->m0 = result;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_display_Shape_vftable;
        result->m70 = 0;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_MakeInstance

// @f4 0x142253340  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.h:229
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_vftable[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class DisplayObject : public fl::Object {};
class DisplayObjectContainer : public DisplayObject {};
class Sprite : public DisplayObjectContainer {};
class InteractiveObject : public DisplayObjectContainer {};
}
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
protected:
    __declspec(nothrow) explicit DisplayObject(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x68];
};

class SimpleButton : public DisplayObject
{
public:
    explicit SimpleButton(InstanceTraits::Traits& traits) : DisplayObject(traits)
    {
        field70 = 0;
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_vftable;
        field78 = 0;
        field80 = 0;
        field88 = 0;
        field90 = 0;
    }

private:
    __int64 field70;
    __int64 field78;
    __int64 field80;
    __int64 field88;
    __int64 field90;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class SimpleButton : public InteractiveObject
{
public:
    static Pickable<Instances::fl_display::SimpleButton> MakeInstance(SimpleButton& t);
};

// src: PC_PDB_2019 0x142253340
Pickable<Instances::fl_display::SimpleButton> SimpleButton::MakeInstance(SimpleButton& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::SimpleButton>(
        storage ? new (storage) Instances::fl_display::SimpleButton(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_MakeInstance

// @f4 0x1422533d0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.h:238
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_MakeInstance {
extern "C" const void* const Scaleform_GFx_AS3_Instances_fl_display_Sprite_vftable[];

namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{
class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits
{
class Traits : public AS3::Traits {};
namespace fl
{
class Object : public Traits {};
}
namespace fl_display
{
class DisplayObject : public fl::Object {};
class DisplayObjectContainer : public DisplayObject {};
}
}

namespace Instances
{
namespace fl_display
{
class DisplayObject
{
public:
protected:
    __declspec(nothrow) explicit DisplayObject(InstanceTraits::Traits& traits);

    const void* const* vtable;

private:
    char objectState[0x68];
};

class Loader : public DisplayObject
{
public:
    explicit Loader(InstanceTraits::Traits& traits) : DisplayObject(traits)
    {
        field70 = 0;
        ((const void**)this)[0] = Scaleform_GFx_AS3_Instances_fl_display_Sprite_vftable;
        field78 = 0;
    }

private:
    __int64 field70;
    __int64 field78;
};
}
}

namespace InstanceTraits
{
namespace fl_display
{
class Loader : public DisplayObjectContainer
{
public:
    static Pickable<Instances::fl_display::Loader> Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_MakeInstance(Loader& t);
};

// src: PC_PDB_2019 0x142253050
Pickable<Instances::fl_display::Loader> Loader::Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_MakeInstance(Loader& t)
{
    void* storage = t.Alloc();
    return Pickable<Instances::fl_display::Loader>(
        storage ? new (storage) Instances::fl_display::Loader(t) : 0);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_MakeInstance

// @f4 0x142253440  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.h:501
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_MakeInstance {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
};

struct Object2
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_Stage_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(Object*, void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_MakeInstance(Object2* apArg1, void* t)
{
    Object* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(result, t);
        result->m70 = 0;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_display_Stage_vftable;
        apArg1->m0 = result;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_MakeInstance

// @f4 0x1422534c0  Scaleform/gfx/as3/obj/display/as3_obj_display_avm1movie.cpp:61
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_vftable[];

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_MakeObject(void* object, void* result, void* t)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(created, t);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_display_AVM1Movie_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(result, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_AVM1Movie_MakeObject

// @f4 0x142253520  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:303
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_MakeObject {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
    int m78; // +0x78
    unsigned char m7c; // +0x7c
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_Bitmap_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(Object*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value4;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_display_Bitmap_vftable;
        (&result->m70)[0] = 0;
        result->m78 = 0;
        result->m7c = 1;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value4);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Bitmap_MakeObject

// @f4 0x142253590  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:1392
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_MakeObject {
// src: PC_PDB_2019 0x142253590 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_BitmapData_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
void Scaleform_GFx_AS3_Value_Pick_Object(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(uint8_t*, uint8_t*);

void Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_MakeObject(uint8_t* self, uint8_t* result, uint8_t* t)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* alloc;
    alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (((uint64_t)alloc != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(alloc, t);
        *(uint64_t*)(alloc) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_display_BitmapData_vftable;
        *(uint64_t*)(alloc + 0x40) = (uint64_t)0;
        *(uint64_t*)(alloc + 0x48) = (uint64_t)0;
        *(uint64_t*)(alloc + 0x50) = (uint64_t)0;
        *(uint64_t*)(alloc + 0x58) = (uint64_t)0;
        ((uint8_t*)(alloc + 0x60))[0] = (uint8_t)0x1;
        *(uint32_t*)(alloc + 0x64) = 0;
        v0 = 0;
        v1 = alloc;
    } else {
        v0 = 0;
        v1 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, v1);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_BitmapData_MakeObject

// @f4 0x142253610  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1397
void* Scaleform_GFx_AS3_Traits_Alloc(void* object);
void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* destination, void* value);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObject_MakeObject(void* object, void* destination, void* source)
{
    void* found = Scaleform_GFx_AS3_Traits_Alloc(source);
    if (found)
        found = Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(found, source);
    return Scaleform_GFx_AS3_Value_Pick_Object(destination, found);
}

// @f4 0x142253650  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:588
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_MakeObject {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void*,void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void* target, void* object);

void Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_MakeObject(void* target, void* result, void* t)
{
    void* object = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (object != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(object, t);
        *(void**)((uint8_t*)object + 0x70) = 0;
        *(void**)object = &Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_vftable;
    }
    else
    {
        object = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, object);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_DisplayObjectContainer_MakeObject

// @f4 0x1422536b0  Scaleform/gfx/as3/obj/display/as3_obj_display_framelabel.cpp:92
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_MakeObject {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_vftable;

struct Counted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t counter;
};

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Counted counted;
};

struct LevelC
{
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    Owner* field208;
};

struct LevelB
{
    uint64_t unk00;
    uint64_t unk08;
    LevelC* field10;
};

struct LevelA
{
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    LevelB* field80;
};

struct Object
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    LevelA* unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t status;
    uint32_t unk44;
    Counted* unk48;
};
void* Scaleform_GFx_AS3_Traits_Alloc(void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object* object, void* tag);
void Scaleform_GFx_AS3_Value_Pick_Object(void* output, void* object);

void Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_MakeObject(void* self, void* output, void* t)
{
    Object* object = reinterpret_cast<Object*>(Scaleform_GFx_AS3_Traits_Alloc(t));
    void* result;

    if (object != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(object, t);
        object->status = -1;
        object->vtable = &Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_vftable;

        LevelA* a = object->unk28;
        LevelB* b = a->field80;
        LevelC* c = b->field10;
        Owner* owner = c->field208;
        Counted* counted = &owner->counted;

        object->unk48 = counted;
        ++counted->counter;

        result = object;
    }
    else
    {
        result = 0;
    }

    Scaleform_GFx_AS3_Value_Pick_Object(output, result);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_FrameLabel_MakeObject

// @f4 0x142253730  Scaleform/gfx/as3/obj/display/as3_obj_display_graphics.cpp:934
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_MakeObject {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_Graphics_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value4;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_display_Graphics_vftable;
        (&result->m40)[0] = 0;
        result->m48 = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value4);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Graphics_MakeObject

// @f4 0x1422537a0  Scaleform/gfx/as3/obj/display/as3_obj_display_graphicspath.cpp:211
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_MakeObject {
// src: PC_PDB_2019 0x1422537a0 (declaration types; members are read and written at byte offsets)

extern uint8_t str_evenOdd[];
extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
uint8_t* Scaleform_GFx_ASStringManager_CreateStringNode_char(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_Value_Pick_Object(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(uint8_t*, uint8_t*);

void Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_MakeObject(uint8_t* self, uint8_t* result, uint8_t* t)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* alloc;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint8_t* r5;
    alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (((uint64_t)alloc != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(alloc, t);
        *(uint64_t*)(alloc) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_display_GraphicsPath_vftable;
        ((uint64_t*)(alloc + 0x40))[0] = (uint64_t)0;
        *(uint64_t*)(alloc + 0x48) = (uint64_t)0;
        t1 = ((uint64_t*)(alloc + 0x28))[0];
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x80);
        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x10);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x208);
        r5 = Scaleform_GFx_ASStringManager_CreateStringNode_char((uint8_t*)t4, str_evenOdd);
        *(uint64_t*)(alloc + 0x50) = (uint64_t)r5;
        *(uint32_t*)(r5 + 0x18) = (*(uint32_t*)(r5 + 0x18) + 1);
        v0 = r5;
        v1 = alloc;
    } else {
        v0 = 0;
        v1 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, v1);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_GraphicsPath_MakeObject

// @f4 0x142253840  Scaleform/gfx/as3/obj/display/as3_obj_display_interactiveobject.cpp:248
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_MakeObject {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;

struct Object
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
};
void* Scaleform_GFx_AS3_Traits_Alloc(void*);
void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_MakeObject(void* unused, void* result, void* t)
{
    Object* object = reinterpret_cast<Object*>(Scaleform_GFx_AS3_Traits_Alloc(t));
    if (object != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(object, t);
        void** slot = &object->unk00;
        *slot = &Scaleform_GFx_AS3_Instances_fl_display_InteractiveObject_vftable;
        object->unk70 = 0;
    }
    else
    {
        object = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, object);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_InteractiveObject_MakeObject

// @f4 0x1422538a0  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:386
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_MakeObject {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
    void* m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_Loader_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);
void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(Object*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value4;
    if (result)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(result, t);
        result->m70 = 0;
        (&result->m0)[0] = Scaleform_GFx_AS3_Instances_fl_display_Loader_vftable;
        (&result->m78)[0] = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value4);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Loader_MakeObject

// @f4 0x142253910  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:506
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_MakeObject {
// Final vtable of Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo (not in the symbol map)
extern const void* const Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_vftable[];

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Object;
    class VM;

    // src: Scaleform SDK (garbage-collected ref count: AddRef clears the buffered flag and the colour bits)
    class RefCountBaseGC
    {
    public:
        void AddRef()
        {
            ++RefCount;
            RefCount &= ~0x70400000u;
        }

        char RefCountData[0x20];
        unsigned RefCount;   // 20
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::VMAppDomain)
    class VMAppDomain : public RefCountBaseGC
    {
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced)
    class VM
    {
    public:
        VMAppDomain& GetFrameAppDomain() const throw();
    };

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Traits, reduced)
    class Traits
    {
    public:
        void* Alloc() const throw();
        VM& GetVM() const { return *pVM; }

        char TraitsData[0x80];
        VM* pVM;   // 80
    };

    // src: Scaleform SDK (AS3::Value, reduced)
    class Value
    {
    public:
        void Pick(Object* v) throw();

        unsigned Flags;   // 00
        void* Bonus;      // 08
        void* value[2];   // 10
    };

    namespace InstanceTraits
    {
        // src: PC_PDB_2019 (Scaleform::GFx::AS3::InstanceTraits::Traits)
        class Traits : public AS3::Traits
        {
        };
    }

    // src: PC_PDB_2019 (Scaleform::GFx::AS3::Object, reduced)
    class Object
    {
    public:
        VM& GetVM() const { return pTraits->GetVM(); }

        const void* const* vtable;   // 00
        char ObjectData[0x20];
        Traits* pTraits;             // 28
    };

    namespace Instances
    {
        namespace fl_events
        {
            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher, reduced)
            class EventDispatcher : public Object
            {
            protected:
                EventDispatcher(InstanceTraits::Traits& t) throw();

                char EventDispatcherData[0x28];
            };
        }

        namespace fl_display
        {
            // src: PC_PDB_2019 (Scaleform::GFx::AS3::Instances::fl_display::LoaderInfo, reduced)
            class LoaderInfo : public fl_events::EventDispatcher
            {
            public:
                LoaderInfo(InstanceTraits::Traits& t)
                    : EventDispatcher(t)
                {
                    vtable = Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_vftable;
                    pContent = 0;
                    pLoader = 0;
                    pBytes = 0;
                    pAppDomain = &GetVM().GetFrameAppDomain();
                    if (pAppDomain)
                        pAppDomain->AddRef();
                }

                void* pContent;            // 58
                void* pLoader;             // 60
                void* pBytes;              // 68
                VMAppDomain* pAppDomain;   // 70
            };
        }
    }

    namespace InstanceTraits
    {
        namespace fl_display
        {
            // src: PC_PDB_2019 (Scaleform::GFx::AS3::InstanceTraits::fl_display::LoaderInfo)
            class LoaderInfo : public InstanceTraits::Traits
            {
            public:
                virtual void MakeObject(Value& result, InstanceTraits::Traits& t);
            };

            // src: PC_PDB_2019 0x142253910
            void LoaderInfo::MakeObject(Value& result, InstanceTraits::Traits& t)
            {
                result.Pick(new (t.Alloc()) Instances::fl_display::LoaderInfo(t));
            }
        }
    }
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_LoaderInfo_MakeObject

// @f4 0x1422539a0  Scaleform/gfx/as3/obj/display/as3_obj_display_morphshape.cpp:61
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_MakeObject {
extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_MorphShape_vftable[];

CreatedObject* Scaleform_GFx_AS3_Traits_Alloc(void* source);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(CreatedObject* object, void* source);
void* Scaleform_GFx_AS3_Value_Pick_Object(void* output, CreatedObject* object);

void* Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_MakeObject(void* object, void* result, void* t)
{
    CreatedObject* created = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (created != NULL)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(created, t);
        created->unknown000 = Scaleform_GFx_AS3_Instances_fl_display_MorphShape_vftable;
    }
    else
    {
        created = NULL;
    }
    return Scaleform_GFx_AS3_Value_Pick_Object(result, created);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MorphShape_MakeObject

// @f4 0x142253a00  Scaleform/gfx/as3/obj/display/as3_obj_display_movieclip.cpp:1002
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_MakeObject {
// src: PC_PDB_2019 0x142253a00 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_MovieClip_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
void Scaleform_GFx_AS3_Value_Pick_Object(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(uint8_t*, uint8_t*);

void Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_MakeObject(uint8_t* self, uint8_t* result, uint8_t* t)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* alloc;
    alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (((uint64_t)alloc != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(alloc, t);
        *(uint64_t*)(alloc + 0x70) = (uint64_t)0;
        *(uint64_t*)(alloc + 0x78) = (uint64_t)0;
        *(uint64_t*)(alloc) = (uint64_t)Scaleform_GFx_AS3_Instances_fl_display_MovieClip_vftable;
        ((uint64_t*)(alloc + 0x80))[0] = (uint64_t)0;
        *(uint32_t*)(alloc + 0x88) = 0;
        v0 = 0;
        v1 = alloc;
    } else {
        v0 = 0;
        v1 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, v1);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_MovieClip_MakeObject

// @f4 0x142253a70  Scaleform/gfx/as3/obj/display/as3_obj_display_scene.cpp:177
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_MakeObject {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_Scene_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);
void* Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value4;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m40 = 0;
        result->m0 = Scaleform_GFx_AS3_Instances_fl_display_Scene_vftable;
        result->m48 = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value4);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Scene_MakeObject

// @f4 0x142253ae0  Scaleform/gfx/as3/obj/display/as3_obj_display_shape.cpp:139
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_MakeObject {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_Shape_vftable;

struct Object
{
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
};
void* Scaleform_GFx_AS3_Traits_Alloc(void*);
void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_MakeObject(void* unused, void* result, void* t)
{
    Object* object = reinterpret_cast<Object*>(Scaleform_GFx_AS3_Traits_Alloc(t));
    if (object != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(object, t);
        void** slot = &object->unk00;
        *slot = &Scaleform_GFx_AS3_Instances_fl_display_Shape_vftable;
        object->unk70 = 0;
    }
    else
    {
        object = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, object);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Shape_MakeObject

// @f4 0x142253b40  Scaleform/gfx/as3/obj/display/as3_obj_display_simplebutton.cpp:382
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_MakeObject {
// src: PC_PDB_2019 0x142253b40 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_vftable[];
uint8_t* Scaleform_GFx_AS3_Traits_Alloc(uint8_t*);
void Scaleform_GFx_AS3_Value_Pick_Object(uint8_t*, uint8_t*);
void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(uint8_t*, uint8_t*);

void Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_MakeObject(uint8_t* self, uint8_t* result, uint8_t* t)
{
    uint8_t* v0;
    uint8_t* v1;
    uint8_t* alloc;
    alloc = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (((uint64_t)alloc != (uint64_t)0)) {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(alloc, t);
        *(uint64_t*)(alloc + 0x70) = (uint64_t)0;
        ((uint64_t*)(alloc))[0] = (uint64_t)Scaleform_GFx_AS3_Instances_fl_display_SimpleButton_vftable;
        *(uint64_t*)(alloc + 0x78) = (uint64_t)0;
        *(uint64_t*)(alloc + 0x80) = (uint64_t)0;
        *(uint64_t*)(alloc + 0x88) = (uint64_t)0;
        *(uint64_t*)(alloc + 0x90) = (uint64_t)0;
        v0 = 0;
        v1 = alloc;
    } else {
        v0 = 0;
        v1 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, v1);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_SimpleButton_MakeObject

// @f4 0x142253bc0  Scaleform/gfx/as3/obj/display/as3_obj_display_sprite.cpp:481
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_MakeObject {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x68];
    void* m70; // +0x70
    void* m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_display_Sprite_vftable[];
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);
void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(Object*, void*);

void Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value4;
    if (result)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(result, t);
        result->m70 = 0;
        (&result->m0)[0] = Scaleform_GFx_AS3_Instances_fl_display_Sprite_vftable;
        (&result->m78)[0] = 0;
        value4 = result;
    }
    else
    {
        value4 = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value4);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Sprite_MakeObject

// @f4 0x142253c30  Scaleform/gfx/as3/obj/display/as3_obj_display_stage.cpp:795
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_MakeObject {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_Stage_vftable;

void* Scaleform_GFx_AS3_Traits_Alloc(void* arg);
void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(void*,void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void* target, void* object);

void Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_MakeObject(void* target, void* result, void* t)
{
    void* object = Scaleform_GFx_AS3_Traits_Alloc(t);
    if (object != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_ctor(object, t);
        *(void**)((uint8_t*)object + 0x70) = 0;
        *(void**)object = &Scaleform_GFx_AS3_Instances_fl_display_Stage_vftable;
    }
    else
    {
        object = 0;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(result, object);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_display_Stage_MakeObject

// @f4 0x142253ca0  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Pick_fl_system {
// src: PC_PDB_2019 0x142253ca0
namespace Scaleform
{
	template <class T>
	class Pickable
	{
	public:
		T* pV;
	};

	namespace GFx
	{
		namespace AS3
		{
			// src: PC_PDB_2019 (RefCountBaseGC<328>: the GC reference count at +0x20)
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char pad[0x20];
				mutable unsigned int uiRefCount;

				void Release() const
				{
					if ((uiRefCount & 0x3FFFFF) != 0)
					{
						--uiRefCount;
						ReleaseInternal();
					}
				}

			private:
				void ReleaseInternal() const;
			};

			namespace Instances
			{
				namespace fl_system
				{
					class ApplicationDomain : public RefCountBaseGC<328>
					{
					};
				}
			}

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				SPtr& Pick(Pickable<T> v)
				{
					if (v.pV != pObject)
					{
						if (pObject)
						{
							if (reinterpret_cast<uintptr_t>(pObject) & 1)
								pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
							else
								pObject->Release();
						}
						pObject = v.pV;
					}
					return *this;
				}
			};

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_system::ApplicationDomain>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Pick_fl_system

// @f4 0x142253d00  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Pick_fl_display {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00, unk08, unk10, unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {};
template <class T> class Pickable { public: Pickable(T* p) : pV(p) {} T* GetPtr() const { return pV; } T* pV; };
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator=(const Pickable<T>& v) {
        if (v.GetPtr() != pObject) {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    SPtr& Pick(Pickable<T> v);
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
private:
    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
namespace Instances { namespace fl_display { class BitmapData : public Object {}; } }
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142253d00
template <>
SPtr<Instances::fl_display::BitmapData>& SPtr<Instances::fl_display::BitmapData>::Pick(Pickable<Instances::fl_display::BitmapData> v) {
    if (v.GetPtr() != pObject) {
        Release();
        pObject = v.GetPtr();
    }
    return *this;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Pick_fl_display

// @f4 0x142253da0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_fl_display {
extern void Scaleform_ConstructorCPP_Construct(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_fl_display(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_fl_display(int64_t *self,uint64_t val)
{
  Scaleform_ArrayDataBase_ResizeNoConstruct_fl_display((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  Scaleform_ConstructorCPP_Construct((uint64_t)(*self + (self[1] * 5 + -5) * 8), (uint64_t)(val));
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_fl_display

// @f4 0x142253e10  Scaleform/kernel/sf_array.h:242
namespace ns_Scaleform_ArrayData_PushBack_fl_display {
extern void Scaleform_ConstructorCPP_Construct(uint64_t, uint64_t);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_fl_display(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayData_PushBack_fl_display(int64_t *self,uint64_t val)
{
  Scaleform_ArrayDataBase_ResizeNoConstruct_fl_display((uint64_t)(self), (uint64_t)(self), (uint64_t)(self[1] + 1));
  Scaleform_ConstructorCPP_Construct((uint64_t)(*self + (self[1] * 5 + -5) * 8), (uint64_t)(val));
  return;
}
}   // namespace ns_Scaleform_ArrayData_PushBack_fl_display

// @f4 0x142253e60  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_long_AS3_Obj_Display_All {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorDH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = static_cast<T*>(p);
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x142253e60
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<long, AllocatorDH<long, 2>, ArrayDefaultPolicy>::PushBack(long const& val);
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_long_AS3_Obj_Display_All

// @f4 0x142253ee0  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_double_AS3_Obj_Display_All {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorDH
    {
        static void Construct(void* p, const T& source)
        {
            ::new (p) T(source);
        }

        static void ConstructArray(void* p, UPInt count)
        {
            T* pdata = p;
            for (UPInt i = 0; i < count; ++i)
                ::new (pdata + i) T;
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x142253ee0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>::PushBack(double const& val);
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_double_AS3_Obj_Display_All

// @f4 0x142253f60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:598
namespace ns_Scaleform_GFx_AS3_VectorBase_long_PushBack_AS3_Obj_Display_All {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Scaleform_ArrayDataDH_PushBack_long(void*, void*);
Object* Scaleform_GFx_AS3_ArrayBase_CheckFixed(void*, void*);

void Scaleform_GFx_AS3_VectorBase_long_PushBack_AS3_Obj_Display_All(Object2* apArg1, void* v)
{
    __int64 tmp;
    if ((Scaleform_GFx_AS3_ArrayBase_CheckFixed(apArg1, &tmp))->m0 != 0)
    {
        Scaleform_ArrayDataDH_PushBack_long(&apArg1->m18, v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_PushBack_AS3_Obj_Display_All

// @f4 0x142253fa0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:598
namespace ns_Scaleform_GFx_AS3_VectorBase_double_PushBack_AS3_Obj_Display_All {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void Scaleform_ArrayDataDH_PushBack_double_2(void*, void*);
Object* Scaleform_GFx_AS3_ArrayBase_CheckFixed(void*, void*);

void Scaleform_GFx_AS3_VectorBase_double_PushBack_AS3_Obj_Display_All(Object2* apArg1, void* v)
{
    __int64 tmp;
    if ((Scaleform_GFx_AS3_ArrayBase_CheckFixed(apArg1, &tmp))->m0 != 0)
    {
        Scaleform_ArrayDataDH_PushBack_double_2(&apArg1->m18, v);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_PushBack_AS3_Obj_Display_All

// @f4 0x142253fe0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h:118
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_PushBack {
struct LocalObject;

struct Object2 {
    double* data;
    uint64_t size;
    uint64_t capacity;
};

struct Container {
    uint8_t unk00[0x18];
    Object2 array;
    uint64_t alloc;
};

struct Vector_double {
    uint8_t unk00[0x40];
    Container V;
    void PushBack(double value);
};
uint8_t* Scaleform_GFx_AS3_ArrayBase_CheckFixed(LocalObject*, uint32_t*);
void Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Display_All(Object2* array, uint64_t alloc, uint64_t newCapacity);

void Vector_double::PushBack(double v)
{
    uint32_t scratch;
    Container* container = &V;

    if (!*(Scaleform_GFx_AS3_ArrayBase_CheckFixed(reinterpret_cast<LocalObject*>(container), &scratch)))
        return;

    uint64_t count = container->array.size;
    uint64_t alloc = container->alloc;
    uint64_t newCount = count + 1;

    if (newCount < count)
    {
        if (newCount < container->array.capacity / 2)
            Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Display_All(&container->array, alloc, newCount);
    }
    else if (newCount > container->array.capacity)
    {
        Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Display_All(&container->array, alloc, newCount + newCount / 4);
    }

    double* data = container->array.data;
    container->array.size = newCount;
    double* slot = data + (newCount - 1);
    if (slot)
        *slot = v;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_PushBack

// @f4 0x142254070  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.h:116
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_PushBack {
struct Object {
    uint8_t unk00[0x18];
    uint32_t* data;
    uint64_t size;
    uint64_t capacity;
    void* allocator;
};

struct Vector_int {
    uint8_t unk00[0x40];
    Object V;
    void PushBack(long value);
};

uint8_t* Scaleform_GFx_AS3_ArrayBase_CheckFixed(Object* vector, uint32_t* scratch);
void Scaleform_ArrayDataBase_Reserve_long_AS3_Obj_Display_All(uint32_t** data, void* allocator, uint64_t newCapacity);

void Vector_int::PushBack(long v)
{
    Object* vector = &V;
    uint32_t scratch;
    if (!*Scaleform_GFx_AS3_ArrayBase_CheckFixed(vector, &scratch))
        return;

    uint64_t size = vector->size;
    void* alloc = vector->allocator;
    uint64_t newSize = size + 1;
    if (newSize < size) {
        if (newSize < (vector->capacity >> 1))
            Scaleform_ArrayDataBase_Reserve_long_AS3_Obj_Display_All(&vector->data, alloc, newSize);
    } else if (newSize > vector->capacity) {
        Scaleform_ArrayDataBase_Reserve_long_AS3_Obj_Display_All(&vector->data, alloc, newSize + (newSize >> 2));
    }

    uint32_t* data = vector->data;
    vector->size = newSize;
    uint32_t* slot = data + (newSize - 1);
    if (slot)
        *slot = v;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_PushBack

// @f4 0x142254100  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:283
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_QueueCompleteEvent {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_display_ExecuteCompleteEventCFunc;

namespace Scaleform
{

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void Release() const;

    int32_t RefCount;
};

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void Release();
};

template <class T>
class Ptr
{
public:
    T* pObject;

    Ptr& operator=(T* p)
    {
        if (p)
            ++p->RefCount;
        if (pObject)
            pObject->Release();
        pObject = p;
        return *this;
    }

    void Clear()
    {
        if (pObject)
            pObject->Release();
        pObject = 0;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
private:
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    uint32_t Flags;
    uint32_t Unk04;
    uint64_t Unk08;
    uint64_t Unk10;
    uint64_t Unk18;

    void SetUndefined()
    {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1f) > 9)
        {
            if (static_cast<uint8_t>(f >> 9) & 1)
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
        Flags &= ~0x1fu;
    }
};

namespace Instances
{
namespace fl_display
{

class DisplayObject;
class LoaderInfo;

}
}

template <class T>
class SPtr
{
public:
    T* pObject;

    SPtr& SetPtr(T* p);
};

class MovieRoot
{
public:
    enum ActionLevel
    {
        AL_Frame = 6
    };

    struct ActionEntry
    {
        uint64_t Unk00;
        uint32_t Type;
        uint32_t Unk0c;
        Ptr<RefCountNTSImpl> pCharacter;
        SPtr<Instances::fl_display::DisplayObject> pAS3Obj;
        uint64_t Unk20;
        uint64_t Unk28;
        uint64_t Unk30;
        Value Function;
        void* pCFunction;
        Ptr<RefCountVImpl> pEvent;
    };

    struct ActionQueueType
    {
        ActionEntry* InsertEntry(ActionLevel level);
    };

    uint8_t Unk00[0x88];
    ActionQueueType ActionQueue;
};

struct VM
{
    uint8_t Unk00[0x2d0];
    MovieRoot* pMovieRoot;
};

struct Traits
{
    uint8_t Unk00[0x80];
    VM* pVM;
};

namespace Instances
{
namespace fl_display
{

class DisplayObject
{
public:
    uint8_t Unk00[0x28];
    Traits* pTraits;
    uint8_t Unk30[0x30];
    RefCountNTSImpl* pDispObj;
    uint8_t Unk68[0x10];
};

class DisplayObjectContainer : public DisplayObject
{
};

class Loader : public DisplayObjectContainer
{
public:
    SPtr<LoaderInfo> pContentLoaderInfo;

    void QueueCompleteEvent();
};

// src: PC_PDB_2019 0x142254100
void Loader::QueueCompleteEvent()
{
    if (pContentLoaderInfo.pObject)
    {
        MovieRoot::ActionEntry* pEntry = pTraits->pVM->pMovieRoot->ActionQueue.InsertEntry(MovieRoot::AL_Frame);
        if (pEntry)
        {
            RefCountNTSImpl* pChar = pDispObj;
            pEntry->Type = 3;
            pEntry->pCharacter = pChar;
            pEntry->pAS3Obj.SetPtr(this);
            pEntry->pCFunction = &Scaleform_GFx_AS3_Instances_fl_display_ExecuteCompleteEventCFunc;
            pEntry->Function.SetUndefined();
            pEntry->pEvent.Clear();
        }
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_QueueCompleteEvent

// @f4 0x142254330  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:53
namespace ns_Scaleform_GFx_AS3_AS3ByteArray_DIPixelProvider_ReadNextPixel {
struct AS3ByteArray_DIPixelProvider;

struct AS3ByteArray_DIPixelProvider
{
    uint8_t pad0[0x8];
    void* PixelArray; // +0x8
};

void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedInt_ulong(void*, void*);

int Scaleform_GFx_AS3_AS3ByteArray_DIPixelProvider_ReadNextPixel(AS3ByteArray_DIPixelProvider* apArg1)
{
    int tmp;
    Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readUnsignedInt_ulong(apArg1->PixelArray, &tmp);
    return tmp;
}
}   // namespace ns_Scaleform_GFx_AS3_AS3ByteArray_DIPixelProvider_ReadNextPixel

// @f4 0x142254750  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_long_AS3_Obj_Display_All {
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
		virtual void* Alloc(UPInt size, const AllocInfo* info);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseGH {
	public:
		static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <int Stat>
	class AllocatorBaseDH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { AllocInfo info(Stat); return ((MemoryHeap*)pheapAddr)->Alloc(size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};

	template <class T, int Stat>
	struct AllocatorDH : AllocatorBaseDH<Stat> {
		static bool IsMovable() { return true; }
	};

	template <class T, int Stat>
	struct AllocatorGH : AllocatorBaseGH<Stat> {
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

	// src: PC_PDB_2019 0x142254750
	template <>
	void ArrayDataBase<long, AllocatorDH<long, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorDH<long, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (long*)AllocatorDH<long, 2>::Realloc(Data, sizeof(long) * capacity);
			else
				Data = (long*)AllocatorDH<long, 2>::Alloc(pheapAddr, sizeof(long) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_long_AS3_Obj_Display_All

// @f4 0x142254800  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Display_All {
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
struct AllocatorDH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return ((MemoryHeap*)pheapAddr)->Alloc(size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x142254800
template <>
void ArrayDataBase<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<double, 2> Allocator;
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
            Data = (double*)Allocator::Realloc(Data, sizeof(double) * newCapacity);
        } else {
            Data = (double*)Allocator::Alloc(pheapAddr, sizeof(double) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Display_All

// @f4 0x1422548b0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_fl_display {
// src: PC_PDB_2019 0x1422548b0
// Scaleform/GFx/AS3/Obj/Display/AS3_Obj_Display_All.cpp (template from Scaleform/Kernel/SF_ArrayUnsafe.h / SF_Allocator.h)

namespace Scaleform
{
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void SetLimitHandler(void* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value;
        }
    }
}

// Value::ReleaseInternal (not in the symbol map).
void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* pValue);

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined,
                    kBoolean,
                    kInt,
                    kUInt,
                    kNumber,
                    kThunk,
                    kVTableInd,
                    kInstanceTraits,
                    kClassTraits,
                    kNamespaceSet,
                    kString,
                    kNamespace,
                    kObject,
                    kClass,
                    kFunction,
                    kThunkFunction,
                    kThunkClosure,
                    kVTableIndClosure
                };

                enum
                {
                    kKindMask = 0x1F,
                    kWeakRef = 0x200
                };

                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
                    }
                }

                KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
                bool IsRefCounted() const { return GetKind() > kNamespaceSet; }
                bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

            private:
                void ReleaseWeakRef();

            public:
                unsigned int Flags;
                void* Bonus;
                union
                {
                    unsigned __int64 VU64[2];
                    void* VPtr[2];
                } value;
            };
        }
    }
}

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Instances
            {
                namespace fl_display
                {
                    class MovieClip
                    {
                    public:
                        class FrameScript
                        {
                        public:
                            // Layout from Reserve (0x28 bytes: a Value, then 8 bytes); member names are placeholders.
                            struct Descr
                            {
                                Value Method;
                                unsigned __int64 Frame;
                            };
                        };
                    };
                }
            }
        }
    }
}

namespace Scaleform
{
    template <int SID>
    struct AllocatorBaseGH
    {
        static void* Alloc(const void*, UPInt size)
        {
            AllocInfo info(SID);
            return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
        }
        static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
        static void Free(void* p)
        {
            if (p)
                Scaleform_Memory_pGlobalHeap->Free(p);
        }
    };

    template <class T>
    struct ConstructorCPP
    {
        static void Construct(void* p, const T& source) { ::new (p) T(source); }
        static void Destruct(T* p) { p->~T(); }
    };

    template <class T, int SID>
    struct AllocatorGH_CPP : AllocatorBaseGH<SID>, ConstructorCPP<T>
    {
        static bool IsMovable() { return false; }
    };

    struct ArrayDefaultPolicy
    {
        enum
        {
            Granularity = 4
        };

        bool NeverShrinking() const { return 0; }
        UPInt GetGranularity() const { return Granularity; }
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }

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

typedef Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr DescrT;

template <>
void Scaleform::ConstructorCPP<DescrT>::Construct(void* p, const DescrT& source);

typedef Scaleform::ArrayDataBase<DescrT, Scaleform::AllocatorGH_CPP<DescrT, 2>, Scaleform::ArrayDefaultPolicy> ArrayType;

template <>
void ArrayType::Reserve(const void* pheapAddr, Scaleform::UPInt newCapacity)
{
    typedef Scaleform::AllocatorGH_CPP<DescrT, 2> Allocator;
    typedef DescrT T;

    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;

    if (newCapacity == 0)
    {
        if (Data)
        {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    }
    else
    {
        Scaleform::UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data)
        {
            if (Allocator::IsMovable())
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
                Scaleform::UPInt i, s;
                s = (Size < newCapacity) ? Size : newCapacity;
                for (i = 0; i < s; ++i)
                {
                    Allocator::Construct(&newData[i], Data[i]);
                    Allocator::Destruct(&Data[i]);
                }
                for (i = s; i < Size; ++i)
                {
                    Allocator::Destruct(&Data[i]);
                }
                Allocator::Free(Data);
                Data = newData;
            }
        }
        else
        {
            Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_fl_display

// @f4 0x142254a20  Scaleform/gfx/as3/obj/display/as3_obj_display_loader.cpp:262
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ResetContent {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
    uint64_t unk00, unk08, unk10, unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {};
template <class T> class Pickable { public: Pickable(T* p) : pV(p) {} T* GetPtr() const { return pV; } T* pV; };
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() { Release(); }
    SPtr& operator=(const Pickable<T>& v) {
        if (v.GetPtr() != pObject) {
            Release();
            pObject = v.GetPtr();
        }
        return *this;
    }
    SPtr& operator=(T* p) {
        if (p != pObject) {
            Release();
            pObject = p;
        }
        return *this;
    }
    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* pObject;
private:
    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
};
namespace Instances { namespace fl_display {
class DisplayObject : public Object {};
class LoaderInfo : public Object {
public:
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    SPtr<DisplayObject> pContent;   // 60
};
class Loader : public Object {
public:
    void ResetContent();
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    SPtr<LoaderInfo> pContentLoaderInfo;   // 78
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x142254a20
void Instances::fl_display::Loader::ResetContent() {
    pContentLoaderInfo.GetPtr()->pContent = 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Loader_ResetContent

// @f4 0x142254a70  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.h:142
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ResetContent {
struct LoaderInfo;
struct Object2;

struct LoaderInfo
{
    uint8_t pad0[0x60];
    volatile uintptr_t m60;
    void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ResetContent();
};

struct Object2
{
    int8_t pad0[0x20];
    int m20;
};

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void LoaderInfo::Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ResetContent()
{
    uintptr_t oldPtr;
    oldPtr = (&this->m60)[0];
    if (0 != oldPtr)
    {
        if ((oldPtr & 1) != 0)
        {
            this->m60 = oldPtr - 1;
            this->m60 = 0;
            return;
        }
        Object2* oldObj = (Object2*)oldPtr;
        int32_t count = oldObj->m20;
        if (0 != (count & 0x3fffffu))
        {
            oldObj->m20 = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(oldObj);
        }
        this->m60 = 0;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_ResetContent

// @f4 0x142254ac0  Scaleform/kernel/sf_array.h:234
namespace ns_Scaleform_ArrayData_Resize_String {
void Scaleform_ArrayDataBase_ResizeNoConstruct_String(void* array, void* self, uint64_t count);
void Scaleform_String_ctor_SF_String_2(void* element);

struct Object
{
    void** data;
    uint64_t size;
};

void Scaleform_ArrayData_Resize_String(Object* self, uint64_t newSize)
{
    uint64_t oldSize = self->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct_String(self, self, newSize);

    if (newSize > oldSize)
    {
        void** element = &self->data[oldSize];
        uint64_t remaining = newSize - oldSize;
        while (remaining != 0)
        {
            if (element != 0)
                Scaleform_String_ctor_SF_String_2(element);
            ++element;
            --remaining;
        }
    }
}
}   // namespace ns_Scaleform_ArrayData_Resize_String

// @f4 0x142254b20  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:402
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Resize {
struct Array {
    uint32_t* data;
    uint64_t count;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Array array;
};

uint8_t* Scaleform_GFx_AS3_ArrayBase_CheckFixed(Object* object, uint8_t* local, uint64_t count);
void Scaleform_ArrayDataDH_Resize_ulong(Array* array, uint64_t count);

bool* Scaleform_GFx_AS3_VectorBase_unsigned_long_Resize(Object* object, bool* result, uint64_t newSise)
{
    uint8_t local;
    uint8_t* status = Scaleform_GFx_AS3_ArrayBase_CheckFixed(object, &local, newSise);
    if (*status != 0)
    {
        uint64_t oldCount = object->array.count;
        Scaleform_ArrayDataDH_Resize_ulong(&object->array, newSise);
        for (uint64_t index = oldCount; index < newSise; ++index)
            object->array.data[index] = 0;
        *result = true;
    }
    else
    {
        *result = false;
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Resize

// @f4 0x142254bc0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_long_AS3_Obj_Display_All {
extern "C" void Scaleform_ArrayDataBase_Reserve_long_AS3_Obj_Display_All(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_long_AS3_Obj_Display_All(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_long_AS3_Obj_Display_All(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_long_AS3_Obj_Display_All

// @f4 0x142254c20  Scaleform/kernel/sf_array.h:176
extern "C" void Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Display_All(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Display_All(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Display_All(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}

// @f4 0x142254c80  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_fl_display {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class GASRefCountBase;
class Value;
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

class Value // src: PC_PDB_2019 0x1420c6b30
{
public:
    ~Value()
    {
        const unsigned long flags = Flags;
        if (static_cast<KindType>(flags & KindMask) > LastUncountedKind)
        {
            if (static_cast<unsigned char>(flags >> WeakRefShift) & 1)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

private:
    // src: reasoned from the value kind and weak reference tests
    enum KindType
    {
        LastUncountedKind = 9
    };

    enum
    {
        KindMask = 0x1f,
        WeakRefShift = 9
    };

    void ReleaseWeakRef(); // src: PC_PDB_2019 0x1420c6b30

    // src: reasoned from the value kind, closure payload, and weak reference storage
    unsigned long Flags;
    union
    {
        double Number;
        const void* Object;
    } Payload;
    const void* ClosureContext;
    GASRefCountBase* WeakProxy;
};

namespace Instances
{
namespace fl_display
{
class MovieClip // src: PC_PDB_2019 0x142246df0
{
public:
    struct FrameScript
    {
        struct Descr
        {
            // src: reasoned from the descriptor constructor and element stride
            Value Method;
            unsigned int Frame;
        };
    };
};
}
}
}
}

template <class T, int Stat>
struct AllocatorGH_CPP // src: PC_PDB_2019 0x142254c80
{
    static void DestructArray(T* elements, size_t count) // src: reasoned from reverse destruction
    {
        T* element = elements + count - 1;
        for (; count; --element, --count)
            element->~T();
    }
};

struct ArrayDefaultPolicy // src: PC_PDB_2019 0x142254c80
{
    size_t Capacity; // src: reasoned from the reserve checks
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase // src: PC_PDB_2019 0x142254c80
{
    T* Data;
    size_t Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, size_t capacity); // src: PC_PDB_2019 0x1422548b0
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};

// src: PC_PDB_2019 0x142254c80
template <class T, class Allocator, class SizePolicy>
void ArrayDataBase<T, Allocator, SizePolicy>::ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    const size_t oldSize = Size;
    if (newSize < oldSize)
    {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);

        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }

    Size = newSize;
}

typedef GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr FrameScriptDescr;
template void ArrayDataBase<FrameScriptDescr, AllocatorGH_CPP<FrameScriptDescr, 2>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void*, size_t);
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_fl_display

// @f4 0x142254d50  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Set_BitmapData {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Set_BitmapData

// @f4 0x142254dc0  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Set_Graphics {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Set_Graphics

// @f4 0x142254e30  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_display_Loader_Set {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_display_Loader_Set

// @f4 0x142254ea0  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Set_LoaderInfo {
namespace Scaleform {

template <int Stat> class NewOverrideBase {};

namespace GFx {
namespace AS3 {

template <int Stat> class RefCountBaseGC : public NewOverrideBase<Stat> {
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release() {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

    const void* const* vtable; // +0x00
    void* unk08;               // +0x08
    void* unk10;               // +0x10
    void* unk18;               // +0x18
    uint32_t RefCount;         // +0x20

private:
    void ReleaseInternal() const;
};

class Object : public RefCountBaseGC<328> {};

namespace Instances {
namespace fl_display {
class LoaderInfo : public Object {};
} // namespace fl_display
} // namespace Instances

template <class T> class SPtr {
public:
    SPtr& Set(const SPtr& other);

    T* pObject;
};

// Takes a reference on the other object, drops this one (a tagged pointer is only untagged) and copies the pointer.
template <> SPtr<Instances::fl_display::LoaderInfo>& SPtr<Instances::fl_display::LoaderInfo>::Set(const SPtr& other)
// src: PC_PDB_2019 0x142254ea0
{
    if (&other != this) {
        if (other.pObject) {
            other.pObject->AddRef();
        }
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<Instances::fl_display::LoaderInfo*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
        pObject = other.pObject;
    }
    return *this;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Set_LoaderInfo

// @f4 0x142254f10  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_display_Scene_Set {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_display_Scene_Set

// @f4 0x142254f80  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Set_TextSnapshot {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Set_TextSnapshot

// @f4 0x142254ff0  Scaleform/gfx/as3/abc/as3_abc_type.h:265
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Transform_Set {
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RCntPtr* p);

RCntPtr** target(RCntPtr** self, RCntPtr** other) {
    if (other != self) {
        RCntPtr* p = *other;
        if (p) {
            p->refCount20 = (p->refCount20 + 1) & 0x8fbfffff;
        }
        RCntPtr* old = *self;
        if (old) {
            if (reinterpret_cast<uintptr_t>(old) & 1) {
                *self = reinterpret_cast<RCntPtr*>(reinterpret_cast<uintptr_t>(old) - 1);
            } else if ((old->refCount20 & 0x3fffff) != 0) {
                --old->refCount20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
            }
        }
        *self = *other;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Transform_Set

// @f4 0x142255060  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:422
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Set {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    unsigned char reserved[0x18];
    unsigned long RefCount;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult() {}
    CheckResult(bool value) : Result(value) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
    ~CheckResult() {}

    bool Result;
};

// Q14: Reserve pointer-sized storage for a returned check result.
struct CheckResultBuffer
{
    CheckResult result;
    unsigned char storage[7];
};

struct Value
{
    union Extra
    {
        void* pWeakProxy;
    };

    union FirstValue
    {
        bool VBool;
        int VInt;
        unsigned int VUInt;
        void* pointer;
    };

    union SecondValue
    {
        void* pTraits;
    };

    struct ValueStruct
    {
        FirstValue _1;
        SecondValue _2;
    };

    union ValueUnion
    {
        ValueStruct VS;
        unsigned __int64 words[2];
    };

    unsigned long Flags;
    unsigned long reserved;
    Extra Bonus;
    ValueUnion value;

    Value() : Flags(0) { Bonus.pWeakProxy = nullptr; }
    inline ~Value();
};

namespace ClassTraits {
struct Traits {};
}

class VM
{
public:
    struct Error
    {
        unsigned __int64 reserved;
        struct MessageType
        {
            GFx::ASStringNode* pNode;
        } Message;
    };
};

struct ArrayBase
{
    void* reserved;
    bool Fixed;
    unsigned char padding[7];
    VM* VMRef;
};

struct ArrayData
{
    unsigned long* Data;
    unsigned __int64 Size;
    unsigned __int64 allocatedSize;
    unsigned __int64 reserved;
};

struct Array
{
    ArrayData Data;
};

template <typename Element>
class VectorBase;

template <>
class VectorBase<unsigned long> : public ArrayBase
{
public:
    Array ValueA;

    CheckResult Set(unsigned long ind, const Value& v, const ClassTraits::Traits& tr);
};

}}
}

extern "C" {
Scaleform::GFx::AS3::VM::Error* Scaleform_GFx_AS3_VM_Error_ctor(Scaleform::GFx::AS3::VM::Error* error, int code, Scaleform::GFx::AS3::VM* vm);
void Scaleform_GFx_AS3_VM_ThrowRangeError(Scaleform::GFx::AS3::VM* vm, Scaleform::GFx::AS3::VM::Error* error);
void Scaleform_GFx_ASStringNode_ReleaseNode(Scaleform::GFx::ASStringNode* node);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* value);
void Scaleform_ArrayDataDH_Resize_ulong(Scaleform::GFx::AS3::ArrayData* data, unsigned long size);
Scaleform::GFx::AS3::CheckResult* Scaleform_GFx_AS3_ArrayBase_CheckFixed(Scaleform::GFx::AS3::ArrayBase* array, Scaleform::GFx::AS3::CheckResult* result);
Scaleform::GFx::AS3::CheckResult* Scaleform_GFx_AS3_ArrayBase_CheckCoerce(Scaleform::GFx::AS3::ArrayBase* array, Scaleform::GFx::AS3::CheckResult* result, const Scaleform::GFx::AS3::ClassTraits::Traits* traits, const Scaleform::GFx::AS3::Value* value, Scaleform::GFx::AS3::Value* converted);
}

inline Scaleform::GFx::AS3::Value::~Value()
{
    // Q14: Preserve the signed value-kind and shifted weak-reference tests.
    if (static_cast<int>(Flags & 0x1F) > 9)
    {
        unsigned char weakFlags = static_cast<unsigned char>(Flags >> 9);
        if (weakFlags & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
}

// src: PC_PDB_2019 0x142255060
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<unsigned long>::Set(
    unsigned long ind,
    const Scaleform::GFx::AS3::Value& v,
    const Scaleform::GFx::AS3::ClassTraits::Traits& tr)
{
    using namespace Scaleform::GFx::AS3;

    unsigned long elementIndex = ind;
    VM::Error error;
    if (Fixed && elementIndex >= static_cast<unsigned long>(ValueA.Data.Size))
    {
        VM* vm = VMRef;
        VM::Error* errorResult = Scaleform_GFx_AS3_VM_Error_ctor(&error, 1125, vm);
        Scaleform_GFx_AS3_VM_ThrowRangeError(vm, errorResult);
        ASStringNode* messageNode = error.Message.pNode;
        if (--messageNode->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(messageNode);
        return false;
    }

    {
        unsigned long size = static_cast<unsigned long>(ValueA.Data.Size);
        if (static_cast<unsigned long>(elementIndex) > size)
        {
            VM* vm = VMRef;
            VM::Error* errorResult = Scaleform_GFx_AS3_VM_Error_ctor(&error, 1125, vm);
            Scaleform_GFx_AS3_VM_ThrowRangeError(vm, errorResult);
            ASStringNode* messageNode = error.Message.pNode;
            if (--messageNode->RefCount == 0)
                Scaleform_GFx_ASStringNode_ReleaseNode(messageNode);
            return false;
        }

        CheckResultBuffer checkResult;
        if (static_cast<unsigned long>(elementIndex) == size)
        {
            unsigned __int64 newSize = elementIndex + 1;
            if (Scaleform_GFx_AS3_ArrayBase_CheckFixed(this, &checkResult.result)->Result)
            {
                unsigned __int64 currentSize = ValueA.Data.Size;
                Scaleform_ArrayDataDH_Resize_ulong(&ValueA.Data, static_cast<unsigned long>(newSize));
                for (; currentSize < newSize; ValueA.Data.Data[currentSize - 1] = 0)
                    ++currentSize;
            }
            else
            {
                return false;
            }
        }

        Value r;
        if (!Scaleform_GFx_AS3_ArrayBase_CheckCoerce(this, &checkResult.result, &tr, &v, &r)->Result)
        {
            return false;
        }
        ValueA.Data.Data[elementIndex] = r.value.VS._1.VInt;
        return true;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Set

// @f4 0x1422551d0  Scaleform/gfx/as3/obj/display/as3_obj_display_framelabel.h:99
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_Set_ASString {
// addr: 0x1422551d0
// src: reasoned name (symbol map: ?ReleaseNode@ASStringNode@GFx@Scaleform@@QEAAXXZ)


void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct FrameLabel
{
    char pad00[0x40];
    uint32_t value;
    uint32_t unk44;
    ASStringNode* current;
    void Set(unsigned long value, ASStringNode** source);
};

void FrameLabel::Set(unsigned long frameNum, ASStringNode** frameName)
{
    this->value = frameNum;
    ASStringNode* rdi = *frameName;
    ++rdi->RefCount;
    ASStringNode* rcx = current;
    if (--rcx->RefCount == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(rcx);
    }
    current = rdi;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_Set_ASString

// @f4 0x142255210  Scaleform/gfx/as3/obj/display/as3_obj_display_framelabel.h:94
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_Set_MovieDataDef {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx {

struct ASStringManager;

struct StringNode
{
    uint64_t length;
    uint8_t unknown008[4];
    char text[1];
};

struct ASStringNode
{
    uint8_t unknown000[8];
    ASStringManager* manager;
    uint8_t unknown010[8];
    int32_t refCount;

    void ReleaseNode();
};

struct ASStringManager
{
    ASStringNode* CreateStringNode(const char* text, uint64_t length);
};

}}

namespace Scaleform { namespace GFx { namespace MovieDataDef {

struct FrameLabelInfo
{
    Scaleform::GFx::StringNode* name;
    uint8_t unknown008[8];
    uint32_t frameNum;
};

}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {

struct FrameLabel
{
    uint8_t unknown000[0x40];
    uint32_t frameNum;
    uint8_t unknown044[4];
    Scaleform::GFx::ASStringNode* labelName;
};

}}}}}

void Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_Set_MovieDataDef(Scaleform::GFx::AS3::Instances::fl_display::FrameLabel* object,
                   unsigned long sceneOff,
                   const Scaleform::GFx::MovieDataDef::FrameLabelInfo* frameLabelInfo)
{
    object->frameNum = frameLabelInfo->frameNum - sceneOff + 1;

    const Scaleform::GFx::StringNode* nameNode =
        (const Scaleform::GFx::StringNode*)((uintptr_t)frameLabelInfo->name & ~(uintptr_t)3);
    const char* text = nameNode->text;
    uint64_t length = nameNode->length & 0x7fffffffffffffffULL;

    Scaleform::GFx::ASStringNode* oldNode = object->labelName;
    Scaleform::GFx::ASStringManager* manager = oldNode->manager;
    Scaleform::GFx::ASStringNode* replacement = manager->CreateStringNode(text, length);
    ++replacement->refCount;

    Scaleform::GFx::ASStringNode* previous = object->labelName;
    if (--previous->refCount == 0)
    {
        previous->ReleaseNode();
        object->labelName = replacement;
    }
    else
        object->labelName = replacement;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_FrameLabel_Set_MovieDataDef

// @f4 0x142255760  Scaleform/gfx/as3/obj/display/as3_obj_display_scene.cpp:144
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Scene_Set {

struct Scene {
    char unk00[0x48];
    RefCounted* SpriteObj;
    void Set(RefCounted* item);
};

void Scaleform_RefCountNTSImpl_Release(RefCounted* item);

void Scene::Set(RefCounted* spr)
{
    if (spr != 0)
        ++spr->refCount;

    RefCounted* old = SpriteObj;
    if (old != 0)
        Scaleform_RefCountNTSImpl_Release(old);

    SpriteObj = spr;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Scene_Set

// @f4 0x1422557c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.h:128
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_Set {
// src: PC_PDB_2019 0x1422557c0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Value;

class CheckResult
{
public:
    unsigned char m_ok;   // 0x00
};

class ClassTraits
{
public:
    class Traits
    {
    };
};

template<class T>
class VectorBase
{
public:
    CheckResult Set(unsigned long ind, const Value &cons, const ClassTraits::Traits &tr);
};

namespace Instances
{
namespace fl_vec
{

class VectorCommon
{
private:
    __int64 m_unknown00[8];   // 0x00 - 0x3f
};

class Vector_uint : public VectorCommon, public VectorBase<unsigned long>
{
public:
    CheckResult Set(unsigned long ind, const Value &cons, const ClassTraits::Traits &tr);
};

CheckResult Vector_uint::Set(unsigned long ind, const Value &v, const ClassTraits::Traits &tr)
{
    return VectorBase<unsigned long>::Set(ind, v, tr);
}

}   // namespace fl_vec
}   // namespace Instances
}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_Set

// @f4 0x1422557f0  Scaleform/gfx/as3/as3_movieroot.h:1103
namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_SetAction_Instances {
// src: PC_PDB_2019 0x1422557f0

class DisplayObject {
public:
    char m_pad[8];
    long m_refCount;
};

class ActionEntry;

extern void Scaleform_RefCountNTSImpl_Release(void* object);
extern void Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(void* object, void* value);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* value);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(void* value);
extern void Scaleform_RefCountImpl_Release(void* object);

class Value {
public:
    unsigned int Flags;
    char m_rest[0x1c];

    void SetUndefined();
};

inline void Value::SetUndefined() {
    if (static_cast<int>(Flags & 0x1f) > 9) {
        if (static_cast<unsigned char>(Flags >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags &= ~0x1fu;
}

class LoadInitPtr {
public:
    void* m_object;

    void SetNull();
};

inline void LoadInitPtr::SetNull() {
    if (m_object)
        Scaleform_RefCountImpl_Release(m_object);
    m_object = 0;
}

class ActionEntry {
public:
    ActionEntry* pNextEntry;
    int Type;
    char m_pad0[4];
    DisplayObject* pCharacter;
    void* pAS3Obj;
    char m_eventId[0x18];
    Value Function;
    void (*CFunction)(ActionEntry const&);
    LoadInitPtr pNLoadInitCL;
public:
    void SetAction(DisplayObject* pcharacter, void* pas3, void (*func)(ActionEntry const&));
};

void ActionEntry::SetAction(DisplayObject* pcharacter, void* pas3,
    void (*func)(ActionEntry const&)) {
    Type = 3;
    if (pcharacter)
        pcharacter->m_refCount++;
    if (pCharacter)
        Scaleform_RefCountNTSImpl_Release(pCharacter);
    pCharacter = pcharacter;
    Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(&pAS3Obj, pas3);
    CFunction = func;
    Function.SetUndefined();
    pNLoadInitCL.SetNull();
}
}   // namespace ns_Scaleform_GFx_AS3_MovieRoot_ActionEntry_SetAction_Instances

// @f4 0x1422558a0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:410
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_SetAppDomain {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
class RefCountBaseGC
{
public:
    uint32_t RefCount;
    char pad[0x20 - 4];
    uint32_t refCountFlags;             // 0x20
    void Release() const throw()
    {
        uint32_t c = refCountFlags;
        if (c & 0x3FFFFF)
        {
            const_cast<RefCountBaseGC*>(this)->refCountFlags = c - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const throw();
};

class VM;
template <class T> class SPtr;

class VMAppDomain : public RefCountBaseGC<328>
{
public:
    char pad2[0x40 - 0x24];
    SPtr<VMAppDomain> AddNewChild(VM& vm) throw();
};

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    ~SPtr() throw()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }
    SPtr& operator=(const SPtr& other) throw();
    SPtr& SetPtr(T* p) throw();
    T* pObject;
};

class VM
{
public:
    VMAppDomain& GetFrameAppDomain() const throw();
};


namespace Instances {
namespace fl_system {
class ApplicationDomain
{
public:
    char pad[0x40];
    SPtr<VMAppDomain> VMDomain;
};
}
namespace fl_display {

struct VMHolder { char pad[0x80]; VM* pVM; };

class LoaderInfo
{
public:
    char pad[0x28];
    VMHolder* pHolder;
    char pad2[0x70 - 0x30];
    SPtr<VMAppDomain> AppDomain;
    void SetAppDomain(fl_system::ApplicationDomain* appDomain) throw();
};

// src: PC_PDB_2019 0x1422558a0
void LoaderInfo::SetAppDomain(fl_system::ApplicationDomain* appDomain) throw()
{
    if (appDomain)
    {
        AppDomain.SetPtr(appDomain->VMDomain.pObject);
    }
    else
    {
        VM& vm = *pHolder->pVM;
        AppDomain = vm.GetFrameAppDomain().AddNewChild(vm);
    }
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_SetAppDomain

// @f4 0x142255950  Scaleform/gfx/as3/obj/filters/as3_obj_filters_bitmapfilter.h:87
namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_SetFilterData {
struct BitmapFilter;

struct BitmapFilter
{
    uint8_t pad0[0x40];
    void* FilterData; // +0x40
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_SetFilterData(BitmapFilter* apArg1, void* filter)
{
    if (filter != 0)
    {
        Scaleform_RefCountImpl_AddRef(filter, filter);
    }
    if (apArg1->FilterData != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->FilterData);
    }
    apArg1->FilterData = filter;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter_SetFilterData

// @f4 0x142255a10  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1193
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_SetLoaderInfo_Loader {
struct Loader;
struct DisplayObject;

struct Loader
{
    uint8_t pad0[0x78];
    void* pContentLoaderInfo; // +0x78
};

struct DisplayObject
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    void SetLoaderInfo(Loader* apArg2);
};

void Scaleform_GFx_AS3_SPtr_SetPtr_LoaderInfo(void*, void*);

void DisplayObject::SetLoaderInfo(Loader* loader)
{
    Scaleform_GFx_AS3_SPtr_SetPtr_LoaderInfo(&m58, loader->pContentLoaderInfo);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_SetLoaderInfo_Loader

// @f4 0x142255a20  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1197
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_SetLoaderInfo_LoaderInfo {
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);
extern void Scaleform_GFx_AS3_SPtr_SetPtr_LoaderInfo(uint64_t);

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_SetLoaderInfo_LoaderInfo(uint64_t self)
{
  if (self != 0) {
    *(uint32_t *)(self + 0x20) = *(int *)(self + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_SPtr_SetPtr_LoaderInfo((uint64_t)(self + 0x58));
  if (((self == 0) || ((self & 1) != 0)) || ((*(uint32_t *)(self + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(self + 0x20) = *(uint32_t *)(self + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(self));
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_SetLoaderInfo_LoaderInfo

// @f4 0x142255af0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_fl_utils(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}

// @f4 0x142255b70  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObjectContainer {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObjectContainer(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObjectContainer

// @f4 0x142255bf0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_LoaderInfo {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_LoaderInfo(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_LoaderInfo

// @f4 0x142255c70  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Point_SetPtr {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Point_SetPtr(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Instances_fl_geom_Point_SetPtr

// @f4 0x142255cf0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Rectangle {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Rectangle(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Rectangle

// @f4 0x142255d70  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Scene {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Scene(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Scene

// @f4 0x142255df0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Sprite {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Sprite(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Sprite

// @f4 0x142255e70  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Stage {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Stage(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Stage

// @f4 0x142255ef0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Vector3D(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}

// @f4 0x142255f70  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Vector_double {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Vector_double(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Vector_double

// @f4 0x142255ff0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Vector_int {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Vector_int(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Vector_int

// @f4 0x142256070  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Vector_uint {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Vector_uint(uint64_t* self, uint64_t p)
{
    uint64_t value1;
    if (p != *self) {
        if (p != 0) {
            *(uint32_t*)(p + 0x20) = *(int*)(p + 0x20) + 1U & 0x8fbfffff;
        }
        value1 = *self;
        if (value1 != 0) {
            if ((value1 & 1) != 0) {
                *self = value1 - 1;
            } else if ((*(uint32_t*)(value1 + 0x20) & 0x3fffff) != 0) {
                *(uint32_t*)(value1 + 0x20) = *(uint32_t*)(value1 + 0x20) - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((void*)value1);
            }
        }
        *self = p;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Vector_uint

// @f4 0x142256270  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmap.cpp:254
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_String2PixelSnapping {
struct Local;
struct RefCounted;

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct LookupResult {
    void* unk00;
    Object* ptr;
};

struct Traits {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    void* unk80;
};

struct Bitmap {
    uint64_t unk00;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    Traits* pTraits;
    int String2PixelSnapping(const char* value);
};
void* Scaleform_GFx_AS3_VM_Error_ctor(Local*,int,void*);
void Scaleform_GFx_AS3_VM_ThrowArgumentError(void* table, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

int Bitmap::String2PixelSnapping(const char* str)
{
    if (strcmp(str, "never") == 0)
        return 0;
    if (strcmp(str, "always") == 0)
        return 1;
    if (strcmp(str, "auto") == 0)
        return 2;

    LookupResult result;
    Traits* node = pTraits;
    void* table = node->unk80;
    void* found = Scaleform_GFx_AS3_VM_Error_ctor((Local*)&result, 0x7d8, table);
    Scaleform_GFx_AS3_VM_ThrowArgumentError(table, found);
    Object* object = result.ptr;
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)object);
    return 0;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_Bitmap_String2PixelSnapping

// @f4 0x1422563b0  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:422
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_VerifyAppDomain {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class VMAppDomain
			{
			public:
				bool IsEmpty() const;
			};

			class VM
			{
			public:
				bool RemoveAppDomain(VMAppDomain& appDomain);
			};

			struct Traits
			{
				uint8_t unk00[0x80];
				VM* pVM;  // 80
			};

			namespace Instances
			{
				namespace fl_display
				{
					class LoaderInfo
					{
					public:
						void VerifyAppDomain();
						VM& GetVM() const { return *pTraits->pVM; }

						uint8_t unk00[0x28];
						Traits* pTraits;          // 28
						uint8_t unk30[0x40];
						VMAppDomain* pAppDomain;  // 70
					};

					// src: PC_PDB_2019 0x1422563b0
					void LoaderInfo::VerifyAppDomain()
					{
						if (pAppDomain->IsEmpty())
							GetVM().RemoveAppDomain(*pAppDomain);
					}
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_VerifyAppDomain

// @f4 0x142256400  Scaleform/gfx/as3/obj/display/as3_obj_display_bitmapdata.cpp:57
extern uint64_t Scaleform_GFx_AS3_Value_GetUndefined(void);
extern void Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUnsignedInt_Value(uint64_t, uint64_t, uint64_t);

void Scaleform_GFx_AS3_AS3ByteArray_DIPixelProvider_WriteNextPixel(int64_t self,uint32_t pixel)
{
  uint64_t value1;
  uint64_t undefined;

  value1 = *(uint64_t *)(self + 8);
  undefined = Scaleform_GFx_AS3_Value_GetUndefined();
  Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUnsignedInt_Value((uint64_t)(value1), (uint64_t)(undefined), (uint64_t)(pixel));
  return;
}

// @f4 0x1422564b0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:1088
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_accessibilityPropertiesGet_AS3_Obj_Display_All {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl_accessibility { class AccessibilityProperties; } }

struct StringConst { char d[8]; };
extern StringConst str_The_method_instance_DisplayObject_access;

class ErrorHandler {
public:
    virtual void v0();
    virtual void ThrowError(int code, const StringConst* msg);   // src: reasoned
};

struct ErrorOwner {
    char pad[0x20];
    ErrorHandler* handler;
};

struct VMData {
    char pad[0x80];
    ErrorOwner* owner;
};

template <class T>
class SPtr {
public:
    T* pObject;
};

namespace Instances { namespace fl_display {

class DisplayObject {
public:
    SPtr<fl_accessibility::AccessibilityProperties> accessibilityPropertiesGet();

    char pad[0x28];
    VMData* vm;
};

// src: PDB
SPtr<fl_accessibility::AccessibilityProperties> DisplayObject::accessibilityPropertiesGet()
{
    SPtr<fl_accessibility::AccessibilityProperties> result;
    result.pObject = 0;
    vm->owner->handler->ThrowError(2, &str_The_method_instance_DisplayObject_access);
    return result;
}

}}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_accessibilityPropertiesGet_AS3_Obj_Display_All

// @f4 0x1422564f0  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:191
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_accessibilityPropertiesGet_SPtr {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

template <class T> class SPtr;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_accessibility { class AccessibilityProperties; }
namespace fl_display {

class DisplayObject
{
public:
    void accessibilityPropertiesGet(SPtr<fl_accessibility::AccessibilityProperties>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::DisplayObject::accessibilityPropertiesGet() is not implemented"
void DisplayObject::accessibilityPropertiesGet(SPtr<fl_accessibility::AccessibilityProperties>&)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::DisplayObject::accessibilityPropertiesGet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_accessibilityPropertiesGet_SPtr

// @f4 0x142256520  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobject.cpp:198
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_accessibilityPropertiesSet {
namespace Scaleform {
namespace GFx {

// The player's user interface object: takes the messages for the ActionScript programmer.
class FlashUI
{
public:
    enum OutputMessageType { Output_Message, Output_Error, Output_Warning };

    virtual ~FlashUI();
    virtual void Output(OutputMessageType type, const char* message);
};

namespace AS3 {

class Value;

class VM
{
public:
    uint64_t unk00, unk08, unk10, unk18;
    FlashUI* pUI;
};

// Type information of an ActionScript object.
class Traits
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    VM* pVM;
};

namespace Instances {
namespace fl_accessibility { class AccessibilityProperties; }
namespace fl_display {

class DisplayObject
{
public:
    void accessibilityPropertiesSet(const Value& result, fl_accessibility::AccessibilityProperties* value);

    uint64_t unk00, unk08, unk10, unk18, unk20;
    Traits* pTraits;
};

// src: STRING "The method instance::DisplayObject::accessibilityPropertiesSet() is not implemented"
void DisplayObject::accessibilityPropertiesSet(const Value&, fl_accessibility::AccessibilityProperties*)
{
    pTraits->pVM->pUI->Output(FlashUI::Output_Warning, "The method instance::DisplayObject::accessibilityPropertiesSet() is not implemented\n");
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObject_accessibilityPropertiesSet

// @f4 0x142256550  Scaleform/gfx/as3/obj/display/as3_obj_display_loaderinfo.cpp:105
void Scaleform_GFx_AS3_Instances_fl_display_LoaderInfo_actionScriptVersionGet(void*, unsigned* result)
{
    *result = 3;
}

// @f4 0x142256560  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:456
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChild_AS3_Obj_Display_All {
struct DisplayObject;

struct DisplayObject
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChild_SPtr(void*, DisplayObject*);

void* Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChild_AS3_Obj_Display_All(void* apArg1, DisplayObject* apArg2)
{
    apArg2->m0 = 0;
    Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChild_SPtr(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChild_AS3_Obj_Display_All

// @f4 0x142256580  Scaleform/gfx/as3/obj/display/as3_obj_display_displayobjectcontainer.cpp:167
namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChild_SPtr {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    void* data;
    void* manager;
    void* lower;
    int refCount;
    void ReleaseNode();
    void Release()
    {
        if (--refCount == 0)
            ReleaseNode();
    }
};

class DisplayObjectBase {
public:
    char pad[0x6d];
    unsigned char avmIndex;
};

namespace AS3 {

class AvmBase {
public:
    virtual void slotA();
    char data[0x40];
};

class AvmSecondary {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
};

class AvmDisplayObjContainer : public AvmBase, public AvmSecondary {
public:
    void AddChild(DisplayObjectBase* child);
};

class AvmInterface {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual AvmSecondary* GetAvmSecondary();
};

class VM {
public:
    enum ErrorID { eNoError };
    class Error {
public:
        int id;
        ASStringNode* msg;
        Error(ErrorID errId, VM& vm) throw();
        ~Error()
        {
            msg->Release();
        }
    };
    void ThrowUninitializedError(const Error& err) throw();
};

class Traits {
public:
    char pad[0x80];
    VM* pVM;
};

class Object {
public:
    virtual ~Object();
    char pad[0x20];
    Traits* pTraits;
};

template <class T>
struct SPtr {
    T* pObject;
};


namespace Instances {
namespace fl_display {

struct DisplayObject : Object {
    char pad2[0x28];
    void* pLoaderInfo;
    DisplayObjectBase* pDispObj;
    void* pReleaseProxy;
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
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void CreateStageObject();
};

struct InteractiveObject : DisplayObject {
};

struct DisplayObjectContainer : InteractiveObject {
    void addChild(SPtr<DisplayObject>& result, DisplayObject* child);
};

}  // namespace fl_display
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_display;

// Placeholders for callees the symbol map does not bind yet: VM::ThrowError and SPtr<DisplayObject>::SetPtr.
void Scaleform_GFx_AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& err) throw();
void Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject>* ptr,
                   Scaleform::GFx::AS3::Instances::fl_display::DisplayObject* obj);

// src: PC_PDB_2019 0x142256580
void DisplayObjectContainer::addChild(SPtr<DisplayObject>& result, DisplayObject* child)
{
    if (!child) {
        VM* vm = pTraits->pVM;
        vm->ThrowUninitializedError(VM::Error(static_cast<VM::ErrorID>(2007), *vm));
        return;
    }
    if (child == this) {
        VM* vm = pTraits->pVM;
        Scaleform_GFx_AS3_VM_ThrowArgumentError(vm, VM::Error(static_cast<VM::ErrorID>(2024), *vm));
        return;
    }
    DisplayObjectBase* parent = pDispObj;
    if (!child->pDispObj)
        child->CreateStageObject();
    DisplayObjectBase* childObj = child->pDispObj;
    AvmDisplayObjContainer* avm = parent ? static_cast<AvmDisplayObjContainer*>(
        reinterpret_cast<AvmInterface*>(reinterpret_cast<unsigned*>(parent) + parent->avmIndex)->GetAvmSecondary()) : 0;
    avm->AddChild(childObj);
    Scaleform_GFx_AS3_SPtr_SetPtr_DisplayObject(&result, child);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer_addChild_SPtr
