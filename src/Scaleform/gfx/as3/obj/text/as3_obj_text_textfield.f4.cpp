// Functions of Scaleform/gfx/as3/obj/text/as3_obj_text_textfield in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "shared/Subject.h"
#include "shared/CheckResult.h"
#include "shared/ThunkInfo.h"

// @f4 0x1423a1f40  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_17 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void AddRefWeakRef();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void AddRefInternal();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::GetUndefined()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_17)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 17, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(obj.GetObject());
    UnboxArgV1<Value, Value&> def_ags;
    Value& a0 = def_ags.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_17)(result, a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_17

// @f4 0x1423a2370  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_TextFormat {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };
struct TypeInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value;

extern "C" {
    void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* self);
    extern const TypeInfo Scaleform_GFx_AS3_fl_text_TextFormatTI;
}

class Value {
private:
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    void* pObj;
    uint64_t Extra;

    Value() : Flags(0), Bonus(0) {}
    ~Value() {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    CheckResult Convert2Int32(long& result) const;
};

class VM {
public:
    uint64_t qState[21];
    uint8_t bException;

    bool IsException() const { return bException != 0; }
};

namespace Impl {
    void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

namespace Instances {
namespace fl_text {
    class TextFormat { uint64_t qFields; };
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class TextField : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_text::TextField::*TFMethod)(Value&, Instances::fl_text::TextFormat*, long, long);

extern "C" {
    extern TFMethod Scaleform_GFx_AS3_ThunkFunc3_Method_TextFormat;
}

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;

    UnboxResult(VM& v, Value& r) : vm(v), result(r) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    A1 a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxResult<R>(v, r), a1(0) {
        if (argc > 0) {
            Value tmp;
            Impl::CoerceInternal(v, Scaleform_GFx_AS3_fl_text_TextFormatTI, tmp, argv[0]);
            a1 = static_cast<A1>(tmp.pObj);
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    long a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxArgV1<R, A1>(v, r, argc, argv), a2(-1) {
        if (!v.IsException() && argc > 1) {
            argv[1].Convert2Int32(a2);
        }
    }
};

template <class R, class A1, class A2, class A3>
struct UnboxArgV3 : public UnboxArgV2<R, A1, A2> {
    long a3;

    UnboxArgV3(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxArgV2<R, A1, A2>(v, r, argc, argv), a3(-1) {
        if (!v.IsException() && argc > 2) {
            argv[2].Convert2Int32(a3);
        }
    }
};

template <class T, int N, class R, class A1, class A2, class A3>
struct ThunkFunc3 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423a2370
template <class T, int N, class R, class A1, class A2, class A3>
void ThunkFunc3<T, N, R, A1, A2, A3>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.pObj);
    UnboxArgV3<R, A1, A2, A3> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (pThis->*Scaleform_GFx_AS3_ThunkFunc3_Method_TextFormat)(args.result, args.a1, args.a2, args.a3);
    }
}

template void ThunkFunc3<Instances::fl_text::TextField, 83, const Value, Instances::fl_text::TextFormat*, long, long>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_TextFormat

// @f4 0x1423a2520  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_19 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,17,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value&>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423a1f40); the declarations below are named after that copy's types.

namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void AddRefWeakRef();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void AddRefInternal();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    void* GetObject() const { return value.VObj; }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::GetUndefined()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_19)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 17, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(obj.GetObject());
    UnboxArgV1<Value, Value&> def_ags;
    Value& a0 = def_ags.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_19)(result, a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_19

// @f4 0x1423a26d0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_3 {
// src: PC_PDB_2019 0x1423a26d0
// Scaleform AS3 thunk for TextField method 3 (one String argument, result written straight into the result value):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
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
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_text
{
class __multiple_inheritance TextField;
}
}

typedef void (Instances::fl_text::TextField::*TextFieldMethod)(Value& result, const ASString& a0);
extern TextFieldMethod Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_3;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 3, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_text::TextField* self = reinterpret_cast<Instances::fl_text::TextField*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_3)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_3

// @f4 0x1423a28d0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_21 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,17,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value&>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423a1f40); the declarations below are named after that copy's types.

namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void AddRefWeakRef();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void AddRefInternal();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    void* GetObject() const { return value.VObj; }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::GetUndefined()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_21)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 17, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(obj.GetObject());
    UnboxArgV1<Value, Value&> def_ags;
    Value& a0 = def_ags.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_21)(result, a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_21

// @f4 0x1423a2a70  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_5 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode EmptyStringNode;
};

struct VM {
    char field_00[0x10];
    struct StringManager* StringManagerRef;
    char field_18[0x90];
    unsigned char HandleException;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* pStringManager;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int flags;
    char field_04[0xc];
    void* link;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_5)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_5_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_5(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->StringManagerRef->pStringManager->EmptyStringNode);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->link == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->HandleException == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_5(base + Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_5_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_5

// @f4 0x1423a2de0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_23 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,17,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value&>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423a1f40); the declarations below are named after that copy's types.

namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void AddRefWeakRef();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void AddRefInternal();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    void* GetObject() const { return value.VObj; }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::GetUndefined()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_23)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 17, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(obj.GetObject());
    UnboxArgV1<Value, Value&> def_ags;
    Value& a0 = def_ags.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_23)(result, a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_23

// @f4 0x1423a3200  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_25 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void AddRefWeakRef();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void AddRefInternal();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    void* GetObject() const { return value.VObj; }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::GetUndefined()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_25)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 25, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(obj.GetObject());
    UnboxArgV1<Value, Value&> def_ags;
    Value& a0 = def_ags.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_25)(result, a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_25

// @f4 0x1423a3590  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_51_StyleSheet {
// Scaleform_GFx_AS3_ThunkFunc0_Func_51_StyleSheet: the script-side entry of a native method that returns an object: calls the method held in
// Scaleform_GFx_AS3_ThunkFunc0_Method_51_StyleSheet on the target object and, unless the call has raised an exception, stores the object it returned
// in the result. Objects are reference counted (the count is the low 22 bits at +0x20; a release that finds a
// count calls Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal after lowering it). Written after the Scaleform GFx source (private reference);
// every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

class CountedObject
{
public:
    void AddReference()
    {
        ++referenceCount;
        referenceCount &= 0x8FBFFFFF;
    }

    void Release()
    {
        if (referenceCount & 0x3FFFFF)
        {
            --referenceCount;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
        }
    }

    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();

    uint8_t unknown000[0x20];
    uint32_t referenceCount;
};

struct ObjectPointer
{
    ObjectPointer() : object(0) {}

    ObjectPointer(const ObjectPointer& other) : object(other.object)
    {
        if (object)
            object->AddReference();
    }

    ~ObjectPointer()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1))
            object->Release();
    }

    CountedObject* object;
};

struct Value
{
    void SetObject(const ObjectPointer& object)
    {
        ObjectPointer held(object);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(held.object);
    }

    void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(CountedObject* object);

    uint8_t unknown000[0x10];
    ScriptObject* object;
};

struct VM
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*Scaleform_GFx_AS3_ThunkFunc0_Method_51_StyleSheet)(ObjectPointer& result);

struct ObjectResult
{
    ObjectResult(VM& machine, Value& result) : machine(machine), result(result) {}

    VM& machine;
    Value& result;
    ObjectPointer value;
};

void Scaleform_GFx_AS3_ThunkFunc0_Func_51_StyleSheet(const CallInfo& info, VM& vm, const Value& obj, Value& result,
                   uint32_t count, const Value* arguments)
{
    ObjectResult args(vm, result);
    (obj.object->*Scaleform_GFx_AS3_ThunkFunc0_Method_51_StyleSheet)(args.value);
    if (!args.machine.exceptionPending)
        args.result.SetObject(args.value);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_51_StyleSheet

// @f4 0x1423a3640  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Font_3 {
// src: PC_PDB_2019 0x1423a3640
// Scaleform AS3 thunk for Font method 3 (one String argument, returns a Boolean):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer, and the returned value is boxed into the result value.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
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
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    struct VU
    {
        bool V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~0x1fu) | k; }
    void AssignUnsafe(bool v)
    {
        SetKind(1);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU value;
        Object* pObj;
    };
};

namespace Instances
{
namespace fl_text
{
class __multiple_inheritance Font;
}
}

typedef void (Instances::fl_text::Font::*FontMethod)(bool& result, const ASString& a0);
extern FontMethod Scaleform_GFx_AS3_ThunkFunc1_Method_Font_3;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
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
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(false) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::Font, 3, bool, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_text::Font* self = reinterpret_cast<Instances::fl_text::Font*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<bool, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Font_3)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Font_3

// @f4 0x1423a38b0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_27 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,17,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value&>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423a1f40); the declarations below are named after that copy's types.

namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void AddRefWeakRef();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void AddRefInternal();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    void* GetObject() const { return value.VObj; }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::GetUndefined()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_27)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 17, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(obj.GetObject());
    UnboxArgV1<Value, Value&> def_ags;
    Value& a0 = def_ags.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_27)(result, a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_27

// @f4 0x1423a39f0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_52_StyleSheet {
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
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class StyleSheet;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetSInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// StyleSheet's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_StyleSheetTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A StyleSheet argument: argv[0] coerced to a StyleSheet when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_text::StyleSheet*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_StyleSheetTI, value, argv[0]);
            a0 = static_cast<Instances::fl_text::StyleSheet*>(value.GetObject());
        }
    }

    Instances::fl_text::StyleSheet* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*Scaleform_GFx_AS3_ThunkFunc1_Method_52_StyleSheet)(Value& result, Instances::fl_text::StyleSheet* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 52, Value, Instances::fl_text::StyleSheet*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(obj.GetObject());
    UnboxArgV1<Value, Instances::fl_text::StyleSheet*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_52_StyleSheet)(args.result, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_52_StyleSheet

// @f4 0x1423a3cb0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_StyleSheet_Object {
namespace Scaleform {
namespace GFx {

struct ASStringManager;
class ASString;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t HashFlags;
    size_t Size;

    void ReleaseNode();

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

struct ASStringManager {
    uint64_t vftable;
    uint64_t pHeap;
    uint64_t StringSet;
    uint64_t pStringNodePages;
    uint64_t pFreeStringNodes;
    uint64_t pFreeTextBuffers;
    uint64_t pTextBufferPages;
    uint64_t pLog;
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;

    ASStringNode* GetEmptyStringNode() {
        return &EmptyStringNode;
    }

    ASStringNode* GetNullStringNode() {
        return &NullStringNode;
    }

    ASString CreateEmptyString();
};

class ASString {
public:
    ASString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ASString(const ASString& s) : pNode(s.pNode) {
        pNode->AddRef();
    }

    ~ASString() {
        pNode->Release();
    }

    void AssignNode(ASStringNode* pnode) {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    void SetNull() {
        AssignNode(pNode->pManager->GetNullStringNode());
    }

    ASStringNode* pNode;
};

inline ASString ASStringManager::CreateEmptyString() {
    return ASString(&EmptyStringNode);
}

namespace AS3 {

struct ThunkInfo {
    void* Method;
    const void** ArgType;
    const char* Name;
    const char* NamespaceName;
    uint64_t Flags;
    const void* DefArgValue;
};

class CheckResult {
public:
    explicit CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class StringManager {
public:
    void* vftable;
    ASStringNode* Builtins[64];
    ASStringManager* pStringManager;

    ASString CreateEmptyString() {
        ASString result = pStringManager->CreateEmptyString();
        return ASString(result);
    }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kNamespace = 15
    };

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* VObj;
    void* VObj2;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1f);
    }

    bool IsNull() const {
        KindType k = GetKind();
        return ((k >= kObject && k <= kNamespace) || k == kString) && VObj == 0;
    }

    void* GetObject() const {
        return VObj;
    }

    CheckResult Convert2String(ASString& result) const;
};

class VM {
public:
    void* vftable;
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    uint64_t OpStack0;
    uint64_t OpStack1;
    uint64_t OpStack2;
    uint64_t OpStack3;
    uint64_t RegisterFile0;
    uint64_t RegisterFile1;
    uint64_t RegisterFile2;
    uint64_t RegisterFile3;
    uint64_t RegisterFile4;
    uint64_t ScopeStack0;
    uint64_t ScopeStack1;
    uint64_t ScopeStack2;
    uint64_t ScopeStack3;
    bool HandleException;

    StringManager& GetStringManager() {
        return StringManagerRef;
    }

    bool IsException() const {
        return HandleException;
    }
};

template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}
    T* pObject;
};

namespace Instances {
namespace fl {
class Object {
public:
    uint64_t unk00;
};
}
namespace fl_text {
class StyleSheetBase {
public:
    uint64_t unk00;
};
class StyleSheet : public fl::Object, public StyleSheetBase {
public:
    uint64_t unk10;
};
}
}

template <class R, class A1>
struct UnboxArgV1 {
    VM& Vm;
    Value& Result;
    R Res;
    ASString Arg1;

    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const ASString& defArg1)
        : Vm(vm), Result(result), Res(), Arg1(defArg1) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                Arg1.SetNull();
            } else {
                argv[0].Convert2String(Arg1);
            }
        }
    }

    ~UnboxArgV1();
};

template <class T, int N, class R, class A1>
struct ThunkFunc1 {
    typedef void (T::*TMethod)(R&, A1);

    static void Func(
        const ThunkInfo&,
        VM& vm,
        const Value& obj,
        Value& result,
        unsigned int argc,
        const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

typedef void (Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::*StyleSheetMethod)(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>&,
    const Scaleform::GFx::ASString&);

extern StyleSheetMethod Scaleform_GFx_AS3_ThunkFunc1_Method_StyleSheet_Object;

// src: PC_PDB_2019 0x1423a3cb0
template <>
void Scaleform::GFx::AS3::ThunkFunc1<
    Scaleform::GFx::AS3::Instances::fl_text::StyleSheet,
    2,
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>,
    const Scaleform::GFx::ASString&>::Func(
    const Scaleform::GFx::AS3::ThunkInfo&,
    Scaleform::GFx::AS3::VM& vm,
    const Scaleform::GFx::AS3::Value& obj,
    Scaleform::GFx::AS3::Value& result,
    unsigned int argc,
    const Scaleform::GFx::AS3::Value* argv) {
    Instances::fl_text::StyleSheet* pThis = static_cast<Instances::fl_text::StyleSheet*>(obj.GetObject());
    ASString def = vm.GetStringManager().CreateEmptyString();
    UnboxArgV1<SPtr<Instances::fl::Object>, const ASString&> args(
        vm,
        result,
        argc,
        argv,
        def);
    if (!vm.IsException()) {
        (pThis->*Scaleform_GFx_AS3_ThunkFunc1_Method_StyleSheet_Object)(args.Res, args.Arg1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_StyleSheet_Object

// @f4 0x1423a3dc0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_29_Array {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_ArrayTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_29_Array)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_29_Array_at_8;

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
void Scaleform_GFx_AS3_ThunkFunc1_Func_29_Array(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_ArrayTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_29_Array(Scaleform_GFx_AS3_ThunkFunc1_Method_29_Array_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_29_Array

// @f4 0x1423a3e70  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_54 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode EmptyStringNode;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int Flags;
    char field_04[0xc];
    void* link;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_54)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_54_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_54(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->holder->EmptyStringNode);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->Flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->link == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_54(base + Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_54_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_54

// @f4 0x1423a3fe0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_StyleSheet_3 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* pStringManager;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int Flags;
    char field_04[0xc];
    void* value_VNumber;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_StyleSheet_3)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_StyleSheet_3_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_StyleSheet(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->pStringManager->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->Flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->value_VNumber == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_StyleSheet_3(base + Scaleform_GFx_AS3_ThunkFunc1_Method_StyleSheet_3_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_StyleSheet_3

// @f4 0x1423a4330  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_StyleSheet {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    uint64_t qData0;
    ASStringManager* pManager;
    uint64_t qData2;
    uint32_t RefCount;
    uint32_t Reserved;
    uint64_t qData4;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
};

struct ASStringManager {
    uint64_t qFields[8];
    ASStringNode EmptyNode;
    ASStringNode NullNode;
};

namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value;

extern "C" {
    void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* self);
}

struct ValueUnion {
    void* VObj;
    uint64_t Extra;
};

class Value {
private:
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    ValueUnion value;

    void AddRefInternal() const;
    static const Value& GetUndefined();
    CheckResult Convert2String(ASString& result) const;

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        uint32_t f = other.Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }

    ~Value() {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    bool IsNull() const {
        uint32_t k = Flags & 0x1fu;
        return ((k - 12u) <= 3u || k == 10u) && value.VObj == 0;
    }
};

class VM {
public:
    uint64_t qHeader[2];
    struct StringMgrHolder {
        uint64_t qFields[65];
        ASStringManager* pStringManager;
    }* pHolder;
    uint64_t qState[18];
    uint8_t bException;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Instances {
namespace fl_text {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class StyleSheet : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_text::StyleSheet::*SSMethod)(Value&, const ASString&, const Value&);

extern "C" {
    extern SSMethod Scaleform_GFx_AS3_ThunkFunc2_Method_StyleSheet;
}

struct DefArgs2 {
    ASString a1;
    Value a2;

    DefArgs2(const ASString& s1, const Value& s2) : a1(s1), a2(s2) {}
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;

    UnboxResult(VM& v, Value& r) : vm(v), result(r) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    ASString a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const ASString& def1)
        : UnboxResult<R>(v, r), a1(def1) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                a1.AssignNode(&a1.pNode->pManager->NullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    const Value& a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2& def)
        : UnboxArgV1<R, A1>(v, r, argc, argv, def.a1), a2(argc > 1 ? argv[1] : def.a2) {}
};

template <class T, int N, class R, class A1, class A2>
struct ThunkFunc2 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423a4330
template <class T, int N, class R, class A1, class A2>
void ThunkFunc2<T, N, R, A1, A2>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.value.VObj);
    VM::StringMgrHolder* holder = vm.pHolder;
    DefArgs2 def_ags(ASString(&holder->pStringManager->EmptyNode), Value(Value::GetUndefined()));
    UnboxArgV2<R, A1, A2> args(vm, result, argc, argv, def_ags);
    if (!vm.IsException()) {
        (pThis->*Scaleform_GFx_AS3_ThunkFunc2_Method_StyleSheet)(args.result, args.a1, args.a2);
    }
}

template void ThunkFunc2<Instances::fl_text::StyleSheet, 4, const Value, const ASString&, const Value&>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_StyleSheet

// @f4 0x1423a4520  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_31 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int Flags;
    char field_04[0xc];
    void* link;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_31)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_31_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_31(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->holder->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->Flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->link == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_31(base + Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_31_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_31

// @f4 0x1423a4700  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_StyleSheet_TextFormat {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

template <int Stat>
class RefCountBaseGC {
private:
    void ReleaseInternal() const;

public:
    uint64_t qHeader[4];
    mutable uint32_t RefCount;
    uint32_t Reserved;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffu;
    }
    void Release() const {
        uint32_t c = RefCount;
        if ((c & 0x3fffffu) != 0u) {
            RefCount = c - 1u;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1u) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1u);
            } else {
                pObject->Release();
            }
        }
    }
};

class Value;

extern "C" {
    void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* self);
}

struct ValueUnion {
    void* VObj;
    uint64_t Extra;
};

class Value {
private:
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    ValueUnion value;

    void AddRefInternal() const;
    static const Value& GetUndefined();
    void AssignUnsafe(Object* v);

    template <class T>
    void AssignUnsafeSPtr(const SPtr<T>& v) {
        SPtr<T> tmp(v);
        AssignUnsafe(tmp.pObject);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        uint32_t f = other.Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }

