// Functions of Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "shared/Condition.h"
#include "shared/ConstructedObject.h"
#include "shared/RCntPtr.h"
#include "shared/ScaleformHeap.h"
#include "shared/RefCounted.h"
#include "shared/CheckResult.h"
#include "enums/Scaleform_GFx_AS3_Abc.h"

// @f4 0x1422abaa0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_double_ulong {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec {
class Vector_double : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_double_ulong)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x1422abaa0
template <>
void ThunkFunc1<Instances::fl_vec::Vector_double, 1, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_double_ulong)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_double_ulong

// @f4 0x1422abb10  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_double_2 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM {
public:
    bool IsException() const { return HandleException; }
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
    uint64_t unka0;
    bool HandleException;   // a8
};
struct ThunkInfo;
class Value {
public:
    bool Convert2Boolean() const;
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_vec {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Vector_double : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A0>
class ThunkFunc1 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_vec::Vector_double::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_double_2)(const Value& result, bool a0);   // Method

// src: PC_PDB_2019 0x1422abb10
template <>
void ThunkFunc1<Instances::fl_vec::Vector_double, 2, const Value, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_vec::Vector_double* self = static_cast<Instances::fl_vec::Vector_double*>(obj.GetObject());
    bool a0 = false;
    if (argc > 0)
        a0 = argv[0].Convert2Boolean();
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_double_2)(result, a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_double_2

// @f4 0x1422abcc0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_String_ulong {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM {
public:
    bool IsException() const { return HandleException; }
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
    uint64_t unka0;
    bool HandleException;   // a8
};
struct ThunkInfo;
class CheckResult { public: bool Result; };
class Value {
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_vec {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Vector_String : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A0>
class ThunkFunc1 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_vec::Vector_String::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_ulong)(const Value& result, unsigned long a0);   // Method
template <class R, class A0> class UnboxArgV1;
template <>
class UnboxArgV1<const Value, unsigned long> {
public:
    UnboxArgV1(VM& _vm, Value& _result, unsigned argc, const Value* argv) : vm(_vm), result(_result), a0(0) {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }
    VM& vm;          // 00
    Value& result;   // 08
    unsigned long a0;   // 10
};

// src: PC_PDB_2019 0x1422abcc0
template <>
void ThunkFunc1<Instances::fl_vec::Vector_String, 1, const Value, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_vec::Vector_String* self = static_cast<Instances::fl_vec::Vector_String*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_ulong)(args.result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_String_ulong

// @f4 0x1422abd30  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_String_2 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_2_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_2)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_String(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_2(target + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_2_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_String_2

// @f4 0x1422abd90  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:533
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_vec_Vector_StringCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_vec_Vector_String_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_vec
{
class Vector_String : public Traits
{
public:
    Vector_String(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        flags |= 1;
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_vftable;
    }

private:
    char TraitState[0x68];
    unsigned __int64 flags;
    char TraitState2[0x78];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_vec
{
class Vector_String : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Vector_String(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String_vftable;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class Vector_StringClass : public Class
{
public:
    __declspec(nothrow) explicit Vector_StringClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_vec_Vector_String_vftable;
    }
};
}

namespace ClassTraits
{
namespace fl_vec
{
// src: PC_PDB_2019 0x1422abd90
Pickable<Traits> Vector_String::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Vector_String), 0)) Vector_String(vm, Scaleform_GFx_AS3_fl_vec_Vector_StringCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_vec::Vector_String), 0))
            InstanceTraits::fl_vec::Vector_String(vm, Scaleform_GFx_AS3_fl_vec_Vector_StringCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Vector_StringClass), 0)) Vector_StringClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String_MakeClassTraits

// @f4 0x1422abfd0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_object_ulong {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec {
class Vector_object : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_object::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_ulong)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x1422abfd0
template <>
void ThunkFunc1<Instances::fl_vec::Vector_object, 1, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_object* obj = static_cast<Instances::fl_vec::Vector_object*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_ulong)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_object_ulong

// @f4 0x1422ac040  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_object_2 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_2_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_2)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_object(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_2(target + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_2_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_object_2

// @f4 0x1422ac180  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:567
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_MakeClassTraits {
struct Object;
struct MemoryHeap;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x30];
    MemoryHeap* m30; // +0x30
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf6();
    virtual void vf5();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object4* vf10(int, int32_t);
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    uint32_t m78; // +0x78
    uint8_t pad7c[0x54];
    void* md0; // +0xd0
};

extern unsigned char Scaleform_GFx_AS3_fl_vec_Vector_objectCI[];
extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_vftable[];
void* Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Object4*, Object*, void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_MakeClassTraits(Object3* apArg1, Object* vm)
{
    Object4* __restrict result = (Object4*)(vm->m30->vf10(0xd8, 0));
    if (result)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(result, vm, Scaleform_GFx_AS3_fl_vec_Vector_objectCI);
        apArg1->m0 = result;
        result->m0 = Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_vftable;
        result->md0 = 0;
        result->m78 = 0xb;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_MakeClassTraits

// @f4 0x1422ac210  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:533
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_double_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_vec_Vector_doubleCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_double_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_vec_Vector_double_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_vec
{
class Vector_double : public Traits
{
public:
    Vector_double(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        flags |= 1;
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_vftable;
    }

private:
    char TraitState[0x68];
    unsigned __int64 flags;
    char TraitState2[0x78];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_vec
{
class Vector_double : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Vector_double(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_double_vftable;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class Vector_doubleClass : public Class
{
public:
    __declspec(nothrow) explicit Vector_doubleClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_vec_Vector_double_vftable;
    }
};
}

namespace ClassTraits
{
namespace fl_vec
{
// src: PC_PDB_2019 0x1422ac210
Pickable<Traits> Vector_double::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Vector_double), 0)) Vector_double(vm, Scaleform_GFx_AS3_fl_vec_Vector_doubleCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_vec::Vector_double), 0))
            InstanceTraits::fl_vec::Vector_double(vm, Scaleform_GFx_AS3_fl_vec_Vector_doubleCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Vector_doubleClass), 0)) Vector_doubleClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_double_MakeClassTraits

// @f4 0x1422ac370  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:533
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_vec_Vector_uintCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_vec_Vector_uint_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_vec
{
class Vector_uint : public Traits
{
public:
    Vector_uint(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        flags |= 1;
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_vftable;
    }

private:
    char TraitState[0x68];
    unsigned __int64 flags;
    char TraitState2[0x78];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_vec
{
class Vector_uint : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Vector_uint(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint_vftable;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class Vector_uintClass : public Class
{
public:
    __declspec(nothrow) explicit Vector_uintClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_vec_Vector_uint_vftable;
    }
};
}

namespace ClassTraits
{
namespace fl_vec
{
// src: PC_PDB_2019 0x1422ac370
Pickable<Traits> Vector_uint::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Vector_uint), 0)) Vector_uint(vm, Scaleform_GFx_AS3_fl_vec_Vector_uintCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_vec::Vector_uint), 0))
            InstanceTraits::fl_vec::Vector_uint(vm, Scaleform_GFx_AS3_fl_vec_Vector_uintCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Vector_uintClass), 0)) Vector_uintClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint_MakeClassTraits

// @f4 0x1422ac460  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector.cpp:155
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_vec_VectorCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_vec_Vector_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_vec
{
class Vector : public Traits
{
private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_vec
{
class Vector;
}
}

namespace ClassTraits
{
namespace fl_vec
{
class Vector : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Vector(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_vftable;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class VectorClass : public Class
{
public:
    __declspec(nothrow) explicit VectorClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_vec_Vector_vftable;
    }
};
}

namespace ClassTraits
{
namespace fl_vec
{
// src: PC_PDB_2019 0x1422ac460
Pickable<Traits> Vector::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Vector), 0)) Vector(vm, Scaleform_GFx_AS3_fl_vec_VectorCI));
    InstanceTraits::fl_vec::Vector* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_vec::Vector), 0)) InstanceTraits::fl_vec::Vector;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(instance, vm, Scaleform_GFx_AS3_fl_vec_VectorCI) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(VectorClass), 0)) VectorClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_MakeClassTraits

// @f4 0x1422ac550  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_int_ulong {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    unsigned long Flags;        // 0x00
    void* Bonus;                // 0x08
    void* object;               // 0x10
    void* extra;                // 0x18
};

struct ThunkInfo { char pad[0x30]; };

class BaseA { public: virtual ~BaseA(); };
class BaseB { public: virtual ~BaseB(); };

namespace Instances { namespace fl_vec {
class Vector_int : public BaseA, public BaseB
{
public:
    void Dummy(const Value& result, unsigned long a0);
};
}}

extern void (Instances::fl_vec::Vector_int::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_ulong)(const Value& result, unsigned long a0);

template <class T, unsigned long N, class R, class A0> struct ThunkFunc1;

template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& v, Value& r) : vm(v), result(r), a0(0) {}
    VM& vm;
    Value& result;
    A0 a0;
};

template <>
struct ThunkFunc1<Instances::fl_vec::Vector_int, 1, const Value, unsigned long>
{
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1422ac550
void ThunkFunc1<Instances::fl_vec::Vector_int, 1, const Value, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_vec::Vector_int* self = (Instances::fl_vec::Vector_int*)obj.object;
    UnboxArgV1<unsigned long> args(vm, result);
    if (argc > 0)
        argv[0].Convert2UInt32(args.a0);
    if (!vm.HandleException)
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_ulong)(args.result, args.a0);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_int_ulong

// @f4 0x1422ac5c0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_int_2 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_2_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_2)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_int(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_2(target + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_2_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_int_2

// @f4 0x1422ac620  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:533
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_int_MakeClassTraits {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo Scaleform_GFx_AS3_fl_vec_Vector_intCI;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" InstanceTraits::Traits* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_int_vftable[];
extern const void* const Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_vec_Vector_int_vftable[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_vec
{
class Vector_int : public Traits
{
public:
    Vector_int(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(this, vm, info);
        flags |= 1;
        VirtualTable = Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_vftable;
    }

private:
    char TraitState[0x68];
    unsigned __int64 flags;
    char TraitState2[0x78];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(this, vm, info);
    }
};
}

namespace fl_vec
{
class Vector_int : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Vector_int(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_int_vftable;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class Vector_intClass : public Class
{
public:
    __declspec(nothrow) explicit Vector_intClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = Scaleform_GFx_AS3_Classes_fl_vec_Vector_int_vftable;
    }
};
}

namespace ClassTraits
{
namespace fl_vec
{
// src: PC_PDB_2019 0x1422ac620
Pickable<Traits> Vector_int::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Vector_int), 0)) Vector_int(vm, Scaleform_GFx_AS3_fl_vec_Vector_intCI));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_vec::Vector_int), 0))
            InstanceTraits::fl_vec::Vector_int(vm, Scaleform_GFx_AS3_fl_vec_Vector_intCI));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Vector_intClass), 0)) Vector_intClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_int_MakeClassTraits

// @f4 0x1422ac860  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_uint_ulong {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec {
class Vector_uint : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_ulong)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x1422ac860
template <>
void ThunkFunc1<Instances::fl_vec::Vector_uint, 1, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_uint* obj = static_cast<Instances::fl_vec::Vector_uint*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_ulong)(args.Result, args.a0);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_uint_ulong

// @f4 0x1422ac8d0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_uint_2 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* buffer);
extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_2_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_2)(uint64_t target, void* context, uint32_t flag);

void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_uint(void* object, Condition* vm, Value* obj, void* result, uint32_t argc, void* argv)
{
    uint64_t target = obj->unknown010;
    bool flag = false;
    if (argc > 0)
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
    if (vm->unknown0a8 == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_2(target + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_2_at_8, result, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_vec_Vector_uint_2

// @f4 0x1422ac9d0  Scaleform/gfx/GFx_ASString.h:883
namespace ns_Scaleform_GFx_ASString_operator_assign_Ptr {
namespace Scaleform
{
    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };
}

namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASStringManager
    {
    public:
        ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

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
        ASStringNode EmptyStringNode;
    };

    class ASConstString
    {
    public:
        ASStringManager* GetManager() const { return pNode->pManager; }

    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }

        // A null node assigns the empty string.
        // src: PC_PDB_2019 0x1422ac9d0
        template<class T>
        void operator=(const T& str)
        {
            if (str.GetPtr())
                AssignNode(str.GetPtr());
            else
                AssignNode(GetManager()->GetEmptyStringNode());
        }
    };
} }

namespace Scaleform { namespace GFx
{
    template void ASString::operator=(const Ptr<ASStringNode>& str);
} }
}   // namespace ns_Scaleform_GFx_ASString_operator_assign_Ptr

