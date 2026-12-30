// Functions of Scaleform/gfx/as3/obj/media/as3_obj_media_soundtransform in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/CheckResult.h"
#include "shared/Subject.h"
#include "shared/ThunkInfo.h"

// @f4 0x1423b96b0  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_fl_media {
struct Value;
struct LocalVM;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const Value* val, CheckResult* cr, double& out);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* val, CheckResult* cr, int32_t& out);
extern void Scaleform_GFx_AS3_Impl_CoerceInternal(LocalVM* vm, const void* ti, Value* dst, const Value* src);
extern uint8_t Scaleform_GFx_AS3_fl_media_SoundTransformTI[];
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* val);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* val);

struct VU {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    __forceinline VU() {}
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU value;
    __forceinline Value() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline ~Value() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

struct LocalVM {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Sound : BaseA, BaseB {};

typedef void (Sound::*MethodPtr)(Value&, double, int32_t, void*);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc3_Method_fl_media;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    __forceinline UnboxBase(LocalVM& v, Value& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1 : UnboxBase {
    double a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double d1)
        : UnboxBase(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Number(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2 : UnboxArgV1 {
    int32_t a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double d1, int32_t d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3 : UnboxArgV2 {
    void* a3;

    __forceinline UnboxArgV3(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double d1, int32_t d2, void* d3)
        : UnboxArgV2(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            Value tmp;
            Scaleform_GFx_AS3_Impl_CoerceInternal(&v, Scaleform_GFx_AS3_fl_media_SoundTransformTI, &tmp, &argv[2]);
            a3 = tmp.value.vptr.p1;
        }
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423b96b0
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Sound* obj = (Sound*)_this.value.vptr.p1;
    UnboxArgV3 args(vm, result, argc, argv, 0.0, 0, 0);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc3_Method_fl_media)(*args.result, args.a1, args.a2, args.a3);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_fl_media

// @f4 0x1423b9d80  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SoundChannel {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_media_SoundTransformTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_SoundChannel)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_SoundChannel_at_8;

struct Variant;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variant* variant);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

void Scaleform_GFx_AS3_Impl_CoerceInternal(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void Scaleform_GFx_AS3_ThunkFunc1_Func_SoundChannel(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_media_SoundTransformTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_SoundChannel(Scaleform_GFx_AS3_ThunkFunc1_Method_SoundChannel_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SoundChannel

// @f4 0x1423ba6b0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

namespace Instances {
namespace fl_net {
class URLRequest;
}
}

namespace Instances {
namespace fl_media {
class SoundLoaderContext;
}
}

// A counted pointer to a script object.  src: modding community (Buffout 4 PDB)
template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}

    T* pObject;
};

// The default values of a method's arguments.  src: modding community (Buffout 4 PDB)
template <class A0>
struct DefArgs1 {
    A0 a0;
};

template <class A0, class A1>
struct DefArgs2 : DefArgs1<A0> {
    A1 a1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : DefArgs2<A0, A1> {
    A2 a2;
};

// URLRequest's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_net_URLRequestTI;

// A URLRequest argument: the value coerced to a URLRequest.  src: modding community (Buffout 4 PDB)
__forceinline void Unbox(VM& vm, Value& value, Instances::fl_net::URLRequest*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_net_URLRequestTI, coerced, value);
    out = static_cast<Instances::fl_net::URLRequest*>(coerced.GetObject());
}

// SoundLoaderContext's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_media_SoundLoaderContextTI;

// A SoundLoaderContext argument: the value coerced to a SoundLoaderContext.  src: modding community (Buffout 4 PDB)
__forceinline void Unbox(VM& vm, Value& value, Instances::fl_media::SoundLoaderContext*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_media_SoundLoaderContextTI, coerced, value);
    out = static_cast<Instances::fl_media::SoundLoaderContext*>(coerced.GetObject());
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    VM& vm;
    Value& result;
    R r;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method: argv[0] when there is one, else the default.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    __forceinline UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
        : UnboxArgV0<R>(vm, result), a0(defaults.a0)
    {
        if (argc > 0) {
            Unbox(vm, argv[0], a0);
        }
    }

    A0 a0;
};

// The arguments of a two-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<A0, A1>& defaults)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, defaults), a1(defaults.a1)
    {
        if (!vm.IsException() && argc > 1) {
            Unbox(vm, argv[1], a1);
        }
    }

    A1 a1;
};

// The arguments of a three-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<R, A0, A1> {
    UnboxArgV3(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs3<A0, A1, A2>& defaults)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, defaults), a2(defaults.a2)
    {
        if (!vm.IsException() && argc > 2) {
            Unbox(vm, argv[2], a2);
        }
    }

    A2 a2;
};

// The holder's constructor.  src: modding community (Buffout 4 PDB)
template UnboxArgV2<Value, Instances::fl_net::URLRequest*, Instances::fl_media::SoundLoaderContext*>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_net::URLRequest*, Instances::fl_media::SoundLoaderContext*>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// @f4 0x1423bbf80  Scaleform/gfx/as3/obj/media/as3_obj_media_sound.cpp:214
// Scaleform_GFx_AS3_Instances_fl_media_Sound_id3Get_AS3_Obj_Media_All: a script object's method that is not implemented: it returns an empty object pointer and prints a
// warning (kind 2) through the output of the object's machine. The object, its type, the machine, its output and the
// object pointer are private stand-ins in own words, with untouched fields named by offset.

struct MessageOutput
{
    virtual void unknown000();
    virtual void unknown008(int kind, const char* text);
};

struct ScriptMachine
{
    uint8_t unknown00[0x20];
    MessageOutput* output;
};

struct ScriptType
{
    uint8_t unknown00[0x80];
    ScriptMachine* machine;
};

// A counted pointer to a script object; empty here.
struct ObjectPointer
{
    ObjectPointer() : object(0) {}
    ~ObjectPointer();

    void* object;
};

struct ScriptObject
{
    ObjectPointer Scaleform_GFx_AS3_Instances_fl_media_Sound_id3Get_AS3_Obj_Media_All();

    uint8_t unknown00[0x28];
    ScriptType* type;
};

ObjectPointer ScriptObject::Scaleform_GFx_AS3_Instances_fl_media_Sound_id3Get_AS3_Obj_Media_All()
{
    ObjectPointer result;
    type->machine->output->unknown008(2, "The method Sound::id3Get() is not implemented\n");
    return result;
}