    ~Value() {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

class VM {
public:
    uint64_t qState[21];
    uint8_t bException;

    bool IsException() const { return bException != 0; }
};

namespace Instances {
namespace fl_text {
    class TextFormat : public Object {};
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class StyleSheet : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_text::StyleSheet::*SSMethod)(SPtr<Instances::fl_text::TextFormat>&, const Value&);

extern "C" {
    extern SSMethod Scaleform_GFx_AS3_ThunkFunc1_Method_StyleSheet_TextFormat;
}

struct DefArgs1 {
    Value a1;
    DefArgs1(Value v1) : a1(v1) {}
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    R res;

    UnboxResult(VM& v, Value& r) : vm(v), result(r), res() {}
    ~UnboxResult() {
        if (!vm.IsException()) {
            result.AssignUnsafeSPtr(res);
        }
    }
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    const Value& a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1& def)
        : UnboxResult<R>(v, r), a1(argc > 0 ? argv[0] : def.a1) {}
};

template <class T, int N, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423a4700
template <class T, int N, class R, class A1>
void ThunkFunc1<T, N, R, A1>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.value.VObj);
    DefArgs1 def_ags(Value::GetUndefined());
    UnboxArgV1<R, A1> args(vm, result, argc, argv, def_ags);
    if (!vm.IsException()) {
        (pThis->*Scaleform_GFx_AS3_ThunkFunc1_Method_StyleSheet_TextFormat)(args.res, args.a1);
    }
}

template void ThunkFunc1<Instances::fl_text::StyleSheet, 5, SPtr<Instances::fl_text::TextFormat>, const Value&>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_StyleSheet_TextFormat

// @f4 0x1423a4a50  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_33 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void AddRefWeakRef();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void AddRefInternal();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    void* GetObject() const { return value.VObj; }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::GetUndefined()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_33)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 33, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(obj.GetObject());
    UnboxArgV1<Value, Value&> def_ags;
    Value& a0 = def_ags.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_33)(result, a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_33

// @f4 0x1423a4d60  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_35 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* pStringManager;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int Flags;
    char field_04[0xc];
    void* value_VNumber;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_35)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_35_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_35(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->pStringManager->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->Flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->value_VNumber == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_35(base + Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_35_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_35

// @f4 0x1423a4f80  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_20_TextFormat {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_text_TextFormatTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_20_TextFormat)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_20_TextFormat_at_8;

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
void Scaleform_GFx_AS3_ThunkFunc1_Func_20_TextFormat(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_text_TextFormatTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_20_TextFormat(Scaleform_GFx_AS3_ThunkFunc1_Method_20_TextFormat_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_20_TextFormat

// @f4 0x1423a5030  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_62 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* pStringManager;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int Flags;
    char field_04[0xc];
    void* link;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_62)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_62_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_62(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->pStringManager->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->Flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->link == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_62(base + Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_62_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_62

// @f4 0x1423a5510  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Font_Class {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_ClassTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Font_Class)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Font_Class_at_8;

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
void Scaleform_GFx_AS3_ThunkFunc1_Func_Font(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_ClassTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Font_Class(Scaleform_GFx_AS3_ThunkFunc1_Method_Font_Class_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Font_Class

// @f4 0x1423a59a0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_1 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int flags;
    char field_04[0xc];
    void* link;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_1)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_1_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_text_TextFormat(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->holder->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->link == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_1(base + Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_1_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_1

// @f4 0x1423a5aa0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_67 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int flags;
    char field_04[0xc];
    void* link;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_67)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_67_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_67(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->holder->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->link == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_67(base + Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_67_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_67

// @f4 0x1423a5cb0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_26 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int flags;
    char field_04[0xc];
    void* link;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_26)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_26_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_26(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->holder->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->link == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_26(base + Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_26_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_26

// @f4 0x1423a5f40  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_3 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,17,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value&>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423a1f40); the declarations below are named after that copy's types.

namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void AddRefWeakRef();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void AddRefInternal();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    void* GetObject() const { return value.VObj; }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::GetUndefined()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_3)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 17, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(obj.GetObject());
    UnboxArgV1<Value, Value&> def_ags;
    Value& a0 = def_ags.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_3)(result, a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_3

// @f4 0x1423a6080  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextField_69 {
// src: PC_PDB_2019 0x1423a6080
// Scaleform AS3 thunk for TextField method 69 (Number and Number arguments, returns a int): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
namespace Instances
{
namespace fl_text
{
class __multiple_inheritance TextField;
}
}

typedef void (Instances::fl_text::TextField::*TextFieldMethod)(long& result, double a0, double a1);
extern TextFieldMethod Scaleform_GFx_AS3_ThunkFunc2_Method_TextField_69;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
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

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Number(double& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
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
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(0) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Number(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_text::TextField, 69, long, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_text::TextField* self = reinterpret_cast<Instances::fl_text::TextField*>(obj.GetObject());
    UnboxArgV2<long, double, double> args(
        vm, result, argc, argv,
        DefArgs2<double, double>(NumberUtil::POSITIVE_INFINITY(), NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_TextField_69)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextField_69

// @f4 0x1423a61b0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_28 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int flags;
    char field_04[0xc];
    void* link;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_28)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_28_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_28(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->holder->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->link == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_28(base + Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_28_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_28

// @f4 0x1423a63d0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_70_long {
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
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}

        int32_t VInt;
        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetSInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            argv[0].Convert2Int32(a0);
        }
    }

    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*Scaleform_GFx_AS3_ThunkFunc1_Method_70_long)(long& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 70, long, long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(obj.GetObject());
    UnboxArgV1<long, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_70_long)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_70_long

// @f4 0x1423a6500  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_5 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void AddRefWeakRef();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void AddRefInternal();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::GetUndefined()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_5)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 5, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(obj.GetObject());
    UnboxArgV1<Value, Value&> def_ags;
    Value& a0 = def_ags.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_5)(result, a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_5

// @f4 0x1423a6720  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_71 {
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void* node);
extern "C" void Scaleform_GFx_AS3_Value_Convert2String_ASString(const void* val, void* outRes, void* outStr);
extern "C" void Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_display_DisplayObject(void* args);
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_71)(void* obj, void* res, void* a1);
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_71_at_8;

struct ASStringNode {
    uint64_t f00;
    uint8_t* pMgr;
    uint64_t f10;
    uint32_t RefCount;
    void AddRef() {
        if (++RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }
    void Release() {
        if (--RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString {
    ASStringNode* pNode;
    ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
};

struct StringMgr {
    uint64_t f00[8];
    ASStringNode EmptyStringNode;
};

struct FlashUI {
    uint64_t f00[65];
    StringMgr* pStringMgr;
};

struct LocalVM {
    uint64_t f00[2];
    FlashUI* pUI;
    uint64_t f18[18];
    uint8_t ExceptionThrown;
};

struct Value {
    uint32_t Flags;
    uint32_t f04;
    uint64_t f08;
    uint8_t* pObj;
};

struct CallArgs {
    LocalVM* pVM;
    void* pResult;
    void* resObj;
    ASStringNode* arg1;
};

struct ThunkInfo {
    static void Func(const void*, LocalVM& vm, const Value& _this, void* result, uint32_t argc, const Value* argv);
};

void ThunkInfo::Func(const void*, LocalVM& vm, const Value& _this, void* result, uint32_t argc, const Value* argv) {
    uint8_t* obj = _this.pObj;
    ASString emptyStr(&vm.pUI->pStringMgr->EmptyStringNode);
    CallArgs args;
    args.pVM = &vm;
    args.pResult = result;
    args.resObj = 0;
    args.arg1 = emptyStr.pNode;
    ++emptyStr.pNode->RefCount;
    if (argc > 0) {
        uint32_t kind = argv->Flags & 0x1fu;
        if (((kind - 12u) <= 3u || kind == 10u) && argv->pObj == 0) {
            ASStringNode* nullNode = reinterpret_cast<ASStringNode*>(args.arg1->pMgr + 0x68);
            ++nullNode->RefCount;
            args.arg1->Release();
            args.arg1 = nullNode;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.arg1);
        }
    }
    if (!vm.ExceptionThrown) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_71(obj + Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_71_at_8, &args.resObj, &args.arg1);
    }
    Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_display_DisplayObject(&args);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_71

// @f4 0x1423a69c0  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_TextSnapshot_1 {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    uint64_t qData0;
    ASStringManager* pManager;
    uint64_t qData2;
    uint32_t RefCount;
    uint32_t Reserved;
    uint64_t qData4;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
};

struct ASStringManager {
    uint64_t qFields[8];
    ASStringNode EmptyNode;
    ASStringNode NullNode;
};

namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

struct ValueUnion {
    union {
        long VInt;
        void* VObj;
    };
    uint64_t Extra;
};

class Value {
public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t qFields;
    ValueUnion value;

    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2String(ASString& result) const;
    bool Convert2Boolean() const;

    bool IsNull() const {
        uint32_t k = Flags & 0x1fu;
        return ((k - 12u) <= 3u || k == 10u) && value.VObj == 0;
    }

    void AssignUnsafe(long v) {
        Flags = (Flags & 0xffffffe2u) | 2u;
        ValueUnion vu;
        vu.VInt = v;
        value = vu;
    }
};

class VM {
public:
    uint64_t qHeader[2];
    struct StringMgrHolder {
        uint64_t qFields[65];
        ASStringManager* pStringManager;
    }* pHolder;
    uint64_t qState[18];
    uint8_t bException;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Instances {
namespace fl_text {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class TextSnapshot : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_text::TextSnapshot::*TFMethod)(long&, long, const ASString&, bool);

extern "C" {
    extern TFMethod Scaleform_GFx_AS3_ThunkFunc3_Method_TextSnapshot_1;
}

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    long res;

    UnboxResult(VM& v, Value& r) : vm(v), result(r), res(0) {}
    ~UnboxResult() {
        if (!vm.IsException()) {
            result.AssignUnsafe(res);
        }
    }
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    long a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxResult<R>(v, r), a1(0) {
        if (argc > 0) {
            argv[0].Convert2Int32(a1);
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    ASString a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const ASString& def2)
        : UnboxArgV1<R, A1>(v, r, argc, argv), a2(def2) {
        if (!v.IsException() && argc > 1) {
            if (argv[1].IsNull()) {
                a2.AssignNode(&a2.pNode->pManager->NullNode);
            } else {
                argv[1].Convert2String(a2);
            }
        }
    }
};

template <class R, class A1, class A2, class A3>
struct UnboxArgV3 : public UnboxArgV2<R, A1, A2> {
    bool a3;

    UnboxArgV3(VM& v, Value& r, unsigned int argc, const Value* argv, const ASString& def2)
        : UnboxArgV2<R, A1, A2>(v, r, argc, argv, def2), a3(false) {
        if (!v.IsException() && argc > 2) {
            a3 = argv[2].Convert2Boolean();
        }
    }
};

template <class T, int N, class R, class A1, class A2, class A3>
struct ThunkFunc3 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

struct DefArgs3 {
    ASString a2;
    DefArgs3(ASString s2) : a2(s2) {}
};

// src: PC_PDB_2019 0x1423a69c0
template <class T, int N, class R, class A1, class A2, class A3>
void ThunkFunc3<T, N, R, A1, A2, A3>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.value.VObj);
    DefArgs3 def(ASString(&vm.GetStringManager().EmptyNode));
    UnboxArgV3<R, A1, A2, A3> args(vm, result, argc, argv, def.a2);
    if (!vm.IsException()) {
        (pThis->*Scaleform_GFx_AS3_ThunkFunc3_Method_TextSnapshot_1)(args.res, args.a1, args.a2, args.a3);
    }
}

template void ThunkFunc3<Instances::fl_text::TextSnapshot, 1, long, long, const ASString&, bool>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_TextSnapshot_1

// @f4 0x1423a6b60  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextField_72 {
// src: PC_PDB_2019 0x1423a6b60
// Scaleform AS3 thunk for TextField method 72 (Number and Number arguments, returns a int): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
namespace Instances
{
namespace fl_text
{
class __multiple_inheritance TextField;
}
}

typedef void (Instances::fl_text::TextField::*TextFieldMethod)(long& result, double a0, double a1);
extern TextFieldMethod Scaleform_GFx_AS3_ThunkFunc2_Method_TextField_72;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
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

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Number(double& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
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
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(0) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Number(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_text::TextField, 72, long, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_text::TextField* self = reinterpret_cast<Instances::fl_text::TextField*>(obj.GetObject());
    UnboxArgV2<long, double, double> args(
        vm, result, argc, argv,
        DefArgs2<double, double>(NumberUtil::POSITIVE_INFINITY(), NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_TextField_72)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextField_72

// @f4 0x1423a6c90  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_7 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void AddRefWeakRef();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void AddRefInternal();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::GetUndefined()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_7)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 7, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(obj.GetObject());
    UnboxArgV1<Value, Value&> def_ags;
    Value& a0 = def_ags.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_7)(result, a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_7

// @f4 0x1423a6e40  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextSnapshot_2 {
// src: PC_PDB_2019 0x1423a6e40
// Scaleform AS3 thunk for TextSnapshot method 2 (int and int arguments, returns a Boolean): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_text
{
class __multiple_inheritance TextSnapshot;
}
}

typedef void (Instances::fl_text::TextSnapshot::*TextSnapshotMethod)(bool& result, long a0, long a1);
extern TextSnapshotMethod Scaleform_GFx_AS3_ThunkFunc2_Method_TextSnapshot_2;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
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
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(false) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_text::TextSnapshot, 2, bool, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_text::TextSnapshot* self = reinterpret_cast<Instances::fl_text::TextSnapshot*>(obj.GetObject());
    UnboxArgV2<bool, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_TextSnapshot_2)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextSnapshot_2

// @f4 0x1423a6f40  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_73_long {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextField,70,long,long>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423a63d0); the declarations below are named after that copy's types.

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
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}

        int32_t VInt;
        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetSInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            argv[0].Convert2Int32(a0);
        }
    }

    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*Scaleform_GFx_AS3_ThunkFunc1_Method_73_long)(long& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 70, long, long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(obj.GetObject());
    UnboxArgV1<long, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_73_long)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_73_long

// @f4 0x1423a7380  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextSnapshot_3 {
struct Counted
{
    char pad00[0x18];
    int32_t count;      // 0x18
};

struct StringManager
{
    char pad00[0x208];
    char* storage;      // 0x208
};

struct VM
{
    char pad00[0x10];
    StringManager* inner;     // 0x10
    char pad18[0x90];
    uint8_t skip;               // 0xa8
};

struct Value
{
    char pad00[0x10];
    char* base;                 // 0x10
};

struct Guard;

void Scaleform_GFx_ASStringNode_ReleaseNode(Counted* obj) throw();
bool Scaleform_GFx_AS3_Value_Convert2Boolean(void* arg) throw();
void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* arg, Counted** guard) throw();

extern int32_t Scaleform_GFx_AS3_ThunkFunc1_Method_TextSnapshot_3_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_TextSnapshot_3)(char* where, Counted** guard, bool flag) throw();

struct Scope
{
    VM* ctx;
    void* arg;
    Counted* obj;
    bool flag;

    Scope(VM* c, void* a) throw() : ctx(c), arg(a)
    {
        obj = (Counted*)(ctx->inner->storage + 0x40);
        ++obj->count;
    }
    ~Scope() throw()
    {
        if (!ctx->skip)
            Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(arg, &obj);
        Counted* p = obj;
        if (--p->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(p);
    }
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_TextSnapshot_3(void* unused, VM* vm, Value* target, void* result, uint32_t argc, void* argv)
{
    char* where = target->base;
    Scope args(vm, result);
    bool flag = false;
    args.flag = flag;
    if (argc > 0)
    {
        flag = Scaleform_GFx_AS3_Value_Convert2Boolean(argv);
        args.flag = flag;
    }
    if (!vm->skip)
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextSnapshot_3(where + Scaleform_GFx_AS3_ThunkFunc1_Method_TextSnapshot_3_at_8, &args.obj, flag);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextSnapshot_3

// @f4 0x1423a7430  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_74_long {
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
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}

        int32_t VInt;
        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetSInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            argv[0].Convert2Int32(a0);
        }
    }

    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*Scaleform_GFx_AS3_ThunkFunc1_Method_74_long)(long& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 74, long, long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(obj.GetObject());
    UnboxArgV1<long, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_74_long)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_74_long

// @f4 0x1423a74f0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_9 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void AddRefWeakRef();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void AddRefInternal();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::GetUndefined()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_9)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 9, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(obj.GetObject());
    UnboxArgV1<Value, Value&> def_ags;
    Value& a0 = def_ags.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_9)(result, a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_9

// @f4 0x1423a7880  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_TextSnapshot_4 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t qData0;
    uint64_t qData1;
    uint64_t qData2;
    uint32_t RefCount;

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        ++pNode->RefCount;
    }
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
};

struct ASStringManager {
    uint64_t qFields[8];
    ASStringNode EmptyNode;

    ASString CreateEmptyString() {
        return ASString(&EmptyNode);
    }
};

namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value {
public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t qFields;
    void* pObj;
    uint64_t qExtra;

    CheckResult Convert2Int32(long& result) const;
    bool Convert2Boolean() const;
    void AssignUnsafe(const ASString& v);
};

class VM {
public:
    uint64_t qHeader[2];
    struct StringMgrHolder {
        uint64_t qFields[65];
        ASStringManager* pStringManager;
    }* pHolder;
    uint64_t qState[18];
    uint8_t bException;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Instances {
namespace fl_text {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class TextSnapshot : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_text::TextSnapshot::*TS3Method)(ASString&, long, long, bool);

extern "C" {
    extern TS3Method Scaleform_GFx_AS3_ThunkFunc3_Method_TextSnapshot_4;
}

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    ASString res;

    UnboxResult(VM& v, Value& r) : vm(v), result(r), res(vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxResult() {
        if (!vm.IsException()) {
            result.AssignUnsafe(res);
        }
    }
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    long a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxResult<R>(v, r), a1(0) {
        if (argc > 0) {
            argv[0].Convert2Int32(a1);
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    long a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxArgV1<R, A1>(v, r, argc, argv), a2(0) {
        if (!v.IsException() && argc > 1) {
            argv[1].Convert2Int32(a2);
        }
    }
};

template <class R, class A1, class A2, class A3>
struct UnboxArgV3 : public UnboxArgV2<R, A1, A2> {
    bool a3;

    UnboxArgV3(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxArgV2<R, A1, A2>(v, r, argc, argv), a3(false) {
        if (!v.IsException() && argc > 2) {
            a3 = argv[2].Convert2Boolean();
        }
    }
};

template <class T, int N, class R, class A1, class A2, class A3>
struct ThunkFunc3 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423a7880
template <class T, int N, class R, class A1, class A2, class A3>
void ThunkFunc3<T, N, R, A1, A2, A3>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.pObj);
    UnboxArgV3<R, A1, A2, A3> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (pThis->*Scaleform_GFx_AS3_ThunkFunc3_Method_TextSnapshot_4)(args.res, args.a1, args.a2, args.a3);
    }
}

template void ThunkFunc3<Instances::fl_text::TextSnapshot, 4, ASString, long, long, bool>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_TextSnapshot_4

// @f4 0x1423a7b80  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_76_long {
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
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}

        int32_t VInt;
        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetSInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            argv[0].Convert2Int32(a0);
        }
    }

    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*Scaleform_GFx_AS3_ThunkFunc1_Method_76_long)(long& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 76, long, long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(obj.GetObject());
    UnboxArgV1<long, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_76_long)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_76_long

// @f4 0x1423a7c40  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextSnapshot_5 {
class ASObject
{
public:
    uint8_t unk00[0x20];
    uint32_t refCount;  // 20

    void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();

    void AddRef()
    {
        ++refCount;
        refCount &= 0x8fbfffff;
    }
    void Release()
    {
        if ((refCount & 0x3fffff) != 0) {
            --refCount;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal();
        }
    }
};

template <class T>
class SPtr
{
public:
    T* object;

    SPtr() : object(0) {}
    SPtr(const SPtr& other) : object(other.object)
    {
        if (object)
            object->AddRef();
    }
    ~SPtr()
    {
        if (object) {
            if ((reinterpret_cast<uintptr_t>(object) & 1) == 0)
                object->Release();
        }
    }
};


class InstanceBase0
{
public:
    void* unk00;
};

class InstanceBase1
{
public:
    void* unk00;
};

class TextSnapshot : public InstanceBase0, public InstanceBase1
{
};

class Value
{
public:
    uint32_t flags;      // 00
    uint32_t unk04;      // 04
    void* bonus;         // 08
    TextSnapshot* object;    // 10
    void* unk18;         // 18

    CheckResult Convert2Int32(uint32_t& out) const;
    void AssignUnsafe(ASObject* value);

    void Pick(const SPtr<ASObject>& value) { SPtr<ASObject> held(value); AssignUnsafe(held.object); }
};

class VM
{
public:
    uint8_t unk00[0xa8];
    bool exceptionPending;  // A8

    bool IsException() const { return exceptionPending; }
};


extern void (TextSnapshot::*Scaleform_GFx_AS3_ThunkFunc2_Method_TextSnapshot_5)(SPtr<ASObject>& result, uint32_t first, uint32_t second);

struct ThunkArgs0
{
    VM& vm;
    Value& result;
    SPtr<ASObject> r;

    ThunkArgs0(VM& machine, Value& out) : vm(machine), result(out) {}
    ~ThunkArgs0()
    {
        if (!vm.IsException())
            result.Pick(r);
    }
};

struct ThunkArgs1 : ThunkArgs0
{
    uint32_t a0;

    ThunkArgs1(VM& machine, Value& out, unsigned argc, const Value* argv) : ThunkArgs0(machine, out), a0(0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }
};

struct ThunkArgs2 : ThunkArgs1
{
    uint32_t a1;

    ThunkArgs2(VM& machine, Value& out, unsigned argc, const Value* argv) : ThunkArgs1(machine, out, argc, argv), a1(0)
    {
        if (!machine.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_TextSnapshot(const ThunkInfo& info, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    TextSnapshot* object = obj.object;
    ThunkArgs2 args(vm, result, argc, argv);
    if (!vm.IsException())
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_TextSnapshot_5)(args.r, args.a0, args.a1);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextSnapshot_5

// @f4 0x1423a7d80  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_11 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int flags;
    char field_04[0xc];
    void* link;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_11)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_11_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_11(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->holder->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->link == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_11(base + Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_11_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_11

// @f4 0x1423a7ef0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_77_long {
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_77_long)(void* self, void* out, long a0);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_77_long_at_8;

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
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

namespace AS3 {

struct BuiltinStrings
{
    char pad[0x40];
    ASStringNode node;
};

struct StringManager
{
    char pad[0x208];
    BuiltinStrings* builtins;
};

struct ThunkInfo
{
    char data[0x30];
};

class CheckResult { public: bool b; };

class Value
{
public:
    void AssignUnsafe(const ASString& s) throw();
    CheckResult Convert2Int32(long& v) const throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

class VM
{
public:
    char pad0[0x10];
    StringManager* StringManagerRef;
    char pad[0xa8 - 0x18];
    bool HandleException;
};

namespace Instances { namespace fl_text { class TextField; } }

template <class Obj, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct UnboxArgV1_ASString_long
{
    UnboxArgV1_ASString_long(VM& v, Value& res, unsigned argc, const Value* argv) throw()
        : vm(&v), result(&res), r(&vm->StringManagerRef->builtins->node), a0(0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }
    VM* vm;
    Value* result;
    ASString r;
    long a0;
};

// src: PC_PDB_2019 0x1423a7ef0
template <>
void ThunkFunc1<Instances::fl_text::TextField, 77, ASString, long>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.object;
    UnboxArgV1_ASString_long args(vm, result, argc, argv);
    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc1_Method_77_long((char*)self + Scaleform_GFx_AS3_ThunkFunc1_Method_77_long_at_8, &args.r, args.a0);
    if (!args.vm->HandleException)
        args.result->AssignUnsafe(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_77_long

// @f4 0x1423a7fa0  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_TextSnapshot_6 {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {
    double POSITIVE_INFINITY();
}

namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

struct ValueUnion {
    union {
        double VNumber;
        void* VObj;
    };
    double Extra;
};

class Value {
public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t qFields;
    ValueUnion value;

    CheckResult Convert2Number(double& result) const;

    void AssignUnsafe(double v) {
        ValueUnion vu;
        vu.VNumber = v;
        Flags = (Flags & 0xffffffe4u) | 4u;
        value = vu;
    }
};

class VM {
public:
    uint64_t qState[21];
    uint8_t bException;

    bool IsException() const { return bException != 0; }
};

namespace Instances {
namespace fl_text {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class TextSnapshot : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_text::TextSnapshot::*TSMethod)(double&, double, double, double);

extern "C" {
    extern TSMethod Scaleform_GFx_AS3_ThunkFunc3_Method_TextSnapshot_6;
}

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    double res;

    UnboxResult(VM& v, Value& r) : vm(v), result(r), res(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxResult() {
        if (!vm.IsException()) {
            result.AssignUnsafe(res);
        }
    }
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    double a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, double def1)
        : UnboxResult<R>(v, r), a1(def1) {
        if (argc > 0) {
            argv[0].Convert2Number(a1);
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    double a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, double def1, double def2)
        : UnboxArgV1<R, A1>(v, r, argc, argv, def1), a2(def2) {
        if (!v.IsException() && argc > 1) {
            argv[1].Convert2Number(a2);
        }
    }
};

template <class R, class A1, class A2, class A3>
struct UnboxArgV3 : public UnboxArgV2<R, A1, A2> {
    double a3;

    UnboxArgV3(VM& v, Value& r, unsigned int argc, const Value* argv, double def1, double def2)
        : UnboxArgV2<R, A1, A2>(v, r, argc, argv, def1, def2), a3(0.0) {
        if (!v.IsException() && argc > 2) {
            argv[2].Convert2Number(a3);
        }
    }
};

template <class T, int N, class R, class A1, class A2, class A3>
struct ThunkFunc3 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423a7fa0
template <class T, int N, class R, class A1, class A2, class A3>
void ThunkFunc3<T, N, R, A1, A2, A3>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.value.VObj);
    UnboxArgV3<R, A1, A2, A3> args(vm, result, argc, argv, NumberUtil::POSITIVE_INFINITY(), NumberUtil::POSITIVE_INFINITY());
    if (!vm.IsException()) {
        (pThis->*Scaleform_GFx_AS3_ThunkFunc3_Method_TextSnapshot_6)(args.res, args.a1, args.a2, args.a3);
    }
}

template void ThunkFunc3<Instances::fl_text::TextSnapshot, 6, double, double, double, double>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_TextSnapshot_6

// @f4 0x1423a8180  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_78_long {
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
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}

        int32_t VInt;
        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetSInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            argv[0].Convert2Int32(a0);
        }
    }

    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*Scaleform_GFx_AS3_ThunkFunc1_Method_78_long)(long& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 78, long, long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(obj.GetObject());
    UnboxArgV1<long, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_78_long)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_78_long