// @f4 0x1422aca10  Scaleform/gfx/as3/as3_value.h:655
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Vector_String_SPtr {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_Assign_Object(void*, void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Vector_String_SPtr(void* apArg1, Object* v)
{
    Scaleform_GFx_AS3_Value_Assign_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Vector_String_SPtr

// @f4 0x1422aca30  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_fl_vec_Vector_String(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x1422aca50  Scaleform/gfx/as3/as3_value.h:655
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Vector_double_SPtr {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_Assign_Object(void*, void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Vector_double_SPtr(void* apArg1, Object* v)
{
    Scaleform_GFx_AS3_Value_Assign_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Vector_double_SPtr

// @f4 0x1422aca70  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_fl_vec_Vector_double(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x1422aca90  Scaleform/gfx/as3/as3_value.h:655
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Vector_int_SPtr {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_Assign_Object(void*, void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Vector_int_SPtr(void* apArg1, Object* v)
{
    Scaleform_GFx_AS3_Value_Assign_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Vector_int_SPtr

// @f4 0x1422acab0  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_fl_vec_Vector_int(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x1422acad0  Scaleform/gfx/as3/as3_value.h:655
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Vector_object_SPtr {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_Assign_Object(void*, void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Vector_object_SPtr(void* apArg1, Object* v)
{
    Scaleform_GFx_AS3_Value_Assign_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Vector_object_SPtr

// @f4 0x1422acaf0  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_fl_vec_Vector_object(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x1422acb10  Scaleform/gfx/as3/as3_value.h:655
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Vector_uint_SPtr {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_Assign_Object(void*, void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Vector_uint_SPtr(void* apArg1, Object* v)
{
    Scaleform_GFx_AS3_Value_Assign_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Vector_uint_SPtr

// @f4 0x1422acb30  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_fl_vec_Vector_uint(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x1422ad520  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Vector_String(uint64_t to,uint64_t *from)
{
  uint64_t value1;

  value1 = *from;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Object((uint64_t)(to), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}

// @f4 0x1422ad570  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Vector_double(uint64_t to,uint64_t *from)
{
  uint64_t value1;

  value1 = *from;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Object((uint64_t)(to), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}

// @f4 0x1422ad5c0  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Vector_int(uint64_t to,uint64_t *from)
{
  uint64_t value1;

  value1 = *from;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Object((uint64_t)(to), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}

// @f4 0x1422ad610  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Vector_object(uint64_t to,uint64_t *from)
{
  uint64_t value1;

  value1 = *from;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Object((uint64_t)(to), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}

// @f4 0x1422ad6a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:938
namespace ns_Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_Ptr {
namespace Scaleform {

template <class T> class Ptr
{
public:
    operator T*() const { return pObject; }
    T* pObject;
};

struct ArrayDefaultPolicy;
template <class T, int N> struct AllocatorDH;
template <class T, class A, class P> struct ArrayDataDH
{
    T* Data;                            // 0x00
    uint64_t Size;                      // 0x08
};

template <class D> class ArrayBase : public D
{
public:
    void RemoveMultipleAt(uint64_t pos, uint64_t count);
};

namespace GFx {

struct ASStringNode;

namespace AS3 { namespace Instances { namespace fl_vec {

class Vector_String
{
public:
    void PushBack(ASStringNode* value);
};

}}}}

typedef Ptr<GFx::ASStringNode> StringPtr;
typedef ArrayBase<ArrayDataDH<StringPtr, AllocatorDH<StringPtr, 2>, ArrayDefaultPolicy> > ValueArray;

}

struct VectorBase
{
    void Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_Ptr(uint64_t pos, uint64_t count, Scaleform::GFx::AS3::Instances::fl_vec::Vector_String& deleted);

    char pad00[0x18];
    Scaleform::ValueArray ValueA;     // 0x18
};

// src: PC_PDB_2019 0x1422ad6a0
void VectorBase::Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_Ptr(uint64_t pos, uint64_t count, Scaleform::GFx::AS3::Instances::fl_vec::Vector_String& deleted)
{
    for (uint64_t i = 0; i < count; ++i)
    {
        if (pos + i >= ValueA.Size)
            break;
        deleted.PushBack(ValueA.Data[pos + i]);
    }
    ValueA.RemoveMultipleAt(pos, count);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_Ptr

// @f4 0x1422ad720  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:938
namespace ns_Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_double {
struct MemHeapObj_SF;

struct MemHeap_SF {
    uint64_t vtbl_fn[12];
    void (*Free)(MemHeapObj_SF* self, void* ptr);
};

struct MemHeapObj_SF {
    MemHeap_SF* vtable;
};

extern "C" MemHeapObj_SF* Scaleform_Memory_pGlobalHeap;
extern "C" void* memmove_2(void* dst, const void* src, size_t n);
extern "C" void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_PushBack(void* vec, double val);

struct VectorBase_DM {
    uint64_t vtable;
    bool Fixed;
    void* pVM;
    double* Data;
    size_t Size;
    size_t Capacity;
};

extern "C" void Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_double(VectorBase_DM* self, size_t pos, size_t count, void* deleted)
{
    for (size_t i = 0; i < count; ++i) {
        if (pos + i >= self->Size) {
            break;
        }
        Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_PushBack(deleted, self->Data[pos + i]);
    }
    if (self->Size == count) {
        if (self->Size != 0) {
            if ((self->Capacity & ~static_cast<size_t>(1)) > 0) {
                if (self->Data) {
                    Scaleform_Memory_pGlobalHeap->vtable->Free(Scaleform_Memory_pGlobalHeap, self->Data);
                    self->Data = nullptr;
                }
                self->Capacity = 0;
            }
        }
        self->Size = 0;
    } else {
        memmove_2(self->Data + pos, self->Data + pos + count, (self->Size - pos - count) * sizeof(double));
        self->Size -= count;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_double

// @f4 0x1422aee80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:39
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String_6 {
extern "C" char str_empty_14;

extern "C" void* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* source, void* data, uint32_t count, uint32_t flags);

struct SourceHolder
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
    uint8_t unk208[0x208 - 0x21];
    void* provider;
};

struct ResultHolder
{
    void* result;
};

ResultHolder* Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String(ResultHolder* self, SourceHolder* sm)
{
    void* provider = sm->provider;
    void* result = Scaleform_GFx_ASStringManager_CreateConstStringNode(provider, &str_empty_14, 1, 0);
    self->result = result;
    ++*(uint32_t*)((uint8_t*)result + 0x18);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String_6

// @f4 0x1422aeec0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:46
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String_7_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422aeec0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 7, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String_7_1

// @f4 0x1422aef20  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_String_7 {
// src: PC_PDB_2019 0x1422aef20

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class StringManager;

// The three machine words a Value carries behind its type word.
union ValueUnion
{
    uint64_t mWord[3];
};

class Value
{
public:
    Value() : mType(0) {}

    Value(const Value& v) : mType(v.mType), mValue(v.mValue)
    {
        v.AddRef();
    }

    static const Value& GetUndefined();

    static const unsigned int kTypeMask = 0x1f;
    static const unsigned int kManagedFlag = 9;

    void AddRef() const
    {
        if ((int)(mType & kTypeMask) > (int)kManagedFlag)
        {
            if ((unsigned char)(mType >> kManagedFlag) & 1)
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

    unsigned int mType;     // 0x00
    ValueUnion mValue;      // 0x08
};

namespace Instances
{
namespace fl_vec
{
class Vector_String;
}
}

namespace Impl
{

template <class T, int N, int M, class A>
Value GetMethodDefArg(StringManager&)
{
    return Value::GetUndefined();
}

template Value GetMethodDefArg<Instances::fl_vec::Vector_String, 6, 10, const Value&>(StringManager&);

}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_String_7

// @f4 0x1422aef80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:53
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String_8_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422aef80
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 8, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String_8_1

// @f4 0x1422aefe0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_String_8 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422aefe0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 8, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_String_8

// @f4 0x1422af040  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:60
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String_9_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422af040
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 9, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String_9_1

// @f4 0x1422af0a0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_String_9 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422af0a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_String_9

// @f4 0x1422af100  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String_19 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422af100
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 19, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String_19

// @f4 0x1422af1c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:67
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String_11_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422af1c0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 11, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String_11_1

// @f4 0x1422af220  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_String_11 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422af220
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 11, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_String_11

// @f4 0x1422af280  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:74
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String_14_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422af280
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_String_14_1

// @f4 0x1422af2e0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_String_14 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_String
{
};
}}

// src: PC_PDB_2019 0x1422af2e0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_String, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_String_14

// @f4 0x1422af360  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:39
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double_6 {
extern "C" char str_empty_14;

extern "C" void* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* source, void* data, uint32_t count, uint32_t flags);

struct SourceHolder
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
    uint8_t unk208[0x208 - 0x21];
    void* provider;
};

struct ResultHolder
{
    void* result;
};

ResultHolder* Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double(ResultHolder* self, SourceHolder* sm)
{
    void* provider = sm->provider;
    void* result = Scaleform_GFx_ASStringManager_CreateConstStringNode(provider, &str_empty_14, 1, 0);
    self->result = result;
    ++*(uint32_t*)((uint8_t*)result + 0x18);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double_6

// @f4 0x1422af3a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:46
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double_7_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af3a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 7, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double_7_1

// @f4 0x1422af400  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_double_7 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af400
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_double_7

// @f4 0x1422af460  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:53
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double_8_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af460
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double_8_1

// @f4 0x1422af4c0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_double_8 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af4c0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_double_8

// @f4 0x1422af520  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:60
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double_9_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af520
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 9, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double_9_1

// @f4 0x1422af580  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_double_9 {
// src: PC_PDB_2019 0x1422af580

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& o)
    {
        Data0 = o.Data0;
        Data1 = o.Data1;
        Data2 = o.Data2;
        Flags = o.Flags;
        if ((int32_t)(Flags & 0x1f) > 9)
        {
            if ((uint8_t)(Flags >> 9) & 1)
                o.AddRefWeakRef();
            else
                o.AddRefInternal();
        }
    }

    static const Value& GetUndefined();

    uint32_t Flags;   // 0x00
    uint64_t Data0;   // 0x08
    uint64_t Data1;   // 0x10
    uint64_t Data2;   // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
};

namespace Instances { namespace fl_vec {
class Vector_double
{
};
} }

namespace Impl {

template<class T, int i, int def, class ArgT>
Value GetMethodDefArg(StringManager& sm);

template<>
Value GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 10, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} } } }
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_double_9

// @f4 0x1422af5e0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double_19 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af5e0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 19, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double_19

// @f4 0x1422af680  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:67
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double_11_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af680
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 11, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double_11_1

// @f4 0x1422af6e0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_double_11 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af6e0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 11, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_double_11

// @f4 0x1422af740  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:74
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double_14_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af740
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_double_14_1

// @f4 0x1422af7a0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_double_14 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_double
{
};
}}

// src: PC_PDB_2019 0x1422af7a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_double_14

// @f4 0x1422af820  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:39
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int_6 {
extern "C" char str_empty_14;

extern "C" void* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* source, void* data, uint32_t count, uint32_t flags);

struct SourceHolder
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
    uint8_t unk208[0x208 - 0x21];
    void* provider;
};

struct ResultHolder
{
    void* result;
};

ResultHolder* Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int(ResultHolder* self, SourceHolder* sm)
{
    void* provider = sm->provider;
    void* result = Scaleform_GFx_ASStringManager_CreateConstStringNode(provider, &str_empty_14, 1, 0);
    self->result = result;
    ++*(uint32_t*)((uint8_t*)result + 0x18);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int_6

// @f4 0x1422af860  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:46
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int_7_1 {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    struct HashFunctor {};
    union VU { struct { void* _1; void* _2; } VS; };
    Value(const Value& v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.IsRefCounted())
            v.AddRef();
    }
    static const Value& GetNull();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}
namespace GFx { namespace AS3 {
class StringManager;
namespace Instances { namespace fl_vec { class Vector_int; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422af860
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 7, 1, const Value&>(StringManager&) {
    return Value::GetNull();
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int_7_1

// @f4 0x1422af8c0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_int_7 {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    struct HashFunctor {};
    union VU { struct { void* _1; void* _2; } VS; };
    Value(const Value& v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.IsRefCounted())
            v.AddRef();
    }
    static const Value& GetNull();
    static const Value& GetUndefined();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}
namespace GFx { namespace AS3 {
class StringManager;
namespace Instances { namespace fl_vec { class Vector_int; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422af8c0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 7, 0, const Value&>(StringManager&) {
    return Value::GetUndefined();
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_int_7

// @f4 0x1422af920  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:53
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int_8_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_int
{
};
}}

// src: PC_PDB_2019 0x1422af920
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 8, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int_8_1

// @f4 0x1422af980  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_int_8 {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    struct HashFunctor {};
    union VU { struct { void* _1; void* _2; } VS; };
    Value(const Value& v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.IsRefCounted())
            v.AddRef();
    }
    static const Value& GetNull();
    static const Value& GetUndefined();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}
namespace GFx { namespace AS3 {
class StringManager;
namespace Instances { namespace fl_vec { class Vector_int; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422af980
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 8, 0, const Value&>(StringManager&) {
    return Value::GetUndefined();
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_int_8

// @f4 0x1422af9e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:60
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int_9_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_int
{
};
}}

// src: PC_PDB_2019 0x1422af9e0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 9, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int_9_1

// @f4 0x1422afa40  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_int_9 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_int
{
};
}}

// src: PC_PDB_2019 0x1422afa40
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_int_9

// @f4 0x1422afaa0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int_19 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_int
{
};
}}

// src: PC_PDB_2019 0x1422afaa0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 19, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int_19

// @f4 0x1422afb40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:67
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int_11_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_int
{
};
}}

// src: PC_PDB_2019 0x1422afb40
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 11, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int_11_1

// @f4 0x1422afba0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_int_11 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_int
{
};
}}

// src: PC_PDB_2019 0x1422afba0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 11, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_int_11

// @f4 0x1422afc00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:74
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int_14_1 {
// src: PC_PDB_2019 0x1422afc00

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& o)
    {
        Data0 = o.Data0;
        Data1 = o.Data1;
        Data2 = o.Data2;
        Flags = o.Flags;
        if ((int32_t)(Flags & 0x1f) > 9)
        {
            if ((uint8_t)(Flags >> 9) & 1)
                o.AddRefWeakRef();
            else
                o.AddRefInternal();
        }
    }

    static const Value& GetNull();

    uint32_t Flags;   // 0x00
    uint64_t Data0;   // 0x08
    uint64_t Data1;   // 0x10
    uint64_t Data2;   // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
};

namespace Instances { namespace fl_vec {
class Vector_int
{
};
} }

namespace Impl {

template<class T, int i, int def, class ArgT>
Value GetMethodDefArg(StringManager& sm);

template<>
Value GetMethodDefArg<Instances::fl_vec::Vector_int, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

} } } }
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_int_14_1

// @f4 0x1422afc60  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_int_14 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_int
{
};
}}

// src: PC_PDB_2019 0x1422afc60
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_int, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_int_14

// @f4 0x1422afce0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:40
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_6_ASString {
extern "C" char str_empty_14;

extern "C" void* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* source, void* data, uint32_t count, uint32_t flags);

struct SourceHolder
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
    uint8_t unk208[0x208 - 0x21];
    void* provider;
};

struct ResultHolder
{
    void* result;
};

ResultHolder* Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object(ResultHolder* self, SourceHolder* sm)
{
    void* provider = sm->provider;
    void* result = Scaleform_GFx_ASStringManager_CreateConstStringNode(provider, &str_empty_14, 1, 0);
    self->result = result;
    ++*(uint32_t*)((uint8_t*)result + 0x18);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_6_ASString

// @f4 0x1422afd20  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:47
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_7_1 {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    struct HashFunctor {};
    union VU { struct { void* _1; void* _2; } VS; };
    Value(const Value& v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.IsRefCounted())
            v.AddRef();
    }
    static const Value& GetNull();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}
namespace GFx { namespace AS3 {
class StringManager;
namespace Instances { namespace fl_vec { class Vector_object; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422afd20
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 7, 1, const Value&>(StringManager&) {
    return Value::GetNull();
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_7_1

// @f4 0x1422afd80  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_object_7 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422afd80
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_object_7

// @f4 0x1422afde0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:54
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_8_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422afde0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 8, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_8_1

// @f4 0x1422afe40  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_object_8 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422afe40
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 8, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_object_8

// @f4 0x1422afea0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:61
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_9_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422afea0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 9, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_9_1

// @f4 0x1422aff00  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_object_9 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422aff00
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_object_9

// @f4 0x1422aff60  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_19 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422aff60
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 19, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_19

// @f4 0x1422affd0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_21 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422affd0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 21, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_21

// @f4 0x1422b0040  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_22 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422b0040
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 22, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_22

// @f4 0x1422b00a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:68
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_11_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422b00a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 11, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_11_1

// @f4 0x1422b0100  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_object_11 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_object
{
};
}}

// src: PC_PDB_2019 0x1422b0100
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 11, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_object_11

// @f4 0x1422b0160  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:75
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_14_1 {
namespace Scaleform {
namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    struct HashFunctor {};
    union VU { struct { void* _1; void* _2; } VS; };
    Value(const Value& v) : Flags(v.Flags), Bonus(v.Bonus), value(v.value) {
        if (v.IsRefCounted())
            v.AddRef();
    }
    static const Value& GetNull();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    VU value;
};
}}
namespace GFx { namespace AS3 {
class StringManager;
namespace Instances { namespace fl_vec { class Vector_object; } }
namespace Impl {
template <class T, unsigned N, unsigned M, class R> Value GetMethodDefArg(StringManager& sm);
}
}}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422b0160
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_object, 14, 1, const Value&>(StringManager&) {
    return Value::GetNull();
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_object_14_1

// @f4 0x1422b01c0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_object_14 {
// src: PC_PDB_2019 0x1422b01c0

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& o)
    {
        Data0 = o.Data0;
        Data1 = o.Data1;
        Data2 = o.Data2;
        Flags = o.Flags;
        if ((int32_t)(Flags & 0x1f) > 9)
        {
            if ((uint8_t)(Flags >> 9) & 1)
                o.AddRefWeakRef();
            else
                o.AddRefInternal();
        }
    }

    static const Value& GetUndefined();

    uint32_t Flags;   // 0x00
    uint64_t Data0;   // 0x08
    uint64_t Data1;   // 0x10
    uint64_t Data2;   // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
};

namespace Instances { namespace fl_vec {
class Vector_object
{
};
} }

namespace Impl {

template<class T, int i, int def, class ArgT>
Value GetMethodDefArg(StringManager& sm);

template<>
Value GetMethodDefArg<Instances::fl_vec::Vector_object, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} } } }
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_object_14

// @f4 0x1422b0240  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:39
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint_6 {
extern "C" char str_empty_14;

extern "C" void* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* source, void* data, uint32_t count, uint32_t flags);

struct SourceHolder
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
    uint8_t unk208[0x208 - 0x21];
    void* provider;
};

struct ResultHolder
{
    void* result;
};

ResultHolder* Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint(ResultHolder* self, SourceHolder* sm)
{
    void* provider = sm->provider;
    void* result = Scaleform_GFx_ASStringManager_CreateConstStringNode(provider, &str_empty_14, 1, 0);
    self->result = result;
    ++*(uint32_t*)((uint8_t*)result + 0x18);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint_6

// @f4 0x1422b0280  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:46
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint_7_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0280
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 7, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint_7_1

// @f4 0x1422b02e0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_uint_7 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b02e0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_uint_7

// @f4 0x1422b0340  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:53
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint_8_1 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_vec {
class Vector_uint;
}
}

class StringManager;

class Value {
public:
    uint32_t Flags;
    uint64_t Bonus;
    uint64_t V0;
    uint64_t V1;

    static const Value& GetNull();

    Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , V0(other.V0)
        , V1(other.V1)
    {
        other.AddRef();
    }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

    bool IsWeakRef() const {
        return (Flags & 0x200) != 0;
    }

    void AddRef() const {
        if ((int32_t)(Flags & 0x1F) > 9) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }
};

namespace Impl {

template <typename T, int N, int M, typename A>
Value GetMethodDefArg(StringManager&);

// src: PC_PDB_2019 0x1422b0340
template <>
Value GetMethodDefArg<Instances::fl_vec::Vector_uint, 8, 1, const Value&>(StringManager&) {
    return Value::GetNull();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint_8_1

// @f4 0x1422b03a0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_uint_8 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b03a0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 8, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_uint_8

// @f4 0x1422b0400  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:60
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint_9_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0400
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 9, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint_9_1

// @f4 0x1422b0460  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_uint_9 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0460
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_uint_9

// @f4 0x1422b04c0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint_19 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b04c0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 19, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint_19

// @f4 0x1422b0560  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:67
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint_11_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0560
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 11, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint_11_1

// @f4 0x1422b05c0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_uint_11 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b05c0
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 11, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_uint_11

// @f4 0x1422b0620  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:74
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint_14_1 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0620
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 14, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Vector_uint_14_1

// @f4 0x1422b0680  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_uint_14 {
// Scaleform GFx AS3: the default value of an optional native-method argument that has no default in the
// class definition, which is undefined.

namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    union VU
    {
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    unsigned Flags;
    void* Bonus;
    VU value;

private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
};

namespace Impl {
// The default for argument N of method M of T.
template <class T, size_t M, size_t N, class R>
Value GetMethodDefArg(StringManager& sm);
}

namespace Instances { namespace fl_vec {
class Vector_uint
{
};
}}

// src: PC_PDB_2019 0x1422b0680
template <>
Value Impl::GetMethodDefArg<Instances::fl_vec::Vector_uint, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_vec_Vector_uint_14

// @f4 0x1422b1e70  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Vector_String {
// src: PC_PDB_2019 0x1422b1e70

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

// A by-value wrapper that hands a wrapped instance over to a value.
template <typename T>
class Pickable
{
public:
    T* pV;  // 0x00
};

class Value
{
public:
    template <typename T>
    void Pick(Pickable<T> v)
    {
        Pick(v.pV);
    }

    void Pick(Object* pObject);

    unsigned long Flags;  // 0x00
};

namespace Instances
{
namespace fl_vec
{

class Vector_int : public Object
{
};

}  // namespace fl_vec
}  // namespace Instances

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(
    Scaleform::GFx::AS3::Pickable<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Vector_String

// @f4 0x1422b1e80  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Vector_double {
namespace Scaleform
{

template <class T>
class Pickable
{
public:
    T* GetPtr() const
    {
        return pV;
    }

private:
    T* pV;
};

namespace GFx
{
namespace AS3
{

class Object
{
};

namespace Instances
{
namespace fl_vec
{
class Vector_double : public Object
{
};
}
}

class Value
{
public:
    void Pick(Object* v);

    template <class T>
    void Pick(Pickable<T> v);
};

// src: PC_PDB_2019 0x1422b1e80
template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.GetPtr());
}

template void Value::Pick<Instances::fl_vec::Vector_double>(Pickable<Instances::fl_vec::Vector_double>);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Vector_double

// @f4 0x1422b1e90  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Vector_int {
namespace Scaleform
{
// Smart pointer the script values take by value.
template <class T>
class Pickable
{
public:
    T* pV;   // 0x00
};

namespace GFx
{
namespace AS3
{
class Object
{
};

class Value
{
public:
    void Pick(Object* p);

    template <class T>
    void Pick(Pickable<T> p);
};

namespace Instances
{
    namespace fl_vec
    {
        class Vector_uint : public Object
        {
        };
    }
}

template <class T>
void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

// src: PC_PDB_2019 0x1422b1e90
template void Value::Pick<Instances::fl_vec::Vector_uint>(Pickable<Instances::fl_vec::Vector_uint> p);
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Vector_int

// @f4 0x1422b1ea0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Vector_object {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{

class Object
{
};

class Value
{
public:
    void Pick(Object* apObject);
};

}
}
}

struct ScaleformPickable
{
    Scaleform::GFx::AS3::Object* pV;
};

// src: PC_PDB_2019 0x1422b1ea0
void Scaleform_GFx_AS3_Value_Pick_Vector_object(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable v)
{
    apThis->Pick(v.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Vector_object

// @f4 0x1422b1eb0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Vector_uint {
// src: PC_PDB_2019 0x1422b1eb0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

template <typename T>
class Pickable
{
public:
    operator Object*() const
    {
        return m_object;
    }

private:
    Object* m_object;
};

class Value
{
public:
    void Pick(Object* obj);
};
}
}
}

void Scaleform_GFx_AS3_Value_Pick_Vector_uint(Scaleform::GFx::AS3::Value* self, Scaleform::GFx::AS3::Pickable<unsigned int> v)
{
    self->Pick(v);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Vector_uint

// @f4 0x1422b1fe0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:588
namespace ns_Scaleform_GFx_AS3_VectorBase_double_Pop_double {
struct Object;
struct PtrArray;
struct Variant;

struct RefNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Scratch {
    uint64_t unk00;
    RefNode* node;
};

struct Source {
    uint64_t unk00;
    uint8_t pending;
    uint8_t unk09[7];
    void* task;
    double* values;
    uint64_t count;
};
Object* Scaleform_GFx_AS3_VM_Error_ctor(Variant*,uint32_t,uint8_t*);
void Scaleform_GFx_AS3_VM_ThrowRangeError(uint8_t*,Object*);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);
void Scaleform_ArrayDataDH_Resize_double(PtrArray*,uint64_t);

void Scaleform_GFx_AS3_VectorBase_double_Pop_double(Source* source, double* out)
{
    if (source->pending)
    {
        void* task = source->task;
        Scratch scratch;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor((Variant*)&scratch, 0x466, (uint8_t*)task);
        Scaleform_GFx_AS3_VM_ThrowRangeError((uint8_t*)task, (Object*)result);
        RefNode* node = scratch.node;
        if (--node->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)node);
    }

    if (!source->pending)
    {
        if ((uint32_t)source->count <= 0)
            return;
        uint64_t count = source->count;
        double last = source->values[count - 1];
        Scaleform_ArrayDataDH_Resize_double((PtrArray*)&source->values, count - 1);
        *out = last;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_Pop_double

// @f4 0x1422b21b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:588
namespace ns_Scaleform_GFx_AS3_VectorBase_Pop_Value {
struct RefCounted;

struct Value
{
    int32_t bits;
    uint64_t value;
    uint64_t extra;

    inline void Release();
};

struct Owner
{
    uint8_t unk00[8];
    uint8_t flag;
    uint8_t unk09[7];
    uint8_t* resource;
    uint8_t unk18[8];
    uint32_t count;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

Object* Scaleform_GFx_AS3_VM_Error_ctor(Value* out, uint32_t id, uint8_t* resource);
void Scaleform_GFx_AS3_VM_ThrowRangeError(uint8_t* resource, Object* buffer);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);
Value* Scaleform_ArrayBase_Pop_AS3(uint8_t* array, Value* out);
void Scaleform_GFx_AS3_Value_Assign_AS3_All(void* target, Value* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* variant);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* variant);

inline void Value::Release()
{
    int bitsCopy = bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
}

void Scaleform_GFx_AS3_VectorBase_Pop_Value(Owner* owner, void* target)
{
    Value variant;

    if (owner->flag != 0) {
        uint8_t* resource = owner->resource;
        Object* buffer = Scaleform_GFx_AS3_VM_Error_ctor(&variant, 0x466, resource);
        Scaleform_GFx_AS3_VM_ThrowRangeError(resource, buffer);
        Object* held = (Object*)variant.value;
        if (--held->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)held);
    }

    if (owner->flag == 0 && owner->count > 0) {
        Value* result = Scaleform_ArrayBase_Pop_AS3(owner->unk18, &variant);
        Scaleform_GFx_AS3_Value_Assign_AS3_All(target, result);
        variant.Release();
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Pop_Value

// @f4 0x1422b2260  Scaleform/kernel/sf_alg.h:408
namespace ns_Scaleform_Alg_QuickSortSafe_long {
// The index range the safe quick sorts take by value: 16 bytes, copied into a stack temporary.
struct SortRange
{
    int Begin;          // 0x00
    int End;            // 0x04
    int Extra0;         // 0x08
    int Extra1;         // 0x0c
};

// The array the sort runs on.
class SortArray
{
public:
    void*            Data;      // 0x00
    unsigned __int64 Size;      // 0x08
};

// The sliced sort behind the thunk (its address is its identity).
void Scaleform_Alg_QuickSortSlicedSafe_long(void* pArray, unsigned __int64 iBegin, unsigned __int64 iCount, SortRange range);

// src: PC_PDB_2019 0x1422b2260
void Scaleform_Alg_QuickSortSafe_long(SortArray& arr, SortRange less)
{
    Scaleform_Alg_QuickSortSlicedSafe_long(&arr, 0, arr.Size, less);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_long

// @f4 0x1422b2290  Scaleform/kernel/sf_alg.h:408
namespace ns_Scaleform_Alg_QuickSortSafe_VectorBase_CompareValuePtr {
// The index range the safe quick sorts take by value: 16 bytes, copied into a stack temporary.
struct SortRange
{
    int Begin;          // 0x00
    int End;            // 0x04
    int Extra0;         // 0x08
    int Extra1;         // 0x0c
};

// The array the sort runs on.
class SortArray
{
public:
    void*            Data;      // 0x00
    unsigned __int64 Size;      // 0x08
};

// The sliced sort behind the thunk (its address is its identity).
void Scaleform_Alg_QuickSortSlicedSafe_VectorBase_CompareValuePtr(void* pArray, unsigned __int64 iBegin, unsigned __int64 iCount, SortRange range);

// src: PC_PDB_2019 0x1422b2290
void Scaleform_Alg_QuickSortSafe_long(SortArray& arr, SortRange less)
{
    Scaleform_Alg_QuickSortSlicedSafe_VectorBase_CompareValuePtr(&arr, 0, arr.Size, less);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_VectorBase_CompareValuePtr

// @f4 0x1422b22c0  Scaleform/kernel/sf_alg.h:408
namespace ns_Scaleform_Alg_QuickSortSafe_double_VectorBase {
// The index range the safe quick sorts take by value: 16 bytes, copied into a stack temporary.
struct SortRange
{
    int Begin;          // 0x00
    int End;            // 0x04
    int Extra0;         // 0x08
    int Extra1;         // 0x0c
};

// The array the sort runs on.
class SortArray
{
public:
    void*            Data;      // 0x00
    unsigned __int64 Size;      // 0x08
};

// The sliced sort behind the thunk (its address is its identity).
void Scaleform_Alg_QuickSortSlicedSafe_double_VectorBase(void* pArray, unsigned __int64 iBegin, unsigned __int64 iCount, SortRange range);

// src: PC_PDB_2019 0x1422b22c0
void Scaleform_Alg_QuickSortSafe_double_VectorBase(SortArray& arr, SortRange less)
{
    Scaleform_Alg_QuickSortSlicedSafe_double_VectorBase(&arr, 0, arr.Size, less);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_double_VectorBase

// @f4 0x1422b22f0  Scaleform/kernel/sf_alg.h:408
namespace ns_Scaleform_Alg_QuickSortSafe_Ptr {
// src: PC_PDB_2019 0x1422b22f0

struct CompareValuePtr
{
    void* Vm;
    void* Func;
};

struct ArrayDH
{
    void* data;
    __int64 last;
};

bool Scaleform_Alg_QuickSortSlicedSafe_Ptr(ArrayDH& arr, __int64 first, __int64 last, CompareValuePtr less);

bool Scaleform_Alg_QuickSortSafe_Ptr(ArrayDH& arr, CompareValuePtr less)
{
    return Scaleform_Alg_QuickSortSlicedSafe_Ptr(arr, 0, arr.last, less);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_Ptr

// @f4 0x1422b2320  Scaleform/kernel/sf_alg.h:408
namespace ns_Scaleform_Alg_QuickSortSafe_Value_VectorBase {
// src: PC_PDB_2019 0x1422b2320

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct Value {};
struct VM {};

struct VectorBase {
    struct CompareValuePtr {
        VM& Vm;
        const Value& Func;
    };
};

} // namespace AS3

template <class T, int S, class P>
struct ArrayDH {
    void* data;
    size_t last;
};

} // namespace GFx

namespace Alg {

} // namespace Alg
} // namespace Scaleform

// Sorts the whole array with the given comparison object.
bool Scaleform_Alg_QuickSortSlicedSafe_Value_VectorBase(Scaleform::GFx::ArrayDH<const Scaleform::GFx::AS3::Value*, 2, int>& arr,
                   size_t first, size_t last,
                   Scaleform::GFx::AS3::VectorBase::CompareValuePtr less);

bool Scaleform_Alg_QuickSortSafe_Value_VectorBase(Scaleform::GFx::ArrayDH<const Scaleform::GFx::AS3::Value*, 2, int>& arr,
                   Scaleform::GFx::AS3::VectorBase::CompareValuePtr less)
{
    return Scaleform_Alg_QuickSortSlicedSafe_Value_VectorBase(arr, 0, arr.last, less);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_Value_VectorBase

// @f4 0x1422b2350  Scaleform/kernel/sf_alg.h:408
namespace ns_Scaleform_Alg_QuickSortSafe_CompareAsNumberInd {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_Alg_QuickSortSlicedSafe_CompareAsNumberInd(Object*, int, void*, int);

void Scaleform_Alg_QuickSortSafe_CompareAsNumberInd(Object* arr, unsigned char less, Tag)
{
    Scaleform_Alg_QuickSortSlicedSafe_CompareAsNumberInd(arr, 0, arr->m8, less);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_CompareAsNumberInd

// @f4 0x1422b2370  Scaleform/kernel/sf_alg.h:408
namespace ns_Scaleform_Alg_QuickSortSafe_CompareAsStringInd {
struct StackObj30
{
    unsigned short m0; // +0x0
    unsigned char m2; // +0x2
};

struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
    unsigned char m2; // +0x2
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void Scaleform_Alg_QuickSortSlicedSafe_CompareAsStringInd(Object2*, int, void*, void*);

void Scaleform_Alg_QuickSortSafe_CompareAsStringInd(Object2* apArg1, Object* less)
{
    StackObj30 tmp;
    void* value = apArg1->m8;
    tmp.m0 = less->m0;
    tmp.m2 = less->m2;
    Scaleform_Alg_QuickSortSlicedSafe_CompareAsStringInd(apArg1, 0, value, &tmp);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_CompareAsStringInd

// @f4 0x1422b3cc0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:638
namespace ns_Scaleform_GFx_AS3_VectorBase_long_Shift_long {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
struct ArrayDataDH
{
    T* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(size_t index) throw();
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, N>, Policy> >
{
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    template <class R>
    void Shift(R& result);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422b3cc0
template <class T>
template <class R>
void VectorBase<T>::Shift(R& result)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed && ValueA.Size)
    {
        result = ValueA.Data[0];
        ValueA.RemoveAt(0);
    }
}

template void VectorBase<long>::Shift<long>(long& result);

} } }
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_Shift_long

// @f4 0x1422b3d40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:638
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Shift_unsigned_long {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
struct ArrayDataDH
{
    T* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(size_t index) throw();
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, N>, Policy> >
{
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    template <class R>
    void Shift(R& result);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422b3cc0
template <class T>
template <class R>
void VectorBase<T>::Shift(R& result)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed && ValueA.Size)
    {
        result = ValueA.Data[0];
        ValueA.RemoveAt(0);
    }
}

// src: PC_PDB_2019 0x1422b3d40
template void VectorBase<unsigned long>::Shift<unsigned long>(unsigned long& result);

} } }
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Shift_unsigned_long

// @f4 0x1422b3dc0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:638
namespace ns_Scaleform_GFx_AS3_VectorBase_double_Shift_double {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
struct ArrayDataDH
{
    T* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class Data>
class ArrayBase : public Data
{
public:
    void RemoveAt(size_t index) throw();
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, N>, Policy> >
{
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    template <class R>
    void Shift(R& result);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422b3cc0
template <class T>
template <class R>
void VectorBase<T>::Shift(R& result)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed && ValueA.Size)
    {
        result = ValueA.Data[0];
        ValueA.RemoveAt(0);
    }
}

// src: PC_PDB_2019 0x1422b3dc0
template void VectorBase<double>::Shift<double>(double& result);

} } }
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_Shift_double

// @f4 0x1422b3e40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:638
namespace ns_Scaleform_GFx_AS3_VectorBase_Shift_Ptr {
struct Object;
struct Variant;

struct Counted {
    uint64_t unk00;
    uint8_t* data;
    uint64_t unk10;
    uint32_t refCount;
};

struct LocalObject {
    uint64_t unk00;
    uint8_t flag;
    uint8_t unk09[7];
    void* unk10;
    Counted** countedPtr;
    uint64_t unk20;
};

struct Local {
    uint64_t unk00;
    Counted* counted;
};
Object* Scaleform_GFx_AS3_VM_Error_ctor(Variant*,uint32_t,uint8_t*);
void Scaleform_GFx_AS3_VM_ThrowRangeError(uint8_t*,Object*);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);
void Scaleform_ArrayBase_RemoveAt_ASStringNode(Counted*** owner, uint32_t value);

void Scaleform_GFx_AS3_VectorBase_Shift_Ptr(LocalObject* object, Counted** holder)
{
    if (object->flag) {
        void* obj = object->unk10;
        Local local;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor((Variant*)&local, 0x466, (uint8_t*)obj);
        Scaleform_GFx_AS3_VM_ThrowRangeError((uint8_t*)obj, (Object*)result);
        Counted* counted = local.counted;
        if (--counted->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)counted);
    }

    if (!object->flag && object->unk20 != 0) {
        Counted* replacement = *object->countedPtr;
        if (replacement == 0)
            replacement = reinterpret_cast<Counted*>((*holder)->data + 0x68);
        ++replacement->refCount;
        Counted* previous = *holder;
        if (--previous->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)previous);
        *holder = replacement;
        Scaleform_ArrayBase_RemoveAt_ASStringNode(&object->countedPtr, 0);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Shift_Ptr

// @f4 0x1422b3f60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:798
namespace ns_Scaleform_GFx_AS3_VectorBase_Slice_Ptr {
extern void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable[];
extern void* Scaleform_GFx_AS3_VectorBase_vftable[];

namespace Scaleform {
namespace GFx { struct ASStringNode; }
template <class T> class Ptr { public: T* pObject; };
namespace GFx {
namespace AS3 {

class Value;
class VM;

class CheckResult {
public:
    bool Result;
    bool operator!() const throw() { return !Result; }
};

class Traits {
public:
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    char pad[0x80 - 1];
    struct ClassInfo {
        char pad[0x30];
        void* pOwner;
    }* pClass;
};
}

namespace Instances { namespace fl {
class Object {
public:
    char pad[0x40];
protected:
    explicit Object(InstanceTraits::Traits& t) throw();
public:
};
} }

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    void* Bonus;
    void* pValue;
    void* pad2;
    CheckResult Convert2Int32(long& result) const throw();
};

class ArrayBase {
public:
    void* vfptr;
    unsigned char Fixed;
    void* pClass;
};

template <class T>
class VectorBase : public ArrayBase {
public:
    template <class Obj>
    void Slice(Value& result, unsigned int argc, const Value* const argv, Obj& currObj) throw();

    T* pData;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* pOwner;
};

namespace Instances { namespace fl_vec {
class Vector_String : public fl::Object {
public:
    __forceinline Vector_String(InstanceTraits::Traits& t) throw() : fl::Object(t)
    {
        *(void**)this = Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable;
        InstanceTraits::Traits::ClassInfo* info = t.pClass;
        void* owner = info->pOwner;
        V.Fixed = 0;
        V.pClass = info;
        V.vfptr = Scaleform_GFx_AS3_VectorBase_vftable;
        V.pData = 0;
        V.Size = 0;
        V.Capacity = 0;
        (&V.pOwner)[0] = owner;
    }
    void PushBack(GFx::ASStringNode* v) throw();
    VectorBase<Ptr<GFx::ASStringNode> > V;
};
} }

} } }

using namespace Scaleform::GFx::AS3;

// Value::Pick bound by address; its member spelling is not resolvable by the checker.
void Scaleform_GFx_AS3_Value_Pick_Object(Value* self, Instances::fl::Object* obj) throw();

template <> template <>
// src: PC_PDB_2019 0x1422b3f60
void VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Slice<Instances::fl_vec::Vector_String>(Value& result, unsigned int argc, const Value* const argv,
                                                                Instances::fl_vec::Vector_String& currObj) throw()
{
    InstanceTraits::Traits* traits = *(InstanceTraits::Traits**)((char*)&currObj + 0x28);
    Instances::fl_vec::Vector_String* vec;
    void* mem = traits->Alloc();
    if (mem)
        vec = new (mem) Instances::fl_vec::Vector_String(*traits);
    else
        vec = 0;
    Scaleform_GFx_AS3_Value_Pick_Object(&result, vec);

    long startIndex = 0;
    long endIndex = 0xffffff;
    if (argc > 0) {
        if (!argv[0].Convert2Int32(startIndex))
            return;
    }
    if (argc > 1) {
        if (!argv[1].Convert2Int32(endIndex))
            return;
    }

    if (startIndex < 0)
        startIndex += (long)Size;
    startIndex = startIndex < 0 ? 0 : startIndex;
    if (endIndex < 0)
        endIndex += (long)Size;
    unsigned __int64 length = Size;
    if ((long)length < endIndex)
        endIndex = (long)length;

    for (long i = startIndex; i < endIndex; ++i)
        vec->PushBack(pData[i].pObject);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Slice_Ptr

// @f4 0x1422b40e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:798
namespace ns_Scaleform_GFx_AS3_VectorBase_Slice_double {
extern void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable[];
extern void* Scaleform_GFx_AS3_VectorBase_double_vftable[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class VM;

class CheckResult {
public:
    bool Result;
    bool operator!() const throw() { return !Result; }
};

class Traits {
public:
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    char pad[0x80 - 1];
    struct ClassInfo {
        char pad[0x30];
        void* pOwner;
    }* pClass;
};
}

namespace Instances { namespace fl {
class Object {
public:
    char pad[0x40];
protected:
    explicit Object(InstanceTraits::Traits& t) throw();
public:
};
} }

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    void* Bonus;
    void* pValue;
    void* pad2;
    CheckResult Convert2Int32(long& result) const throw();
};

class ArrayBase {
public:
    void* vfptr;
    unsigned char Fixed;
    void* pClass;
};

template <class T>
class VectorBase : public ArrayBase {
public:
    template <class Obj>
    void Slice(Value& result, unsigned int argc, const Value* const argv, Obj& currObj) throw();

    T* pData;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* pOwner;
};

namespace Instances { namespace fl_vec {
class Vector_double : public fl::Object {
public:
    __forceinline Vector_double(InstanceTraits::Traits& t) throw() : fl::Object(t)
    {
        *(void**)this = Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable;
        InstanceTraits::Traits::ClassInfo* info = t.pClass;
        void* owner = info->pOwner;
        V.Fixed = 0;
        V.pClass = info;
        V.vfptr = Scaleform_GFx_AS3_VectorBase_double_vftable;
        V.pData = 0;
        V.Size = 0;
        V.Capacity = 0;
        (&V.pOwner)[0] = owner;
    }
    void PushBack(double v) throw();
    VectorBase<double> V;
};
} }

} } }

using namespace Scaleform::GFx::AS3;

// Value::Pick bound by address; its member spelling is not resolvable by the checker.
void Scaleform_GFx_AS3_Value_Pick_Object(Value* self, Instances::fl::Object* obj) throw();

template <> template <>
// src: PC_PDB_2019 0x1422b40e0
void VectorBase<double>::Slice<Instances::fl_vec::Vector_double>(Value& result, unsigned int argc, const Value* const argv,
                                                                Instances::fl_vec::Vector_double& currObj) throw()
{
    InstanceTraits::Traits* traits = *(InstanceTraits::Traits**)((char*)&currObj + 0x28);
    Instances::fl_vec::Vector_double* vec;
    void* mem = traits->Alloc();
    if (mem)
        vec = new (mem) Instances::fl_vec::Vector_double(*traits);
    else
        vec = 0;
    Scaleform_GFx_AS3_Value_Pick_Object(&result, vec);

    long startIndex = 0;
    long endIndex = 0xffffff;
    if (argc > 0) {
        if (!argv[0].Convert2Int32(startIndex))
            return;
    }
    if (argc > 1) {
        if (!argv[1].Convert2Int32(endIndex))
            return;
    }

    if (startIndex < 0)
        startIndex += (long)Size;
    startIndex = startIndex < 0 ? 0 : startIndex;
    if (endIndex < 0)
        endIndex += (long)Size;
    unsigned __int64 length = Size;
    if ((long)length < endIndex)
        endIndex = (long)length;

    for (long i = startIndex; i < endIndex; ++i)
        vec->PushBack(pData[i]);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Slice_double

// @f4 0x1422b4250  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:798
namespace ns_Scaleform_GFx_AS3_VectorBase_Slice_long {
extern void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_vftable[];
extern void* Scaleform_GFx_AS3_VectorBase_long_vftable[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class VM;

class CheckResult {
public:
    bool Result;
    bool operator!() const throw() { return !Result; }
};

class Traits {
public:
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    char pad[0x80 - 1];
    struct ClassInfo {
        char pad[0x30];
        void* pOwner;
    }* pClass;
};
}

namespace Instances { namespace fl {
class Object {
public:
    char pad[0x40];
protected:
    explicit Object(InstanceTraits::Traits& t) throw();
public:
};
} }

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    void* Bonus;
    void* pValue;
    void* pad2;
    CheckResult Convert2Int32(long& result) const throw();
};

class ArrayBase {
public:
    void* vfptr;
    unsigned char Fixed;
    void* pClass;
};

template <class T>
class VectorBase : public ArrayBase {
public:
    template <class Obj>
    void Slice(Value& result, unsigned int argc, const Value* const argv, Obj& currObj) throw();

    T* pData;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* pOwner;
};

namespace Instances { namespace fl_vec {
class Vector_int : public fl::Object {
public:
    __forceinline Vector_int(InstanceTraits::Traits& t) throw() : fl::Object(t)
    {
        *(void**)this = Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_vftable;
        InstanceTraits::Traits::ClassInfo* info = t.pClass;
        void* owner = info->pOwner;
        V.Fixed = 0;
        V.pClass = info;
        V.vfptr = Scaleform_GFx_AS3_VectorBase_long_vftable;
        V.pData = 0;
        V.Size = 0;
        V.Capacity = 0;
        (&V.pOwner)[0] = owner;
    }
    void PushBack(long v) throw();
    VectorBase<long> V;
};
} }

} } }

using namespace Scaleform::GFx::AS3;

// Value::Pick bound by address; its member spelling is not resolvable by the checker.
void Scaleform_GFx_AS3_Value_Pick_Object(Value* self, Instances::fl::Object* obj) throw();

template <> template <>
// src: PC_PDB_2019 0x1422b4250
void VectorBase<long>::Slice<Instances::fl_vec::Vector_int>(Value& result, unsigned int argc, const Value* const argv,
                                                                Instances::fl_vec::Vector_int& currObj) throw()
{
    InstanceTraits::Traits* traits = *(InstanceTraits::Traits**)((char*)&currObj + 0x28);
    Instances::fl_vec::Vector_int* vec;
    void* mem = traits->Alloc();
    if (mem)
        vec = new (mem) Instances::fl_vec::Vector_int(*traits);
    else
        vec = 0;
    Scaleform_GFx_AS3_Value_Pick_Object(&result, vec);

    long startIndex = 0;
    long endIndex = 0xffffff;
    if (argc > 0) {
        if (!argv[0].Convert2Int32(startIndex))
            return;
    }
    if (argc > 1) {
        if (!argv[1].Convert2Int32(endIndex))
            return;
    }

    if (startIndex < 0)
        startIndex += (long)Size;
    startIndex = startIndex < 0 ? 0 : startIndex;
    if (endIndex < 0)
        endIndex += (long)Size;
    unsigned __int64 length = Size;
    if ((long)length < endIndex)
        endIndex = (long)length;

    for (long i = startIndex; i < endIndex; ++i)
        vec->PushBack(pData[i]);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Slice_long

// @f4 0x1422b4590  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:798
namespace ns_Scaleform_GFx_AS3_VectorBase_Slice_ulong {
extern void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable[];
extern void* Scaleform_GFx_AS3_VectorBase_unsigned_long_vftable[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
class VM;

class CheckResult {
public:
    bool Result;
    bool operator!() const throw() { return !Result; }
};

class Traits {
public:
    void* Alloc() const throw();
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    char pad[0x80 - 1];
    struct ClassInfo {
        char pad[0x30];
        void* pOwner;
    }* pClass;
};
}

namespace Instances { namespace fl {
class Object {
public:
    char pad[0x40];
protected:
    explicit Object(InstanceTraits::Traits& t) throw();
public:
};
} }

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    void* Bonus;
    void* pValue;
    void* pad2;
    CheckResult Convert2Int32(long& result) const throw();
};

class ArrayBase {
public:
    void* vfptr;
    unsigned char Fixed;
    void* pClass;
};

template <class T>
class VectorBase : public ArrayBase {
public:
    template <class Obj>
    void Slice(Value& result, unsigned int argc, const Value* const argv, Obj& currObj) throw();

    T* pData;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    void* pOwner;
};

namespace Instances { namespace fl_vec {
class Vector_uint : public fl::Object {
public:
    __forceinline Vector_uint(InstanceTraits::Traits& t) throw() : fl::Object(t)
    {
        *(void**)this = Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable;
        InstanceTraits::Traits::ClassInfo* info = t.pClass;
        void* owner = info->pOwner;
        V.Fixed = 0;
        V.pClass = info;
        V.vfptr = Scaleform_GFx_AS3_VectorBase_unsigned_long_vftable;
        V.pData = 0;
        V.Size = 0;
        V.Capacity = 0;
        (&V.pOwner)[0] = owner;
    }
    void PushBack(unsigned long v) throw();
    VectorBase<unsigned long> V;
};
} }

} } }

using namespace Scaleform::GFx::AS3;

// Value::Pick bound by address; its member spelling is not resolvable by the checker.
void Scaleform_GFx_AS3_Value_Pick_Object(Value* self, Instances::fl::Object* obj) throw();

template <> template <>
// src: PC_PDB_2019 0x1422b4590
void VectorBase<unsigned long>::Slice<Instances::fl_vec::Vector_uint>(Value& result, unsigned int argc, const Value* const argv,
                                                                Instances::fl_vec::Vector_uint& currObj) throw()
{
    InstanceTraits::Traits* traits = *(InstanceTraits::Traits**)((char*)&currObj + 0x28);
    Instances::fl_vec::Vector_uint* vec;
    void* mem = traits->Alloc();
    if (mem)
        vec = new (mem) Instances::fl_vec::Vector_uint(*traits);
    else
        vec = 0;
    Scaleform_GFx_AS3_Value_Pick_Object(&result, vec);

    long startIndex = 0;
    long endIndex = 0xffffff;
    if (argc > 0) {
        if (!argv[0].Convert2Int32(startIndex))
            return;
    }
    if (argc > 1) {
        if (!argv[1].Convert2Int32(endIndex))
            return;
    }

    if (startIndex < 0)
        startIndex += (long)Size;
    startIndex = startIndex < 0 ? 0 : startIndex;
    if (endIndex < 0)
        endIndex += (long)Size;
    unsigned __int64 length = Size;
    if ((long)length < endIndex)
        endIndex = (long)length;

    for (long i = startIndex; i < endIndex; ++i)
        vec->PushBack(pData[i]);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Slice_ulong

// @f4 0x1422b7f60  Scaleform/kernel/sf_alg.h:31
namespace ns_Scaleform_Alg_Swap_Scaleform_Ptr_Scaleform_GFx_ASStringNode {
struct Object;
struct Object2;
struct Object3;
struct ASStringNode;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    ASStringNode* m0; // +0x0
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_Alg_Swap_Scaleform_Ptr_Scaleform_GFx_ASStringNode(Object* a, Object3* b)
{
    if (a->m0 != 0)
    {
        ++a->m0->m18;
    }
    Object2* value4 = a->m0;
    if (b->m0 != 0)
    {
        void* value3 = a->m0;
        ++b->m0->m18;
        value4 = (Object2*)value3;
    }
    if (a->m0 != 0)
    {
        void* value5 = a->m0;
        if (--a->m0->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(value5);
        }
    }
    a->m0 = (Object2*)b->m0;
    if (value4 != 0)
    {
        ++value4->m18;
    }
    if (b->m0 != 0)
    {
        void* value7 = b->m0;
        if (--b->m0->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(value7);
        }
    }
    b->m0 = (ASStringNode*)value4;
    if (value4 != 0)
    {
        if (--value4->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(value4);
        }
    }
}
}   // namespace ns_Scaleform_Alg_Swap_Scaleform_Ptr_Scaleform_GFx_ASStringNode

// @f4 0x1422b7ff0  Scaleform/kernel/sf_alg.h:31
namespace ns_Scaleform_Alg_Swap_Scaleform_GFx_ASString {
struct LocalRefCounted;

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

void Scaleform_Alg_Swap_Scaleform_GFx_ASString(RefCounted** left, RefCounted** right)
{
    RefCounted* a = *left;

    ++a->refCount;

    RefCounted* b = *right;

    ++b->refCount;

    RefCounted* oldLeft = *left;
    if (--oldLeft->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)oldLeft);

    *left = b;

    ++a->refCount;

    RefCounted* oldRight = *right;
    if (--oldRight->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)oldRight);

    *right = a;

    if (--a->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)a);
}
}   // namespace ns_Scaleform_Alg_Swap_Scaleform_GFx_ASString

// @f4 0x1422b8ac0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_unsigned_long_ctor {
struct VM {
};

struct Value {
    unsigned long Flags;
    void* Bonus;
    unsigned long long value;
};

struct DefArgs1 {
    unsigned long _0;
};

struct UnboxArgV1_2b8ac0 {
    void* vm;
    void* result;
    unsigned int argc;
    unsigned int unk14;
    unsigned long a0;
    UnboxArgV1_2b8ac0(VM& vm_, Value& result_, unsigned int argc_, Value const* argv_, DefArgs1 const& da);
};


CheckResult Scaleform_GFx_AS3_Value_Convert2UInt32(Value const* self, CheckResult* result, unsigned long* out);

// src: PC_PDB_2019 0x1422b8ac0
UnboxArgV1_2b8ac0::UnboxArgV1_2b8ac0(VM& vm_, Value& result_, unsigned int argc_, Value const* argv, DefArgs1 const& da)
{
    vm = &vm_;
    result = &result_;
    argc = 0;
    a0 = da._0;
    if (argc_) {
        CheckResult check;
        Scaleform_GFx_AS3_Value_Convert2UInt32(argv, &check, &a0);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_unsigned_long_ctor

// @f4 0x1422b8b10  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_double_ctor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace Scaleform {
namespace GFx {
namespace AS3 {
class VM;

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    CheckResult Convert2Number(double& result) const;
};

template <class T>
struct DefArgs1
{
    T _0;
};

template <class R>
class UnboxArgV0
{
public:
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}
    VM& vm;
    Value& result;
    R r;
};


template <class R, class T1>
class UnboxArgV1 : public UnboxArgV0<R>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);
    T1 a0;
};

// src: PC_PDB_2019 0x1422b8b10
template <>
UnboxArgV1<long, double>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<double>& da)
    : UnboxArgV0<long>(vm, result), a0(da._0)
{
    if (argc != 0)
    {
        argv[0].Convert2Number(a0);
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_double_ctor

// @f4 0x1422b8c50  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_Scaleform_GFx_ASString_long_ctor {

namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2String_ASString(const void* apValue, void* apCheckResult, Scaleform::GFx::ASString* apString);

namespace Scaleform
{
namespace GFx
{
class StringManager;

class ASStringNode
{
public:
    void ReleaseNode();

    unsigned char m_pad_0000[8];            // +0x00
    StringManager* pManager;                // +0x08
    unsigned char m_pad_0010[8];            // +0x10
    int RefCount;                           // +0x18
};

class StringManager
{
public:
    unsigned char m_pad_0000[0x68];         // +0x00
    ASStringNode EmptyStringNode;           // +0x68
};

class ASString
{
public:
    ASString() : pNode(0) {}
    ASString(const ASString& arOther) : pNode(arOther.pNode)
    {
        ++pNode->RefCount;
    }

    ASStringNode* pNode;                    // +0x00
};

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
        long lValue;
        char m_bytes[16];
    };

    unsigned long Flags;                    // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct StoredArg
{
    typedef T Type;
};

template <class T>
struct StoredArg<const T&>
{
    typedef T Type;
};

template <class T>
struct DefArgs1
{
    typename StoredArg<T>::Type _0;         // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    typename StoredArg<U>::Type _1;         // +0x08
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

__forceinline void UnboxValue(const Value& arValue, ASString& arOut)
{
    const unsigned int type = arValue.Flags & 0x1f;
    if (((type >= 0xc && type <= 0xf) || type == 0xa) && arValue.value.pObject == 0)
    {
        ASStringNode* pEmpty = &arOut.pNode->pManager->EmptyStringNode;
        ++pEmpty->RefCount;
        ASStringNode* pOld = arOut.pNode;
        if (--pOld->RefCount == 0)
            pOld->ReleaseNode();
        arOut.pNode = pEmpty;
    }
    else
    {
        CheckResult check;
        Scaleform_GFx_AS3_Value_Convert2String_ASString(&arValue, &check, &arOut);
    }
}

template <class Leading>
class UnboxArgHeader
{
public:
    UnboxArgHeader(VM& vm, Value& result)
        : pVM(&vm), pResult(&result), m_leading(0)
    {
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    Leading m_leading;                      // +0x10
};

template <class Leading, class T1>
class UnboxArgV1 : public UnboxArgHeader<Leading>
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    A0 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    typedef typename StoredArg<T2>::Type A1;

    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue(argv[1], a1);
    }

    A1 a1;                                  // +0x20
};

template class UnboxArgV2<long, const ASString&, long>;
}
}
}

// src: PC_PDB_2019 0x1422b8c50
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_Scaleform_GFx_ASString_long_ctor

// @f4 0x1422b8d40  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_long_long_ctor {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct VM;
struct Object6;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    uint8_t pad14[0x4];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct VM
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj58
{
};

void Scaleform_GFx_AS3_Value_Convert2Int32(void*, void*, void*);

Object* Scaleform_GFx_AS3_UnboxArgV2_long_long_long_ctor(Object* apArg1, VM* vm, void* result, int apArg4, Object6* argv, Object2* da)
{
    StackObj58 tmp;
    apArg1->m8 = result;
    apArg1->m0 = vm;
    apArg1->m10 = 0;
    Object3* sub = (Object3*)&apArg1->m18;
    sub->m0 = da->m0;
    if (apArg4 != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2Int32(argv, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m20;
    sub2->m0 = da->m4;
    if (vm->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        Scaleform_GFx_AS3_Value_Convert2Int32(&argv->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_long_long_ctor

// @f4 0x1422b8dd0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_unsigned_long_long_ctor {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);
extern "C" void* Scaleform_GFx_AS3_Value_Convert2UInt32(const void* apValue, void* apCheckResult, unsigned long* apuiValue);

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
        unsigned long ulValue;
        int iValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

struct CheckResult
{
    bool Result;                            // +0x00
};

class VM
{
public:
    unsigned char m_pad_0000[0xa8];         // +0x00
    bool HandleException;                   // +0xa8
};

template <class T>
struct DefArgs1
{
    T _0;                                   // +0x00
};

template <class T, class U>
struct DefArgs2 : DefArgs1<T>
{
    U _1;                                   // +0x04
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
}

template <>
inline void UnboxValue<unsigned long>(const Value& arValue, unsigned long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2UInt32(&arValue, &check, &arOut);
}

template <class Leading>
struct LeadingStorage
{
    LeadingStorage(Leading aValue) : m_value(aValue) {}

    Leading m_value;                        // +0x00
    unsigned int m_pad;                     // +0x04
};

template <class Leading, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), m_leading(0), a0(da._0)
    {
        if (argc != 0)
            UnboxValue<T1>(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    LeadingStorage<Leading> m_leading;      // +0x10
    T1 a0;                                  // +0x18
};

template <class Leading, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<Leading, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da)
        : UnboxArgV1<Leading, T1>(vm, result, argc, argv, da), a1(da._1)
    {
        if (!vm.HandleException && argc > 1)
            UnboxValue<T2>(argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<long, unsigned long, long>;
}
}
}

// src: PC_PDB_2019 0x1422b8dd0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_unsigned_long_long_ctor

// @f4 0x1422b8e60  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_double_long_ctor {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
public:
    char pad00[0xa8];
    bool HandleException;       // 0xa8
};

class CheckResult { public: bool b; };

class Value
{
public:
    unsigned long Flags;
    char pad[0x1c];
    CheckResult Convert2Int32(long& v) const;
    CheckResult Convert2Number(double& v) const;
};

template <class T1> struct DefArgs1 { T1 _0; };
template <class T1, class T2> struct DefArgs2 : DefArgs1<T1> { T2 _1; };

template <class T0, class T1>
class UnboxArgV1
{
public:
    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : vm(v), result(r), r(), a0(da._0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }
    VM& vm;
    Value& result;
    T0 r;
    T1 a0;
};

template <class T0, class T1, class T2>
class UnboxArgV2 : public UnboxArgV1<T0, T1>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    T2 a1;
};

// src: PC_PDB_2019 0x1422b8e60
template <>
UnboxArgV2<long, double, long>::UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<double, long>& da)
    : UnboxArgV1<long, double>(vm, result, argc, argv, da), a1(da._1)
{
    if (!vm.HandleException && argc > 1)
        argv[1].Convert2Int32(a1);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_double_long_ctor

// @f4 0x1422b93e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector.cpp:148
// Base constructor of the object.
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_vftable;
    return object;
}

// @f4 0x1422b9410  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector.cpp:47
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_ctor {
struct Vector;

struct Vector
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_vec_Vector_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_vec_Vector_ctor(Vector* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_vec_Vector_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_ctor

// @f4 0x1422b9440  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:526
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String_ctor {
struct Vector_String;

struct Vector_String
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String_ctor(Vector_String* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String_ctor

// @f4 0x1422b9470  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:476
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_String_ctor {
struct Vector_String;

struct Vector_String
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_vec_Vector_String_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_vec_Vector_String_ctor(Vector_String* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_vec_Vector_String_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_String_ctor

// @f4 0x1422b94a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:455
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_vftable[];
extern void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void);

uint64_t * Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor();
  self[0xe] = self[0xe] | 1;
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_vftable);
  return self;
}

// @f4 0x1422b94d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:143
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_ctor {
struct Vector_String;
struct Traits;
struct VM;

struct Vector_String
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};

struct Traits
{
    uint8_t pad0[0x80];
    VM* m80;
};

struct VM
{
    uint8_t pad0[0x30];
    void* m30;
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_ctor(Vector_String* apArg1, Traits* t)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apArg1, t);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable;
    void* value = t->m80->m30;
    apArg1->m50 = t->m80;
    (&apArg1->m48)[0] = 0;
    apArg1->m40 = Scaleform_GFx_AS3_VectorBase_vftable;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->m68)[0] = 0;
    apArg1->m70 = value;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_ctor

// @f4 0x1422b9530  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:526
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_double_ctor {
struct Vector_double;

struct Vector_double
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_double_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_double_ctor(Vector_double* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_double_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_double_ctor

// @f4 0x1422b9560  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:476
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_double_ctor {
struct Vector_double;

struct Vector_double
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_vec_Vector_double_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_vec_Vector_double_ctor(Vector_double* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_vec_Vector_double_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_double_ctor

// @f4 0x1422b9590  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:455
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_vftable[];
extern void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void);

uint64_t * Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor();
  self[0xe] = self[0xe] | 1;
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_vftable);
  return self;
}

// @f4 0x1422b95c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:143
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_ctor {
struct Vector_double;
struct Traits;
struct VM;

struct Vector_double
{
    void* m0;
    uint8_t pad8[0x38];
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    void* m68;
    void* m70;
};

struct Traits
{
    uint8_t pad0[0x80];
    VM* m80;
};

struct VM
{
    uint8_t pad0[0x30];
    void* m30;
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_double_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_ctor(Vector_double* apArg1, Traits* t)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apArg1, t);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable;
    void* value = t->m80->m30;
    apArg1->m50 = t->m80;
    (&apArg1->m48)[0] = 0;
    apArg1->m40 = Scaleform_GFx_AS3_VectorBase_double_vftable;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    (&apArg1->m68)[0] = 0;
    apArg1->m70 = value;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_ctor

// @f4 0x1422b9620  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:526
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_int_ctor {
struct Vector_int;

struct Vector_int
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_int_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_int_ctor(Vector_int* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_int_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_int_ctor

// @f4 0x1422b9650  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:476
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_int_ctor {
struct Vector_int;

struct Vector_int
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_vec_Vector_int_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_vec_Vector_int_ctor(Vector_int* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_vec_Vector_int_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_int_ctor

// @f4 0x1422b9680  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:455
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_vftable[];
extern void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void);

uint64_t * Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor();
  self[0xe] = self[0xe] | 1;
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_vftable);
  return self;
}

// @f4 0x1422b96b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:143
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_ctor {
struct Vector_int;
struct Traits;
struct VM;

struct Vector_int
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
};

struct Traits
{
    uint8_t pad0[0x80];
    VM* m80; // +0x80
};

struct VM
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_long_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_ctor(Vector_int* apArg1, Traits* t)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apArg1, t);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_vftable;
    void* value = t->m80->m30;
    apArg1->m50 = t->m80;
    (&apArg1->m48)[0] = 0;
    apArg1->m40 = Scaleform_GFx_AS3_VectorBase_long_vftable;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m70)[0] = value;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_ctor

// @f4 0x1422b9710  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:558
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_ctor_ClassInfo {
struct ConstructedObject;

struct Vector_object
{
    const void* vtable;
    uint8_t unk08[0x70];
    int32_t typeId;
    uint8_t unk7c[0x54];
    void* unkd0;
};
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(ConstructedObject*);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_vftable;

Vector_object* Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_ctor(Vector_object* object)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor((ConstructedObject*)object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_vftable;
    object->unkd0 = 0;
    object->typeId = 0xb;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_ctor_ClassInfo

// @f4 0x1422b9750  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:584
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_ctor_ASString {
// Vector_object class traits: the AS3 class "Vector.<*>".

// ClassInfo of Vector.<*> passed to the base constructor.
extern const char Scaleform_GFx_AS3_fl_vec_Vector_objectCI[];
// Virtual function tables of the class traits and of the class object.
extern const void* const Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_vec_Vector_object_vftable[];
// URI of the namespace the instance traits live in.
extern const char* Scaleform_GFx_AS3_NS_Vector;

namespace Scaleform
{
	// Memory heap; only the allocation slot is used here.
	class MemoryHeap
	{
	public:
		virtual void Slot00() throw();
		virtual void Slot01() throw();
		virtual void Slot02() throw();
		virtual void Slot03() throw();
		virtual void Slot04() throw();
		virtual void Slot05() throw();
		virtual void Slot06() throw();
		virtual void Slot07() throw();
		virtual void Slot08() throw();
		virtual void Slot09() throw();
		virtual void* Alloc(unsigned __int64 size, const void* info) throw();
	};

	namespace GFx
	{
		class ASString;

		namespace AS3
		{
			class VM;

			namespace Instances
			{
				namespace fl
				{
					class Namespace;
				}
			}

			namespace InstanceTraits
			{
				class Traits;
			}

			// Garbage-collected, reference-counted object.
			class RefCountBaseGC
			{
			public:
				const void* const* vfptr;	// 00
				char pad08[0x18];
				mutable unsigned RefCount;	// 20

				void AddRef() const
				{
					RefCount = (RefCount + 1) & 0x8FBFFFFF;
				}
			};

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				void Init(T* p)
				{
					pObject = p;
					if (pObject)
						pObject->AddRef();
				}
			};

			// Freshly created object handed over without a reference count change.
			template <class T>
			class Pickable
			{
			public:
				T* pV;

				Pickable(T* p) : pV(p)
				{
				}

				T& operator*() const
				{
					return *pV;
				}
			};

			namespace ClassTraits
			{
				class Traits : public RefCountBaseGC
				{
				public:
					char pad28[0x78 - 0x28];
					int TraitsType;							// 78
					char pad7C[0xc8 - 0x7c];
					InstanceTraits::Traits* ITraits;		// C8

					// Scaleform::GFx::AS3::ClassTraits::Traits::SetInstanceTraits
					void SetInstanceTraits(InstanceTraits::Traits* itraits) throw();
				};

				namespace fl
				{
					class Object : public Traits
					{
					public:
						// Scaleform::GFx::AS3::ClassTraits::fl::Object::Object
						void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(VM& vm, const char* ci) throw();
					};
				}

				namespace fl_vec
				{
					class Vector_object : public fl::Object
					{
					public:
						SPtr<const Traits> EnclosedClassTraits;	// D0

						Vector_object(VM& vm, const ASString& n, const Traits& ect) throw();
					};
				}
			}

			class VM
			{
			public:
				char pad000[0x30];
				MemoryHeap* MHeap;							// 30
				char pad038[0x1d8 - 0x38];
				ClassTraits::Traits* TraitsObject;		// 1D8

				// Scaleform::GFx::AS3::VM::MakeInternedNamespace
				Pickable<Instances::fl::Namespace> MakeInternedNamespace(int kind, const char* uri) throw();
			};

			namespace InstanceTraits
			{
				namespace fl_vec
				{
					class Vector_object
					{
					public:
						// Scaleform::GFx::AS3::InstanceTraits::fl_vec::Vector_object::Vector_object
						Traits* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ctor(VM& vm, const ASString& n, Instances::fl::Namespace& ns, Traits* parent, bool isDynamic, bool isFinal) throw();
					};
				}
			}

			namespace Classes
			{
				namespace fl_vec
				{
					class Vector_object
					{
					public:
						const void* const* vfptr;	// 00

						// Scaleform::GFx::AS3::Class::Class
						void Scaleform_GFx_AS3_Class_ctor(ClassTraits::Traits& traits) throw();
					};
				}
			}
		}
	}
}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422b9750
ClassTraits::fl_vec::Vector_object::Vector_object(VM& vm, const ASString& n, const Traits& ect) throw()
{
	Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(vm, Scaleform_GFx_AS3_fl_vec_Vector_objectCI);
	vfptr = Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_vftable;
	EnclosedClassTraits.Init(&ect);
	TraitsType = 11;

	// Instance traits of Vector.<*>: dynamic and final, derived from Object.
	InstanceTraits::fl_vec::Vector_object* itraits = static_cast<InstanceTraits::fl_vec::Vector_object*>(vm.MHeap->Alloc(0xd8, 0));
	InstanceTraits::Traits* it;
	if (itraits)
	{
		InstanceTraits::Traits* parent = vm.TraitsObject->ITraits;
		it = itraits->Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ctor(vm, n, *vm.MakeInternedNamespace(::Scaleform::GFx::AS3::Abc::NS_Public, Scaleform_GFx_AS3_NS_Vector), parent, true, true);
	}
	else
	{
		it = 0;
	}
	SetInstanceTraits(it);

	// The class object registers itself with these traits.
	Classes::fl_vec::Vector_object* cls = static_cast<Classes::fl_vec::Vector_object*>(vm.MHeap->Alloc(0x50, 0));
	if (cls)
	{
		cls->Scaleform_GFx_AS3_Class_ctor(*this);
		cls->vfptr = Scaleform_GFx_AS3_Classes_fl_vec_Vector_object_vftable;
	}
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_ctor_ASString

// @f4 0x1422b9860  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:508
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_object_ctor {
struct Vector_object;

struct Vector_object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_vec_Vector_object_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_vec_Vector_object_ctor(Vector_object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_vec_Vector_object_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_object_ctor

// @f4 0x1422b9890  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:472
extern unsigned char Scaleform_GFx_AS3_fl_vec_Vector_objectCI[];
extern __int64 Scaleform_GFx_AS3_fl_vec_Vector_objectCI_InstanceMethod;
extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_RTraits_ctor(__int64, __int64, __int64, __int64, __int64, unsigned char, unsigned char);
void Scaleform_GFx_AS3_Traits_Add2VT_ClassInfo(__int64, __int64, __int64);
void Scaleform_GFx_AS3_Traits_AddSlot(__int64, __int64);

__int64 Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ctor(__int64 obj, __int64 value, __int64 value2, __int64 value3, __int64 value4, unsigned char flag, unsigned char flag2)
{
    __int64 value6;
    __int64 value8;
    Scaleform_GFx_AS3_InstanceTraits_RTraits_ctor(obj, value, value2, value3, value4, (unsigned char)(unsigned int)flag, (unsigned char)(unsigned int)flag2);
    *(__int64*)(obj + 0x70) |= (__int64)1;
    *(int*)(obj + 0x78) = 11;
    *(int*)(obj + 0x68) = 120;
    *(__int64*)obj = (__int64)Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_vftable;
    __int64 ptr = *(__int64*)Scaleform_GFx_AS3_fl_vec_Vector_objectCI;
    unsigned char flag3 = 0;
    unsigned int value5 = *(unsigned short*)(ptr + 0xc);
    if ((int)value5 > 0) {
        do {
            value6 = (unsigned int)flag3;
            Scaleform_GFx_AS3_Traits_AddSlot(obj, (value6 + (value6 << 1)) << 3);
            flag3 = (unsigned char)(flag3 + 1);
        } while ((int)(unsigned int)flag3 < (int)value5);
        ptr = *(__int64*)Scaleform_GFx_AS3_fl_vec_Vector_objectCI;
    }
    unsigned int value7 = *(unsigned short*)(ptr + 0xa);
    unsigned char flag4 = 0;
    if ((int)value7 > 0) {
        do {
            value8 = (unsigned int)flag4;
            Scaleform_GFx_AS3_Traits_Add2VT_ClassInfo(obj, (__int64)Scaleform_GFx_AS3_fl_vec_Vector_objectCI, ((value8 + (value8 << 1)) << 4) + Scaleform_GFx_AS3_fl_vec_Vector_objectCI_InstanceMethod);
            flag4 = (unsigned char)(flag4 + 1);
        } while ((int)(unsigned int)flag4 < (int)value7);
    }
    return obj;
}

// @f4 0x1422b9970  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:144
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_ctor {
struct Vector_object;
struct Traits;
struct VM;

struct Vector_object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
};

struct Traits
{
    uint8_t pad0[0x80];
    VM* m80; // +0x80
};

struct VM
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_vftable[];
extern unsigned char Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(void*, void*);

void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_ctor(Vector_object* apArg1, Traits* t)
{
    Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(apArg1, t);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable;
    void* value = t->m80->m30;
    apArg1->m50 = t->m80;
    (&apArg1->m48)[0] = 0;
    apArg1->m40 = Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_vftable;
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    (&apArg1->m70)[0] = value;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_ctor

// @f4 0x1422b99d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:526
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint_ctor {
struct Vector_uint;

struct Vector_uint
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint_vftable[];
void Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint_ctor(Vector_uint* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint_ctor

// @f4 0x1422b9a00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:476
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_uint_ctor {
struct Vector_uint;

struct Vector_uint
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_vec_Vector_uint_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_vec_Vector_uint_ctor(Vector_uint* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_vec_Vector_uint_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_uint_ctor

// @f4 0x1422b9a30  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:455
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_vftable[];
extern void Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(void);

uint64_t * Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor();
  self[0xe] = self[0xe] | 1;
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_vftable);
  return self;
}

// @f4 0x1422b9a60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:143
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_ctor {
extern const void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable[];
extern const void* Scaleform_GFx_AS3_VectorBase_unsigned_long_vftable[];

namespace Scaleform
{
    class MemoryHeap;

namespace GFx
{
namespace AS3
{
    class VM
    {
    public:
        const void* const* vtable;
        bool Initialized;
        bool InDestructor;
        bool LoadingAbcFile;
        void* StringManagerRef;
        void* GC;
        void* UI;
        int InInitializer;
        MemoryHeap* MHeap;

        MemoryHeap* GetMemoryHeap() const { return MHeap; }
    };

    class Traits
    {
    public:
        const void* const* vtable;
        uint8_t unk08[0x78];
        VM* pVM;

        VM& GetVM() const { return *pVM; }
    };

    namespace InstanceTraits
    {
        class Traits : public AS3::Traits
        {
        };
    }

    template <class T>
    class ArrayDH
    {
    public:
        T* Data;
        uint64_t Size;
        uint64_t Policy;
        MemoryHeap* pHeap;

        void Init(MemoryHeap* heap) { Data = 0; Size = 0; Policy = 0; MemoryHeap** slot = &pHeap; *slot = heap; }
    };

    template <class T>
    class VectorBase
    {
    public:
        const void* const* vtable;
        bool Fixed;
        VM& VMRef;
        ArrayDH<T> V;

        VectorBase(VM& vm, MemoryHeap* heap);
    };

    template <>
    inline VectorBase<unsigned long>::VectorBase(VM& vm, MemoryHeap* heap) : Fixed(false), VMRef(vm) { vtable = Scaleform_GFx_AS3_VectorBase_unsigned_long_vftable; V.Init(heap); }

namespace Instances
{
namespace fl
{
    class Object
    {
    public:
        const void* const* vtable;
        void* unk08;
        void* unk10;
        void* unk18;
        uint32_t RefCount;
        void* pTraits;
        void* unk30;
        void* unk38;

    protected:
        Object(InstanceTraits::Traits& t);
    };
}

namespace fl_vec
{
    // Object part with the instance vtable set right after the base constructor.
    class VectorObject : public fl::Object
    {
    protected:
        VectorObject(InstanceTraits::Traits& t, const void* const* table) : fl::Object(t) { vtable = table; }
    };

    class Vector_uint : public VectorObject
    {
    public:
        VectorBase<unsigned long> V;

    protected:
        Vector_uint(InstanceTraits::Traits& t);
    };

    // Builds an empty uint vector on the VM's heap.
    // src: PC_PDB_2019 0x1422b9a60
    Vector_uint::Vector_uint(InstanceTraits::Traits& t) : VectorObject(t, Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable), V(t.GetVM(), t.GetVM().GetMemoryHeap())
    {
    }
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_ctor

// @f4 0x1422b9bd0
namespace ns_Scaleform_ArrayBase_dtor_ASStringNode {
struct RefCounted
{
    uint8_t unk00[0x18];
    int32_t refCount;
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
    virtual void unk60(void* owner);
};

struct ListOwner
{
    RefCounted** data;
    uint64_t count;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted* item);

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_dtor_ASStringNode(ListOwner* owner)
{
    uint64_t remaining = owner->count;
    RefCounted** cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        RefCounted* item = *cursor;
        if (item != 0)
        {
            if (--item->refCount == 0)
                Scaleform_GFx_ASStringNode_ReleaseNode(item);
        }
        --cursor;
        --remaining;
    }
    Scaleform_Memory_pGlobalHeap->unk60(owner->data);
}
}   // namespace ns_Scaleform_ArrayBase_dtor_ASStringNode

// @f4 0x1422b9d50
namespace ns_Scaleform_ArrayDH_dtor_ASStringNode {
struct Object;
struct Object2;
struct Object3;
struct MemoryHeap;

struct Object
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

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
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_ArrayDH_dtor_ASStringNode(Object* apArg1)
{
    unsigned __int64 value = apArg1->m8;
    void* value3 = (uint8_t*)apArg1->m0 + (apArg1->m8 - 1) * 8;
    Object2* cur = (Object2*)value3;
    unsigned __int64 cur2 = value;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            void* value6 = cur->m0;
            if (--cur->m0->m18 == 0)
            {
                Scaleform_GFx_ASStringNode_ReleaseNode(value6);
            }
        }
        cur = (Object2*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(apArg1->m0);
}
}   // namespace ns_Scaleform_ArrayDH_dtor_ASStringNode

// @f4 0x1422b9ec0  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Pair_ulong {
struct Manager;

struct ASStringNode
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct Item16
{
    ASStringNode* object;
    uint64_t unk08;
};

struct ItemListOwner
{
    Item16* data;
    uint64_t count;
};

struct MemoryHeap
{
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* data);
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_Pair_ulong(ItemListOwner* owner)
{
    uint64_t remaining = owner->count;
    Item16* cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        ASStringNode* object = cursor->object;
        if (--object->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted*>(object));
        --cursor;
        --remaining;
    }
    (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(owner->data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Pair_ulong

// @f4 0x1422b9f30  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_ASStringNode_AllocatorDH {
struct Manager;
struct RefCounted;

struct LocalRefCounted
{
    uint8_t unk00[0x18];
    int32_t refCount;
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
    virtual void unk60(void* owner);
};

struct ListOwner
{
    LocalRefCounted** data;
    uint64_t count;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_ASStringNode_AllocatorDH(ListOwner* owner)
{
    uint64_t remaining = owner->count;
    LocalRefCounted** cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        LocalRefCounted* item = *cursor;
        if (item != 0)
        {
            if (--item->refCount == 0)
                Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted*>(item));
        }
        --cursor;
        --remaining;
    }
    (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(owner->data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_ASStringNode_AllocatorDH

// @f4 0x1422ba0b0
namespace ns_Scaleform_ArrayDataDH_dtor_ASStringNode {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

namespace Scaleform {
class MemoryHeap
{
public:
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
    virtual void Free(void* p);
};
}

// Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace GFx {
struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }
    uint8_t pad0[0x18];
    int RefCount;
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

template <class T, int SID>
struct AllocatorDH
{
    static void DestructArray(T* p, unsigned __int64 count)
    {
        p += count - 1;
        for (unsigned __int64 i = 0; i < count; ++i, --p)
        {
            p->~T();
        }
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH
{
    ~ArrayDataDH();
    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
    MemoryHeap* pHeap;
};

typedef Ptr<GFx::ASStringNode> ASStringNodePtr;

// src: PC_PDB_2019 0x1422ba0b0
template <>
ArrayDataDH<ASStringNodePtr, AllocatorDH<ASStringNodePtr, 2>, ArrayDefaultPolicy>::~ArrayDataDH()
{
    AllocatorDH<ASStringNodePtr, 2>::DestructArray(Data, Size);
    AllocatorDH<ASStringNodePtr, 2>::Free(Data);
}
}
}   // namespace ns_Scaleform_ArrayDataDH_dtor_ASStringNode

// @f4 0x1422ba190  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Vector_String {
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Vector_String

// @f4 0x1422ba230  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Vector_double {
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Vector_double

// @f4 0x1422ba2d0  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Vector_int {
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Vector_int

// @f4 0x1422ba370  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Vector_object {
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_dtor_Vector_object

// @f4 0x1422ba410
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_Scaleform_GFx_ASString_dtor {
// src: PC_PDB_2019 0x1422ba410
namespace Scaleform { namespace GFx { namespace AS3 {

}

class ASStringNode
{
public:
    void ReleaseNode() throw();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    char pad[0x18];
    int RefCount;
};

class ASString
{
public:
    ASStringNode* pNode;
    ~ASString() { pNode->Release(); }
};

namespace AS3 {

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

// UnboxArgV1<long, const ASString&> keeps the argument as an ASString (the real name is not used: it needs the
// template's argument-cleaning machinery).
struct LocalUnboxArgV1 : Scaleform::GFx::AS3::UnboxArgV0<long>
{
    Scaleform::GFx::ASString a0;
};

void Scaleform_GFx_AS3_UnboxArgV1_long_Scaleform_GFx_ASString_dtor(LocalUnboxArgV1* p)
{
    p->~LocalUnboxArgV1();
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_Scaleform_GFx_ASString_dtor

// @f4 0x1422ba460
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_unsigned_long_dtor {
// src: PC_PDB_2019 0x1422ba460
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

template <> Scaleform::GFx::AS3::UnboxArgV1<long,double>::~UnboxArgV1()
{
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_unsigned_long_dtor

// @f4 0x1422ba4a0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_double_dtor {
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
    void Scaleform_GFx_AS3_UnboxArgV1_long_double_dtor();
};
void UnboxArgV0long::Scaleform_GFx_AS3_UnboxArgV1_long_double_dtor()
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_double_dtor

// @f4 0x1422ba4e0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Vector_String {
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Vector_String

// @f4 0x1422ba580
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Vector_double {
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Vector_double

// @f4 0x1422ba620
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Vector_int {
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Vector_int

// @f4 0x1422ba6c0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_vec_Vector_object_Value {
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_vec_Vector_object_Value

// @f4 0x1422ba760
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_vec_Vector_uint_Value {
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_vec_Vector_uint_Value

// @f4 0x1422ba800
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_Scaleform_GFx_ASString_long_dtor {
namespace Scaleform { namespace GFx {
struct ASStringNode
{
    char unk00[0x18];
    unsigned int RefCount;
    void ReleaseNode();
};
namespace AS3 {
struct VM { char unk00[0xa8]; bool bHandleException; };
struct VUnion { int VInt; int u4; long long u8; };
struct Value
{
    unsigned int Flags;
    unsigned int unk04;
    unsigned long long unk08;
    VUnion value;
};
struct UnboxArgV2
{
    VM* vm;
    Value* pResult;
    int Result;
    ASStringNode* pArg;
    void Scaleform_GFx_AS3_UnboxArgV2_long_Scaleform_GFx_ASString_long_dtor();
};
// src: PC_PDB_2019 0x1422ba800
void UnboxArgV2::Scaleform_GFx_AS3_UnboxArgV2_long_Scaleform_GFx_ASString_long_dtor()
{
    ASStringNode* n = pArg;
    if (--n->RefCount == 0)
        n->ReleaseNode();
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_Scaleform_GFx_ASString_long_dtor

// @f4 0x1422ba850
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_long_long_dtor {
// src: PC_PDB_2019 0x1422ba850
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

// The real name ~UnboxArgV2<long,unsigned long,long> already belongs to 0x1422ba890 (an identical copy).
void Scaleform_GFx_AS3_UnboxArgV2_long_long_long_dtor(Scaleform::GFx::AS3::UnboxArgV2<long, unsigned long, long>* p)
{
    p->~UnboxArgV2();
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_long_long_dtor

// @f4 0x1422ba890
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_unsigned_long_long_dtor {
namespace Scaleform { namespace GFx { namespace AS3 {

struct VM
{
    char pad00[0xa8];
    bool HandleException;           // 0xa8
};

union V1U
{
    int32_t VInt;
    uint32_t VUInt;
    double VNumber;
    void* VObj;
};

union V2U
{
    void* VObj;
};

struct VStruct
{
    VStruct() {}
    VStruct(int32_t v) { _1.VInt = v; }
    V1U _1;
    V2U _2;
};

struct Value
{
    enum KindType { kInt = 2 };
    enum { kKindMask = 0x1F };
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(int32_t v)
    {
        SetKind(kInt);
        value = VStruct(v);
    }

    uint32_t Flags;                 // 0x00
    uint32_t pad04;
    void* Bonus;                    // 0x08
    VStruct value;                  // 0x10
};

template <class T>
class UnboxArgV0
{
public:
    ~UnboxArgV0() throw()
    {
        if (!Vm.HandleException)
        {
            Value& result = Result;
            result.AssignUnsafe(r);
        }
    }

    VM& Vm;
    Value& Result;
    T r;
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
    ~UnboxArgV2() throw();
    A1 a1;
};

// src: PC_PDB_2019 0x1422ba890
template <>
UnboxArgV2<long, unsigned long, long>::~UnboxArgV2() throw()
{
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_unsigned_long_long_dtor

// @f4 0x1422ba8d0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_double_long_dtor {
// src: PC_PDB_2019 0x1422ba8d0
// Scaleform AS3 UnboxArgV2<long, double, long>'s destructor: unless the VM is handling an exception, stores the returned long into
// the result value (kind set, the value union copied whole from a temporary).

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

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV0<R>
{
    ~UnboxArgV2();

    A0 a0;
    A1 a1;
};

template <>
UnboxArgV2<long, double, long>::~UnboxArgV2()
{
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_double_long_dtor

// @f4 0x1422ba960
namespace ns_Scaleform_GFx_AS3_VectorBase_long_dtor {
struct MemoryHeap;
struct Object2;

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

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];

void* Scaleform_GFx_AS3_VectorBase_long_dtor(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m18);
    apArg1->m0 = Scaleform_GFx_AS3_ArrayBase_vftable;
    return Scaleform_GFx_AS3_ArrayBase_vftable;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_dtor

// @f4 0x1422ba990
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_dtor {
struct MemoryHeap;
struct Object2;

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

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];

void* Scaleform_GFx_AS3_VectorBase_unsigned_long_dtor(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m18);
    apArg1->m0 = Scaleform_GFx_AS3_ArrayBase_vftable;
    return Scaleform_GFx_AS3_ArrayBase_vftable;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_dtor

// @f4 0x1422ba9c0
namespace ns_Scaleform_GFx_AS3_VectorBase_double_dtor {
struct MemoryHeap;
struct Object2;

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

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];

void* Scaleform_GFx_AS3_VectorBase_double_dtor(Object2* apArg1)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m18);
    apArg1->m0 = Scaleform_GFx_AS3_ArrayBase_vftable;
    return Scaleform_GFx_AS3_ArrayBase_vftable;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_dtor

// @f4 0x1422ba9f0
namespace ns_Scaleform_GFx_AS3_VectorBase_dtor {
struct Manager;
struct RefCounted;

struct ScrapItemRefCounted
{
    uint8_t unk00[0x18];
    int32_t refCount;
};

struct MemoryHeap
{
    virtual void unk00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void unk48();
    virtual void unk50();
    virtual void Realloc();
    virtual void Free(void* data);
};

struct ScrapListOwner
{
    void** vtable;
    uint8_t CreateArena[0x10];
    ScrapItemRefCounted** data;
    uint64_t count;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

extern Manager* Scaleform_Memory_pGlobalHeap;
extern void* Scaleform_GFx_AS3_ArrayBase_vftable;

void Scaleform_GFx_AS3_VectorBase_dtor(ScrapListOwner* owner)
{
    uint64_t remaining = owner->count;
    ScrapItemRefCounted** cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        ScrapItemRefCounted* item = *cursor;
        if (item != 0 && --item->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted*>(item));
        --cursor;
        --remaining;
    }
    (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(owner->data);
    owner->vtable = &Scaleform_GFx_AS3_ArrayBase_vftable;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_dtor

// @f4 0x1422baa60
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];
void Scaleform_ArrayDataBase_dtor_Value_AllocatorDH(void*);

void* Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_dtor(Object* apArg1)
{
    Scaleform_ArrayDataBase_dtor_Value_AllocatorDH(&apArg1->m18);
    apArg1->m0 = Scaleform_GFx_AS3_ArrayBase_vftable;
    return Scaleform_GFx_AS3_ArrayBase_vftable;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_dtor

// @f4 0x1422babe0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_dtor

// @f4 0x1422bac50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String_dtor

// @f4 0x1422bacd0
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_dtor {
struct Vector_String;

struct Vector_String
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void Scaleform_GFx_AS3_Instance_dtor(void*);
void Scaleform_GFx_AS3_VectorBase_dtor(void*);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_dtor(Vector_String* apArg1)
{
    Scaleform_GFx_AS3_VectorBase_dtor(&apArg1->m40);
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_dtor

// @f4 0x1422bacf0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_double_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_double_dtor

// @f4 0x1422bad70
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_dtor {
struct MemoryHeap;
struct Vector_double;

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

struct Vector_double
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];
void Scaleform_GFx_AS3_Instance_dtor(void*);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_dtor(Vector_double* apArg1)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m58);
    apArg1->m40 = Scaleform_GFx_AS3_ArrayBase_vftable;
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_dtor

// @f4 0x1422bae30
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_dtor {
struct MemoryHeap;
struct Vector_int;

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

struct Vector_int
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];
void Scaleform_GFx_AS3_Instance_dtor(void*);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_dtor(Vector_int* apArg1)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m58);
    apArg1->m40 = Scaleform_GFx_AS3_ArrayBase_vftable;
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_dtor

// @f4 0x1422bae70
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_dtor {
// src: PC_PDB_2019 0x1422bae70

extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void Scaleform_GFx_AS3_Traits_dtor(void* self);

struct Traits {
    uint8_t pad[0xc8];
    void* fieldC8;
    void* fieldD0;
    ~Traits();
};

inline void ReleaseSlot(void** slot) {
    void* p = *slot;
    if (!p) return;
    if ((uintptr_t)p & 1) {
        *slot = (void*)((uintptr_t)p - 1);
        return;
    }
    uint32_t r = *(uint32_t*)((uint8_t*)p + 0x20);
    if (r & 0x3fffff) {
        --r;
        *(uint32_t*)((uint8_t*)p + 0x20) = r;
        Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
    }
}

Traits::~Traits() {
    ReleaseSlot(&fieldD0);
    ReleaseSlot(&fieldC8);
    Scaleform_GFx_AS3_Traits_dtor(this);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_dtor

// @f4 0x1422baf20
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_dtor {
struct Vector_object;

struct Vector_object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    unsigned char m58; // +0x58
};

extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];
void Scaleform_ArrayDataBase_dtor_Value_AllocatorDH(void*);
void Scaleform_GFx_AS3_Instance_dtor(void*);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_dtor(Vector_object* apArg1)
{
    Scaleform_ArrayDataBase_dtor_Value_AllocatorDH(&apArg1->m58);
    apArg1->m40 = Scaleform_GFx_AS3_ArrayBase_vftable;
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_dtor

// @f4 0x1422baf50
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint_dtor

// @f4 0x1422bafd0
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_dtor {
struct MemoryHeap;
struct Vector_uint;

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

struct Vector_uint
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];
void Scaleform_GFx_AS3_Instance_dtor(void*);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_dtor(Vector_uint* apArg1)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m58);
    apArg1->m40 = Scaleform_GFx_AS3_ArrayBase_vftable;
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_dtor

// @f4 0x1422bb010  Scaleform/kernel/sf_array.h:548
namespace ns_Scaleform_ArrayBase_operator_assign_long {
struct IntArray {
    uint32_t* data;
    uint64_t size;
};

void Scaleform_ArrayDataDH_Resize_long(IntArray* dest, uint64_t count);

IntArray* Scaleform_ArrayBase_operator_assign_long(IntArray* dest, IntArray* a)
{
    Scaleform_ArrayDataDH_Resize_long(dest, a->size);

    for (uint64_t i = 0; i < dest->size; ++i) {
        dest->data[i] = a->data[i];
    }

    return dest;
}
}   // namespace ns_Scaleform_ArrayBase_operator_assign_long

// @f4 0x1422bb060  Scaleform/kernel/sf_array.h:548
namespace ns_Scaleform_ArrayBase_operator_assign_ArrayDataDH_ulong {
struct IntArray {
    uint32_t* data;
    uint64_t size;
};

void Scaleform_ArrayDataDH_Resize_ulong(IntArray* dest, uint64_t count);

IntArray* Scaleform_ArrayBase_operator_assign_ulong(IntArray* dest, IntArray* a)
{
    Scaleform_ArrayDataDH_Resize_ulong(dest, a->size);

    for (uint64_t i = 0; i < dest->size; ++i) {
        dest->data[i] = a->data[i];
    }

    return dest;
}
}   // namespace ns_Scaleform_ArrayBase_operator_assign_ArrayDataDH_ulong

// @f4 0x1422bb0b0  Scaleform/kernel/sf_array.h:548
namespace ns_Scaleform_ArrayBase_operator_assign_double {
struct PtrArray {
    void** data;
    uint64_t count;
};

void Scaleform_ArrayDataDH_Resize_double(PtrArray* dest, uint64_t count);

PtrArray* Scaleform_ArrayBase_operator_assign_double(PtrArray* dest, PtrArray* a)
{
    Scaleform_ArrayDataDH_Resize_double(dest, a->count);

    for (uint64_t i = 0; i < dest->count; ++i)
        dest->data[i] = a->data[i];

    return dest;
}
}   // namespace ns_Scaleform_ArrayBase_operator_assign_double

// @f4 0x1422bb100  Scaleform/kernel/sf_array.h:548
namespace ns_Scaleform_ArrayBase_operator_assign_Ptr {
namespace Scaleform {

struct ArrayDefaultPolicy { uint64_t Capacity; };
template<class T, int N> struct AllocatorDH { void* pHeap; };

namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }

    char pad00[0x18];
    int32_t RefCount;           // 0x18
    uint32_t HashFlags;         // 0x1c
};

}

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    C* pObject;
};

template<class T, class A, class P>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize);
    T* Data;
    unsigned __int64 Size;
    P Policy;
    A Alloc;
};

template<class T, class A, class P>
struct ArrayDataDH : ArrayDataBase<T, A, P>
{
};

template<class D>
class ArrayBase
{
public:
    const ArrayBase<D>& operator=(const ArrayBase<D>& a);
    D Data;
};

typedef Ptr<GFx::ASStringNode> StringPtr;
typedef ArrayBase<ArrayDataDH<StringPtr, AllocatorDH<StringPtr, 2>, ArrayDefaultPolicy> > StringArray;

// src: PC_PDB_2019 0x1422bb100
template <>
const StringArray& StringArray::operator=(const StringArray& a)
{
    unsigned __int64 oldSize = Data.Size;
    unsigned __int64 newSize = a.Data.Size;
    Data.ResizeNoConstruct(Data.Alloc.pHeap, newSize);
    if (newSize > oldSize)
    {
        StringPtr* p = Data.Data + oldSize;
        for (unsigned __int64 n = newSize - oldSize; n != 0; --n, ++p)
            new (p) StringPtr();
    }
    for (unsigned __int64 i = 0; i < Data.Size; ++i)
        Data.Data[i] = a.Data.Data[i];
    return *this;
}

}
}   // namespace ns_Scaleform_ArrayBase_operator_assign_Ptr

// @f4 0x1422bb1c0  Scaleform/kernel/sf_array.h:923
namespace ns_Scaleform_ArrayDH_long_2_Scaleform_ArrayDefaultPolicy_operator_assign {
struct IntArray;

struct LocalIntArray {
    uint32_t* data;
    uint64_t size;
};
void Scaleform_ArrayDataDH_Resize_long(IntArray*,uint64_t);

LocalIntArray* Scaleform_ArrayDH_long_2_Scaleform_ArrayDefaultPolicy_operator_assign(LocalIntArray* dest, LocalIntArray* a)
{
    Scaleform_ArrayDataDH_Resize_long((IntArray*)dest, a->size);

    for (uint64_t i = 0; i < dest->size; ++i) {
        dest->data[i] = a->data[i];
    }

    return dest;
}
}   // namespace ns_Scaleform_ArrayDH_long_2_Scaleform_ArrayDefaultPolicy_operator_assign

// @f4 0x1422bb210  Scaleform/kernel/sf_array.h:923
namespace ns_Scaleform_ArrayDH_operator_assign_ulong {
struct IntArray;

struct LocalIntArray {
    uint32_t* data;
    uint64_t size;
};
void Scaleform_ArrayDataDH_Resize_ulong(IntArray*,uint64_t);

LocalIntArray* Scaleform_ArrayDH_operator_assign_ulong(LocalIntArray* dest, LocalIntArray* a)
{
    Scaleform_ArrayDataDH_Resize_ulong((IntArray*)dest, a->size);

    for (uint64_t i = 0; i < dest->size; ++i) {
        dest->data[i] = a->data[i];
    }

    return dest;
}
}   // namespace ns_Scaleform_ArrayDH_operator_assign_ulong

// @f4 0x1422bb260  Scaleform/kernel/sf_array.h:923
namespace ns_Scaleform_ArrayDH_double_2_Scaleform_ArrayDefaultPolicy_operator_assign {
struct PtrArray;

struct LocalPtrArray {
    void** data;
    uint64_t count;
};
void Scaleform_ArrayDataDH_Resize_double(PtrArray*,uint64_t);

LocalPtrArray* Scaleform_ArrayDH_double_2_Scaleform_ArrayDefaultPolicy_operator_assign(LocalPtrArray* dest, LocalPtrArray* a)
{
    Scaleform_ArrayDataDH_Resize_double((PtrArray*)dest, a->count);

    for (uint64_t i = 0; i < dest->count; ++i)
        dest->data[i] = a->data[i];

    return dest;
}
}   // namespace ns_Scaleform_ArrayDH_double_2_Scaleform_ArrayDefaultPolicy_operator_assign

// @f4 0x1422bb2b0  Scaleform/kernel/sf_array.h:923
void Scaleform_ArrayBase_operator_assign_Ptr(void*);

void* Scaleform_ArrayDH_operator_assign_Ptr(void* apArg1)
{
    Scaleform_ArrayBase_operator_assign_Ptr(apArg1);
    return apArg1;
}

// @f4 0x1422bb2e0  Scaleform/gfx/as3/abc/as3_abc_type.h:201
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Vector_String {
// src: PC_PDB_2019 0x1422bb2e0
// Scaleform AS3 SPtr<Vector_String>::operator=(Pickable): takes over the picked pointer, releasing the current one first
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
namespace fl_vec
{
class Vector_String : public Object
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
SPtr<Instances::fl_vec::Vector_String>& SPtr<Instances::fl_vec::Vector_String>::operator=(Pickable<Instances::fl_vec::Vector_String> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Vector_String

// @f4 0x1422bb340  Scaleform/gfx/as3/abc/as3_abc_type.h:201
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Vector_double {
// src: PC_PDB_2019 0x1422bb340
// Scaleform AS3 SPtr<Vector_double>::operator=(Pickable): takes over the picked pointer, releasing the current one first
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
namespace fl_vec
{
class Vector_double : public Object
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
SPtr<Instances::fl_vec::Vector_double>& SPtr<Instances::fl_vec::Vector_double>::operator=(Pickable<Instances::fl_vec::Vector_double> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Vector_double

// @f4 0x1422bb3a0  Scaleform/gfx/as3/abc/as3_abc_type.h:201
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Vector_int {
// src: PC_PDB_2019 0x1422bb3a0
// Scaleform AS3 SPtr<Vector_int>::operator=(Pickable): takes over the picked pointer, releasing the current one first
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
namespace fl_vec
{
class Vector_int : public Object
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
SPtr<Instances::fl_vec::Vector_int>& SPtr<Instances::fl_vec::Vector_int>::operator=(Pickable<Instances::fl_vec::Vector_int> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Vector_int

// @f4 0x1422bb410  Scaleform/gfx/as3/abc/as3_abc_type.h:201
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Vector_object {
// src: PC_PDB_2019 0x1422bb410
// Scaleform AS3 SPtr<Vector_object>::operator=(Pickable): takes over the picked pointer, releasing the current one first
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
namespace fl_vec
{
class Vector_object : public Object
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
SPtr<Instances::fl_vec::Vector_object>& SPtr<Instances::fl_vec::Vector_object>::operator=(Pickable<Instances::fl_vec::Vector_object> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Vector_object

// @f4 0x1422bb470  Scaleform/gfx/as3/abc/as3_abc_type.h:201
namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Vector_uint {
// src: PC_PDB_2019 0x1422bb470
// Scaleform AS3 SPtr<Vector_uint>::operator=(Pickable): takes over the picked pointer, releasing the current one first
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
namespace fl_vec
{
class Vector_uint : public Object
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
SPtr<Instances::fl_vec::Vector_uint>& SPtr<Instances::fl_vec::Vector_uint>::operator=(Pickable<Instances::fl_vec::Vector_uint> v)
{
    return Pick(v);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_operator_assign_Vector_uint

// @f4 0x1422bb690  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:106
int Scaleform_GFx_AS3_Impl_CompareAsStringInd_Compare();

bool Scaleform_GFx_AS3_Impl_CompareAsStringInd_operator_call()
{
    return (Scaleform_GFx_AS3_Impl_CompareAsStringInd_Compare() < 0);
}

// @f4 0x1422bb760  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:256
namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_operator_call_ulong {
// src: PC_PDB_2019 0x1422bb760

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            typedef unsigned char   UInt8;
            typedef unsigned int    UInt32;

            class VM;
            class Value;

            // Runs the script comparison function on two values; a negative result puts the first one ahead.
            int Scaleform_GFx_AS3_Impl_CompareFunct(VM& vm, const Value& func, const Value& a, const Value& b);

            // Gives the payload of a value back to what owns it.
            void Scaleform_GFx_AS3_Value_ReleaseInternal(Value& value);
            void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value& value);

            class Value
            {
            public:
                // The type tag of a value; every tag above Object holds a reference counted payload.
                enum ValueType
                {
                    VT_Undefined = 0,
                    VT_Null,
                    VT_Boolean,
                    VT_Int,
                    VT_UInt,
                    VT_Number,
                    VT_String,
                    VT_Namespace,
                    VT_Function,
                    VT_Object
                };

                // Side data of a value: the counter of a weak reference or the object of a strong one.
                struct Side
                {
                    uint64_t Bits;
                };

                // The payload of a value, 16 bytes wide whatever the active type.
                struct VU
                {
                    union
                    {
                        double      Number;
                        uint64_t    Bits;
                        int32_t     Int32;
                    };
                    uint64_t        Tail;
                };

                Value(int32_t number)
                {
                    Flags = VT_Int;
                    SideData.Bits = 0;
                    value.Int32 = number;
                }

                // Gives the payload back once the type word stops naming the object it held.
                void Release()
                {
                    if ((ValueType)(Flags & 0x1f) > VT_Object)
                    {
                        if (((UInt8)(Flags >> 9)) & 1)
                            Scaleform_GFx_AS3_Value_ReleaseWeakRef(*this);
                        else
                            Scaleform_GFx_AS3_Value_ReleaseInternal(*this);
                    }
                }

            public:
                UInt32          Flags;      // 00
                Side            SideData;   // 08
                VU              value;      // 10
            };

            template <class T>
            class VectorBase
            {
            public:
                // Orders two elements of the vector through the script comparison function.
                struct CompareValuePtr
                {
                    VM&          Vm;    // 00
                    const Value& Func;  // 08

                    bool operator()(const T* a, const T* b) const
                    {
                        Value vb(*b);
                        Value va(*a);
                        bool result = Scaleform_GFx_AS3_Impl_CompareFunct(Vm, Func, va, vb) < 0;
                        va.Release();
                        vb.Release();
                        return result;
                    }
                };
            };

            template class VectorBase<unsigned long>;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_operator_call_ulong

// @f4 0x1422bb810  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:256
namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_operator_call_double {
namespace Scaleform
{
    typedef unsigned char       UInt8;
    typedef unsigned int        UInt32;
    typedef unsigned __int64    UPInt;

    namespace GFx
    {
        namespace AS3
        {
            class VM;
            class Value;

            // Drops the reference a value of a reference-counted type holds.
            void Scaleform_GFx_AS3_Value_ReleaseInternal(Value& value);

            class Value
            {
            public:
                enum TypeCode
                {
                    Type_Number     = 4,
                    Type_Mask       = 0x1f,
                    Type_WeakRef    = 0x200
                };

                // The number and the word the VM keeps beside it.
                struct NumberBox
                {
                    double  Number;     // 10
                    UPInt   Tail;       // 18
                };

                UInt32      Flags;      // 00
                UInt32      Pad04;      // 04
                void*       Bonus;      // 08
                NumberBox   Box;        // 10

                explicit Value(double number) : Flags(Type_Number), Bonus(0)
                {
                    Box.Number = number;
                }

                void Release()
                {
                    int flags = (int)Flags;
                    if ((flags & Type_Mask) > 9)
                    {
                        if ((UInt8)((UInt32)flags >> 9) & 1)
                            ReleaseWeakRef();
                        else
                            Scaleform_GFx_AS3_Value_ReleaseInternal(*this);
                    }
                }

            private:
                void ReleaseWeakRef();
            };

            namespace Impl
            {
                // Orders a pair of values; a negative result means the first sorts before the second.
                int CompareFunct(VM& vm, const Value& func, const Value& first, const Value& second);
            }

            template <class T>
            class VectorBase
            {
            public:
                struct CompareValuePtr
                {
                    VM&             Vm;     // 00
                    const Value&    Func;   // 08

                    bool operator()(const T* a, const T* b) const;
                };
            };

            // src: PC_PDB_2019 0x1422bb810
            template <class T>
            bool VectorBase<T>::CompareValuePtr::operator()(const T* a, const T* b) const
            {
                Value vb(*b);
                Value va(*a);
                bool const negative = Impl::CompareFunct(Vm, Func, va, vb) < 0;
                va.Release();
                vb.Release();
                return negative;
            }

            template bool VectorBase<double>::CompareValuePtr::operator()(const double* a, const double* b) const;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_operator_call_double

// @f4 0x1422bb980  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:1045
namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_operator_call_Value {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

int Scaleform_GFx_AS3_Impl_CompareFunct(void*, void*, void*, void*);

bool Scaleform_GFx_AS3_VectorBase_CompareValuePtr_operator_call(Object* apArg1, void* a, void* b)
{
    return ((Scaleform_GFx_AS3_Impl_CompareFunct(apArg1->m0, apArg1->m8, a, b)) < 0);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_operator_call_Value

// @f4 0x1422bb9a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:137
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_operator_call_long {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat> struct AllocatorDH {};

template <class C1, class C2>
struct Pair
{
    C1 First;
    C2 Second;
    Pair(const C1& a, const C2& b) : First(a), Second(b) {}
};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, int N, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, N>, SizePolicy>
{
    void* pHeap;        // 0x18

    void PushBack(const T& val)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, oldSize + 1);
        T* slot = this->Data + this->Size - 1;
        if (slot)
            *slot = val;
    }
};

namespace GFx { namespace AS3 {

template <class T>
class VectorBase
{
public:
    struct ArrayFunc
    {
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };

    struct Value2NumberCollector : ArrayFunc
    {
        ArrayDH<Pair<double, unsigned long>, 2, ArrayDefaultPolicy>& Pairs;
        virtual void operator()(unsigned long ind, const T& v);
    };
};

// src: PC_PDB_2019 0x1422bb9a0
template <class T>
void VectorBase<T>::Value2NumberCollector::operator()(unsigned long ind, const T& v)
{
    Pairs.PushBack(Pair<double, unsigned long>((double)v, ind));
}

template class VectorBase<long>;
template void VectorBase<long>::Value2NumberCollector::operator()(unsigned long, const long&);

} } }
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_operator_call_long

// @f4 0x1422bba30  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:128
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_operator_call_AS3_Obj_Vec_All {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicyUnused {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    void* pHeap;   // 18
};
template <class C, class U>
struct Pair {
    Pair(const C& f, const U& s) : First(f), Second(s) {}
    C First;
    U Second;
};
namespace GFx { namespace AS3 {
template <class T>
class VectorBase {
public:
    class ArrayFunc {
    public:
        virtual ~ArrayFunc();
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };
    typedef ArrayDataDH<Pair<double, unsigned long>, AllocatorDH<Pair<double, unsigned long>, 2>, ArrayDefaultPolicy> CollArray;
    class Value2NumberCollector : public ArrayFunc {
    public:
        virtual void operator()(unsigned long ind, const T& v);
        CollArray& Coll;   // 08
    };
};
}}}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422bba30
template <>
void VectorBase<unsigned long>::Value2NumberCollector::operator()(unsigned long ind, const unsigned long& v) {
    Coll.PushBack(Pair<double, unsigned long>(v, ind));
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_operator_call_AS3_Obj_Vec_All

// @f4 0x1422bbac0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:119
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_operator_call_double {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicyUnused {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    T* Data;
    size_t Size;
    SizePolicy Policy;
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
    void* pHeap;   // 18
};
template <class C, class U>
struct Pair {
    Pair(const C& f, const U& s) : First(f), Second(s) {}
    C First;
    U Second;
};
namespace GFx { namespace AS3 {
template <class T>
class VectorBase {
public:
    class ArrayFunc {
    public:
        virtual ~ArrayFunc();
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };
    typedef ArrayDataDH<Pair<T, unsigned long>, AllocatorDH<Pair<T, unsigned long>, 2>, ArrayDefaultPolicy> CollArray;
    class Value2NumberCollector : public ArrayFunc {
    public:
        virtual void operator()(unsigned long ind, const T& v);
        CollArray& Coll;   // 08
    };
};
}}}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422bbac0
template <>
void VectorBase<double>::Value2NumberCollector::operator()(unsigned long ind, const double& v) {
    Coll.PushBack(Pair<double, unsigned long>(v, ind));
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_operator_call_double

// @f4 0x1422bbc40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:94
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_operator_call_Value {
// src: PC_PDB_2019 0x1422bbc40 (Scaleform/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

// src: Scaleform SDK (Pair)
template <class C1, class C2>
struct Pair {
    Pair(const C1& first, const C2& second) : First(first), Second(second) {}

    C1 First;
    C2 Second;
};

struct ArrayDefaultPolicy {
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

// src: Scaleform SDK (AllocatorDH)
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source)
    {
        ::new (p) T(source);
    }
};

// src: Scaleform SDK (ArrayDataBase)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

// src: Scaleform SDK (ArrayBase)
template <class ArrayData>
struct ArrayBase {
    template <class T>
    void PushBack(const T& val) { Data.PushBack(val); }

    ArrayData Data;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
struct ArrayDH : ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    operator bool() const { return Result; }

    bool Result;
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::Value)
class Value {
public:
    typedef double Number;

    CheckResult Convert2Number(Number& result) const;

    unsigned long Flags;
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase {
public:
    struct ArrayFunc {
        virtual ~ArrayFunc() {}
        virtual void operator()(unsigned long ind, const Value& v) = 0;
    };

    struct Value2NumberCollector : public ArrayFunc {
        virtual void operator()(unsigned long ind, const Value& v)
        {
            Value::Number num;
            if (v.Convert2Number(num))
                Pairs.PushBack(Pair<Value::Number, unsigned long>(num, ind));
        }

        ArrayDH<Pair<Value::Number, unsigned long>, 2, ArrayDefaultPolicy>& Pairs;
    };
};

template void VectorBase<Value>::Value2NumberCollector::operator()(unsigned long ind, const Value& v);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_operator_call_Value

// @f4 0x1422bbf10  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:170
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_operator_call_double {
// src: PC_PDB_2019 0x1422bbf10

struct ASStringNode {
    char reserved[0x18];
    int refCount;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* value);

struct ASString {
    ASStringNode* node;
    ASString(ASStringNode* n) : node(n) { ++node->refCount; }
    ASString(const ASString& other) : node(other.node) { ++node->refCount; }
    ~ASString() { ASStringNode* n = node; if (--n->refCount == 0) Scaleform_GFx_ASStringNode_ReleaseNode(n); }
};

struct ConstStringTable {
    char reserved[0x40];
    ASStringNode emptyString;
};

struct StringManager {
    ConstStringTable* strings;
    ASString CreateEmptyString() { return ASString(&strings->emptyString); }
};

struct VmData {
    char reserved[0x208];
    StringManager stringManager;
};

struct VM {
    char reserved[0x10];
    VmData* data;
    StringManager& GetStringManager() const { return data->stringManager; }
};

extern "C" bool* Scaleform_GFx_AS3_Value_Convert2String_ASString(void* value, bool* ok, ASString* str);

struct CheckResult {
    bool* ok;
    operator bool() const { return *ok != 0; }
};

struct Value {
    unsigned int type;
    char reserved[4];
    void* object;
    double number;

    Value(double d) : type(4), object(nullptr), number(d) {}
    ~Value()
    {
        if (static_cast<int>(type & 0x1f) > 9)
        {
            if ((static_cast<unsigned char>(type >> 9) & 1) != 0)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
    CheckResult Convert2String(ASString& str) const
    {
        bool ok;
        CheckResult r;
        r.ok = Scaleform_GFx_AS3_Value_Convert2String_ASString(const_cast<Value*>(this), &ok, &str);
        return r;
    }
};

struct StringIndPair {
    ASString first;
    unsigned long second;
    StringIndPair(const ASString& s, unsigned long i) : first(s), second(i) {}
};

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_Pair_ulong(void* pairs, void* hint, uint64_t newSize);

struct StringPairArray {
    StringIndPair* data;
    uint64_t size;
    char reserved[0x8];
    void* hint;

    void PushBack(const StringIndPair& item)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_Pair_ulong(this, hint, size + 1);
        StringIndPair* slot = reinterpret_cast<StringIndPair*>(reinterpret_cast<char*>(data) - 0x10) + size;
        if (slot != nullptr)
        {
            slot->first.node = item.first.node;
            ++slot->first.node->refCount;
            slot->second = item.second;
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <class T>
struct VectorBase {
    class ArrayFunc {
    public:
        virtual ~ArrayFunc() {}
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };
    class Value2StrCollector : public ArrayFunc {
    public:
        Value2StrCollector(VM& vm, StringPairArray& p) : Vm(vm), Pairs(p) {}
        virtual void operator()(unsigned long ind, const T& v);
        VM& GetVM() { return Vm; }
    private:
        VM& Vm;
        StringPairArray& Pairs;
    };
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

void Scaleform::GFx::AS3::VectorBase<double>::Value2StrCollector::operator()(unsigned long ind, double const& v)
{
    ASString str(&GetVM().GetStringManager().strings->emptyString);
    if (!Value(v).Convert2String(str))
        return;

    Pairs.PushBack(StringIndPair(str, ind));
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_operator_call_double

// @f4 0x1422bc160  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:326
namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_operator_call_long {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) {
        Data.PushBack(val);
    }
};
namespace GFx {
namespace AS3 {
template <class T>
class VectorBase {
public:
    class ValuePtrCollector {
    public:
        void* vftable;
        ArrayDH<const T*>* Pairs;
        void Call(unsigned long, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<long>::ValuePtrCollector::Call(unsigned long, const long& v) {
    Pairs->PushBack(&v);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_operator_call_long

// @f4 0x1422bc1e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:326
namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_operator_call_AS3_Obj_Vec_All {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) {
        Data.PushBack(val);
    }
};
namespace GFx {
namespace AS3 {
template <class T>
class VectorBase {
public:
    class ValuePtrCollector {
    public:
        void* vftable;
        ArrayDH<const T*>* Pairs;
        void Call(unsigned long, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<unsigned long>::ValuePtrCollector::Call(unsigned long, const unsigned long& v) {
    Pairs->PushBack(&v);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_operator_call_AS3_Obj_Vec_All

// @f4 0x1422bc260  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:326
namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_operator_call_double {
// src: PC_PDB_2019 0x1422bc260
// void Scaleform::GFx::AS3::VectorBase<double>::ValuePtrCollector::operator()(unsigned long, const double& v) (AS3_Obj_Vec_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

// Scaleform SDK (SF_Array.h), only what this function needs.
template <class T, int SID>
struct AllocatorDH
{
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;

        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;              // 00
    UPInt Size;           // 08
    SizePolicy Policy;    // 10
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;    // 18
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};

namespace GFx {
namespace AS3 {

template <class T>
class VectorBase
{
public:
    // Visitor over the elements of a vector.
    struct ArrayFunc
    {
        virtual ~ArrayFunc() {}
        virtual void operator()(unsigned long ind, const T& v) = 0;
    };

    // Collects the address of every element.
    struct ValuePtrCollector : public ArrayFunc
    {
        virtual void operator()(unsigned long, const T& v);

        ArrayDH<const T*>& Ptrs;   // 08
    };
};

template <>
void VectorBase<double>::ValuePtrCollector::operator()(unsigned long, const double& v)
{
    Ptrs.PushBack(&v);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_operator_call_double

// @f4 0x1422bc2e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:326
namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_operator_call_Ptr {
// src: PDB 1.10.155

namespace Scaleform {
template <class T> class Ptr { public: T* pObject; };
namespace GFx { struct ASStringNode; }
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) {
        Data.PushBack(val);
    }
};
namespace GFx {
namespace AS3 {
template <class T>
class VectorBase {
public:
    class ValuePtrCollector {
    public:
        void* vftable;
        ArrayDH<const T*>* Pairs;
        void Call(unsigned long, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::ValuePtrCollector::Call(unsigned long, const Scaleform::Ptr<Scaleform::GFx::ASStringNode>& v) {
    Pairs->PushBack(&v);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_operator_call_Ptr

// @f4 0x1422bc360  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:326
namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_operator_call_Value {
// src: PDB 1.10.155

namespace Scaleform {
namespace GFx { namespace AS3 { class Value { public: uint8_t unk00[0x20]; }; } }
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void Reserve(const void* pheapAddr, size_t newCapacity);
    __forceinline void ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
        size_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < PolicyCapacity / 2) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > PolicyCapacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void ResizeNoConstruct(size_t newSize) {
        ArrayDataBase<T, Alloc, Policy>::ResizeNoConstruct(pHeap, newSize);
    }
    __forceinline void PushBack(const T& val) {
        ResizeNoConstruct(this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) {
        Data.PushBack(val);
    }
};
namespace GFx {
namespace AS3 {
template <class T>
class VectorBase {
public:
    class ValuePtrCollector {
    public:
        void* vftable;
        ArrayDH<const T*>* Pairs;
        void Call(unsigned long, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::ValuePtrCollector::Call(unsigned long, const Scaleform::GFx::AS3::Value& v) {
    Pairs->PushBack(&v);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_operator_call_Value

// @f4 0x1422bc3e0
namespace ns_Scaleform_Pair_Scaleform_GFx_ASString_unsigned_long_scalar_deleting_dtor {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad[0x18];
    uint32_t RefCount;

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
};

} // namespace GFx

template <typename T1, typename T2>
struct Pair {
    T1 First;
    T2 Second;
};

} // namespace Scaleform

void FreeDefaultAlignedAllocation(void* ptr);

void* Scaleform_Pair_Scaleform_GFx_ASString_unsigned_long_scalar_deleting_dtor(Scaleform::Pair<Scaleform::GFx::ASString, unsigned long>* self, unsigned int flags) {
    Scaleform::GFx::ASStringNode* node = self->First.pNode;
    if (--node->RefCount == 0) {
        node->ReleaseNode();
    }
    if ((flags & 1) != 0) {
        FreeDefaultAlignedAllocation(self);
    }
    return self;
}
}   // namespace ns_Scaleform_Pair_Scaleform_GFx_ASString_unsigned_long_scalar_deleting_dtor

// @f4 0x1422bc420
namespace ns_Scaleform_GFx_AS3_VectorBase_long_scalar_deleting_dtor {
struct MemoryHeap;
struct Object2;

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

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_GFx_AS3_VectorBase_long_scalar_deleting_dtor(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m18);
    apArg1->m0 = Scaleform_GFx_AS3_ArrayBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_scalar_deleting_dtor

// @f4 0x1422bc470
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_scalar_deleting_dtor {
struct MemoryHeap;
struct Object2;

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

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_GFx_AS3_VectorBase_unsigned_long_scalar_deleting_dtor(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m18);
    apArg1->m0 = Scaleform_GFx_AS3_ArrayBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_scalar_deleting_dtor

// @f4 0x1422bc4c0
namespace ns_Scaleform_GFx_AS3_VectorBase_double_scalar_deleting_dtor {
struct MemoryHeap;
struct Object2;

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

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];
void operator_delete_BGSAIWorldLocation(void*);

void* Scaleform_GFx_AS3_VectorBase_double_scalar_deleting_dtor(Object2* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m18);
    apArg1->m0 = Scaleform_GFx_AS3_ArrayBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_scalar_deleting_dtor

// @f4 0x1422bc510
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_GFx_AS3_VectorBase_dtor(void*, int);

void* Scaleform_GFx_AS3_VectorBase_scalar_deleting_dtor_Ptr(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_VectorBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}

// @f4 0x1422bc540
namespace ns_Scaleform_GFx_AS3_VectorBase_scalar_deleting_dtor_Value {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];
void operator_delete_BGSAIWorldLocation(void*);
void Scaleform_ArrayDataBase_dtor_Value_AllocatorDH(void*, int);

void* Scaleform_GFx_AS3_VectorBase_scalar_deleting_dtor_Value(Object* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_Value_AllocatorDH(&apArg1->m18, apArg2);
    apArg1->m0 = Scaleform_GFx_AS3_ArrayBase_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_scalar_deleting_dtor_Value

// @f4 0x1422bc580
namespace ns_Scaleform_GFx_AS3_ArrayBase_scalar_deleting_dtor {
void operator_delete_BGSAIWorldLocation(void *object);

extern void *Scaleform_GFx_AS3_ArrayBase_vftable;

struct ArrayBase {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
ArrayBase *Scaleform_GFx_AS3_ArrayBase_scalar_deleting_dtor(ArrayBase *object, unsigned char flags)
{
    object->vftable = &Scaleform_GFx_AS3_ArrayBase_vftable;
    if (flags & 1)
        operator_delete_BGSAIWorldLocation(object);
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_scalar_deleting_dtor

// @f4 0x1422bc5b0
namespace ns_Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_long {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_long[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_long(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_long;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_long

// @f4 0x1422bc5e0
namespace ns_Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_ulong {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_ulong[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_ulong(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_ulong;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_ulong

// @f4 0x1422bc610
namespace ns_Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_double {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_double[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_double(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_double;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_double

// @f4 0x1422bc640
namespace ns_Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_Ptr {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Ptr[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_Ptr(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Ptr;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_Ptr

// @f4 0x1422bc670
namespace ns_Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_Value {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Value[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_Value(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Value;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ArrayFunc_scalar_deleting_dtor_Value

// @f4 0x1422bc6a0
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_long {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_long[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_long(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_long;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_long

// @f4 0x1422bc6d0
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_ulong {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_ulong[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_ulong(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_ulong;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_ulong

// @f4 0x1422bc700
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_double {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_double[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_double(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_double;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_double

// @f4 0x1422bc730
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_Ptr {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Ptr[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_Ptr(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Ptr;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_Ptr

// @f4 0x1422bc760
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_Value {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Value[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_Value(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Value;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_scalar_deleting_dtor_Value

// @f4 0x1422bc790
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_long {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_long[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_long(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_long;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_long

// @f4 0x1422bc7c0
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_ulong {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_ulong[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_ulong(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_ulong;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_ulong

// @f4 0x1422bc7f0
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_double {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_double[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_double(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_double;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_double

// @f4 0x1422bc820
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_Ptr {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Ptr[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_Ptr(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Ptr;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_Ptr

// @f4 0x1422bc850
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_Value {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Value[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_Value(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Value;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_scalar_deleting_dtor_Value

// @f4 0x1422bc880
namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_long {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_long[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_long(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_long;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_long

// @f4 0x1422bc8b0
namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_ulong {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_ulong[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_ulong(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_ulong;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_ulong

// @f4 0x1422bc8e0
namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_double {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_double[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_double(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_double;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_double

// @f4 0x1422bc910
namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_Ptr {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Ptr[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_Ptr(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Ptr;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_Ptr

// @f4 0x1422bc940
namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_Value {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Value[];
void operator_delete_BGSAIWorldLocation(Object*, unsigned char);

void* Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_Value(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = Scaleform_GFx_AS3_VectorBase_ArrayFunc_vftable_Value;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_BGSAIWorldLocation(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ValuePtrCollector_scalar_deleting_dtor_Value

// @f4 0x1422bc970
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_scalar_deleting_dtor

// @f4 0x1422bc9e0
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_vec_Vector_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_scalar_deleting_dtor

// @f4 0x1422bca20
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_String_scalar_deleting_dtor

// @f4 0x1422bca90
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_String_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_vec_Vector_String_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_String_scalar_deleting_dtor

// @f4 0x1422bcad0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_scalar_deleting_dtor

// @f4 0x1422bcb10
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_scalar_deleting_dtor {
struct Vector_String;
struct MemoryHeap;

struct Vector_String
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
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
void Scaleform_GFx_AS3_VectorBase_dtor(void*, int);

void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_scalar_deleting_dtor(Vector_String* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_VectorBase_dtor(&apArg1->m40, apArg2);
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_scalar_deleting_dtor

// @f4 0x1422bcb60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_double_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_double_scalar_deleting_dtor

// @f4 0x1422bcbd0
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_double_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_vec_Vector_double_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_double_scalar_deleting_dtor

// @f4 0x1422bcc10
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_scalar_deleting_dtor

// @f4 0x1422bcc50
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_scalar_deleting_dtor {
struct MemoryHeap;
struct Vector_double;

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

struct Vector_double
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];
void Scaleform_GFx_AS3_Instance_dtor(void*);

void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_scalar_deleting_dtor(Vector_double* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m58);
    apArg1->m40 = Scaleform_GFx_AS3_ArrayBase_vftable;
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_scalar_deleting_dtor

// @f4 0x1422bccb0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_int_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_int_scalar_deleting_dtor

// @f4 0x1422bcd20
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_int_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_vec_Vector_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_int_scalar_deleting_dtor

// @f4 0x1422bcd60
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_scalar_deleting_dtor

// @f4 0x1422bcda0
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_scalar_deleting_dtor {
struct MemoryHeap;
struct Vector_int;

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

struct Vector_int
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];
void Scaleform_GFx_AS3_Instance_dtor(void*);

void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_scalar_deleting_dtor(Vector_int* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m58);
    apArg1->m40 = Scaleform_GFx_AS3_ArrayBase_vftable;
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_scalar_deleting_dtor

// @f4 0x1422bce00
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_dtor(void*, int);

void* Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_scalar_deleting_dtor

// @f4 0x1422bce40
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_object_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_vec_Vector_object_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_object_scalar_deleting_dtor

// @f4 0x1422bce80
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_scalar_deleting_dtor {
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
void Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor(void*, int);

void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_RTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_scalar_deleting_dtor

// @f4 0x1422bcec0
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_scalar_deleting_dtor {
struct Vector_object;
struct MemoryHeap;

struct Vector_object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    unsigned char m58; // +0x58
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
extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];
void Scaleform_ArrayDataBase_dtor_Value_AllocatorDH(void*, int);
void Scaleform_GFx_AS3_Instance_dtor(void*);

void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_scalar_deleting_dtor(Vector_object* apArg1, int apArg2)
{
    Scaleform_ArrayDataBase_dtor_Value_AllocatorDH(&apArg1->m58, apArg2);
    apArg1->m40 = Scaleform_GFx_AS3_ArrayBase_vftable;
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_scalar_deleting_dtor

// @f4 0x1422bcf10
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint_scalar_deleting_dtor {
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
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_uint_scalar_deleting_dtor

// @f4 0x1422bcf80
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_uint_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_Classes_fl_vec_Vector_uint_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_Class_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_uint_scalar_deleting_dtor

// @f4 0x1422bcfc0
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_scalar_deleting_dtor {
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

void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_scalar_deleting_dtor

// @f4 0x1422bd000
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_scalar_deleting_dtor {
struct MemoryHeap;
struct Vector_uint;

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

struct Vector_uint
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x10];
    void* m58; // +0x58
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_AS3_ArrayBase_vftable[];
void Scaleform_GFx_AS3_Instance_dtor(void*);

void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_scalar_deleting_dtor(Vector_uint* apArg1, int apArg2)
{
    Scaleform_Memory_pGlobalHeap->Free(apArg1->m58);
    apArg1->m40 = Scaleform_GFx_AS3_ArrayBase_vftable;
    Scaleform_GFx_AS3_Instance_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_scalar_deleting_dtor

// @f4 0x1422bd060  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:295
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3Constructor {
namespace Scaleform
{
template<class T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class CheckResult
{
public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
    bool Convert2Boolean() const;

private:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM;

class ArrayBase
{
public:
    virtual ~ArrayBase();
    bool Fixed;

protected:
    VM& VMRef;
};

template<class T>
class VectorBase : public ArrayBase
{
public:
    CheckResult Resize(uint64_t length);

private:
    uint64_t valueArrayState[4];
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
    unsigned char objectState[0x38];
    VectorBase<Ptr<ASStringNode> > V;
};

// src: PC_PDB_2019 0x1422bd060
void Vector_String::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }

    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3Constructor

// @f4 0x1422bd0d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:295
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3Constructor {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class CheckResult
{
public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
    bool Convert2Boolean() const;

private:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM;

class ArrayBase
{
public:
    virtual ~ArrayBase();
    bool Fixed;

protected:
    VM& VMRef;
};

template<class T>
class VectorBase : public ArrayBase
{
public:
    CheckResult Resize(uint64_t length);

private:
    uint64_t valueArrayState[4];
};

namespace Instances
{
namespace fl_vec
{
class Vector_double
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
    unsigned char objectState[0x38];
    VectorBase<double> V;
};

// src: PC_PDB_2019 0x1422bd0d0
void Vector_double::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }

    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3Constructor

// @f4 0x1422bd140  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:295
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3Constructor {
namespace Scaleform
{
class MemoryHeap;
struct ArrayDefaultPolicy;

template<class T, int StatId>
struct AllocatorDH;

template<class T, class Allocator, class Policy>
struct ArrayDataDH
{
    void Resize(uint64_t size);

    T* Data;
    uint64_t Size;
    uint64_t Capacity;
    const MemoryHeap* pHeap;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class CheckResult
{
public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
    bool Convert2Boolean() const;

private:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM
{
public:
    enum ErrorID
    {
        eVectorFixedError = 0x466
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID ID;
        ASString Message;
    };

    __declspec(nothrow) void ThrowSecurityError(const Error& error);
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    bool Fixed;

protected:
    VM& VMRef;

    __forceinline void CheckFixed()
    {
        if (Fixed)
        {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
    }
};

template<class T>
class VectorBase : public ArrayBase
{
public:
    __forceinline CheckResult Resize(uint64_t length)
    {
        CheckFixed();
        if (Fixed)
            return CheckResult(false);

        uint64_t oldSize = ValueA.Size;
        ValueA.Resize(length);
        while (oldSize < length)
        {
            ++oldSize;
            ValueA.Data[oldSize - 1] = T();
        }
        return CheckResult(true);
    }

private:
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
    unsigned char objectState[0x38];
    VectorBase<long> V;
};

// src: PC_PDB_2019 0x1422bd140
void Vector_int::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }

    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3Constructor

// @f4 0x1422bd220  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:296
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3Constructor {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    bool Convert2Boolean() const;
    char pad[0x20];
};

template <class T>
class VectorBase
{
public:
    CheckResult Resize(unsigned __int64 newSize);
    void* pData;
    bool Fixed;
};

namespace Instances {
namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x38];
};
}
namespace fl_vec {

class Vector_object : public fl::Object
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);
    VectorBase<Value> V;    // 0x40
};

// src: PC_PDB_2019 0x1422bd220
void Vector_object::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length).Result)
            return;
        if (!V.Resize(length).Result)
            return;
    }
    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3Constructor

// @f4 0x1422bd290  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:295
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3Constructor {
namespace Scaleform
{
class MemoryHeap;
struct ArrayDefaultPolicy;

template<class T, int StatId>
struct AllocatorDH;

template<class T, class Allocator, class Policy>
struct ArrayDataDH
{
    void Resize(uint64_t size);

    T* Data;
    uint64_t Size;
    uint64_t Capacity;
    const MemoryHeap* pHeap;
};

namespace GFx
{
struct ASStringNode
{
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode;
};

namespace AS3
{
class CheckResult
{
public:
    explicit CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& result) const;
    bool Convert2Boolean() const;

private:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t value[2];
};

class VM
{
public:
    enum ErrorID
    {
        eVectorFixedError = 0x466
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        ErrorID ID;
        ASString Message;
    };

    __declspec(nothrow) void ThrowSecurityError(const Error& error);
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    bool Fixed;

protected:
    VM& VMRef;

    __forceinline void CheckFixed()
    {
        if (Fixed)
        {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
    }
};

template<class T>
class VectorBase : public ArrayBase
{
public:
    __forceinline CheckResult Resize(uint64_t length)
    {
        CheckFixed();
        if (Fixed)
            return CheckResult(false);

        uint64_t oldSize = ValueA.Size;
        ValueA.Resize(length);
        while (oldSize < length)
        {
            ++oldSize;
            ValueA.Data[oldSize - 1] = T();
        }
        return CheckResult(true);
    }

private:
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    virtual void AS3Constructor(unsigned int argc, const Value* argv);

private:
    unsigned char objectState[0x38];
    VectorBase<unsigned long> V;
};

// src: PC_PDB_2019 0x1422bd290
void Vector_uint::AS3Constructor(unsigned int argc, const Value* argv)
{
    if (argc > 0)
    {
        unsigned long length;
        if (!argv[0].Convert2UInt32(length))
            return;
        if (!V.Resize(length))
            return;
    }

    if (argc > 1)
        V.Fixed = argv[1].Convert2Boolean();
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3Constructor

// @f4 0x1422bd370  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:232
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3concat {
// src: REASONED 0x1422bd370 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
template <typename T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>(result, argc, argv, *this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3concat

// @f4 0x1422bd390  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:232
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3concat {
// src: REASONED 0x1422bd390 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
template <typename T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_double
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<double> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(result, argc, argv, *this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3concat

// @f4 0x1422bd3b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:232
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3concat {
// src: REASONED 0x1422bd3b0 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
template <typename T>
class Ptr;

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, argc, argv, *this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3concat

// @f4 0x1422bd3d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:233
void Scaleform_GFx_AS3_VectorBase_Concat(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3concat(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    Scaleform_GFx_AS3_VectorBase_Concat((char*)pThis + 0x40, pResult, argc, argv, pThis);
}

// @f4 0x1422bd3f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:232
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3concat {
// src: PC_PDB_2019 0x1422bd3f0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Concat(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3concat(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3concat(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, argc, argv, *this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3concat

// @f4 0x1422bd410  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:193
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3every {
struct Vector_String;
struct Object2;

struct Vector_String
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    void AS3every(Object2* apArg2, void* apArg3, void* apArg4);
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char Scaleform_GFx_AS3_ArrayBase_Every(void*, void*, void*, void*);

void Vector_String::AS3every(Object2* result, void* checker, void* thisObj)
{
    result->m0 = Scaleform_GFx_AS3_ArrayBase_Every(&m40, checker, thisObj, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3every

// @f4 0x1422bd440  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:193
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3every {
struct Vector_double;
struct Object2;

struct Vector_double
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    void AS3every(Object2* apArg2, void* apArg3, void* apArg4);
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char Scaleform_GFx_AS3_ArrayBase_Every(void*, void*, void*, void*);

void Vector_double::AS3every(Object2* result, void* checker, void* thisObj)
{
    result->m0 = Scaleform_GFx_AS3_ArrayBase_Every(&m40, checker, thisObj, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3every

// @f4 0x1422bd470  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:193
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3every {
struct Vector_int;
struct Object2;

struct Vector_int
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    void AS3every(Object2* apArg2, void* apArg3, void* apArg4);
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char Scaleform_GFx_AS3_ArrayBase_Every(void*, void*, void*, void*);

void Vector_int::AS3every(Object2* result, void* checker, void* thisObj)
{
    result->m0 = Scaleform_GFx_AS3_ArrayBase_Every(&m40, checker, thisObj, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3every

// @f4 0x1422bd4a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:194
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3every {
struct Vector_object;
struct Object2;

struct Vector_object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    void AS3every(Object2* apArg2, void* apArg3, void* apArg4);
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char Scaleform_GFx_AS3_ArrayBase_Every(void*, void*, void*, void*);

void Vector_object::AS3every(Object2* result, void* checker, void* thisObj)
{
    result->m0 = Scaleform_GFx_AS3_ArrayBase_Every(&m40, checker, thisObj, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3every

// @f4 0x1422bd4d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:193
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3every {
struct Vector_uint;
struct Object2;

struct Vector_uint
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    void AS3every(Object2* apArg2, void* apArg3, void* apArg4);
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char Scaleform_GFx_AS3_ArrayBase_Every(void*, void*, void*, void*);

void Vector_uint::AS3every(Object2* result, void* checker, void* thisObj)
{
    result->m0 = Scaleform_GFx_AS3_ArrayBase_Every(&m40, checker, thisObj, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3every

// @f4 0x1422bd500  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:238
void Scaleform_GFx_AS3_VectorBase_Filter_Ptr(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3filter(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    Scaleform_GFx_AS3_VectorBase_Filter_Ptr((char*)pThis + 0x40, pResult, argc, argv, pThis);
}

// @f4 0x1422bd520  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:238
void Scaleform_GFx_AS3_VectorBase_Filter_double(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3filter(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    Scaleform_GFx_AS3_VectorBase_Filter_double((char*)pThis + 0x40, pResult, argc, argv, pThis);
}

// @f4 0x1422bd540  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:238
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3filter {
// src: REASONED 0x1422bd540 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

template <typename T>
class SPtr;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Filter(SPtr<U>& result, const Value& checker, const Value& thisObj, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3filter(SPtr<Vector_int>& result, const Value& checker, const Value& thisObj);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3filter(
    SPtr<Vector_int>& result, const Value& checker, const Value& thisObj)
{
    m_base.Filter<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, checker, thisObj, *this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3filter

// @f4 0x1422bd560  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:239
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3filter {
// src: REASONED 0x1422bd560 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

template <typename T>
class SPtr;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Filter(SPtr<U>& result, const Value& checker, const Value& thisObj, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_object
{
public:
    void AS3filter(SPtr<Vector_object>& result, const Value& checker, const Value& thisObj);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<Value> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3filter(
    SPtr<Vector_object>& result, const Value& checker, const Value& thisObj)
{
    m_base.Filter<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>(result, checker, thisObj, *this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3filter

// @f4 0x1422bd580  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:238
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3filter {
// src: PC_PDB_2019 0x1422bd580

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

template <typename T>
class SPtr;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Filter(SPtr<U>& result, const Value& checker, const Value& thisObj, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3filter(SPtr<Vector_uint>& result, const Value& checker, const Value& thisObj);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3filter(
    SPtr<Vector_uint>& result, const Value& checker, const Value& thisObj)
{
    m_base.Filter<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, checker, thisObj, *this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3filter

// @f4 0x1422bd5a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:199
#pragma push_macro("F4_FOREACH_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3forEach {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& eacher, const Scaleform::GFx::AS3::Value& thisObj)
{
    self->elements.ForEach(eacher, thisObj, *self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3forEach
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd5c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:199
#pragma push_macro("F4_FOREACH_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3forEach {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& eacher, const Scaleform::GFx::AS3::Value& thisObj)
{
    self->elements.ForEach(eacher, thisObj, *self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3forEach
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd5e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:199
#pragma push_macro("F4_FOREACH_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3forEach {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& eacher, const Scaleform::GFx::AS3::Value& thisObj)
{
    self->elements.ForEach(eacher, thisObj, *self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3forEach
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd600  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:200
#pragma push_macro("F4_FOREACH_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3forEach {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& eacher, const Scaleform::GFx::AS3::Value& thisObj)
{
    self->elements.ForEach(eacher, thisObj, *self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3forEach
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd620  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:199
#pragma push_macro("F4_FOREACH_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3forEach {
#ifndef F4_FOREACH_DECL
#define F4_FOREACH_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
class Object { unsigned char unknown[0x40]; };
class ArrayBase
{
public:
    void ForEach(const Value&, const Value&, Object&);
};
class ArrayBinding : public Object { public: ArrayBase elements; };
}}}
#endif

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3forEach(Scaleform::GFx::AS3::ArrayBinding* self, void*, const Scaleform::GFx::AS3::Value& eacher, const Scaleform::GFx::AS3::Value& thisObj)
{
    self->elements.ForEach(eacher, thisObj, *self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3forEach
#pragma pop_macro("F4_FOREACH_DECL")

// @f4 0x1422bd640  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:281
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3indexOf {
namespace Scaleform {
namespace GFx {
class ASString;
class ASStringNode;
namespace AS3 {
namespace Instances {
namespace fl_vec {
class Vector_String;
}
}
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_vec {
class Vector_String {
public:
    void AS3indexOf(long & result, Scaleform::GFx::ASString const & value, long from);
};
}
}
}
class ASStringNode {
public:
    void ReleaseNode();
};
}
}

// src: PC_PDB_2019 0x1422bd640
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3indexOf(long & result, Scaleform::GFx::ASString const & value, long from)
{
    uint8_t *self = (uint8_t *)this;
    long * a1 = (long *)&result;
    uint8_t * a2 = (uint8_t *)&value;
    uint8_t *v1;
    uint8_t *this_00;
    uint64_t v2;
    uint64_t *v3;

    this_00 = *(uint8_t **)a2;
    if (this_00 != (uint8_t *)0x0) {
        *(int *)(this_00 + 0x18) = *(int *)(this_00 + 0x18) + 1;
    }
    v2 = (uint64_t)(from < 0 ? from + *(int *)(self + 0x60) : from);
    if (v2 < *(uint32_t *)(self + 0x60)) {
        v3 = (uint64_t *)(*(int64_t *)(self + 0x58) + v2 * 8);
        do {
            if ((uint8_t *)*v3 == this_00) {
                *a1 = (long)v2;
                goto LAB;
            }
            v2 = v2 + 1;
            v3 = v3 + 1;
        } while (v2 < *(uint32_t *)(self + 0x60));
    }
    *a1 = -1;
LAB:
    if (this_00 != (uint8_t *)0x0) {
        v1 = this_00 + 0x18;
        *(int *)v1 = *(int *)v1 + -1;
        if (*(int *)v1 == 0) {
            ((Scaleform::GFx::ASStringNode *)(this_00))->ReleaseNode();
            return;
        }
    }
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3indexOf

// @f4 0x1422bd6b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:281
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3indexOf {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_vec {

class Vector_double
{
public:
    void indexOf(SInt32& result, double value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    double* pData;
    uint64_t size;
};

// src: STRING "indexOf" (method of the ActionScript class __AS3__.vec.Vector_double)
void Vector_double::indexOf(SInt32& result, double value, SInt32 from)
{
    if (from < 0)
        from += static_cast<SInt32>(size);
    for (uint64_t i = from; i < static_cast<UInt32>(size); ++i)
    {
        if (pData[i] == value)
        {
            result = static_cast<SInt32>(i);
            return;
        }
    }
    result = -1;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3indexOf

// @f4 0x1422bd700  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:281
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3indexOf {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_vec {

class Vector_int
{
public:
    void indexOf(SInt32& result, SInt32 value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    SInt32* pData;
    uint64_t size;
};

// src: STRING "indexOf" (method of the ActionScript class __AS3__.vec.Vector_int)
void Vector_int::indexOf(SInt32& result, SInt32 value, SInt32 from)
{
    if (from < 0)
        from += static_cast<SInt32>(size);
    for (uint64_t i = from; i < static_cast<UInt32>(size); ++i)
    {
        if (pData[i] == value)
        {
            result = static_cast<SInt32>(i);
            return;
        }
    }
    result = -1;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3indexOf

// @f4 0x1422bd740  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:282
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3indexOf {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Vector_object;

struct Vector_object
{
    uint8_t pad0[0x40];
    unsigned char m40;
    void AS3indexOf();
};

void Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_IndexOf(void*);

void Vector_object::AS3indexOf()
{
    Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_IndexOf(&m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3indexOf

// @f4 0x1422bd750  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:281
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3indexOf {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

namespace Instances {
namespace fl_vec {

class Vector_uint
{
public:
    void indexOf(SInt32& result, UInt32 value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    UInt32* pData;
    uint64_t size;
};

// src: STRING "indexOf" (method of the ActionScript class __AS3__.vec.Vector_uint)
void Vector_uint::indexOf(SInt32& result, UInt32 value, SInt32 from)
{
    if (from < 0)
        from += static_cast<SInt32>(size);
    for (uint64_t i = from; i < static_cast<UInt32>(size); ++i)
    {
        if (pData[i] == value)
        {
            result = static_cast<SInt32>(i);
            return;
        }
    }
    result = -1;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3indexOf

// @f4 0x1422bd790  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:187
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3join {

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};

struct ASString
{
    ASStringNode* ptr;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

ASStringNode** Scaleform_GFx_AS3_ArrayBase_ToString(void* self, ASStringNode** out);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3join(void* self, ASString* holder)
{
    ASStringNode* temp;
    ASStringNode** result = Scaleform_GFx_AS3_ArrayBase_ToString((char*)self + 0x40, &temp);
    ASStringNode* incoming = *result;
    ++incoming->refCount;

    ASStringNode* previous = holder->ptr;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)previous);

    ASStringNode* old = temp;
    holder->ptr = incoming;
    if (--old->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)old);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3join

// @f4 0x1422bd7e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:187
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3join {
struct LocalRefCounted;

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};

struct ASString
{
    ASStringNode* ptr;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);
LocalRefCounted** Scaleform_GFx_AS3_ArrayBase_ToString(void*, LocalRefCounted**);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3join(void* self, ASString* holder)
{
    ASStringNode* temp;
    ASStringNode** result = reinterpret_cast<ASStringNode**>(Scaleform_GFx_AS3_ArrayBase_ToString((char*)self + 0x40, reinterpret_cast<LocalRefCounted**>(&temp)));
    ASStringNode* incoming = *result;
    ++incoming->refCount;

    ASStringNode* previous = holder->ptr;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted*>(previous));

    ASStringNode* old = temp;
    holder->ptr = incoming;
    if (--old->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted*>(old));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3join

// @f4 0x1422bd830  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:187
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3join {
struct LocalRefCounted;

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};

struct ASString
{
    ASStringNode* ptr;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);
LocalRefCounted** Scaleform_GFx_AS3_ArrayBase_ToString(void*, LocalRefCounted**);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3join(void* self, ASString* holder)
{
    ASStringNode* temp;
    ASStringNode** result = reinterpret_cast<ASStringNode**>(Scaleform_GFx_AS3_ArrayBase_ToString((char*)self + 0x40, reinterpret_cast<LocalRefCounted**>(&temp)));
    ASStringNode* incoming = *result;
    ++incoming->refCount;

    ASStringNode* previous = holder->ptr;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted*>(previous));

    ASStringNode* old = temp;
    holder->ptr = incoming;
    if (--old->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted*>(old));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3join

// @f4 0x1422bd880  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:188
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3join {
struct LocalRefCounted;

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int refCount;
};

struct ASString
{
    ASStringNode* ptr;
};
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);
LocalRefCounted** Scaleform_GFx_AS3_ArrayBase_ToString(void*, LocalRefCounted**);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3join(void* self, ASString* holder)
{
    ASStringNode* temp;
    ASStringNode** result = reinterpret_cast<ASStringNode**>(Scaleform_GFx_AS3_ArrayBase_ToString((char*)self + 0x40, reinterpret_cast<LocalRefCounted**>(&temp)));
    ASStringNode* incoming = *result;
    ++incoming->refCount;

    ASStringNode* previous = holder->ptr;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted*>(previous));

    ASStringNode* old = temp;
    holder->ptr = incoming;
    if (--old->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCounted*>(old));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3join

// @f4 0x1422bd8d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:187
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3join {
struct ASStringNode_2bd8d0
{
    uint8_t pad00[0x18];
    int refCount;
};

struct ASString
{
    ASStringNode_2bd8d0* node;
};

struct ArrayBase
{
};

struct Vector_uint
{
    uint8_t pad00[0x40];
    ArrayBase V;

    void AS3join(ASString& result, const ASString& separator);
};

extern "C" ASString* Scaleform_GFx_AS3_ArrayBase_ToString(const ArrayBase* self, ASString* result, const ASString& separator);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode_2bd8d0* node);

// src: PC_PDB_2019 0x1422bd8d0
void Vector_uint::AS3join(ASString& result, const ASString& separator)
{
    ASString temporary;
    ASString* value = Scaleform_GFx_AS3_ArrayBase_ToString(&V, &temporary, separator);
    ASStringNode_2bd8d0* node = value->node;
    ++node->refCount;

    ASStringNode_2bd8d0* previous = result.node;
    if (--previous->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);

    result.node = node;

    ASStringNode_2bd8d0* oldTemporary = temporary.node;
    if (--oldTemporary->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(oldTemporary);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3join

// @f4 0x1422bd920  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:287
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3lastIndexOf {
namespace Scaleform {
namespace GFx {
class ASString;
class ASStringNode;
namespace AS3 {
namespace Instances {
namespace fl_vec {
class Vector_String;
}
}
}
}
}
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_vec {
class Vector_String {
public:
    void AS3lastIndexOf(long & result, Scaleform::GFx::ASString const & value, long from);
};
}
}
}
class ASStringNode {
public:
    void ReleaseNode();
};
}
}

// src: PC_PDB_2019 0x1422bd920
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::AS3lastIndexOf(long & result, Scaleform::GFx::ASString const & value, long from)
{
    uint8_t *self = (uint8_t *)this;
    long * a1 = (long *)&result;
    uint8_t * a2 = (uint8_t *)&value;
    uint8_t *v1;
    uint8_t *this_00;
    int64_t v2;
    uint64_t *v3;

    this_00 = *(uint8_t **)a2;
    if (this_00 != (uint8_t *)0x0) {
        *(int *)(this_00 + 0x18) = *(int *)(this_00 + 0x18) + 1;
    }
    if (from < 0) {
        from = from + *(int *)(self + 0x60);
    }
    v2 = (uint64_t)*(uint32_t *)(self + 0x60) - 1;
    if ((int64_t)from < (int64_t)((uint64_t)*(uint32_t *)(self + 0x60) - 1)) {
        v2 = (int64_t)from;
    }
    if (v2 >= 0) {
        v3 = (uint64_t *)(*(int64_t *)(self + 0x58) + v2 * 8);
        do {
            if ((uint8_t *)*v3 == this_00) {
                *a1 = (long)v2;
                goto LAB;
            }
            v2 = v2 + -1;
            v3 = v3 + -1;
        } while (v2 >= 0);
    }
    *a1 = -1;
LAB:
    if (this_00 != (uint8_t *)0x0) {
        v1 = this_00 + 0x18;
        *(int *)v1 = *(int *)v1 + -1;
        if (*(int *)v1 == 0) {
            ((Scaleform::GFx::ASStringNode *)(this_00))->ReleaseNode();
            return;
        }
    }
    return;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3lastIndexOf

// @f4 0x1422bd9a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:287
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3lastIndexOf {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// The elements of a typed vector.
template <class T>
class VectorBase
{
public:
    void LastIndexOf(SInt32& result, const T& value, SInt32 fromIndex) const
    {
        if (fromIndex < 0)
            fromIndex += static_cast<SInt32>(size);
        int64_t i = static_cast<int64_t>(static_cast<UInt32>(size)) - 1;
        if (fromIndex < i)
            i = fromIndex;
        for (; i >= 0; --i)
        {
            if (pData[i] == value)
            {
                result = static_cast<SInt32>(i);
                return;
            }
        }
        result = -1;
    }

    uint64_t unk00, unk08, unk10;
    T* pData;
    uint64_t size;
};

namespace Instances {
namespace fl_vec {

class Vector_double
{
public:
    void lastIndexOf(SInt32& result, double value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    VectorBase<double> elements;
};

// src: STRING "lastIndexOf" (method of the ActionScript class __AS3__.vec.Vector_double)
void Vector_double::lastIndexOf(SInt32& result, double value, SInt32 from)
{
    elements.LastIndexOf(result, value, from);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3lastIndexOf

// @f4 0x1422bd9f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:287
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3lastIndexOf {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// The elements of a typed vector.
template <class T>
class VectorBase
{
public:
    void LastIndexOf(SInt32& result, const T& value, SInt32 fromIndex) const
    {
        if (fromIndex < 0)
            fromIndex += static_cast<SInt32>(size);
        int64_t i = static_cast<int64_t>(static_cast<UInt32>(size)) - 1;
        if (fromIndex < i)
            i = fromIndex;
        for (; i >= 0; --i)
        {
            if (pData[i] == value)
            {
                result = static_cast<SInt32>(i);
                return;
            }
        }
        result = -1;
    }

    uint64_t unk00, unk08, unk10;
    T* pData;
    uint64_t size;
};

namespace Instances {
namespace fl_vec {

class Vector_int
{
public:
    void lastIndexOf(SInt32& result, SInt32 value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    VectorBase<SInt32> elements;
};

// src: STRING "lastIndexOf" (method of the ActionScript class __AS3__.vec.Vector_int)
void Vector_int::lastIndexOf(SInt32& result, SInt32 value, SInt32 from)
{
    elements.LastIndexOf(result, value, from);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3lastIndexOf

// @f4 0x1422bda40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:288
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3lastIndexOf {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Vector_object;

struct Vector_object
{
    uint8_t pad0[0x40];
    unsigned char m40;
    void AS3lastIndexOf();
};

void Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_LastIndexOf(void*);

void Vector_object::AS3lastIndexOf()
{
    Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_LastIndexOf(&m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3lastIndexOf

// @f4 0x1422bda50  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:287
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3lastIndexOf {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// The elements of a typed vector.
template <class T>
class VectorBase
{
public:
    void LastIndexOf(SInt32& result, const T& value, SInt32 fromIndex) const
    {
        if (fromIndex < 0)
            fromIndex += static_cast<SInt32>(size);
        int64_t i = static_cast<int64_t>(static_cast<UInt32>(size)) - 1;
        if (fromIndex < i)
            i = fromIndex;
        for (; i >= 0; --i)
        {
            if (pData[i] == value)
            {
                result = static_cast<SInt32>(i);
                return;
            }
        }
        result = -1;
    }

    uint64_t unk00, unk08, unk10;
    T* pData;
    uint64_t size;
};

namespace Instances {
namespace fl_vec {

class Vector_uint
{
public:
    void lastIndexOf(SInt32& result, UInt32 value, SInt32 fromIndex);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    VectorBase<UInt32> elements;
};

// src: STRING "lastIndexOf" (method of the ActionScript class __AS3__.vec.Vector_uint)
void Vector_uint::lastIndexOf(SInt32& result, UInt32 value, SInt32 from)
{
    elements.LastIndexOf(result, value, from);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3lastIndexOf

// @f4 0x1422bdaa0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:206
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3map {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};
}
}
}

// The vector method the thunk forwards to (no name in the shared symbol map).
void Scaleform_GFx_AS3_VectorBase_Map(void* pVectorBase, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv, void* pVector);

// src: PC_PDB_2019 0x1422bdaa0
void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3map(void* pVector, Scaleform::GFx::AS3::Value& result, unsigned int mapper,
                   const Scaleform::GFx::AS3::Value* thisObj)
{
    Scaleform_GFx_AS3_VectorBase_Map((char*)pVector + 0x40, result, mapper, thisObj, pVector);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3map

// @f4 0x1422bdac0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:206
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3map {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

template <class T>
class VectorBase {
public:
    template <class U>
    void Map(SPtr<U>& result, const Value& mapper, const Value& thisObj, U* pThis);
};

namespace Instances {

namespace fl {

class Object {
public:
    unsigned char m_objectState[0x40];
};

} // namespace fl

namespace fl_vec {

class Vector_double : public Instances::fl::Object {
public:
    void AS3map(SPtr<Vector_double>& result, const Value& mapper, const Value& thisObj);

    VectorBase<double> V;   // +0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bdac0
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3map(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>& result,
    const Scaleform::GFx::AS3::Value& mapper, const Scaleform::GFx::AS3::Value& thisObj)
{
    V.Map<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(result, mapper, thisObj, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3map

// @f4 0x1422bdae0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:206
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3map {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

template <class T>
class VectorBase {
public:
    template <class U>
    void Map(SPtr<U>& result, const Value& mapper, const Value& thisObj, U* pThis);
};

namespace Instances {

namespace fl {

class Object {
public:
    unsigned char m_objectState[0x40];
};

} // namespace fl

namespace fl_vec {

class Vector_int : public Instances::fl::Object {
public:
    void AS3map(SPtr<Vector_int>& result, const Value& mapper, const Value& thisObj);

    VectorBase<long> V;   // +0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bdae0
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3map(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>& result,
    const Scaleform::GFx::AS3::Value& mapper, const Scaleform::GFx::AS3::Value& thisObj)
{
    V.Map<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, mapper, thisObj, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3map

// @f4 0x1422bdb00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:207
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3map {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;

template <class T>
class SPtr {
public:
    T* pObject;   // +0x00
};

template <class T>
class VectorBase {
public:
    template <class U>
    void Map(SPtr<U>& result, const Value& mapper, const Value& thisObj, U* pThis);
};

namespace Instances {

namespace fl {

class Object {
public:
    unsigned char m_objectState[0x40];
};

} // namespace fl

namespace fl_vec {

class Vector_object : public Instances::fl::Object {
public:
    void AS3map(SPtr<Vector_object>& result, const Value& mapper, const Value& thisObj);

    VectorBase<Value> V;   // +0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bdb00
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3map(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>& result,
    const Scaleform::GFx::AS3::Value& mapper, const Scaleform::GFx::AS3::Value& thisObj)
{
    V.Map<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>(result, mapper, thisObj, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3map

// @f4 0x1422bdb20  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:206
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3map {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template <class T> class SPtr { public: T* pObject; };
template <class T>
class VectorBase {
public:
    template <class V>
    void Map(SPtr<V>& result, const Value& func, const Value& thisObj, V* currObj);
    uint64_t data[7];
};
namespace Instances { namespace fl_vec {
class Vector_uint {
public:
    void AS3map(SPtr<Vector_uint>& result, const Value& callback, const Value& thisObject);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    VectorBase<unsigned long> V;   // 40
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422bdb20
void Instances::fl_vec::Vector_uint::AS3map(SPtr<Vector_uint>& result, const Value& mapper, const Value& thisObj) {
    V.Map(result, mapper, thisObj, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3map

// @f4 0x1422bdb40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:244
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3pop {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Vector_String;

struct Vector_String
{
    uint8_t pad0[0x40];
    unsigned char m40;
    void AS3pop();
};

void Scaleform_GFx_AS3_VectorBase_Pop_Ptr(void*);

void Vector_String::AS3pop()
{
    Scaleform_GFx_AS3_VectorBase_Pop_Ptr(&m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3pop

// @f4 0x1422bdb50  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:244
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3pop {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Vector_double;

struct Vector_double
{
    uint8_t pad0[0x40];
    unsigned char m40;
    void AS3pop();
};

void Scaleform_GFx_AS3_VectorBase_double_Pop_double(void*);

void Vector_double::AS3pop()
{
    Scaleform_GFx_AS3_VectorBase_double_Pop_double(&m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3pop

// @f4 0x1422bdb60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:244
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3pop {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Vector_int;

struct Vector_int
{
    uint8_t pad0[0x40];
    unsigned char m40;
    void AS3pop();
};

void Scaleform_GFx_AS3_VectorBase_long_Pop_long(void*);

void Vector_int::AS3pop()
{
    Scaleform_GFx_AS3_VectorBase_long_Pop_long(&m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3pop

// @f4 0x1422bdb70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:245
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3pop {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Vector_object;

struct Vector_object
{
    uint8_t pad0[0x40];
    unsigned char m40;
    void AS3pop();
};

void Scaleform_GFx_AS3_VectorBase_Pop_Value(void*);

void Vector_object::AS3pop()
{
    Scaleform_GFx_AS3_VectorBase_Pop_Value(&m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3pop

// @f4 0x1422bdb80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:244
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3pop {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Vector_uint;

struct Vector_uint
{
    uint8_t pad0[0x40];
    unsigned char m40;
    void AS3pop();
};

void Scaleform_GFx_AS3_VectorBase_unsigned_long_Pop_unsigned_long(void*);

void Vector_uint::AS3pop()
{
    Scaleform_GFx_AS3_VectorBase_unsigned_long_Pop_unsigned_long(&m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3pop

// @f4 0x1422bdd40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:213
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3push {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ClassTraits
{
class Traits;
}

struct TraitsLink2
{
    unsigned char m_pad_0000[0xd0];         // +0x00
    ClassTraits::Traits* m_pTraits;         // +0xd0
};

struct TraitsLink1
{
    unsigned char m_pad_0000[0x28];         // +0x00
    TraitsLink2* m_pLink;                   // +0x28
};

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
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

template <class T>
class VectorBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
    unsigned __int64 m_uiSize;              // +0x20
};

namespace Instances
{
namespace fl_vec
{
class Vector_object
{
public:
    void AS3push(Value& result, unsigned int argc, const Value* const argv);

    unsigned char m_pad_0000[0x28];         // +0x00
    TraitsLink1* m_pTraitsLink;             // +0x28
    unsigned char m_pad_0030[0x10];         // +0x30
    VectorBase<Scaleform::GFx::AS3::Value> V; // +0x40
};
}
}
}
}
}

extern "C" void* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(void* apTraits);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_PushBack(void* apVector, unsigned int argc, const void* apValues, const void* apTraits);

// src: PC_PDB_2019 0x1422bdd40
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3push(
    Scaleform::GFx::AS3::Value& result, unsigned int argc, const Scaleform::GFx::AS3::Value* const argv)
{
    void* pConstructor = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(m_pTraitsLink);
    const Scaleform::GFx::AS3::ClassTraits::Traits* pTraits =
        reinterpret_cast<Scaleform::GFx::AS3::TraitsLink2*>(
            reinterpret_cast<Scaleform::GFx::AS3::TraitsLink1*>(pConstructor)->m_pLink)->m_pTraits;
    Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_PushBack(&V, argc, argv, pTraits);
    const unsigned __int64 uiSize = V.m_uiSize;
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
    result.Flags &= 0xffffffe3;
    result.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = static_cast<unsigned int>(uiSize);
    result.value = temp;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3push

// @f4 0x1422bde70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:250
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3reverse {
struct Vector_String;

struct Vector_String
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    void AS3reverse(void* apArg2);
};

void Scaleform_Alg_ReverseArray_Ptr(void*, void*);
void Scaleform_GFx_AS3_SPtr_SetPtr_Vector_String(void*, void*);

void Vector_String::AS3reverse(void* result)
{
    Scaleform_Alg_ReverseArray_Ptr(&m58, result);
    Scaleform_GFx_AS3_SPtr_SetPtr_Vector_String(result, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3reverse

// @f4 0x1422bdea0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:250
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3reverse {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl_vec {

template <class T>
inline void Swap(T& first, T& second)
{
    T temporary(first);
    first = second;
    second = temporary;
}

class Vector_double
{
public:
    void reverse(SPtr<fl_vec::Vector_double>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    double* pData;
    uint64_t size;
};

// src: STRING "reverse" (method of the ActionScript class __AS3__.vec.Vector_double)
void Vector_double::reverse(SPtr<fl_vec::Vector_double>& result)
{
    int64_t last = size - 1;
    for (int64_t first = 0; first < last; ++first, --last)
        Swap(pData[first], pData[last]);
    result.SetPtr(this);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3reverse

// @f4 0x1422bdf00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:250
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3reverse {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl_vec {

template <class T>
inline void Swap(T& first, T& second)
{
    T temporary(first);
    first = second;
    second = temporary;
}

class Vector_int
{
public:
    void reverse(SPtr<fl_vec::Vector_int>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    SInt32* pData;
    uint64_t size;
};

// src: STRING "reverse" (method of the ActionScript class __AS3__.vec.Vector_int)
void Vector_int::reverse(SPtr<fl_vec::Vector_int>& result)
{
    int64_t last = size - 1;
    for (int64_t first = 0; first < last; ++first, --last)
        Swap(pData[first], pData[last]);
    result.SetPtr(this);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3reverse

// @f4 0x1422bdf50  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:251
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3reverse {
struct Vector_object;

struct Vector_object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    void AS3reverse(void* apArg2);
};

void Scaleform_Alg_ReverseArray_AS3(void*, void*);
void Scaleform_GFx_AS3_SPtr_SetPtr_Vector_object(void*, void*);

void Vector_object::AS3reverse(void* result)
{
    Scaleform_Alg_ReverseArray_AS3(&m58, result);
    Scaleform_GFx_AS3_SPtr_SetPtr_Vector_object(result, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3reverse

// @f4 0x1422bdf80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:250
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3reverse {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
namespace GFx {

namespace AS3 {

// Counted pointer to an ActionScript object.
template <class T>
class SPtr
{
public:
    SPtr& SetPtr(T* object);

    T* pObject;
};

namespace Instances {
namespace fl_vec {

template <class T>
inline void Swap(T& first, T& second)
{
    T temporary(first);
    first = second;
    second = temporary;
}

class Vector_uint
{
public:
    void reverse(SPtr<fl_vec::Vector_uint>& result);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50;
    UInt32* pData;
    uint64_t size;
};

// src: STRING "reverse" (method of the ActionScript class __AS3__.vec.Vector_uint)
void Vector_uint::reverse(SPtr<fl_vec::Vector_uint>& result)
{
    int64_t last = size - 1;
    for (int64_t first = 0; first < last; ++first, --last)
        Swap(pData[first], pData[last]);
    result.SetPtr(this);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3reverse

// @f4 0x1422bdfd0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:257
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3shift {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Vector_String;

struct Vector_String
{
    uint8_t pad0[0x40];
    unsigned char m40;
    void AS3shift();
};

void Scaleform_GFx_AS3_VectorBase_Shift_Ptr(void*);

void Vector_String::AS3shift()
{
    Scaleform_GFx_AS3_VectorBase_Shift_Ptr(&m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3shift

// @f4 0x1422bdfe0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:257
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3shift {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Vector_double;

struct Vector_double
{
    uint8_t pad0[0x40];
    unsigned char m40;
    void AS3shift();
};

void Scaleform_GFx_AS3_VectorBase_double_Shift_double(void*);

void Vector_double::AS3shift()
{
    Scaleform_GFx_AS3_VectorBase_double_Shift_double(&m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3shift

// @f4 0x1422bdff0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:257
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3shift {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Vector_int;

struct Vector_int
{
    uint8_t pad0[0x40];
    unsigned char m40;
    void AS3shift();
};

void Scaleform_GFx_AS3_VectorBase_long_Shift_long(void*);

void Vector_int::AS3shift()
{
    Scaleform_GFx_AS3_VectorBase_long_Shift_long(&m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3shift

// @f4 0x1422be000  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:258
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3shift {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Vector_object;

struct Vector_object
{
    uint8_t pad0[0x40];
    unsigned char m40;
    void AS3shift();
};

void Scaleform_GFx_AS3_VectorBase_Shift_Value(void*);

void Vector_object::AS3shift()
{
    Scaleform_GFx_AS3_VectorBase_Shift_Value(&m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3shift

// @f4 0x1422be010  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:257
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3shift {
// Same code as 0x14018b780 (matched). Original name unknown.

struct Vector_uint;

struct Vector_uint
{
    uint8_t pad0[0x40];
    unsigned char m40;
    void AS3shift();
};

void Scaleform_GFx_AS3_VectorBase_unsigned_long_Shift_unsigned_long(void*);

void Vector_uint::AS3shift()
{
    Scaleform_GFx_AS3_VectorBase_unsigned_long_Shift_unsigned_long(&m40);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3shift

// @f4 0x1422be020  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:263
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3slice {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};
}
}
}

// The vector method the thunk forwards to (no name in the shared symbol map).
void Scaleform_GFx_AS3_VectorBase_Slice_Ptr(void* pVectorBase, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv, void* pVector);

// src: PC_PDB_2019 0x1422be020
void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3map(void* pVector, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv)
{
    Scaleform_GFx_AS3_VectorBase_Slice_Ptr((char*)pVector + 0x40, result, argc, argv, pVector);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3slice

// @f4 0x1422be040  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:263
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3slice {
// src: REASONED 0x1422be040 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Slice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_double
{
public:
    void AS3slice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<double> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::AS3slice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Slice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(result, argc, argv, *this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3slice

// @f4 0x1422be060  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:263
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3slice {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    unsigned long Flags;   // 0x00
};
}
}
}

// The vector method the thunk forwards to (no name in the shared symbol map).
void Scaleform_GFx_AS3_VectorBase_Slice_long(void* pVectorBase, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv, void* pVector);

// src: PC_PDB_2019 0x1422be060
void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3slice(void* pVector, Scaleform::GFx::AS3::Value& result, unsigned int argc,
                   const Scaleform::GFx::AS3::Value* argv)
{
    Scaleform_GFx_AS3_VectorBase_Slice_long((char*)pVector + 0x40, result, argc, argv, pVector);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3slice

// @f4 0x1422be080  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:264
void Scaleform_GFx_AS3_VectorBase_Slice_Vector_object(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3slice(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    Scaleform_GFx_AS3_VectorBase_Slice_Vector_object((char*)pThis + 0x40, pResult, argc, argv, pThis);
}

// @f4 0x1422be0a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:263
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3slice {
// src: PC_PDB_2019 0x1422be0a0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Slice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3slice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3slice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Slice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, argc, argv, *this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3slice

// @f4 0x1422be0c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:219
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3some {
struct Vector_String;
struct Object2;

struct Vector_String
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    void AS3some(Object2* apArg2, void* apArg3, void* apArg4);
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char Scaleform_GFx_AS3_ArrayBase_Some(void*, void*, void*, void*);

void Vector_String::AS3some(Object2* result, void* checker, void* thisObj)
{
    result->m0 = Scaleform_GFx_AS3_ArrayBase_Some(&m40, checker, thisObj, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3some

// @f4 0x1422be0f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:219
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3some {
struct Vector_double;
struct Object2;

struct Vector_double
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    void AS3some(Object2* apArg2, void* apArg3, void* apArg4);
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char Scaleform_GFx_AS3_ArrayBase_Some(void*, void*, void*, void*);

void Vector_double::AS3some(Object2* result, void* checker, void* thisObj)
{
    result->m0 = Scaleform_GFx_AS3_ArrayBase_Some(&m40, checker, thisObj, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3some

// @f4 0x1422be120  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:219
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3some {
struct Vector_int;
struct Object2;

struct Vector_int
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    void AS3some(Object2* apArg2, void* apArg3, void* apArg4);
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char Scaleform_GFx_AS3_ArrayBase_Some(void*, void*, void*, void*);

void Vector_int::AS3some(Object2* result, void* checker, void* thisObj)
{
    result->m0 = Scaleform_GFx_AS3_ArrayBase_Some(&m40, checker, thisObj, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3some

// @f4 0x1422be150  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:220
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3some {
struct Vector_object;
struct Object2;

struct Vector_object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    void AS3some(Object2* apArg2, void* apArg3, void* apArg4);
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char Scaleform_GFx_AS3_ArrayBase_Some(void*, void*, void*, void*);

void Vector_object::AS3some(Object2* result, void* checker, void* thisObj)
{
    result->m0 = Scaleform_GFx_AS3_ArrayBase_Some(&m40, checker, thisObj, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3some

// @f4 0x1422be180  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:219
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3some {
struct Vector_uint;
struct Object2;

struct Vector_uint
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    void AS3some(Object2* apArg2, void* apArg3, void* apArg4);
};

struct Object2
{
    unsigned char m0; // +0x0
};

unsigned char Scaleform_GFx_AS3_ArrayBase_Some(void*, void*, void*, void*);

void Vector_uint::AS3some(Object2* result, void* checker, void* thisObj)
{
    result->m0 = Scaleform_GFx_AS3_ArrayBase_Some(&m40, checker, thisObj, this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3some

// @f4 0x1422be1b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:269
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3sort {
namespace Scaleform {
typedef unsigned long UInt32;
typedef long SInt32;
template <class T> class Ptr;
namespace GFx {

struct ASStringNode;

namespace AS3 {

class Value;
template <class T> class SPtr;

// The elements of a typed vector.
template <class T>
class VectorBase
{
public:
    template <class V>
    void Sort(SPtr<V>& result, const Value& compare, V& vector);
};

namespace Instances {
namespace fl_vec {

class Vector_String
{
public:
    void sort(SPtr<fl_vec::Vector_String>& result, const Value& compare);

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    VectorBase<Ptr<ASStringNode>> elements;
};

// src: STRING "sort" (method of the ActionScript class __AS3__.vec.Vector_String)
void Vector_String::sort(SPtr<fl_vec::Vector_String>& result, const Value& comparefn)
{
    elements.Sort(result, comparefn, *this);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3sort

// @f4 0x1422be1c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:269
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3sort {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_double { public: unsigned char unknown[0x40]; VectorBase<double> elements; };
}}}}}

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3sort(Scaleform::GFx::AS3::Instances::fl_vec::Vector_double* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>& result, const Scaleform::GFx::AS3::Value& comparefn)
{
    self->elements.Sort(result, comparefn, *self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3sort
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be1d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:269
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3sort {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_int { public: unsigned char unknown[0x40]; VectorBase<long> elements; };
}}}}}

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3sort(Scaleform::GFx::AS3::Instances::fl_vec::Vector_int* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>& result, const Scaleform::GFx::AS3::Value& comparefn)
{
    self->elements.Sort(result, comparefn, *self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3sort
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be1e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:270
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3sort {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_object { public: unsigned char unknown[0x40]; VectorBase<Value> elements; };
}}}}}

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3sort(Scaleform::GFx::AS3::Instances::fl_vec::Vector_object* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>& result, const Scaleform::GFx::AS3::Value& comparefn)
{
    self->elements.Sort(result, comparefn, *self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3sort
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be1f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:269
#pragma push_macro("F4_VECTOR_BASE_DECL")
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3sort {
#ifndef F4_VECTOR_BASE_DECL
#define F4_VECTOR_BASE_DECL
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
template<class T> class SPtr;
template<class T> class VectorBase
{
public:
    template<class V> void Sort(SPtr<V>&, const Value&, V&);
};
}}}
#endif
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_uint { public: unsigned char unknown[0x40]; VectorBase<unsigned long> elements; };
}}}}}

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3sort(Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint* self, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>& result, const Scaleform::GFx::AS3::Value& comparefn)
{
    self->elements.Sort(result, comparefn, *self);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3sort
#pragma pop_macro("F4_VECTOR_BASE_DECL")

// @f4 0x1422be200  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:275
void Scaleform_GFx_AS3_VectorBase_Splice_Ptr(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3splice(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    Scaleform_GFx_AS3_VectorBase_Splice_Ptr((char*)pThis + 0x40, pResult, argc, argv, pThis);
}

// @f4 0x1422be220  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:275
void Scaleform_GFx_AS3_VectorBase_Splice_double(void* pVectorBase, void* pResult, unsigned int argc, const void* argv, void* pSelf);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3splice(void* pThis, void* pResult, unsigned int argc, const void* argv)
{
    Scaleform_GFx_AS3_VectorBase_Splice_double((char*)pThis + 0x40, pResult, argc, argv, pThis);
}

// @f4 0x1422be240  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:275
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3splice {
// src: REASONED 0x1422be240 — the wrapper adjusts to its typed vector base subobject
// at 0x40; the 2019 PDB record for this address sits one slot away.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Splice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3splice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::AS3splice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_int>(result, argc, argv, *this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3splice

// @f4 0x1422be260  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:276
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3splice {
// src: PC_PDB_2019 0x1422be260
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3splice
// Forwards the AS3 splice request to the vector base member of the instance.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class Value
    {
    public:
        unsigned long Flags;            // 0x00
        unsigned __int64 m_bonus[3];    // 0x08
    };

    template <typename T>
    class VectorBase
    {
    public:
        template <typename T_OBJECT>
        void Splice(Value& result, unsigned int argc, Value const* const argv, T_OBJECT& object);
    };

    namespace Instances
    {
    namespace fl_vec
    {
        class Vector_object
        {
        public:
            void AS3splice(Value& result, unsigned int argc, Value const* const argv);

        private:
            unsigned char m_inheritedState[0x40];
            VectorBase<Value> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3splice(Scaleform::GFx::AS3::Value& result, unsigned int argc, Scaleform::GFx::AS3::Value const* const argv)
{
    V.Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>(result, argc, argv, *this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3splice

// @f4 0x1422be280  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:275
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3splice {
// src: PC_PDB_2019 0x1422be280

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

// The vector algorithms live in the typed base; the instance class keeps its own
// subobject ahead of it. Neither type is described by the shared headers.
template <typename T>
class VectorBase
{
public:
    template <typename U>
    void Splice(Value& result, unsigned int argc, const Value* const argv, U& self);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3splice(Value& result, unsigned int argc, const Value* const argv);

private:
    unsigned char m_instanceState[0x40];
    VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::AS3splice(
    Value& result, unsigned int argc, const Value* const argv)
{
    m_base.Splice<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>(result, argc, argv, *this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3splice

// @f4 0x1422be3c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:182
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3toLocaleString {
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class ASString
{
public:
    ASString() throw() {}
    ASString(const ASString& o) throw() : pNode(o.pNode) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASString& operator=(const ASString& o) throw()
    {
        ASStringNode* node = o.pNode;
        ++node->RefCount;
        ASStringNode* old = pNode;
        if (--old->RefCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }
    ASStringNode* pNode;
};

namespace AS3 {

struct StringManager
{
    char pad[0x70];
    ASString comma;     // 0x70
};

class VM
{
public:
    char pad0[0x10];
    StringManager* pStringManager;      // 0x10
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM;                            // 0x80
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const throw();
};

namespace Instances {

namespace fl {
class Object
{
public:
    virtual ~Object();
    char pad08[0x20];
    Traits* pTraits;                    // 0x28
    char pad30[0x10];
};
}

namespace fl_vec {

class Vector_object : public fl::Object
{
public:
    void AS3toLocaleString(ASString& result);
    ArrayBase V;                        // 0x40
};

// src: PC_PDB_2019 0x1422be3c0
void Vector_object::AS3toLocaleString(ASString& result)
{
    VM& vm = *pTraits->pVM;
    result = V.ToString(vm.pStringManager->comma);
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3toLocaleString

// @f4 0x1422be480  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:175
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3toString {
// src: reasoned 0x1422be480
struct ASStringNode { char pad[0x18]; int RefCount; void Scaleform_GFx_ASStringNode_ReleaseNode(); };
struct ASString { ASStringNode* pNode; };
struct Holder2 { char pad[0x10]; char* h; };
struct Vm_x { char pad[0x80]; Holder2* h; };
struct ArrayBase_x;
ASString* Scaleform_GFx_AS3_ArrayBase_ToString(const ArrayBase_x* ab, ASString* ret, const ASString* sep);
struct ArrayBase_x { char b; };
struct Vector_String {
    char pad[0x28]; Vm_x* vm28; char pad2[0x40 - 0x30]; ArrayBase_x V;
    void AS3toString(ASString* result);
};
void Vector_String::AS3toString(ASString* result)
{
    ASString tmp;
    ASString* r = Scaleform_GFx_AS3_ArrayBase_ToString(&V, &tmp, (const ASString*)(vm28->h->h + 0x70));
    ASStringNode* n = r->pNode;
    n->RefCount++;
    ASStringNode* old = result->pNode;
    if (--old->RefCount == 0) old->Scaleform_GFx_ASStringNode_ReleaseNode();
    result->pNode = n;
    ASStringNode* t = tmp.pNode;
    if (--t->RefCount == 0) t->Scaleform_GFx_ASStringNode_ReleaseNode();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3toString

// @f4 0x1422be540  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:175
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3toString {
// src: reasoned 0x1422be540
struct ASStringNode { char pad[0x18]; int RefCount; void Scaleform_GFx_ASStringNode_ReleaseNode(); };
struct ASString { ASStringNode* pNode; };
struct Holder2 { char pad[0x10]; char* h; };
struct Vm_x { char pad[0x80]; Holder2* h; };
struct ArrayBase_x;
ASString* Scaleform_GFx_AS3_ArrayBase_ToString(const ArrayBase_x* ab, ASString* ret, const ASString* sep);
struct ArrayBase_x { char b; };
struct Vector_int {
    char pad[0x28]; Vm_x* vm28; char pad2[0x40 - 0x30]; ArrayBase_x V;
    void AS3toString(ASString* result);
};
void Vector_int::AS3toString(ASString* result)
{
    ASString tmp;
    ASString* r = Scaleform_GFx_AS3_ArrayBase_ToString(&V, &tmp, (const ASString*)(vm28->h->h + 0x70));
    ASStringNode* n = r->pNode;
    n->RefCount++;
    ASStringNode* old = result->pNode;
    if (--old->RefCount == 0) old->Scaleform_GFx_ASStringNode_ReleaseNode();
    result->pNode = n;
    ASStringNode* t = tmp.pNode;
    if (--t->RefCount == 0) t->Scaleform_GFx_ASStringNode_ReleaseNode();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3toString

// @f4 0x1422be600  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:175
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3toString {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    int32_t refCount;                   // 0x18
    void ReleaseNode() throw();
};

class ASString
{
public:
    ASString(const ASString& other) throw() : pNode(other.pNode) { ++pNode->refCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->refCount == 0)
            node->ReleaseNode();
    }
    ASString& operator=(const ASString& other) throw()
    {
        ASStringNode* node = other.pNode;
        ++node->refCount;
        ASStringNode* old = pNode;
        if (--old->refCount == 0)
            old->ReleaseNode();
        pNode = node;
        return *this;
    }

    ASStringNode* pNode;
};

struct StringManager { char pad[0x70]; ASString Comma; };
struct VMImpl { char pad[0x10]; StringManager* pStringManager; };
struct VMHolder { char pad[0x80]; VMImpl* pVM; };

namespace AS3 {

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const throw();
};

template <class T>
class VectorBase : public ArrayBase { };

namespace Instances {

class Object
{
public:
    char pad[0x28];
    VMHolder* pTraits;                  // 0x28
    char pad30[0x10];
};

namespace fl_vec {

class Vector_uint : public Object
{
public:
    VectorBase<unsigned long> V;        // 0x40
    char pad[0x38];
    void AS3toString(ASString& result) throw();
};

// src: PC_PDB_2019 0x1422be600
void Vector_uint::AS3toString(ASString& result) throw()
{
    result = V.ToString(pTraits->pVM->pStringManager->Comma);
}

} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3toString

// @f4 0x1422be6f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:225
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3unshift {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value;
}}}
void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* v);   // Value::ReleaseInternal (unnamed)
namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { class Traits; }
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kSNodeIDX, kThunk, kVTableInd, kThunkFunction, kKindMask = 0x1f };
    union V {
        V() {}
        V(uint32_t v) { VU = v; }
        double VNumber;
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void Release() {
        if (IsRefCounted()) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
    void SetUInt32(uint32_t v) {
        Release();
        SetKind(kUInt);
        value = V(v);
    }
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
class VM {
public:
    const ClassTraits::Traits& GetClassTraitsNumber() const { return *TraitsNumber; }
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    ClassTraits::Traits* TraitsNumber;   // 1f8
};
class Traits {
public:
    VM& GetVM() const { return *pVM; }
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
    VM* pVM;   // 80
};
template <class T>
class VectorBase {
public:
    void Unshift(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr);
    size_t GetSize() const { return Size; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    T* Data;       // 18
    size_t Size;   // 20
};
class Object {
public:
    virtual ~Object();
    VM& GetVM() const { return pTraits->GetVM(); }
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;   // 28
    uint64_t unk30;
    uint64_t unk38;
};
namespace Instances { namespace fl_vec {
class Vector_double : public Object {
public:
    void AS3unshift(Value& result, unsigned argc, const Value* const argv);
    VectorBase<double> V;   // 40
};
}}
}}}

using namespace Scaleform::GFx::AS3;
using namespace Scaleform::GFx::AS3::Instances::fl_vec;

// src: PC_PDB_2019 0x1422be6f0
void Vector_double::AS3unshift(Value& result, unsigned argc, const Value* const argv) {
    V.Unshift(argc, argv, GetVM().GetClassTraitsNumber());
    result.SetUInt32(static_cast<uint32_t>(V.GetSize()));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3unshift

// @f4 0x1422be780  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:225
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3unshift {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    namespace ClassTraits
    {
        class Traits;
    }

    class Value
    {
    public:
        union VU
        {
            uint32_t VUInt;
            struct
            {
                void* first;
                void* second;
            } VS;
        };

        union
        {
            uint32_t Flags;
            struct
            {
                uint32_t kind : 5;
                uint32_t unused : 4;
                uint32_t weakRef : 1;
                uint32_t rest : 22;
            } bits;
        };
        uint64_t Bonus;
        VU value;

        int GetKind() const { return bits.kind; }
        bool IsRefCounted() const { return GetKind() > 9; }
        bool IsWeakRef() const { return bits.weakRef != 0; }

        void Release()
        {
            if (IsRefCounted())
            {
                if (IsWeakRef())
                    ReleaseWeakRef();
                else
                    Scaleform_GFx_AS3_Value_ReleaseInternal();
            }
        }

        void SetUInt32(uint32_t v)
        {
            Release();
            Flags = (Flags & ~0x1cu) | 3;
            VU number;
            number.VUInt = v;
            value = number;
        }

    private:
        void ReleaseWeakRef();
        void Scaleform_GFx_AS3_Value_ReleaseInternal();
    };

    template <class T>
    class VectorBase
    {
    public:
        const void* const* vtable;
        bool Fixed;
        void* unk10;
        T* Data;
        uint64_t Size;
        uint64_t Policy;
        void* pHeap;

        uint64_t GetSize() const { return Size; }
        void Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& traits);
    };

    class VM;

    // The class traits for int live at +0x200 in the VM.
    inline const ClassTraits::Traits& GetClassTraitsSInt(const VM& vm)
    {
        return **reinterpret_cast<ClassTraits::Traits* const*>(reinterpret_cast<const char*>(&vm) + 0x200);
    }

    class Traits
    {
    public:
        const void* const* vtable;

        // The owning VM is stored at +0x80.
        VM& GetVM() const { return **reinterpret_cast<VM* const*>(reinterpret_cast<const char*>(this) + 0x80); }
    };

namespace Instances
{
namespace fl
{
    class Object
    {
    public:
        const void* const* vtable;
        void* unk08;
        void* unk10;
        void* unk18;
        uint32_t RefCount;
        Traits* pTraits;
        void* unk30;
        void* unk38;

        VM& GetVM() const { return pTraits->GetVM(); }
    };
}

namespace fl_vec
{
    class Vector_int : public fl::Object
    {
    public:
        VectorBase<long> V;

        void AS3unshift(Value& result, unsigned int argc, const Value* const argv);
    };

    // Inserts the arguments at the front of the vector and returns the new length.
    // src: PC_PDB_2019 0x1422be780
    void Vector_int::AS3unshift(Value& result, unsigned int argc, const Value* const argv)
    {
        V.Unshift(argc, argv, GetClassTraitsSInt(GetVM()));
        result.SetUInt32(static_cast<uint32_t>(V.GetSize()));
    }
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3unshift

// @f4 0x1422be810  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:226
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3unshift {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace ClassTraits
{
class Traits;
}

struct TraitsLink2
{
    unsigned char m_pad_0000[0xd0];         // +0x00
    ClassTraits::Traits* m_pTraits;         // +0xd0
};

struct TraitsLink1
{
    unsigned char m_pad_0000[0x28];         // +0x00
    TraitsLink2* m_pLink;                   // +0x28
};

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
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

template <class T>
class VectorBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
    unsigned __int64 m_uiSize;              // +0x20
};

namespace Instances
{
namespace fl_vec
{
class Vector_object
{
public:
    void AS3unshift(Value& result, unsigned int argc, const Value* const argv);

    unsigned char m_pad_0000[0x28];         // +0x00
    TraitsLink1* m_pTraitsLink;             // +0x28
    unsigned char m_pad_0030[0x10];         // +0x30
    VectorBase<Scaleform::GFx::AS3::Value> V; // +0x40
};
}
}
}
}
}

extern "C" void* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(void* apTraits);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Unshift(void* apVector, unsigned int argc, const void* apValues, const void* apTraits);

// src: PC_PDB_2019 0x1422be810
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::AS3unshift(
    Scaleform::GFx::AS3::Value& result, unsigned int argc, const Scaleform::GFx::AS3::Value* const argv)
{
    void* pConstructor = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(m_pTraitsLink);
    const Scaleform::GFx::AS3::ClassTraits::Traits* pTraits =
        reinterpret_cast<Scaleform::GFx::AS3::TraitsLink2*>(
            reinterpret_cast<Scaleform::GFx::AS3::TraitsLink1*>(pConstructor)->m_pLink)->m_pTraits;
    Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Unshift(&V, argc, argv, pTraits);
    const unsigned __int64 uiSize = V.m_uiSize;
    if ((result.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(result.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&result);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&result);
    }
    result.Flags &= 0xffffffe3;
    result.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = static_cast<unsigned int>(uiSize);
    result.value = temp;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3unshift

// @f4 0x1422be980  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:362
namespace ns_Scaleform_GFx_AS3_VectorBase_long_Append_AS3_Obj_Vec_All {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat> struct AllocatorDH {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, int N, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, N>, SizePolicy>
{
    void* pHeap;        // 0x18

    unsigned int GetSize() const { return (unsigned int)this->Size; }

    void PushBack(const T& val)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, oldSize + 1);
        T* slot = this->Data + this->Size - 1;
        if (slot)
            *slot = val;
    }
};

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    void Append(const VectorBase<T>& other);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422be980
template <class T>
void VectorBase<T>::Append(const VectorBase<T>& other)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed)
    {
        for (UPInt i = 0; i < other.ValueA.GetSize(); ++i)
            ValueA.PushBack(other.ValueA.Data[i]);
    }
}

template void VectorBase<long>::Append(const VectorBase<long>& other);

} } }
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_Append_AS3_Obj_Vec_All

// @f4 0x1422bef40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:362
namespace ns_Scaleform_GFx_AS3_VectorBase_Append_AS3_Obj_Vec_All {
namespace Scaleform {

namespace GFx { struct ASStringNode; }

template <class T>
class Ptr
{
public:
    Ptr(const Ptr& other)
    {
        if (other.pObject)
            other.pObject->RefCount++;
        pObject = other.pObject;
    }

    T* pObject;
};

typedef unsigned __int64 UPInt;

template <class T, int Stat> struct AllocatorDH {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);
};

template <class T, int N, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, N>, SizePolicy>
{
    void* pHeap;        // 0x18

    unsigned int GetSize() const { return (unsigned int)this->Size; }

    void PushBack(const T& val)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, oldSize + 1);
        T* slot = this->Data + this->Size - 1;
        if (slot)
            new (slot) T(val);
    }
};

namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eSecurityError = 0x466 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw()
        {
            ASStringNode* node = Message;
            if (--node->RefCount == 0)
                node->ReleaseNode();
        }
        int ID;
        ASStringNode* Message;   // 0x08
    };

    void ThrowSecurityError(const Error& err) throw();
};

class ArrayBase
{
public:
    char pad[8];
    bool Fixed;     // 0x08
    VM* pVM;        // 0x10
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    void Append(const VectorBase<T>& other);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422bef40
template <class T>
void VectorBase<T>::Append(const VectorBase<T>& other)
{
    if (Fixed)
    {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eSecurityError, vm));
    }
    if (!Fixed)
    {
        for (UPInt i = 0; i < other.ValueA.GetSize(); ++i)
            ValueA.PushBack(other.ValueA.Data[i]);
    }
}

template void VectorBase<Ptr<ASStringNode> >::Append(const VectorBase<Ptr<ASStringNode> >& other);

} } }
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Append_AS3_Obj_Vec_All

// @f4 0x1422bf410  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:362
namespace ns_Scaleform_GFx_AS3_ArrayBase_Append_uint {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;

// src: Type and ReleaseNode from the symbol map. Fields describe string storage and ownership.
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    int RefCount;

    void ReleaseNode(); // src: PC_PDB_2019 0x1421aca00

    void Release() // src: PC_PDB_2019 0x1420c65c0
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }

private:
    ASStringNode* pNode; // src: The string owns a reference to its interned node.
};

namespace AS3
{
class Object;
class Namespace;

namespace ClassTraits
{
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const; // src: PC_PDB_2019 0x1420b4e80
};
}

// src: PC_PDB_2019 Value layout. Union alternatives describe the stored references and scalar values.
class Value
{
    union Extra
    {
        Object* Closure;
        Namespace* Ns;
    };

    union VU
    {
        double Number;
        Object* Obj;
        ASStringNode* Str;
        struct
        {
            void* Method;
            Object* Receiver;
        } Callable;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

class VM
{
public:
    enum ErrorID
    {
        kCheckTypeFailedError = 1034, // src: AS3 type coercion error number.
        kVectorFixedError = 1126     // src: AS3 fixed vector length error number.
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm); // src: PC_PDB_2019 0x14205fb80

    private:
        ErrorID ID;      // src: The constructor receives the error identifier.
        ASString Message; // src: The error owns its formatted message.
    };

    const ClassTraits::Traits& GetClassTraits(const Value& value) const; // src: PC_PDB_2019 0x1420a3550
    void ThrowSecurityError(const Error& error) throw(); // src: PC_PDB_2019 0x1420d87c0
    // Q14: The error is reported through the VM without unwinding.
    void ThrowUninitializedError(const Error& error) throw(); // src: PC_PDB_2019 0x1420d8800
};

// src: CheckResult is the return type of the ArrayBase validation methods.
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result; // src: The value records whether validation succeeded.
};

// src: PC_PDB_2019 ArrayBase layout and VectorBase virtual overrides.
class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned long GetArraySize() const = 0;
    virtual void GetValue(unsigned long index, Value& value) const = 0;
    virtual void GetValueUnsafe(unsigned long index, Value& value) const = 0;

    void Append(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr);

protected:
    virtual void PushBackValueUnsafe(const Value& value) = 0;

public:
    bool CanChangeLength() const;
    bool CheckArgumentTypes(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const;

private:
    bool Fixed;
    VM& VMRef;
};

// src: Reports whether changing the vector length is allowed.
inline bool ArrayBase::CanChangeLength() const
{
    if (Fixed)
    {
        VM& vm = VMRef;
        vm.ThrowSecurityError(VM::Error(VM::kVectorFixedError, vm));
    }
    return !Fixed;
}

// src: Validates all arguments against the vector's element type.
__forceinline bool ArrayBase::CheckArgumentTypes(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
{
    for (unsigned int index = 0; index < argc; ++index)
    {
        if (!tr.IsParentTypeOf(VMRef.GetClassTraits(argv[index])))
        {
            VM& vm = VMRef;
            vm.ThrowUninitializedError(VM::Error(VM::kCheckTypeFailedError, vm));
            return false;
        }
    }
    return true;
}

// src: PC_PDB_2019 0x1422bf410
void ArrayBase::Append(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (CanChangeLength() && CheckResult(CheckArgumentTypes(argc, argv, tr)))
    {
        const Value* arg = argv;
        for (size_t remaining = argc; remaining != 0; --remaining, ++arg)
            PushBackValueUnsafe(*arg);
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_Append_uint

// @f4 0x1422bf600  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:397
namespace ns_Scaleform_GFx_AS3_ArrayBase_AppendCoerce_AS3_Obj_Vec_All {
struct Value
{
    uint32_t flags;
    uint64_t data;
    uint64_t unk10;
    uint64_t unk18;
};

struct ErrorNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Error
{
    void* unk00;
    ErrorNode* node;
};

struct VM
{
};

Error* Scaleform_GFx_AS3_VM_Error_ctor(Error* error, uint32_t id, VM& vm);
void Scaleform_GFx_AS3_VM_ThrowRangeError(VM* vm, const Error* error);
void Scaleform_GFx_AS3_VM_ThrowTypeError(VM* vm, const Error* error);
void Scaleform_GFx_ASStringNode_ReleaseNode(ErrorNode* node);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);

static inline void ReleaseValue(Value* value)
{
    uint32_t flags = value->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        if (((uint8_t)(flags >> 9) & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(value);
    }
}

struct Array
{
    virtual void unk00() = 0;
    virtual uint32_t unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(Value* value) = 0;

    bool fixed;
    VM* vm;
};

struct ArrayBase
{
    virtual void unk00() = 0;
    virtual uint32_t unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18(uint32_t index, Value* value) = 0;
};

struct Traits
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
    virtual bool unk58(const Value* input, Value* output) = 0;
};

// src: PC_PDB_2019 0x1422bf600
void Scaleform_GFx_AS3_ArrayBase_AppendCoerce_AS3_Obj_Vec_All(Array* arr, ArrayBase* tr, Traits* coercer)
{
    if (arr->fixed)
    {
        VM* vm = arr->vm;
        Error error;
        Scaleform_GFx_AS3_VM_ThrowRangeError(vm, Scaleform_GFx_AS3_VM_Error_ctor(&error, 0x466, *vm));
        ErrorNode* node = error.node;
        if (--node->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
    if (!arr->fixed)
    {
        uint32_t count = tr->unk08();
        uint32_t index = 0;
        while (index < count)
        {
            Value r;
            Value v;
            r.flags = 0;
            r.data = 0;
            v.flags = 0;
            v.data = 0;
            tr->unk18(index, &v);
            if (!coercer->unk58(&v, &r))
            {
                VM* vm = arr->vm;
                Error error;
                Scaleform_GFx_AS3_VM_ThrowTypeError(vm, Scaleform_GFx_AS3_VM_Error_ctor(&error, 0x40a, *vm));
                ErrorNode* node = error.node;
                if (--node->refCount == 0)
                    Scaleform_GFx_ASStringNode_ReleaseNode(node);
                ReleaseValue(&v);
                ReleaseValue(&r);
                return;
            }
            arr->unk20(&r);
            ReleaseValue(&v);
            ReleaseValue(&r);
            ++index;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_AppendCoerce_AS3_Obj_Vec_All

// @f4 0x1422bf930  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:416
namespace ns_Scaleform_GFx_AS3_ArrayBase_AppendCoerce_Value {
// src: PC_PDB_2019 0x1422bf930 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, enum values, helpers, template arguments)
namespace Scaleform
{
    template <class T> class Ptr;

    namespace GFx
    {
        struct ASStringNode;

        namespace AS3
        {
            class Object;
            class VM;

            // src: PDB 1.10.155 (enum value)
            enum BuiltinTraitsType
            {
                Traits_Vector_object = 11
            };

            // src: PDB 1.10.155 (members, GetTraitsType, IsClassTraits)
            class Traits
            {
            public:
                BuiltinTraitsType GetTraitsType() const { return TraitsType; }
                bool IsClassTraits() const { return (Flags & 0x20) != 0; }

                uint8_t unknown000[0x70];
                __int64 Flags;
                BuiltinTraitsType TraitsType;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, IsParentTypeOf)
                class Traits : public AS3::Traits
                {
                public:
                    bool IsParentTypeOf(const Traits& other) const;
                };

                namespace fl
                {
                    class Array : public Traits
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_int : public Traits
                    {
                    };

                    class Vector_uint : public Traits
                    {
                    };

                    class Vector_double : public Traits
                    {
                    };

                    class Vector_String : public Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, GetObject)
            class Value
            {
            public:
                union V1U
                {
                    Object* VObj;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Object* GetObject() const { return value.VS._1.VObj; }

                unsigned long Flags;
                uint8_t unknown004[0xc];
                VU value;
            };

            // src: PDB 1.10.155 (members, GetClassTraits, class traits getters, IsException)
            class VM
            {
            public:
                const ClassTraits::Traits& GetClassTraits(const Value& value) const;

                const ClassTraits::fl::Array& GetClassTraitsArray() const { return *TraitsArray; }
                const ClassTraits::fl_vec::Vector_int& GetClassTraitsVectorSInt() const { return *TraitsVector_int; }
                const ClassTraits::fl_vec::Vector_uint& GetClassTraitsVectorUInt() const { return *TraitsVector_uint; }
                const ClassTraits::fl_vec::Vector_double& GetClassTraitsVectorNumber() const { return *TraitsVector_Number; }
                const ClassTraits::fl_vec::Vector_String& GetClassTraitsVectorString() const { return *TraitsVector_String; }

                bool IsException() const { return HandleException; }

                uint8_t unknown000[0xa8];
                bool HandleException;
                uint8_t unknown0a9[0x16f];
                SPtr<ClassTraits::fl::Array> TraitsArray;
                uint8_t unknown220[0x18];
                SPtr<ClassTraits::fl_vec::Vector_int> TraitsVector_int;
                SPtr<ClassTraits::fl_vec::Vector_uint> TraitsVector_uint;
                SPtr<ClassTraits::fl_vec::Vector_double> TraitsVector_Number;
                SPtr<ClassTraits::fl_vec::Vector_String> TraitsVector_String;
            };

            // src: PDB 1.10.155 (layout)
            class Object
            {
                uint8_t unknown000[0x40];
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };

                    class Array : public Object
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (slot, members, GetVM, AppendCoerce)
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();

                VM& GetVM() const { return VMRef; }

                bool AppendCoerce(const Value& value, const ClassTraits::Traits& tr);
                void AppendCoerce(const ArrayBase& other, const ClassTraits::Traits& tr);
                void AppendCoerce(const Instances::fl::Array& array, const ClassTraits::Traits& tr);

                bool Fixed;
                VM& VMRef;
            };

            // src: PDB 1.10.155 (base, size)
            template <class T>
            class VectorBase : public ArrayBase
            {
                uint8_t unknown018[0x20];
            };

            namespace Instances
            {
                namespace fl_vec
                {
                    // src: PDB 1.10.155 (base, member V, GetArrayBase)
                    class Vector_int : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<long> V;
                    };

                    class Vector_uint : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<unsigned long> V;
                    };

                    class Vector_double : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<double> V;
                    };

                    class Vector_String : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<Ptr<ASStringNode> > V;
                    };

                    class Vector_object : public fl::Object
                    {
                    public:
                        const ArrayBase& GetArrayBase() const { return V; }

                        VectorBase<Value> V;
                    };
                }
            }

            bool ArrayBase::AppendCoerce(const Value& value, const ClassTraits::Traits& tr)
            {
                VM& vm = GetVM();
                const ClassTraits::Traits& valueTraits = vm.GetClassTraits(value);

                if (valueTraits.IsParentTypeOf(vm.GetClassTraitsArray()))
                {
                    // the value is an Array
                    AppendCoerce(*static_cast<Instances::fl::Array*>(value.GetObject()), tr);
                    return !GetVM().IsException();
                }

                // the value is one of the vectors
                const ArrayBase* source = 0;
                if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorSInt()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_int*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorUInt()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_uint*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorNumber()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_double*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.IsParentTypeOf(vm.GetClassTraitsVectorString()))
                {
                    source = &static_cast<Instances::fl_vec::Vector_String*>(value.GetObject())->GetArrayBase();
                }
                else if (valueTraits.GetTraitsType() == Traits_Vector_object && valueTraits.IsClassTraits())
                {
                    source = &static_cast<Instances::fl_vec::Vector_object*>(value.GetObject())->GetArrayBase();
                }

                if (source)
                {
                    AppendCoerce(*source, tr);
                    return !vm.IsException();
                }

                return false;
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_AppendCoerce_Value

// @f4 0x1422bfaa0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.h:117
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AppendCoerce {
struct Vector_object;
struct Object2;
struct Object3;

struct Vector_object
{
    uint8_t pad0[0x28];
    void* m28; // +0x28
    uint8_t pad30[0x10];
    unsigned char m40; // +0x40
    void AppendCoerce(void* apArg2);
};

struct Object2
{
    uint8_t pad0[0x28];
    Object3* m28; // +0x28
};

struct Object3
{
    uint8_t pad0[0xd0];
    void* md0; // +0xd0
};

Object2* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(void*, void*);
void Scaleform_GFx_AS3_ArrayBase_AppendCoerce_Value(void*, void*, void*);

void Vector_object::AppendCoerce(void* v)
{
    Scaleform_GFx_AS3_ArrayBase_AppendCoerce_Value(&m40, v, ((Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(m28, v))->m28)->md0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AppendCoerce

// @f4 0x1422bfb00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector.cpp:104
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_ApplyTypeArgs {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    char pad[0x18];
    unsigned long RefCount;
    void ReleaseNode() throw();
    void Release() throw() { if (--RefCount == 0) ReleaseNode(); }
};

namespace AS3 {

class VM;
class Object;

class Value {
public:
    unsigned long Flags;
    unsigned long pad;
    union BonusU
                {
                    struct WeakProxy* pWeakProxy;
                    void* pPtr;
                } Bonus;
    Object* pObject;
    void* pad2;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsObject() const { return (Flags & 0x1f) == 13; }
    bool IsNull() const
    {
        unsigned long kind = Flags & 0x1f;
        return (kind - 12 <= 3 || kind == 10) && pObject == 0;
    }
    bool IsNullOrUndefined() const { return IsUndefined() || IsNull(); }
};

class Traits {
public:
    char pad[0x100];
};

namespace ClassTraits {
class Traits {
public:
    char pad[0xc8];
    AS3::Traits* pInstanceTraits;
};
}

class Object {
public:
    char pad[0x28];
    ClassTraits::Traits* pTraits;
    char pad2[0x40 - 0x30];
};

class Class : public Object {
public:
    char pad3[0x50 - 0x40];
};

namespace Classes {
namespace fl_vec {
class Vector_uint : public Class {
public:
    char pad4[0x8];
};
}
}

class VM {
public:
    enum ErrorID { eWrongTypeArgCount = 0x468, eTypeAppOfNonType = 0x453 };
    class Error {
    public:
        int ID;
        ASStringNode* Msg;
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { Msg->Release(); }
    };
    void ThrowUninitializedError(const Error& e) throw();
    Classes::fl_vec::Vector_uint& GetClassVectorUInt() const throw();

    char pad[0x1d8];
    ClassTraits::Traits* TraitsObject;
    char pad1[0x1f8 - 0x1e0];
    ClassTraits::Traits* TraitsNumber;
    ClassTraits::Traits* TraitsInt;
    ClassTraits::Traits* TraitsUInt;
    ClassTraits::Traits* TraitsString;
};

class Traits2 { public: char pad[0x80]; VM* pVM; };

namespace Classes {
namespace fl_vec {

class VectorX : public Class {
public:
    // Vector::ApplyTypeArgs (a private class named Vector is refused by Q5)
    Class& Scaleform_GFx_AS3_Classes_fl_vec_Vector_ApplyTypeArgs(unsigned int argc, const Value* argv) throw();
    // Vector::Resolve2Vector (a private class named Vector is refused by Q5)
    const ClassTraits::Traits& Scaleform_GFx_AS3_Classes_fl_vec_Vector_Resolve2Vector(const ClassTraits::Traits& elem) const throw();
};

}
}
}
}
}

using namespace Scaleform::GFx::AS3;

Class& Scaleform_GFx_AS3_VM_GetClassVectorSInt(VM* vm) throw();
Class& Scaleform_GFx_AS3_VM_GetClassVectorNumber(VM* vm) throw();
Class& Scaleform_GFx_AS3_VM_GetClassVectorString(VM* vm) throw();
Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(Traits* t) throw();

struct VMHolder { char pad[0x28]; Traits2* pTraits; };

// src: PC_PDB_2019 0x1422bfb00
Class& Classes::fl_vec::VectorX::Scaleform_GFx_AS3_Classes_fl_vec_Vector_ApplyTypeArgs(unsigned int argc, const Value* argv) throw()
{
    if (argc != 1) {
        VM& vm = *((VMHolder*)this)->pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eWrongTypeArgCount, vm));
        return *this;
    }
    const Value& arg = argv[0];
    if (!arg.IsObject() && !arg.IsNullOrUndefined()) {
        VM& vm = *((VMHolder*)this)->pTraits->pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eTypeAppOfNonType, vm));
        return *this;
    }
    Class* elem;
    if (arg.IsNullOrUndefined())
    {
        Traits* it = ((VMHolder*)this)->pTraits->pVM->TraitsObject->pInstanceTraits;
        elem = &Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(it);
    }
    else
        elem = (Class*)arg.pObject;
    ClassTraits::Traits* tr = elem->pTraits;
    VM* v = ((VMHolder*)this)->pTraits->pVM;
    if (tr == v->TraitsInt)
        return Scaleform_GFx_AS3_VM_GetClassVectorSInt(v);
    if (tr == v->TraitsUInt)
        return v->GetClassVectorUInt();
    if (tr == v->TraitsNumber)
        return Scaleform_GFx_AS3_VM_GetClassVectorNumber(v);
    if (tr == v->TraitsString)
        return Scaleform_GFx_AS3_VM_GetClassVectorString(v);
    return Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(Scaleform_GFx_AS3_Classes_fl_vec_Vector_Resolve2Vector(*tr).pInstanceTraits);
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_ApplyTypeArgs

// @f4 0x1422bfc90  Scaleform/gfx/as3/as3_value.h:526
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_long {
// src: PC_PDB_2019 0x1422bfc90

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// The payload of a value; this assignment only writes the low word.
union VU
{
    unsigned int m_uint;
    unsigned __int64 m_words[2];
};

class Value
{
public:
    void AssignUnsafe(long v);

    unsigned long Flags;       // 0x00
    unsigned char m_unk008[8];  // 0x08
    VU value;                  // 0x10
};

void Value::AssignUnsafe(long v)
{
    Flags = (Flags & ~0x1dul) | 2ul;

    VU payload;
    payload.m_uint = (unsigned int)v;
    value = payload;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_long

// @f4 0x1422bfcc0  Scaleform/gfx/as3/as3_value.h:543
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_ulong {
// src: PC_PDB_2019 0x1422bfcc0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

// The payload of a value; this assignment only writes the low word.
union VU
{
    unsigned int m_uint;
    unsigned __int64 m_words[2];
};

class Value
{
public:
    void AssignUnsafe(unsigned long v);

    unsigned long Flags;       // 0x00
    unsigned char m_unk008[8];  // 0x08
    VU value;                  // 0x10
};

void Value::AssignUnsafe(unsigned long v)
{
    Flags = (Flags & ~0x1cul) | 3ul;

    VU payload;
    payload.m_uint = (unsigned int)v;
    value = payload;
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_ulong

// @f4 0x1422bfcf0  Scaleform/gfx/as3/as3_value.h:579
namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_double {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;     // +0x00
    unsigned __int64 Bonus;  // +0x08

    union VU {
        VU(int v) : m_int(v) {}
        VU(unsigned v) : m_uint(v) {}
        VU(double v) : m_num(v) {}

        int m_int;
        unsigned int m_uint;
        double m_num;
        void* pV;
        unsigned char m_bytes[16];
    } value;   // +0x10

    void AssignUnsafe(double v);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422bfcf0
void Scaleform::GFx::AS3::Value::AssignUnsafe(double v)
{
    Flags = (Flags & ~0x1Bu) | 4u;
    value = v;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_AssignUnsafe_double

// @f4 0x1422c0660  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:265
namespace ns_Scaleform_GFx_AS3_ArrayBase_CheckCorrectType_Instances {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

namespace AS3 {

class Value;

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const throw();
};
}

class VM
{
public:
    enum ErrorID { eVectorTypeError = 0x40a };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

    void ThrowUninitializedError(const Error& err) throw();
    const ClassTraits::Traits& GetClassTraits(const Value& v) const throw();
};

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

namespace Impl {
class SparseArray
{
public:
    const Value& At(unsigned long long ind) const throw();
    unsigned long long GetSize() const { return Size; }
    unsigned long long Size;
};
}

namespace Instances { namespace fl {
class Array
{
public:
    char pad00[0x40];
    Impl::SparseArray SA;           // 0x40
};
}}

class ArrayBase
{
public:
    virtual void Dummy();
    CheckResult CheckCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const;

    bool Fixed;                     // 0x08
    VM& VMRef;                      // 0x10
};

// src: PC_PDB_2019 0x1422c0660
CheckResult ArrayBase::CheckCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const
{
    bool result = true;
    for (unsigned int i = 0; i < arr.SA.GetSize(); ++i)
    {
        const Value& v = arr.SA.At(i);
        if (!tr.IsParentTypeOf(VMRef.GetClassTraits(v)))
        {
            VM& vm = VMRef;
            vm.ThrowUninitializedError(VM::Error(VM::eVectorTypeError, vm));
            result = false;
            break;
        }
    }
    return CheckResult(result);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_CheckCorrectType_Instances

// @f4 0x1422c0850  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_long_AllocatorDH {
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

void Scaleform_ArrayBase_Clear_long_AllocatorDH(Object* object)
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
}   // namespace ns_Scaleform_ArrayBase_Clear_long_AllocatorDH

// @f4 0x1422c08b0  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_ulong_AllocatorDH {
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

void Scaleform_ArrayBase_Clear_ulong_AllocatorDH(Object* object)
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
}   // namespace ns_Scaleform_ArrayBase_Clear_ulong_AllocatorDH

// @f4 0x1422c0910  Scaleform/kernel/sf_array.h:457
namespace ns_Scaleform_ArrayBase_Clear_double {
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

void Scaleform_ArrayBase_Clear_double(Object* object)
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
}   // namespace ns_Scaleform_ArrayBase_Clear_double

// @f4 0x1422c0980  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:28
namespace ns_Scaleform_GFx_AS3_Impl_CompareAsStringInd_Compare {
namespace Scaleform
{

class String
{
public:
    static int CompareNoCase(const char* pstr1, const char* pstr2);
};

namespace GFx
{

// Reference-counted string node the AS strings point at; its first member is the character data.
class ASStringNode
{
public:
    char* pData;
};

class ASConstString
{
public:
    ASStringNode* pNode;

    const char* ToCStr() const { return pNode->pData; }
    unsigned    GetLength() const;
    int         LocaleCompare_CaseCheck(const char* pstr, size_t len, bool caseCheck) const;
};

class ASString : public ASConstString
{
};

namespace AS3
{
namespace Impl
{

class CompareAsStringInd
{
public:
    const bool Desc;
    const bool CaseInsensitive;
    const bool UseLocale;

private:
    int Compare(const ASString& a, const ASString& b) const;
};

// src: PC_PDB_2019 0x1422c0980
int CompareAsStringInd::Compare(const ASString& a, const ASString& b) const
{
    if (UseLocale)
    {
        // A locale comparison cannot be negated cheaply, so for descending order the two strings are swapped instead.
        if (Desc)
        {
            bool        caseCheck = !CaseInsensitive;
            const char* pstr = a.ToCStr();
            return b.LocaleCompare_CaseCheck(pstr, a.GetLength(), caseCheck);
        }
        bool        caseCheck = !CaseInsensitive;
        const char* pstr = b.ToCStr();
        return a.LocaleCompare_CaseCheck(pstr, b.GetLength(), caseCheck);
    }

    int result;
    if (CaseInsensitive)
        result = String::CompareNoCase(a.ToCStr(), b.ToCStr());
    else
        result = strcmp(a.ToCStr(), b.ToCStr());

    return Desc ? -result : result;
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_CompareAsStringInd_Compare

// @f4 0x1422c0e20  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:371
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_DeleteProperty {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned char m0;
};

struct Object2
{
    uint8_t pad0[0x58];
    unsigned char m58;
    uint8_t pad59[0x7];
    unsigned int m60;
};

struct Object3
{
    unsigned char m0;
};

extern "C" void Scaleform_GFx_AS3_Object_DeleteProperty(void*, void*, void*);
extern "C" Object* Scaleform_GFx_AS3_GetVectorInd_Multiname(void*, void*, void*);
extern "C" void Scaleform_ArrayBase_RemoveAt_ASStringNode(void*, unsigned __int64);

void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_DeleteProperty(Object2* apArg1, Object3* apArg2, void* prop_name)
{
    unsigned int ind;
    char tmp2;
    Object* check = Scaleform_GFx_AS3_GetVectorInd_Multiname(&tmp2, prop_name, &ind);
    if (check->m0 != 0)
    {
        unsigned int index = ind;
        if (index >= apArg1->m60)
        {
            apArg2->m0 = 0;
            return apArg2;
        }
        Scaleform_ArrayBase_RemoveAt_ASStringNode(&apArg1->m58, index);
        apArg2->m0 = 1;
        return apArg2;
    }
    Scaleform_GFx_AS3_Object_DeleteProperty(apArg1, apArg2, prop_name);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_DeleteProperty

// @f4 0x1422c0ec0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:371
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_DeleteProperty {
namespace Scaleform {

typedef size_t UPInt;
typedef unsigned long UInt32;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void* pHeap;
};

template <class ArrayDataType>
class ArrayBase {
public:
    UPInt GetSize() const { return Data.Size; }
    void RemoveAt(UPInt index);

    ArrayDataType Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {};

namespace GFx {
namespace AS3 {

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

class Multiname;

CheckResult GetVectorInd(const Multiname& prop_name, UInt32& ind);

class Object {
public:
    virtual ~Object();
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
};

template <class T>
class VectorBase {
public:
    UInt32 GetSize() const { return static_cast<UInt32>(V.GetSize()); }

    CheckResult RemoveAt(UInt32 ind) {
        if (ind >= GetSize()) {
            return false;
        }
        V.RemoveAt(ind);
        return true;
    }

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    ArrayDH<T> V;
};

namespace Instances {
namespace fl {
class Object : public AS3::Object {};
} // namespace fl

namespace fl_vec {
class Vector_double : public fl::Object {
public:
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    VectorBase<double> V;
};

// src: PC_PDB_2019 0x1422c0ec0
CheckResult Vector_double::DeleteProperty(const Multiname& prop_name) {
    UInt32 ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.RemoveAt(ind);
    }
    return fl::Object::DeleteProperty(prop_name);
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_DeleteProperty

// @f4 0x1422c0f60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:371
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_DeleteProperty {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    T* Data;
    uint32_t Size;
    uint32_t Pad;
    size_t Policy;
    void* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayData Data;

    void RemoveAt(size_t index);
};

namespace GFx {
namespace AS3 {

class Multiname;

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class Object {
public:
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    uint8_t Pad08[56];
};

template <class T>
class VectorBase {
public:
    uint8_t Pad00[24];
    ArrayBase<ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> > V;
};

namespace Instances {

namespace fl {

class Object : public AS3::Object {};

} // namespace fl

namespace fl_vec {

class Vector_int : public fl::Object {
public:
    virtual CheckResult DeleteProperty(const Multiname& prop_name);

    VectorBase<long> V;
};

// src: PC_PDB_2019 0x1422c0f60
CheckResult Vector_int::DeleteProperty(const Multiname& prop_name) {
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind >= V.V.Data.Size) {
            return false;
        }
        V.V.RemoveAt(ind);
        return true;
    }

    return AS3::Object::DeleteProperty(prop_name);
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_DeleteProperty

// @f4 0x1422c1000  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:388
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_DeleteProperty {
struct Target_1422c1000
{
    uint64_t unk00;
};

struct Object_1422c1000
{
    uint8_t unk00[0x58];
    Target_1422c1000 target;
    uint32_t count;
};

struct Key_1422c1000
{
    uint64_t unk00;
};

extern bool* Scaleform_GFx_AS3_GetVectorInd_Multiname(uint8_t* scratch, Key_1422c1000* key, uint32_t* value);
extern void Scaleform_ArrayBase_RemoveAt_Value(Target_1422c1000* target, uint64_t value);
extern void Scaleform_GFx_AS3_Object_DeleteProperty(Object_1422c1000* object, bool* out, Key_1422c1000* key);

bool* Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_DeleteProperty(Object_1422c1000* object, bool* out, Key_1422c1000* prop_name)
{
    uint8_t scratch;
    uint32_t ind;
    bool* found = Scaleform_GFx_AS3_GetVectorInd_Multiname(&scratch, prop_name, &ind);

    if (*found)
    {
        if (ind >= object->count)
        {
            *out = false;
            return out;
        }
        Scaleform_ArrayBase_RemoveAt_Value(&object->target, ind);
        *out = true;
        return out;
    }

    Scaleform_GFx_AS3_Object_DeleteProperty(object, out, prop_name);
    return out;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_DeleteProperty

// @f4 0x1422c10a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:371
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_DeleteProperty {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    char m0;
};

struct Object2
{
    uint8_t pad0[0x58];
    uint8_t m58;
    uint8_t pad59[0x7];
    uint32_t m60;
};

struct Object3
{
    char m0;
};

void Scaleform_GFx_AS3_Object_DeleteProperty(void*, void*, void*);
Object* Scaleform_GFx_AS3_GetVectorInd_Multiname(void*, void*, void*) throw();
void Scaleform_ArrayBase_RemoveAt_ulong(void*, uint64_t);

void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_DeleteProperty(Object2* apArg1, Object3* __restrict apArg2, void* __restrict prop_name)
{
    uint32_t ind;
    int8_t tmp2;
    if ((Scaleform_GFx_AS3_GetVectorInd_Multiname(&tmp2, prop_name, &ind))->m0 != 0)
    {
        uint32_t index = ind;
        if (index >= apArg1->m60)
        {
            (&apArg2->m0)[0] = 0;
            return apArg2;
        }
        Scaleform_ArrayBase_RemoveAt_ulong(&apArg1->m58, index);
        (&apArg2->m0)[0] = 1;
        return apArg2;
    }
    Scaleform_GFx_AS3_Object_DeleteProperty(apArg1, apArg2, prop_name);
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_DeleteProperty

// @f4 0x1422c1230  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_Pair_ASString {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ConstructorMov
    {
        // Destroys the elements from the last to the first.
        // src: PC_PDB_2019 0x1422c1230
        static void DestructArray(T* p, UPInt count)
        {
            p += count - 1;
            for (UPInt i = 0; i < count; ++i, --p)
                p->~T();
        }
    };

    template<class C>
    class Ptr
    {
    public:
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }

        C* pObject;
    };

    namespace GFx
    {
        class ASStringManager;

        class ASStringNode
        {
        public:
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            void ReleaseNode();

            const char*      pData;
            ASStringManager* pManager;
            ASStringNode*    pNextAlloc;
            uint32_t         RefCount;
            uint32_t         HashFlags;
            uint32_t         Size;
        };

        class ASConstString
        {
        public:
            ~ASConstString() { pNode->Release(); }

        protected:
            mutable ASStringNode* pNode;
        };

        class ASString : public ASConstString
        {
        };
    }

    template<class T1, class T2>
    struct Pair
    {
        T1 First;
        T2 Second;
    };

    template void ConstructorMov<Pair<GFx::ASString, unsigned long> >::DestructArray(Pair<GFx::ASString, unsigned long>* p, UPInt count);
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_Pair_ASString

// @f4 0x1422c1280  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_DestructArray_Ptr_ASStringNode {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

namespace Scaleform {
namespace GFx {
struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }
    uint8_t pad0[0x18];
    int RefCount;
};
}

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject) {
            pObject->Release();
        }
    }
    C* pObject;
};

template <class T>
class ConstructorMov
{
public:
    static void DestructArray(T* p, unsigned __int64 count);
};

// src: PC_PDB_2019 0x1422c1280
template <>
void ConstructorMov<Ptr<GFx::ASStringNode> >::DestructArray(Ptr<GFx::ASStringNode>* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
    {
        p->~Ptr();
    }
}
}
}   // namespace ns_Scaleform_ConstructorMov_DestructArray_Ptr_ASStringNode

// @f4 0x1422c12f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:110
int Scaleform_GFx_AS3_Impl_CompareAsStringInd_Compare();

bool Scaleform_GFx_AS3_Impl_CompareAsStringInd_Equal()
{
    return (Scaleform_GFx_AS3_Impl_CompareAsStringInd_Compare() == 0);
}

// @f4 0x1422c1470  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:260
namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_Equal_double {
struct FlagsStruct_1422c9770;

struct State_1422c1470 {
    void* unk00;
    void* unk08;
};

struct Variant_1422c1470 {
    uint32_t bits;
    uint64_t unk08;
    double number;
    uint64_t unk18;

    Variant_1422c1470(uint32_t value, uint64_t data, double numberValue) : bits(value), unk08(data), number(numberValue) {}
};

extern "C" int Scaleform_GFx_AS3_Impl_CompareFunct(void* first, void* second, Variant_1422c1470* left, Variant_1422c1470* right);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(FlagsStruct_1422c9770*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(FlagsStruct_1422c9770*);

static inline void ReleaseVariant_1422c1470(Variant_1422c1470* variant)
{
    uint32_t bits = variant->bits;
    if ((int32_t)(bits & 0x1f) > 9) {
        if ((uint8_t)(bits >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(reinterpret_cast<FlagsStruct_1422c9770*>(variant));
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(reinterpret_cast<FlagsStruct_1422c9770*>(variant));
    }
}

bool Scaleform_GFx_AS3_VectorBase_CompareValuePtr_Equal_double(State_1422c1470* state, const double* a, const double* b)
{
    Variant_1422c1470 right(4, 0, *b);
    Variant_1422c1470 left(4, 0, *a);
    int status = Scaleform_GFx_AS3_Impl_CompareFunct(state->unk00, state->unk08, &left, &right);
    bool equal = (status == 0);
    ReleaseVariant_1422c1470(&left);
    ReleaseVariant_1422c1470(&right);
    return equal;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_Equal_double

// @f4 0x1422c15e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:1052
namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_Equal_Value {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

int Scaleform_GFx_AS3_Impl_CompareFunct(void*, void*, void*, void*);

bool Scaleform_GFx_AS3_VectorBase_CompareValuePtr_Equal_Value(Object* apArg1, void* a, void* b)
{
    return ((Scaleform_GFx_AS3_Impl_CompareFunct(apArg1->m0, apArg1->m8, a, b)) == 0);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_Equal_Value

// @f4 0x1422c1980  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:235
struct Visitor_1422c1980 {
    virtual void unk00();
    virtual void unk08(uint32_t index, uint32_t* value);
};

struct Container_1422c1980 {
    uint8_t unk00[0x18];
    uint32_t* values;
    uint64_t count;
};

void Scaleform_GFx_AS3_VectorBase_long_ForEach(Container_1422c1980* container, Visitor_1422c1980* visitor)
{
    uint64_t count = container->count;
    uint32_t index = 0;
    if (count != 0) {
        uint64_t offset = index;
        do {
            visitor->unk08(index, &container->values[offset]);
            ++index;
            offset = index;
        } while (offset < count);
    }
}

// @f4 0x1422c1a00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:235
struct Visitor_1422c1a00 {
    virtual void unk00();
    virtual void visit(uint32_t index, uint32_t* value);
};

struct Container_1422c1a00 {
    uint8_t unk00[0x18];
    uint32_t* values;
    uint64_t count;
};

void Scaleform_GFx_AS3_VectorBase_unsigned_long_ForEach(Container_1422c1a00* container, Visitor_1422c1a00* visitor)
{
    uint64_t count = container->count;
    uint32_t index = 0;
    if (count != 0) {
        uint64_t offset = index;
        do {
            visitor->visit(index, &container->values[offset]);
            ++index;
            offset = index;
        } while (offset < count);
    }
}

// @f4 0x1422c1a80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:235
namespace ns_Scaleform_GFx_AS3_VectorBase_double_ForEach {
namespace Scaleform { namespace GFx { namespace AS3 {
template <class T>
class VectorBase {
public:
    class ArrayFunc {
    public:
        virtual ~ArrayFunc();
        virtual void operator()(unsigned ind, const T& v) = 0;
    };
    void ForEach(ArrayFunc& f) const;
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    T* Data;       // 18
    size_t Size;   // 20
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422c1a80
template <>
void VectorBase<double>::ForEach(ArrayFunc& f) const {
    const size_t size = Size;
    for (unsigned i = 0; i < size; ++i)
        f(i, Data[i]);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_ForEach

// @f4 0x1422c1b00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:235
namespace ns_Scaleform_GFx_AS3_VectorBase_ForEach {
// src: PC_PDB_2019 0x1422c1b00 (function name, class names)
// src: PDB 1.10.155 (member names, parameter names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace GFx
    {
        class ASStringNode;
    }

    class MemoryHeap;

    template <class> class Ptr;
    template <class, int> class AllocatorDH;
    template <class, class, class> struct ArrayDataBase;
    template <class, class, class> struct ArrayDataDH;
    template <class> class ArrayBase;
    template <class, int, class> class ArrayDH;

    template <>
    class Ptr<GFx::ASStringNode>
    {
    public:
        GFx::ASStringNode* pObject;
    };

    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <>
    struct ArrayDataBase<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy>
    {
        Ptr<GFx::ASStringNode>* Data;
        unsigned __int64 Size;
        ArrayDefaultPolicy Policy;
    };

    template <>
    struct ArrayDataDH<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy>
        : public ArrayDataBase<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy>
    {
        const MemoryHeap* pHeap;
    };

    template <>
    class ArrayBase<ArrayDataDH<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy> >
    {
    public:
        ArrayDataDH<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy> Data;
    };

    template <>
    class ArrayDH<Ptr<GFx::ASStringNode>, 2, ArrayDefaultPolicy>
        : public ArrayBase<ArrayDataDH<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy> >
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();

                uint8_t unknown008[0x10];
            };

            template <class> class VectorBase;

            template <>
            class VectorBase<Ptr<ASStringNode> > : public ArrayBase
            {
            public:
                class ArrayFunc
                {
                public:
                    virtual ~ArrayFunc();
                    virtual void operator()(unsigned long, const Ptr<ASStringNode>&) = 0;
                };

                void ForEach(ArrayFunc& f) const;

                ArrayDH<Ptr<ASStringNode>, 2, ArrayDefaultPolicy> ValueA;
            };

            void VectorBase<Ptr<ASStringNode> >::ForEach(ArrayFunc& f) const
            {
                const unsigned __int64 size = ValueA.Data.Size;
                for (unsigned long i = 0; i < size; ++i)
                {
                    f(i, ValueA.Data.Data[i]);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_ForEach

// @f4 0x1422c1b80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:235
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_ForEach {
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <typename T, int SID, typename SizePolicy>
class ArrayDH {
public:
    T* Data;
    size_t Size;
    size_t Policy;
    void* pHeap;
};

namespace GFx {
namespace AS3 {

class Value {
public:
    uint8_t data[0x20];
};

class ArrayBase {
public:
    uint8_t pad00[0x18];
};

template <typename T>
class VectorBase : public ArrayBase {
public:
    class ArrayFunc {
    public:
        virtual ~ArrayFunc() {}
        virtual void operator()(uint32_t ind, const T& v) = 0;
    };

    void ForEach(ArrayFunc& f) const;

    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422c1b80
template <typename T>
void VectorBase<T>::ForEach(ArrayFunc& f) const {
    const size_t size = ValueA.Size;
    for (uint32_t i = 0; i < size; ++i) {
        f(i, ValueA.Data[i]);
    }
}

template void VectorBase<Value>::ForEach(ArrayFunc& f) const;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_ForEach

// @f4 0x1422c1f10  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:930
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_ForEachChild_GC {
// src: PC_PDB_2019 0x1422c1f10
// Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::ForEachChild_GC

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <unsigned HeapId>
class RefCountBaseGC {};

template <unsigned HeapId>
class RefCountCollector {};

typedef void (*GcChildOp)(RefCountCollector<328>*, RefCountBaseGC<328> const**);

class Value;

void ForEachChild_GC_Internal(RefCountCollector<328>*, Value const&, GcChildOp);

// The first word of a Value holds a five-bit type tag and, in bit nine, a flag
// marking values that need no further traversal.  src: PC_PDB_2019
union ValueFlags {
    unsigned int Raw;
    struct {
        unsigned int Type : 5;
        unsigned int Reserved : 4;
        unsigned int Resolved : 1;
        unsigned int Rest : 22;
    } Bits;
};

class Value {
public:
    ValueFlags Flags;                 // +0x00
    unsigned char Payload[28];        // +0x04 .. +0x1f
};

template <class T>
class ArrayDH {
    T* mData;                         // +0x00
    uint64_t mSize;                   // +0x08
    uint64_t mCapacity;               // +0x10
    uint64_t mPad;                    // +0x18
public:
    uint64_t Size() const { return mSize; }
    T const& operator[](uint64_t index) const { return mData[index]; }
};

class ArrayBase {
    unsigned char mBase[24];
};

template <class T>
class VectorBase : public ArrayBase {
    ArrayDH<T> ValueA;                // +0x18
public:
    void ForEachChild_GC(RefCountCollector<328>* prcc, GcChildOp op) const;
};

// src: PC_PDB_2019 0x1422c1f10
template <>
void VectorBase<Value>::ForEachChild_GC(RefCountCollector<328>* prcc, GcChildOp op) const
{
    for (uint64_t i = 0, n = ValueA.Size(); i < n; ++i)
    {
        Value const& value = ValueA[i];
        int type = value.Flags.Bits.Type;
        unsigned char resolved = (unsigned char)(value.Flags.Raw >> 9) & 1;
        if (type > 10 && resolved == 0)
            ForEachChild_GC_Internal(prcc, value, op);
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_ForEachChild_GC

// @f4 0x1422c1f90  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:604
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_ForEachChild_GC {
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat> class RefCountBaseGC {};
template <int Stat> class RefCountCollector {};
typedef void (*GcOp)(RefCountCollector<328>* prcc, const RefCountBaseGC<328>** child);
namespace InstanceTraits { class Traits; }
namespace ClassTraits {
class Traits {
public:
    virtual ~Traits();
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;
    void Scaleform_GFx_AS3_ClassTraits_Traits_ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;   // Traits::ForEachChild_GC (folded)
};
namespace fl_vec {
class Vector_object : public Traits {
public:
    virtual void ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    RefCountBaseGC<328>* pVectorTraits;   // d0
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422c1f90
void ClassTraits::fl_vec::Vector_object::ForEachChild_GC(RefCountCollector<328>* prcc, GcOp op) const {
    Scaleform_GFx_AS3_ClassTraits_Traits_ForEachChild_GC(prcc, op);
    const RefCountBaseGC<328>** pchild = const_cast<const RefCountBaseGC<328>**>(&pVectorTraits);
    if (*pchild)
        (*op)(prcc, pchild);
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_ForEachChild_GC

// @f4 0x1422c1fd0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:314
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_ForEachChild_GC {
struct Vector_object;

struct Vector_object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void Scaleform_GFx_AS3_Object_ForEachChild_GC(void*, void*, void*);
void Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_ForEachChild_GC(void*, void*, void*);

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_ForEachChild_GC(Vector_object* apArg1, void* prcc, void* op)
{
    Scaleform_GFx_AS3_Object_ForEachChild_GC(apArg1, prcc, op);
    Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_ForEachChild_GC(&apArg1->m40, prcc, op);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_ForEachChild_GC

// @f4 0x1422c2730  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_object_17 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_17_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_17)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_object_17(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_17(Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_17_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_object_17

// @f4 0x1422c2750  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_object_15 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t value_VNumber;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_15_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_15)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_object_15(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_15(Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_15_at_8 + obj->value_VNumber, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_object_15

// @f4 0x1422c3c00  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_8 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
inline void addRef(const Value* value);

class Value {
public:
    unsigned long Flags;
    unsigned char gap[4];
    unsigned long long Bonus;
    union {
        unsigned long long words[2];
        unsigned char bytes[16];
    } value;

    Value() {}
    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value.words[0] = other.value.words[0];
        value.words[1] = other.value.words[1];
        addRef(&other);
    }
    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        addRef(&other);
        return *this;
    }
};

extern "C" void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* value);
extern "C" void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
extern "C" const Value& Scaleform_GFx_AS3_Value_GetNull();
extern "C" const Value& Scaleform_GFx_AS3_Value_GetUndefined();

inline void addRef(const Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(value);
    }
}

inline void releaseValue(Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(value);
    }
}

struct ThunkInfo {
    unsigned char reserved[48];
};

struct VM {
    unsigned char reserved[0xa8];
    bool HandleException;
};

extern "C" int Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_8_at_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_8)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422c3c00
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_8(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value nullValue = Scaleform_GFx_AS3_Value_GetNull();
    Value undefinedValue = Scaleform_GFx_AS3_Value_GetUndefined();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = nullValue;

    releaseValue(&undefinedValue);
    releaseValue(&nullValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_8((unsigned char*)objValue + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_8_at_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_8, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_8

// @f4 0x1422c40c0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_10 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct ThunkInfo;
class Value {
public:
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_vec {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Vector_String : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A1, class A2>
class ThunkFunc2 {
public:
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_vec::Vector_String::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_10)(Value& result, unsigned argc, const Value* argv);   // Method

// src: PC_PDB_2019 0x1422c40c0
template <>
void ThunkFunc2<Instances::fl_vec::Vector_String, 18, Value, unsigned, const Value*>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_vec::Vector_String* self = static_cast<Instances::fl_vec::Vector_String*>(obj.GetObject());
    (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_10)(result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_10

// @f4 0x1422c40e0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_18 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_18_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_18)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t value_VNumber;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_18(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_18(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_18_at_8 + obj->value_VNumber, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_18

// @f4 0x1422c4100  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_20 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_20_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_20)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t value_VNumber;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_20(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_20(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_20_at_8 + obj->value_VNumber, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_20

// @f4 0x1422c46b0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_12 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_12_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_12)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t value_VNumber;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_12(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_12(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_12_at_8 + obj->value_VNumber, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_12

// @f4 0x1422c46d0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_13 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_13_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_13)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t value_VNumber;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_13(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_13(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_13_at_8 + obj->value_VNumber, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_13

// @f4 0x1422c50b0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_10 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_10_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_10)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t value_VNumber;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_10(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_10(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_10_at_8 + obj->value_VNumber, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_10

// @f4 0x1422c50d0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_18 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_18_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_18)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t value_VNumber;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_18(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_18(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_18_at_8 + obj->value_VNumber, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_18

// @f4 0x1422c50f0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_20 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_20_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_20)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t value_VNumber;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_20(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_20(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_20_at_8 + obj->value_VNumber, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_20

// @f4 0x1422c5590  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_12 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_12_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_12)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t value_VNumber;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_12(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_12(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_12_at_8 + obj->value_VNumber, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_12

// @f4 0x1422c55b0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_13 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_13_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_13)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_13(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_13(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_13_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_13

// @f4 0x1422c5ad0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_8 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value;
inline void addRef(const Value* value);

class Value {
public:
    unsigned long Flags;
    unsigned char gap[4];
    unsigned long long Bonus;
    union {
        unsigned long long words[2];
        unsigned char bytes[16];
    } value;

    Value() {}
    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value.words[0] = other.value.words[0];
        value.words[1] = other.value.words[1];
        addRef(&other);
    }
    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        addRef(&other);
        return *this;
    }
};

extern "C" void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* value);
extern "C" void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* value);
extern "C" const Value& Scaleform_GFx_AS3_Value_GetNull();
extern "C" const Value& Scaleform_GFx_AS3_Value_GetUndefined();

inline void addRef(const Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(value);
    }
}

inline void releaseValue(Value* value)
{
    unsigned long flags = value->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(value);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(value);
    }
}

struct ThunkInfo {
    unsigned char reserved[48];
};

struct VM {
    unsigned char reserved[0xa8];
    bool HandleException;
};

extern "C" int Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_8_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_8)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422c5ad0
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_8(Scaleform::GFx::AS3::ThunkInfo const& ti,
                   Scaleform::GFx::AS3::VM& vm,
                   Scaleform::GFx::AS3::Value const& obj,
                   Scaleform::GFx::AS3::Value& result,
                   unsigned int argc,
                   Scaleform::GFx::AS3::Value const* argv)
{
    using namespace Scaleform::GFx::AS3;

    (void)ti;
    void* objValue = reinterpret_cast<void*>(obj.value.words[0]);

    Value nullValue = Scaleform_GFx_AS3_Value_GetNull();
    Value undefinedValue = Scaleform_GFx_AS3_Value_GetUndefined();

    Value def_ags[2];
    def_ags[0] = undefinedValue;
    def_ags[1] = nullValue;

    releaseValue(&undefinedValue);
    releaseValue(&nullValue);

    const Value* arg1 = (argc > 0) ? argv : &def_ags[0];
    const Value* arg2 = (argc > 1) ? argv + 1 : &def_ags[1];

    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_8((unsigned char*)objValue + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_8_at_8, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_8

// @f4 0x1422c5f90  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_10 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_10_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_10)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t value_VNumber;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_10(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_10(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_10_at_8 + obj->value_VNumber, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_10

// @f4 0x1422c5fb0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_18 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_18_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_18)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t value_VNumber;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_18(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_18(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_18_at_8 + obj->value_VNumber, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_18

// @f4 0x1422c5fd0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_20 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_20_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_20)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t value_VNumber;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_20(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_20(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_20_at_8 + obj->value_VNumber, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_20

// @f4 0x1422c6440  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_12 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_12_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_12)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t value_VNumber;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_12(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_12(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_12_at_8 + obj->value_VNumber, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_12

// @f4 0x1422c6460  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_13 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_13_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_13)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t value_VNumber;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_13(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_13(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_13_at_8 + obj->value_VNumber, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_13
