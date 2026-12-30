// Functions of Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <new>
#include <cstring>
#include "BSSpinLock.h"
#include <stddef.h>
#include <atomic>
#include <cstdint>
#include <string.h>
#include "shared/ArrData.h"
#include "shared/ArrayData.h"
#include "shared/CallbackBaseFirst.h"
#include "shared/CallbackBaseSecond.h"
#include "shared/HandlerBaseA.h"
#include "shared/HandlerBaseB.h"
#include "shared/PmfBaseA.h"
#include "shared/PmfBaseB.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/StaticDispatchReceiver_State.h"
#include "shared/StaticDispatchReceiver_Target.h"
#include "shared/Local.h"
#include "shared/ASStringNode.h"

// @f4 0x1422c6980  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_8 {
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

extern "C" int Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_8_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_8)(void* self, Value& result, const Value* arg1, const Value* arg2);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422c6980
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_8(Scaleform::GFx::AS3::ThunkInfo const& ti,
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
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_8((unsigned char*)objValue + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_8_at_8, result, arg1, arg2);

    releaseValue(&def_ags[1]);
    releaseValue(&def_ags[0]);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_8

// @f4 0x1422c6e40  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_10 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_10_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_10)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_10(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_10(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_10_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_10

// @f4 0x1422c6e60  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_18 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_18_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_18)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_18(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_18(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_18_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_18

// @f4 0x1422c6e80  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_20 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_20_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_20)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_20(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_20(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_20_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_20

// @f4 0x1422c7490  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_12 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;

class Value {
public:
    uint64_t m_flags;
    uint64_t m_bonus;
    void* m_obj;
};

namespace Instances {
namespace fl_vec {

struct VectorBaseA {
    void* m_a;
};

struct VectorBaseB {
    void* m_b;
};

class Vector_object : public VectorBaseA, public VectorBaseB {
};

} // namespace fl_vec
} // namespace Instances

template <typename T, int N, typename R, typename A1, typename A2>
struct ThunkFunc2 {
    typedef void (T::*TMethod)(R&, A1, A2);
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

typedef Scaleform::GFx::AS3::ThunkFunc2<
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_object,
    13,
    Scaleform::GFx::AS3::Value,
    unsigned int,
    const Scaleform::GFx::AS3::Value*> VectorObjectThunk13;

extern VectorObjectThunk13::TMethod Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_12;

// src: PC_PDB_2019 0x1422c7490
template <>
void VectorObjectThunk13::Func(
    const Scaleform::GFx::AS3::ThunkInfo&,
    Scaleform::GFx::AS3::VM&,
    const Scaleform::GFx::AS3::Value& obj,
    Scaleform::GFx::AS3::Value& result,
    unsigned int argc,
    const Scaleform::GFx::AS3::Value* argv)
{
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_object* self =
        static_cast<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object*>(obj.m_obj);
    (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_12)(result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_12

// @f4 0x1422c74b0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_13 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_13_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_13)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_13(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_13(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_13_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_13

// @f4 0x1422c79d0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_8 {
// src: PC_PDB_2019 0x1422c79d0
// Scaleform::GFx::AS3::ThunkFunc2<...>::Func

struct Value {
    unsigned int Flags;        // +0
    unsigned int Field4;       // +4
    unsigned long long Bonus;  // +8
    union {
        __m128 Vec;                 // +16
        unsigned long long Parts[2];
    };
};

#pragma pack(push, 1)
struct TempValue {
    unsigned int Flags;        // +0
    unsigned int Field4;       // +4
    unsigned long long Bonus;  // +8
    float V[4];                // +16
};
#pragma pack(pop)

extern "C" {
    const Value& Scaleform_GFx_AS3_Value_GetNull();  // GetNull
    const Value& Scaleform_GFx_AS3_Value_GetUndefined();  // GetUndefined
    void Scaleform_GFx_AS3_Value_AddRefInternal(Value*);    // AddRefInternal
    void Scaleform_GFx_AS3_Value_AddRefWeakRef(Value*);    // AddRefWeakRef
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value*);    // ReleaseWeakRef
    void Scaleform_GFx_AS3_Value_ReleaseInternal(Value*);    // ReleaseInternal
    extern int Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_8_at_8;
    typedef void (*ThunkCall)(void*, void*, const Value*, const Value*);
    extern ThunkCall Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_8;
}

static inline void AddRefValue(const void* vp)
{
    const Value* v = (const Value*)vp;
    unsigned int f = v->Flags;
    if ((int)(f & 0x1fu) > 9) {
        unsigned char weak = (unsigned char)(f >> 9);
        if (weak & 1) Scaleform_GFx_AS3_Value_AddRefWeakRef((Value*)v);
        else Scaleform_GFx_AS3_Value_AddRefInternal((Value*)v);
    }
}

static inline void ReleaseValue(void* vp)
{
    Value* v = (Value*)vp;
    unsigned int f = v->Flags;
    if ((int)(f & 0x1fu) > 9) {
        unsigned char weak = (unsigned char)(f >> 9);
        if (weak & 1) Scaleform_GFx_AS3_Value_ReleaseWeakRef(v);
        else Scaleform_GFx_AS3_Value_ReleaseInternal(v);
    }
}

static inline void CopyScalar(TempValue* dst, const Value* src)
{
    dst->Flags = src->Flags;
    dst->Bonus = src->Bonus;
    ((unsigned long long*)dst->V)[0] = src->Parts[0];
    ((unsigned long long*)dst->V)[1] = src->Parts[1];
}

static inline void CopyVector(Value* dst, const TempValue* src)
{
    dst->Flags = src->Flags;
    dst->Bonus = src->Bonus;
    const TempValue* raw = src;
    __m128 pair = _mm_loadu_ps(&raw->V[0]);
    dst->Vec = pair;
}

struct VM {
    char Pad[0xa8];
    bool HandleException;  // +0xa8
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_8(const int& __formal, VM& vm, const Value& obj, Value& result,
                   unsigned int argc, const Value* argv)
{
    (void)__formal;
    void* base = (void*)obj.Parts[0];
    TempValue t1;
    const Value& u1 = Scaleform_GFx_AS3_Value_GetNull();
    CopyScalar(&t1, &u1);
    AddRefValue(&u1);

    TempValue t0;
    const Value& u0 = Scaleform_GFx_AS3_Value_GetUndefined();
    CopyScalar(&t0, &u0);
    AddRefValue(&u0);

    Value def_ags[2];
    CopyVector(&def_ags[0], &t0);
    AddRefValue(&t0);

    CopyVector(&def_ags[1], &t1);
    AddRefValue(&t1);

    ReleaseValue(&t0);
    ReleaseValue(&t1);

    const Value* def0p = &def_ags[0];
    const Value* def1p = &def_ags[1];
    const Value* a0 = argc ? argv : def0p;
    const Value* a1 = argc > 1 ? argv + 1 : def1p;

    if (!vm.HandleException) {
        void* target = (void*)((char*)base + (long long)Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_8_at_8);
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_8(target, &result, a0, a1);
    }

    ReleaseValue(&def_ags[1]);
    ReleaseValue(&def_ags[0]);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_8

// @f4 0x1422c7e90  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_10 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_10_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_10)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_10(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_10(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_10_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_10

// @f4 0x1422c7eb0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_18 {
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
class Vector_uint : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A1, class A2>
class ThunkFunc2 {
public:
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_vec::Vector_uint::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_18)(Value& result, unsigned argc, const Value* argv);   // Method

// src: PC_PDB_2019 0x1422c7eb0
template <>
void ThunkFunc2<Instances::fl_vec::Vector_uint, 18, Value, unsigned, const Value*>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_vec::Vector_uint* self = static_cast<Instances::fl_vec::Vector_uint*>(obj.GetObject());
    (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_18)(result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_18

// @f4 0x1422c7ed0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_20 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_20_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_20)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_20(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_20(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_20_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_20

// @f4 0x1422c8340  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_12 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_12_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_12)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_12(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_12(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_12_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_12

// @f4 0x1422c8360  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_13 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_13_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_13)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_13(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_13(Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_13_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_13

// @f4 0x1422c8700  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:348
namespace ns_Scaleform_GFx_AS3_VectorBase_long_GetArraySize {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int Scaleform_GFx_AS3_VectorBase_long_GetArraySize(const Record* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_GetArraySize

// @f4 0x1422c8710  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:348
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_GetArraySize {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int Scaleform_GFx_AS3_VectorBase_unsigned_long_GetArraySize(const Record* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_GetArraySize

// @f4 0x1422c8720  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:348
namespace ns_Scaleform_GFx_AS3_VectorBase_double_GetArraySize {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int Scaleform_GFx_AS3_VectorBase_double_GetArraySize(const Record* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_GetArraySize

// @f4 0x1422c8730  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:348
namespace ns_Scaleform_GFx_AS3_VectorBase_GetArraySize {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int Scaleform_GFx_AS3_VectorBase_GetArraySize(const Record* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_GetArraySize

// @f4 0x1422c8740  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:348
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_GetArraySize {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    int value;
};
int Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_GetArraySize(const Record* record)
{
    return record->value;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_GetArraySize

// @f4 0x1422c8750  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_long(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1422c8760  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_ulong_AllocatorDH(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1422c8770  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_double_AllocatorDH(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1422c8780  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_Ptr_GFx_ASStringNode_AS3_Obj_Vec_All(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1422c8790  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_AS3(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1422c87a0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_Pair_double(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1422c87b0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_ASString(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1422c87c0  Scaleform/kernel/sf_array.h:100
uint64_t Scaleform_ArrayDataBase_GetCapacity_Ptr_GFx_ASStringNode_AS3_Obj_Vec_All_2(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x1422c87d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:356
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_AS3_VectorBase_long_GetDefaultValue();
};

int BGSActionData::Scaleform_GFx_AS3_VectorBase_long_GetDefaultValue() {
    return 0;
}

// @f4 0x1422c87e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:356
float Scaleform_GFx_AS3_VectorBase_double_GetDefaultValue()
{
    return 0.0f;
}

// @f4 0x1422c87f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:1030
namespace ns_Scaleform_GFx_AS3_VectorBase_GetDefaultValue {
// src: PC_PDB_2019 0x1422c87f0
//
// VectorBase<Ptr<ASStringNode>>::GetDefaultValue: the default value of a string
// vector is the string the traits' manager keeps, handed out with a reference
// taken on it.

namespace Scaleform
{
class ASStringNode
{
};

template <class T>
class Ptr
{
public:
	Ptr(T* p) : pObject(p)
	{
		if (pObject)
			++*(long*)(pObject + 0x18);
	}

	T* pObject;
};

namespace GFx
{
namespace AS3
{
template <typename T>
class VectorBase
{
public:
	T GetDefaultValue() const;
};

template <typename T>
T VectorBase<T>::GetDefaultValue() const
{
	void* pTraits = *(void* const*)(this + 0x10);
	void* pGlobals = *(void* const*)((const char*)pTraits + 0x10);
	unsigned char* pManager = *(unsigned char* const*)((const char*)pGlobals + 0x208);
	return T((ASStringNode*)(pManager + 0x68));
}

template Ptr<ASStringNode> VectorBase<Ptr<ASStringNode> >::GetDefaultValue() const;
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_GetDefaultValue

// @f4 0x1422c8810  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:1037
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_GetDefaultValue {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber, kString, kVTableInd, kInstanceTraits, kClassTraits, kFunction, kObject };
    Value(const Value& o) : Flags(o.Flags), Bonus(o.Bonus) {
        value = o.value;
        if (o.IsRefCounted())
            o.AddRef();
    }
    static const Value& GetNull();
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void AddRef() const {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;
    void* Bonus;
    struct { void* p1; void* p2; } value;
};
class ArrayBase { public: uint64_t a, b, c; };
template <class T>
class VectorBase : public ArrayBase {
public:
    Value GetDefaultValue() const;
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422c8810
template <>
Value VectorBase<Value>::GetDefaultValue() const {
    return Value::GetNull();
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_GetDefaultValue

// @f4 0x1422c8870  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:366
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_GetDynamicProperty {
// src: PC_PDB_2019 0x1422c8870
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::GetDynamicProperty
// Forwards the lookup of a dynamic vector property to the vector base member.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class AbsoluteIndex
    {
    public:
        __int64 Index;   // 0x00
    };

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
        virtual void reserved0();
        virtual void reserved1();
        virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
        virtual ~VectorBase();
    };

    namespace Instances
    {
    namespace fl_vec
    {
        class Vector_double
        {
        public:
            virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);

        private:
            // The vtable pointer and the Object base of the instance precede the
            // vector base member.
            unsigned char m_inheritedState[0x38];
            VectorBase<double> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::GetDynamicProperty(Scaleform::GFx::AS3::AbsoluteIndex ind, Scaleform::GFx::AS3::Value& value)
{
    V.GetDynamicProperty(ind, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_GetDynamicProperty

// @f4 0x1422c8890  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:366
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_GetDynamicProperty {
// src: PC_PDB_2019 0x1422c8890
// Forwards the lookup of a dynamic vector property to the vector base member.
// This address is the twin of the neighbouring vector getters, whose symbol name it
// shares in the pack; the placeholder name keeps the unit's symbols distinct.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
    class AbsoluteIndex
    {
    public:
        __int64 Index;   // 0x00
    };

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
        virtual void reserved0();
        virtual void reserved1();
        virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
        virtual ~VectorBase();
    };

    namespace Instances
    {
    namespace fl_vec
    {
        struct VectorInstance
        {
            unsigned char m_inheritedState[0x40];
            VectorBase<double> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_GetDynamicProperty(Scaleform::GFx::AS3::Instances::fl_vec::VectorInstance* self, Scaleform::GFx::AS3::AbsoluteIndex ind, Scaleform::GFx::AS3::Value& value)
{
    self->V.GetDynamicProperty(ind, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_GetDynamicProperty

// @f4 0x1422c88b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:366
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_GetDynamicProperty {
// src: PC_PDB_2019 0x1422c88b0
//
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetDynamicProperty:
// the container member at +0x40 answers the indexed read itself.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			// An index as the script sees it.
			class AbsoluteIndex
			{
			public:
				__int64 Index;
			};

			// A script value.
			class Value
			{
			public:
				unsigned long Flags;
				__int64       Bonus;
				__int64       Payload;
				__int64       PayloadHigh;
			};

			// The element container a vector object wraps.
			template <class T>
			class VectorBase
			{
			public:
				virtual void Unk_00();
				virtual void Unk_08();
				virtual void GetDynamicProperty(AbsoluteIndex a_ind, Value& a_value);
			};

			namespace Instances
			{
				namespace fl
				{
					class Object
					{
					public:
						virtual void Unk_00();

						unsigned char m_reserved[0x38];
					};
				}

				namespace fl_vec
				{
					class Vector_object : public fl::Object
					{
					public:
						virtual void GetDynamicProperty(AbsoluteIndex a_ind, Value& a_value);

						VectorBase<Value> V;            // +0x40
					};
				}
			}
		}
	}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetDynamicProperty(
	Scaleform::GFx::AS3::AbsoluteIndex ind, Scaleform::GFx::AS3::Value& value)
{
	V.GetDynamicProperty(ind, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_GetDynamicProperty

// @f4 0x1422c88d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:383
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetDynamicProperty {
// src: PC_PDB_2019 0x1422c88d0
//
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetDynamicProperty:
// the container member at +0x40 answers the indexed read itself.

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			// An index as the script sees it.
			class AbsoluteIndex
			{
			public:
				__int64 Index;
			};

			// A script value.
			class Value
			{
			public:
				unsigned long Flags;
				__int64       Bonus;
				__int64       Payload;
				__int64       PayloadHigh;
			};

			// The element container a vector object wraps.
			template <class T>
			class VectorBase
			{
			public:
				virtual void Unk_00();
				virtual void Unk_08();
				virtual void GetDynamicProperty(AbsoluteIndex a_ind, Value& a_value);
			};

			namespace Instances
			{
				namespace fl
				{
					class Object
					{
					public:
						virtual void Unk_00();

						unsigned char m_reserved[0x38];
					};
				}

				namespace fl_vec
				{
					class Vector_object : public fl::Object
					{
					public:
						virtual void GetDynamicProperty(AbsoluteIndex a_ind, Value& a_value);

						VectorBase<Value> V;            // +0x40
					};
				}
			}
		}
	}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetDynamicProperty(
	Scaleform::GFx::AS3::AbsoluteIndex ind, Scaleform::GFx::AS3::Value& value)
{
	V.GetDynamicProperty(ind, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetDynamicProperty

// @f4 0x1422c88f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:366
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_GetDynamicProperty {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class AbsoluteIndex {
public:
    __int64 Index;
};

class Value {
public:
    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    uint64_t value[2];
};

template <typename T>
class VectorBase {
public:
    virtual ~VectorBase();
    virtual void vfn1();
    virtual void Get(AbsoluteIndex ind, Value& v);
};

namespace Instances {
namespace fl_vec {

class Vector_uint {
public:
    uint8_t pad08[0x38];
    VectorBase<unsigned long> V;

    virtual void GetDynamicProperty(AbsoluteIndex ind, Value& value);
};

// src: PC_PDB_2019 0x1422c88f0
void Vector_uint::GetDynamicProperty(AbsoluteIndex ind, Value& value) {
    V.Get(ind, value);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_GetDynamicProperty

// @f4 0x1422c8970  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.h:434
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetEnclosedClassTraits {
extern uint64_t Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(uint64_t);

uint64_t Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetEnclosedClassTraits(int64_t self)
{
  int64_t all;

  all = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2((uint64_t)(*(uint64_t *)(self + 0x28)));
  return *(uint64_t *)(*(int64_t *)(all + 0x28) + 0xd0);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetEnclosedClassTraits

// @f4 0x1422c8990  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:611
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_GetFilePtr {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform { namespace GFx { namespace AS3 {

struct VMAbcFile;

namespace ClassTraits { namespace fl_vec {

struct Traits
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual VMAbcFile* unknown038();
};

struct Vector_object
{
    uint8_t unknown000[0xd0];
    Traits* enclosedClassTraits;
};

VMAbcFile* Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_GetFilePtr(const Vector_object* object)
{
    Traits* enclosedClassTraits = object->enclosedClassTraits;
    if (enclosedClassTraits != nullptr)
        return enclosedClassTraits->unknown038();
    return nullptr;
}

} } } } }
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_object_GetFilePtr

// @f4 0x1422c89b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:343
namespace ns_Scaleform_GFx_AS3_ArrayBase_GetNextArrayIndex {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const = 0;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;

    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 0x1422c89b0
AbsoluteIndex ArrayBase::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const unsigned int size = GetSize();
    if (!ind.IsValid())
    {
        if (size > 0)
            return AbsoluteIndex();
    }
    else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
    {
        AbsoluteIndex next = { ind.Get() + 1 };
        return next;
    }
    AbsoluteIndex invalid = { -1 };
    return invalid;
}

} } }
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_GetNextArrayIndex

// @f4 0x1422c8a10  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.h:125
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_GetNextArrayIndex {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_String
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8a10
AbsoluteIndex Vector_String::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_GetNextArrayIndex

// @f4 0x1422c8a80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h:124
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_GetNextArrayIndex {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_double
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8a80
AbsoluteIndex Vector_double::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_GetNextArrayIndex

// @f4 0x1422c8af0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.h:125
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_GetNextArrayIndex {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_int
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8af0
AbsoluteIndex Vector_int::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_GetNextArrayIndex

// @f4 0x1422c8b60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.h:134
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetNextArrayIndex {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_object
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8b60
AbsoluteIndex Vector_object::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetNextArrayIndex

// @f4 0x1422c8bd0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.h:125
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_GetNextArrayIndex {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class AbsoluteIndex
{
public:
    __int64 Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
    __int64 Index;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    virtual unsigned int GetSize() const;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned int size = GetSize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex();
        }
        else if ((unsigned __int64)ind.Get() < (unsigned int)(size - 1))
        {
            AbsoluteIndex next = { ind.Get() + 1 };
            return next;
        }
        AbsoluteIndex invalid = { -1 };
        return invalid;
    }


    bool Fixed;
    VM& VMRef;
};

namespace Instances { namespace fl_vec {

class Vector_uint
{
public:
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    char pad00[0x40];
    ArrayBase V;
};

// src: PC_PDB_2019 0x1422c8bd0
AbsoluteIndex Vector_uint::GetNextArrayIndex(AbsoluteIndex ind) const
{
    return V.GetNextArrayIndex(ind);
}

} }
} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_GetNextArrayIndex

// @f4 0x1422c8c40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:321
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_GetNextDynPropIndex {
// src: PC_PDB_2019 0x1422c8c40
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

typedef __int64 SPInt;
typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

namespace Scaleform { namespace GFx { namespace AS3 {

class GlobalSlotIndex;

class AbsoluteIndex
{
public:
    typedef AbsoluteIndex SelfType;

    explicit AbsoluteIndex(SPInt ind = -1)
    : Index(ind)
    {
    }
    explicit AbsoluteIndex(GlobalSlotIndex ind);

    SelfType& operator =(const SelfType& other)
    {
        Index = other.Index;
        return *this;
    }

    bool operator <(const SelfType& other) const
    {
        return Index < other.Index;
    }
    bool operator <(UPInt other) const
    {
        return Index < 0 ? true : (UPInt)Index < other;
    }

    SelfType operator +(UPInt v) const
    {
        return SelfType(Index + v);
    }

    SPInt Get() const
    {
        return Index;
    }
    bool IsValid() const
    {
        return Index >= 0;
    }

protected:
    SPInt Index;
};

class GlobalSlotIndex
{
public:
    typedef GlobalSlotIndex SelfType;

    GlobalSlotIndex() : Index(0) {}
    explicit GlobalSlotIndex(UInt32 ind) : Index(ind) {}
    explicit GlobalSlotIndex(AbsoluteIndex ind)
        : Index(static_cast<UInt32>(ind.Get() + 1))
    {
    }

    SelfType& operator =(const SelfType& other)
    {
        Index = other.Index;
        return *this;
    }

    UInt32 Get() const { return Index; }
    bool IsValid() const { return Index > 0; }

protected:
    UInt32 Index;
};

inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
    : Index(static_cast<SPInt>(ind.Get()) - 1)
{
}

struct VectorBase {
    virtual ~VectorBase();
    virtual UInt32 GetArraySize() const;
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
};

inline AbsoluteIndex VectorBase::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const UInt32 size = GetArraySize();

    if (!ind.IsValid())
    {
        // Get very first index.
        if (size > 0)
            return AbsoluteIndex(0);
    }
    else
    {
        if (ind < size - 1)
            return ind + 1;
    }

    return AbsoluteIndex(-1);
}

struct Object {
    virtual ~Object();
};

namespace Instances { namespace fl_vec {

class Vector_double : public Object {
public:
    char pad_08[0x38];
    VectorBase V;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const { return V.GetNextArrayIndex(ind); }
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

GlobalSlotIndex Vector_double::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex gind(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));

    if (aind.IsValid())
        gind = GlobalSlotIndex(aind);

    return gind;
}

}} // Instances::fl_vec
}}} // Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_GetNextDynPropIndex

// @f4 0x1422c8cb0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:321
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_GetNextDynPropIndex {
// src: PC_PDB_2019 0x1422c8cb0

typedef __int64 SPInt;
typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

namespace Scaleform { namespace GFx { namespace AS3 {

class GlobalSlotIndex;

class AbsoluteIndex
{
public:
    typedef AbsoluteIndex SelfType;

    explicit AbsoluteIndex(SPInt ind = -1)
    : Index(ind)
    {
    }
    explicit AbsoluteIndex(GlobalSlotIndex ind);

    SelfType& operator =(const SelfType& other)
    {
        Index = other.Index;
        return *this;
    }

    bool operator <(const SelfType& other) const
    {
        return Index < other.Index;
    }
    bool operator <(UPInt other) const
    {
        return Index < 0 ? true : (UPInt)Index < other;
    }

    SelfType operator +(UPInt v) const
    {
        return SelfType(Index + v);
    }

    SPInt Get() const
    {
        return Index;
    }
    bool IsValid() const
    {
        return Index >= 0;
    }

protected:
    SPInt Index;
};

class GlobalSlotIndex
{
public:
    typedef GlobalSlotIndex SelfType;

    GlobalSlotIndex() : Index(0) {}
    explicit GlobalSlotIndex(UInt32 ind) : Index(ind) {}
    explicit GlobalSlotIndex(AbsoluteIndex ind)
        : Index(static_cast<UInt32>(ind.Get() + 1))
    {
    }

    SelfType& operator =(const SelfType& other)
    {
        Index = other.Index;
        return *this;
    }

    UInt32 Get() const { return Index; }
    bool IsValid() const { return Index > 0; }

protected:
    UInt32 Index;
};

inline AbsoluteIndex::AbsoluteIndex(GlobalSlotIndex ind)
    : Index(static_cast<SPInt>(ind.Get()) - 1)
{
}

struct VectorBase {
    virtual ~VectorBase();
    virtual UInt32 GetArraySize() const;
    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
};

inline AbsoluteIndex VectorBase::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const UInt32 size = GetArraySize();

    if (!ind.IsValid())
    {
        // Get very first index.
        if (size > 0)
            return AbsoluteIndex(0);
    }
    else
    {
        if (ind < size - 1)
            return ind + 1;
    }

    return AbsoluteIndex(-1);
}

struct Object {
    virtual ~Object();
};

namespace Instances { namespace fl_vec {

class Vector_double : public Object {
public:
    char pad_08[0x38];
    VectorBase V;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const { return V.GetNextArrayIndex(ind); }
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

GlobalSlotIndex Vector_double::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex gind(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));

    if (aind.IsValid())
        gind = GlobalSlotIndex(aind);

    return gind;
}

}} // Instances::fl_vec
}}} // Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_GetNextDynPropIndex

// @f4 0x1422c8d20  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:321
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_GetNextDynPropIndex {
// src: PC_PDB_2019 0x1422c8d20


namespace Scaleform {
namespace GFx {
namespace AS3 {

typedef intptr_t SPInt;
typedef size_t UPInt;
typedef unsigned int UInt32;

class AbsoluteIndex;

class GlobalSlotIndex {
public:
    unsigned long Index;
    GlobalSlotIndex() : Index(0) {}
    explicit GlobalSlotIndex(unsigned long i) : Index(i) {}
    GlobalSlotIndex(AbsoluteIndex ind);
    unsigned long Get() const { return Index; }
};

class AbsoluteIndex {
public:
    SPInt Index;
    AbsoluteIndex() : Index(-1) {}
    explicit AbsoluteIndex(SPInt i) : Index(i) {}
    AbsoluteIndex(GlobalSlotIndex ind) : Index(static_cast<SPInt>(ind.Get()) - 1) {}
    SPInt Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
};

inline GlobalSlotIndex::GlobalSlotIndex(AbsoluteIndex ind)
    : Index(static_cast<unsigned long>(ind.Get() + 1))
{
}

namespace Instances {
namespace fl {
    class Object {
    public:
        virtual ~Object() {}
    };
} // namespace fl

namespace fl_vec {

template <class T>
class VectorBase {
public:
    virtual ~VectorBase() {}
    virtual unsigned long GetArraySize() const;
};

class Vector_int : public Instances::fl::Object {
public:
    char pad[56];
    VectorBase<long> V;

    inline AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const
    {
        const unsigned long size = V.GetArraySize();
        if (!ind.IsValid())
        {
            if (size > 0)
                return AbsoluteIndex(0);
            return AbsoluteIndex(-1);
        }
        int b = (int)(static_cast<UPInt>(ind.Get()) < (size - 1)) & 0xff;
        if (b)
            return AbsoluteIndex(ind.Get() + 1);
        return AbsoluteIndex(-1);
    }

    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x1422c8d20
GlobalSlotIndex Vector_int::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));
    if (aind.IsValid())
        result = GlobalSlotIndex(aind);
    return result;
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_GetNextDynPropIndex

// @f4 0x1422c8d90  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:329
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetNextDynPropIndex {
namespace Scaleform { namespace GFx { namespace AS3 {

typedef intptr_t SPInt;
typedef size_t UPInt;
typedef unsigned int UInt32;

class AbsoluteIndex;

class GlobalSlotIndex {
public:
    unsigned long Index;
    GlobalSlotIndex() : Index(0) {}
    GlobalSlotIndex(unsigned long i) : Index(i) {}
    GlobalSlotIndex(AbsoluteIndex ind);
    unsigned long Get() const { return Index; }
};

class AbsoluteIndex {
public:
    SPInt Index;
    AbsoluteIndex() : Index(-1) {}
    AbsoluteIndex(SPInt i) : Index(i) {}
    AbsoluteIndex(GlobalSlotIndex ind) : Index(static_cast<SPInt>(ind.Get()) - 1) {}
    SPInt Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
};

inline GlobalSlotIndex::GlobalSlotIndex(AbsoluteIndex ind)
    : Index(static_cast<unsigned long>(ind.Get() + 1))
{
}

namespace Instances { namespace fl {
    class Object {
    public:
        virtual ~Object() {}
    };
}}

template <class T>
class VectorBase {
public:
    virtual ~VectorBase() {}
    virtual unsigned long GetArraySize() const { return 0; }
};

class Value {};

namespace Instances { namespace fl_vec {

class Vector_object : public Instances::fl::Object {
public:
    char pad[56];
    VectorBase<Value> V;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

inline AbsoluteIndex Vector_object::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const unsigned long size = V.GetArraySize();
    if (!ind.IsValid())
    {
        if (size > 0)
            return AbsoluteIndex(0);
        return AbsoluteIndex(-1);
    }
    int b = (int)(static_cast<UPInt>(ind.Get()) < (size - 1)) & 0xff;
    if (b)
        return AbsoluteIndex(ind.Get() + 1);
    return AbsoluteIndex(-1);
}

// src: PC_PDB_2019 0x1422c8d90
GlobalSlotIndex Vector_object::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));
    if (aind.IsValid())
        result = GlobalSlotIndex(aind);
    return result;
}

}} // namespace Instances::fl_vec
}}} // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetNextDynPropIndex

// @f4 0x1422c8e00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:321
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_GetNextDynPropIndex {
#pragma warning(disable: 4806)

// src: PC_PDB_2019 0x1422c8e00

namespace Scaleform {
namespace GFx {
namespace AS3 {

typedef intptr_t SPInt;
typedef size_t UPInt;
typedef uint32_t UInt32;

class AbsoluteIndex;

class GlobalSlotIndex
{
public:
    unsigned long Index;

    GlobalSlotIndex() : Index(0) {}
    explicit GlobalSlotIndex(unsigned long ind) : Index(ind) {}
    GlobalSlotIndex(AbsoluteIndex ind);
    unsigned long Get() const { return Index; }
    bool IsValid() const { return Index != 0; }
};

class AbsoluteIndex
{
public:
    SPInt Index;

    AbsoluteIndex() : Index(-1) {}
    explicit AbsoluteIndex(SPInt ind) : Index(ind) {}
    AbsoluteIndex(GlobalSlotIndex ind) : Index(static_cast<SPInt>(ind.Get()) - 1) {}
    SPInt Get() const { return Index; }
    bool IsValid() const { return Index >= 0; }
};

inline GlobalSlotIndex::GlobalSlotIndex(AbsoluteIndex ind)
    : Index(static_cast<unsigned long>(ind.Get() + 1))
{
}

template <typename T>
class VectorBase
{
public:
    virtual ~VectorBase();
    virtual unsigned long GetArraySize() const;
};

namespace Instances {
namespace fl {
class Object
{
public:
    virtual ~Object();
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    char pad[56];
};
} // namespace fl

namespace fl_vec {

class Vector_uint : public Instances::fl::Object
{
public:
    VectorBase<unsigned long> V;

    AbsoluteIndex GetNextArrayIndex(AbsoluteIndex ind) const;
    virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
};

inline AbsoluteIndex Vector_uint::GetNextArrayIndex(AbsoluteIndex ind) const
{
    const unsigned long size = V.GetArraySize();
    if (!ind.IsValid())
    {
        if (size > 0)
            return AbsoluteIndex(0);
        return AbsoluteIndex(-1);
    }
    int b = (static_cast<UPInt>(ind.Get()) < (size - 1)) & 0xff;
    if (b)
        return AbsoluteIndex(ind.Get() + 1);
    return AbsoluteIndex(-1);
}

GlobalSlotIndex Vector_uint::GetNextDynPropIndex(GlobalSlotIndex ind) const
{
    GlobalSlotIndex result(0);
    const AbsoluteIndex aind = GetNextArrayIndex(AbsoluteIndex(ind));
    if (aind.IsValid())
        result = GlobalSlotIndex(aind);
    return result;
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_GetNextDynPropIndex

// @f4 0x1422c8e70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:313
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_GetNextPropertyName {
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
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};
}
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c8e70
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
    {
        if ((name.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
            if (bWeak)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&name);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&name);
        }
        name.Flags &= 0xffffffe0;
        return;
    }
    const unsigned int uiValue = ind.Index - 1;
    if ((name.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&name);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&name);
    }
    name.Flags &= 0xffffffe3;
    name.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = uiValue;
    name.value = temp;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_GetNextPropertyName

// @f4 0x1422c8f00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:313
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_GetNextPropertyName {
namespace Scaleform { namespace GFx { namespace AS3 {

class GlobalSlotIndex
{
public:
    unsigned long Index;
};

class Value
{
public:
    struct Extra { void* p; };
    struct VU
    {
        union
        {
            int VInt;
            unsigned int VUInt;
            double Number;
            void* pPtr;
        };
        void* pExtra;
    };

    void Scaleform_GFx_AS3_Value_ReleaseInternal_();
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    int GetKind() const { return (int)(Flags & 0x1f); }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal_();
        }
    }

    void SetUndefined()
    {
        Release();
        Flags &= ~0x1fu;
    }

    void SetSInt32(int v)
    {
        Release();
        Flags = (Flags & ~0x1cu) | 3;
        VU tmp;
        tmp.VInt = v;
        value = tmp;
    }

private:
    void ReleaseWeakRef();
public:
    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances { namespace fl_vec {

class Vector_double
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x1422c8f00
void Vector_double::GetNextPropertyName(Value& name, GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
        name.SetUndefined();
    else
    {
        int v = (int)ind.Index - 1;
        name.SetSInt32(v);
    }
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_GetNextPropertyName

// @f4 0x1422c8f90  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:313
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_GetNextPropertyName {
namespace Scaleform { namespace GFx { namespace AS3 {

class GlobalSlotIndex
{
public:
    unsigned long Index;
};

class Value
{
public:
    struct Extra { void* p; };
    struct VU
    {
        union
        {
            int VInt;
            unsigned int VUInt;
            double Number;
            void* pPtr;
        };
        void* pExtra;
    };

    void Scaleform_GFx_AS3_Value_ReleaseInternal_();
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    int GetKind() const { return (int)(Flags & 0x1f); }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal_();
        }
    }

    void SetUndefined()
    {
        Release();
        Flags &= ~0x1fu;
    }

    void SetSInt32(int v)
    {
        Release();
        Flags = (Flags & ~0x1cu) | 3;
        VU tmp;
        tmp.VInt = v;
        value = tmp;
    }

private:
    void ReleaseWeakRef();
public:
    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances { namespace fl_vec {

class Vector_int
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};

// src: PC_PDB_2019 0x1422c8f90
void Vector_int::GetNextPropertyName(Value& name, GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
        name.SetUndefined();
    else
    {
        int v = (int)ind.Index - 1;
        name.SetSInt32(v);
    }
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_GetNextPropertyName

// @f4 0x1422c9020  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:321
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetNextPropertyName {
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
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

namespace Instances
{
namespace fl_vec
{
class Vector_object
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};
}
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c9020
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
    {
        if ((name.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
            if (bWeak)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&name);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&name);
        }
        name.Flags &= 0xffffffe0;
        return;
    }
    const unsigned int uiValue = ind.Index - 1;
    if ((name.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&name);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&name);
    }
    name.Flags &= 0xffffffe3;
    name.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = uiValue;
    name.value = temp;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetNextPropertyName

// @f4 0x1422c90b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:313
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_GetNextPropertyName {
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
        double dValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};

class GlobalSlotIndex
{
public:
    unsigned int Index;                     // +0x00
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
};
}
}
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c90b0
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::GetNextPropertyName(
    Scaleform::GFx::AS3::Value& name, Scaleform::GFx::AS3::GlobalSlotIndex ind) const
{
    if (ind.Index == 0)
    {
        if ((name.Flags & 0x1f) > 9)
        {
            const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
            if (bWeak)
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&name);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&name);
        }
        name.Flags &= 0xffffffe0;
        return;
    }
    const unsigned int uiValue = ind.Index - 1;
    if ((name.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(name.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&name);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&name);
    }
    name.Flags &= 0xffffffe3;
    name.Flags |= 3;
    Scaleform::GFx::AS3::Value::VU temp;
    temp.uiValue = uiValue;
    name.value = temp;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_GetNextPropertyName

// @f4 0x1422c9770  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:351
namespace ns_Scaleform_GFx_AS3_VectorBase_long_GetValue {
struct VU
{
    uint32_t value;
    uint32_t unk04;
    uint64_t unk08;
};

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU data;
};

struct SourceObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t* values;
};

void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* flags);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* flags);

void Scaleform_GFx_AS3_VectorBase_long_GetValue(SourceObject* source, uint32_t ind, Value* v)
{
    uint32_t value = source->values[ind];
    uint32_t flagsValue = v->flags;

    int lowBits = (int)(flagsValue & 0x1f);
    if (lowBits > 9)
    {
        if (((uint8_t)(flagsValue >> 9) & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(v);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(v);
    }

    v->flags &= 0xffffffe2;
    v->flags |= 2;

    VU data;
    data.value = value;
    v->data = data;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_GetValue

// @f4 0x1422c97d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:351
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_GetValue {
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

template <class T>
class VectorBase
{
public:
    virtual void GetValue(unsigned long ind, Value& v) const;

    unsigned char m_pad_0008[0x10];         // +0x08
    T* m_pData;                             // +0x18
};
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c97d0
template <class T>
void Scaleform::GFx::AS3::VectorBase<T>::GetValue(unsigned long ind, Scaleform::GFx::AS3::Value& v) const
{
    const unsigned int uiValue = static_cast<unsigned int>(m_pData[ind]);
    if ((v.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(v.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&v);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&v);
    }
    v.Flags &= 0xffffffe3;
    v.Flags |= 3;
    Value::VU temp;
    temp.uiValue = uiValue;
    v.value = temp;
}

template class Scaleform::GFx::AS3::VectorBase<unsigned long>;
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_GetValue

// @f4 0x1422c9830  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:351
namespace ns_Scaleform_GFx_AS3_VectorBase_double_GetValue {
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
    virtual void GetValue(unsigned long ind, Value& v) const;

    unsigned char m_pad_0008[0x10];         // +0x08
    T* m_pData;                             // +0x18
};
}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

// src: PC_PDB_2019 0x1422c9830
template <>
void Scaleform::GFx::AS3::VectorBase<double>::GetValue(unsigned long ind, Scaleform::GFx::AS3::Value& v) const
{
    const double dValue = m_pData[ind];
    if ((v.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(v.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&v);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&v);
    }
    v.Flags &= 0xffffffe4;
    v.Flags |= 4;
    Value::VU temp;
    temp.dValue = dValue;
    v.value = temp;
}

template class Scaleform::GFx::AS3::VectorBase<double>;
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_GetValue

// @f4 0x1422c9890  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:351
namespace ns_Scaleform_GFx_AS3_VectorBase_GetValue {
struct TableHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** entries;
};

void Scaleform_GFx_AS3_Value_Assign_ASStringNode(void* target, void* entry);

void Scaleform_GFx_AS3_VectorBase_GetValue(TableHolder* holder, uint32_t ind, void* v)
{
    void* entry = holder->entries[ind];
    Scaleform_GFx_AS3_Value_Assign_ASStringNode(v, entry);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_GetValue

// @f4 0x1422c98b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:351
extern void Scaleform_GFx_AS3_Value_Assign_AS3_All(uint64_t, uint64_t);

void Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_GetValue(int64_t self,uint32_t ind,uint64_t v)
{
  Scaleform_GFx_AS3_Value_Assign_AS3_All((uint64_t)(v), (uint64_t)((uint64_t)ind * 0x20 + *(int64_t *)(self + 0x18)));
  return;
}

// @f4 0x1422c98d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:352
namespace ns_Scaleform_GFx_AS3_VectorBase_long_GetValueUnsafe {
// addr: 0x1422c98d0
// src: reasoned from the instruction sequence

struct TableHolder {
    uint64_t pad00;
    uint64_t pad08;
    uint64_t pad10;
    uint32_t* table;
};

struct VU {
    uint64_t first;
    uint64_t second;
};

struct Value {
    uint32_t flags;
    uint8_t pad04[12];
    VU data;
};

void Scaleform_GFx_AS3_VectorBase_long_GetValueUnsafe(TableHolder* holder, uint32_t ind, Value* v)
{
    VU local;
    *(uint32_t*)&local.first = holder->table[ind];
    v->flags = (v->flags & 0xFFFFFFE2u) | 2u;
    v->data = local;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_GetValueUnsafe

// @f4 0x1422c9910  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:352
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_GetValueUnsafe {
// addr: 0x1422c9910
// src: reasoned from instruction semantics

struct IndexTable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t* indices;
};

struct VU {
    uint32_t x;
    uint32_t y;
    uint64_t z;
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    VU data;
};

void Scaleform_GFx_AS3_VectorBase_unsigned_long_GetValueUnsafe(IndexTable* table, uint32_t ind, Value* v)
{
    VU d;
    d.x = table->indices[ind];

    v->flags = (v->flags & 0xffffffe3) | 3;
    v->data = d;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_GetValueUnsafe

// @f4 0x1422c9950  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:352
namespace ns_Scaleform_GFx_AS3_VectorBase_double_GetValueUnsafe {
// src: PDB 1.10.155

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value {
public:
    struct V1U {
        double VNumber;
        double VNumber2;
    };
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    V1U value;

    __forceinline void SetNumber(double n) {
        V1U tmp;
        tmp.VNumber = n;
        Flags = (Flags & ~0x1fu) | 4u;
        value = tmp;
    }
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    void* pVM;
    T* Data;
    size_t Size;
    void GetValueUnsafe(uint32_t ind, Value& v) const;
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<double>::GetValueUnsafe(uint32_t ind, Value& v) const {
    v.SetNumber(Data[ind]);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_GetValueUnsafe

// @f4 0x1422c9990  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:352
namespace ns_Scaleform_GFx_AS3_VectorBase_GetValueUnsafe {
struct TableHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void** entries;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_ASStringNode(void* target, void* entry);

void Scaleform_GFx_AS3_VectorBase_GetValueUnsafe(TableHolder* holder, uint32_t ind, void* v)
{
    void* entry = holder->entries[ind];
    Scaleform_GFx_AS3_Value_AssignUnsafe_ASStringNode(v, entry);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_GetValueUnsafe

// @f4 0x1422c99b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:352
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_AS3_All(uint64_t, uint64_t);

void Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_GetValueUnsafe(int64_t self,uint32_t ind,uint64_t v)
{
  Scaleform_GFx_AS3_Value_AssignUnsafe_AS3_All((uint64_t)(v), (uint64_t)((uint64_t)ind * 0x20 + *(int64_t *)(self + 0x18)));
  return;
}

// @f4 0x1422c99d0  Scaleform/gfx/as3/as3_vm.h:2328
namespace ns_Scaleform_GFx_AS3_VM_GetVectorNamespace {
struct VM;

struct VM
{
    uint8_t pad0[0x1b8];
    void* m1b8; // +0x1b8
    void* GetVectorNamespace();
};


void* VM::GetVectorNamespace()
{
    return m1b8;
}
}   // namespace ns_Scaleform_GFx_AS3_VM_GetVectorNamespace

// @f4 0x1422c99e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:381
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_HasProperty {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
{
public:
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_HasProperty(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& prop_name, bool check_prototype)
{
    unsigned long ind;
    if (Scaleform::GFx::AS3::GetVectorInd(prop_name, ind).unknown000 != 0)
        return ind < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(prop_name, check_prototype);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_HasProperty

// @f4 0x1422c9a50  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:381
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_HasProperty {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
{
public:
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_HasProperty(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& prop_name, bool check_prototype)
{
    unsigned long ind;
    if (Scaleform::GFx::AS3::GetVectorInd(prop_name, ind).unknown000 != 0)
        return ind < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(prop_name, check_prototype);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_HasProperty

// @f4 0x1422c9ac0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:381
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_HasProperty {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
{
public:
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_HasProperty(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& prop_name, bool check_prototype)
{
    unsigned long ind;
    if (Scaleform::GFx::AS3::GetVectorInd(prop_name, ind).unknown000 != 0)
        return ind < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(prop_name, check_prototype);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_HasProperty

// @f4 0x1422c9b30  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:398
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_HasProperty {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
{
public:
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_HasProperty(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& prop_name, bool check_prototype)
{
    unsigned long ind;
    if (Scaleform::GFx::AS3::GetVectorInd(prop_name, ind).unknown000 != 0)
        return ind < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(prop_name, check_prototype);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_HasProperty

// @f4 0x1422c9ba0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:381
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_HasProperty {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Multiname
{
};

class CheckResult
{
public:
    CheckResult();
    uint8_t unknown000;
};

CheckResult GetVectorInd(Multiname const& name, unsigned long& index);

class Object
{
public:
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
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual bool HasProperty(Multiname const& name, bool flag);
};

namespace Instances {
namespace fl_vec {

class Vector_String : public Object
{
public:
    uint8_t unknown008[0x58];
    uint32_t length;
};

}
}
}
}
}

bool Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_HasProperty(Scaleform::GFx::AS3::Instances::fl_vec::Vector_String* object, Scaleform::GFx::AS3::Multiname const& prop_name, bool check_prototype)
{
    unsigned long ind;
    if (Scaleform::GFx::AS3::GetVectorInd(prop_name, ind).unknown000 != 0)
        return ind < object->length;
    return object->Scaleform::GFx::AS3::Object::HasProperty(prop_name, check_prototype);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_HasProperty

// @f4 0x1422c9d20  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:984
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_IndexOf {
extern uint64_t Scaleform_GFx_AS3_StrictEqual(uint64_t, uint64_t);

void Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_IndexOf(int64_t self,uint32_t *result,uint64_t searchElement,int fromIndex)
{
  char strictEqual;
  uint64_t value2;
  int64_t value3;

  value2 = (uint64_t)fromIndex;
  if (value2 < *(uint32_t *)(self + 0x20)) {
    value3 = value2 << 5;
    do {
      strictEqual = (char)Scaleform_GFx_AS3_StrictEqual((uint64_t)(*(int64_t *)(self + 0x18) + value3), (uint64_t)(searchElement));
      if (strictEqual != '\0') {
        *result = (int)value2;
        return;
      }
      value2 = value2 + 1;
      value3 = value3 + 0x20;
    } while (value2 < *(uint32_t *)(self + 0x20));
  }
  *result = 0xffffffff;
  return;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_IndexOf

// @f4 0x1422c9db0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:947
namespace ns_Scaleform_GFx_AS3_VectorBase_long_Insert {
typedef unsigned __int64 UPInt;
extern "C" void* __cdecl memmove(void* dst, const void* src, UPInt count);

namespace Scaleform
{

template <class T, int SID>
struct AllocatorDH
{
};

struct ArrayDefaultPolicy
{
public:
    ArrayDefaultPolicy() : Capacity(0)
    {
    }
    unsigned __int64 GetCapacity() const
    {
        return Capacity;
    }
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    typedef T ValueType;

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
public:
    void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.GetCapacity() >> 1))
                this->Reserve(pheapAddr, newSize);
        }
        else if (newSize > this->Policy.GetCapacity())
        {
            this->Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void Resize(unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
        {
        }
    }

    void InsertAt(unsigned __int64 index, const T& val)
    {
        this->Resize(this->Size + 1);
        if (index < this->Size - 1)
            memmove(this->Data + index + 1, this->Data + index, (this->Size - 1 - index) * sizeof(T));
        T* p = this->Data + index;
        if (p)
            *p = val;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    unsigned long Flags;
    unsigned long m_pad;
    double Bonus;
    union VU
    {
        int Int32;
        unsigned int UInt32;
        double Number;
    } value;
    unsigned long m_pad2[2];

    operator int() const
    {
        return value.Int32;
    }
};

template <class T>
class VectorBase
{
protected:
    char m_pad[0x18];
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

public:
    const ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>& GetValueA() const
    {
        return ValueA;
    }
};

// src: PC_PDB_2019 0x1422c9db0
template <class T>
void VectorBase<T>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i)
        ValueA.InsertAt(pos + i, typename ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>::ValueType(argv[i]));
}

template class VectorBase<long>;

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_Insert

// @f4 0x1422c9e90  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:947
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Insert {
typedef unsigned __int64 UPInt;
extern "C" void* __cdecl memmove(void* dst, const void* src, UPInt count);

namespace Scaleform
{

template <class T, int SID>
struct AllocatorDH
{
};

struct ArrayDefaultPolicy
{
public:
    ArrayDefaultPolicy() : Capacity(0)
    {
    }
    unsigned __int64 GetCapacity() const
    {
        return Capacity;
    }
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    typedef T ValueType;

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
public:
    void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.GetCapacity() >> 1))
                this->Reserve(pheapAddr, newSize);
        }
        else if (newSize > this->Policy.GetCapacity())
        {
            this->Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void Resize(unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
        {
        }
    }

    void InsertAt(unsigned __int64 index, const T& val)
    {
        this->Resize(this->Size + 1);
        if (index < this->Size - 1)
            memmove(this->Data + index + 1, this->Data + index, (this->Size - 1 - index) * sizeof(T));
        T* p = this->Data + index;
        if (p)
            *p = val;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    unsigned long Flags;
    unsigned long m_pad;
    double Bonus;
    union VU
    {
        int Int32;
        unsigned int UInt32;
        double Number;
    } value;
    unsigned long m_pad2[2];

    operator int() const
    {
        return value.Int32;
    }
};

template <class T>
class VectorBase
{
protected:
    char m_pad[0x18];
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

public:
    const ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>& GetValueA() const
    {
        return ValueA;
    }
};

// src: PC_PDB_2019 0x1422c9db0
template <class T>
void VectorBase<T>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i)
        ValueA.InsertAt(pos + i, typename ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>::ValueType(argv[i]));
}

template class VectorBase<unsigned long>;

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Insert

// @f4 0x1422c9f70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:947
namespace ns_Scaleform_GFx_AS3_VectorBase_double_Insert {
typedef unsigned __int64 UPInt;
extern "C" void* __cdecl memmove(void* dst, const void* src, UPInt count);

namespace Scaleform
{

template <class T, int SID>
struct AllocatorDH
{
};

struct ArrayDefaultPolicy
{
public:
    ArrayDefaultPolicy() : Capacity(0)
    {
    }
    unsigned __int64 GetCapacity() const
    {
        return Capacity;
    }
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    typedef T ValueType;

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
public:
    void* pHeap;

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.GetCapacity() >> 1))
                this->Reserve(pheapAddr, newSize);
        }
        else if (newSize > this->Policy.GetCapacity())
        {
            this->Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void Resize(unsigned __int64 newSize)
    {
        unsigned __int64 oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
        {
        }
    }

    void InsertAt(unsigned __int64 index, const T& val)
    {
        this->Resize(this->Size + 1);
        if (index < this->Size - 1)
            memmove(this->Data + index + 1, this->Data + index, (this->Size - 1 - index) * sizeof(T));
        T* p = this->Data + index;
        if (p)
            *p = val;
    }
};

namespace GFx
{
namespace AS3
{

class Value
{
public:
    unsigned long Flags;
    unsigned long m_pad;
    double Bonus;
    union VU
    {
        int Int32;
        unsigned int UInt32;
        double Number;
    } value;
    unsigned long m_pad2[2];

    operator int() const
    {
        return value.Int32;
    }
    operator double() const
    {
        return value.Number;
    }
};

template <class T>
class VectorBase
{
protected:
    char m_pad[0x18];
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);

public:
    const ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>& GetValueA() const
    {
        return ValueA;
    }
};

// src: PC_PDB_2019 0x1422c9db0
template <class T>
void VectorBase<T>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i)
        ValueA.InsertAt(pos + i, typename ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>::ValueType(argv[i]));
}

template class VectorBase<double>;

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_Insert

// @f4 0x1422ca060  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:947
namespace ns_Scaleform_GFx_AS3_VectorBase_Insert {
// src: PC_PDB_2019 0x1422ca060
extern "C" void* __cdecl memmove_2(void* dst, const void* src, size_t n);
namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T>
class Ptr {
public:
    T* pObject;
    Ptr(T* p) throw() : pObject(p) {
        if (pObject)
            ++pObject->refCount;
    }
    ~Ptr() throw() {
        T* p = pObject;
        if (p && --p->refCount == 0)
            p->ReleaseNode();
    }
    Ptr(Ptr const& other) throw() {
        T* p = other.pObject;
        if (p)
            ++p->refCount;
        pObject = p;
    }
};

template <class T, class Allocator, class Policy>
struct ArrayDataBase {
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
    const void* pHeap;
    void ResizeNoConstruct(const void* heap, unsigned __int64 size) throw();
};

template <class T, int SID, class Policy>
struct ArrayDH {
    ArrayDataBase<T, AllocatorDH<T, SID>, Policy> D;
};

namespace GFx {
struct ASStringNode {
    char pad[0x18];
    long refCount;
    void ReleaseNode() throw();
};

namespace AS3 {
class Value {
public:
    char pad[16];
    struct VU {
        ASStringNode* pObject;
        char tail[8];
    } value;
};

template <class T>
class VectorBase {
    char base[24];
public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
protected:
    void Insert(unsigned __int64 pos, unsigned int argc, Value const* argv);
};

template <>
void VectorBase<Ptr<ASStringNode> >::Insert(unsigned __int64 pos, unsigned int argc, Value const* argv)
{
    unsigned __int64 n = argc;
    if ((unsigned int)n == 0)
        return;

    unsigned __int64 posOffset = pos * sizeof(Ptr<ASStringNode>);
    do {
        ASStringNode* value = argv->value.pObject;
        if (value)
            ++value->refCount;
        ArrayDataBase<Ptr<ASStringNode>, AllocatorDH<Ptr<ASStringNode>, 2>, ArrayDefaultPolicy>& a = ValueA.D;
        unsigned __int64 oldSize = a.Size;
        unsigned __int64 newSize = oldSize + 1;
        a.ResizeNoConstruct(a.pHeap, newSize);
        if (newSize > oldSize) {
            void** p = (void**)a.Data + oldSize;
            unsigned __int64 count = newSize - oldSize;
            while (count != 0) {
                if (p)
                    *p = 0;
                ++p;
                --count;
            }
        }

        if (pos < a.Size - 1) {
            unsigned char* data = (unsigned char*)a.Data;
            memmove_2(data + posOffset + 8, data + posOffset,
                         (a.Size - pos - 1) * sizeof(Ptr<ASStringNode>));
        }

        Ptr<ASStringNode>* slot = (Ptr<ASStringNode>*)((unsigned char*)a.Data + posOffset);
        if (slot) {
            if (value)
                ++value->refCount;
            slot->pObject = value;
        }
        if (value && --value->refCount == 0)
            value->ReleaseNode();
        posOffset += 8;
        ++argv;
        ++pos;
        --n;
    } while (n != 0);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Insert

// @f4 0x1422ca270  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_long {
// src: PC_PDB_2019 0x1422ca270

// The linker's entry for the block move the array uses.
void memmove_2(void* dst, const void* src, unsigned __int64 count);

namespace Scaleform
{

struct ArrayDefaultPolicy
{
};

template <typename T, int N>
struct AllocatorDH
{
};

template <typename T, typename Allocator, typename Policy>
class ArrayDataDH
{
public:
    void Resize(unsigned __int64 size);

    T* m_pData;               // 0x00
    unsigned __int64 m_size;  // 0x08
};

template <typename Data>
class ArrayBase
{
public:
    void InsertAt(unsigned __int64 index, const long& val);

    Data m_data;  // 0x00
};

typedef ArrayDataDH<long, AllocatorDH<long, 2>, ArrayDefaultPolicy> LongArrayData;

void ArrayBase<LongArrayData>::InsertAt(unsigned __int64 index, const long& val)
{
    m_data.Resize(m_data.m_size + 1);

    if (index < m_data.m_size - 1)
        memmove_2(&m_data.m_pData[index + 1], &m_data.m_pData[index],
                      (m_data.m_size - index - 1) * sizeof(long));

    long* pSlot = &m_data.m_pData[index];
    if (pSlot != 0)
        *pSlot = val;
}

template class ArrayBase<LongArrayData>;

}  // namespace Scaleform
}   // namespace ns_Scaleform_ArrayBase_InsertAt_long

// @f4 0x1422ca2e0  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_ulong {
namespace Scaleform
{
struct ArrayDefaultPolicy_2ca2e0
{
};

template <typename T, int N>
struct AllocatorDH_2ca2e0
{
};

template <typename T, typename Allocator, typename Policy>
struct ArrayDataDH
{
    uint64_t Data;
    uint64_t Size;

    void Resize(uint64_t size);
};

template <typename DataT>
class ArrayBase_2ca2e0
{
public:
    void InsertAt(uint64_t index, const unsigned long& val);

    DataT Data;
};
}

void Scaleform_ArrayDataDH_Resize_ulong(void* obj, uint64_t size);
void memmove_2(void* dst, const void* src, uint64_t size);

// src: PC_PDB_2019 0x1422ca2e0
void Scaleform::ArrayBase_2ca2e0<Scaleform::ArrayDataDH<unsigned long, Scaleform::AllocatorDH_2ca2e0<unsigned long, 2>, Scaleform::ArrayDefaultPolicy_2ca2e0>>::InsertAt(uint64_t index, const unsigned long& val)
{
    uint64_t newSize = Data.Size + 1;
    Scaleform_ArrayDataDH_Resize_ulong(&Data, newSize);

    uint64_t tailSize = Data.Size - index;
    if (index < Data.Size - 1)
    {
        memmove_2(reinterpret_cast<uint8_t*>(Data.Data) + (index + 1) * 4,
                      reinterpret_cast<uint8_t*>(Data.Data) + index * 4,
                      tailSize * 4 - 4);
    }

    uint32_t* slot = reinterpret_cast<uint32_t*>(Data.Data) + index;
    if (slot != nullptr)
    {
        *slot = val;
    }
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_ulong

// @f4 0x1422ca350  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_double {
struct Buffer
{
    void** items;
    uint64_t count;
};

extern "C" void Scaleform_ArrayDataDH_Resize_double(Buffer* object, uint64_t count);
extern "C" void memmove_2(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_InsertAt_double(Buffer* object, uint64_t index, void* const& val)
{
    Scaleform_ArrayDataDH_Resize_double(object, object->count + 1);
    uint64_t count = object->count;
    if (index < count - 1)
    {
        void** items = object->items;
        memmove_2(&items[index + 1], &items[index], (count - index - 1) * 8);
    }
    void** slot = &object->items[index];
    if (slot != NULL)
        *slot = val;
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_double

// @f4 0x1422ca3c0  Scaleform/kernel/sf_array.h:597
namespace ns_Scaleform_ArrayBase_InsertAt_ASStringNode {
// src: PDB 1.10.155

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(void* self, const void* heap, size_t newSize);
extern "C" void* memmove_2(void* dst, const void* src, size_t n);


struct Ptr {
    ASStringNode* pObject;
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src) {
        if (src.pObject) {
            ++src.pObject->RefCount;
        }
        pObject = src.pObject;
    }
};

struct ArrDataDH {
    Ptr* Data;
    size_t Size;
    size_t Capacity;
    const void* pHeap;

    void Resize(size_t newSize) {
        size_t oldSize = Size;
        Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(this, pHeap, newSize);
        if (newSize > oldSize) {
            Ptr* p = Data + oldSize;
            size_t cnt = newSize - oldSize;
            for (size_t i = 0; i < cnt; ++i, ++p) {
                ::new (p) Ptr();
            }
        }
    }
};

struct ArrBase {
    ArrDataDH Data;

    void InsertAt(size_t index, const Ptr& val);
};

void ArrBase::InsertAt(size_t index, const Ptr& val) {
    Data.Resize(Data.Size + 1);
    if (index < Data.Size - 1) {
        memmove_2(Data.Data + index + 1, Data.Data + index, (Data.Size - index - 1) * sizeof(Ptr));
    }
    ::new (Data.Data + index) Ptr(val);
}
}   // namespace ns_Scaleform_ArrayBase_InsertAt_ASStringNode

// @f4 0x1422ca490  Scaleform/kernel/sf_array.h:613
namespace ns_Scaleform_ArrayBase_InsertMultipleAt_long {
extern "C" void Scaleform_ArrayDataDH_Resize_long(void* self, size_t count);
extern "C" void memmove_2(void* dst, const void* src, size_t count);

struct ArrayBase
{
    int* m_data;
    size_t m_size;
    void InsertMultipleAt(size_t index, size_t count, const int& value);
};

// src: PC_PDB_2019 0x1422ca490
void ArrayBase::InsertMultipleAt(size_t index, size_t num, const int& val)
{
    Scaleform_ArrayDataDH_Resize_long(this, m_size + num);
    size_t size = m_size;
    if (index < size - num)
    {
        memmove_2(m_data + index + num, m_data + index, (size - index - num) * 4);
    }
    if (num)
    {
        size_t offset = index * 4;
        do
        {
            int* slot = (int*)((char*)m_data + offset);
            if (slot)
                *slot = val;
            offset += 4;
        } while (--num != 0);
    }
}
}   // namespace ns_Scaleform_ArrayBase_InsertMultipleAt_long

// @f4 0x1422ca530  Scaleform/kernel/sf_array.h:613
namespace ns_Scaleform_ArrayBase_InsertMultipleAt_ulong {
// src: PC_PDB_2019 0x1422ca530 (declaration types; members are read and written at byte offsets)

void Scaleform_ArrayDataDH_Resize_ulong(uint8_t*, uint64_t);
void memmove_2(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_InsertMultipleAt_ulong(uint8_t* self, uint64_t index, uint64_t num, uint8_t* val)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    Scaleform_ArrayDataDH_Resize_ulong(self, (*(uint64_t*)(self + 0x8) + num));
    if ((index < (*(uint64_t*)(self + 0x8) - num))) {
        memmove_2((*(uint64_t*)(self) + ((index + num) * (uint64_t)4)), (*(uint64_t*)(self) + (index * (uint64_t)4)), (((*(uint64_t*)(self + 0x8) - index) - num) << (uint8_t)0x2), *(uint64_t*)(self));
    }
    if ((num != (uint64_t)0)) {
        v0 = (index * (uint64_t)4);
        v1 = num;
        do {
            if (((*(uint64_t*)(self) + v0) != (uint64_t)0)) {
                *(uint32_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)(self) + v0)) = *(uint32_t*)(val);
            }
            v0 = (v0 + (uint64_t)4);
            v1 = (v1 - (uint64_t)1);
        } while ((v1 != (uint64_t)0));
        v2 = v1;
    } else {
        v2 = (uint64_t)0;
    }
}
}   // namespace ns_Scaleform_ArrayBase_InsertMultipleAt_ulong

// @f4 0x1422ca5d0  Scaleform/kernel/sf_array.h:613
namespace ns_Scaleform_ArrayBase_InsertMultipleAt_double {
extern "C" void* memmove(void* dst, const void* src, size_t count);

namespace Scaleform {

struct ArrayDefaultPolicy {};

template <class T, int N>
struct AllocatorDH {};

template <class T, class A, class P>
struct ArrayDataDH {
    T* pData;
    size_t Size;
    size_t Capacity;
    char reserved[8];

    void Resize(size_t newSize);
};

template <class D>
struct ArrayBase {
    D Data;

    void InsertMultipleAt(size_t index, size_t num, double const& val);
};

} // namespace Scaleform

typedef Scaleform::ArrayBase<Scaleform::ArrayDataDH<double, Scaleform::AllocatorDH<double, 2>, Scaleform::ArrayDefaultPolicy> > DoubleArrayBase;

void DoubleArrayBase::InsertMultipleAt(size_t index, size_t num, double const& val) // src: PC_PDB_2019 0x1422ca5d0
{
    Data.Resize(Data.Size + num);
    if (index < Data.Size - num)
        memmove(Data.pData + index + num, Data.pData + index, (Data.Size - index - num) * sizeof(double));
    for (size_t i = 0; i < num; ++i) {
        double* dest = Data.pData + index + i;
        if (dest)
            *dest = val;
    }
}
}   // namespace ns_Scaleform_ArrayBase_InsertMultipleAt_double

// @f4 0x1422ca6e0  Scaleform/kernel/sf_array.h:613
namespace ns_Scaleform_ArrayBase_InsertMultipleAt_Ptr {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array (SF_Array.h): inserting several copies of one element; later elements move up.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap(pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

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
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace GFx {
struct ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
    unsigned HashFlags;
    unsigned Size;
};
}

// src: PC_PDB_2019 0x1422ca6e0
template void ArrayBase<ArrayDataDH<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy> >::InsertMultipleAt(UPInt index, UPInt num, const ValueType& val);

}
}   // namespace ns_Scaleform_ArrayBase_InsertMultipleAt_Ptr

// @f4 0x1422caad0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:1000
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_LastIndexOf {
struct Value
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct SearchTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Value* elements;
    uint32_t count;
};

bool Scaleform_GFx_AS3_StrictEqual(Value* element, void* context);

void Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_LastIndexOf(SearchTable* table, int32_t* result, void* searchElement, int32_t fromIndex)
{
    uint32_t count = table->count;
    int64_t requested = (int64_t)fromIndex;
    int64_t index = (int64_t)count - 1;
    if (requested < index)
        index = requested;

    for (; index >= 0; --index)
    {
        if (Scaleform_GFx_AS3_StrictEqual(&table->elements[index], searchElement))
        {
            *result = (int32_t)index;
            return;
        }
    }

    *result = -1;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_LastIndexOf

// @f4 0x1422cab60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.h:323
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_MakeInstance {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t Scaleform_GFx_AS3_VectorBase_vftable[];
extern uint8_t Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object2*, void*) throw();
void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_MakeInstance(Object* __restrict apArg1, Object3* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable;
        void* __restrict value3 = (&t->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = t->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = Scaleform_GFx_AS3_VectorBase_vftable;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_MakeInstance

// @f4 0x1422cac00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h:325
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_MakeInstance {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t Scaleform_GFx_AS3_VectorBase_double_vftable[];
extern uint8_t Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object2*, void*) throw();
void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_MakeInstance(Object* __restrict apArg1, Object3* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable;
        void* __restrict value3 = (&t->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = t->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = Scaleform_GFx_AS3_VectorBase_double_vftable;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_MakeInstance

// @f4 0x1422caca0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.h:323
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_MakeInstance {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t Scaleform_GFx_AS3_VectorBase_long_vftable[];
extern uint8_t Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object2*, void*) throw();
void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_MakeInstance(Object* __restrict apArg1, Object3* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_vftable;
        void* __restrict value3 = (&t->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = t->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = Scaleform_GFx_AS3_VectorBase_long_vftable;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_MakeInstance

// @f4 0x1422cad40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.h:332
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_MakeInstance {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_vftable[];
extern uint8_t Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object2*, void*) throw();
void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_MakeInstance(Object* __restrict apArg1, Object3* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable;
        void* __restrict value3 = (&t->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = t->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_vftable;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_MakeInstance

// @f4 0x1422cade0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.h:323
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_MakeInstance {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* __restrict m0;
};

struct Object2
{
    void* __restrict m0;
    bool pad8[56];
    void* m40;
    unsigned char m48;
    bool pad49[7];
    void* m50;
    void* __restrict m58;
    void* m60;
    void* m68;
    void* __restrict m70;
};

struct Object3
{
    uint8_t pad0[0x80];
    Object4* __restrict m80;
};

struct Object4
{
    uint8_t pad0[0x30];
    void* m30;
};

extern uint8_t Scaleform_GFx_AS3_VectorBase_unsigned_long_vftable[];
extern uint8_t Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable[];
Object2* Scaleform_GFx_AS3_Traits_Alloc(void*, void*);
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object2*, void*) throw();
void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_MakeInstance(Object* __restrict apArg1, Object3* t)
{
    Object2* result = Scaleform_GFx_AS3_Traits_Alloc(t, t);
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable;
        void* __restrict value3 = (&t->m80)[0];
        apArg1->m0 = result;
        void* __restrict value4;
        value4 = t->m80->m30;
        (&result->m48)[0] = 0;
        (&result->m40)[0] = Scaleform_GFx_AS3_VectorBase_unsigned_long_vftable;
        result->m50 = value3;
        (&result->m58)[0] = 0;
        result->m60 = 0;
        (&result->m68)[0] = 0;
        result->m70 = value4;
        return apArg1;
    }
    (&apArg1->m0)[0] = result;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_MakeInstance

// @f4 0x1422cae80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:463
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_MakeObject {
struct Object;

struct Object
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

extern unsigned char Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable[];
extern unsigned char Scaleform_GFx_AS3_VectorBase_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);

void Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value8;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)t + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)t + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = Scaleform_GFx_AS3_VectorBase_vftable;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value8);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_MakeObject

// @f4 0x1422caf10  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:463
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_MakeObject {
struct Object;

struct Object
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

extern unsigned char Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable[];
extern unsigned char Scaleform_GFx_AS3_VectorBase_double_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);

void Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value8;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)t + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)t + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = Scaleform_GFx_AS3_VectorBase_double_vftable;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value8);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_MakeObject

// @f4 0x1422cafa0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:463
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_MakeObject {
struct Object;

struct Object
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

extern unsigned char Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_vftable[];
extern unsigned char Scaleform_GFx_AS3_VectorBase_long_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);

void Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value8;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_vftable;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)t + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)t + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = Scaleform_GFx_AS3_VectorBase_long_vftable;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value8);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_MakeObject

// @f4 0x1422cb030  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:495
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_MakeObject {
struct Object;

struct Object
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

extern unsigned char Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable[];
extern unsigned char Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);

void Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value8;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)t + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)t + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_vftable;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value8);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_MakeObject

// @f4 0x1422cb0c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:463
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_MakeObject {
struct Object;

struct Object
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

extern unsigned char Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable[];
extern unsigned char Scaleform_GFx_AS3_VectorBase_unsigned_long_vftable[];
void Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object*, void*);
Object* Scaleform_GFx_AS3_Traits_Alloc(void*, void*, void*);
void Scaleform_GFx_AS3_Value_Pick_Object(void*, Object*);

void Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_MakeObject(void* apArg1, void* apArg2, void* t)
{
    Object* result = (Object*)(Scaleform_GFx_AS3_Traits_Alloc(t, apArg2, t));
    Object* value8;
    if (result != 0)
    {
        Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(result, t);
        result->m0 = Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable;
        void* value1 = *(void**)((uint8_t*)(*(void**)((uint8_t*)t + 0x80)) + 0x30);
        result->m50 = *(void**)((uint8_t*)t + 0x80);
        (&result->m48)[0] = 0;
        result->m40 = Scaleform_GFx_AS3_VectorBase_unsigned_long_vftable;
        result->m58 = 0;
        result->m60 = 0;
        result->m68 = 0;
        (&result->m70)[0] = value1;
        value8 = result;
    }
    else
    {
        value8 = result;
    }
    Scaleform_GFx_AS3_Value_Pick_Object(apArg2, value8);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_MakeObject

// @f4 0x1422cb150  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:225
namespace ns_Scaleform_GFx_AS3_ArrayBase_OfCorrectType_Instances {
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
    CheckResult OfCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const;

    bool Fixed;                     // 0x08
    VM& VMRef;                      // 0x10
};

// src: PC_PDB_2019 0x1422cb150
CheckResult ArrayBase::OfCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const
{
    for (unsigned int i = 0; i < arr.SA.GetSize(); ++i)
    {
        const Value& v = arr.SA.At(i);
        if (!tr.IsParentTypeOf(VMRef.GetClassTraits(v)))
        {
            return CheckResult(false);
        }
    }
    return CheckResult(true);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_OfCorrectType_Instances

// @f4 0x1422cb1e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:154
namespace ns_Scaleform_GFx_AS3_ArrayBase_OfCorrectType_Value {
extern uint64_t Scaleform_GFx_AS3_VM_GetClassTraits(uint64_t, uint64_t);
extern uint64_t Scaleform_GFx_AS3_ClassTraits_Traits_IsParentTypeOf(uint64_t, uint64_t);

uint8_t * Scaleform_GFx_AS3_ArrayBase_OfCorrectType_AS3_Obj_Vec_All(int64_t argument1,uint8_t *argument2,uint64_t v,uint64_t tr)
{
  uint8_t parentTypeOf;
  uint64_t classTraits;

  classTraits = Scaleform_GFx_AS3_VM_GetClassTraits((uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(v));
  parentTypeOf = (uint8_t)Scaleform_GFx_AS3_ClassTraits_Traits_IsParentTypeOf((uint64_t)(tr), (uint64_t)(classTraits));
  *argument2 = parentTypeOf;
  return argument2;
}
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_OfCorrectType_Value

// @f4 0x1422cb220  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:212
namespace ns_Scaleform_GFx_AS3_ArrayBase_OfCorrectType_uint {
struct Container {
    uint8_t unk00[0x10];
    void* context;
};

void* Scaleform_GFx_AS3_VM_GetClassTraits(void* context, void* entry);
bool Scaleform_GFx_AS3_ClassTraits_Traits_IsParentTypeOf(void* arg, void* result);

bool* Scaleform_GFx_AS3_ArrayBase_OfCorrectType_uint(Container* self, bool* result, uint32_t argc, void* argv, void* tr)
{
    for (uint32_t i = 0; i < argc; i++)
    {
        uint64_t index = i;
        void* entry = (uint8_t*)argv + (index << 5);
        void* value = Scaleform_GFx_AS3_VM_GetClassTraits(self->context, entry);
        if (!Scaleform_GFx_AS3_ClassTraits_Traits_IsParentTypeOf(tr, value))
        {
            *result = false;
            return result;
        }
    }
    *result = true;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_OfCorrectType_uint

// @f4 0x1422cb2a0  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Pick_Vector_String {
// src: PC_PDB_2019 0x1422cb2a0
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
				namespace fl_vec
				{
					class Vector_String : public RefCountBaseGC<328>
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

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Pick_Vector_String

// @f4 0x1422cb300  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Pick_Vector_double {
// src: PC_PDB_2019 0x1422cb300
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
				namespace fl_vec
				{
					class Vector_double : public RefCountBaseGC<328>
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

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Pick_Vector_double

// @f4 0x1422cb360  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Pick_Vector_int {
namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
};

namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    void* _vftable;
    void* _pad08;
    void* _pad10;
    void* _pad18;
    mutable uint32_t RefCount;

    void Release() const
    {
        if ((RefCount & 0x3fffff) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public RefCountBaseGC<328> {
};

}
}

template <class T>
class SPtr {
public:
    T* pObject;

    // src: PC_PDB_2019 0x1422cb360
    SPtr<T>& Pick(Pickable<T> v)
    {
        if (v.pV != pObject) {
            if (pObject) {
                if ((reinterpret_cast<uintptr_t>(pObject) & 1) != 0) {
                    pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
                } else {
                    pObject->Release();
                }
            }
            pObject = v.pV;
        }
        return *this;
    }
};

template SPtr<Instances::fl_vec::Vector_int>&
SPtr<Instances::fl_vec::Vector_int>::Pick(Pickable<Instances::fl_vec::Vector_int> v);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Pick_Vector_int

// @f4 0x1422cb3c0  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Pick_Vector_object {
// src: PC_PDB_2019 0x1422cb3c0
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
				namespace fl_vec
				{
					class Vector_object : public RefCountBaseGC<328>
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

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_object>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Pick_Vector_object

// @f4 0x1422cb420  Scaleform/gfx/as3/abc/as3_abc_type.h:223
namespace ns_Scaleform_GFx_AS3_SPtr_Pick_Vector_uint {
// src: PC_PDB_2019 0x1422cb420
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
				namespace fl_vec
				{
					class Vector_uint : public RefCountBaseGC<328>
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

			template class SPtr<Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint>;
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Pick_Vector_uint

// @f4 0x1422cb480  Scaleform/kernel/sf_array.h:531
extern void Scaleform_ArrayDataDH_Resize_long(uint64_t, uint64_t);

uint32_t Scaleform_ArrayBase_Pop_long(int64_t *self)
{
  uint32_t value1;

  value1 = *(uint32_t *)(*self + -4 + self[1] * 4);
  Scaleform_ArrayDataDH_Resize_long((uint64_t)(self), (uint64_t)(self[1] + -1));
  return value1;
}

// @f4 0x1422cb4b0  Scaleform/kernel/sf_array.h:531
namespace ns_Scaleform_ArrayBase_Pop_ulong {
extern void Scaleform_ArrayDataDH_Resize_ulong(uint64_t, uint64_t);

uint32_t Scaleform_ArrayBase_Pop_ulong(int64_t *self)
{
  uint32_t value1;

  value1 = *(uint32_t *)(*self + -4 + self[1] * 4);
  Scaleform_ArrayDataDH_Resize_ulong((uint64_t)(self), (uint64_t)(self[1] + -1));
  return value1;
}
}   // namespace ns_Scaleform_ArrayBase_Pop_ulong

// @f4 0x1422cb4e0  Scaleform/kernel/sf_array.h:531
namespace ns_Scaleform_ArrayBase_Pop_double {
namespace Scaleform {

typedef size_t UPInt;

template <class T, int SID>
struct AllocatorDH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

// The storage of an array allocated from a given heap.
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH {
    typedef T ValueType;

    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    ValueType& Back() { return Data.Data[Data.Size - 1]; }
    void PopBack() { Data.Resize(Data.Size - 1); }

    // Removes the last element and returns it.  src: PC_PDB_2019 0x1422cb4e0
    ValueType Pop()
    {
        ValueType t = Back();
        PopBack();
        return t;
    }

    ArrayData Data;
};

template class ArrayBase<ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy> >;

}
}   // namespace ns_Scaleform_ArrayBase_Pop_double

// @f4 0x1422cb510  Scaleform/kernel/sf_array.h:531
namespace ns_Scaleform_ArrayBase_Pop_Ptr {
struct RefCounted {
    uint8_t unk00[0x18];
    long refCount;
};

struct Object {
    RefCounted** data;
    uint64_t size;
    uint8_t unk10[8];
    uint64_t capacity;
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(void*, void*, uint64_t);

RefCounted** Scaleform_ArrayBase_Pop_Ptr(Object* array, RefCounted** __restrict out)
{
    RefCounted** end = array->data + array->size;
    RefCounted* last = end[-1];
    if (last != 0)
        last->refCount++;
    *out = end[-1];

    uint64_t oldSize = array->size;
    uint64_t newSize = oldSize - 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(array, (void*)array->capacity, newSize);

    if (newSize > oldSize)
    {
        RefCounted** slot = array->data + oldSize;
        uint64_t remaining = newSize - oldSize;
        while (remaining != 0)
        {
            if (slot != 0)
                *slot = 0;
            slot++;
            remaining--;
        }
    }

    return out;
}
}   // namespace ns_Scaleform_ArrayBase_Pop_Ptr

// @f4 0x1422cb5d0  Scaleform/kernel/sf_array.h:519
namespace ns_Scaleform_ArrayBase_PopBack_ASStringNode {
void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(void* self, void* src, uint64_t count);

struct Object
{
    void** data;
    uint64_t size;
    uint64_t unk10;
    void* unk18;
};

void Scaleform_ArrayBase_PopBack_ASStringNode(Object* self, uint64_t count)
{
    uint64_t oldSize = self->size;
    uint64_t removed = oldSize - count;

    Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(self, self->unk18, removed);

    if (removed > oldSize)
    {
        void** slot = &self->data[oldSize];
        uint64_t remaining = removed - oldSize;
        while (remaining != 0)
        {
            if (slot)
                *slot = 0;
            ++slot;
            --remaining;
        }
    }
}
}   // namespace ns_Scaleform_ArrayBase_PopBack_ASStringNode

// @f4 0x1422cb6b0  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_Pair_ASString {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Pair_ulong(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_ASString_ulong(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t value2;
  int64_t *value3;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Pair_ulong((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(self[1] + 1));
  value3 = (int64_t *)(*self + -0x10 + self[1] * 0x10);
  if (value3 != (int64_t *)0x0) {
    value2 = *val;
    *value3 = value2;
    value1 = (int *)(value2 + 0x18);
    *value1 = *value1 + 1;
    *(int *)(value3 + 1) = (int)val[1];
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_Pair_ASString

// @f4 0x1422cb700  Scaleform/kernel/sf_array.h:503
namespace ns_Scaleform_ArrayBase_PushBack_ASStringNode_AllocatorDH {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayBase_PushBack_ASStringNode_AllocatorDH(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(self[1] + 1));
  value2 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*val != 0) {
      value1 = (int *)(*val + 0x18);
      *value1 = *value1 + 1;
    }
    *value2 = *val;
  }
  return;
}
}   // namespace ns_Scaleform_ArrayBase_PushBack_ASStringNode_AllocatorDH

// @f4 0x1422cb750  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_ulong_AllocatorDH_2_AS3_Obj_Vec_All {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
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
    const void* pHeap;   // 18
};
}

using namespace Scaleform;
typedef ArrayDataDH<unsigned long, AllocatorDH<unsigned long, 2>, ArrayDefaultPolicy> ULongArrayDH;

// src: PC_PDB_2019 0x1422cb750
template void ULongArrayDH::PushBack(const unsigned long& val);
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_ulong_AllocatorDH_2_AS3_Obj_Vec_All

// @f4 0x1422cb7d0  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_long_AS3_Obj_Vec_All {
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

        // src: PC_PDB_2019 0x1422cb7d0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<const long*, AllocatorDH<const long*, 2>, ArrayDefaultPolicy>::PushBack(const long* const& val);
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_long_AS3_Obj_Vec_All

// @f4 0x1422cb850  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_ulong_AllocatorDH_2_AS3_Obj_Vec_All_2 {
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

        // src: PC_PDB_2019 0x1422cb850
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<const unsigned long*, AllocatorDH<const unsigned long*, 2>, ArrayDefaultPolicy>::PushBack(const unsigned long* const& val);
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_ulong_AllocatorDH_2_AS3_Obj_Vec_All_2

// @f4 0x1422cb8d0  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_double_AS3_Obj_Vec_All {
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

        // src: PC_PDB_2019 0x1422cb8d0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<const double*, AllocatorDH<const double*, 2>, ArrayDefaultPolicy>::PushBack(const double* const& val);
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_double_AS3_Obj_Vec_All

// @f4 0x1422cb950  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_Ptr_GFx_ASStringNode_AS3_Obj_Vec_All {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SID> struct AllocatorDH {};

template <class T> class Ptr { public: T* pObject; };

namespace GFx { struct ASStringNode; }

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;                // 0x00
    uint64_t Size;          // 0x08
    SizePolicy Policy;      // 0x10

    void Reserve(const void* pheapAddr, uint64_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
    {
        uint64_t oldSize = Size;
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

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
{
    const void* pHeap;      // 0x18

    void PushBack(const T& val);
};

typedef ArrayDataDH<const Ptr<GFx::ASStringNode>*, AllocatorDH<const Ptr<GFx::ASStringNode>*, 2>, ArrayDefaultPolicy> StrPtrArrayData;

// src: PC_PDB_2019 0x1422cb950
template <>
void StrPtrArrayData::PushBack(const Ptr<GFx::ASStringNode>* const& val)
{
    ResizeNoConstruct(pHeap, Size + 1);
    ::new (Data + Size - 1) const Ptr<GFx::ASStringNode>*(val);
}

}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_Ptr_GFx_ASStringNode_AS3_Obj_Vec_All

// @f4 0x1422cb9d0  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_GFx_AS3_Obj_Vec_All {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { class Value; } }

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

        // src: PC_PDB_2019 0x1422cb9d0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<const GFx::AS3::Value*, AllocatorDH<const GFx::AS3::Value*, 2>, ArrayDefaultPolicy>::PushBack(const GFx::AS3::Value* const& val);
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_GFx_AS3_Obj_Vec_All

// @f4 0x1422cba50  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_Pair_double {
typedef uint64_t code_t(...);

struct ArrayData
{
    void *data;         // +0x0
    uint64_t size;      // +0x8
    uint64_t capacity;  // +0x10
    void *allocator;    // +0x18
};

void Scaleform_ArrayDataBase_Reserve_Pair_double(int64_t *a1, int64_t *a2, int64_t);

void Scaleform_ArrayDataDH_PushBack_Pair_double(ArrayData *arr, uint64_t *val)
{
    uint64_t newSize = arr->size;
    uint64_t *item = val;
    void *allocator = arr->allocator;
    newSize++;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (newSize < arr->size)
    {
        if (newSize >= (arr->capacity >> 1)) goto done;
        Scaleform_ArrayDataBase_Reserve_Pair_double((int64_t *)arr, (int64_t *)allocator, (int64_t)newSize);
    }
    else
    {
        if (newSize <= arr->capacity) goto done;
        uint64_t growSize = (newSize >> 2) + newSize;
        Scaleform_ArrayDataBase_Reserve_Pair_double((int64_t *)arr, (int64_t *)allocator, (int64_t)growSize);
    }
done:
    arr->size = newSize;
    uint64_t *slot = (uint64_t *)((int64_t)arr->data + -0x10 + (int64_t)(newSize * 0x10));
    if (slot != (uint64_t *)0)
    {
        *slot = *item;
        slot[1] = item[1];
    }
    return;
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_Pair_double

// @f4 0x1422cbad0  Scaleform/kernel/sf_array.h:306
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_Pair_ulong(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_PushBack_Pair_ASString(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t value2;
  int64_t *value3;

  Scaleform_ArrayDataBase_ResizeNoConstruct_Pair_ulong((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(self[1] + 1));
  value3 = (int64_t *)(*self + -0x10 + self[1] * 0x10);
  if (value3 != (int64_t *)0x0) {
    value2 = *val;
    *value3 = value2;
    value1 = (int *)(value2 + 0x18);
    *value1 = *value1 + 1;
    *(int *)(value3 + 1) = (int)val[1];
  }
  return;
}

// @f4 0x1422cbb20  Scaleform/kernel/sf_array.h:306
namespace ns_Scaleform_ArrayDataDH_PushBack_Ptr_GFx_ASStringNode_AS3_Obj_Vec_All_2 {
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(uint64_t, uint64_t, uint64_t);

void Scaleform_ArrayDataDH_PushBack_ASStringNode(int64_t *self,int64_t *val)
{
  int *value1;
  int64_t *value2;

  Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH((uint64_t)(self), (uint64_t)(self[3]), (uint64_t)(self[1] + 1));
  value2 = (int64_t *)(*self + (self[1] + -1) * 8);
  if (value2 != (int64_t *)0x0) {
    if (*val != 0) {
      value1 = (int *)(*val + 0x18);
      *value1 = *value1 + 1;
    }
    *value2 = *val;
  }
  return;
}
}   // namespace ns_Scaleform_ArrayDataDH_PushBack_Ptr_GFx_ASStringNode_AS3_Obj_Vec_All_2

// @f4 0x1422cbb70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:606
namespace ns_Scaleform_GFx_AS3_VectorBase_long_PushBack_uint {
// src: PC_PDB_2019 0x1422cbb70
// void Scaleform::GFx::AS3::VectorBase<long>::PushBack(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr)
// (AS3_Obj_Vec_All.cpp): coerces each argument to the element type and appends it.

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

    void Reserve(const void* pheapAddr, UPInt newCapacity) throw();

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

// src: Scaleform SDK (ASStringNode / ASString)
struct ASStringNode {
    void ReleaseNode() throw();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value;

// src: Scaleform SDK (Value::ReleaseInternal)
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value) throw();

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9, then the payload)
class Value
{
public:
    Value() : flags(0), pWeakProxy(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    bool IsWeakRef() const { return weakRef != 0; }
    long AsInt() const { return VInt; }

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned long flags;     // 00
        struct
        {
            unsigned long kind : 5;
            unsigned long unknown : 4;
            unsigned long weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    union
    {
        long VInt;
        void* pObject;
    };                      // 10
    void* pExtra;           // 18
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm) throw();

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e) throw();        // 0x1420d87c0, the name the shared symbols give this address
    void ThrowUninitializedError(const Error& e) throw();   // 0x1420d8800, likewise
};

namespace ClassTraits {
// src: Scaleform SDK (ClassTraits::Traits, the virtual this function calls)
class Traits
{
public:
    virtual ~Traits();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual bool Coerce(const Value& value, Value& result) const throw();
};
}

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    CheckResult CheckCoerceTo(const ClassTraits::Traits& tr, const Value& v, Value& result) const
    {
        if (!tr.Coerce(v, result))
        {
            GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
            return false;
        }
        return true;
    }

    bool CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase
{
public:
    void PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw();

    ArrayDH<T> ValueA;       // 18
};

// src: PC_PDB_2019 0x1422cbb70
template <>
void VectorBase<long>::PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw()
{
    if (!CheckFixed())
        return;

    for (unsigned int i = 0; i < argc; ++i)
    {
        Value r;
        if (!CheckCoerceTo(tr, argv[i], r))
            return;
        ValueA.PushBack(r.AsInt());
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_PushBack_uint

// @f4 0x1422cbd20  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:598
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_PushBack_AS3_Obj_Vec_All {
struct LocalRefCounted;

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct Object {
    uint64_t unk00;
    uint8_t flag;
    uint8_t unk09[7];
    void* handle;
    uint8_t unk18[8];
};

struct Local {
    uint64_t unk00;
    RefCounted* ref;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(Local* local, int type, void* handle);
void Scaleform_GFx_AS3_VM_ThrowRangeError(void* handle, void* arg);
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);
void Scaleform_ArrayDataDH_PushBack_ulong_2(void* target, void* arg);

void Scaleform_GFx_AS3_VectorBase_unsigned_long_PushBack_AS3_Obj_Vec_All(Object* object, void* v)
{
    if (object->flag)
    {
        void* handle = object->handle;
        Local local;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor(&local, 0x466, handle);
        Scaleform_GFx_AS3_VM_ThrowRangeError(handle, result);
        RefCounted* ref = local.ref;
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)ref);
    }

    if (!object->flag)
        Scaleform_ArrayDataDH_PushBack_ulong_2(&object->unk18, v);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_PushBack_AS3_Obj_Vec_All

// @f4 0x1422cbd90  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:606
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_PushBack_uint {
// src: PC_PDB_2019 0x1422cbd90
// void Scaleform::GFx::AS3::VectorBase<unsigned long>::PushBack(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr)
// (AS3_Obj_Vec_All.cpp): coerces each argument to the element type and appends it.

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

    void Reserve(const void* pheapAddr, UPInt newCapacity) throw();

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

// src: Scaleform SDK (ASStringNode / ASString)
struct ASStringNode {
    void ReleaseNode() throw();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value;

// src: Scaleform SDK (Value::ReleaseInternal)
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* value) throw();

// src: Scaleform SDK (AS3::Value: kind in the low 5 bits of the flags, weak-reference bit 9, then the payload)
class Value
{
public:
    Value() : flags(0), pWeakProxy(0) {}
    ~Value() throw()
    {
        if ((int)kind > 9) {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    bool IsWeakRef() const { return weakRef != 0; }
    unsigned long AsUInt() const { return VUInt; }

private:
    void ReleaseWeakRef() throw();

    union
    {
        unsigned long flags;     // 00
        struct
        {
            unsigned long kind : 5;
            unsigned long unknown : 4;
            unsigned long weakRef : 1;
        };
    };
    void* pWeakProxy;       // 08
    union
    {
        unsigned long VUInt;
        void* pObject;
    };                      // 10
    void* pExtra;           // 18
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm) throw();

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e) throw();        // 0x1420d87c0, the name the shared symbols give this address
    void ThrowUninitializedError(const Error& e) throw();   // 0x1420d8800, likewise
};

namespace ClassTraits {
// src: Scaleform SDK (ClassTraits::Traits, the virtual this function calls)
class Traits
{
public:
    virtual ~Traits();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual bool Coerce(const Value& value, Value& result) const throw();
};
}

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    CheckResult CheckCoerceTo(const ClassTraits::Traits& tr, const Value& v, Value& result) const
    {
        if (!tr.Coerce(v, result))
        {
            GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
            return false;
        }
        return true;
    }

    bool CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase
{
public:
    void PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw();

    ArrayDH<T> ValueA;       // 18
};

// src: PC_PDB_2019 0x1422cbd90
template <>
void VectorBase<unsigned long>::PushBack(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) throw()
{
    if (!CheckFixed())
        return;

    for (unsigned int i = 0; i < argc; ++i)
    {
        Value r;
        if (!CheckCoerceTo(tr, argv[i], r))
            return;
        ValueA.PushBack(r.AsUInt());
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_PushBack_uint

// @f4 0x1422cc360  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:598
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_PushBack_AS3_Obj_Vec_All {
namespace Scaleform {

struct ArrayDefaultPolicy {};
template <class T, int N> struct AllocatorDH {};

template <class T, class Allocator, class Policy>
class ArrayDataDH
{
public:
    void PushBack(const T& val) throw();
    void* Data;
    unsigned long long Size;
    unsigned long long Policy_;
};

template <class T, int N, class Policy>
class ArrayDH : public ArrayDataDH<T, AllocatorDH<T, N>, Policy>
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

class Value
{
public:
    char pad[0x20];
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
    void PushBack(const T& v);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 0x18
};

// src: PC_PDB_2019 0x1422cc360
template <>
void VectorBase<Value>::PushBack(const Value& v)
{
    if (Fixed)
    {
        VM* vm = pVM;
        vm->ThrowSecurityError(VM::Error(VM::eSecurityError, *vm));
    }
    if (!Fixed)
        ValueA.PushBack(v);
}


} } }
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_PushBack_AS3_Obj_Vec_All

// @f4 0x1422cc520  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.h:116
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_PushBack {
struct LocalRefCounted;

struct ASStringNode {
    uint8_t unk00[0x18];
    int refCount;
};

struct Queue {
    void** data;
    uint64_t size;
    uint64_t capacity;
    uint64_t unk18;
};

struct Vector_String {
    uint8_t unk00[0x48];
    bool flag48;
    uint8_t unk49[7];
    void* unk50;
    Queue queue;
    void PushBack(ASStringNode* item);
};
void* Scaleform_GFx_AS3_VM_Error_ctor(Local*,int,void*);
void Scaleform_GFx_AS3_VM_ThrowRangeError(void* a, void* b);
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);
void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(void*,void*,uint64_t);

void Vector_String::PushBack(ASStringNode* v)
{
    if (v != 0)
        ++v->refCount;

    if (flag48)
    {
        void* ctx = unk50;
        uint8_t local[16];
        void* result = Scaleform_GFx_AS3_VM_Error_ctor((Local*)local, 0x466, ctx);
        Scaleform_GFx_AS3_VM_ThrowRangeError(ctx, result);
        ASStringNode* tmp = *reinterpret_cast<ASStringNode**>(local + 8);
        if (--tmp->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)tmp);
    }

    if (!flag48)
    {
        Queue* queue = &this->queue;
        Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(queue, (void*)queue->unk18, queue->size + 1);
        uint64_t index = queue->size - 1;
        ASStringNode** slot = reinterpret_cast<ASStringNode**>(queue->data) + index;
        if (slot != 0)
        {
            if (v != 0)
                ++v->refCount;
            *slot = v;
        }
    }

    if (v != 0 && --v->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)v);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_PushBack

// @f4 0x1422cc6b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:963
namespace ns_Scaleform_GFx_AS3_VectorBase_long_PushBackUnsafe {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

// src: PC_PDB_2019 Scaleform::AllocatorDH<long,2>
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }

    static void DestructArray(T* pobj, UPInt count)
    {
        pobj += count - 1;
        for (UPInt i = 0; i < count; ++i, --pobj)
            pobj->~T();
    }
};

// src: PC_PDB_2019 Scaleform::ArrayDefaultPolicy
struct ArrayDefaultPolicy {
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

// src: PC_PDB_2019 Scaleform::ArrayDataBase<unsigned long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy>
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    // src: PC_PDB_2019 0x142254750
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
};

// src: PC_PDB_2019 Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy>
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;

    const void* pHeap;
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(&this->Data[this->Size - 1], val);
    }
};

// src: PC_PDB_2019 Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<long,2>,Scaleform::ArrayDefaultPolicy> >
template <class ArrayData>
class ArrayBase {
public:
    ArrayData Data;

    void PushBack(const typename ArrayData::ValueType& val) { Data.PushBack(val); }
};

// src: PC_PDB_2019 Scaleform::ArrayDH<long,2,Scaleform::ArrayDefaultPolicy>
template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 Scaleform::GFx::AS3::WeakProxy
class WeakProxy;
// src: PC_PDB_2019 Scaleform::GFx::AS3::VM
class VM;

// src: PC_PDB_2019 Scaleform::GFx::AS3::Value
class Value {
public:
    union Extra {
        WeakProxy* pWeakProxy;
    };
    union VU {
        long VInt;
        void* VPtr;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    long AsInt() const { return value.VInt; }
};

// src: PC_PDB_2019 Scaleform::GFx::AS3::ArrayBase
class ArrayBase {
public:
    virtual ~ArrayBase();
    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 Scaleform::GFx::AS3::VectorBase<long>
template <class T>
class VectorBase : public ArrayBase {
protected:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;

    void PushBackUnsafe(const Value& v);
};

// src: PC_PDB_2019 0x1422cc6b0
template <>
void VectorBase<long>::PushBackUnsafe(const Value& v)
{
    ValueA.PushBack(v.AsInt());
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_PushBackUnsafe

// @f4 0x1422cc730  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:963
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_PushBackUnsafe {
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned int UInt32;

// src: PC_PDB_2019 Scaleform::AllocatorDH<unsigned long,2>
template <class T, int SID>
struct AllocatorDH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }

    static void DestructArray(T* pobj, UPInt count)
    {
        pobj += count - 1;
        for (UPInt i = 0; i < count; ++i, --pobj)
            pobj->~T();
    }
};

// src: PC_PDB_2019 Scaleform::ArrayDefaultPolicy
struct ArrayDefaultPolicy {
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

// src: PC_PDB_2019 Scaleform::ArrayDataBase<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy>
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    // src: PC_PDB_2019 0x14219bf90
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    // src: PC_PDB_2019 0x14219c9a0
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
};

// src: PC_PDB_2019 Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy>
template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;

    const void* pHeap;

    // src: PC_PDB_2019 0x1422cb750
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(&this->Data[this->Size - 1], val);
    }
};

// src: PC_PDB_2019 Scaleform::ArrayBase<Scaleform::ArrayDataDH<unsigned long,Scaleform::AllocatorDH<unsigned long,2>,Scaleform::ArrayDefaultPolicy> >
template <class ArrayData>
class ArrayBase {
public:
    ArrayData Data;

    void PushBack(const typename ArrayData::ValueType& val) { Data.PushBack(val); }
};

// src: PC_PDB_2019 Scaleform::ArrayDH<unsigned long,2,Scaleform::ArrayDefaultPolicy>
template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 Scaleform::GFx::AS3::WeakProxy
class WeakProxy;
// src: PC_PDB_2019 Scaleform::GFx::AS3::VM
class VM;

// src: PC_PDB_2019 Scaleform::GFx::AS3::Value
class Value {
public:
    union Extra {
        WeakProxy* pWeakProxy;
    };
    union VU {
        UInt32 VUInt;
        void* VPtr;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    UInt32 AsUInt() const { return value.VUInt; }
};

// src: PC_PDB_2019 Scaleform::GFx::AS3::ArrayBase
class ArrayBase {
public:
    virtual ~ArrayBase();
    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 Scaleform::GFx::AS3::VectorBase<unsigned long>
template <class T>
class VectorBase : public ArrayBase {
protected:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;

    void PushBackUnsafe(const Value& v);
};

// src: PC_PDB_2019 0x1422cc730
template <>
void VectorBase<unsigned long>::PushBackUnsafe(const Value& v)
{
    ValueA.PushBack(v.AsUInt());
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_PushBackUnsafe

// @f4 0x1422cc7b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:963
namespace ns_Scaleform_GFx_AS3_VectorBase_double_PushBackUnsafe {
// src: PC_PDB_2019 0x1422cc7b0
// void Scaleform::GFx::AS3::VectorBase<double>::PushBackUnsafe(const Value& v) (AS3_Obj_Vec_All.cpp)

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

class Value
{
public:
    typedef double Number;

    Number AsNumber() const { return value.VNumber; }

    unsigned long Flags;     // 00
    void* Bonus;             // 08
    union VU {
        Number VNumber;
    } value;                 // 10
};

class ArrayBase
{
protected:
    char pad00[0x18];
};

template <class T>
class VectorBase : public ArrayBase
{
protected:
    void PushBackUnsafe(const Value& v);

    ArrayDH<T> ValueA;       // 18
};

template <>
void VectorBase<double>::PushBackUnsafe(const Value& v)
{
    ValueA.PushBack(v.AsNumber());
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_PushBackUnsafe

// @f4 0x1422cc830  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:1023
namespace ns_Scaleform_GFx_AS3_VectorBase_PushBackUnsafe {
struct LocalRefCounted;

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

struct Object
{
    RefCounted** data;
    uint64_t size;
};

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object array;
    uint64_t unk28;
    uint64_t unk30;
};
void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(void*,void*,uint64_t);
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

void Scaleform_GFx_AS3_VectorBase_PushBackUnsafe(Container* container, void* v)
{
    RefCounted* item = *(RefCounted**)((uint8_t*)v + 0x10);
    if (item != 0)
        ++item->refCount;

    uint64_t index = container->array.size + 1;
    uint64_t count = container->unk30;
    Object* array = &container->array;

    Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(array, (void*)count, index);

    RefCounted** slot = array->data + (array->size - 1);
    if (slot != 0)
    {
        if (item != 0)
            ++item->refCount;
        *slot = item;
    }

    if (item != 0 && --item->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)item);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_PushBackUnsafe

// @f4 0x1422cc990  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:967
void Scaleform_GFx_AS3_VectorBase_long_PushBackUnsafe();

void Scaleform_GFx_AS3_VectorBase_long_PushBackValueUnsafe(void)
{
    Scaleform_GFx_AS3_VectorBase_long_PushBackUnsafe();
    return;
}

// @f4 0x1422cc9a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:967
void Scaleform_GFx_AS3_VectorBase_unsigned_long_PushBackUnsafe();

void Scaleform_GFx_AS3_VectorBase_unsigned_long_PushBackValueUnsafe(void)
{
    Scaleform_GFx_AS3_VectorBase_unsigned_long_PushBackUnsafe();
    return;
}

// @f4 0x1422cc9b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:967
void Scaleform_GFx_AS3_VectorBase_double_PushBackUnsafe();

void Scaleform_GFx_AS3_VectorBase_double_PushBackValueUnsafe(void)
{
    Scaleform_GFx_AS3_VectorBase_double_PushBackUnsafe();
    return;
}

// @f4 0x1422cc9c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:967
namespace ns_Scaleform_GFx_AS3_VectorBase_PushBackValueUnsafe {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned __int64 m20; // +0x20
    uint8_t pad28[0x8];
    void* m30; // +0x30
};

struct Object4
{
    void* m0; // +0x0
    unsigned __int64 m8; // +0x8
};

struct Object5
{
    void* m0; // +0x0
};

void Scaleform_GFx_ASStringNode_ReleaseNode(void*);
void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(void*, void*, unsigned __int64);

void Scaleform_GFx_AS3_VectorBase_PushBackValueUnsafe(Object3* apArg1, Object* v)
{
    Object2* value2 = v->m10;
    if (v->m10 != 0)
    {
        void* value = v->m10;
        ++v->m10->m18;
        value2 = (Object2*)value;
    }
    Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(&apArg1->m18, apArg1->m30, apArg1->m20 + 1);
    Object4* sub = (Object4*)&apArg1->m18;
    if (((uint8_t*)sub->m0 + (sub->m8 - 1) * 8) != 0)
    {
        Object5* value6 = (Object5*)((uint8_t*)sub->m0 + (sub->m8 - 1) * 8);
        if (value2 != 0)
        {
            void* value5 = (uint8_t*)sub->m0 + (sub->m8 - 1) * 8;
            ++value2->m18;
            value6 = (Object5*)value5;
        }
        value6->m0 = value2;
    }
    if (value2 != 0)
    {
        if (--value2->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(value2);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_PushBackValueUnsafe

// @f4 0x1422cca30  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:967
void Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_PushBackUnsafe();

void Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_PushBackValueUnsafe(void)
{
    Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_PushBackUnsafe();
    return;
}

// @f4 0x1422cca40  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_fl_vec_Vector_String {
// src: PC_PDB_2019 0x1422cca40

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_fl_vec_Vector_String

// @f4 0x1422cca70  Scaleform/gfx/as3/abc/as3_abc_type.h:310
namespace ns_Scaleform_GFx_AS3_SPtr_Release_Vector_object {
// src: PC_PDB_2019 0x1422cca70

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <int N>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    uint32_t RefCount;

    void Release() const {
        if (RefCount & 0x3FFFFFu) {
            const_cast<RefCountBaseGC<N>*>(this)->RefCount = RefCount - 1;
            ReleaseInternal();
        }
    }
private:
    void ReleaseInternal() const;
};
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void target(const Scaleform::GFx::AS3::RefCountBaseGC<328>** self) {
    const Scaleform::GFx::AS3::RefCountBaseGC<328>* pObj = *self;
    if (pObj) {
        if (reinterpret_cast<uintptr_t>(pObj) & 1) {
            *self = reinterpret_cast<const Scaleform::GFx::AS3::RefCountBaseGC<328>*>(reinterpret_cast<uintptr_t>(pObj) - 1);
        } else {
            pObj->Release();
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_SPtr_Release_Vector_object

// @f4 0x1422ccaa0  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_long {
struct ArrayData
{
    uint32_t* elements;
    uint64_t count;
    uint64_t unknown010;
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
    virtual void unknown060(void* pointer);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void memmove_2(void* destination, const void* source, uint64_t count);

void Scaleform_ArrayBase_RemoveAt_long(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint32_t* elements = object->elements;
            if (elements != NULL)
            {
                MemoryHeap* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint32_t* elements = object->elements;
        memmove_2(elements + index, elements + index + 1, (count - index) * 4 - 4);
        --object->count;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_long

// @f4 0x1422ccb20  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_ulong {
struct ArrayData
{
    uint32_t* elements;
    uint64_t count;
    uint64_t unknown010;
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
    virtual void unknown060(void* pointer);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void memmove_2(void* destination, const void* source, uint64_t count);

void Scaleform_ArrayBase_RemoveAt_ulong(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint32_t* elements = object->elements;
            if (elements != NULL)
            {
                MemoryHeap* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint32_t* elements = object->elements;
        memmove_2(elements + index, elements + index + 1, (count - index) * 4 - 4);
        --object->count;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_ulong

// @f4 0x1422ccba0  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_double {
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
    virtual void unknown060(void* pointer);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern void* memmove_2(void* destination, const void* source, uint64_t size);

void Scaleform_ArrayBase_RemoveAt_double(ArrayData* object, uint64_t index)
{
    uint64_t count = object->count;
    if (count == 1)
    {
        if ((object->unknown010 & ~1ull) > 0ull)
        {
            uint64_t* elements = object->elements;
            if (elements != NULL)
            {
                MemoryHeap* allocator = Scaleform_Memory_pGlobalHeap;
                allocator->unknown060(elements);
                object->elements = NULL;
            }
            object->unknown010 = 0;
        }
        object->count = 0;
    }
    else
    {
        uint64_t* elements = object->elements;
        memmove_2(elements + index, elements + index + 1, (count - index) * 8 - 8);
        --object->count;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_double

// @f4 0x1422ccc20  Scaleform/kernel/sf_array.h:578
namespace ns_Scaleform_ArrayBase_RemoveAt_ASStringNode {
struct LocalRefCounted;

void* memmove_2(void* dest, const void* src, uint64_t count);
void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(void*, void*, uint64_t);
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

struct Element {
    uint8_t unk00[0x18];
    int refCount;
};

struct PtrArray {
    void** data;
    uint64_t size;
    uint64_t unk10;
    void* unk18;
};

void Scaleform_ArrayBase_RemoveAt_ASStringNode(PtrArray* array, uint64_t index)
{
    if (array->size == 1)
    {
        Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(array, array->unk18, 0);
        return;
    }

    Element* element = (Element*)array->data[index];
    if (element != 0)
    {
        if (--element->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<LocalRefCounted*>(element));
    }

    void** data = array->data;
    uint64_t size = array->size;
    memmove_2(&data[index], &data[index + 1], (size - index - 1) * 8);
    --array->size;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveAt_ASStringNode

// @f4 0x1422ccca0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:458
namespace ns_Scaleform_GFx_AS3_VectorBase_long_RemoveAt {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_long(void*, uint64_t, int32_t);

void* Scaleform_GFx_AS3_VectorBase_long_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int ind)
{
    if ((uint32_t)ind >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_long(&apArg1->m18, ind, ind);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_RemoveAt

// @f4 0x1422ccce0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:458
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_RemoveAt {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_ulong(void*, uint64_t, int32_t);

void* Scaleform_GFx_AS3_VectorBase_unsigned_long_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int ind)
{
    if ((uint32_t)ind >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_ulong(&apArg1->m18, ind, ind);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_RemoveAt

// @f4 0x1422ccd20  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:458
namespace ns_Scaleform_GFx_AS3_VectorBase_double_RemoveAt {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_double(void*, uint64_t, int32_t);

void* Scaleform_GFx_AS3_VectorBase_double_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int ind)
{
    if ((uint32_t)ind >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_double(&apArg1->m18, ind, ind);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_RemoveAt

// @f4 0x1422ccd60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:458
namespace ns_Scaleform_GFx_AS3_VectorBase_RemoveAt {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_ASStringNode(void*, uint64_t, int32_t);

void* Scaleform_GFx_AS3_VectorBase_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int ind)
{
    if ((uint32_t)ind >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_ASStringNode(&apArg1->m18, ind, ind);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_RemoveAt

// @f4 0x1422ccda0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:458
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_RemoveAt {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[7u];
    unsigned int m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_Value(void*, uint64_t, int32_t);

void* Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int ind)
{
    if ((uint32_t)ind >= apArg1->m20)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_Value(&apArg1->m18, ind, ind);
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_RemoveAt

// @f4 0x1422ccde0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.h:130
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_RemoveAt {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_ASStringNode(void*, uint64_t, int32_t) throw();
void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int ind)
{
    if ((uint32_t)ind >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_ASStringNode(&apArg1->m58, ind, ind);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_RemoveAt

// @f4 0x1422cce20  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h:129
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_RemoveAt {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_double(void*, uint64_t, int32_t) throw();
void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int ind)
{
    if ((uint32_t)ind >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_double(&apArg1->m58, ind, ind);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_RemoveAt

// @f4 0x1422cce60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.h:130
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_RemoveAt {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_long(void*, uint64_t, int32_t) throw();
void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int ind)
{
    if ((uint32_t)ind >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_long(&apArg1->m58, ind, ind);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_RemoveAt

// @f4 0x1422ccea0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.h:139
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_RemoveAt {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_Value(void*, uint64_t, int32_t) throw();
void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int ind)
{
    if ((uint32_t)ind >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_Value(&apArg1->m58, ind, ind);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_RemoveAt

// @f4 0x1422ccee0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.h:130
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_RemoveAt {
struct Object;
struct Object2;

struct Object
{
    bool pad0[0x58];
    unsigned char m58; // +0x58
    char pad59[0x7];
    uint32_t m60; // +0x60
};

struct Object2
{
    bool m0; // +0x0
};

void Scaleform_ArrayBase_RemoveAt_ulong(void*, uint64_t, int32_t) throw();
void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_RemoveAt(Object* __restrict apArg1, Object2* apArg2, unsigned int ind)
{
    if ((uint32_t)ind >= apArg1->m60)
    {
        apArg2->m0 = 0;
        return apArg2;
    }
    Scaleform_ArrayBase_RemoveAt_ulong(&apArg1->m58, ind, ind);
    apArg2->m0 = 1u;
    return apArg2;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_RemoveAt

// @f4 0x1422ccf20  Scaleform/kernel/sf_array.h:558
namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_long {
struct MemoryHeap {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual __int64 s12(__int64, __int64, __int64);
};

extern unsigned char Scaleform_Memory_pGlobalHeap[];
extern "C" void* memmove(void*, const void*, __int64);

void Scaleform_ArrayBase_RemoveMultipleAt_long(__int64 self, __int64 index, __int64 num)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1001;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 t3;
    __int64 t10;
    __int64 t11;
    v1004 = (__int64)((__int64)(num));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 8));
    v1006 = (__int64)((__int64)(index));
    v1007 = (__int64)((__int64)(self));
    if (v1005 == v1004) {
        v1008 = (unsigned int)((unsigned int)0);
        if (v1005 != (__int64)0) {
            t3 = (__int64)((__int64)*(__int64*)((char*)((__int64)(self)) + 16) & (__int64)(-2));
            if ((unsigned __int64)(t3) > (unsigned __int64)0) {
                v1009 = (__int64)(*(__int64*)((char*)((__int64)(self))));
                if (v1009 != (__int64)0) {
                    v1010 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                    v1011 = (__int64)(*(__int64*)((char*)(v1010)));
                    v1001 = (__int64)((MemoryHeap*)(v1010))->s12((__int64)(v1009), (__int64)(v1005), (__int64)(v1006));
                    *(__int64*)((char*)(v1007)) = (__int64)(v1008);
                }
                *(__int64*)((char*)(v1007) + 16) = (__int64)(v1008);
            }
        }
        do {
            *(__int64*)((char*)(v1007) + 8) = (__int64)(v1008);
            v1004 = (__int64)((__int64)0);
        } while (v1004 != (__int64)0);
        return;
    }
    v1026 = (__int64)(*(__int64*)((char*)((__int64)(self))));
    v1027 = (__int64)(v1005 - (__int64)(index));
    v1028 = (__int64)((__int64)(index) + v1004);
    t10 = (__int64)(v1028 << (int)2);
    v1029 = (__int64)(v1026 + t10);
    v1030 = (__int64)(v1027 - v1004);
    t11 = (__int64)(v1006 << (int)2);
    v1031 = (__int64)(v1026 + t11);
    v1032 = (__int64)(v1030 << (unsigned char)2);
    memmove((void*)v1031, (void*)v1029, v1032);
    *(__int64*)((char*)(v1007) + 8) -= v1004;
    return;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_long

// @f4 0x1422ccfb0  Scaleform/kernel/sf_array.h:558
namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_ulong {
struct MemoryHeap {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual __int64 s12(__int64, __int64, __int64);
};

extern unsigned char Scaleform_Memory_pGlobalHeap[];
extern "C" void* memmove(void*, const void*, __int64);

void Scaleform_ArrayBase_RemoveMultipleAt_ulong(__int64 self, __int64 index, __int64 num)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1001;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 t3;
    __int64 t10;
    __int64 t11;
    v1004 = (__int64)((__int64)(num));
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 8));
    v1006 = (__int64)((__int64)(index));
    v1007 = (__int64)((__int64)(self));
    if (v1005 == v1004) {
        v1008 = (unsigned int)((unsigned int)0);
        if (v1005 != (__int64)0) {
            t3 = (__int64)((__int64)*(__int64*)((char*)((__int64)(self)) + 16) & (__int64)(-2));
            if ((unsigned __int64)(t3) > (unsigned __int64)0) {
                v1009 = (__int64)(*(__int64*)((char*)((__int64)(self))));
                if (v1009 != (__int64)0) {
                    v1010 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
                    v1011 = (__int64)(*(__int64*)((char*)(v1010)));
                    v1001 = (__int64)((MemoryHeap*)(v1010))->s12((__int64)(v1009), (__int64)(v1005), (__int64)(v1006));
                    *(__int64*)((char*)(v1007)) = (__int64)(v1008);
                }
                *(__int64*)((char*)(v1007) + 16) = (__int64)(v1008);
            }
        }
        do {
            *(__int64*)((char*)(v1007) + 8) = (__int64)(v1008);
            v1004 = (__int64)((__int64)0);
        } while (v1004 != (__int64)0);
        return;
    }
    v1026 = (__int64)(*(__int64*)((char*)((__int64)(self))));
    v1027 = (__int64)(v1005 - (__int64)(index));
    v1028 = (__int64)((__int64)(index) + v1004);
    t10 = (__int64)(v1028 << (int)2);
    v1029 = (__int64)(v1026 + t10);
    v1030 = (__int64)(v1027 - v1004);
    t11 = (__int64)(v1006 << (int)2);
    v1031 = (__int64)(v1026 + t11);
    v1032 = (__int64)(v1030 << (unsigned char)2);
    memmove((void*)v1031, (void*)v1029, v1032);
    *(__int64*)((char*)(v1007) + 8) -= v1004;
    return;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_ulong

// @f4 0x1422cd040  Scaleform/kernel/sf_array.h:558
namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_double {
struct Object {
    uint64_t* data;
    uint64_t size;
    uint64_t capacity;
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
    virtual void unk60(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void* memmove_2(void*, const void*, uint64_t);

void Scaleform_ArrayBase_RemoveMultipleAt_double(Object* array, uint64_t index, uint64_t num)
{
    uint64_t size = array->size;
    if (size == num)
    {
        if (size != 0)
        {
            if ((array->capacity & ~1ULL) > 0)
            {
                if (array->data != 0)
                {
                    Scaleform_Memory_pGlobalHeap->unk60(array->data);
                    array->data = nullptr;
                }
                array->capacity = 0;
            }
        }
        array->size = 0;
    }
    else
    {
        memmove_2(array->data + index, array->data + index + num, (size - index - num) * 8);
        array->size -= num;
    }
}
}   // namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_double

// @f4 0x1422cd0d0  Scaleform/kernel/sf_array.h:558
namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_Ptr {
struct ASStringNode_2cd0d0 {
    char pad00[0x18];
    int32_t refCount;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode_2cd0d0* node) throw();

struct ScaleformPtrASStringNode {
    ASStringNode_2cd0d0* ptr;
};

struct ScaleformArrayDataBase {
    ScaleformPtrASStringNode* data;
    uint64_t size;
    char pad10[8];
    uint64_t capacity;
};

struct ScaleformArrayDataDH {
    ScaleformArrayDataBase base;
};

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(ScaleformArrayDataBase* data, const void* value, uint64_t count) throw();

extern "C" void* memmove_2(void* destination, const void* source, uint64_t count) throw();

namespace Scaleform {
namespace GFx {
class ASStringNode_2cd0d0;
}
template<class T> class Ptr;
template<class T, class A, class P> class ArrayDataDH;
class ArrayDefaultPolicy;
template<class T, int N> class AllocatorDH;

template<class Data>
class ArrayBase {
public:
    void RemoveMultipleAt(uint64_t index, uint64_t num);
};
}

// src: PC_PDB_2019 0x1422cd0d0
void Scaleform::ArrayBase<Scaleform::ArrayDataDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode_2cd0d0>,Scaleform::AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode_2cd0d0>,2>,Scaleform::ArrayDefaultPolicy> >::RemoveMultipleAt(uint64_t index, uint64_t num)
{
    ScaleformArrayDataDH* data = (ScaleformArrayDataDH*)this;
    if (data->base.size == num) {
        Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(&data->base, (const void*)data->base.capacity, 0);
        return;
    }
    ScaleformPtrASStringNode* end = (ScaleformPtrASStringNode*)((uint8_t*)data->base.data - 8 + (index + num) * 8);
    if (num != 0) {
        uint64_t remaining = num;
        do {
            ASStringNode_2cd0d0* node = end->ptr;
            if (node != nullptr) {
                if (--node->refCount == 0) {
                    Scaleform_GFx_ASStringNode_ReleaseNode(node);
                }
            }
            --end;
            --remaining;
        } while (remaining != 0);
    }
    ScaleformPtrASStringNode* begin = (ScaleformPtrASStringNode*)((uint8_t*)data->base.data + index * 8);
    ScaleformPtrASStringNode* tail = (ScaleformPtrASStringNode*)((uint8_t*)data->base.data + (index + num) * 8);
    uint64_t tailCount = data->base.size - index - num;
    memmove_2(begin, tail, tailCount * 8);
    data->base.size -= num;
}
}   // namespace ns_Scaleform_ArrayBase_RemoveMultipleAt_Ptr

// @f4 0x1422cd190  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_long_AS3_Obj_Vec_All {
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
// src: PC_PDB_2019 0x1422cd190
template <>
void ArrayDataBase<const long*, AllocatorDH<const long*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<const long*, 2> Allocator;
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
            Data = (const long**)Allocator::Realloc(Data, sizeof(const long*) * newCapacity);
        } else {
            Data = (const long**)Allocator::Alloc(pheapAddr, sizeof(const long*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_long_AS3_Obj_Vec_All

// @f4 0x1422cd240  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_ulong_AS3_Obj_Vec_All {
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
// src: PC_PDB_2019 0x1422cd240
template <>
void ArrayDataBase<const unsigned long*, AllocatorDH<const unsigned long*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<const unsigned long*, 2> Allocator;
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
            Data = (const unsigned long**)Allocator::Realloc(Data, sizeof(const unsigned long*) * newCapacity);
        } else {
            Data = (const unsigned long**)Allocator::Alloc(pheapAddr, sizeof(const unsigned long*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_ulong_AS3_Obj_Vec_All

// @f4 0x1422cd2f0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Vec_All {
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

	// src: PC_PDB_2019 0x1422cd2f0
	template <>
	void ArrayDataBase<const double*, AllocatorDH<const double*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				AllocatorDH<const double*, 2>::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (const double**)AllocatorDH<const double*, 2>::Realloc(Data, sizeof(const double*) * capacity);
			else
				Data = (const double**)AllocatorDH<const double*, 2>::Alloc(pheapAddr, sizeof(const double*) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Vec_All

// @f4 0x1422cd3a0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_GFx_ASStringNode_AS3_Obj_Vec_All {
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
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd3a0
template <>
void ArrayDataBase<const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*, AllocatorDH<const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*, 2> Allocator;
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
            Data = (const Scaleform::Ptr<Scaleform::GFx::ASStringNode>**)Allocator::Realloc(Data, sizeof(const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*) * newCapacity);
        } else {
            Data = (const Scaleform::Ptr<Scaleform::GFx::ASStringNode>**)Allocator::Alloc(pheapAddr, sizeof(const Scaleform::Ptr<Scaleform::GFx::ASStringNode>*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_GFx_ASStringNode_AS3_Obj_Vec_All

// @f4 0x1422cd450  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_AS3_Obj_Vec_All {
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
namespace GFx {
namespace AS3 {
class Value;
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd450
template <>
void ArrayDataBase<const Scaleform::GFx::AS3::Value*, AllocatorDH<const Scaleform::GFx::AS3::Value*, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<const Scaleform::GFx::AS3::Value*, 2> Allocator;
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
            Data = (const Scaleform::GFx::AS3::Value**)Allocator::Realloc(Data, sizeof(const Scaleform::GFx::AS3::Value*) * newCapacity);
        } else {
            Data = (const Scaleform::GFx::AS3::Value**)Allocator::Alloc(pheapAddr, sizeof(const Scaleform::GFx::AS3::Value*) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_GFx_AS3_Obj_Vec_All

// @f4 0x1422cd500  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Pair_double {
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
template <class F, class S>
struct Pair
{
    F First;
    S Second;
};
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd500
template <>
void ArrayDataBase<Scaleform::Pair<double, unsigned long>, AllocatorDH<Scaleform::Pair<double, unsigned long>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::Pair<double, unsigned long>, 2> Allocator;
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
            Data = (Scaleform::Pair<double, unsigned long>*)Allocator::Realloc(Data, sizeof(Scaleform::Pair<double, unsigned long>) * newCapacity);
        } else {
            Data = (Scaleform::Pair<double, unsigned long>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Pair<double, unsigned long>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Pair_double

// @f4 0x1422cd5a0  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Pair_ASString {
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
namespace GFx {
class ASString;
}
}

namespace Scaleform {
template <class F, class S>
struct Pair;
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd5a0
template <>
void ArrayDataBase<Scaleform::Pair<Scaleform::GFx::ASString, unsigned long>, AllocatorDH<Scaleform::Pair<Scaleform::GFx::ASString, unsigned long>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef Scaleform::Pair<Scaleform::GFx::ASString, unsigned long> Entry;
    typedef AllocatorDH<Entry, 2> Allocator;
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
            Data = (Entry*)Allocator::Realloc(Data, 16 * newCapacity);
        } else {
            Data = (Entry*)Allocator::Alloc(pheapAddr, 16 * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Pair_ASString

// @f4 0x1422cd640  Scaleform/kernel/sf_array.h:114
namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_GFx_ASStringNode_AS3_Obj_Vec_All_2 {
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
template <class C>
class Ptr
{
    C* pObject;
};

namespace GFx {
struct ASStringNode;
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1422cd640
template <>
void ArrayDataBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, 2>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>, 2> Allocator;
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
            Data = (Scaleform::Ptr<Scaleform::GFx::ASStringNode>*)Allocator::Realloc(Data, sizeof(Scaleform::Ptr<Scaleform::GFx::ASStringNode>) * newCapacity);
        } else {
            Data = (Scaleform::Ptr<Scaleform::GFx::ASStringNode>*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Ptr<Scaleform::GFx::ASStringNode>) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace ns_Scaleform_ArrayDataBase_Reserve_Ptr_GFx_ASStringNode_AS3_Obj_Vec_All_2

// @f4 0x1422cd710  Scaleform/kernel/sf_array.h:458
namespace ns_Scaleform_ArrayBase_Resize_Ptr_ASStringNode {
namespace Scaleform
{
	namespace GFx { struct ASStringNode; }

	template <class C> class Ptr
	{
	public:
		Ptr() : pObject(0) {}
		C* pObject;
	};

	struct ArrayDefaultPolicy { size_t Capacity; };

	template <class T, int SID>
	struct AllocatorDH
	{
		static void ConstructArray(void* p, size_t count)
		{
			T* pdata = static_cast<T*>(p);
			for (size_t i = 0; i < count; ++i, ++pdata)
				::new (pdata) T();
		}
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase
	{
		void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
		T* Data;
		size_t Size;
		SizePolicy Policy;
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
	{
		void Resize(size_t newSize)
		{
			size_t oldSize = this->Size;
			this->ResizeNoConstruct(pHeap, newSize);
			if (newSize > oldSize)
				Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
		}
		const void* pHeap;
	};

	template <class ArrayData>
	class ArrayBase
	{
	public:
		void Resize(size_t newSize);
		ArrayData Data;
	};

	// src: PC_PDB_2019 0x1422cd710
	template <>
	void ArrayBase<ArrayDataDH<Ptr<GFx::ASStringNode>, AllocatorDH<Ptr<GFx::ASStringNode>, 2>, ArrayDefaultPolicy> >::Resize(size_t newSize)
	{
		Data.Resize(newSize);
	}
}
}   // namespace ns_Scaleform_ArrayBase_Resize_Ptr_ASStringNode

// @f4 0x1422cd770  Scaleform/kernel/sf_array.h:298
namespace ns_Scaleform_ArrayDataDH_Resize_long {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    template<class T, int SID>
    struct AllocatorDH
    {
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

        // src: PC_PDB_2019 0x1422cd770
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(pHeap, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }

        const MemoryHeap* pHeap;
    };

    template void ArrayDataDH<long, AllocatorDH<long, 2>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace ns_Scaleform_ArrayDataDH_Resize_long

// @f4 0x1422cd7e0  Scaleform/kernel/sf_array.h:298
namespace ns_Scaleform_ArrayDataDH_Resize_double {
namespace Scaleform {
template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID>
struct AllocatorGH {
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
};
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    void Reserve(const void* pheapAddr, size_t newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
    void ResizeNoConstructImpl(const void* pheapAddr, size_t newSize) {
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
struct ArrayDefaultPolicy {
    size_t GetCapacity() const { return Capacity; }
    size_t Capacity;
};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Allocator = AllocatorDH<T, 2>, class SizePolicy = ArrayDefaultPolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy> {
    void Resize(size_t newSize);
    const void* pHeap;   // 18
};
}

using namespace Scaleform;

// src: PC_PDB_2019 0x1422cd7e0
template <>
void ArrayDataDH<double, AllocatorDH<double, 2>, ArrayDefaultPolicy>::Resize(size_t newSize) {
    this->ResizeNoConstructImpl(pHeap, newSize);
}
}   // namespace ns_Scaleform_ArrayDataDH_Resize_double

// @f4 0x1422cd850  Scaleform/kernel/sf_array.h:298
namespace ns_Scaleform_ArrayDataDH_Resize_ASStringNode {
// src: PC_PDB_2019 0x1422cd850
// Scaleform ArrayDataDH::Resize: grow storage then zero the new element slots.

extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(void* self, const void* heap, unsigned __int64 newSize);

struct ArrayData
{
    void** data;
    unsigned __int64 size;
    unsigned __int64 capacityAndFlags;
    const void* heap;
};

void Scaleform_ArrayDataDH_Resize_ASStringNode(ArrayData* self, unsigned __int64 newSize)
{
    unsigned __int64 oldSize = self->size;
    unsigned __int64 count = newSize;
    ArrayData* array = self;
    Scaleform_ArrayDataBase_ResizeNoConstruct_ASStringNode_AllocatorDH(array, array->heap, count);
    if (count <= oldSize)
        return;
    void** first = array->data + oldSize;
    count -= oldSize;
    if (count == 0)
        return;
    void* zero = nullptr;
    do
    {
        if (first != nullptr)
            *first = zero;
        ++first;
    } while (--count != 0);
}
}   // namespace ns_Scaleform_ArrayDataDH_Resize_ASStringNode

// @f4 0x1422cd970  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:402
namespace ns_Scaleform_GFx_AS3_VectorBase_double_Resize {
// src: PC_PDB_2019 0x1422cd970 (Scaleform/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp)

namespace Scaleform {

typedef unsigned __int64 UPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, int SID>
struct AllocatorDH {
};

// src: Scaleform SDK (ArrayDataDH)
template <class T, class Allocator, class SizePolicy>
class ArrayDataDH {
public:
    void Resize(UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    typedef ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> BaseType;

    UPInt GetSize() const { return Data.Size; }
    void Resize(UPInt newSize) { Data.Resize(newSize); }
    T& operator[](UPInt index) { return Data.Data[index]; }

    BaseType Data;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class VM {
public:
    enum ErrorID {
        eVectorFixedError = 1126
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e) throw();
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::CheckResult)
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

// src: Scaleform SDK (AS3 ArrayBase)
class ArrayBase {
public:
    VM& GetVM() const { return *pVM; }

    bool CheckFixed() const
    {
        if (Fixed)
        {
            VM& vm = GetVM();
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }

    void* vtable;   // 00
    bool Fixed;     // 08
    VM* pVM;        // 10
};

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase {
public:
    CheckResult Resize(UPInt newSise)
    {
        if (CheckFixed())
        {
            UPInt i = ValueA.GetSize();
            ValueA.Resize(newSise);
            for (; i < newSise; ++i)
                ValueA[i] = T();
            return true;
        }
        return false;
    }

    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 18
};

template CheckResult VectorBase<double>::Resize(UPInt newSise);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_Resize

// @f4 0x1422cdcf0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_long_AS3_Obj_Vec_All {
extern "C" void Scaleform_ArrayDataBase_Reserve_long_AS3_Obj_Vec_All(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_long_AS3_Obj_Vec_All(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_long_AS3_Obj_Vec_All(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_long_AS3_Obj_Vec_All

// @f4 0x1422cdd50  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ulong_AS3_Obj_Vec_All {
extern "C" void Scaleform_ArrayDataBase_Reserve_ulong_AS3_Obj_Vec_All(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_ulong_AS3_Obj_Vec_All(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_ulong_AS3_Obj_Vec_All(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_ulong_AS3_Obj_Vec_All

// @f4 0x1422cddb0  Scaleform/kernel/sf_array.h:176
extern "C" void Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Vec_All(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* heap, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Vec_All(self, heap, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Vec_All(self, heap, newSize + (newSize >> 2));
    }
    self->size = newSize;
}

// @f4 0x1422cde10  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_GFx_ASStringNode_AS3_Obj_Vec_All {
extern "C" void Scaleform_ArrayDataBase_Reserve_Ptr_ASStringNode(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Ptr_ASStringNode(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_Ptr_ASStringNode(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_GFx_ASStringNode_AS3_Obj_Vec_All

// @f4 0x1422cde70  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_Obj_Vec_All {
extern "C" void Scaleform_ArrayDataBase_Reserve_Value_AllocatorDH(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Value_AllocatorDH(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_Value_AllocatorDH(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_GFx_AS3_Obj_Vec_All

// @f4 0x1422cded0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Pair_double {
extern "C" void Scaleform_ArrayDataBase_Reserve_Pair_double(ArrData* self, void* heap, uint64_t newCap);

void target(ArrData* self, void* pheapAddr, uint64_t newSize) {
    if (newSize < self->size) {
        if (newSize < (self->cap >> 1)) {
            Scaleform_ArrayDataBase_Reserve_Pair_double(self, pheapAddr, newSize);
        }
    } else if (newSize > self->cap) {
        Scaleform_ArrayDataBase_Reserve_Pair_double(self, pheapAddr, newSize + (newSize >> 2));
    }
    self->size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Pair_double

// @f4 0x1422cdf30  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Pair_ASString {
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* p);
extern "C" void Scaleform_ArrayDataBase_Reserve_ASString(void* self, const void* heap, size_t newCap);

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void Release() {
        if (--RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct Pair {
    ASStringNode* pNode;
    uint32_t val;
    uint32_t unk0c;
    ~Pair() {
        pNode->Release();
    }
};

struct ArrBase {
    Pair* Data;
    size_t Size;
    size_t Capacity;

    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};

void ArrBase::ResizeNoConstruct(const void* pheapAddr, size_t newSize) {
    size_t oldSize = Size;
    if (newSize < oldSize) {
        size_t count = oldSize - newSize;
        Pair* p = Data + newSize + count - 1;
        for (size_t i = 0; i < count; ++i, --p) {
            p->~Pair();
        }
        if (newSize < (Capacity >> 1)) {
            Scaleform_ArrayDataBase_Reserve_ASString(this, pheapAddr, newSize);
        }
    } else if (newSize > Capacity) {
        Scaleform_ArrayDataBase_Reserve_ASString(this, pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Pair_ASString

// @f4 0x1422cdff0  Scaleform/kernel/sf_array.h:176
namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_GFx_ASStringNode_AS3_Obj_Vec_All_2 {
namespace Scaleform
{
namespace GFx
{
struct ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    __declspec(nothrow) void ReleaseNode();

private:
    char stringState[24];
    unsigned int RefCount;
};
}

template <class T>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

private:
    T* pObject;
};

template <class T, int Stat>
struct AllocatorDH
{
    static void DestructArray(T* first, size_t count)
    {
        uintptr_t last = reinterpret_cast<uintptr_t>(first) + (count - 1) * sizeof(T);
        for (; count; last -= sizeof(T), --count)
            reinterpret_cast<T*>(last)->~T();
    }
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    __declspec(nothrow) void Reserve(const void* pheapAddr, size_t capacity);
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

typedef Ptr<GFx::ASStringNode> StringPtr;

// src: PC_PDB_2019 0x1422cdff0
template <>
void ArrayDataBase<StringPtr, AllocatorDH<StringPtr, 2>, ArrayDefaultPolicy>::
    ResizeNoConstruct(const void* pheapAddr, size_t newSize)
{
    if (newSize < Size)
    {
        AllocatorDH<StringPtr, 2>::DestructArray(Data + newSize, Size - newSize);
        if (newSize < Policy.Capacity / 2)
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize / 4 + newSize);
    }
    Size = newSize;
}
}
}   // namespace ns_Scaleform_ArrayDataBase_ResizeNoConstruct_Ptr_GFx_ASStringNode_AS3_Obj_Vec_All_2

// @f4 0x1422ce8e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.h:128
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_Set {
namespace Scaleform {

template <class T>
class Ptr
{
};

namespace GFx {

struct ASStringNode;

namespace AS3 {

class Value
{
};

// What a vector operation reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

namespace ClassTraits {

class Traits
{
};

} // namespace ClassTraits

// The storage every AS3 vector wraps: the element array and the Set operation.
template <class T>
class VectorBase
{
public:
    CheckResult Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);
};

namespace Instances {
namespace fl_vec {

// The AS3 string vector; the base operation lives at 0x40.
class Vector_String
{
public:
    CheckResult Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);

private:
    unsigned char Header[0x40];     // 0x00
    Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> > Base;     // 0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422ce8e0
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::Set(
    unsigned long ind, Scaleform::GFx::AS3::Value const& v, Scaleform::GFx::AS3::ClassTraits::Traits const& tr)
{
    return Base.Set(ind, v, tr);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_Set

// @f4 0x1422ce910  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.h:127
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_Set {
namespace Scaleform {
namespace GFx {

class ASStringNode;

template <class T>
class Ptr
{
};

namespace AS3 {

class Value
{
};

// What a vector operation reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

namespace ClassTraits {

class Traits
{
};

} // namespace ClassTraits

// The storage every AS3 vector wraps: the element array and the Set operation.
template <class T>
class VectorBase
{
public:
    CheckResult Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);
};

namespace Instances {
namespace fl_vec {

// The AS3 double vector; the base operation lives at 0x40.
class Vector_double
{
public:
    CheckResult Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);

private:
    unsigned char Header[0x40];                 // 0x00
    Scaleform::GFx::AS3::VectorBase<double> Base;   // 0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422ce910
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::Set(
    unsigned long ind, Scaleform::GFx::AS3::Value const& v, Scaleform::GFx::AS3::ClassTraits::Traits const& tr)
{
    return Base.Set(ind, v, tr);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_Set

// @f4 0x1422ce940  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.h:128
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_Set {
namespace Scaleform {
namespace GFx {

class ASStringNode;

template <class T>
class Ptr
{
};

namespace AS3 {

class Value
{
};

// What a vector operation reports back; large enough to come back through a hidden buffer.
class CheckResult
{
public:
    unsigned char Data[16];
};

namespace ClassTraits {

class Traits
{
};

} // namespace ClassTraits

// The storage every AS3 vector wraps: the element array and the Set operation.
template <class T>
class VectorBase
{
public:
    CheckResult Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);
};

namespace Instances {
namespace fl_vec {

// the AS3 int vector; the base operation lives at 0x40.
class Vector_int
{
public:
    CheckResult Set(unsigned long index, Value const& value, ClassTraits::Traits const& traits);

private:
    unsigned char Header[0x40];                 // 0x00
    Scaleform::GFx::AS3::VectorBase<long> Base;   // 0x40
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422ce940
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::Set(
    unsigned long ind, Scaleform::GFx::AS3::Value const& v, Scaleform::GFx::AS3::ClassTraits::Traits const& tr)
{
    return Base.Set(ind, v, tr);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_Set

// @f4 0x1422ce970  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.h:137
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_Set {
// src: PC_PDB_2019 0x1422ce970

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

class Vector_object : public VectorCommon, public VectorBase<Value>
{
public:
    CheckResult Set(unsigned long ind, const Value &cons, const ClassTraits::Traits &tr);
};

CheckResult Vector_object::Set(unsigned long ind, const Value &v, const ClassTraits::Traits &tr)
{
    return VectorBase<Value>::Set(ind, v, tr);
}

}   // namespace fl_vec
}   // namespace Instances
}   // namespace AS3
}   // namespace GFx
}   // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_Set

// @f4 0x1422ce9b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:332
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_SetProperty {
namespace Scaleform {
template <typename T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r);
    __forceinline operator bool() const { return Result; }
};

class Multiname;
class Value;

namespace ClassTraits {
class Traits;
}

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class VM_SP {
public:
    uint64_t f00[66];
    const ClassTraits::Traits* pElemTraits;
};

struct InstTraits_SP {
    uint64_t f00[0x10];
    VM_SP* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_SP* pTraits;
    uint64_t f30[2];

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    CheckResult Set(unsigned long ind, const Value& value, const ClassTraits::Traits& tr);
};

struct VectorObj_SP : public Object {
    VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>> V;

    CheckResult Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_SetProperty(const Multiname& prop_name, const Value& value);
};

CheckResult VectorObj_SP::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_SetProperty(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.Set(ind, value, *pTraits->pVM->pElemTraits);
    }
    return Object::SetProperty(prop_name, value);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_SetProperty

// @f4 0x1422cea40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:332
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_SetProperty {
namespace Scaleform {
template <typename T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r);
    __forceinline operator bool() const { return Result; }
};

class Multiname;
class Value;

namespace ClassTraits {
class Traits;
}

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class VM_SP {
public:
    uint64_t f00[63];
    const ClassTraits::Traits* pElemTraits;
};

struct InstTraits_SP {
    uint64_t f00[0x10];
    VM_SP* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_SP* pTraits;
    uint64_t f30[2];

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    CheckResult Set(unsigned long ind, const Value& value, const ClassTraits::Traits& tr);
};

struct VectorObj_SP : public Object {
    VectorBase<double> V;

    CheckResult Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_SetProperty(const Multiname& prop_name, const Value& value);
};

CheckResult VectorObj_SP::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_SetProperty(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.Set(ind, value, *pTraits->pVM->pElemTraits);
    }
    return Object::SetProperty(prop_name, value);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_SetProperty

// @f4 0x1422cead0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:332
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_SetProperty {
namespace Scaleform {
template <typename T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r);
    __forceinline operator bool() const { return Result; }
};

class Multiname;
class Value;

namespace ClassTraits {
class Traits;
}

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class VM_SP {
public:
    uint64_t f00[64];
    const ClassTraits::Traits* pElemTraits;
};

struct InstTraits_SP {
    uint64_t f00[0x10];
    VM_SP* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_SP* pTraits;
    uint64_t f30[2];

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    CheckResult Set(unsigned long ind, const Value& value, const ClassTraits::Traits& tr);
};

struct VectorObj_SP : public Object {
    VectorBase<long> V;

    CheckResult Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_SetProperty(const Multiname& prop_name, const Value& value);
};

CheckResult VectorObj_SP::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_SetProperty(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.Set(ind, value, *pTraits->pVM->pElemTraits);
    }
    return Object::SetProperty(prop_name, value);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_SetProperty

// @f4 0x1422ceb60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:340
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_SetProperty {
struct CheckResult
{
    uint8_t value;
};

struct VMHolder
{
    uint8_t pad0[0x80];
    void* vm;
};

struct TraitsHolder
{
    uint8_t pad0[0xd0];
    void* traits;
};

struct TraitsObject
{
    uint8_t pad0[0x28];
    TraitsHolder* traits;
};

struct RefNode
{
    uint8_t pad0[0x18];
    int refCount;
};

struct ErrorState
{
    uint8_t pad0[0x8];
    RefNode* node;
};

extern "C" {
    CheckResult* Scaleform_GFx_AS3_GetVectorInd_Multiname(CheckResult* result, void* prop_name, uint32_t* ind, void* value);
    TraitsObject* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(void* vm);
    void* Scaleform_GFx_AS3_VM_Error_ctor(void* error, int id, void* vm);
    void Scaleform_GFx_AS3_VM_ThrowReferenceError(void* vm, void* error);
    void Scaleform_GFx_ASStringNode_ReleaseNode(RefNode* node);
    void Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Set(void* vector, CheckResult* result, uint32_t ind, void* value, void* traits);
}

class Vector_object
{
public:
    CheckResult* SetProperty(CheckResult* result, void* prop_name, void* value);

private:
    uint8_t pad0[0x28];
    VMHolder* vm;
    uint8_t pad30[0x10];
    uint8_t V;
};

CheckResult* Vector_object::SetProperty(CheckResult* result, void* prop_name, void* value)
{
    CheckResult checkResult;
    uint32_t ind;
    ErrorState errorState;

    CheckResult* check = Scaleform_GFx_AS3_GetVectorInd_Multiname(&checkResult, prop_name, &ind, value);
    if (check->value != 0)
    {
        TraitsObject* traitsObject = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(vm);
        Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Set(&V, result, ind, value, traitsObject->traits->traits);
        return result;
    }

    void* vmPtr = vm->vm;
    void* error = Scaleform_GFx_AS3_VM_Error_ctor(&errorState, 0x420, vmPtr);
    Scaleform_GFx_AS3_VM_ThrowReferenceError(vmPtr, error);

    RefNode* node = errorState.node;
    if (--node->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(node);

    result->value = 0;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_SetProperty

// @f4 0x1422cec20  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:332
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_SetProperty {
namespace Scaleform {
template <typename T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {

class CheckResult {
public:
    bool Result;
    CheckResult(bool r);
    __forceinline operator bool() const { return Result; }
};

class Multiname;
class Value;

namespace ClassTraits {
class Traits;
}

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

class VM_SP {
public:
    uint64_t f00[65];
    const ClassTraits::Traits* pElemTraits;
};

struct InstTraits_SP {
    uint64_t f00[0x10];
    VM_SP* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_SP* pTraits;
    uint64_t f30[2];

    virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    CheckResult Set(unsigned long ind, const Value& value, const ClassTraits::Traits& tr);
};

struct VectorObj_SP : public Object {
    VectorBase<unsigned long> V;

    CheckResult Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_SetProperty(const Multiname& prop_name, const Value& value);
};

CheckResult VectorObj_SP::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_SetProperty(const Multiname& prop_name, const Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        return V.Set(ind, value, *pTraits->pVM->pElemTraits);
    }
    return Object::SetProperty(prop_name, value);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_SetProperty

// @f4 0x1422cecb0  Scaleform/gfx/as3/abc/as3_abc_type.h:250
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Vector_String(uint64_t* self, uint64_t p)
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

// @f4 0x1422ced30  Scaleform/gfx/as3/abc/as3_abc_type.h:250
namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Vector_object {
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

uint64_t* Scaleform_GFx_AS3_SPtr_SetPtr_Vector_object(uint64_t* self, uint64_t p)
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
}   // namespace ns_Scaleform_GFx_AS3_SPtr_SetPtr_Vector_object

// @f4 0x1422cedd0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:1016
namespace ns_Scaleform_GFx_AS3_VectorBase_SetUnsafe {

struct SlotArray
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ASStringNode** items;
};

struct Value
{
    uint64_t unk00;
    uint64_t unk08;
    ASStringNode* value;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);

void Scaleform_GFx_AS3_VectorBase_SetUnsafe(SlotArray* array, uint32_t ind, Value* v)
{
    ASStringNode* incoming = v->value;
    ASStringNode** slot = &array->items[ind];

    if (incoming != 0)
        ++incoming->RefCount;

    ASStringNode* previous = *slot;
    if (previous != 0 && --previous->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(previous);

    *slot = incoming;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_SetUnsafe

// @f4 0x1422cfaa0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:169
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_fixedGet {
struct Vector_String
{
    unsigned char unknown[0x48];
    unsigned char value;
    void fixedGet(unsigned char* result) const;
};

void Vector_String::fixedGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_fixedGet

// @f4 0x1422cfab0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:169
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_fixedGet {
struct Vector_double
{
    unsigned char unknown[0x48];
    unsigned char value;
    void fixedGet(unsigned char* result) const;
};

void Vector_double::fixedGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_fixedGet

// @f4 0x1422cfac0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:169
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_fixedGet {
struct Vector_int
{
    unsigned char unknown[0x48];
    unsigned char value;
    void fixedGet(unsigned char* result) const;
};

void Vector_int::fixedGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_fixedGet

// @f4 0x1422cfad0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:170
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_fixedGet {
struct Vector_object
{
    unsigned char unknown[0x48];
    unsigned char value;
    void fixedGet(unsigned char* result) const;
};

void Vector_object::fixedGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_fixedGet

// @f4 0x1422cfae0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:169
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_fixedGet {
struct Vector_uint
{
    unsigned char unknown[0x48];
    unsigned char value;
    void fixedGet(unsigned char* result) const;
};

void Vector_uint::fixedGet(unsigned char* result) const
{
    *result = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_fixedGet

// @f4 0x1422cfaf0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:162
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_fixedSet {
struct Record
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_fixedSet(Record* self, void*, bool f)
{
    self->value = f;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_fixedSet

// @f4 0x1422cfb00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:162
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_fixedSet {
struct Record
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_fixedSet(Record* self, void*, bool f)
{
    self->value = f;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_fixedSet

// @f4 0x1422cfb10  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:162
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_fixedSet {
struct Record
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_fixedSet(Record* self, void*, bool f)
{
    self->value = f;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_fixedSet

// @f4 0x1422cfb20  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:163
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_fixedSet {
struct Record
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_fixedSet(Record* self, void*, bool f)
{
    self->value = f;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_fixedSet

// @f4 0x1422cfb30  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:162
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_fixedSet {
struct Record
{
    unsigned char unknown[0x48];
    unsigned char value;
};

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_fixedSet(Record* self, void*, bool f)
{
    self->value = f;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_fixedSet

// @f4 0x1422cfb40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:149
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_lengthGet {
// Same code as 0x1422cfb80 (matched). Original name unknown.

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class Object {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

namespace fl_vec {

template <typename T>
class VectorBase {
public:
    T* Data;
    unsigned Count;
    unsigned Capacity;
    void* unk50;
    void* unk58;
    unsigned long Length;
    unsigned long unk64;
    unsigned long unk68;
    unsigned long unk6c;
    void* unk70;
};

class Vector_uint : public Object {
public:
    VectorBase<unsigned long> V;
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_lengthGet(unsigned long& result);
};

void Vector_uint::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_lengthGet(unsigned long& result)
{
    result = V.Length;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_lengthGet

// @f4 0x1422cfb50  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:149
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_lengthGet_ulong {
// src: PC_PDB_2019 0x1422cfb50

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_vec {

class Vector_object
{
public:
    struct VectorBase
    {
        unsigned char unk00[0x20];
        unsigned long Size;
    };

    unsigned char unk00[0x40];
    VectorBase V;

    void lengthGet(unsigned long& result);
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::lengthGet(unsigned long& result)
{
    result = V.Size;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_lengthGet_ulong

// @f4 0x1422cfb60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:149
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_lengthGet_ulong {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_vec {

// Vector_int: 120 bytes; the vector data (VectorBase<long> V) starts at 64 and
// the element count lives at 96.
class Vector_int {
public:
    void lengthGet(unsigned long& result);

private:
    unsigned long unk00, unk04, unk08, unk0C;
    unsigned long unk10, unk14, unk18, unk1C;
    unsigned long unk20, unk24, unk28, unk2C;
    unsigned long unk30, unk34, unk38, unk3C;
    unsigned long unk40, unk44, unk48, unk4C;
    unsigned long unk50, unk54, unk58, unk5C;
    unsigned long length; // 0x60
};

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x1422cfb60
void Scaleform::GFx::AS3::Instances::fl_vec::Vector_int::lengthGet(unsigned long& result)
{
    result = length;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_lengthGet_ulong

// @f4 0x1422cfb70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:150
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_lengthGet {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_vec {
class Vector_uint { public: unsigned __int64 prefix[12]; unsigned long length; void lengthGet(unsigned long& result); };
// src: PC_PDB_2019 0x1422cfb70
void Vector_uint::lengthGet(unsigned long& result) { result = length; }
} } } } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_lengthGet

// @f4 0x1422cfb80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:149
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthGet_ulong {
// src: PC_PDB_2019 0x1422cfb80
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {

class Object {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

namespace fl_vec {

template <typename T>
class VectorBase {
public:
    T* Data;
    unsigned Count;
    unsigned Capacity;
    void* unk50;
    void* unk58;
    unsigned long Length;
    unsigned long unk64;
    unsigned long unk68;
    unsigned long unk6c;
    void* unk70;
};

class Vector_uint : public Object {
public:
    VectorBase<unsigned long> V;
    void lengthGet(unsigned long& result);
};

void Vector_uint::lengthGet(unsigned long& result)
{
    result = V.Length;
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthGet_ulong

// @f4 0x1422cfb90  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:155
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_lengthSet {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform
{
template <class T>
class Ptr
{
public:
    T* pointer;
};

namespace GFx
{
struct ASStringNode;

namespace AS3
{
class CheckResult
{
public:
    uint8_t unknown000[0x4];
};

template <class T>
class VectorBase
{
public:
    CheckResult Resize(uint64_t count);
};

struct Value
{
    uint8_t unknown000[0x10];
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    uint8_t unknown000[0x40];
    VectorBase<Ptr<ASStringNode> > V;

    void lengthSet(const Value& result, unsigned long value);
};

}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::lengthSet(const Value& result, unsigned long value)
{
    V.Resize(value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_lengthSet

// @f4 0x1422cfbb0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:155
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_lengthSet {
// src: PC_PDB_2019 0x1422cfbb0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::lengthSet
// Sets the length of the vector, ignoring the resize check result.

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

    class CheckResult
    {
    public:
        int m_result;
    };

    template <typename T>
    class VectorBase
    {
    public:
        CheckResult Resize(unsigned __int64 size);
    };

    namespace Instances
    {
    namespace fl_vec
    {
        class Vector_double
        {
        public:
            void lengthSet(Value const& result, unsigned long value);

        private:
            unsigned char m_inheritedState[0x40];
            VectorBase<double> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_double::lengthSet(Scaleform::GFx::AS3::Value const& result, unsigned long value)
{
    V.Resize(value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_lengthSet

// @f4 0x1422cfbd0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:155
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_lengthSet {
// src: PC_PDB_2019 0x1422cfbd0
// Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::lengthSet
// Sets the length of the vector, ignoring the resize check result.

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

    class CheckResult
    {
    public:
        int m_result;
    };

    template <typename T>
    class VectorBase
    {
    public:
        CheckResult Resize(unsigned __int64 size);
    };

    namespace Instances
    {
    namespace fl_vec
    {
        class Vector_object
        {
        public:
            void lengthSet(Value const& result, unsigned long value);

        private:
            unsigned char m_inheritedState[0x40];
            VectorBase<long> V;   // 0x40
        };
    }
    }
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_object::lengthSet(Scaleform::GFx::AS3::Value const& result, unsigned long value)
{
    V.Resize(value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_lengthSet

// @f4 0x1422cfbf0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:156
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_lengthSet {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class Value
            {
            public:
                unsigned long m_flags;  // 0x00
            };

            class CheckResult
            {
            public:
                unsigned int m_code;  // 0x00
            };

            template <class T>
            class VectorBase
            {
            public:
                CheckResult Resize(unsigned __int64 size);
            };
        }
    }
}

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_lengthSet(void* pThis, const Scaleform::GFx::AS3::Value& result, unsigned long value)
{
    ((Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>*)((char*)pThis + 0x40))->Resize(value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_lengthSet

// @f4 0x1422cfc10  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:155
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthSet_Value {
// src: PC_PDB_2019 0x1422cfc10
//
// Vector_uint::lengthSet: the length setter only has to resize the typed vector
// base, which answers with a result the setter drops.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value;

class CheckResult
{
};

template <typename T>
class VectorBase
{
public:
	CheckResult Resize(unsigned __int64 value);
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
	void lengthSet(const Value& result, unsigned long value);

private:
	unsigned char m_instanceState[0x40];
	VectorBase<unsigned long> m_base;
};
}
}
}
}
}

void Scaleform::GFx::AS3::Instances::fl_vec::Vector_uint::lengthSet(const Scaleform::GFx::AS3::Value& result,
                                                                  unsigned long value)
{
	m_base.Resize(value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthSet_Value

// @f4 0x142b228d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:115
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_3 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_fixedGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_3)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_3 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_fixedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_3

// @f4 0x142b22900  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:116
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_4 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_4)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_4 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_4

// @f4 0x142b22930  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:117
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_5 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3toLocaleString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_5)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_5 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3toLocaleString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_5

// @f4 0x142b22960  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:112
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_ulong {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_lengthGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_ulong)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_ulong()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_ulong = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_lengthGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_ulong

// @f4 0x142b22990  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:128
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_16 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3reverse();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_16)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_16()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_16 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3reverse;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_16

// @f4 0x142b229c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:129
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_17 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3shift();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_17)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_17()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_17 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3shift;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_17

// @f4 0x142b229f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:127
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_15 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3pop();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_15)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_15()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_15 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3pop;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_15

// @f4 0x142b22a20  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:115
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_3 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_fixedGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_3)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_3 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_fixedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_3

// @f4 0x142b22a50  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:116
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_4 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_4)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_4 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_4

// @f4 0x142b22a80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:117
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_5 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3toLocaleString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_5)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_5 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3toLocaleString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_5

// @f4 0x142b22ab0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:112
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_ulong {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_lengthGet_ulong();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_ulong)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_ulong()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_ulong = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_lengthGet_ulong;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_ulong

// @f4 0x142b22ae0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:128
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_16 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3reverse();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_16)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_16()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_16 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3reverse;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_16

// @f4 0x142b22b10  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:129
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_17 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3shift();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_17)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_17()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_17 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3shift;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_17

// @f4 0x142b22b40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:127
class Handler : public HandlerBaseA, public HandlerBaseB {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3pop();
};

extern void (Handler::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_15)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_15()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_15 = &Handler::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3pop;
}

// @f4 0x142b22b70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:115
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_3 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_fixedGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_3)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_3 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_fixedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_3

// @f4 0x142b22ba0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:116
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_4 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_4)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_4 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_4

// @f4 0x142b22bd0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:117
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_5 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3toLocaleString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_5)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_5 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3toLocaleString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_5

// @f4 0x142b22c00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:112
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_ulong {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_lengthGet_ulong();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_ulong)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_ulong()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_ulong = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_lengthGet_ulong;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_ulong

// @f4 0x142b22c30  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:128
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_16 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3reverse();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_16)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_16()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_16 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3reverse;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_16

// @f4 0x142b22c60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:129
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_17 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3shift();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_17)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_17()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_17 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3shift;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_17

// @f4 0x142b22c90  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:127
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_15 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3pop();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_15)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_15()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_15 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3pop;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_15

// @f4 0x142b22cc0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:116
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_3 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_fixedGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_3)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_3 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_fixedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_3

// @f4 0x142b22cf0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:117
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_4 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_4)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_4 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_4

// @f4 0x142b22d20  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:118
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_5 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3toLocaleString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_5)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_5 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3toLocaleString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_5

// @f4 0x142b22d50  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:113
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_ulong {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_lengthGet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_ulong)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_ulong()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_ulong = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_lengthGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_ulong

// @f4 0x142b22d80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:129
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_16 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3reverse();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_16)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_16()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_16 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3reverse;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_16

// @f4 0x142b22db0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:130
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_17 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3shift();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_17)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_17()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_17 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3shift;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_17

// @f4 0x142b22de0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:128
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_15 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3pop();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_15)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_15()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_15 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3pop;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_15

// @f4 0x142b22e10  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:115
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_3 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_fixedGet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_3)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_3()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_3 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_fixedGet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_3

// @f4 0x142b22e40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:116
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_4 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3toString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_4)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_4()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_4 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3toString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_4

// @f4 0x142b22e70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:117
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_5 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3toLocaleString();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_5)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_5()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_5 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3toLocaleString;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_5

// @f4 0x142b22ea0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:112
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_ulong {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthGet_ulong();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_ulong)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_ulong()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_ulong = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthGet_ulong;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_ulong

// @f4 0x142b22ed0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:128
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_16 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3reverse();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_16)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_16()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_16 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3reverse;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_16

// @f4 0x142b22f00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:129
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_17 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3shift();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_17)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_17()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_17 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3shift;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_17

// @f4 0x142b22f30  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:127
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_15 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3pop();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_15)();

void init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_15()
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_15 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3pop;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_15

// @f4 0x142b22f60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:113
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_ulong {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_lengthSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_ulong)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_ulong()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_ulong = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_lengthSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_ulong

// @f4 0x142b22f90  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:114
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_2 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_fixedSet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_2)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_2()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_2 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_fixedSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_String_2

// @f4 0x142b22fc0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:118
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_6 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3join();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_6)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_6()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_6 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3join;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_6

// @f4 0x142b22ff0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:131
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_19 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3sort();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_19)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_19()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_19 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3sort;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_19

// @f4 0x142b23020  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:113
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_double_ulong {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_lengthSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_double_ulong)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_double_ulong()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_double_ulong = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_lengthSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_double_ulong

// @f4 0x142b23050  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:114
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_double_2 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_fixedSet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_double_2)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_double_2()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_double_2 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_fixedSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_double_2

// @f4 0x142b23080  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:118
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_6 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3join();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_6)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_6()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_6 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3join;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_6

// @f4 0x142b230b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:131
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_19 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3sort();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_19)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_19()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_19 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3sort;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_19

// @f4 0x142b230e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:113
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_ulong {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_lengthSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_ulong)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_ulong()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_ulong = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_lengthSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_ulong

// @f4 0x142b23110  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:114
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_2 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_fixedSet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_2)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_2()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_2 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_fixedSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_int_2

// @f4 0x142b23140  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:118
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_6 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3join();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_6)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_6()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_6 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3join;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_6

// @f4 0x142b23170  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:131
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_19 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3sort();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_19)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_19()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_19 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3sort;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_19

// @f4 0x142b231a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:114
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_ulong {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_lengthSet();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_ulong)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_ulong()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_ulong = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_lengthSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_ulong

// @f4 0x142b231d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:115
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_2 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_fixedSet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_2)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_2()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_2 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_fixedSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_object_2

// @f4 0x142b23200  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:119
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_6 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3join();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_6)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_6()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_6 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3join;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_6

// @f4 0x142b23230  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:132
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_19 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3sort();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_19)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_19()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_19 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3sort;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_19

// @f4 0x142b23260  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:113
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_ulong {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthSet_Value();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_ulong)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_ulong()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_ulong = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_lengthSet_Value;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_ulong

// @f4 0x142b23290  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:114
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_2 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_fixedSet();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_2)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_2()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_2 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_fixedSet;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_fl_vec_Vector_uint_2

// @f4 0x142b232c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:118
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_6 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3join();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_6)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_6()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_6 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3join;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_6

// @f4 0x142b232f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:131
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_19 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3sort();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_19)();

void init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_19()
{
    Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_19 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3sort;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_19

// @f4 0x142b23320  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:119
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_7 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3every();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_7)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_7()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_7 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3every;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_7

// @f4 0x142b23350  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:120
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_8 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3forEach();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_8)();

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_8()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_8 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3forEach;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_8

// @f4 0x142b23380  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:121
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_9 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3map();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_9)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_9()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_9 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3map;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_9

// @f4 0x142b233b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:122
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_10 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3push();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_10)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_10()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_10 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3push;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_10

// @f4 0x142b233e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:130
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_18 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3slice();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_18)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_18()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_18 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3slice;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_18

// @f4 0x142b23410  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:132
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_20 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3splice();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_20)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_20()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_20 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3splice;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_20

// @f4 0x142b23440  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:133
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_21 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3indexOf();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_21)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_21()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_21 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3indexOf;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_21

// @f4 0x142b23470  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:134
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_22 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3lastIndexOf();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_22)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_22()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_22 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3lastIndexOf;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_22

// @f4 0x142b234a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:123
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_11 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3some();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_11)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_11()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_11 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3some;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_11

// @f4 0x142b234d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:124
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_12 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3unshift();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_12)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_12()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_12 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3unshift;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_12

// @f4 0x142b23500  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:125
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_13 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3concat();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_13)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_13()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_13 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3concat;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_13

// @f4 0x142b23530  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:126
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_14 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3filter();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_14)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_14()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_14 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3filter;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_14

// @f4 0x142b23560  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:119
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_7 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3every();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_7)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_7()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_7 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3every;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_7

// @f4 0x142b23590  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:120
class StaticDispatchReceiver : public StaticDispatchReceiver_State, public StaticDispatchReceiver_Target {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3forEach(void* event);
};

extern void (StaticDispatchReceiver::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_8)(void* event);

// src: REASONED; installs the member callback in the static dispatch slot.
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_8() {
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_8 = &StaticDispatchReceiver::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3forEach;
}

// @f4 0x142b235c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:121
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_9 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3map();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_9)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_9()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_9 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3map;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_9

// @f4 0x142b235f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:122
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_10 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3push();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_10)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_10()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_10 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3push;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_10

// @f4 0x142b23620  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:130
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_18 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3slice();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_18)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_18()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_18 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3slice;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_18

// @f4 0x142b23650  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:132
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_20 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3splice();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_20)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_20()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_20 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3splice;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_20

// @f4 0x142b23680  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:133
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_21 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3indexOf();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_21)();

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_21()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_21 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3indexOf;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_21

// @f4 0x142b236b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:134
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_22 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3lastIndexOf();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_22)();

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_22()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_22 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3lastIndexOf;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_22

// @f4 0x142b236e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:123
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_11 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3some();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_11)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_11()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_11 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3some;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_11

// @f4 0x142b23710  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:124
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_12 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3unshift();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_12)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_12()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_12 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3unshift;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_12

// @f4 0x142b23740  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:125
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_13 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3concat();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_13)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_13()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_13 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3concat;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_13

// @f4 0x142b23770  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:126
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_14 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3filter();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_14)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_14()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_14 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3filter;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_14

// @f4 0x142b237a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:119
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_7 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3every();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_7)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_7()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_7 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3every;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_7

// @f4 0x142b237d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:120
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_8 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3forEach();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_8)();

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_8()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_8 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3forEach;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_8

// @f4 0x142b23800  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:121
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_9 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3map();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_9)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_9()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_9 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3map;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_9

// @f4 0x142b23830  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:122
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_10 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3push();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_10)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_10()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_10 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3push;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_10

// @f4 0x142b23860  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:130
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_18 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3slice();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_18)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_18()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_18 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3slice;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_18

// @f4 0x142b23890  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:132
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_20 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3splice();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_20)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_20()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_20 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3splice;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_20

// @f4 0x142b238c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:133
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_21 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3indexOf();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_21)();

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_21()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_21 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3indexOf;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_21

// @f4 0x142b238f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:134
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_22 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3lastIndexOf();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_22)();

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_22()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_22 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3lastIndexOf;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_22

// @f4 0x142b23920  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:123
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_11 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3some();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_11)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_11()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_11 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3some;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_11

// @f4 0x142b23950  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:124
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_12 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3unshift();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_12)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_12()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_12 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3unshift;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_12

// @f4 0x142b23980  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:125
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_13 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3concat();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_13)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_13()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_13 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3concat;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_13

// @f4 0x142b239b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:126
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_14 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3filter();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_14)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_14()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_14 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3filter;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_14

// @f4 0x142b239e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:120
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_7 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3every();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_7)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_7()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_7 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3every;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_7

// @f4 0x142b23a10  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:121
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_8 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3forEach();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_8)();

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_8()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_8 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3forEach;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_8

// @f4 0x142b23a40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:122
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_9 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3map();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_9)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_9()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_9 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3map;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_9

// @f4 0x142b23a70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:123
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_10 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3push();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_10)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_10()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_10 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3push;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_10

// @f4 0x142b23aa0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:131
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_18 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3slice();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_18)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_18()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_18 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3slice;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_18

// @f4 0x142b23ad0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:133
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_20 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3splice();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_20)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_20()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_20 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3splice;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_20

// @f4 0x142b23b00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:134
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_21 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3indexOf();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_21)();

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_21()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_21 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3indexOf;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_21

// @f4 0x142b23b30  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:135
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_22 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3lastIndexOf();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_22)();

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_22()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_22 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3lastIndexOf;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_22

// @f4 0x142b23b60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:124
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_11 {
struct CallbackReceiver;
struct CallbackArguments;
struct CallbackContext;

void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3some(CallbackReceiver* receiver, bool* result, CallbackArguments* arguments, CallbackContext* context);

typedef void (*Callback)(CallbackReceiver*, bool*, CallbackArguments*, CallbackContext*);

struct __declspec(align(8)) CallbackState
{
    uint32_t index;
};

struct CallbackBinding
{
    Callback invoke;
    CallbackState state;
};

extern CallbackBinding Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_11;

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_11()
{
    CallbackBinding binding;
    binding.state.index = 0;
    binding.invoke = Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3some;
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_11 = binding;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_11

// @f4 0x142b23b90  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:125
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_12 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3unshift();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_12)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_12()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_12 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3unshift;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_12

// @f4 0x142b23bc0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:126
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_13 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3concat();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_13)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_13()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_13 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3concat;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_13

// @f4 0x142b23bf0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:127
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_14 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3filter();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_14)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_14()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_14 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3filter;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_14

// @f4 0x142b23c20  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:119
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_7 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3every();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_7)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_7()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_7 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3every;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_7

// @f4 0x142b23c50  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:120
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_8 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3forEach();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_8)();

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_8()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_8 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3forEach;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_8

// @f4 0x142b23c80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:121
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_9 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3map();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_9)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_9()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_9 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3map;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_9

// @f4 0x142b23cb0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:122
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_10 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3push();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_10)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_10()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_10 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3push;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_10

// @f4 0x142b23ce0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:130
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_18 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3slice();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_18)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_18()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_18 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3slice;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_18

// @f4 0x142b23d10  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:132
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_20 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3splice();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_20)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_20()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_20 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3splice;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_20

// @f4 0x142b23d40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:133
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_21 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3indexOf();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_21)();

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_21()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_21 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3indexOf;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_21

// @f4 0x142b23d70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:134
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_22 {
class CallbackOwner : public CallbackBaseFirst, public CallbackBaseSecond {
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3lastIndexOf();
};
extern void (CallbackOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_22)();

void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_22()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_22 = &CallbackOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3lastIndexOf;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_22

// @f4 0x142b23da0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:123
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_11 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3some();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_11)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_11()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_11 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3some;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_11

// @f4 0x142b23dd0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:124
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_12 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3unshift();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_12)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_12()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_12 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3unshift;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_12

// @f4 0x142b23e00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:125
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_13 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3concat();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_13)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_13()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_13 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3concat;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_13

// @f4 0x142b23e30  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:126
namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_14 {
// a class with two bases, so its member pointers carry a this-adjustment
class PmfOwner : public PmfBaseA, public PmfBaseB
{
public:
    void Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3filter();
};

extern void (PmfOwner::*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_14)();

// stores a pointer to member
void init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_14()
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_14 = &PmfOwner::Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3filter;
}
}   // namespace ns_init_Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_14

// @f4 0x142b23e60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:432
namespace ns_init_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti {
extern void* Scaleform_GFx_AS3_NS_AS3;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_4_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_5_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_6_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_7_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_8_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_9_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_10_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_11_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_12_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_13_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_14_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_15_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_16_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_17_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_18_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_19_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_20_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_21_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_22_NamespaceName;

void* init_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_4_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_5_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_6_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_7_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_8_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_9_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_10_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_11_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_12_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_13_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_14_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_15_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_16_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_17_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_18_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_19_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_20_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_21_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti_22_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    return Scaleform_GFx_AS3_NS_AS3;
}
}   // namespace ns_init_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_ti

// @f4 0x142b23ef0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:432
namespace ns_init_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti {
extern void* Scaleform_GFx_AS3_NS_AS3;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_4_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_5_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_6_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_7_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_8_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_9_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_10_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_11_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_12_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_13_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_14_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_15_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_16_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_17_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_18_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_19_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_20_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_21_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_22_NamespaceName;

void* init_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_4_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_5_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_6_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_7_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_8_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_9_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_10_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_11_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_12_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_13_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_14_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_15_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_16_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_17_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_18_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_19_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_20_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_21_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti_22_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    return Scaleform_GFx_AS3_NS_AS3;
}
}   // namespace ns_init_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_ti

// @f4 0x142b23f80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:432
extern void* Scaleform_GFx_AS3_NS_AS3;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_4_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_5_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_6_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_7_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_8_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_9_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_10_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_11_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_12_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_13_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_14_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_15_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_16_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_17_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_18_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_19_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_20_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_21_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_22_NamespaceName;

void* init_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_4_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_5_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_6_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_7_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_8_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_9_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_10_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_11_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_12_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_13_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_14_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_15_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_16_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_17_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_18_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_19_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_20_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_21_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_ti_22_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    return Scaleform_GFx_AS3_NS_AS3;
}

// @f4 0x142b24010  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:449
namespace ns_init_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti {
extern void* Scaleform_GFx_AS3_NS_AS3;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_4_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_5_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_6_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_7_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_8_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_9_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_10_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_11_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_12_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_13_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_14_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_15_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_16_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_17_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_18_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_19_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_20_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_21_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_22_NamespaceName;

void* init_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_4_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_5_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_6_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_7_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_8_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_9_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_10_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_11_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_12_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_13_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_14_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_15_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_16_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_17_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_18_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_19_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_20_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_21_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti_22_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    return Scaleform_GFx_AS3_NS_AS3;
}
}   // namespace ns_init_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_ti

// @f4 0x142b240a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:432
namespace ns_init_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti {
extern void* Scaleform_GFx_AS3_NS_AS3;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_4_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_5_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_6_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_7_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_8_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_9_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_10_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_11_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_12_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_13_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_14_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_15_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_16_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_17_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_18_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_19_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_20_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_21_NamespaceName;
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_22_NamespaceName;

void* init_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti()
{
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_4_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_5_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_6_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_7_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_8_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_9_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_10_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_11_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_12_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_13_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_14_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_15_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_16_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_17_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_18_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_19_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_20_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_21_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti_22_NamespaceName = Scaleform_GFx_AS3_NS_AS3;
    return Scaleform_GFx_AS3_NS_AS3;
}
}   // namespace ns_init_Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_ti