// @f4 0x1423a82c0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_13 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void AddRefWeakRef();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void AddRefInternal();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::GetUndefined()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_13)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 13, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(obj.GetObject());
    UnboxArgV1<Value, Value&> def_ags;
    Value& a0 = def_ags.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_13)(result, a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_13

// @f4 0x1423a8720  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_80 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int flags;
    char field_04[0xc];
    void* link;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_80)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_80_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_80(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->holder->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->link == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_80(base + Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_80_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_80

// @f4 0x1423a8820  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_15 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,17,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value&>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423a1f40); the declarations below are named after that copy's types.

namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& GetUndefined();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            AddRefWeakRef();
        } else {
            AddRefInternal();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void AddRefWeakRef();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void AddRefInternal();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void ReleaseInternal();

    void* GetObject() const { return value.VObj; }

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

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::GetUndefined()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_15)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 17, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(obj.GetObject());
    UnboxArgV1<Value, Value&> def_ags;
    Value& a0 = def_ags.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFormat_15)(result, a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFormat_15

// @f4 0x1423a8a40  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_40 {
struct Parent;

struct ASStringNode {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    ASStringNode counted;
};

struct ASStringManager {
    char field_00[0x40];
    ASStringNode counted;
};

struct VM {
    char field_00[0x10];
    struct StringManager* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct StringManager {
    char field_00[0x208];
    ASStringManager* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Value {
    unsigned int flags;
    char field_04[0xc];
    void* link;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);
void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value* item, unsigned int* count, ASStringNode** target);

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_40)(char* base, void* data, ASStringNode** target);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_40_at_8;

inline void Release(ASStringNode* object)
{
    if (--object->count == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}

struct Ref {
    ASStringNode* object;
    Ref(ASStringNode* value) : object(value)
    {
        if (++object->count == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    VM* source;
    void* data;
    ASStringNode* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_40(void* unused, VM* vm, Target* obj, void* result, unsigned int argc, Value* argv)
{
    char* base = obj->base;
    Ref guard(&vm->inner->holder->counted);
    Frame args = { vm, result, guard.object };
    ++args.counted->count;
    if (argc > 0) {
        unsigned int kind = argv->flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && argv->link == 0) {
            ASStringNode* replacement = &args.counted->parent->counted;
            ++replacement->count;
            Release(args.counted);
            args.counted = replacement;
        } else {
            Scaleform_GFx_AS3_Value_Convert2String_ASString(argv, &argc, &args.counted);
        }
    }
    if (vm->suppress == 0)
        Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_40(base + Scaleform_GFx_AS3_ThunkFunc1_Method_TextField_40_at_8, args.data, &args.counted);
    Release(args.counted);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextField_40

// @f4 0x1423a8c70  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_TextField_81 {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    uint64_t qData0;
    ASStringManager* pManager;
    uint64_t qData2;
    uint32_t RefCount;
    uint32_t Reserved;
    uint64_t qData4;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
};

struct ASStringManager {
    uint64_t qFields[8];
    ASStringNode EmptyNode;
    ASStringNode NullNode;
};

namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value {
public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t qFields;
    void* pObj;
    uint64_t qExtra;

    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2String(ASString& result) const;

    bool IsNull() const {
        uint32_t k = Flags & 0x1fu;
        return ((k - 12u) <= 3u || k == 10u) && pObj == 0;
    }
};

class VM {
public:
    uint64_t qHeader[2];
    struct StringMgrHolder {
        uint64_t qFields[65];
        ASStringManager* pStringManager;
    }* pHolder;
    uint64_t qState[18];
    uint8_t bException;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Instances {
namespace fl_text {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class TextField : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_text::TextField::*TFMethod)(Value&, long, long, const ASString&);

extern "C" {
    extern TFMethod Scaleform_GFx_AS3_ThunkFunc3_Method_TextField_81;
}

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;

    UnboxResult(VM& v, Value& r) : vm(v), result(r) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    long a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxResult<R>(v, r), a1(0) {
        if (argc > 0) {
            argv[0].Convert2Int32(a1);
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    long a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxArgV1<R, A1>(v, r, argc, argv), a2(0) {
        if (!v.IsException() && argc > 1) {
            argv[1].Convert2Int32(a2);
        }
    }
};

template <class R, class A1, class A2, class A3>
struct UnboxArgV3 : public UnboxArgV2<R, A1, A2> {
    ASString a3;

    UnboxArgV3(VM& v, Value& r, unsigned int argc, const Value* argv, const ASString& def3)
        : UnboxArgV2<R, A1, A2>(v, r, argc, argv), a3(def3) {
        if (!v.IsException() && argc > 2) {
            if (argv[2].IsNull()) {
                a3.AssignNode(&a3.pNode->pManager->NullNode);
            } else {
                argv[2].Convert2String(a3);
            }
        }
    }
};

template <class T, int N, class R, class A1, class A2, class A3>
struct ThunkFunc3 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

struct DefArgs3 {
    ASString a3;
    DefArgs3(ASString s3) : a3(s3) {}
};

// src: PC_PDB_2019 0x1423a8c70
template <class T, int N, class R, class A1, class A2, class A3>
void ThunkFunc3<T, N, R, A1, A2, A3>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.pObj);
    DefArgs3 def(ASString(&vm.GetStringManager().EmptyNode));
    UnboxArgV3<R, A1, A2, A3> args(vm, result, argc, argv, def.a3);
    if (!vm.IsException()) {
        (pThis->*Scaleform_GFx_AS3_ThunkFunc3_Method_TextField_81)(args.result, args.a1, args.a2, args.a3);
    }
}

template void ThunkFunc3<Instances::fl_text::TextField, 81, const Value, long, long, const ASString&>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_TextField_81

// @f4 0x1423aaa20  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Instances_fl_text_TextFormat_long {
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
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Int32(long& result) const;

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
namespace fl_text {
class TextFormat;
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

// TextFormat's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_TextFormatTI;

// A TextFormat argument: the value coerced to a TextFormat.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, Instances::fl_text::TextFormat*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFormatTI, coerced, value);
    out = static_cast<Instances::fl_text::TextFormat*>(coerced.GetObject());
}

// A long argument: Value::Convert2Int32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, long& out)
{
    value.Convert2Int32(out);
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
template UnboxArgV2<Value, Instances::fl_text::TextFormat*, long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_text::TextFormat*, long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Instances_fl_text_TextFormat_long

// @f4 0x1423abac0  Scaleform/gfx/as3/obj/text/as3_obj_text_textformat.cpp:113
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_ctor {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Text/AS3_Obj_Text_TextFormat.cpp:109-139 (TextFormat constructor) and the alignSet/fontSet/tabStopsSet/targetSet/urlSet and other setter bodies in the same file; RefCountBaseGC/SPtr/Value forms follow verified donor donors/1417626f0.cpp (GFx/AS3/AS3_GC.h, AS3_Value.h) and ASString/ASStringNode forms follow GFx/GFx_ASString.h

namespace Scaleform {

typedef unsigned int        UInt32;
typedef unsigned __int64    UInt64;
typedef unsigned __int64    UPInt;

namespace GFx {

struct ASStringNode;
class ASStringManager;

struct ASStringNode
{
	const char*         pData;   // 0x0
	ASStringManager*    pManager;   // 0x8
	union
	{
		ASStringNode*   pLower;
		ASStringNode*   pNextAlloc;
	};   // 0x10
	UInt32              RefCount;   // 0x18
	UInt32              HashFlags;   // 0x1c
	unsigned            Size;   // 0x20

	void AddRef()
	{
		RefCount++;
	}
	void Release()
	{
		if (--RefCount == 0)
			ReleaseNode();
	}
	void ReleaseNode();
};

struct ASStringNodeHolder
{
	ASStringNodeHolder(ASStringNode* pnode = NULL) : pNode(pnode) {}
	ASStringNodeHolder(const ASStringNodeHolder& other) : pNode(other.pNode) {}
	ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
	ASConstString(ASStringNode* pnode) : ASStringNodeHolder(pnode) {}
	ASConstString(const ASConstString& src) : ASStringNodeHolder(src) {}
};

class ASString : public ASConstString
{
public:
	explicit ASString(ASStringNode* pnode)
		: ASConstString(pnode)
	{
		pNode->AddRef();
	}
	ASString(const ASString& src)
		: ASConstString(src)
	{
		pNode->AddRef();
	}
	~ASString()
	{
		pNode->Release();
	}
};

class ASStringManager
{
public:
	char pad00[0x68];
	ASStringNode NullStringNode;   // 0x68
	ASStringNode* GetNullStringNode() { return &NullStringNode; }
};

namespace AS3 {

class Object;
class Traits;
class VM;
class Class;
class MovieRoot;

template <typename T> class SPtr;
template <int Stat> class RefCountCollector;

// src: GFx/AS3/AS3_GC.h:65
template <int Stat = 1>
class RefCountBaseGC
{
	friend class RefCountCollector<Stat>;
	template <typename T> friend class SPtr;
public:
	typedef RefCountCollector<Stat> Collector;
	typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild);
	enum
	{
		Mask_State            = 0x7,
		Shift_State           = 28,
		Flag_DelayedRelease   = 0x0800000,
		Flag_ToBeFinalized    = 0x0400000,
		Mask_RefCount         = 0x03FFFFF
	};
	enum States
	{
		State_InUse     = 0,
		State_InCycle   = 1,
		State_Garbage   = 2,
		State_Root      = 3,
		State_Removed   = 4,
		State_TempInUse = 5
	};
private:
	union
	{
		Collector* _pRCC;
		UPInt      pRCCRaw;
	};
	union
	{
		const RefCountBaseGC* pNext;
		const RefCountBaseGC* pNextRoot;
	};
	union
	{
		const RefCountBaseGC* pPrev;
		const RefCountBaseGC* pPrevRoot;
	};
	mutable UInt32 RefCount;
	unsigned Decrement() const { return ((--RefCount) & Mask_RefCount); } // src: GFx/AS3/AS3_GC.h:174
	bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; } // src: GFx/AS3/AS3_GC.h:270
	void SetState(States c) const
	{
		RefCount = (RefCount & ~(Mask_State << Shift_State)) |
		           (((UInt32)c & Mask_State) << Shift_State);
	} // src: GFx/AS3/AS3_GC.h:308
	void Increment() const { ++RefCount; } // src: GFx/AS3/AS3_GC.h:168
	void AddRef() const
	{
		Increment();
		SetState(State_InUse);
		RefCount &= ~Flag_ToBeFinalized;
	} // src: GFx/AS3/AS3_GC.h:387
	void Release() const
	{
		if (IsRefCntZero())
			return;
		Decrement();
		ReleaseInternal();
	} // src: GFx/AS3/AS3_GC.h:578
	void ReleaseInternal() const; // src: GFx/AS3/AS3_GC.h:625
	virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
protected:
	virtual ~RefCountBaseGC() { }
};

typedef RefCountBaseGC<328> GASRefCountBaseType; // src: GFx/AS3/AS3_GC.h:1373, GFx/AS3/Abc/AS3_Abc_Type.h:78 (Mem_Stat = StatMV_VM = 320 + 8)

typedef GASRefCountBaseType GASRefCountBase;

// src: GFx/AS3/Abc/AS3_Abc_Type.h:133
template <typename T>
class SPtr
{
public:
	typedef T       ObjType;
	typedef SPtr<T> SelfType;
	SPtr(ObjType* v = NULL) : pObject(v) { AddRef(); }
	SPtr(const SPtr<ObjType>& other) : pObject(other.pObject) { AddRef(); }
	~SPtr() { Release(); }
	SelfType& operator = (const SelfType& other) { return Set(other); }
	SelfType& operator = (ObjType* p) { return SetPtr(p); }
	SelfType& SetPtr(ObjType* p)
	{
		if (p != pObject)
		{
			if (p)
				p->AddRef();
			Release();
			pObject = p;
		}
		return *this;
	}
	SelfType& Set(const SelfType& other)
	{
		if (&other != this)
		{
			other.AddRef();
			Release();
			pObject = other.pObject;
		}
		return *this;
	}
	ObjType* operator->() const { return pObject; }
	ObjType& operator*() const { return *pObject; }
	ObjType* GetPtr() const { return pObject; }
	operator ObjType*() const { return pObject; }
private:
	void AddRef() const
	{
		if (pObject)
			pObject->AddRef();
	}
	void Release()
	{
		if (pObject)
		{
			if ((UPInt)pObject & 1)
				pObject = (ObjType*)((UPInt)pObject - 1);
			else
				pObject->Release();
		}
	}
	mutable ObjType* pObject;
};

class StringManager
{
public:
	char pad00[0x208];
	GFx::ASStringManager* pStringManager;   // 0x208
	GFx::ASStringNode* GetNullStringNode() const { return pStringManager->GetNullStringNode(); }
};

class VM
{
	char pad00[0x10];
public:
	StringManager* StringManagerRef;   // 0x10
	StringManager& GetStringManager() const { return *StringManagerRef; }
};

namespace InstanceTraits {

class Traits
{
	char pad00[0x80];
public:
	VM* pVM;   // 0x80
	VM& GetVM() const { return *pVM; }
};

} // namespace InstanceTraits

class Object : public GASRefCountBase
{
public:
	InstanceTraits::Traits* pTraits;   // 0x28
	char pad30[0x40 - 0x30];
protected:
	Object(InstanceTraits::Traits& t);
public:
	VM& GetVM() const { return pTraits->GetVM(); }
	StringManager& GetStringManager() const { return GetVM().GetStringManager(); }
	virtual void ForEachChild_GC(GASRefCountBase::Collector* prcc, GASRefCountBase::GcOp op) const;
};

namespace Instances { namespace fl {

class Object : public AS3::Object
{
protected:
	Object(InstanceTraits::Traits& t);
};

class Array : public Object
{
};

}} // namespace Instances::fl

// src: GFx/AS3/AS3_Value.h:250
class Value
{
public:
	typedef double Number;
	enum KindType
	{
		kUndefined = 0,
		kBoolean,
		kInt,
		kUInt,
		kNumber,
		kThunk,
		kMethodInd,
		kVTableInd,
		kInstanceTraits,
		kClassTraits,
		kString,
		kNamespace,
		kObject,
		kClass,
		kFunction,
		kThunkFunction,
		kThunkClosure,
		kVTableIndClosure
	};
	Value() : Flags(kUndefined) { } // src: GFx/AS3/AS3_Value.h:322
	~Value() { Release(); } // src: GFx/AS3/AS3_Value.h:426
	void SetNull() // src: GFx/AS3/AS3_Value.h:730
	{
		Release();
		SetKind(kObject);
		value = (Object*)NULL;
	}
	void Assign(const Value& other); // src: GFx/AS3/AS3_Value.h:496
	void Assign(const GFx::ASString& v); // src: GFx/AS3/AS3_Value.h:604
	Value& operator =(const Value& other) { Assign(other); return *this; } // src: GFx/AS3/AS3_Value.h:641
	Value& operator =(const GFx::ASString& v) { Assign(v); return *this; } // src: GFx/AS3/AS3_Value.h:647
private:
	enum { kindMask = 0x1F, weakRefMask = 0x200 }; // src: GFx/AS3/AS3_Value.h:1155
	static bool IsRefCounted(KindType k) { return k > kClassTraits; } // src: GFx/AS3/AS3_Value.h:1419
	KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); } // src: GFx/AS3/AS3_Value.h:1158
	bool IsRefCounted() const { return IsRefCounted(GetKind()); }
	bool IsWeakRef() const { return (Flags & weakRefMask) != 0; } // src: GFx/AS3/AS3_Value.h:1144
	void Release()
	{
		if (IsRefCounted())
		{
			if (IsWeakRef())
				ReleaseWeakRef();
			else
				ReleaseInternal();
		}
	} // src: GFx/AS3/AS3_Value.h:1549
	void ReleaseInternal(); // src: GFx/AS3/AS3_Value.h:1533
	void ReleaseWeakRef(); // src: GFx/AS3/AS3_Value.h:1536
	void SetKind(KindType v)
	{
		Flags = (Flags & ~kindMask) | (static_cast<UInt32>(v));
	} // src: GFx/AS3/AS3_Value.h:1576
	union Extra
	{
		Extra() : pWeakProxy(NULL) { } // src: GFx/AS3/AS3_Value.h:1589
		void* pWeakProxy;
	};
	union V1U
	{
		bool VBool;
		int VInt;
		UInt32 VUInt;
		GFx::ASStringNode* VStr;
		Object* VObj;
	};
	union V2U
	{
		Object* VObj;
		const Traits* pTraits;
	};
	struct VStruct
	{
		V1U _1;
		V2U _2;
	};
	union VU
	{
		VU() { } // src: GFx/AS3/AS3_Value.h:1640
		VU(Number v) { VNumber = v; } // src: GFx/AS3/AS3_Value.h:1652
		VU(Object* v) { VS._1.VObj = v; }
		double  VNumber;
		VStruct VS;
	};
	UInt32 Flags;
	Extra  Bonus;
	VU     value;
};

namespace Instances { namespace fl_text {

class TextFormat : public fl::Object
{
protected:
	TextFormat(InstanceTraits::Traits& t);

public:
	virtual void ForEachChild_GC(GASRefCountBase::Collector* prcc, GASRefCountBase::GcOp op) const;
	void AS3Constructor(unsigned argc, const Value* argv);

	void alignSet(const Value& result, const GFx::ASString& value);
	void blockIndentSet(const Value& result, const Value& value);
	void boldSet(const Value& result, const Value& value);
	void bulletSet(const Value& result, const Value& value);
	void colorSet(const Value& result, const Value& valueColour);
	void fontSet(const Value& result, const GFx::ASString& value);
	void indentSet(const Value& result, const Value& value);
	void italicSet(const Value& result, const Value& value);
	void kerningSet(const Value& result, const Value& value);
	void leadingSet(const Value& result, const Value& value);
	void leftMarginSet(const Value& result, const Value& value);
	void letterSpacingSet(const Value& result, const Value& value);
	void rightMarginSet(const Value& result, const Value& value);
	void sizeSet(const Value& result, const Value& value);
	void tabStopsSet(const Value& result, fl::Array* value);
	void targetSet(const Value& result, const GFx::ASString& value);
	void underlineSet(const Value& result, const Value& value);
	void urlSet(const Value& result, const GFx::ASString& value);

	Value                   mAlign;   // 0x40
	Value                   mBlockIndent;   // 0x60
	Value                   mBullet;   // 0x80
	Value                   mBold;   // 0xa0
	Value                   mColor;   // 0xc0
	Value                   mFont;   // 0xe0
	Value                   mItalic;   // 0x100
	Value                   mIndent;   // 0x120
	Value                   mKerning;   // 0x140
	Value                   mLeading;   // 0x160
	Value                   mLeftMargin;   // 0x180
	Value                   mRightMargin;   // 0x1a0
	Value                   mLetterSpacing;   // 0x1c0
	Value                   mSize;   // 0x1e0
	SPtr<fl::Array>         mTabStops;   // 0x200
	Value                   mTarget;   // 0x208
	Value                   mUnderline;   // 0x228
	Value                   mUrl;   // 0x248
};

void TextFormat::alignSet(const Value& result, const GFx::ASString& value)
{
	(void)result;
	mAlign = value;
}
void TextFormat::blockIndentSet(const Value& result, const Value& value)
{
	(void)result;
	mBlockIndent = value;
}
void TextFormat::boldSet(const Value& result, const Value& value)
{
	(void)result;
	mBold = value;
}
void TextFormat::bulletSet(const Value& result, const Value& value)
{
	(void)result;
	mBullet = value;
}
void TextFormat::colorSet(const Value& result, const Value& valueColour)
{
	(void)result;
	mColor = valueColour;
}
void TextFormat::fontSet(const Value& result, const GFx::ASString& value)
{
	(void)result;
	mFont = value;
}
void TextFormat::indentSet(const Value& result, const Value& value)
{
	(void)result;
	mIndent = value;
}
void TextFormat::italicSet(const Value& result, const Value& value)
{
	(void)result;
	mItalic = value;
}
void TextFormat::kerningSet(const Value& result, const Value& value)
{
	(void)result;
	mKerning = value;
}
void TextFormat::leadingSet(const Value& result, const Value& value)
{
	(void)result;
	mLeading = value;
}
void TextFormat::leftMarginSet(const Value& result, const Value& value)
{
	(void)result;
	mLeftMargin = value;
}
void TextFormat::letterSpacingSet(const Value& result, const Value& value)
{
	(void)result;
	mLetterSpacing = value;
}
void TextFormat::rightMarginSet(const Value& result, const Value& value)
{
	(void)result;
	mRightMargin = value;
}
void TextFormat::sizeSet(const Value& result, const Value& value)
{
	(void)result;
	mSize = value;
}
void TextFormat::tabStopsSet(const Value& result, fl::Array* value)
{
	(void)result;
	mTabStops = value;
}
void TextFormat::targetSet(const Value& result, const GFx::ASString& value)
{
	(void)result;
	mTarget = value;
}
void TextFormat::underlineSet(const Value& result, const Value& value)
{
	(void)result;
	mUnderline = value;
}
void TextFormat::urlSet(const Value& result, const GFx::ASString& value)
{
	(void)result;
	mUrl = value;
}

// src: GFx/AS3/Obj/Text/AS3_Obj_Text_TextFormat.cpp:109-139
TextFormat::TextFormat(InstanceTraits::Traits& t)
	: fl::Object(t)
{
	StringManager& sm = GetStringManager();
	const GFx::ASString NullString(sm.GetNullStringNode());
	Value r, n;
	n.SetNull();

	alignSet(r, NullString);
	blockIndentSet(r, n);
	boldSet(r, n);
	bulletSet(r, n);
	colorSet(r, n);
	fontSet(r, NullString);
	indentSet(r, n);
	italicSet(r, n);
	kerningSet(r, n);
	leadingSet(r, n);
	leftMarginSet(r, n);
	letterSpacingSet(r, n);
	rightMarginSet(r, n);
	sizeSet(r, n);
	tabStopsSet(r, NULL);
	targetSet(r, NullString);
	underlineSet(r, n);
	urlSet(r, NullString);
}

}} // namespace Instances::fl_text

} // namespace AS3

}} // namespace Scaleform::GFx
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_ctor

// @f4 0x1423ae590
namespace ns_Scaleform_GFx_StaticTextSnapshotData_scalar_deleting_dtor {
namespace Scaleform {

class MemoryHeap;

// src: PC_PDB_2019 (the global heap pointer at 0x146577eb0)
extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: reasoned (Scaleform::MemoryHeap; the v-table slot at +0x60 frees)
class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Free(void* apMemory);   // v-table +0x60
};

// The CharRef array member (ArrayLH<CharRef,2>); its base dtor is out of line.
// src: traced callee 0x1422fe250
extern "C" void Scaleform_ArrayDataBase_dtor_StaticTextSnapshotData(void* apThis);

class CharRefArray {
public:
    uint8_t m_pad000[24];

    ~CharRefArray() { Scaleform_ArrayDataBase_dtor_StaticTextSnapshotData(this); }
};

// A refcounted string block: the count sits at +0x08.
// src: reasoned (Scaleform::StringData)
class StringData {
public:
    uint8_t m_pad000[8];
    long m_refCount;   // +0x08
};

// StringLH: the data pointer's low two bits are flags.
// src: reasoned (Scaleform::StringLH)
class StringLH {
public:
    uintptr_t m_pData;   // +0x00

    ~StringLH()
    {
        StringData* pData = (StringData*)(m_pData & ~(uintptr_t)3);
        if (_InterlockedDecrement(&pData->m_refCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(pData);
    }
};

// src: PC_PDB_2019 (Scaleform::NewOverrideBase<325>)
template <int N>
class NewOverrideBase {
public:
    static void operator delete(void* apMemory)
    {
        Scaleform_Memory_pGlobalHeap->Free(apMemory);
    }
};

namespace GFx {

// src: PC_PDB_2019 0x1423ae590 (Scaleform::GFx::StaticTextSnapshotData)
//
// The destructor is **non-virtual**: a virtual one makes MSVC store the v-table
// pointer at the top of the destructor, which the game's deleting destructor
// does not have.  `NewOverrideBase<325>`'s inline operator delete is what turns
// the trailing `if (flags & 1)` into the heap's virtual Free, not `??3`.
class StaticTextSnapshotData : public NewOverrideBase<325> {
public:
    ~StaticTextSnapshotData() {}

    CharRefArray StaticTextCharRefs;   // +0x00
    StringLH SnapshotString;           // +0x18
    uint32_t SelectColor;              // +0x20
};

}
}

// Emit the scalar deleting destructor through an inline delete expression.
// Taking the thunk's address keeps it a COMDAT, so the checker's size rule
// selects the one 86-byte deleting destructor.
inline void ForceSnapshotDelete(Scaleform::GFx::StaticTextSnapshotData* apObject)
{
    delete apObject;
}

typedef void (*SnapshotDeleteFn)(Scaleform::GFx::StaticTextSnapshotData*);
SnapshotDeleteFn g_pSnapshotDelete = &ForceSnapshotDelete;
}   // namespace ns_Scaleform_GFx_StaticTextSnapshotData_scalar_deleting_dtor

// @f4 0x1423aeef0
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_scalar_deleting_dtor {
namespace Scaleform
{
	typedef size_t UPInt;

	struct AllocInfo;
	struct HeapDesc;
	class SysAllocPaged;

	// src: Scaleform 4 SDK (virtual function order; MSVC places the two Alloc overloads in reverse order)
	class MemoryHeap
	{
	public:
		class LimitHandler;

		virtual ~MemoryHeap();
		virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
		virtual void DestroyArena(UPInt arena);
		virtual bool ArenaIsEmpty(UPInt arena);
		virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
		virtual void SetLimitHandler(LimitHandler* handler);
		virtual void SetLimit(UPInt newLimit);
		virtual void AddRef();
		virtual void Release();
		virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
		virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

	extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap

	// src: Scaleform 4 SDK (SF_String.h)
	class String
	{
	public:
		enum
		{
			HeapTypeMask = 3
		};

		struct DataDesc
		{
			void Release()
			{
				if (_InterlockedDecrement(&RefCount) == 0)
					Scaleform_Memory_pGlobalHeap->Free(this);
			}

			UPInt Size;
			volatile long RefCount;
			char Data[1];
		};

		union DataDescUnion
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};

		String();
		~String() { GetData()->Release(); }

		DataDesc* GetData() const
		{
			DataDescUnion u;
			u.pData = pData;
			u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HeapTypeMask);
			return u.pData;
		}

		union
		{
			DataDesc* pData;
			UPInt HeapTypeBits;
		};
	};

	template <class T, int SID> struct AllocatorLH
	{
	};

	struct ArrayDefaultPolicy
	{
		UPInt Capacity;
	};

	template <class T, class Allocator, class SizePolicy> struct ArrayDataBase
	{
		ArrayDataBase();
		~ArrayDataBase();

		T* Data;
		UPInt Size;
		SizePolicy Policy;
	};

	namespace GFx
	{
		class StaticTextSnapshotData
		{
		public:
			struct CharRef;

			ArrayDataBase<CharRef, AllocatorLH<CharRef, 2>, ArrayDefaultPolicy> SnapshotChars;
			String SnapshotString;
			void* pUnk20;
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
		}
	}

	// Scaleform::GFx::AS3::Instances::fl::Object::~Object (no name in the index yet)
	void Scaleform_GFx_AS3_Instance_dtor(GFx::AS3::Instances::fl::Object* apObject);

	namespace GFx
	{
		namespace AS3
		{
			namespace Instances
			{
				namespace fl
				{
					class __declspec(novtable) Object
					{
					public:
						Object();
						virtual ~Object() { Scaleform_GFx_AS3_Instance_dtor(this); }

						static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }

						char pad08[0x40 - 0x8];
					};
				}

				namespace fl_text
				{
					// src: PC_PDB_2019 0x1423aeef0 (Scaleform 4 AS3_Obj_Text_All.cpp); the scalar deleting destructor
					class TextSnapshot : public fl::Object
					{
					public:
						StaticTextSnapshotData SnapshotData;
					};
				}
			}
		}
	}
}

inline void* FUN_keep_TextSnapshot(void* apMemory)
{
	return ::new (apMemory) Scaleform::GFx::AS3::Instances::fl_text::TextSnapshot;
}
extern __declspec(selectany) void* (*const keep_TextSnapshot)(void*) = &FUN_keep_TextSnapshot;
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextSnapshot_scalar_deleting_dtor

// @f4 0x1423af550  Scaleform/gfx/as3/obj/text/as3_obj_text_font.cpp:146
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_Font_CreateLibraryObject {
// src: PC_PDB_2019 0x1423af550 (function name, class names)
// src: PDB 1.10.155 (member names, parameter and local names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, HeapType, GetData)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Scaleform_Memory_pGlobalHeap->Free(this);
                }
            }

            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String(const char* text);
        ~String() { GetData()->Release(); }
        void operator=(const String& src);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }

        unsigned __int64 HeapTypeBits;
    };

    namespace GFx
    {
        class MovieDefImpl;

        class ResourceKey;
        class ResourceLibBase;
        class ResourceBinding;

        // src: PDB 1.10.155 (members, slots, ResourceType)
        class Resource
        {
        public:
            enum ResourceType
            {
                RT_Font = 2,
                RT_TypeCode_Mask = 0xff00,
                RT_TypeCode_Shift = 8
            };

            virtual ~Resource();
            virtual ResourceKey GetKey();
            virtual unsigned int GetResourceTypeCode() const;

            void Release();
            ResourceType GetResourceType() const
            {
                return ResourceType((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
            }

            long RefCount;
            ResourceLibBase* pLib;
        };

        class FontResource;

        // src: PDB 1.10.155 (members, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };
    }

    template <class> class Ptr;

    template <>
    class Ptr<GFx::Resource>
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        GFx::Resource* operator->() const { return pObject; }
        GFx::Resource* GetPtr() const { return pObject; }

        GFx::Resource* pObject;
    };

    // src: PDB 1.10.155 (AddRef, Release)
    class RefCountImpl
    {
    public:
        void AddRef();   // RefCountImpl::AddRef (src: PDB 1.10.155)
        void Release();   // RefCountImpl::Release (src: PDB 1.10.155)
    };

    namespace Render
    {
        class Font : public RefCountImpl
        {
        };
    }

    namespace GFx
    {
        template <class Owner>
        class LogBase;
        class LogState;

        // src: PDB 1.10.155 (base)
        class State : public RefCountImpl
        {
        public:
            uint8_t unknown000[0x18];
        };

        // src: PDB 1.10.155 (LogScriptWarning)
        template <>
        class LogBase<LogState>
        {
        public:
            void LogScriptWarning(const char* format, ...) const;

            uint8_t unknown000[0x10];
        };

        // src: PDB 1.10.155 (bases)
        class LogState : public State, public LogBase<LogState>
        {
        };
    }

    // src: PDB 1.10.155 (member, destructor, conversion)
    template <>
    class Ptr<GFx::LogState>
    {
    public:
        __forceinline ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        __forceinline operator GFx::LogState*() const { return pObject; }

        GFx::LogState* pObject;
    };

    // src: PDB 1.10.155 (member, operator=, conversion)
    template <>
    class Ptr<Render::Font>
    {
    public:
        __forceinline Ptr& operator=(Render::Font* p)
        {
            if (p)
            {
                p->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = p;
            return *this;
        }

        operator Render::Font*() const { return pObject; }

        Render::Font* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (base, member, GetFont)
        class FontResource : public Resource
        {
        public:
            Render::Font* GetFont() const { return pFont; }

            Ptr<Render::Font> pFont;
        };

        // src: PDB 1.10.155 (members)
        struct ResourceBindData
        {
            Ptr<Resource> pResource;
            ResourceBinding* pBinding;

            ResourceBindData() : pBinding(0) {}
        };

        // src: PDB 1.10.155 (GetLogState)
        class StateBag
        {
        public:
            Ptr<LogState> GetLogState() const;

            uint8_t unknown000[0x10];
        };

        // src: PDB 1.10.155 (bases)
        class Movie;

        template <class Owner, int HeapId>
        class RefCountBase;

        // src: PDB 1.10.155 (base)
        template <>
        class RefCountBase<Movie, 327> : public RefCountImpl
        {
        public:
            uint8_t unknown000[0x10];
        };

        class Movie : public RefCountBase<Movie, 327>, public StateBag
        {
        };

        // src: PDB 1.10.155 (base, FindExportedResource)
        class MovieImpl : public Movie
        {
        public:
            bool FindExportedResource(MovieDefImpl* localDef, ResourceBindData* presBindData, const String& symbol);
        };

        // src: PDB 1.10.155 (member)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            class VM;
            class Traits;
            template <int> class RefCountCollector;
            namespace InstanceTraits { class Traits; }
            namespace Instances { namespace fl { class Object; } }

            template <class> class SPtr;

            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            template <int> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, members)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* collector,
                                             void (*visit)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                uint8_t unknown008[0x18];
                unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (slots, members, IsUserDefined, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                enum QNameFormat
                {
                    qnfWithColons = 0,
                    qnfWithDot = 1
                };

                virtual bool IsGlobal() const;
                virtual ASString GetName() const = 0;
                virtual ASString GetQualifiedName(QNameFormat format) const = 0;

                // bit 4 of the flags marks a class written in the movie's own script
                bool IsUserDefined() const { return (Flags & 0x10) != 0; }
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x48];
                __int64 Flags;
                uint8_t unknown078[0x8];
                VM* pVM;
                uint8_t unknown088[0x40];
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            // src: PDB 1.10.155 (members, GetTraits, GetInstanceTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                InstanceTraits::Traits& GetInstanceTraits() const
                {
                    return static_cast<InstanceTraits::Traits&>(GetTraits());
                }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class VM
            {
            };

            // src: PDB 1.10.155 (base, GetMovieImpl, GetLogState)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                __forceinline LogState* GetLogState() const { return pMovieImpl->GetLogState(); }
            };

            // src: PDB 1.10.155 (base, member, GetMovieRoot, GetMovieImpl, GetResourceMovieDef)
            class ASVM : public VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }
                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }
                MovieDefImpl* GetResourceMovieDef(Instances::fl::Object* instance) const;

                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, members, slot 20)
                    class Font : public fl::Object
                    {
                    protected:
                        virtual bool CreateLibraryObject();

                    public:
                        Ptr<Render::Font> pFont;
                        ASString fontName;
                        ASString fontStyle;
                        ASString fontType;
                    };

                    bool Font::CreateLibraryObject()
                    {
                        if (!pFont)
                        {
                            ASVM& vm = static_cast<ASVM&>(GetVM());
                            MovieDefImpl* movieDef = vm.GetResourceMovieDef(this);

                            // only a class the movie's script defines can name an exported font
                            if (movieDef && GetTraits().IsUserDefined())
                            {
                                ASString className = GetInstanceTraits().GetQualifiedName(Traits::qnfWithDot);

                                ResourceBindData resBindData;
                                if (!vm.GetMovieImpl()->FindExportedResource(movieDef, &resBindData,
                                                                                className.ToCStr()))
                                {
                                    MovieRoot* root = vm.GetMovieRoot();
                                    if (root->GetLogState())
                                    {
                                        root->GetLogState()->LogScriptWarning(
                                            "Attaching a font with class '%s' failed", className.ToCStr());
                                    }
                                    return false;
                                }

                                if (resBindData.pResource.GetPtr() &&
                                    (resBindData.pResource->GetResourceType() & Resource::RT_Font))
                                {
                                    pFont = static_cast<FontResource*>(resBindData.pResource.GetPtr())->GetFont();
                                }
                            }
                        }
                        return false;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_Font_CreateLibraryObject

// @f4 0x1423b0fd0  Scaleform/gfx/as3/obj/text/as3_obj_text_textsnapshot.cpp:37
namespace ns_Scaleform_GFx_AS3_TextSnapshotGlyphVisitor_OnVisit {
// src: PC_PDB_2019 0x1423b0fd0 (function name, local name)
// src: PDB 1.10.155 (class, struct, union, member, method, enumerator and parameter names, layouts, virtual slots,
// template arguments)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetPtr)
    template <class Pointee>
    class Pickable
    {
    public:
        Pointee* GetPtr() const { return pV; }

    private:
        Pointee* pV;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (TwipsToPixels and its float form): 20 twips make a pixel
        template <class Amount>
        Amount TwipsToPixels(Amount x)
        {
            return Amount(x / Amount(20.));
        }

        template <>
        inline float TwipsToPixels(float x)
        {
            return x * 0.05f;
        }

        // src: PDB 1.10.155 (members, constructor)
        template <class Element>
        class Point
        {
        public:
            Point(Element px, Element py) : x(px), y(py) {}

            Element x;
            Element y;
        };

        // src: PDB 1.10.155 (members, the corner getters)
        template <class Element>
        class Rect
        {
        public:
            Point<Element> TopLeft() const { return Point<Element>(x1, y1); }
            Point<Element> TopRight() const { return Point<Element>(x2, y1); }
            Point<Element> BottomLeft() const { return Point<Element>(x1, y2); }
            Point<Element> BottomRight() const { return Point<Element>(x2, y2); }

            Element x1;
            Element y1;
            Element x2;
            Element y2;
        };

        template <class T> class Matrix2x4;

        // src: PDB 1.10.155 (member, the element getters)
        template <>
        class Matrix2x4<float>
        {
        public:
            const float& Sx() const { return M[0][0]; }
            const float& Shx() const { return M[0][1]; }
            const float& Tx() const { return M[0][3]; }
            const float& Shy() const { return M[1][0]; }
            const float& Sy() const { return M[1][1]; }
            const float& Ty() const { return M[1][3]; }

            float M[2][4];
        };

        // src: PDB 1.10.155 (member, ToColor32): of the colour's union only the 32-bit form is read here
        class Color
        {
        public:
            unsigned long ToColor32() const { return Raw; }

        private:
            unsigned long Raw;
        };

        // src: PDB 1.10.155 (virtual slots 0 and 1)
        class Font
        {
        public:
            virtual ~Font();
            virtual const char* GetName() const = 0;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (member, AddRef, Release)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member, constructor, destructor)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (CreateStringNode, CreateConstStringNode, CreateString, CreateConstString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* text);
            ASStringNode* CreateConstStringNode(const char* text, unsigned __int64 length, unsigned long flags);

            ASString CreateString(const char* text) { return ASString(CreateStringNode(text)); }
            ASString CreateConstString(const char* text)
            {
                return ASString(CreateConstStringNode(text, strlen(text), 0));
            }
        };

        // src: PDB 1.10.155 (class, members, the glyph getters, virtual slots 0 and 1): what a visit of a static text's
        // glyphs sees of each glyph
        class StaticTextSnapshotData
        {
        public:
            class GlyphVisitor
            {
            public:
                virtual ~GlyphVisitor();
                virtual void OnVisit() = 0;

                const char* GetFontName() { return pFont->GetName(); }
                unsigned __int64 GetRunIndex() { return RunIdx; }
                const Render::Color& GetColor() { return ColorValue; }
                float GetHeight() { return Height; }
                const Render::Matrix2x4<float>& GetMatrix() { return Matrix; }
                const Render::Rect<float>& GetCorners() { return Corners; }
                bool IsSelected() { return bSelected; }

            private:
                uint8_t unknown008[0x8];
                Render::Matrix2x4<float> Matrix;
                Render::Rect<float> Corners;
                uint8_t unknown040[0x8];
                Render::Font* pFont;
                unsigned __int64 RunIdx;
                float Height;
                Render::Color ColorValue;
                bool bSelected;
            };
        };

        namespace AS3
        {
            class Object;
            class WeakProxy;

            // src: PDB 1.10.155 (enum value)
            class SlotInfo
            {
            public:
                enum Attribute
                {
                    aNone = 0
                };
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, the constructor from a Pickable, destructor, the conversion to a pointer,
            // operator->, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr(const Pickable<T>& source) : pObject(source.GetPtr()) {}
                ~SPtr() { Release(); }

                operator T*() const { return pObject; }
                T* operator->() const { return pObject; }

            private:
                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members, the kinds and masks, constructors, destructor, SetUInt32, SetBool,
            // SetNumber, SetKind, AssignUnsafe, Release and the helpers it calls): an ActionScript value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kUInt = 3,
                    kNumber = 4,
                    kClassTraits = 9
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    unsigned long VUInt;
                    uint8_t unknown000[0x8];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VU() {}
                    VU(bool flag) { VS._1.VBool = flag; }
                    VU(unsigned long number) { VS._1.VUInt = number; }
                    VU(double number) { VNumber = number; }

                    double VNumber;
                    VStruct VS;
                };

                Value() : Flags(kUndefined) {}
                Value(const ASString& text);
                template <class Held>
                explicit Value(const SPtr<Held>& held) : Flags(kUndefined)
                {
                    AssignUnsafe(held);
                }
                ~Value() { Release(); }

                void SetUInt32(unsigned long number)
                {
                    Release();
                    SetKind(kUInt);
                    value = number;
                }

                void SetBool(bool flag)
                {
                    Release();
                    SetKind(kBoolean);
                    value = flag;
                }

                void SetNumber(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

                void AssignUnsafe(Object* held);

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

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
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void SetKind(KindType kind) { Flags = (Flags & ~kindMask) | static_cast<unsigned long>(kind); }

                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (base, AddDynamicSlotValuePair and its parameters)
            class Object : public GASRefCountBase
            {
            public:
                void AddDynamicSlotValuePair(const ASString& name, const Value& value,
                                             SlotInfo::Attribute attribute = SlotInfo::aNone);
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (PushBack)
                class SparseArray
                {
                public:
                    void PushBack(const Value& item);
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base; size)
                    class Object : public AS3::Object
                    {
                    private:
                        uint8_t unknown028[0x18];
                    };

                    // src: PDB 1.10.155 (base, member, PushBack)
                    class Array : public fl::Object
                    {
                    public:
                        void PushBack(const Value& item) { SA.PushBack(item); }

                    private:
                        Impl::SparseArray SA;
                    };
                }
            }

            // src: PDB 1.10.155 (CreateString, CreateConstString, the string manager pointer)
            class StringManager
            {
            public:
                ASString CreateString(const char* text) const { return pStringManager->CreateString(text); }
                ASString CreateConstString(const char* text) const { return pStringManager->CreateConstString(text); }

            private:
                uint8_t unknown000[0x208];
                ASStringManager* pStringManager;
            };

            // src: PDB 1.10.155 (member, GetStringManager, MakeObject)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Pickable<Instances::fl::Object> MakeObject() const;

            private:
                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (class, base, members, OnVisit)
            class TextSnapshotGlyphVisitor : public StaticTextSnapshotData::GlyphVisitor
            {
            public:
                void OnVisit();

            private:
                VM* pVM;
                Instances::fl::Array* pArray;
            };

            // For each glyph of a text snapshot: a new object describing it (its run index, selection, font, colour,
            // height, the six numbers of its matrix and its four corners, in pixels), added to the array.
            void TextSnapshotGlyphVisitor::OnVisit()
            {
                SPtr<Instances::fl::Object> object = pVM->MakeObject();

                StringManager& strings = pVM->GetStringManager();
                Value val;

                val.SetUInt32((unsigned long)GetRunIndex());
                object->AddDynamicSlotValuePair(strings.CreateString("indexInRun"), val);

                val.SetBool(IsSelected());
                object->AddDynamicSlotValuePair(strings.CreateConstString("selected"), val);

                object->AddDynamicSlotValuePair(strings.CreateString("font"), strings.CreateString(GetFontName()));

                val.SetNumber((float)GetColor().ToColor32());
                object->AddDynamicSlotValuePair(strings.CreateConstString("color"), val);

                val.SetNumber(GetHeight());
                object->AddDynamicSlotValuePair(strings.CreateConstString("height"), val);

                const Render::Matrix2x4<float>& matrix = GetMatrix();
                val.SetNumber(Render::TwipsToPixels(matrix.Sx()));
                object->AddDynamicSlotValuePair(strings.CreateString("matrix_a"), val);
                val.SetNumber(Render::TwipsToPixels(matrix.Shy()));
                object->AddDynamicSlotValuePair(strings.CreateString("matrix_b"), val);
                val.SetNumber(Render::TwipsToPixels(matrix.Shx()));
                object->AddDynamicSlotValuePair(strings.CreateString("matrix_c"), val);
                val.SetNumber(Render::TwipsToPixels(matrix.Sy()));
                object->AddDynamicSlotValuePair(strings.CreateString("matrix_d"), val);
                val.SetNumber(Render::TwipsToPixels(matrix.Tx()));
                object->AddDynamicSlotValuePair(strings.CreateString("matrix_tx"), val);
                val.SetNumber(Render::TwipsToPixels(matrix.Ty()));
                object->AddDynamicSlotValuePair(strings.CreateString("matrix_ty"), val);

                const Render::Point<float>& bottomLeft = GetCorners().BottomLeft();
                const Render::Point<float>& bottomRight = GetCorners().BottomRight();
                const Render::Point<float>& topLeft = GetCorners().TopLeft();
                const Render::Point<float>& topRight = GetCorners().TopRight();
                val.SetNumber(Render::TwipsToPixels(bottomLeft.x));
                object->AddDynamicSlotValuePair(strings.CreateString("corner0x"), val);
                val.SetNumber(Render::TwipsToPixels(bottomLeft.y));
                object->AddDynamicSlotValuePair(strings.CreateString("corner0y"), val);
                val.SetNumber(Render::TwipsToPixels(bottomRight.x));
                object->AddDynamicSlotValuePair(strings.CreateString("corner1x"), val);
                val.SetNumber(Render::TwipsToPixels(bottomRight.y));
                object->AddDynamicSlotValuePair(strings.CreateString("corner1y"), val);
                val.SetNumber(Render::TwipsToPixels(topRight.x));
                object->AddDynamicSlotValuePair(strings.CreateString("corner2x"), val);
                val.SetNumber(Render::TwipsToPixels(topRight.y));
                object->AddDynamicSlotValuePair(strings.CreateString("corner2y"), val);
                val.SetNumber(Render::TwipsToPixels(topLeft.x));
                object->AddDynamicSlotValuePair(strings.CreateString("corner3x"), val);
                val.SetNumber(Render::TwipsToPixels(topLeft.y));
                object->AddDynamicSlotValuePair(strings.CreateString("corner3y"), val);

                pArray->PushBack(Value(object));
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_TextSnapshotGlyphVisitor_OnVisit

// @f4 0x1423b1af0  Scaleform/gfx/as3/obj/text/as3_obj_text_stylesheet.cpp:42
namespace ns_Scaleform_GFx_AS3_CSSStringBuilder_Process {
// src: PC_PDB_2019 0x1423b1af0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, union, member, method and enumerator names, layouts, virtual slots)
// src: PC_PDB_2019 0x1423b6be0 (processSub, its parameter and local names)
namespace Scaleform
{
    class MemoryHeap;

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (GetGlobalHeap)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    };

    // src: PDB 1.10.155 (AppendString, operator+=)
    class String
    {
    public:
        void AppendString(const char* text, __int64 length = -1);

        void operator+=(const char* text) { AppendString(text); }
    };

    // src: PDB 1.10.155 (members, constructor, destructor, ToCStr, GetSize, AppendChar, AppendString, the operator+=
    // forms, operator[])
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* heap = Memory::GetGlobalHeap());
        ~StringBuffer();

        const char* ToCStr() const { return pData ? pData : ""; }
        unsigned __int64 GetSize() const { return Size; }

        void AppendChar(unsigned long character);
        void AppendString(const char* text, __int64 length = -1);

        void operator+=(const StringBuffer& other) { AppendString(other.ToCStr(), other.GetSize()); }
        void operator+=(const char* text) { AppendString(text); }
        void operator+=(char character) { AppendChar(character); }

        const char& operator[](unsigned __int64 position) const { return pData[position]; }

    private:
        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (member, AddRef, Release)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member, constructor, destructor, ToCStr, the comparison with text)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            const char* ToCStr() const { return pNode->pData; }

            bool operator==(const char* text) const { return strcmp(pNode->pData, text) == 0; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class WeakProxy;
            class Object;

            // src: PDB 1.10.155 (member, constructor, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (member, the constructor from a number, Get)
            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long position) : Index(position) {}

                unsigned long Get() const { return Index; }

            private:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, members, the kinds and masks, constructor, destructor, IsString, AsString,
            // Convert2String, Release and the helpers it calls): an ActionScript value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9,
                    kString = 10
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    double VNumber;
                    VStruct VS;
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsString() const { return GetKind() == kString; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                ASString AsString() const { return ASString(value.VS._1.VStr); }

                CheckResult Convert2String(StringBuffer& result) const;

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
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (the destructor in slot 1); the other slots this function does not call are named by
            // their vtable offsets
            template <int Id> class RefCountBaseGC;

            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (base, virtual slots 15 to 17); the slots this function does not call are named by
            // their vtable offsets
            class Object : public GASRefCountBase
            {
            public:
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
                virtual void GetNextPropertyName(Value& result, GlobalSlotIndex position) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex position) const;
                virtual void GetNextPropertyValue(Value& result, GlobalSlotIndex position);
            };

            // A style sheet's helper that writes the properties of a style object out as CSS text.
            class CSSStringBuilder
            {
            public:
                static void Process(String& dest, Object* pobj);

            protected:
                // One property as a CSS declaration: the ActionScript name turned into its CSS name, a colon, the
                // value as text (in double quotes when it holds white space) and a semicolon.
                static void processSub(String& dest, const ASString& name, const Value& val)
                {
                    StringBuffer buff, sval;

                    if (name == "fontFamily")
                        buff += "font-family";
                    else if (name == "fontSize")
                        buff += "font-size";
                    else if (name == "fontStyle")
                        buff += "font-style";
                    else if (name == "fontWeight")
                        buff += "font-weight";
                    else if (name == "letterSpacing")
                        buff += "letter-spacing";
                    else if (name == "marginLeft")
                        buff += "margin-left";
                    else if (name == "marginRight")
                        buff += "margin-right";
                    else if (name == "textAlign")
                        buff += "text-align";
                    else if (name == "textDecoration")
                        buff += "text-decoration";
                    else if (name == "textIndent")
                        buff += "text-indent";
                    else
                        buff += name.ToCStr();
                    buff += ":";

                    val.Convert2String(sval).DoNotCheck();

                    bool quoted = false;
                    for (unsigned __int64 position = 0; position < sval.GetSize(); position++)
                    {
                        if (isspace(sval[position]))
                        {
                            quoted = true;
                            break;
                        }
                    }

                    if (quoted)
                    {
                        buff += '"';
                        buff += sval;
                        buff += '"';
                    }
                    else
                    {
                        buff += sval.ToCStr();
                    }

                    buff += ";";

                    dest += buff.ToCStr();
                }
            };

            // Every dynamic property of pobj whose name is a string, with its value, added to dest as a CSS
            // declaration.
            void CSSStringBuilder::Process(String& dest, Object* pobj)
            {
                GlobalSlotIndex slot(0);
                while ((slot = pobj->GetNextDynPropIndex(slot)).Get())
                {
                    Value name, value;
                    pobj->GetNextPropertyName(name, slot);
                    pobj->GetNextPropertyValue(value, slot);
                    if (name.IsString())
                    {
                        processSub(dest, name.AsString(), value);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_CSSStringBuilder_Process

// @f4 0x1423b1c30  Scaleform/gfx/as3/obj/text/as3_obj_text_stylesheet.cpp:105
namespace ns_Scaleform_GFx_AS3_CSSTextFormatLoader_Process {
// src: PC_PDB_2019 0x1423b1c30 (function name, parameter and local names)
// src: PC_PDB_2019 0x1423b6e70 (processSub, its parameter names and its locals buff and temp)
// src: PDB 1.10.155 (class, struct, union, member, method and enumerator names, layouts, virtual slots)
namespace Scaleform
{
    class MemoryHeap;

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (GetGlobalHeap)
    class Memory
    {
    public:
        static MemoryHeap* GetGlobalHeap() { return Scaleform_Memory_pGlobalHeap; }
    };

    // src: PDB 1.10.155 (SFstrtod, SFstrtol, SFstrncmp)
    double SFstrtod(const char* text, char** end);

    inline long SFstrtol(const char* text, char** end, int base) { return strtol(text, end, base); }

    inline int SFstrncmp(const char* first, const char* second, unsigned __int64 count)
    {
        return strncmp(first, second, count);
    }

    // src: PDB 1.10.155 (members, constructor, destructor, ToCStr, GetSize)
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* heap = Memory::GetGlobalHeap());
        ~StringBuffer();

        const char* ToCStr() const { return pData ? pData : ""; }
        unsigned __int64 GetSize() const { return Size; }

    private:
        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member, constructor, destructor, the comparison with text)
        class ASString
        {
        public:
            explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            bool operator==(const char* text) const { return strcmp(pNode->pData, text) == 0; }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class WeakProxy;
            class Object;

            // src: PDB 1.10.155 (member, constructor, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (member, the constructor from a number, Get)
            class GlobalSlotIndex
            {
            public:
                explicit GlobalSlotIndex(unsigned long position) : Index(position) {}

                unsigned long Get() const { return Index; }

            private:
                unsigned long Index;
            };

            // src: PDB 1.10.155 (class, members, the kinds and masks, constructor, destructor, IsString, AsString,
            // Convert2String, Assign, operator=, SetUInt32, SetBool, SetNumber, SetKind, Release and the helpers it
            // calls): an ActionScript value
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kUInt = 3,
                    kNumber = 4,
                    kClassTraits = 9,
                    kString = 10
                };

                enum
                {
                    kindMask = 0x1F,
                    weakRefMask = 0x200
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    bool VBool;
                    unsigned long VUInt;
                    ASStringNode* VStr;
                };

                union V2U
                {
                    Object* VObj;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}
                    VU(bool flag) { VS._1.VBool = flag; }
                    VU(unsigned long number) { VS._1.VUInt = number; }
                    VU(double number) { VNumber = number; }

                    double VNumber;
                    VStruct VS;
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                Value& operator=(const Value& source)
                {
                    Assign(source);
                    return *this;
                }

                void Assign(const Value& source);

                KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
                bool IsString() const { return GetKind() == kString; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }

                ASString AsString() const { return ASString(value.VS._1.VStr); }

                CheckResult Convert2String(StringBuffer& result) const;

                void SetUInt32(unsigned long number)
                {
                    Release();
                    SetKind(kUInt);
                    value = number;
                }

                void SetBool(bool flag)
                {
                    Release();
                    SetKind(kBoolean);
                    value = flag;
                }

                void SetNumber(double number)
                {
                    Release();
                    SetKind(kNumber);
                    value = number;
                }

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
                            ReleaseInternal();
                        }
                    }
                }

            private:
                void SetKind(KindType kind) { Flags = (Flags & ~kindMask) | static_cast<unsigned long>(kind); }

                void ReleaseWeakRef();
                void ReleaseInternal();

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            // src: PDB 1.10.155 (the destructor in slot 1); the other slots this function does not call are named by
            // their vtable offsets
            template <int Id> class RefCountBaseGC;

            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();
            };

            // src: PDB 1.10.155 (base)
            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (base, virtual slots 15 to 17); the slots this function does not call are named by
            // their vtable offsets
            class Object : public GASRefCountBase
            {
            public:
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
                virtual void GetNextPropertyName(Value& result, GlobalSlotIndex position) const;
                virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex position) const;
                virtual void GetNextPropertyValue(Value& result, GlobalSlotIndex position);
            };

            namespace Instances
            {
                namespace fl_text
                {
                    // src: PDB 1.10.155 (members); the base class's range is a gap here
                    class TextFormat
                    {
                    public:
                        uint8_t unknown000[0x40];
                        Value mAlign;
                        uint8_t unknown060[0x40];
                        Value mBold;
                        Value mColor;
                        Value mFont;
                        Value mItalic;
                        Value mIndent;
                        Value mKerning;
                        Value mLeading;
                        Value mLeftMargin;
                        Value mRightMargin;
                        Value mLetterSpacing;
                        Value mSize;
                        uint8_t unknown200[0x28];
                        Value mUnderline;
                    };
                }
            }

            // A style sheet's helper that sets the properties of a TextFormat from a style object.
            class CSSTextFormatLoader
            {
            public:
                static void Process(Instances::fl_text::TextFormat* tf, Object* pobj);

            protected:
                // One style property put into tf: the value, read as text, sets the TextFormat property of the same
                // meaning (display is not supported).
                static void processSub(Instances::fl_text::TextFormat* tf, const ASString& name, const Value& val)
                {
                    StringBuffer buff;
                    val.Convert2String(buff).DoNotCheck();
                    const char* text = buff.ToCStr();
                    char* temp = NULL;
                    unsigned __int64 length = buff.GetSize();

                    if (name == "color")
                    {
                        // "#rrggbb"
                        unsigned long colour = SFstrtol(text + 1, &temp, 16);
                        tf->mColor.SetUInt32(colour);
                    }
                    else if (name == "display")
                    {
                        // not supported
                    }
                    else if (name == "fontFamily")
                    {
                        tf->mFont = val;
                    }
                    else if (name == "fontSize")
                    {
                        float number = (float)SFstrtod(text, &temp);
                        tf->mSize.SetNumber(number);
                    }
                    else if (name == "fontStyle")
                    {
                        if (!SFstrncmp("normal", text, (length < 4) ? length : 4))
                            tf->mItalic.SetBool(false);
                        else if (!SFstrncmp("italic", text, (length < 9) ? length : 9))
                            tf->mItalic.SetBool(true);
                    }
                    else if (name == "fontWeight")
                    {
                        if (!SFstrncmp("normal", text, (length < 6) ? length : 6))
                            tf->mBold.SetBool(false);
                        else if (!SFstrncmp("bold", text, (length < 4) ? length : 4))
                            tf->mBold.SetBool(true);
                    }
                    else if (name == "kerning")
                    {
                        if (!SFstrncmp("false", text, (length < 5) ? length : 5))
                            tf->mKerning.SetBool(false);
                        else if (!SFstrncmp("true", text, (length < 4) ? length : 4))
                            tf->mKerning.SetBool(true);
                    }
                    else if (name == "leading")
                    {
                        float number = (float)SFstrtod(text, &temp);
                        tf->mLeading.SetNumber(number);
                    }
                    else if (name == "letterSpacing")
                    {
                        float number = (float)SFstrtod(text, &temp);
                        tf->mLetterSpacing.SetNumber(number);
                    }
                    else if (name == "marginLeft")
                    {
                        float number = (float)SFstrtod(text, &temp);
                        tf->mLeftMargin.SetNumber(number);
                    }
                    else if (name == "marginRight")
                    {
                        float number = (float)SFstrtod(text, &temp);
                        tf->mRightMargin.SetNumber(number);
                    }
                    else if (name == "textAlign")
                    {
                        tf->mAlign = val;
                    }
                    else if (name == "textDecoration")
                    {
                        if (!SFstrncmp("none", text, (length < 4) ? length : 4))
                            tf->mUnderline.SetBool(false);
                        else if (!SFstrncmp("underline", text, (length < 9) ? length : 9))
                            tf->mUnderline.SetBool(true);
                    }
                    else if (name == "textIndent")
                    {
                        float number = (float)SFstrtod(text, &temp);
                        tf->mIndent.SetNumber(number);
                    }
                }
            };

            // Every dynamic property of pobj whose name is a string, with its value, set on tf.
            void CSSTextFormatLoader::Process(Instances::fl_text::TextFormat* tf, Object* pobj)
            {
                GlobalSlotIndex slot(0);
                while ((slot = pobj->GetNextDynPropIndex(slot)).Get())
                {
                    Value name, value;
                    pobj->GetNextPropertyName(name, slot);
                    pobj->GetNextPropertyValue(value, slot);
                    if (name.IsString())
                    {
                        processSub(tf, name.AsString(), value);
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_CSSTextFormatLoader_Process

// @f4 0x1423b20f0  Scaleform/gfx/as3/obj/text/as3_obj_text_textformat.cpp:426
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_SetTextFormat {
namespace Scaleform {

template <int Stat>
class NewOverrideBase {
};

template <class T>
class Ptr {
public:
    T* pObject;
};

template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }

private:
    T* pV;
};

class MemoryHeap;

class String {
public:
    struct DataDesc {
        size_t Size;
        int32_t RefCount;
        char Data[1];
    };

    enum {
        Flag_HeapTypeBits = 0x03
    };

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(Flag_HeapTypeBits));
    }

    const char* ToCStr() const {
        return GetData()->Data;
    }

    size_t GetSize() const {
        return GetData()->Size & ~(static_cast<size_t>(1) << (sizeof(size_t) * 8 - 1));
    }

    size_t GetLength() const;
    bool IsEmpty() const { return GetLength() == 0; }

private:
    size_t HeapTypeBits;
};

class StringDH : public String {
private:
    MemoryHeap* pHeap;
};

namespace Render {
namespace Text {

class Allocator;
class HTMLImageTagDesc;
class FontHandle;

inline int16_t TwipsToPixels(int16_t v) {
    return static_cast<int16_t>(v / 20);
}

inline float TwipsToPixels(float v) {
    return v * 0.05f;
}

class ParagraphFormat : public NewOverrideBase<74> {
public:
    enum AlignType {
        Align_Left    = 0,
        Align_Right   = 1,
        Align_Justify = 2,
        Align_Center  = 3
    };

    enum PresentMaskBits {
        PresentMask_Alignment   = 0x0001,
        PresentMask_BlockIndent = 0x0002,
        PresentMask_Indent      = 0x0004,
        PresentMask_Leading     = 0x0008,
        PresentMask_LeftMargin  = 0x0010,
        PresentMask_RightMargin = 0x0020,
        PresentMask_TabStops    = 0x0040,
        PresentMask_Bullet      = 0x0080,
        PresentMask_AlignShift  = 9,
        PresentMask_AlignMask   = 3,
        PresentMask_BulletValue = 0x8000
    };

    bool IsAlignmentSet() const   { return (PresentMask & PresentMask_Alignment) != 0; }
    bool IsBlockIndentSet() const { return (PresentMask & PresentMask_BlockIndent) != 0; }
    bool IsIndentSet() const      { return (PresentMask & PresentMask_Indent) != 0; }
    bool IsLeadingSet() const     { return (PresentMask & PresentMask_Leading) != 0; }
    bool IsLeftMarginSet() const  { return (PresentMask & PresentMask_LeftMargin) != 0; }
    bool IsRightMarginSet() const { return (PresentMask & PresentMask_RightMargin) != 0; }
    bool IsTabStopsSet() const    { return (PresentMask & PresentMask_TabStops) != 0; }
    bool IsBulletSet() const      { return (PresentMask & PresentMask_Bullet) != 0; }

    AlignType GetAlignment() const {
        return static_cast<AlignType>((PresentMask >> PresentMask_AlignShift) & PresentMask_AlignMask);
    }

    uint32_t GetBlockIndent() const { return BlockIndent; }
    int32_t GetIndent() const       { return Indent; }
    int32_t GetLeading() const      { return Leading; }
    uint16_t GetLeftMargin() const  { return LeftMargin; }
    uint16_t GetRightMargin() const { return RightMargin; }
    bool IsBullet() const           { return IsBulletSet() && (PresentMask & PresentMask_BulletValue) != 0; }

    const unsigned int* GetTabStops(unsigned int* psize) const;

public:
    Allocator* pAllocator;
    unsigned int RefCount;
    unsigned int* pTabStops;
    unsigned short BlockIndent;
    short Indent;
    short Leading;
    unsigned short LeftMargin;
    unsigned short RightMargin;
    unsigned short PresentMask;
};

class TextFormat : public NewOverrideBase<74> {
public:
    enum FormatBits {
        Format_Bold      = 0x01,
        Format_Italic    = 0x02,
        Format_Underline = 0x04,
        Format_Kerning   = 0x08
    };

    enum PresentMaskBits {
        PresentMask_Color         = 0x0001,
        PresentMask_LetterSpacing = 0x0002,
        PresentMask_FontList      = 0x0004,
        PresentMask_FontSize      = 0x0008,
        PresentMask_Bold          = 0x0010,
        PresentMask_Italic        = 0x0020,
        PresentMask_Underline     = 0x0040,
        PresentMask_Kerning       = 0x0080,
        PresentMask_Url           = 0x0100
    };

    bool IsColorSet() const         { return (PresentMask & PresentMask_Color) != 0; }
    bool IsLetterSpacingSet() const { return (PresentMask & PresentMask_LetterSpacing) != 0; }
    bool IsFontListSet() const      { return (PresentMask & PresentMask_FontList) != 0; }
    bool IsFontSizeSet() const      { return (PresentMask & PresentMask_FontSize) != 0; }
    bool IsBoldSet() const          { return (PresentMask & PresentMask_Bold) != 0; }
    bool IsItalicSet() const        { return (PresentMask & PresentMask_Italic) != 0; }
    bool IsUnderlineSet() const     { return (PresentMask & PresentMask_Underline) != 0; }
    bool IsKerningSet() const       { return (PresentMask & PresentMask_Kerning) != 0; }
    bool IsUrlSet() const           { return (PresentMask & PresentMask_Url) != 0 && !Url.IsEmpty(); }

    bool IsBold() const      { return (FormatFlags & Format_Bold) != 0; }
    bool IsItalic() const    { return (FormatFlags & Format_Italic) != 0; }
    bool IsUnderline() const { return (FormatFlags & Format_Underline) != 0; }
    bool IsKerning() const   { return (FormatFlags & Format_Kerning) != 0; }

    uint32_t GetColor32() const        { return ColorV; }
    float GetLetterSpacing() const     { return static_cast<float>(TwipsToPixels(LetterSpacing)); }
    float GetFontSize() const          { return TwipsToPixels(static_cast<float>(FontSize)); }
    const String& GetUrl() const       { return Url; }
    const String& GetFontList() const;

public:
    Allocator* pAllocator;
    unsigned int RefCount;
    StringDH FontList;
    StringDH Url;
    Ptr<HTMLImageTagDesc> pImageDesc;
    Ptr<FontHandle> pFontHandle;
    unsigned long ColorV;
    short LetterSpacing;
    unsigned short FontSize;
    unsigned char FormatFlags;
    unsigned short PresentMask;
};

} // namespace Text
} // namespace Render

namespace GFx {

struct ASStringNode {
    uint8_t Pad00[0x18];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
    void ReleaseNode();
};

class ASString {
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }

    ~ASString() {
        pNode->Release();
    }

    ASStringNode* pNode;
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char* pstr);
    ASStringNode* CreateStringNode(const char* pstr, size_t length);

    ASString CreateEmptyString() {
        return ASString(&EmptyStringNode);
    }

    ASString CreateString(const char* pstr) {
        return ASString(CreateStringNode(pstr));
    }

    ASString CreateString(const String& str) {
        return ASString(CreateStringNode(str.ToCStr(), str.GetSize()));
    }

public:
    uint8_t Pad00[0x68];
    ASStringNode EmptyStringNode;
};

namespace AS3 {

class VM;
class Traits;

class StringManager {
public:
    ASString CreateEmptyString() {
        return pStringManager->CreateEmptyString();
    }

    ASString CreateString(const char* pstr) {
        return pStringManager->CreateString(pstr);
    }

    ASString CreateString(const String& str) {
        return pStringManager->CreateString(str);
    }

public:
    uint8_t Pad00[0x208];
    ASStringManager* pStringManager;
};

class Value {
public:
    typedef double Number;

    enum KindType {
        kUndefined = 0,
        kBoolean   = 1,
        kInt       = 2,
        kUInt      = 3,
        kNumber    = 4,
        kThunkFunction = 9,
        kString    = 10
    };

    enum {
        kindMask      = 0x1F,
        weakRefOffset = 9,
        weakRefMask   = 1 << weakRefOffset
    };

    struct VStruct {
        void* _1;
        void* _2;
    };

    union VU {
        bool _bool;
        int32_t _int;
        uint32_t _uint;
        Number _number;
        VStruct _struct;
    };

    Value() : Flags(kUndefined) {
        Bonus.pWeakProxy = NULL;
    }

    explicit Value(bool v) : Flags(kBoolean) {
        Bonus.pWeakProxy = NULL;
        value._bool = v;
    }

    explicit Value(uint32_t v) : Flags(kUInt) {
        Bonus.pWeakProxy = NULL;
        value._uint = v;
    }

    explicit Value(Number v) : Flags(kNumber) {
        Bonus.pWeakProxy = NULL;
        value._number = v;
    }

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        other.AddRef();
    }

    ~Value() {
        if (IsRefCounted()) {
            Release();
        }
    }

    Value& operator=(const Value& other) {
        Assign(other);
        return *this;
    }

    Value& operator=(const ASString& other) {
        Assign(other);
        return *this;
    }

    void Assign(const Value& other);
    void Assign(const ASString& other);

    static const Value& GetNull();

private:
    KindType GetKind() const {
        return static_cast<KindType>(Flags & kindMask);
    }

    bool IsRefCounted() const {
        return GetKind() > kThunkFunction;
    }

    bool IsWeakRef() const {
        return ((Flags >> weakRefOffset) & 1) != 0;
    }

    void AddRef() const {
        if (IsRefCounted()) {
            if (IsWeakRef()) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

    void Release() {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            ReleaseInternal();
        }
    }

    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    void ReleaseInternal();

public:
    uint32_t Flags;
    union {
        void* pWeakProxy;
    } Bonus;
    VU value;
};

template <int Stat>
class RefCountBaseGC {
public:
    enum {
        RefCount_Mask = 0x3FFFFF,
        AddRef_ClearMask = 0x8FBFFFFF
    };

    void AddRef() const {
        RefCount = (RefCount + 1) & AddRef_ClearMask;
    }

    void Release() const {
        if (RefCount & RefCount_Mask) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

public:
    uint8_t Pad00[0x20];
    mutable uint32_t RefCount;
    uint32_t Pad24;
};

template <class T>
class SPtr {
public:
    SPtr(const Pickable<T>& p) : pObject(p.GetPtr()) {}

    ~SPtr() {
        Release();
    }

    SPtr& operator=(const SPtr& other) {
        SetPtr(other.pObject);
        return *this;
    }

    SPtr& operator=(T* p) {
        SetPtr(p);
        return *this;
    }

    T* operator->() const { return pObject; }

private:
    void Release() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    void SetPtr(T* p) {
        if (p != pObject) {
            if (p) {
                p->AddRef();
            }
            Release();
            pObject = p;
        }
    }

public:
    T* pObject;
};

namespace Impl {

class SparseArray {
public:
    void Resize(size_t newSize);
    void Set(size_t ind, const Value& v);
};

} // namespace Impl

namespace Instances {

namespace fl {

class Object : public RefCountBaseGC<328> {
public:
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const;
    StringManager& GetStringManager() const;

public:
    Traits* pTraits;
    uint8_t Pad30[0x10];
};

class Array : public Object {
public:
    void Resize(int32_t size) { SA.Resize(size); }
    void Set(size_t ind, const Value& v) { SA.Set(ind, v); }

public:
    Impl::SparseArray SA;
};

} // namespace fl

} // namespace Instances

class VM {
public:
    StringManager& GetStringManager() const { return *StringManagerRef; }
    Pickable<Instances::fl::Array> MakeArray() const;

public:
    uint8_t Pad00[0x10];
    StringManager* StringManagerRef;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }

public:
    uint8_t Pad00[0x80];
    VM* pVM;
};

inline VM& Instances::fl::Object::GetVM() const {
    return GetTraits().GetVM();
}

inline StringManager& Instances::fl::Object::GetStringManager() const {
    return GetVM().GetStringManager();
}

namespace Instances {
namespace fl_text {

class TextFormat : public fl::Object {
public:
    void SetTextFormat(const Render::Text::ParagraphFormat& parafmt, const Render::Text::TextFormat& fmt);

public:
    Value mAlign;
    Value mBlockIndent;
    Value mBullet;
    Value mBold;
    Value mColor;
    Value mFont;
    Value mItalic;
    Value mIndent;
    Value mKerning;
    Value mLeading;
    Value mLeftMargin;
    Value mRightMargin;
    Value mLetterSpacing;
    Value mSize;
    SPtr<fl::Array> mTabStops;
    Value mTarget;
    Value mUnderline;
    Value mUrl;
};

// src: PC_PDB_2019 0x1423b20f0
void TextFormat::SetTextFormat(const Render::Text::ParagraphFormat& parafmt, const Render::Text::TextFormat& fmt) {
    StringManager& sm = GetStringManager();
    ASString NullString = sm.CreateEmptyString();
    Value n = Value::GetNull();
    Value r;

    if (parafmt.IsAlignmentSet()) {
        const char* palign = "left";
        switch (parafmt.GetAlignment()) {
        case Render::Text::ParagraphFormat::Align_Center:
            palign = "center";
            break;
        case Render::Text::ParagraphFormat::Align_Right:
            palign = "right";
            break;
        case Render::Text::ParagraphFormat::Align_Justify:
            palign = "justify";
            break;
        default:
            break;
        }
        mAlign = sm.CreateString(palign);
    } else {
        mAlign = NullString;
    }

    mBlockIndent = parafmt.IsBlockIndentSet() ? Value(parafmt.GetBlockIndent()) : n;
    mBold = fmt.IsBoldSet() ? Value(fmt.IsBold()) : n;
    mItalic = fmt.IsItalicSet() ? Value(fmt.IsItalic()) : n;
    mUnderline = fmt.IsUnderlineSet() ? Value(fmt.IsUnderline()) : n;
    mBullet = parafmt.IsBulletSet() ? Value(parafmt.IsBullet()) : n;
    mColor = fmt.IsColorSet() ? Value(Value::Number(fmt.GetColor32() & 0xFFFFFFu)) : n;
    mFont = fmt.IsFontListSet() ? sm.CreateString(fmt.GetFontList()) : NullString;
    mIndent = parafmt.IsIndentSet() ? Value(Value::Number(parafmt.GetIndent())) : n;
    mKerning = fmt.IsKerningSet() ? Value(fmt.IsKerning()) : n;
    mLeading = parafmt.IsLeadingSet() ? Value(Value::Number(parafmt.GetLeading())) : n;
    mLeftMargin = parafmt.IsLeftMarginSet() ? Value(Value::Number(parafmt.GetLeftMargin())) : n;
    mLetterSpacing = fmt.IsLetterSpacingSet() ? Value(Value::Number(fmt.GetLetterSpacing())) : n;
    mRightMargin = parafmt.IsRightMarginSet() ? Value(Value::Number(parafmt.GetRightMargin())) : n;
    mSize = fmt.IsFontSizeSet() ? Value(Value::Number(fmt.GetFontSize())) : n;
    mTarget = NullString;
    mUrl = fmt.IsUrlSet() ? sm.CreateString(fmt.GetUrl()) : NullString;

    if (parafmt.IsTabStopsSet()) {
        unsigned int num = 0;
        const unsigned int* ptabstops = parafmt.GetTabStops(&num);
        SPtr<fl::Array> arr = GetVM().MakeArray();
        arr->Resize(num);
        for (unsigned int i = 0; i < num; ++i) {
            arr->Set(i, Value(Value::Number(ptabstops[i])));
        }
        mTabStops = arr;
    } else {
        mTabStops = NULL;
    }
}

} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextFormat_SetTextFormat

// @f4 0x1423b3270  Scaleform/gfx/as3/obj/text/as3_obj_text_textfield.cpp:273
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_antiAliasTypeGet {
// An interned Scaleform string node.  src: modding community (Scaleform ASStringNode)
struct ASStringNode {
    uint8_t unk00[0x18];
    int32_t refCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

// A counted Scaleform string.  src: modding community (Scaleform ASString)
struct ASString {
    explicit ASString(ASStringNode* node) : node(node) { ++node->refCount; }
    ~ASString() {
        if (--node->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        }
    }
    ASString& operator=(const ASString& other) {
        ++other.node->refCount;
        ASStringNode* old = node;
        if (--old->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        node = other.node;
        return *this;
    }

    ASStringNode* node;
};

struct StringManager;
ASStringNode* Scaleform_GFx_ASStringManager_CreateConstStringNode(StringManager* manager, const char* text, size_t length, void* unused);

struct MovieOptions {
    uint8_t unk00[0x148];
    uint8_t flags;
};

struct DisplayObject {
    uint8_t unk00[0xe0];
    MovieOptions* options;
};

struct StringManager {
    uint8_t unk00[0x208];
    StringManager* strings;
};

struct VM {
    uint8_t unk00[0x10];
    StringManager* root;
};

struct Traits {
    uint8_t unk00[0x80];
    VM* holder;
};

struct TextField {
    void Scaleform_GFx_AS3_Instances_fl_text_TextField_antiAliasTypeGet(ASString* result);

    uint8_t unk00[0x28];
    Traits* context;
    uint8_t unk30[0x30];
    DisplayObject* movie;
};

// Returns the movie's quality mode name ("advanced" or "normal").
void TextField::Scaleform_GFx_AS3_Instances_fl_text_TextField_antiAliasTypeGet(ASString* result) {
    const char* mode = (movie->options->flags & 0x40) ? "advanced" : "normal";
    StringManager* strings = context->holder->root->strings;
    *result = ASString(Scaleform_GFx_ASStringManager_CreateConstStringNode(strings, mode, strlen(mode), 0));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_antiAliasTypeGet

// @f4 0x1423b39d0  Scaleform/gfx/as3/obj/text/as3_obj_text_textfield.cpp:442
struct UnkValueA;
struct UnkValueB;

void Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(UnkValueA* value, void* source);
void Scaleform_Render_Text_TextFormat_dtor(UnkValueA* value);
void Scaleform_Render_Text_ParagraphFormat_dtor(UnkValueB* value);

struct UnkValueA
{
    explicit UnkValueA(void* source) { Scaleform_Render_Text_TextFormat_ctor_MemoryHeap(this, source); }
    ~UnkValueA() { Scaleform_Render_Text_TextFormat_dtor(this); }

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
};

struct UnkValueB
{
    UnkValueB() : unk00(0), unk08(1), unk10(0), unk18(0), unk20(0) {}
    ~UnkValueB() { Scaleform_Render_Text_ParagraphFormat_dtor(this); }

    uint64_t unk00;
    uint32_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct UnkConverterB
{
    UnkValueB Scaleform_Render_Text_ParagraphFormat_Merge(const UnkValueB& value);
};

struct UnkConverterA
{
    UnkValueA Scaleform_Render_Text_TextFormat_Merge(const UnkValueA& value);
};

struct UnkTarget
{
    void Scaleform_Render_Text_StyledText_SetDefaultTextFormat(const UnkValueA& value);
    void Scaleform_Render_Text_StyledText_SetDefaultParagraphFormat(const UnkValueB& value);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    UnkConverterB* converterB;  // 30
    UnkConverterA* converterA;  // 38
};

struct UnkHolder
{
    uint64_t unk00;
    uint64_t unk08;
    UnkTarget* target;  // 10
};

struct UnkNode
{
    bool Scaleform_GFx_TextField_HasStyleSheet();

    void SetA(const UnkValueA& value)
    {
        holder->target->Scaleform_Render_Text_StyledText_SetDefaultTextFormat(value);
        flags |= 0x10000;
    }

    void SetB(const UnkValueB& value)
    {
        holder->target->Scaleform_Render_Text_StyledText_SetDefaultParagraphFormat(value);
        flags |= 0x10000;
    }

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
    UnkHolder* holder;  // E0
    uint64_t unkE8;
    uint64_t unkF0;
    uint32_t unkF8;
    uint32_t flags;  // FC
};

struct UnkProvider
{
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
    virtual void v0A();
    virtual void v0B();
    virtual void v0C();
    virtual void v0D();
    virtual void v0E();
    virtual void v0F();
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
    virtual void v1A();
    virtual void v1B();
    virtual void v1C();
    virtual void v1D();
    virtual void v1E();
    virtual void v1F();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2A();
    virtual void v2B();
    virtual void v2C();
    virtual void v2D();
    virtual void v2E();
    virtual void v2F();
    virtual void* GetSource();  // 180
};

struct UnkLevel3
{
    uint64_t unk00;
    uint64_t unk08;
    UnkProvider* provider;  // 10
};

struct UnkLevel2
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
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    UnkLevel3* level3;  // 2D0
};

struct UnkLevel1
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
    UnkLevel2* level2;  // 80
};

struct UnkArgument
{
    void Scaleform_GFx_AS3_Instances_fl_text_TextFormat_GetTextFormat(UnkValueB& out, const UnkValueA& value);
};

struct UnkOwner
{
    void Scaleform_GFx_AS3_Instances_fl_text_TextField_defaultTextFormatSet(void* unused, UnkArgument* argument);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    UnkLevel1* level1;  // 28
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    UnkNode* node;  // 60
};

void UnkOwner::Scaleform_GFx_AS3_Instances_fl_text_TextField_defaultTextFormatSet(void* unused, UnkArgument* argument)
{
    UnkNode* node = this->node;
    if (node->Scaleform_GFx_TextField_HasStyleSheet())
        return;

    UnkValueA source(level1->level2->level3->provider->GetSource());
    UnkValueB extra;
    argument->Scaleform_GFx_AS3_Instances_fl_text_TextFormat_GetTextFormat(extra, source);

    UnkTarget* target = node->holder->target;
    UnkConverterA* converterA = target->converterA;
    UnkConverterB* converterB = target->converterB;
    node->SetA(converterA->Scaleform_Render_Text_TextFormat_Merge(source));
    node->SetB(converterB->Scaleform_Render_Text_ParagraphFormat_Merge(extra));
}

// @f4 0x1423b3bd0  Scaleform/gfx/as3/obj/text/as3_obj_text_font.cpp:228
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_Font_enumerateFonts {
namespace Scaleform
{
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

namespace Alg
{
    unsigned char UpperBit(UPInt val);
}

struct AllocInfo
{
    AllocInfo(unsigned int statId = 0) : StatId(statId) {}

    unsigned int StatId;
};

class SysAllocPaged;
struct HeapDesc;
class LimitHandler;

class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(UPInt newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void* Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void Free(void* ptr) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

namespace Scaleform
{

template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C>
class FixedSizeHash
{
public:
    static UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
    {
        const unsigned char* data = (const unsigned char*)data_in;
        UPInt h = seed;
        while (size > 0)
        {
            size--;
            h = (h << 16) + (h << 6) - h + (UPInt)data[size];
        }
        return h;
    }

    UPInt operator()(const C& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(C);
        return SDBM_Hash(p, size);
    }
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C>
class IdentityHash
{
public:
    UPInt operator()(const C& data) const { return (UPInt)data; }
};

template <class C, class U, class HashF = FixedSizeHash<C> >
struct HashNode
{
    typedef C FirstType;
    typedef U SecondType;

    struct NodeHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template <class K>
        UPInt operator()(const K& data) const { return HashF()(data); }
    };

    struct NodeRef
    {
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        UPInt GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }

        const C* pFirst;
        const U* pSecond;
    };

    HashNode() {}
    HashNode(const C& f, const U& s) : First(f), Second(s) {}
    HashNode(const HashNode& src) : First(src.First), Second(src.Second) {}
    HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    void operator=(const NodeRef& src)
    {
        First = *src.pFirst;
        Second = *src.pSecond;
    }
#ifdef SF_HASHNODE_ASSIGN_DECLARED
    HashNode& operator=(const HashNode& src);
#endif

    UPInt GetHash() const { return HashF()(First); }

    bool operator==(const NodeRef& src) const { return (First == *src.pFirst); }

    C First;
    U Second;
};

template <class T, int SID>
struct AllocatorGH
{
    static void* Alloc(void*, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->Alloc(size, &info);
    }
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class T, int SID>
struct AllocatorDH
{
    static void* Alloc(void* pheap, UPInt size)
    {
        AllocInfo info(SID);
        return (pheap)->Alloc(size, &info);
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetEntry
{
public:
    HashsetEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetEntry(const HashsetEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    HashsetCachedNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    template <class K>
    HashsetCachedNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    void SetCachedHash(UPInt hashValue) { HashValue = hashValue; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    UPInt HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    HashsetNodeEntry(const C& key, SPInt next) : NextInChain(next), Value(key) {}
    HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    template <class K>
    HashsetNodeEntry(const K& key, SPInt next) : NextInChain(next), Value(key) {}

    bool IsEmpty() const { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(UPInt) {}
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    SPInt NextInChain;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> SelfType;
    typedef Allocator AllocatorType;
    typedef Entry EntryType;

    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };

    HashSetBase() : pTable(0) {}
    ~HashSetBase() { Clear(); }

    struct ConstIterator
    {
        const C& operator*() const { return pHash->E(Index).Value; }

        void operator++()
        {
            if (Index <= (SPInt)pHash->pTable->SizeMask)
            {
                Index++;
                while ((UPInt)Index <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    Index++;
            }
        }

        bool operator==(const ConstIterator& it) const
        {
            if (IsEnd() && it.IsEnd())
                return true;
            else
                return (pHash == it.pHash) && (Index == it.Index);
        }
        bool operator!=(const ConstIterator& it) const { return !(*this == it); }

        bool IsEnd() const { return (pHash == 0) || (pHash->pTable == 0) || (Index > (SPInt)pHash->pTable->SizeMask); }

        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const SelfType* h, SPInt index) : pHash(h), Index(index) {}

        const SelfType* pHash;
        SPInt Index;
    };

    void Clear()
    {
        if (pTable)
        {
            UPInt i, n = pTable->SizeMask;
            for (i = 0; i <= n; i++)
            {
                Entry* e = &E(i);
                if (!e->IsEmpty())
                    e->Clear();
            }
            Allocator::Free(pTable);
            pTable = 0;
        }
    }
    void CheckExpand(void* pheapAddr);

    bool IsEmpty() const { return pTable == 0 || pTable->EntryCount == 0; }
    UPInt GetSize() const { return pTable == 0 ? 0 : (UPInt)pTable->EntryCount; }

    void SetCapacity(void* pheapAddr, UPInt newSize)
    {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pheapAddr, newRawSize);
    }

    ConstIterator Begin() const
    {
        if (pTable == 0)
            return ConstIterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return ConstIterator(this, i0);
    }
    ConstIterator End() const { return ConstIterator(0, 0); }

    struct Iterator : public ConstIterator
    {
        C& operator*() const { return const_cast<SelfType*>(ConstIterator::pHash)->E(ConstIterator::Index).Value; }

        Iterator() : ConstIterator(0, 0) {}
        Iterator(SelfType* h, SPInt i0) : ConstIterator(h, i0) {}
    };

    Iterator Begin()
    {
        if (pTable == 0)
            return Iterator(0, 0);

        UPInt i0 = 0;
        while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            i0++;
        return Iterator(this, i0);
    }

    void Assign(void* pmemAddr, const SelfType& src);

    template <class CRef>
    void Set(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        SPInt index = (SPInt)-1;

        if (pTable != 0)
            index = findIndexCore(key, hashValue & pTable->SizeMask);

        if (index >= 0)
        {
            E(index).Value = key;
        }
        else
        {
            add(pmemAddr, key, hashValue);
        }
    }


    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    template <class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt index = hashValue;
        const Entry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        while (1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }

            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue);

    Entry& E(UPInt index) { return ((Entry*)(pTable + 1))[index]; }
    const Entry& E(UPInt index) const { return ((const Entry*)(pTable + 1))[index]; }

    void setRawCapacity(void* pheapAddr, UPInt newSize);

    TableType* pTable;
};

}

namespace Scaleform
{
template <class C, class HashF = FixedSizeHash<C>, class AltHashF = HashF, class Allocator = AllocatorGH<C, 2>,
          class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    HashSet() {}
    ~HashSet() {}
};

template <class C, class U, class HashF = FixedSizeHash<C>, class Allocator = AllocatorGH<C, 2>,
          class HashNode = Scaleform::HashNode<C, U, HashF>,
          class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
          class Container = HashSet<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, Allocator, Entry> >
class Hash
{
public:
    typedef HashSetBase<HashNode, typename HashNode::NodeHashF, typename HashNode::NodeAltHashF, Allocator, Entry> BaseType;

    struct ConstIterator : public BaseType::ConstIterator
    {
        ConstIterator(const typename BaseType::ConstIterator& it) : BaseType::ConstIterator(it) {}
        const HashNode* operator->() const { return &**this; }
    };

    ConstIterator Begin() const { return ConstIterator(mHash.Begin()); }

    Container mHash;
};

class String
{
public:
    struct DataDesc
    {
        UPInt GetSize() const { return Size & 0x7FFFFFFFFFFFFFFFULL; }

        UPInt Size;
        volatile int RefCount;
        char Data[1];
    };

    struct NoCaseHashFunctor
    {
        UPInt operator()(const String& data) const;
    };

    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(UPInt)3); }
    const char* ToCStr() const { return GetData()->Data; }
    UPInt GetSize() const { return GetData()->GetSize(); }

    union
    {
        DataDesc* pData;
        UPInt HeapTypeBits;
    };
};

template <class C, class U = String>
class StringHash : public Hash<C, U, String::NoCaseHashFunctor, AllocatorGH<C, 2> >
{
};

template <>
HashSetBase<HashNode<String, String, String::NoCaseHashFunctor>, HashNode<String, String, String::NoCaseHashFunctor>::NodeHashF,
            HashNode<String, String, String::NoCaseHashFunctor>::NodeAltHashF, AllocatorGH<String, 2>,
            HashsetCachedNodeEntry<HashNode<String, String, String::NoCaseHashFunctor>,
                                   HashNode<String, String, String::NoCaseHashFunctor>::NodeHashF> >::~HashSetBase();

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();

    volatile int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
    C* operator->() const { return pObject; }

    C* pObject;
};

template <class T>
class Pickable
{
public:
    T* operator->() const { return pV; }
    T* GetPtr() const { return pV; }

    T* pV;
};

class StringDataPtr
{
public:
    template <UPInt N>
    StringDataPtr(const char (&str)[N]) : pStr(str), Size(N - 1) {}

    const char* pStr;
    UPInt Size;
};

namespace Render
{
    class Font : public RefCountVImpl
    {
    };
}

namespace GFx
{
    class MovieDef;
    class FontLib;
    class FontProvider;

    class ASStringManager;

    struct ASStringNode
    {
        void AddRef() { ++RefCount; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }
        void ReleaseNode();

        const char* pData;
        ASStringManager* pManager;
        ASStringNode* pNextAlloc;
        unsigned int RefCount;
        unsigned int HashFlags;
        unsigned int Size;
    };

    class ASStringManager
    {
    public:
        ASStringNode* CreateStringNode(const char* pstr, UPInt length);
        ASStringNode* CreateStringNode(const String& str) { return CreateStringNode(str.ToCStr(), str.GetSize()); }
    };

    class ASString
    {
    public:
        ASStringManager* GetManager() const { return pNode->pManager; }
        void AssignNode(ASStringNode* pnode)
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }
        void operator=(const String& str) { AssignNode(GetManager()->CreateStringNode(str)); }

        ASStringNode* pNode;
    };

    class State : public RefCountVImpl
    {
    public:
        enum StateType
        {
            State_FontLib = 20,
            State_FontProvider = 22
        };
    };

    class StateBag
    {
    public:
        virtual ~StateBag();
        virtual void SetState(State::StateType state, State* pstate);
        virtual State* GetStateAddRef(State::StateType state) const;
        virtual State* GetStateAddRef2(State::StateType state) const = 0;

        Ptr<FontLib> GetFontLib() const { return *(FontLib*)GetStateAddRef2(State::State_FontLib); }
        Ptr<FontProvider> GetFontProvider() const { return *(FontProvider*)GetStateAddRef2(State::State_FontProvider); }
    };

    class FontLib : public State
    {
    public:
        void LoadFonts(HashSet<Ptr<Render::Font> >& fonts);
    };

    class FontProvider : public State
    {
    public:
        virtual Render::Font* CreateFont(const char* pname, unsigned fontFlags) = 0;
        virtual void LoadFontNames(StringHash<String>& fontnames) = 0;
    };

    class ResourceVisitor;

    class Movie
    {
    public:
        virtual ~Movie();
        virtual MovieDef* GetMovieDef() const = 0;

        int RefCount;
    };

    class MovieImpl : public Movie, public StateBag
    {
    public:
        void LoadRegisteredFonts(HashSet<Ptr<Render::Font> >& fonts);
    };
}
}

// MovieDef::ResourceVisitor and the fonts visitor: unnamed vftables.
extern const void* const Scaleform_GFx_MovieDef_ResourceVisitor_vftable[];
extern const void* const Scaleform_GFx_AS3_Classes_fl_text_Font_enumerateFonts_FontsVisitor_vftable[];
extern const char str_flash_text_Font[16];   // "flash.text.Font"

namespace Scaleform
{
namespace GFx
{
    class ResourceVisitor
    {
    public:
        ResourceVisitor(const void* const* vt) { vfptr = vt; }
        ~ResourceVisitor() { vfptr = Scaleform_GFx_MovieDef_ResourceVisitor_vftable; }

        const void* const* vfptr;
    };

    class FontsVisitor : public ResourceVisitor
    {
    public:
        FontsVisitor(HashSet<Ptr<Render::Font> >& fonts) : ResourceVisitor(Scaleform_GFx_AS3_Classes_fl_text_Font_enumerateFonts_FontsVisitor_vftable), Fonts(fonts) {}

        HashSet<Ptr<Render::Font> >& Fonts;
    };

    class MovieDef
    {
    public:
        enum VisitResourceMask
        {
            ResVisit_Fonts = 0x01
        };
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void vf70();
        virtual void vf78();
        virtual void vf80();
        virtual void vf88();
        virtual void vf90();
        virtual void vf98();
        virtual void vfa0();
        virtual void vfa8();
        virtual void vfb0();
        virtual void vfb8();
        virtual void vfc0();
        virtual void vfc8();
        virtual void VisitResources(ResourceVisitor* pvisitor, unsigned visitMask) = 0;
    };

    namespace AS3
    {
        class VM;
        class Traits;
        class Class;
        class VMAppDomain;
        class MovieRoot;
        class Object;

        template <int Stat>
        class RefCountBaseGC
        {
        public:
            virtual ~RefCountBaseGC();

            void AddRef() const
            {
                ++RefCount;
                RefCount &= ~0x70400000;
            }
            void Release() const
            {
                if ((RefCount & 0x3FFFFF) != 0)
                {
                    --RefCount;
                    ReleaseInternal();
                }
            }

            void* unk08[3];
            mutable unsigned int RefCount;
            unsigned int unk24;

        private:
            void ReleaseInternal() const;
        };

        template <class T>
        class SPtr
        {
        public:
            SPtr() : pObject(NULL) {}
            ~SPtr()
            {
                if (pObject)
                {
                    if ((UPInt)pObject & 1)
                        pObject = (T*)((UPInt)pObject - 1);
                    else
                        pObject->Release();
                }
            }

            template <class U>
            SPtr& operator=(const Pickable<U>& v)
            {
                return Pick(v.GetPtr());
            }
            SPtr& Pick(T* p)
            {
                if (p != pObject)
                {
                    if (pObject)
                    {
                        if ((UPInt)pObject & 1)
                            pObject = (T*)((UPInt)pObject - 1);
                        else
                            pObject->Release();
                    }
                    pObject = p;
                }
                return *this;
            }

            T* GetPtr() const { return pObject; }
            T* operator->() const { return pObject; }

            T* pObject;
        };

        class Value
        {
        public:
            template <class T>
            Value(const SPtr<T>& v) : Flags(0), Bonus(0)
            {
                AssignUnsafe(v.GetPtr());
            }
            enum KindType
            {
                kUndefined = 0
            };
            ~Value()
            {
                if (IsRefCounted())
                {
                    if (IsWeakRef())
                        ReleaseWeakRef();
                    else
                        ReleaseInternal();
                }
            }

            KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
            bool IsRefCounted() const { return GetKind() > 9; }
            bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            void AssignUnsafe(Object* v);

        private:
            void ReleaseWeakRef();
            void ReleaseInternal();

        public:
            unsigned Flags;
            void* Bonus;
            union
            {
                Object* VObj;
                unsigned __int64 VU64[2];
            } value;
        };

        class Traits : public RefCountBaseGC<328>
        {
        public:
            VM& GetVM() const { return *pVM; }

            char unk28[0x80 - 0x28];
            VM* pVM;
        };

        class Object : public RefCountBaseGC<328>
        {
        public:
            Traits& GetTraits() const { return *pTraits; }
            VM& GetVM() const { return pTraits->GetVM(); }

            Traits* pTraits;
            void* unk30;
            void* unk38;
        };

        class Class : public Object
        {
        };

        namespace Impl
        {
            class SparseArray
            {
            public:
                void PushBack(const Value& v);
            };
        }

        namespace Instances
        {
            namespace fl
            {
                class Object : public AS3::Object
                {
                };

                class Array : public Object
                {
                public:
                    void PushBack(const Value& v) { SA.PushBack(v); }

                    Impl::SparseArray SA;
                };
            }

            namespace fl_text
            {
                class Font : public fl::Object
                {
                public:
                    Ptr<Render::Font> pFont;
                    ASString FontName;
                };
            }
        }

        class VM
        {
        public:
            Class* GetClass(const StringDataPtr& gname, VMAppDomain& appDomain);
            Pickable<Instances::fl::Array> MakeArray() const;
        };

        class MovieRoot
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            void* unk00[2];
            MovieImpl* pMovieImpl;
        };

        class ASVM : public VM
        {
        public:
            template <class T>
            bool ConstructInstance(SPtr<T>& result, Object* _class, unsigned argc = 0, const Value* argv = 0)
            {
                return _constructInstance(reinterpret_cast<SPtr<Object>&>(result), _class, argc, argv);
            }

            MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }
            VMAppDomain& GetCurrentAppDomain() const { return *CurrentDomain; }

        private:
            bool _constructInstance(SPtr<Object>& obj, Object* _class, unsigned argc, const Value* argv);

        public:
            char unk00[0x1a0];
            VMAppDomain* CurrentDomain;
            char unk1a8[0x2d0 - 0x1a8];
            MovieRoot* pMovieRoot;
        };

        namespace Classes
        {
            namespace fl_text
            {
                class Font : public Class
                {
                public:
                    void enumerateFonts(SPtr<Instances::fl::Array>& result, bool enumerateDeviceFonts);
                };

                // src: PC_PDB_2019 0x1423b3bd0
                void Font::enumerateFonts(SPtr<Instances::fl::Array>& result, bool enumerateDeviceFonts)
                {
                    ASVM& asvm = static_cast<ASVM&>(GetVM());
                    MovieImpl* proot = asvm.GetMovieImpl();
                    MovieDef* pdef = proot->GetMovieDef();

                    HashSet<Ptr<Render::Font> > fonts;
                    FontsVisitor fontsVisitor(fonts);
                    pdef->VisitResources(&fontsVisitor, MovieDef::ResVisit_Fonts);
                    proot->LoadRegisteredFonts(fonts);
                    FontLib* fl = proot->GetFontLib();
                    if (fl)
                        fl->LoadFonts(fonts);

                    Class* fontClass = asvm.GetClass(str_flash_text_Font, asvm.GetCurrentAppDomain());
                    Pickable<Instances::fl::Array> retVal = asvm.MakeArray();

                    for (HashSet<Ptr<Render::Font> >::ConstIterator iter = fonts.Begin(); !iter.IsEnd(); ++iter)
                    {
                        SPtr<Instances::fl_text::Font> font;
                        asvm.ConstructInstance(font, fontClass);
                        font->pFont = *iter;
                        retVal->PushBack(Value(font));
                    }

                    if (enumerateDeviceFonts)
                    {
                        FontProvider* fp = proot->GetFontProvider();
                        if (fp)
                        {
                            StringHash<String> deviceFontNames;
                            fp->LoadFontNames(deviceFontNames);
                            for (StringHash<String>::ConstIterator iter = deviceFontNames.Begin(); !iter.IsEnd(); ++iter)
                            {
                                SPtr<Instances::fl_text::Font> font;
                                asvm.ConstructInstance(font, fontClass);
                                font->FontName = iter->First;
                                retVal->PushBack(Value(font));
                            }
                        }
                    }

                    result = retVal;
                }
            }
        }
    }
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_Font_enumerateFonts

// @f4 0x1423b42c0  Scaleform/gfx/as3/obj/text/as3_obj_text_font.cpp:71
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_Font_fontStyleGet {
// src: PC_PDB_2019 0x1423b42c0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, FontFlags, GetFontStyleFlags)
        class Font
        {
        public:
            enum FontFlags
            {
                FF_Italic = 1,
                FF_Bold = 2,
                FF_BoldItalic = 3,
                FF_Style_Mask = 3
            };

            unsigned int GetFontStyleFlags() const { return Flags & FF_Style_Mask; }

            uint8_t unknown000[0x1c];
            unsigned int Flags;
        };
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, AddRef, Release)
        struct ASStringNode
        {
            void ReleaseNode();

            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            uint8_t unknown000[0x18];
            unsigned long RefCount;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, constructor, GetLength)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) { pNode = node; }

            unsigned int GetLength() const;
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (CreateConstStringNode, CreateConstString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* str, unsigned __int64 length, unsigned long stringFlags);

            ASString CreateConstString(const char* str) { return ASString(CreateConstStringNode(str, strlen(str), 0)); }
        };

        // src: PDB 1.10.155 (members, CreateConstString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateConstString(const char* str) const { return pStringManager->CreateConstString(str); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class VM;
            class WeakProxy;
            class Object;

            // src: PDB 1.10.155 (enum)
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (members, GetStringManager)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, kind helpers, SetNull, Assign, assignment, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9,
                    kObject = 12
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                };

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
                    VU(Object* v) { VS._1.VObj = v; }

                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                void SetKind(KindType v) { Flags = (Flags & ~0x1fu) | static_cast<unsigned long>(v); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }

                void SetNull()
                {
                    Release();
                    SetKind(kObject);
                    value = (Object*)0;
                }

                void Assign(const ASString& v);
                Value& operator=(const ASString& v)
                {
                    Assign(v);
                    return *this;
                }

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
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, members)
                    class Font : public fl::Object
                    {
                    public:
                        void fontStyleGet(Value& result);

                        Ptr<Render::Font> pFont;
                        ASString fontName;
                        ASString fontStyle;
                        ASString fontType;
                    };

                    void Font::fontStyleGet(Value& result)
                    {
                        Render::Font* font = pFont.GetPtr();
                        if (font)
                        {
                            // the style name follows the font's bold and italic bits
                            const unsigned int style = font->GetFontStyleFlags();
                            if (style & Render::Font::FF_BoldItalic)
                            {
                                result = GetVM().GetStringManager().CreateConstString("boldItalic");
                            }
                            else if (style & Render::Font::FF_Bold)
                            {
                                result = GetVM().GetStringManager().CreateConstString("bold");
                            }
                            else if (style & Render::Font::FF_Italic)
                            {
                                result = GetVM().GetStringManager().CreateConstString("italic");
                            }
                            else
                            {
                                result = GetVM().GetStringManager().CreateConstString("regular");
                            }
                        }
                        else if (fontStyle.GetLength() > 0)
                        {
                            result = fontStyle;
                        }
                        else
                        {
                            result.SetNull();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_Font_fontStyleGet

// @f4 0x1423b4410  Scaleform/gfx/as3/obj/text/as3_obj_text_font.cpp:93
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_Font_fontTypeGet {
// src: PC_PDB_2019 0x1423b4410
// Scaleform::GFx::AS3::Instances::fl_text::Font::fontTypeGet (the AS3 Font.fontType getter): "device" or
// "embedded" for a bound font, else the stored type string, else null.

namespace Scaleform {

namespace Render {
    // src: Scaleform GFx 4 (Render::Font, reduced)
    class Font
    {
    public:
        enum FontFlags
        {
            FF_DeviceFont = 0x10
        };

        bool IsDeviceFont() const { return ((Flags >> 4) & 1) != 0; }

        char unk00[0x1c];
        unsigned int Flags;   // 1C
    };
}

namespace GFx {

    // src: Scaleform GFx 4 (ASStringNode)
    struct ASStringNode
    {
        void AddRef() { ++RefCount; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }
        void ReleaseNode() throw();

        const char* pData;          // 00
        void* pManager;             // 08
        ASStringNode* pNextAlloc;   // 10
        unsigned int RefCount;      // 18
    };

    // src: Scaleform GFx 4 (ASConstString / ASString)
    class ASConstString
    {
    public:
        unsigned int GetLength() const throw();

    protected:
        ASStringNode* pNode;   // 00
    };

    class ASString : public ASConstString
    {
    public:
        explicit ASString(ASStringNode* pnode) { pNode = pnode; pNode->AddRef(); }
        ~ASString() { pNode->Release(); }
    };

    // src: Scaleform GFx 4 (ASStringManager)
    class ASStringManager
    {
    public:
        ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags) throw();

        ASString CreateConstString(const char* pstr) throw()
        {
            return ASString(CreateConstStringNode(pstr, strlen(pstr), 0));
        }
    };

namespace AS3 {

    // src: Scaleform GFx 4 (Value::ReleaseInternal)
    void Scaleform_GFx_AS3_Value_ReleaseInternal(class Value* value) throw();

    // src: Scaleform GFx 4 (AS3::Value, reduced)
    class Value
    {
    public:
        enum KindType
        {
            kObject = 12
        };

        // src: Scaleform GFx 4 (Value::VU: the payload)
        union VU
        {
            VU() {}
            explicit VU(void* pobj) { VS._1 = pobj; }

            struct
            {
                void* _1;
                void* _2;
            } VS;
        };

        void Assign(const ASString& v) throw();

        void SetNull()
        {
            Release();
            SetKind(kObject);
            value = VU((void*)0);
        }

    private:
        int GetKind() const { return Flags & 0x1f; }
        bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
        void SetKind(KindType k) { Flags = (Flags & ~0x1fu) | k; }
        void Release()
        {
            if (GetKind() > 9) {
                if (IsWeakRef())
                    ReleaseWeakRef();
                else
                    Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
        void ReleaseWeakRef() throw();

        unsigned int Flags;   // 00
        void* Bonus;          // 08
        VU value;             // 10
    };

    // src: Scaleform GFx 4 (StringManager, reduced)
    class StringManager
    {
    public:
        ASStringManager* GetStringManager() const { return pStringManager; }

        char unk000[0x208];
        ASStringManager* pStringManager;   // 208
    };

    // src: PC_PDB_2019 (VM, reduced)
    class VM
    {
    public:
        StringManager& GetStringManager() const { return *pStringManagerRef; }

        char unk00[0x10];
        StringManager* pStringManagerRef;   // 10 (StringManager&)
    };

    // src: Scaleform GFx 4 (Traits, reduced)
    class Traits
    {
    public:
        VM& GetVM() const { return *pVM; }

        char unk00[0x80];
        VM* pVM;   // 80 (VM&)
    };

namespace Instances { namespace fl_text {

    // src: PC_PDB_2019 (Instances::fl_text::Font, reduced)
    class Font
    {
    public:
        void fontTypeGet(Value& result);

    private:
        VM& GetVM() const { return pTraits->GetVM(); }

        char unk00[0x28];
        Traits* pTraits;              // 28
        char unk30[0x40 - 0x30];
        Render::Font* pFont;          // 40 (Ptr<Render::Font>)
        ASString fontName;            // 48
        ASString fontStyle;           // 50
        ASString fontType;            // 58
    };

    void Font::fontTypeGet(Value& result)
    {
        if (pFont) {
            if (pFont->IsDeviceFont())
                result.Assign(GetVM().GetStringManager().GetStringManager()->CreateConstString("device"));
            else
                result.Assign(GetVM().GetStringManager().GetStringManager()->CreateConstString("embedded"));
        } else {
            if (fontType.GetLength() != 0)
                result.Assign(fontType);
            else
                result.SetNull();
        }
    }

} }
}
} }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_Font_fontTypeGet

// @f4 0x1423b47c0  Scaleform/gfx/as3/obj/text/as3_obj_text_textfield.cpp:1214
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_getImageReference_AS3_Obj_Text_All {
// Scaleform_GFx_AS3_Instances_fl_text_TextField_getImageReference_AS3_Obj_Text_All: a script object's method that is not implemented: it returns an empty object pointer and prints a
// warning (kind 2) through the output of the object's machine. The object, its type, the machine, its output and the
// object pointer are private stand-ins in own words, with untouched fields named by offset.

struct FlashUI
{
    virtual void unknown000();
    virtual void Output(int kind, const char* text);
};

struct VM
{
    uint8_t unknown00[0x20];
    FlashUI* output;
};

struct Traits
{
    uint8_t unknown00[0x80];
    VM* machine;
};

// A counted pointer to a script object; empty here.
struct ObjectPointer
{
    ObjectPointer() : object(0) {}
    ~ObjectPointer();

    void* object;
};

struct TextField
{
    ObjectPointer Scaleform_GFx_AS3_Instances_fl_text_TextField_getImageReference_AS3_Obj_Text_All();

    uint8_t unknown00[0x28];
    Traits* type;
};

ObjectPointer TextField::Scaleform_GFx_AS3_Instances_fl_text_TextField_getImageReference_AS3_Obj_Text_All()
{
    ObjectPointer result;
    type->machine->output->Output(2, "The method TextField::getImageReference() is not implemented\n");
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_getImageReference_AS3_Obj_Text_All

// @f4 0x1423b4c80  Scaleform/gfx/as3/obj/text/as3_obj_text_textfield.cpp:1020
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_getLineText {
extern const char str_empty[];
namespace Scaleform {
class MemoryHeap {
    struct VirtualMethods {
        void (*precedingMethods[12])();
        void (*Free)(MemoryHeap*, void*);
    };
    const VirtualMethods* methods;

public:
    void Free(void* storage) { methods->Free(this, storage); }
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class String {
    struct DataDesc {
        size_t Size;
        volatile long RefCount;
        char Data[1];

        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }
    };

    uintptr_t TaggedData;
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(TaggedData & ~uintptr_t(3)); }

public:
    String();
    ~String() { GetData()->Release(); }
    void AppendString(const wchar_t* text, ptrdiff_t length);
    const char* ToCStr() const { return GetData()->Data; }
    size_t GetSize() const { return GetData()->Size & (size_t(-1) >> 1); }
};

namespace Render { namespace Text {
class DocView {
public:
    const wchar_t* GetLineText(unsigned lineIndex, size_t* length);
};
}}

namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString {
    ASStringNode* pNode;

public:
    explicit ASString(ASStringNode* node) : pNode(node) { ++pNode->RefCount; }
    ~ASString() { pNode->Release(); }
    ASString& operator=(const ASString& other)
    {
        ASStringNode* node = other.pNode;
        ++node->RefCount;
        pNode->Release();
        pNode = node;
        return *this;
    }
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char* text, size_t size);
    ASStringNode* CreateConstStringNode(const char* text, size_t size, unsigned long flags);

    ASString CreateString(const String& text)
    {
        return ASString(CreateStringNode(text.ToCStr(), text.GetSize()));
    }
    ASString CreateEmptyString() { return ASString(CreateConstStringNode(str_empty, 0, 0)); }
};

class TextField {
    unsigned char fieldState[0xe0];

public:
    Render::Text::DocView* pDocument;

    Render::Text::DocView* GetDocument() const { return pDocument; }
};

namespace AS3 {
class MovieRoot {
    unsigned char movieState[0x208];

public:
    ASStringManager* pStringManager;
};

class VM {
    unsigned char vmState[0x10];
    MovieRoot* pMovieRoot;

public:
    ASStringManager& GetStringManager() const { return *pMovieRoot->pStringManager; }
};

class Traits {
    unsigned char traitState[0x80];

public:
    VM* pVM;
};

namespace Instances { namespace fl_text {
class TextField {
    unsigned char objectState[0x28];
    Traits* pTraits;
    unsigned char displayState[0x30];
    GFx::TextField* pTextField;

    VM& GetVM() const { return *pTraits->pVM; }

public:
    void getLineText(ASString& result, long lineIndex);
};
// src: PC_PDB_2019 0x1423b4c80
void TextField::getLineText(ASString& result, long lineIndex)
{
    const unsigned index = static_cast<unsigned>(lineIndex);
    GFx::TextField* field = pTextField;
    size_t len = 0;
    Render::Text::DocView* document = field->GetDocument();
    const wchar_t* line = document->GetLineText(index, &len);
    if (line) {
        String str;
        str.AppendString(line, static_cast<ptrdiff_t>(len));
        result = GetVM().GetStringManager().CreateString(str);
    } else {
        result = GetVM().GetStringManager().CreateEmptyString();
    }
}
}}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_getLineText

// @f4 0x1423b4ee0  Scaleform/gfx/as3/obj/text/as3_obj_text_stylesheet.cpp:287
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_getStyle {
// src: PC_PDB_2019 0x1423b4ee0 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, enum values, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0 is the destructor; slot Free)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknownVirtual008();
        virtual void unknownVirtual010();
        virtual void unknownVirtual018();
        virtual void unknownVirtual020();
        virtual void unknownVirtual028();
        virtual void unknownVirtual030();
        virtual void unknownVirtual038();
        virtual void unknownVirtual040();
        virtual void unknownVirtual048();
        virtual void unknownVirtual050();
        virtual void unknownVirtual058();
        virtual void Free(void* p) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, DataDesc with members, Release, GetSize; constructor, destructor, GetData, ToCStr,
    // GetSize, AppendChar)
    class String
    {
    public:
        struct DataDesc
        {
            unsigned __int64 GetSize() const { return Size & 0x7fffffffffffffffull; }
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Scaleform_Memory_pGlobalHeap->Free(this);
                }
            }

            unsigned __int64 Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        // the low two bits of the pointer carry the heap type
        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(reinterpret_cast<unsigned __int64>(pData) & ~3ull); }
        const char* ToCStr() const { return GetData()->Data; }
        unsigned __int64 GetSize() const { return GetData()->GetSize(); }
        void AppendChar(unsigned long ch);

        union
        {
            DataDesc* pData;
            uint8_t unknown000[0x8];
        };
    };

    // src: PDB 1.10.155 (member, GetPtr, operator->)
    template <class Pointee>
    class Pickable
    {
    public:
        Pointee* GetPtr() const { return pV; }
        Pointee* operator->() const { return pV; }

        Pointee* pV;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, constructor, GetRed, GetGreen, GetBlue)
        class Color
        {
        public:
            struct Rgb32
            {
                unsigned char Blue;
                unsigned char Green;
                unsigned char Red;
                unsigned char Alpha;
            };

            Color(unsigned long raw) : Raw(raw) {}

            unsigned char GetRed() const { return Channels.Red; }
            unsigned char GetGreen() const { return Channels.Green; }
            unsigned char GetBlue() const { return Channels.Blue; }

            union
            {
                Rgb32 Channels;
                unsigned long Raw;
                uint8_t unknown000[0x4];
            };
        };

        namespace Text
        {
            // src: PDB 1.10.155 (function name): twentieths of a point to points
            template <class Number> Number FixpToPixels(Number fixp) { return Number(fixp / Number(20.)); }
            template <> inline float FixpToPixels(float fixp) { return fixp * 0.05f; }

            // src: PDB 1.10.155 (members, getters). The gap holds pointers, so it is 8-byte aligned.
            class TextFormat
            {
            public:
                bool IsBold() const { return (FormatFlags & 0x1) != 0; }
                bool IsItalic() const { return (FormatFlags & 0x2) != 0; }
                bool IsUnderline() const { return (FormatFlags & 0x4) != 0; }
                bool IsKerning() const { return (FormatFlags & 0x8) != 0; }

                Color GetColor() const { return Color(ColorV); }
                float GetLetterSpacing() const { return FixpToPixels(LetterSpacing); }
                float GetFontSize() const { return FixpToPixels((float)FontSize); }
                const String& GetFontList() const;

                // which values the format carries: one bit of PresentMask each
                bool IsBoldSet() const { return (PresentMask & 0x10) != 0; }
                bool IsItalicSet() const { return (PresentMask & 0x20) != 0; }
                bool IsUnderlineSet() const { return (PresentMask & 0x40) != 0; }
                bool IsKerningSet() const { return (PresentMask & 0x80) != 0; }
                bool IsFontSizeSet() const { return (PresentMask & 0x8) != 0; }
                bool IsFontListSet() const { return (PresentMask & 0x4) != 0; }
                bool IsColorSet() const { return (PresentMask & 0x1) != 0; }
                bool IsLetterSpacingSet() const { return (PresentMask & 0x2) != 0; }

                uint64_t unknown000[0x8];
                unsigned long ColorV;
                short LetterSpacing;
                unsigned short FontSize;
                unsigned char FormatFlags;
                unsigned short PresentMask;
            };

            // src: PDB 1.10.155 (members, AlignType, getters). The gap holds pointers, so it is 8-byte aligned.
            class ParagraphFormat
            {
            public:
                enum AlignType
                {
                    Align_Left = 0,
                    Align_Right = 1,
                    Align_Justify = 2,
                    Align_Center = 3
                };

                bool IsAlignmentSet() const { return (PresentMask & 0x1) != 0; }
                bool IsLeftAlignment() const { return IsAlignmentSet() && GetAlignment() == Align_Left; }
                bool IsRightAlignment() const { return IsAlignmentSet() && GetAlignment() == Align_Right; }
                bool IsCenterAlignment() const { return IsAlignmentSet() && GetAlignment() == Align_Center; }
                // the alignment sits in bits 9 and 10 of PresentMask
                AlignType GetAlignment() const { return (AlignType)((PresentMask & 0x600) >> 9); }

                int GetIndent() const { return Indent; }
                bool IsIndentSet() const { return (PresentMask & 0x4) != 0; }
                int GetLeading() const { return Leading; }
                bool IsLeadingSet() const { return (PresentMask & 0x8) != 0; }
                unsigned int GetLeftMargin() const { return LeftMargin; }
                bool IsLeftMarginSet() const { return (PresentMask & 0x10) != 0; }
                unsigned int GetRightMargin() const { return RightMargin; }
                bool IsRightMarginSet() const { return (PresentMask & 0x20) != 0; }

                uint8_t unknown000[0x1a];
                short Indent;
                short Leading;
                unsigned short LeftMargin;
                unsigned short RightMargin;
                unsigned short PresentMask;
            };

            // src: PDB 1.10.155 (members)
            class Style
            {
            public:
                TextFormat mTextFormat;
                ParagraphFormat mParagraphFormat;
            };

            // src: PDB 1.10.155 (KeyType, slots: the destructor, then the three GetStyle overloads)
            class StyleManagerBase
            {
            public:
                enum KeyType
                {
                    CSS_Tag = 0,
                    CSS_Class = 1
                };

                virtual ~StyleManagerBase();
                virtual const Style* GetStyle(KeyType kind, const String& key) const = 0;
                virtual const Style* GetStyle(KeyType kind, const char* key, unsigned __int64 keyLength) const = 0;
                virtual const Style* GetStyle(KeyType kind, const wchar_t* key, unsigned __int64 keyLength) const = 0;
            };
        }
    }

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
            uint8_t unknown01c[0x4];
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr, GetSize, operator[])
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
            unsigned int GetSize() const { return pNode->Size; }
            char operator[](unsigned int position) const { return pNode->pData[position]; }
        };

        // src: PDB 1.10.155 (base, constructor, destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
            ~ASString() { pNode->Release(); }
        };

        // src: PDB 1.10.155 (CreateStringNode, CreateString)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* chars);
            ASStringNode* CreateStringNode(const char* chars, unsigned __int64 count);

            ASString CreateString(const char* chars) { return ASString(CreateStringNode(chars)); }
            ASString CreateString(const String& text) { return ASString(CreateStringNode(text.ToCStr(), text.GetSize())); }
        };

        // src: PDB 1.10.155 (members, CreateString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* chars) const { return pStringManager->CreateString(chars); }
            ASString CreateString(const String& text) const { return pStringManager->CreateString(text); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace Text
        {
            // src: PDB 1.10.155 (base, the GetStyle overrides)
            class StyleManager : public Render::Text::StyleManagerBase
            {
            public:
                virtual const Render::Text::Style* GetStyle(KeyType kind, const String& key) const;
                virtual const Render::Text::Style* GetStyle(KeyType kind, const char* key, unsigned __int64 keyLength) const;
                virtual const Render::Text::Style* GetStyle(KeyType kind, const wchar_t* key, unsigned __int64 keyLength) const;

                uint8_t unknown008[0x28];
            };
        }

        namespace AS3
        {
            enum BuiltinType
            {
            };

            class Multiname;
            class Traits;
            class VM;
            class WeakProxy;

            namespace Instances
            {
                namespace fl
                {
                    class Namespace;
                    class Object;
                }
            }

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, destructor, DoNotCheck)
            class CheckResult
            {
            public:
                ~CheckResult() {}

                void DoNotCheck() const {}

                bool Result;
            };

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Increment, Decrement, AddRef, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                void Increment() const { ++RefCount; }
                unsigned int Decrement() const { return --RefCount; }

                void AddRef() const { Increment(); }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, operator=, SetPtr, Pick, operator*, Release)
            template <class Pointee>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                SPtr& operator=(Pointee* other) { return SetPtr(other); }
                SPtr& operator=(Pickable<Pointee> other) { return Pick(other); }

                SPtr& SetPtr(Pointee* other)
                {
                    if (other != pObject)
                    {
                        Release();
                        if (other)
                        {
                            other->AddRef();
                        }
                        pObject = other;
                    }
                    return *this;
                }

                // takes over a reference that is already counted
                SPtr& Pick(Pickable<Pointee> other)
                {
                    if (other.GetPtr() != pObject)
                    {
                        Release();
                        pObject = other.GetPtr();
                    }
                    return *this;
                }

                Pointee& operator*() const { return *pObject; }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<Pointee*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                Pointee* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, unions, constructors, destructor, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    long VInt;
                    unsigned long VUInt;
                    uint64_t unknown000[0x1];
                };

                struct VStruct
                {
                    V1U _1;
                    uint8_t unknown008[0x8];
                };

                union VU
                {
                    VU(double number) : VNumber(number) {}
                    VU(long integer) { VS._1.VInt = integer; }
                    VU(unsigned long integer) { VS._1.VUInt = integer; }

                    double VNumber;
                    VStruct VS;
                    uint8_t unknown000[0x10];
                };

                Value(const ASString& text);
                Value(float number) : Flags(kNumber), value((double)number) {}
                Value(unsigned long integer) : Flags(kUInt), value(integer) {}
                Value(long integer) : Flags(kInt), value(integer) {}
                ~Value() { Release(); }

                // the kind is the low five bits of Flags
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
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (members, constructor; the destructor is the compiler's)
            class Multiname
            {
            public:
                Multiname(Instances::fl::Namespace& space, const Value& name);

                uint8_t unknown000[0x8];
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (base, member, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, slot SetProperty, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                virtual CheckResult SetProperty(const Multiname& property, const Value& newValue);

                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            class Instance : public Object
            {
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
            }

            // src: PDB 1.10.155 (members, MakeObject, GetStringManager, GetPublicNamespace)
            class VM
            {
            public:
                Pickable<Instances::fl::Object> MakeObject() const;
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetPublicNamespace() const { return *PublicNamespace; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x190];
                SPtr<Instances::fl::Namespace> PublicNamespace;
            };

            namespace Instances
            {
                namespace fl_events
                {
                    // src: PDB 1.10.155 (base)
                    class EventDispatcher : public fl::Object
                    {
                    public:
                        uint8_t unknown040[0x18];
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, member, getStyle)
                    class StyleSheet : public fl_events::EventDispatcher
                    {
                    public:
                        void getStyle(SPtr<fl::Object>& result, const ASString& styleName);

                        GFx::Text::StyleManager CSS;
                    };

                    // A copy of the named style as a plain object with one property per value the style
                    // carries; null when there is no such style. A name that starts with a dot is a class.
                    void StyleSheet::getStyle(SPtr<fl::Object>& result, const ASString& styleName)
                    {
                        const Render::Text::Style* found;
                        if (styleName.GetSize() != 0 && styleName[0] == '.')
                        {
                            found = CSS.GetStyle(GFx::Text::StyleManager::CSS_Class, styleName.ToCStr() + 1,
                                styleName.GetSize() - 1);
                        }
                        else
                        {
                            found = CSS.GetStyle(GFx::Text::StyleManager::CSS_Tag, styleName.ToCStr(), styleName.GetSize());
                        }
                        if (!found)
                        {
                            result = 0;
                            return;
                        }

                        Pickable<fl::Object> pobj = GetVM().MakeObject();

                        const Render::Text::TextFormat& characters = found->mTextFormat;
                        const Render::Text::ParagraphFormat& paragraph = found->mParagraphFormat;

                        StringManager& strings = GetVM().GetStringManager();
                        fl::Namespace& publicNamespace = GetVM().GetPublicNamespace();

                        if (characters.IsColorSet())
                        {
                            // "#RRGGBB"
                            String colorStr;
                            colorStr.AppendChar('#');
                            Render::Color color = characters.GetColor();
                            const char* digits = "0123456789ABCDEF";
                            unsigned char channel = color.GetRed();
                            colorStr.AppendChar(digits[channel >> 4]);
                            colorStr.AppendChar(digits[channel & 0x0F]);
                            channel = color.GetGreen();
                            colorStr.AppendChar(digits[channel >> 4]);
                            colorStr.AppendChar(digits[channel & 0x0F]);
                            channel = color.GetBlue();
                            colorStr.AppendChar(digits[channel >> 4]);
                            colorStr.AppendChar(digits[channel & 0x0F]);

                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("color")),
                                Value(strings.CreateString(colorStr))).DoNotCheck();
                        }

                        if (characters.IsFontListSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("fontFamily")),
                                Value(strings.CreateString(characters.GetFontList()))).DoNotCheck();
                        }

                        if (characters.IsFontSizeSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("fontSize")),
                                Value(characters.GetFontSize())).DoNotCheck();
                        }

                        if (characters.IsItalicSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("fontStyle")),
                                Value(strings.CreateString(characters.IsItalic() ? "italic" : "normal"))).DoNotCheck();
                        }

                        if (characters.IsBoldSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("fontWeight")),
                                Value(strings.CreateString(characters.IsBold() ? "bold" : "normal"))).DoNotCheck();
                        }

                        if (characters.IsKerningSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("kerning")),
                                Value(strings.CreateString(characters.IsKerning() ? "true" : "false"))).DoNotCheck();
                        }

                        if (paragraph.IsLeadingSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("leading")),
                                Value((long)paragraph.GetLeading())).DoNotCheck();
                        }

                        if (characters.IsLetterSpacingSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("letterSpacing")),
                                Value(characters.GetLetterSpacing())).DoNotCheck();
                        }

                        if (paragraph.IsLeftMarginSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("marginLeft")),
                                Value((unsigned long)paragraph.GetLeftMargin())).DoNotCheck();
                        }

                        if (paragraph.IsRightMarginSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("marginRight")),
                                Value((unsigned long)paragraph.GetRightMargin())).DoNotCheck();
                        }

                        if (paragraph.IsAlignmentSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("textAlign")),
                                Value(strings.CreateString(paragraph.IsLeftAlignment() ? "left"
                                    : paragraph.IsCenterAlignment() ? "center"
                                    : paragraph.IsRightAlignment() ? "right" : "justify"))).DoNotCheck();
                        }

                        if (characters.IsUnderlineSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("textDecoration")),
                                Value(strings.CreateString(characters.IsUnderline() ? "underline" : "none"))).DoNotCheck();
                        }

                        if (paragraph.IsIndentSet())
                        {
                            pobj->SetProperty(Multiname(publicNamespace, strings.CreateString("textIndent")),
                                Value((long)paragraph.GetIndent())).DoNotCheck();
                        }

                        result = pobj;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_getStyle

// @f4 0x1423b63e0  Scaleform/gfx/as3/obj/text/as3_obj_text_textfield.cpp:1042
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_getTextFormat_SPtr {
// src: PC_PDB_2019 0x1423b63e0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (constructor, destructor; size)
            class TextFormat
            {
            public:
                TextFormat(MemoryHeap*);
                ~TextFormat();

                uint8_t unknown000[0x50];
            };

            class Allocator;

            // src: PDB 1.10.155 (members, constructor, destructor)
            class ParagraphFormat
            {
            public:
                ParagraphFormat()
                    : pAllocator(0), RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0), LeftMargin(0),
                      RightMargin(0), PresentMask(0)
                {
                }
                ~ParagraphFormat();

                Allocator* pAllocator;
                unsigned int RefCount;
                unsigned int* pTabStops;
                unsigned short BlockIndent;
                short Indent;
                short Leading;
                unsigned short LeftMargin;
                unsigned short RightMargin;
                unsigned short PresentMask;
            };

            // src: PDB 1.10.155 (GetTextAndParagraphFormat)
            class StyledText
            {
            public:
                void GetTextAndParagraphFormat(TextFormat* pdestTextFmt, ParagraphFormat* pdestParaFmt,
                                               unsigned __int64 startPos, unsigned __int64 endPos);
            };

            // src: PDB 1.10.155 (members, GetTextAndParagraphFormat)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                };

                void GetTextAndParagraphFormat(TextFormat* pdestTextFmt, ParagraphFormat* pdestParaFmt,
                                               unsigned __int64 startPos, unsigned __int64 endPos)
                {
                    pDocument->GetTextAndParagraphFormat(pdestTextFmt, pdestParaFmt, startPos, endPos);
                }

                uint8_t unknown000[0x10];
                Ptr<DocumentText> pDocument;
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (slot 0, slot GetHeap)
        class MovieImpl
        {
        public:
            virtual ~MovieImpl();
            virtual void unknownSlot008();
            virtual void unknownSlot010();
            virtual void unknownSlot018();
            virtual void unknownSlot020();
            virtual void unknownSlot028();
            virtual void unknownSlot030();
            virtual void unknownSlot038();
            virtual void unknownSlot040();
            virtual void unknownSlot048();
            virtual void unknownSlot050();
            virtual void unknownSlot058();
            virtual void unknownSlot060();
            virtual void unknownSlot068();
            virtual void unknownSlot070();
            virtual void unknownSlot078();
            virtual void unknownSlot080();
            virtual void unknownSlot088();
            virtual void unknownSlot090();
            virtual void unknownSlot098();
            virtual void unknownSlot0a0();
            virtual void unknownSlot0a8();
            virtual void unknownSlot0b0();
            virtual void unknownSlot0b8();
            virtual void unknownSlot0c0();
            virtual void unknownSlot0c8();
            virtual void unknownSlot0d0();
            virtual void unknownSlot0d8();
            virtual void unknownSlot0e0();
            virtual void unknownSlot0e8();
            virtual void unknownSlot0f0();
            virtual void unknownSlot0f8();
            virtual void unknownSlot100();
            virtual void unknownSlot108();
            virtual void unknownSlot110();
            virtual void unknownSlot118();
            virtual void unknownSlot120();
            virtual void unknownSlot128();
            virtual void unknownSlot130();
            virtual void unknownSlot138();
            virtual void unknownSlot140();
            virtual void unknownSlot148();
            virtual void unknownSlot150();
            virtual void unknownSlot158();
            virtual void unknownSlot160();
            virtual void unknownSlot168();
            virtual void unknownSlot170();
            virtual void unknownSlot178();
            virtual MemoryHeap* GetHeap() const;
        };

        // src: PDB 1.10.155 (member)
        class ASMovieRootBase
        {
        public:
            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        class DisplayObject
        {
        };

        // src: PDB 1.10.155 (base, member, GetTextAndParagraphFormat)
        class TextField : public DisplayObject
        {
        public:
            void GetTextAndParagraphFormat(Render::Text::TextFormat* pdestTextFmt,
                                           Render::Text::ParagraphFormat* pdestParaFmt, unsigned __int64 startPos,
                                           unsigned __int64 endPos)
            {
                pDocument->GetTextAndParagraphFormat(pdestTextFmt, pdestParaFmt, startPos, endPos);
            }

            uint8_t unknown000[0xe0];
            Ptr<Render::Text::DocView> pDocument;
        };

        namespace AS3
        {
            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, AddRef, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                void AddRef() const
                {
                    ++RefCount;
                    RefCount &= 0x8fbfffff;
                }
                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, constructor, destructor, operator->, operator=, Set, AddRef, Release)
            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}
                ~SPtr() { Release(); }

                T* operator->() const { return pObject; }

                SPtr& operator=(const SPtr& other) { return Set(other); }

                SPtr& Set(const SPtr& other)
                {
                    if (&other != this)
                    {
                        other.AddRef();
                        Release();
                        pObject = other.pObject;
                    }
                    return *this;
                }

                void AddRef() const
                {
                    if (pObject)
                    {
                        pObject->AddRef();
                    }
                }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            class Value;
            class Object;
            class Class;
            class MovieRoot;

            class VM
            {
            };

            // src: PDB 1.10.155 (base, members, GetMovieImpl, ConstructInstance, _constructInstance)
            class ASVM : public VM
            {
            public:
                MovieImpl* GetMovieImpl() const;

                template <class T>
                bool ConstructInstance(SPtr<T>& pobj, Object* classObj, unsigned int argc, const Value* argv = 0)
                {
                    return _constructInstance(reinterpret_cast<SPtr<Object>&>(pobj), classObj, argc, argv);
                }

                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
                uint8_t unknown2d8[0xc8];
                SPtr<Class> TextFormatClass;

            private:
                bool _constructInstance(SPtr<Object>& pobj, Object* classObj, unsigned int argc, const Value* argv);
            };

            // src: PDB 1.10.155 (base, GetMovieImpl)
            class MovieRoot : public ASMovieRootBase
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }
            };

            inline MovieImpl* ASVM::GetMovieImpl() const
            {
                return pMovieRoot->GetMovieImpl();
            }

            // src: PDB 1.10.155 (base, members, GetVM)
            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                Traits* pTraits;
            };

            // src: PDB 1.10.155 (base)
            class Class : public Object
            {
            };

            namespace Instances
            {
                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, SetTextFormat)
                    class TextFormat : public AS3::Object
                    {
                    public:
                        void SetTextFormat(const Render::Text::ParagraphFormat& parafmt, const Render::Text::TextFormat& fmt);
                    };
                }

                namespace fl_display
                {
                    // src: PDB 1.10.155 (base, member)
                    class DisplayObject : public AS3::Object
                    {
                    public:
                        uint8_t unknown030[0x30];
                        Ptr<GFx::DisplayObject> pDispObj;
                        uint8_t unknown068[0x8];
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, GetTextField, getTextFormat)
                    class TextField : public fl_display::DisplayObject
                    {
                    public:
                        GFx::TextField* GetTextField() const
                        {
                            return static_cast<GFx::TextField*>(pDispObj.GetPtr());
                        }

                        void getTextFormat(SPtr<TextFormat>& result, long beginIndex, long endIndex);
                    };

                    // a new TextFormat object holding the text and paragraph format of the given character range
                    void TextField::getTextFormat(SPtr<TextFormat>& result, long beginIndex, long endIndex)
                    {
                        if (beginIndex == -1)
                        {
                            beginIndex = 0;
                        }
                        if (endIndex == -1)
                        {
                            endIndex = 0x7fffffff;
                        }
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        SPtr<TextFormat> tfmt;
                        vm.ConstructInstance(tfmt, vm.TextFormatClass.pObject, 0);

                        if (beginIndex <= endIndex)
                        {
                            Render::Text::TextFormat textFmt(vm.GetMovieImpl()->GetHeap());
                            Render::Text::ParagraphFormat paraFmt;
                            GetTextField()->GetTextAndParagraphFormat(&textFmt, &paraFmt, beginIndex, endIndex);

                            tfmt->SetTextFormat(paraFmt, textFmt);
                        }
                        result = tfmt;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_getTextFormat_SPtr

// @f4 0x1423b6be0  Scaleform/gfx/as3/obj/text/as3_obj_text_stylesheet.cpp:56
namespace ns_Scaleform_GFx_AS3_CSSStringBuilder_processSub {
extern "C" int isspace(int character);

namespace Scaleform
{
class MemoryHeap;

// src: PC_PDB_2019 0x142124140
class String
{
public:
    void AppendString(const char* text, intptr_t length = -1);
};

// src: PC_PDB_2019 0x142122f90
class StringBuffer
{
public:
    explicit StringBuffer(MemoryHeap* heap);
    ~StringBuffer();
    void AppendString(const char* text, intptr_t length = -1);
    void AppendChar(unsigned long character);

    // src: reasoned names for the string buffer storage and allocation state
    char* pData;
    size_t Size;
    size_t BufferSize;
    size_t GrowSize;
    MemoryHeap* pHeap;
    bool LengthIsSize;
};

namespace GFx
{
// src: PC_PDB_2019 0x1420813c0
struct ASStringNode
{
    const char* pData; // src: reasoned name for the node's character data
};

// src: PC_PDB_2019 0x1423b6be0
class ASConstString
{
public:
    ASStringNode* pNode; // src: reasoned name for the interned string node
};

class ASString : public ASConstString
{
};

namespace AS3
{
// src: PC_PDB_2019 0x142087eb0
class CheckResult
{
    bool Result; // src: reasoned name for the conversion status
};

class Value
{
public:
    CheckResult Convert2String(StringBuffer& result) const;
};

class CSSStringBuilder
{
protected:
    static void processSub(String& dest, const ASString& name, const Value& val);
};
}
}
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern const char str_empty_13[];
extern const char str_empty[];
extern const char str_empty_32[];

// src: PC_PDB_2019 0x1423b6be0
void Scaleform::GFx::AS3::CSSStringBuilder::processSub(String& dest, const ASString& name, const Value& val)
{
    StringBuffer buff(Scaleform_Memory_pGlobalHeap);
    StringBuffer sval(Scaleform_Memory_pGlobalHeap);

    const char* property = name.pNode->pData;
    if (strcmp(property, "fontFamily") == 0)
        buff.AppendString("font-family");
    else if (strcmp(property, "fontSize") == 0)
        buff.AppendString("font-size");
    else if (strcmp(property, "fontStyle") == 0)
        buff.AppendString("font-style");
    else if (strcmp(property, "fontWeight") == 0)
        buff.AppendString("font-weight");
    else if (strcmp(property, "letterSpacing") == 0)
        buff.AppendString("letter-spacing");
    else if (strcmp(property, "marginLeft") == 0)
        buff.AppendString("margin-left");
    else if (strcmp(property, "marginRight") == 0)
        buff.AppendString("margin-right");
    else if (strcmp(property, "textAlign") == 0)
        buff.AppendString("text-align");
    else if (strcmp(property, "textDecoration") == 0)
        buff.AppendString("text-decoration");
    else if (strcmp(property, "textIndent") == 0)
        buff.AppendString("text-indent");

    else
        buff.AppendString(property);
    buff.AppendString(str_empty_13);
    val.Convert2String(sval);

    bool quote = false;
    for (size_t index = 0; index < sval.Size; ++index)
    {
        if (isspace(sval.pData[index]))
        {
            quote = true;
            break;
        }
    }

    if (!quote)
    {
        buff.AppendString(sval.pData ? sval.pData : str_empty);
    }
    else
    {
        buff.AppendChar('"');
        buff.AppendString(sval.pData ? sval.pData : str_empty, sval.Size);
        buff.AppendChar('"');
    }

    buff.AppendString(str_empty_32);
    dest.AppendString(buff.pData ? buff.pData : str_empty);
}
}   // namespace ns_Scaleform_GFx_AS3_CSSStringBuilder_processSub

// @f4 0x1423b7320  Scaleform/gfx/as3/obj/text/as3_obj_text_font.cpp:311
namespace ns_Scaleform_GFx_AS3_Classes_fl_text_Font_registerFont {
// src: PC_PDB_2019 0x1423b7320 (function name, class names)
// src: PDB 1.10.155 (member names, parameter and local names, layouts, base classes, virtual slots, enum values)
namespace Scaleform
{
    class SysAllocPaged;
    struct AllocInfo;

    // src: PDB 1.10.155 (class and its first slots)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (members, HeapType, GetData)
    class String
    {
    public:
        enum HeapType
        {
            HT_Global = 0,
            HT_Local = 1,
            HT_Dynamic = 2,
            HT_Mask = 3
        };

        struct DataDesc
        {
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Scaleform_Memory_pGlobalHeap->Free(this);
                }
            }

            unsigned __int64 Size;
            long RefCount;
            char Data[1];
        };

        String(const char* pdata);
        ~String() { GetData()->Release(); }
        void operator=(const String& src);

        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~(unsigned __int64)HT_Mask); }

        unsigned __int64 HeapTypeBits;
    };

    namespace GFx
    {
        class MovieDef
        {
        };

        class MovieDefImpl : public MovieDef
        {
        };

        class ResourceKey;
        class ResourceLibBase;
        class ResourceBinding;

        // src: PDB 1.10.155 (members, slots, ResourceType)
        class Resource
        {
        public:
            enum ResourceType
            {
                RT_Font = 2,
                RT_TypeCode_Mask = 0xff00,
                RT_TypeCode_Shift = 8
            };

            virtual ~Resource();
            virtual ResourceKey GetKey();
            virtual unsigned int GetResourceTypeCode() const;

            void Release();
            ResourceType GetResourceType() const
            {
                return ResourceType((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
            }

            long RefCount;
            ResourceLibBase* pLib;
        };

        class FontResource : public Resource
        {
        };

        // src: PDB 1.10.155 (members, Release, ReleaseNode)
        struct ASStringNode
        {
            void ReleaseNode();
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }

            const char* pData;
            uint8_t unknown008[0x10];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, ToCStr)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* ToCStr() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };
    }

    template <class> class Ptr;

    template <>
    class Ptr<GFx::Resource>
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        GFx::Resource* operator->() const { return pObject; }
        GFx::Resource* GetPtr() const { return pObject; }

        GFx::Resource* pObject;
    };

    template <>
    class Ptr<GFx::MovieDefImpl>
    {
    public:
        operator GFx::MovieDefImpl*() const { return pObject; }

        GFx::MovieDefImpl* pObject;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct ResourceBindData
        {
            Ptr<Resource> pResource;
            ResourceBinding* pBinding;

            ResourceBindData() : pBinding(0) {}
        };

        class MovieImpl
        {
        public:
            bool FindExportedResource(MovieDefImpl* localDef, ResourceBindData* presBindData, const String& symbol);
            bool RegisterFont(MovieDef* md, FontResource* fontRes);
        };

        // src: PDB 1.10.155 (member)
        class ASMovieRootBase
        {
        public:
            MovieImpl* GetMovieImpl() const { return pMovieImpl; }

            uint8_t unknown000[0x10];
            MovieImpl* pMovieImpl;
        };

        namespace AS3
        {
            class Value;
            class VM;
            class Traits;
            class VMAbcFile;
            template <int> class RefCountCollector;

            namespace ClassTraits { class Traits; }
            namespace InstanceTraits { class Traits; }

            namespace Abc
            {
                // src: PDB 1.10.155 (members)
                class File
                {
                public:
                    const String& GetName() const { return Source; }

                    uint8_t unknown000[0x18];
                    String Source;
                };
            }
        }
    }

    template <>
    class Ptr<GFx::AS3::Abc::File>
    {
    public:
        GFx::AS3::Abc::File& operator*() const { return *pObject; }

        GFx::AS3::Abc::File* pObject;
    };

    namespace GFx
    {
        namespace AS3
        {
            template <class> class SPtr;

            template <>
            class SPtr<Traits>
            {
            public:
                Traits& operator*() const { return *pObject; }

                Traits* pObject;
            };

            template <>
            class SPtr<InstanceTraits::Traits>
            {
            public:
                InstanceTraits::Traits& operator*() const { return *pObject; }

                InstanceTraits::Traits* pObject;
            };

            template <int> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, members)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void ForEachChild_GC(RefCountCollector<328>* collector,
                                             void (*visit)(RefCountCollector<328>*, const RefCountBaseGC<328>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                uint8_t unknown008[0x18];
                unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (slots, members)
            class Traits : public GASRefCountBase
            {
            public:
                enum QNameFormat
                {
                    qnfWithColons = 0,
                    qnfWithDot = 1
                };

                virtual bool IsGlobal() const;
                virtual ASString GetName() const = 0;
                virtual ASString GetQualifiedName(QNameFormat format) const = 0;
                virtual unsigned int GetFixedMemSize() const;
                virtual VMAbcFile* GetFilePtr() const;

                VM& GetVM() const { return *pVM; }

                uint8_t unknown028[0x58];
                VM* pVM;
                uint8_t unknown088[0x40];
            };

            namespace InstanceTraits
            {
                class Traits : public AS3::Traits
                {
                };
            }

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (member)
                class Traits : public AS3::Traits
                {
                public:
                    bool IsParentTypeOf(const Traits& other) const;
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    SPtr<InstanceTraits::Traits> ITraits;
                };
            }

            // src: PDB 1.10.155 (members)
            class Object : public GASRefCountBase
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            // src: PDB 1.10.155 (base, members)
            class Class : public Object
            {
            public:
                ClassTraits::Traits& GetClassTraits() const { return static_cast<ClassTraits::Traits&>(GetTraits()); }
                InstanceTraits::Traits& GetInstanceTraits() const { return GetClassTraits().GetInstanceTraits(); }

                uint8_t unknown040[0x10];
            };

            // src: PDB 1.10.155 (members, ErrorID)
            class VM
            {
            public:
                enum ErrorID
                {
                    eSWFHasInvalidData = 0x858
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void ThrowArgumentError(const Error& e);   // VM::ThrowArgumentError (src: PDB 1.10.155)
            };

            class MovieRoot : public ASMovieRootBase
            {
            };

            // src: PDB 1.10.155 (base, members)
            class ASVM : public VM
            {
            public:
                // src: PDB 1.10.155 (base, member)
                class AbcFileWithMovieDef : public Abc::File
                {
                public:
                    uint8_t unknown020[0x150];
                    Ptr<MovieDefImpl> pDefImpl;
                };

                MovieImpl* GetMovieImpl() const { return pMovieRoot->GetMovieImpl(); }

                uint8_t unknown000[0x2d0];
                MovieRoot* pMovieRoot;
            };

            // src: PDB 1.10.155 (member)
            class VMAbcFile
            {
            public:
                const Abc::File& GetAbcFile() const { return *File; }

                uint8_t unknown000[0x98];
                Ptr<Abc::File> File;
            };

            namespace Classes
            {
                namespace fl_text
                {
                    class Font : public Class
                    {
                    public:
                        void registerFont(const Value& result, Class* font);
                    };

                    void Font::registerFont(const Value& result, Class* font)
                    {
                        if (font && GetClassTraits().IsParentTypeOf(font->GetClassTraits()))
                        {
                            ASVM& vm = static_cast<ASVM&>(GetVM());
                            ASString className = font->GetInstanceTraits().GetQualifiedName(Traits::qnfWithDot);
                            VMAbcFile* file = font->GetTraits().GetFilePtr();
                            if (file)
                            {
                                const ASVM::AbcFileWithMovieDef& abcFile =
                                    static_cast<const ASVM::AbcFileWithMovieDef&>(file->GetAbcFile());
                                MovieDefImpl* movieDef = abcFile.pDefImpl;
                                ResourceBindData resBindData;
                                if (vm.GetMovieImpl()->FindExportedResource(movieDef, &resBindData,
                                                                             className.ToCStr()))
                                {
                                    if (resBindData.pResource.GetPtr() &&
                                        (resBindData.pResource->GetResourceType() & Resource::RT_Font))
                                    {
                                        FontResource* fontResource =
                                            static_cast<FontResource*>(resBindData.pResource.GetPtr());
                                        vm.GetMovieImpl()->RegisterFont(movieDef, fontResource);
                                    }
                                }
                            }
                        }
                        else
                        {
                            String name("unknown");
                            if (font)
                            {
                                VMAbcFile* file = font->GetTraits().GetFilePtr();
                                if (file)
                                {
                                    name = file->GetAbcFile().GetName();
                                }
                            }
                            VM& vm = GetVM();
                            vm.ThrowArgumentError(VM::Error(VM::eSWFHasInvalidData, vm));
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_text_Font_registerFont

// @f4 0x1423b7a70  Scaleform/gfx/as3/obj/text/as3_obj_text_textfield.cpp:608
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_restrictGet {
namespace Scaleform {

class String {
public:
    struct DataDesc {
        size_t Size;
        volatile int RefCount;
        char Data[1];
    };

    size_t HeapTypeBits;

    DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3));
    }
    const char* ToCStr() const { return GetData()->Data; }
    size_t GetSize() const { return GetData()->Size & 0x7fffffffffffffffULL; }
};

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned int RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
    void ReleaseNode();
};

class ASStringManager {
public:
    char pad00[0x68];
    ASStringNode NullStringNode;

    ASStringNode* CreateStringNode(const char* pstr, size_t length);
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ASString(ASStringNode* pnode) {
        pNode = pnode;
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
    ASString& operator=(const ASString& src) {
        src.pNode->AddRef();
        pNode->Release();
        pNode = src.pNode;
        return *this;
    }
    void SetNull() {
        ASStringNode* pnull = &pNode->pManager->NullStringNode;
        pnull->AddRef();
        pNode->Release();
        pNode = pnull;
    }
};

class TextField {
public:
    const String* GetRestrict() const;
};

namespace AS3 {

class StringManager {
public:
    char pad00[0x208];
    ASStringManager* pStringManager;

    ASStringNode* CreateStringNode(const String& str) {
        return pStringManager->CreateStringNode(str.ToCStr(), str.GetSize());
    }
};

class VM {
public:
    char pad00[0x10];
    StringManager* StringManagerRef;
};

namespace InstanceTraits {
class Traits {
public:
    char pad00[0x80];
    VM* pVM;
};
}

namespace Instances {
namespace fl_text {

class TextField {
public:
    char pad00[0x28];
    InstanceTraits::Traits* pTraits;
    char pad30[0x30];
    GFx::TextField* pTextField;

    void restrictGet(ASString& result);
};

// src: PC_PDB_2019 0x1423b7a70
void TextField::restrictGet(ASString& result) {
    const String* r = pTextField->GetRestrict();
    if (r) {
        StringManager* sm = pTraits->pVM->StringManagerRef;
        ASString tmp(sm->CreateStringNode(*r));
        result = tmp;
    } else {
        result.SetNull();
    }
}

} // namespace fl_text
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_TextField_restrictGet

// @f4 0x1423b8060  Scaleform/gfx/as3/obj/text/as3_obj_text_stylesheet.cpp:236
namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_styleNamesGet_SPtr {
// src: PC_PDB_2019 0x14225f300 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (class, members pData and Size, the constructors from a pointer and a length and from a text)
    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, size_t sz) : pStr(pstr), Size(sz) {}
        StringDataPtr(const char* pstr) : pStr(pstr), Size((pstr != 0) ? strlen(pstr) : 0) {}

        const char* pStr;
        size_t Size;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Realloc are named by their offset)
    class MemoryHeap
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
        virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
        virtual void Free(void* ptr) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the static release entry point)
    class Memory
    {
    public:
        static void Free(void* ptr) { Scaleform_Memory_pGlobalHeap->Free(ptr); }
    };

    // src: PDB 1.10.155 (class, members pData and HeapTypeBits, DataDesc with Size, RefCount, Data, AddRef and Release,
    // GetData, ToCStr, GetSize, the destructor)
    class String
    {
    public:
        struct DataDesc
        {
            void AddRef() { _InterlockedIncrement(&RefCount); }
            void Release()
            {
                if (_InterlockedDecrement(&RefCount) == 0)
                {
                    Memory::Free(this);
                }
            }

            // the top bit of the size word flags a counted length (a literal, the PDB lacks the enumerator)
            size_t GetSize() const { return Size & ~(static_cast<size_t>(1) << 63); }

            size_t Size;
            volatile long RefCount;
            char Data[1];
        };

        String();
        ~String() { GetData()->Release(); }

        void Clear();
        void AppendChar(unsigned long ch);
        void operator+=(const String& src);

        // the two low bits of the pointer word carry the heap type (literals, the PDB lacks the enumerator)
        DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3)); }
        const char* ToCStr() const { return GetData()->Data; }
        size_t GetSize() const { return GetData()->GetSize(); }

    private:
        union
        {
            DataDesc* pData;
            size_t HeapTypeBits;
        };
    };

    // src: PDB 1.10.155 (class, the string with its own heap: same layout)
    class StringLH : public String
    {
    };

    // src: PDB 1.10.155 (struct, member Capacity)
    struct ArrayDefaultPolicy
    {
        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class T, int StatTag>
    struct AllocatorGH
    {
        // the elements are destroyed from the last to the first
        static void DestructArray(T* pdata, size_t count)
        {
            pdata += count - 1;
            for (size_t i = 0; i < count; ++i, --pdata)
            {
                pdata->~T();
            }
        }

        static void Free(void* p)
        {
            if (p)
                Memory::Free(p);
        }
    };

    // unused here
    template <class T, class AllocType, class Policy>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) { Policy_.Capacity = 0; }

        ~ArrayDataBase()
        {
            AllocType::DestructArray(Data, Size);
            AllocType::Free(Data);
        }

        // resizes the storage; elements past the new size are destroyed, none are made
        void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

        T* Data;
        size_t Size;
        Policy Policy_;
    };

    // src: PDB 1.10.155 (class template, member Data, GetSize, operator[], Clear)
    template <class T, int StatTag, class Policy>
    class Array
    {
    public:
        size_t GetSize() const { return Data.Size; }
        T& operator[](size_t index) { return Data.Data[index]; }
        void Clear() { Data.ResizeNoConstruct(this, 0); }

        ArrayDataBase<T, AllocatorGH<T, StatTag>, Policy> Data;
    };

    // src: PDB 1.10.155 (class template, member Data and the heap pointer: the array with its own heap)
    template <class T, int StatTag, class Policy>
    class ArrayDH
    {
    public:
        size_t GetSize() const { return Data.Size; }
        const T& operator[](size_t index) const { return Data.Data[index]; }

        ArrayDataBase<T, AllocatorGH<T, StatTag>, Policy> Data;
        MemoryHeap* pHeap;
    };

    // src: PDB 1.10.155 (class template, member pObject, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        T* pObject;
    };

    // src: PDB 1.10.155 (enumeration, class template, the pointer handed out by the allocating calls)
    enum PickType
    {
        PickValue
    };

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        Pickable(T* p, PickType) : pV(p)
        {
            if (pV)
                pV->AddRef();
        }

        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

    private:
        T* pV;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release, ReleaseNode)
        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                {
                    ReleaseNode();
                }
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNodeHolder(ASStringNode* node = 0) : pNode(node) {}

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base, GetNode, GetManager)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}

            ASStringNode* GetNode() const { return pNode; }
            ASStringManager* GetManager() const { return pNode->pManager; }
        };

        // src: PDB 1.10.155 (class, base, the constructors from a node and from another string, the destructor,
        // operator=, AssignNode)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }

            void operator=(const ASString& str) { AssignNode(str.pNode); }

            // takes the new node's reference first, then lets go of the old one
            void AssignNode(ASStringNode* node)
            {
                node->AddRef();
                pNode->Release();
                pNode = node;
            }
        };

        // src: PDB 1.10.155 (class, CreateStringNode with and without a length); the members before are one gap
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* pstr, size_t length);
            ASStringNode* CreateStringNode(const char* pstr);
        };

        // src: PDB 1.10.155 (class template, members Builtins and pStringManager, CreateString)
        template <class Builtin, unsigned int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const String& str) const { return ASString(pStringManager->CreateStringNode(str.ToCStr(), str.GetSize())); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
        };


        // src: PDB 1.10.155 (class, the style record of the text renderer: used by pointer only)
        namespace Text
        {
            // src: PDB 1.10.155 (struct, members Type, Value and HashValue; the key kinds)
            struct StyleKey
            {
                enum KeyType
                {
                    CSS_None = 0,
                    CSS_Tag = 2,
                    CSS_Class = 1
                };

                KeyType Type;
                StringLH Value;
                size_t HashValue;
            };

            template <class StyleT>
            class StyleHashFunc
            {
            };
        }
    }

    namespace Render
    {
        namespace Text
        {
            struct Style;
        }
    }

    // src: PDB 1.10.155 (struct template, members First and Second of the hash node)
    template <class KeyT, class MappedT, class HashT>
    struct HashNode
    {
        KeyT First;
        MappedT Second;
    };

    // src: PDB 1.10.155 (class template, member pTable, the table header, the iterator, Begin, End)
    template <class KeyT, class MappedT, class HashT, int StatId>
    class HashUncachedLH
    {
    public:
        typedef HashNode<KeyT, MappedT, HashT> NodeType;
        typedef HashUncachedLH<KeyT, MappedT, HashT, StatId> SelfType;

        struct TableType
        {
            size_t EntryCount;
            size_t SizeMask;
        };

        struct EntryType
        {
            bool IsEmpty() const { return NextInChain == -2; }

            ptrdiff_t NextInChain;
            NodeType Value;
        };

        // the iterator walks the non-empty entries in table order; an iterator at the end holds no container
        struct ConstIterator
        {
            ConstIterator(const SelfType* h, ptrdiff_t index) : pHash(h), Index(index) {}

            const NodeType* operator->() const { return &pHash->E(Index).Value; }

            void operator++()
            {
                if (Index <= static_cast<ptrdiff_t>(pHash->pTable->SizeMask))
                {
                    Index++;
                    while (static_cast<size_t>(Index) <= pHash->pTable->SizeMask && pHash->E(Index).IsEmpty())
                    {
                        Index++;
                    }
                }
            }

            bool operator==(const ConstIterator& it) const
            {
                if (IsEnd() && it.IsEnd())
                {
                    return true;
                }
                return (pHash == it.pHash) && (Index == it.Index);
            }

            bool operator!=(const ConstIterator& it) const { return !(*this == it); }

            bool IsEnd() const
            {
                return (pHash == 0) || (pHash->pTable == 0) || (Index > static_cast<ptrdiff_t>(pHash->pTable->SizeMask));
            }

            const SelfType* pHash;
            ptrdiff_t Index;
        };

        // the iterator that may change the table: the same walk, its own type
        struct Iterator : public ConstIterator
        {
            Iterator(const SelfType* h, ptrdiff_t index) : ConstIterator(h, index) {}
        };

        Iterator Begin()
        {
            if (pTable == 0)
                return Iterator(0, 0);

            size_t i0 = 0;
            while (i0 <= pTable->SizeMask && E(i0).IsEmpty())
            {
                i0++;
            }
            return Iterator(this, i0);
        }

        Iterator End() { return Iterator(0, 0); }

        ConstIterator Begin() const { return const_cast<SelfType*>(this)->Begin(); }
        ConstIterator End() const { return const_cast<SelfType*>(this)->End(); }

        const EntryType& E(size_t index) const { const EntryType* e = reinterpret_cast<const EntryType*>(pTable + 1); return e[index]; }

        TableType* pTable;
    };

    namespace GFx
    {
        namespace Text
        {
            typedef HashUncachedLH<StyleKey, Render::Text::Style*, StyleHashFunc<StyleKey>, 325> StyleHash;

            // src: PDB 1.10.155 (class, GetStyles); the members before are the vtable pointer and the rest of the base
            class StyleManager
            {
            public:
                virtual ~StyleManager();
                const StyleHash& GetStyles() const;

            private:
                unsigned char unknown008[0x28];
            };
        }

        namespace AS3
        {
            class Class;
            class VMAppDomain;
            class Traits;
            class WeakProxy;
            class Object;

            template <int Id>
            class RefCountCollector;

            enum BuiltinType
            {
                AS3Builtin_Count = 65
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            template <int Id>
            class RefCountBaseGC
            {
            public:
                enum States
                {
                    State_InUse = 0
                };

                virtual void ForEachChild_GC(RefCountCollector<Id>*, void (*)(RefCountCollector<Id>*, const RefCountBaseGC<Id>**)) const = 0;
                virtual ~RefCountBaseGC();
                virtual void Finalize_GC();

                void AddRef() const
                {
                    Increment();
                    SetState(State_InUse);
                    RefCount &= ~0x400000u;
                }

                void Release() const
                {
                    if (IsRefCntZero())
                        return;

                    Decrement();
                    ReleaseInternal();
                }

            private:
                bool IsRefCntZero() const { return (RefCount & 0x3fffffu) == 0; }
                void Increment() const { ++RefCount; }
                void Decrement() const { --RefCount; }
                void ReleaseInternal() const;
                void SetState(States state) const { RefCount = (RefCount & ~(7u << 28)) | ((static_cast<unsigned long>(state) & 7u) << 28); }

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            template <class T>
            class SPtr
            {
            public:
                SPtr(T* v = 0) : pObject(v) { AddRef(); }
                ~SPtr() { Release(); }

                SPtr& operator=(Pickable<T> v) { return Pick(v); }

                SPtr& Pick(Pickable<T> v)
                {
                    if (v.GetPtr() != pObject)
                    {
                        Release();
                        pObject = v.GetPtr();
                    }
                    return *this;
                }

                T* GetPtr() const { return pObject; }
                T* operator->() const { return pObject; }

            private:
                void AddRef() const
                {
                    if (pObject)
                        pObject->AddRef();
                }

                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        else
                            pObject->Release();
                    }
                }

            public:
                T* pObject;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kBoolean = 1,
                    kInt = 2,
                    kUInt = 3,
                    kNumber = 4,
                    kThunk = 5,
                    kMethodInd = 6,
                    kVTableInd = 7,
                    kInstanceTraits = 8,
                    kClassTraits = 9,
                    kString = 10
                };

                Value() : Flags(0), Bonus() {}
                Value(const ASString& v);
                ~Value() { Release(); }

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }

            private:
                union Extra
                {
                    Extra() : pWeakProxy(0) {}
                    WeakProxy* pWeakProxy;
                };

                union V1U
                {
                    ASStringNode* VStr;
                    Object* VObj;
                };

                union V2U
                {
                    Object* VObj;
                    const Traits* pTraits;
                };

                struct VStruct
                {
                    V1U _1;
                    V2U _2;
                };

                union VU
                {
                    VU() {}

                    double VNumber;
                    VStruct VS;
                };

                static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
                bool IsRefCounted() const { return IsRefCounted(GetKind()); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

                void ReleaseInternal();
                void ReleaseWeakRef();

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }

                unsigned long Flags;
                Extra Bonus;
                VU value;
            };

            namespace Impl
            {
                class SparseArray
                {
                public:
                    void PushBack(const Value& v);
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Array;
                }
            }

            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Pickable<Instances::fl::Array> MakeArray() const;

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x2b8];
            };

            class Traits : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return *pVM; }

            private:
                unsigned char unknown028[0x58];
                VM* pVM;
            };

            class Object : public GASRefCountBase
            {
            public:
                VM& GetVM() const { return pTraits.GetPtr()->GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                virtual void unknown018();
                virtual void unknown020();
                virtual void unknown028();
                virtual void unknownVirtual030();
                virtual void unknown038();
                virtual void unknown040();
                virtual void unknown048();
                virtual void unknown050();
                virtual void unknown058();

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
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
                    public:
                        void PushBack(const Value& v) { SA.PushBack(v); }

                    private:
                        Impl::SparseArray SA;
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (class, base, member CSS, styleNamesGet); the members before CSS are one gap
                    class StyleSheet : public fl::Object
                    {
                    public:
                        void styleNamesGet(SPtr<fl::Array>& result);

                    private:
                        unsigned char unknown040[0x18];
                        GFx::Text::StyleManager CSS;
                    };

                    // written after the Scaleform GFx 4.3 source: lists the names of the registered styles as an array
                    // of strings, a class style with its leading dot
                    void StyleSheet::styleNamesGet(SPtr<fl::Array>& result)
                    {
                        Pickable<fl::Array> array = GetVM().MakeArray();
                        StringManager& smgr = GetStringManager();
                        String temp;
                        for (GFx::Text::StyleHash::ConstIterator iter = CSS.GetStyles().Begin(); iter != CSS.GetStyles().End(); ++iter)
                        {
                            temp.Clear();
                            if (iter->First.Type == GFx::Text::StyleKey::CSS_Class)
                                temp.AppendChar('.');
                            temp += iter->First.Value;
                            array->PushBack(smgr.CreateString(temp));
                        }
                        result = array;
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_text_StyleSheet_styleNamesGet_SPtr
