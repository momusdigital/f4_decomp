// Functions of Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include <cstring>
#include "shared/CheckResult.h"
#include "shared/Subject.h"
#include "shared/ThunkInfo.h"

// @f4 0x142406230  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Extensions_5 {
struct RefObj;
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObj* obj);
struct Value;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2UInt32(const Value* val, CheckResult* cr, uint32_t& out);
extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(const Value* val);
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Value* val, RefObj* obj);

struct RefObj {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr {
    RefObj* pObject;

    __forceinline SPtr(RefObj* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr(const SPtr& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
};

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

};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU value;
    __forceinline void AssignUnsafe(const SPtr& v) {
        SPtr tmp(v);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.pObject);
    }
};

struct LocalVM {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Extensions : BaseA, BaseB {};

typedef void (Extensions::*MethodPtr)(SPtr&, bool, uint32_t);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Extensions_5;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    SPtr r;

    __forceinline UnboxBase(LocalVM& v, Value& res)
        : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
};
struct UnboxArgV1 : UnboxBase {
    bool a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, bool d1)
        : UnboxBase(v, res), a1(d1) {
        if (argc > 0) {
            a1 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv[0]);
        }
    }
};
struct UnboxArgV2 : UnboxArgV1 {
    uint32_t a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, bool d1, uint32_t d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[1], &cr, a2);
        }
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x142406230
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Extensions* obj = (Extensions*)_this.value.vptr.p1;
    UnboxArgV2 args(vm, result, argc, argv, false, 0u);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_Extensions_5)(args.r, args.a1, args.a2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Extensions_5

// @f4 0x1424064b0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Extensions_6 {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct Value;
struct ASString;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2UInt32(const Value* val, CheckResult* cr, uint32_t& out);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* val, CheckResult* cr, ASString& out);

struct ASStringManager;
struct ASStringNode {
    uint64_t unk00;
    ASStringManager* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager {
    uint8_t unk00[0x40];
    ASStringNode emptyNode;
    uint8_t unk60[0x08];
    ASStringNode nullNode;
};

struct ASString {
    ASStringNode* pNode;

    __forceinline ASString(ASStringNode* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString() {
        ASStringNode* n = pNode;
        if (--n->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode* old = pNode;
        if (--old->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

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

};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU value;

};

struct StringMgrHolder {
    uint8_t unk00[0x208];
    ASStringManager* stringMgr;
};
struct LocalVM {
    uint8_t unk00[0x10];
    struct StringMgrHolder* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Extensions : BaseA, BaseB {};

typedef void (Extensions::*MethodPtr)(Value&, const ASString&, uint32_t);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Extensions_6;

struct UnboxBase {
    LocalVM* vm;
    Value* result;

    __forceinline UnboxBase(LocalVM& v, Value& res)
        : vm(&v), result(&res) {}
};
struct UnboxArgV1 : UnboxBase {
    ASString a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const ASString& d1)
        : UnboxBase(v, res), a1(d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult cr;
                Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2 : UnboxArgV1 {
    uint32_t a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const ASString& d1, uint32_t d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[1], &cr, a2);
        }
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x1424064b0
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Extensions* obj = (Extensions*)_this.value.vptr.p1;
    ASString def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2 args(vm, result, argc, argv, def1, 0u);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_Extensions_6)(*args.result, args.a1, args.a2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Extensions_6

// @f4 0x1424066e0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_Extensions {
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_Extensions)(void* self, void* out, unsigned long a0);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_Extensions_at_8;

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
    CheckResult Convert2UInt32(unsigned long& v) const throw();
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

namespace Classes { namespace fl_gfx { class Extensions; } }

template <class Obj, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct UnboxArgV1_ASString_ulong
{
    UnboxArgV1_ASString_ulong(VM& v, Value& res, unsigned argc, const Value* argv) throw()
        : vm(&v), result(&res), r(&vm->StringManagerRef->builtins->node), a0(0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }
    VM* vm;
    Value* result;
    ASString r;
    unsigned long a0;
};

// src: PC_PDB_2019 0x1424066e0
template <>
void ThunkFunc1<Classes::fl_gfx::Extensions, 7, ASString, unsigned long>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.object;
    UnboxArgV1_ASString_ulong args(vm, result, argc, argv);
    if (!vm.HandleException)
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_Extensions((char*)self + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_Extensions_at_8, &args.r, args.a0);
    if (!args.vm->HandleException)
        args.result->AssignUnsafe(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_Extensions

// @f4 0x142406970  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Extensions_8 {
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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance Extensions;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class DisplayObject;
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
            result.SetUInt32(r);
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

// DisplayObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A DisplayObject argument: argv[0] coerced to a DisplayObject when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::DisplayObject*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, value, argv[0]);
            a0 = static_cast<Instances::fl_display::DisplayObject*>(value.GetObject());
        }
    }

    Instances::fl_display::DisplayObject* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::Extensions::*Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_8)(unsigned long& result, Instances::fl_display::DisplayObject* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::Extensions, 8, unsigned long, Instances::fl_display::DisplayObject*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::Extensions* object = static_cast<Classes::fl_gfx::Extensions*>(obj.GetObject());
    UnboxArgV1<unsigned long, Instances::fl_display::DisplayObject*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_Extensions_8)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Extensions_8

// @f4 0x142406c20  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Extensions_9 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager,6,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject*,ulong>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x142407810); the declarations below are named after that copy's types.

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

    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Scaleform_GFx_AS3_Value_Convert2UInt32(unsigned long& result) const;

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance FocusManager;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class InteractiveObject;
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

// InteractiveObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A InteractiveObject argument: argv[0] coerced to a InteractiveObject when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::InteractiveObject*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, value, argv[0]);
            a0 = static_cast<Instances::fl_display::InteractiveObject*>(value.GetObject());
        }
    }

    Instances::fl_display::InteractiveObject* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            argv[1].Scaleform_GFx_AS3_Value_Convert2UInt32(a1);
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::FocusManager::*Scaleform_GFx_AS3_ThunkFunc2_Method_Extensions_9)(Value& result, Instances::fl_display::InteractiveObject* a0, unsigned long a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::FocusManager, 6, Value, Instances::fl_display::InteractiveObject*, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::FocusManager* object = static_cast<Classes::fl_gfx::FocusManager*>(obj.GetObject());
    UnboxArgV2<Value, Instances::fl_display::InteractiveObject*, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_Extensions_9)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Extensions_9

// @f4 0x142406e60  Scaleform/gfx/as3/as3_marshalling.h:2690
namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_fl_gfx {
namespace Scaleform
{
    namespace GFx
    {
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
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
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
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                bool Convert2Boolean() const;
                CheckResult Convert2UInt32(unsigned long& result) const;
                void* GetObject() const { return value.VS.p1; }

                Value() : Flags(kUndefined) { Bonus = 0; }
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
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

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
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T>
            struct Clean
            {
                typedef T type;
            };
            template <typename T>
            struct Clean<const T&>
            {
                typedef T type;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                typename Clean<T0>::type _0;
                typename Clean<T1>::type _1;
            };

            template <typename T0, typename T1, typename T2>
            struct DefArgs3 : public DefArgs2<T0, T1>
            {
                DefArgs3(T0 a0, T1 a1, T2 a2) : DefArgs2<T0, T1>(a0, a1), _2(a2) {}

                typename Clean<T2>::type _2;
            };

            template <typename T0, typename T1, typename T2, typename T3>
            struct DefArgs4 : public DefArgs3<T0, T1, T2>
            {
                DefArgs4(T0 a0, T1 a1, T2 a2, T3 a3) : DefArgs3<T0, T1, T2>(a0, a1, a2), _3(a3) {}

                typename Clean<T3>::type _3;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            // stand-in: the type description CoerceInternal checks against
            struct TypeInfo
            {
                unsigned Flags;
            };

            namespace Impl
            {
                void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class InteractiveObject;
                }
            }
        }
    }
}

// InteractiveObject's type description
extern "C" const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            struct TypeInfoOf;

            template <>
            struct TypeInfoOf<Instances::fl_display::InteractiveObject>
            {
                static const TypeInfo& Get() { return Scaleform_GFx_AS3_fl_display_InteractiveObjectTI; }
            };

            __forceinline void ReadArg(VM& vm, const Value& v, bool& to)
            {
                to = v.Convert2Boolean();
            }

            __forceinline void ReadArg(VM& vm, const Value& v, unsigned long& to)
            {
                v.Convert2UInt32(to);
            }

            template <class T>
            __forceinline void ReadArg(VM& vm, const Value& v, T*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, TypeInfoOf<T>::Get(), r, v);
                to = static_cast<T*>(r.GetObject());
            }

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                T* pObject;
            };

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r() {}
                ~UnboxArgV0();

                VM& vm;
                Value& Result;
                R r;
            };

            template <>
            struct UnboxArgV0<const Value>
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }
                ~UnboxArgV1();

                typename Clean<T0>::type _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                typename Clean<T1>::type _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template <typename R, typename T0, typename T1, typename T2>
            struct UnboxArgV3 : public UnboxArgV2<R, T0, T1>
            {
                template <typename DA>
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                typename Clean<T2>::type _2;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3>
            struct UnboxArgV4 : public UnboxArgV3<R, T0, T1, T2>
            {
                UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs4<T0, T1, T2, T3>& da)
                    : UnboxArgV3<R, T0, T1, T2>(vm, result, argc, argv, da)
                    , _3(da._3)
                {
                    if (!vm.IsException() && argc > 3)
                        ReadArg(vm, argv[3], _3);
                }

                typename Clean<T3>::type _3;
            };

            struct ThunkInfo;

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    // stand-in for the second base
                    class FocusManagerBase2
                    {
                    public:
                        void* unk00;
                    };

                    class FocusManager : public Class, public FocusManagerBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1, typename A2, typename A3>
            struct ThunkFunc4
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2, A3);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// FocusManager class method 3
extern "C" const Scaleform::GFx::AS3::ThunkFunc4<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager, 3, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>, const Scaleform::GFx::ASString&, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject*, bool, unsigned long>::TMethod Scaleform_GFx_AS3_ThunkFunc4_Method_fl_gfx;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc4<Classes::fl_gfx::FocusManager, 3, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long>::TMethod& ThunkFunc4<Classes::fl_gfx::FocusManager, 3, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long>::GetMethod()
            {
                return Scaleform_GFx_AS3_ThunkFunc4_Method_fl_gfx;
            }

            // src: PC_PDB_2019 0x142406e60
            template <>
            void ThunkFunc4<Classes::fl_gfx::FocusManager, 3, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Classes::fl_gfx::FocusManager* obj = static_cast<Classes::fl_gfx::FocusManager*>(_this.GetObject());
                DefArgs4<const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long> def_ags(vm.GetStringManager().CreateEmptyString(), 0, false, 0);
                UnboxArgV4<SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::InteractiveObject*, bool, unsigned long> args(vm, result, argc, argv, def_ags);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.r, args._0, args._1, args._2, args._3);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc4_Func_fl_gfx

// @f4 0x1424070d0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Classes_fl_gfx_InteractiveObjectEx_InteractiveObject {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,18,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423bf400); the declarations below are named after that copy's types.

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
namespace fl_geom {
// class key unknown (no RTTI)
class __multiple_inheritance Rectangle;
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
            result.SetBool(r);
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

// Rectangle's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Rectangle argument: argv[0] coerced to a Rectangle when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Rectangle*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Rectangle*>(value.GetObject());
        }
    }

    Instances::fl_geom::Rectangle* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Rectangle::*Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_fl_gfx_InteractiveObjectEx_InteractiveObject)(bool& result, Instances::fl_geom::Rectangle* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Rectangle, 18, bool, Instances::fl_geom::Rectangle*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Rectangle* object = static_cast<Instances::fl_geom::Rectangle*>(obj.GetObject());
    UnboxArgV1<bool, Instances::fl_geom::Rectangle*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_fl_gfx_InteractiveObjectEx_InteractiveObject)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Classes_fl_gfx_InteractiveObjectEx_InteractiveObject

// @f4 0x142407370  Scaleform/gfx/as3/as3_marshalling.h:2731
namespace ns_Scaleform_GFx_AS3_ThunkFunc6_Func_Classes {
namespace Scaleform
{
    namespace GFx
    {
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
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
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
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                bool Convert2Boolean() const;
                CheckResult Convert2UInt32(unsigned long& result) const;
                void* GetObject() const { return value.VS.p1; }

                Value() : Flags(kUndefined) { Bonus = 0; }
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
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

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
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T>
            struct Clean
            {
                typedef T type;
            };
            template <typename T>
            struct Clean<const T&>
            {
                typedef T type;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                typename Clean<T0>::type _0;
                typename Clean<T1>::type _1;
            };

            template <typename T0, typename T1, typename T2>
            struct DefArgs3 : public DefArgs2<T0, T1>
            {
                DefArgs3(T0 a0, T1 a1, T2 a2) : DefArgs2<T0, T1>(a0, a1), _2(a2) {}

                typename Clean<T2>::type _2;
            };

            template <typename T0, typename T1, typename T2, typename T3>
            struct DefArgs4 : public DefArgs3<T0, T1, T2>
            {
                DefArgs4(T0 a0, T1 a1, T2 a2, T3 a3) : DefArgs3<T0, T1, T2>(a0, a1, a2), _3(a3) {}

                typename Clean<T3>::type _3;
            };

            template <typename T0, typename T1, typename T2, typename T3, typename T4>
            struct DefArgs5 : public DefArgs4<T0, T1, T2, T3>
            {
                DefArgs5(T0 a0, T1 a1, T2 a2, T3 a3, T4 a4) : DefArgs4<T0, T1, T2, T3>(a0, a1, a2, a3), _4(a4) {}

                typename Clean<T4>::type _4;
            };

            template <typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
            struct DefArgs6 : public DefArgs5<T0, T1, T2, T3, T4>
            {
                DefArgs6(T0 a0, T1 a1, T2 a2, T3 a3, T4 a4, T5 a5) : DefArgs5<T0, T1, T2, T3, T4>(a0, a1, a2, a3, a4), _5(a5) {}

                typename Clean<T5>::type _5;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            // stand-in: the type description CoerceInternal checks against
            struct TypeInfo
            {
                unsigned Flags;
            };

            namespace Impl
            {
                void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class InteractiveObject;
                    class DisplayObjectContainer;
                }
            }
        }
    }
}

// InteractiveObject's and DisplayObjectContainer's type descriptions
extern "C" const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;
extern "C" const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectContainerTI;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            struct TypeInfoOf;

            template <>
            struct TypeInfoOf<Instances::fl_display::InteractiveObject>
            {
                static const TypeInfo& Get() { return Scaleform_GFx_AS3_fl_display_InteractiveObjectTI; }
            };

            template <>
            struct TypeInfoOf<Instances::fl_display::DisplayObjectContainer>
            {
                static const TypeInfo& Get() { return Scaleform_GFx_AS3_fl_display_DisplayObjectContainerTI; }
            };

            __forceinline void ReadArg(VM& vm, const Value& v, bool& to)
            {
                to = v.Convert2Boolean();
            }

            __forceinline void ReadArg(VM& vm, const Value& v, unsigned long& to)
            {
                v.Convert2UInt32(to);
            }

            template <class T>
            __forceinline void ReadArg(VM& vm, const Value& v, T*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, TypeInfoOf<T>::Get(), r, v);
                to = static_cast<T*>(r.GetObject());
            }

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                T* pObject;
            };

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r() {}
                ~UnboxArgV0();

                VM& vm;
                Value& Result;
                R r;
            };

            template <>
            struct UnboxArgV0<const Value>
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }
                ~UnboxArgV1();

                typename Clean<T0>::type _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                typename Clean<T1>::type _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template <typename R, typename T0, typename T1, typename T2>
            struct UnboxArgV3 : public UnboxArgV2<R, T0, T1>
            {
                template <typename DA>
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                typename Clean<T2>::type _2;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3>
            struct UnboxArgV4 : public UnboxArgV3<R, T0, T1, T2>
            {
                template <typename DA>
                UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV3<R, T0, T1, T2>(vm, result, argc, argv, da)
                    , _3(da._3)
                {
                    if (!vm.IsException() && argc > 3)
                        ReadArg(vm, argv[3], _3);
                }

                typename Clean<T3>::type _3;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3, typename T4>
            struct UnboxArgV5 : public UnboxArgV4<R, T0, T1, T2, T3>
            {
                template <typename DA>
                UnboxArgV5(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV4<R, T0, T1, T2, T3>(vm, result, argc, argv, da)
                    , _4(da._4)
                {
                    if (!vm.IsException() && argc > 4)
                        ReadArg(vm, argv[4], _4);
                }

                typename Clean<T4>::type _4;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
            struct UnboxArgV6 : public UnboxArgV5<R, T0, T1, T2, T3, T4>
            {
                UnboxArgV6(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs6<T0, T1, T2, T3, T4, T5>& da)
                    : UnboxArgV5<R, T0, T1, T2, T3, T4>(vm, result, argc, argv, da)
                    , _5(da._5)
                {
                    if (!vm.IsException() && argc > 5)
                        ReadArg(vm, argv[5], _5);
                }

                typename Clean<T5>::type _5;
            };

            struct ThunkInfo;

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    // stand-in for the second base
                    class FocusManagerBase2
                    {
                    public:
                        void* unk00;
                    };

                    class FocusManager : public Class, public FocusManagerBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5>
            struct ThunkFunc6
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2, A3, A4, A5);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// FocusManager class method 4
extern "C" const Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager, 4, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>, const Scaleform::GFx::ASString&, Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer*, bool, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject*, bool, unsigned long>::TMethod Scaleform_GFx_AS3_ThunkFunc6_Method_Classes;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc6<Classes::fl_gfx::FocusManager, 4, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long>::TMethod& ThunkFunc6<Classes::fl_gfx::FocusManager, 4, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long>::GetMethod()
            {
                return Scaleform_GFx_AS3_ThunkFunc6_Method_Classes;
            }

            // src: PC_PDB_2019 0x142407370
            template <>
            void ThunkFunc6<Classes::fl_gfx::FocusManager, 4, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Classes::fl_gfx::FocusManager* obj = static_cast<Classes::fl_gfx::FocusManager*>(_this.GetObject());
                DefArgs6<const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long> def_ags(vm.GetStringManager().CreateEmptyString(), 0, false, 0, false, 0);
                UnboxArgV6<SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long> args(vm, result, argc, argv, def_ags);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.r, args._0, args._1, args._2, args._3, args._4, args._5);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc6_Func_Classes

// @f4 0x142407540  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SystemEx_6 {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct Value;
struct LocalVM;
struct ASString;
extern const Value& Scaleform_GFx_AS3_Value_GetUndefined();
extern void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* v);
extern void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* v);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* val);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* val);
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(Value* val, const ASString& s);

struct ASStringManager;
struct ASStringNode {
    uint64_t unk00;
    ASStringManager* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager {
    uint8_t unk00[0x40];
    ASStringNode emptyNode;
    uint8_t unk60[0x08];
    ASStringNode nullNode;
};

struct ASString {
    ASStringNode* pNode;

    __forceinline ASString(ASStringNode* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    __forceinline ASString(ASStringNode* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString() {
        ASStringNode* n = pNode;
        if (--n->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode* old = pNode;
        if (--old->refCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(old);
        }
        pNode = nn;
    }
};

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
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value(const Value& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                Scaleform_GFx_AS3_Value_AddRefWeakRef(&o);
            } else {
                Scaleform_GFx_AS3_Value_AddRefInternal(&o);
            }
        }
    }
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

struct StringMgrHolder {
    uint8_t unk00[0x208];
    ASStringManager* stringMgr;
};
struct LocalVM {
    uint8_t unk00[0x10];
    StringMgrHolder* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs {
    Value d1;
    __forceinline DefArgs(const Value& p1) : d1(p1) {}
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct SystemEx : BaseA, BaseB {};

typedef void (SystemEx::*MethodPtr)(ASString&, const Value&);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc1_Method_SystemEx_6;

struct UnboxBase {
    LocalVM* vm; Value* result; ASString r;
    __forceinline UnboxBase(LocalVM& v, Value& res) : vm(&v), result(&res), r(&vm->strHolder->stringMgr->emptyNode, 0) {}
    __forceinline ~UnboxBase() { if (!vm->handleException) { Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(result, r); } }
};
struct UnboxArgV1 : UnboxBase {
    const Value* a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxBase(v, res), a1(argc > 0 ? &argv[0] : &defs.d1) {
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x142407540
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    SystemEx* obj = (SystemEx*)_this.value.vptr.p1;
    DefArgs def_ags = DefArgs(Value(Scaleform_GFx_AS3_Value_GetUndefined()));
    UnboxArgV1 args(vm, result, argc, argv, def_ags);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_SystemEx_6)(args.r, *args.a1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_SystemEx_6

// @f4 0x1424076d0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_InteractiveObjectEx_2_InteractiveObject {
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

    // Scaleform::GFx::AS3::Value::Convert2Boolean  // src: modding community (Buffout 4 PDB)
    bool Convert2Boolean() const;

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance InteractiveObjectEx;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class InteractiveObject;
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

// InteractiveObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A InteractiveObject argument: argv[0] coerced to a InteractiveObject when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::InteractiveObject*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, value, argv[0]);
            a0 = static_cast<Instances::fl_display::InteractiveObject*>(value.GetObject());
        }
    }

    Instances::fl_display::InteractiveObject* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            a1 = argv[1].Convert2Boolean();
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::InteractiveObjectEx::*Scaleform_GFx_AS3_ThunkFunc2_Method_InteractiveObjectEx_2_InteractiveObject)(Value& result, Instances::fl_display::InteractiveObject* a0, bool a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::InteractiveObjectEx, 2, Value, Instances::fl_display::InteractiveObject*, bool>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::InteractiveObjectEx* object = static_cast<Classes::fl_gfx::InteractiveObjectEx*>(obj.GetObject());
    UnboxArgV2<Value, Instances::fl_display::InteractiveObject*, bool> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_InteractiveObjectEx_2_InteractiveObject)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_InteractiveObjectEx_2_InteractiveObject

// @f4 0x142407810  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_FocusManager_6_InteractiveObject {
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

    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance FocusManager;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class InteractiveObject;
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

// InteractiveObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A InteractiveObject argument: argv[0] coerced to a InteractiveObject when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::InteractiveObject*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, value, argv[0]);
            a0 = static_cast<Instances::fl_display::InteractiveObject*>(value.GetObject());
        }
    }

    Instances::fl_display::InteractiveObject* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            argv[1].Convert2UInt32(a1);
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::FocusManager::*Scaleform_GFx_AS3_ThunkFunc2_Method_FocusManager_6_InteractiveObject)(Value& result, Instances::fl_display::InteractiveObject* a0, unsigned long a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::FocusManager, 6, Value, Instances::fl_display::InteractiveObject*, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::FocusManager* object = static_cast<Classes::fl_gfx::FocusManager*>(obj.GetObject());
    UnboxArgV2<Value, Instances::fl_display::InteractiveObject*, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_FocusManager_6_InteractiveObject)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_FocusManager_6_InteractiveObject

// @f4 0x1424079f0  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_SystemEx {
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

    bool Convert2Boolean() const;
    CheckResult Convert2UInt32(unsigned long& result) const;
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

namespace Classes {
namespace fl_gfx {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class SystemEx : public BaseA, public BaseB {};
}
}

typedef void (Classes::fl_gfx::SystemEx::*SysExMethod)(Value&, bool, unsigned long, const ASString&);

extern "C" {
    extern SysExMethod Scaleform_GFx_AS3_ThunkFunc3_Method_SystemEx;
}

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;

    UnboxResult(VM& v, Value& r) : vm(v), result(r) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    bool a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxResult<R>(v, r), a1(false) {
        if (argc > 0) {
            a1 = argv[0].Convert2Boolean();
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    unsigned long a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxArgV1<R, A1>(v, r, argc, argv), a2(0) {
        if (!v.IsException() && argc > 1) {
            argv[1].Convert2UInt32(a2);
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

struct DefArgs3 {
    ASString a3;
    DefArgs3(ASString s3) : a3(s3) {}
};

template <class T, int N, class R, class A1, class A2, class A3>
struct ThunkFunc3 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1424079f0
template <class T, int N, class R, class A1, class A2, class A3>
void ThunkFunc3<T, N, R, A1, A2, A3>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.pObj);
    DefArgs3 def(ASString(&vm.GetStringManager().EmptyNode));
    UnboxArgV3<R, A1, A2, A3> args(vm, result, argc, argv, def.a3);
    if (!vm.IsException()) {
        (pThis->*Scaleform_GFx_AS3_ThunkFunc3_Method_SystemEx)(args.result, args.a1, args.a2, args.a3);
    }
}

template void ThunkFunc3<Classes::fl_gfx::SystemEx, 7, const Value, bool, unsigned long, const ASString&>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_SystemEx

// @f4 0x142407b70  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_InteractiveObjectEx_3_InteractiveObject {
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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance InteractiveObjectEx;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class InteractiveObject;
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
            result.SetBool(r);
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

// InteractiveObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A InteractiveObject argument: argv[0] coerced to a InteractiveObject when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::InteractiveObject*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, value, argv[0]);
            a0 = static_cast<Instances::fl_display::InteractiveObject*>(value.GetObject());
        }
    }

    Instances::fl_display::InteractiveObject* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::InteractiveObjectEx::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_InteractiveObjectEx_3_InteractiveObject)(bool& result, Instances::fl_display::InteractiveObject* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::InteractiveObjectEx, 3, bool, Instances::fl_display::InteractiveObject*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::InteractiveObjectEx* object = static_cast<Classes::fl_gfx::InteractiveObjectEx*>(obj.GetObject());
    UnboxArgV1<bool, Instances::fl_display::InteractiveObject*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_InteractiveObjectEx_3_InteractiveObject)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_InteractiveObjectEx_3_InteractiveObject

// @f4 0x142407f90  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_2 {
struct ASStringNode
{
    uint8_t field_00[0x18];
    int32_t refCount;
};

struct ASStringManager
{
    uint8_t field_00[0x40];
    ASStringNode counter;
};

struct StringManager
{
    uint8_t field_00[0x208];
    ASStringManager* manager;
};

struct VM
{
    uint8_t field_00[0x10];
    StringManager* context;
    uint8_t field_18[0x90];
    uint8_t skipNotify;
};

struct Variable
{
    uint32_t type;
    uint64_t field_08;
    uint64_t data;
    uint64_t field_18;

    int Kind() const
    {
        return type & 0x1f;
    }

    bool IsHeap() const
    {
        return ((type >> 9) & 1) != 0;
    }
};

struct BaseA
{
    int32_t field_00;
};

struct BaseB
{
    int32_t field_04;
};

struct TextFieldEx : BaseA, BaseB
{
    uint8_t field_08[0x10];
};

struct Value
{
    uint8_t field_00[0x10];
    TextFieldEx* target;
};

struct CounterRef
{
    ASStringNode* counter;
};

extern char Scaleform_GFx_AS3_fl_text_TextFieldTI;
extern void (TextFieldEx::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_2)(CounterRef*, uint64_t);

void Scaleform_GFx_AS3_Impl_CoerceInternal(VM* object, void* name, Variable* result, void* argument);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variable* variable);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variable* variable);
void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* argument, CounterRef* ref);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* counter);

struct Guard
{
    VM* object;
    void* argument;
    CounterRef ref;
    uint64_t result;

    Guard(VM* sourceObject, void* guardArgument)
        : object(sourceObject), argument(guardArgument)
    {
        ref.counter = &object->context->manager->counter;
        ++ref.counter->refCount;
        result = 0;
    }

    ~Guard()
    {
        if (object->skipNotify == 0)
            Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(argument, &ref);
        ASStringNode* held = ref.counter;
        if (--held->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(held);
    }
};

// Runs a script call and forwards its result through a pointer-to-member callback unless notification is suppressed.
void Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_2(void* unused, VM* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    TextFieldEx* target = obj->target;
    Guard args(vm, argument);
    if (argc > 0)
    {
        Variable value;
        value.type = 0;
        value.field_08 = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_text_TextFieldTI, &value, argv);
        args.result = value.data;
        if (value.Kind() > 9)
        {
            if (value.IsHeap())
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
    }
    if (vm->skipNotify == 0)
        (target->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_2)(&args.ref, args.result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_2

// @f4 0x142408080  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_FocusManager_9_InteractiveObject {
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

    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance FocusManager;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class InteractiveObject;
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

// InteractiveObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A InteractiveObject argument: argv[0] coerced to a InteractiveObject when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::InteractiveObject*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, value, argv[0]);
            a0 = static_cast<Instances::fl_display::InteractiveObject*>(value.GetObject());
        }
    }

    Instances::fl_display::InteractiveObject* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            argv[1].Convert2UInt32(a1);
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::FocusManager::*Scaleform_GFx_AS3_ThunkFunc2_Method_FocusManager_9_InteractiveObject)(Value& result, Instances::fl_display::InteractiveObject* a0, unsigned long a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::FocusManager, 9, Value, Instances::fl_display::InteractiveObject*, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::FocusManager* object = static_cast<Classes::fl_gfx::FocusManager*>(obj.GetObject());
    UnboxArgV2<Value, Instances::fl_display::InteractiveObject*, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_FocusManager_9_InteractiveObject)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_FocusManager_9_InteractiveObject

// @f4 0x142408340  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_10 {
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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance FocusManager;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class InteractiveObject;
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
            result.SetUInt32(r);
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

// InteractiveObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A InteractiveObject argument: argv[0] coerced to a InteractiveObject when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::InteractiveObject*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, value, argv[0]);
            a0 = static_cast<Instances::fl_display::InteractiveObject*>(value.GetObject());
        }
    }

    Instances::fl_display::InteractiveObject* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::FocusManager::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_10)(unsigned long& result, Instances::fl_display::InteractiveObject* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::FocusManager, 10, unsigned long, Instances::fl_display::InteractiveObject*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::FocusManager* object = static_cast<Classes::fl_gfx::FocusManager*>(obj.GetObject());
    UnboxArgV1<unsigned long, Instances::fl_display::InteractiveObject*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_10)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_10

// @f4 0x142408430  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_4 {
struct ASStringNode
{
    uint8_t field_00[0x18];
    int32_t refCount;
};

struct ASStringManager
{
    uint8_t field_00[0x40];
    ASStringNode counter;
};

struct StringManager
{
    uint8_t field_00[0x208];
    ASStringManager* pStringManager;
};

struct VM
{
    uint8_t field_00[0x10];
    StringManager* context;
    uint8_t field_18[0x90];
    uint8_t skipNotify;
};

struct Variable
{
    uint32_t type;
    uint64_t field_08;
    uint64_t data;
    uint64_t field_18;

    int Kind() const
    {
        return type & 0x1f;
    }

    bool IsHeap() const
    {
        return ((type >> 9) & 1) != 0;
    }
};

struct BaseA
{
    int32_t field_00;
};

struct BaseB
{
    int32_t field_04;
};

struct TextFieldEx : BaseA, BaseB
{
    uint8_t field_08[0x10];
};

struct Value
{
    uint8_t field_00[0x10];
    TextFieldEx* target;
};

struct CounterRef
{
    ASStringNode* counter;
};

extern char Scaleform_GFx_AS3_fl_text_TextFieldTI;
extern void (TextFieldEx::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_4)(CounterRef*, uint64_t);

void Scaleform_GFx_AS3_Impl_CoerceInternal(VM* object, void* name, Variable* result, void* argument);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variable* variable);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variable* variable);
void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* argument, CounterRef* ref);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* counter);

struct Guard
{
    VM* object;
    void* argument;
    CounterRef ref;
    uint64_t result;

    Guard(VM* sourceObject, void* guardArgument)
        : object(sourceObject), argument(guardArgument)
    {
        ref.counter = &object->context->pStringManager->counter;
        ++ref.counter->refCount;
        result = 0;
    }

    ~Guard()
    {
        if (object->skipNotify == 0)
            Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(argument, &ref);
        ASStringNode* held = ref.counter;
        if (--held->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(held);
    }
};

// Runs a script call and forwards its result through a pointer-to-member callback unless notification is suppressed.
void Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_4(void* unused, VM* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    TextFieldEx* target = obj->target;
    Guard args(vm, argument);
    if (argc > 0)
    {
        Variable value;
        value.type = 0;
        value.field_08 = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_text_TextFieldTI, &value, argv);
        args.result = value.data;
        if (value.Kind() > 9)
        {
            if (value.IsHeap())
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
    }
    if (vm->skipNotify == 0)
        (target->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_4)(&args.ref, args.result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_4

// @f4 0x142408520  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_FocusManager_11 {
// src: PC_PDB_2019 0x142408520
// Scaleform AS3 thunk for FocusManager method 11 (uint and uint arguments, returns a Boolean): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Classes
{
namespace fl_gfx
{
class __multiple_inheritance FocusManager;
}
}

typedef void (Classes::fl_gfx::FocusManager::*FocusManagerMethod)(bool& result, unsigned long a0, unsigned long a1);
extern FocusManagerMethod Scaleform_GFx_AS3_ThunkFunc2_Method_FocusManager_11;   // the thunk's method pointer (code, this adjustment)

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
    CheckResult Convert2UInt32(unsigned long& result) const;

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
            argv[0].Convert2UInt32(a0);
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
            argv[1].Convert2UInt32(a1);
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
void ThunkFunc2<Classes::fl_gfx::FocusManager, 11, bool, unsigned long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Classes::fl_gfx::FocusManager* self = reinterpret_cast<Classes::fl_gfx::FocusManager*>(obj.GetObject());
    UnboxArgV2<bool, unsigned long, unsigned long> args(
        vm, result, argc, argv,
        DefArgs2<unsigned long, unsigned long>(0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_FocusManager_11)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_FocusManager_11

// @f4 0x142408770  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_12 {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance FocusManager;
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
            result.SetUInt32(r);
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
            argv[0].Convert2UInt32(a0);
        }
    }

    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::FocusManager::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_12)(unsigned long& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::FocusManager, 12, unsigned long, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::FocusManager* object = static_cast<Classes::fl_gfx::FocusManager*>(obj.GetObject());
    UnboxArgV1<unsigned long, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_12)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_12

// @f4 0x142408830  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_6 {
struct ASStringNode
{
    uint8_t field_00[0x18];
    int32_t refCount;
};

struct ASStringManager
{
    uint8_t field_00[0x40];
    ASStringNode counter;
};

struct StringManager
{
    uint8_t field_00[0x208];
    ASStringManager* manager;
};

struct VM
{
    uint8_t field_00[0x10];
    StringManager* context;
    uint8_t field_18[0x90];
    uint8_t skipNotify;
};

struct Variable
{
    uint32_t type;
    uint64_t field_08;
    uint64_t data;
    uint64_t field_18;

    int Kind() const
    {
        return type & 0x1f;
    }

    bool IsHeap() const
    {
        return ((type >> 9) & 1) != 0;
    }
};

struct BaseA
{
    int32_t field_00;
};

struct BaseB
{
    int32_t field_04;
};

struct TextFieldEx : BaseA, BaseB
{
    uint8_t field_08[0x10];
};

struct Value
{
    uint8_t field_00[0x10];
    TextFieldEx* target;
};

struct CounterRef
{
    ASStringNode* counter;
};

extern char Scaleform_GFx_AS3_fl_text_TextFieldTI;
extern void (TextFieldEx::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_6)(CounterRef*, uint64_t);

void Scaleform_GFx_AS3_Impl_CoerceInternal(VM* object, void* name, Variable* result, void* argument);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variable* variable);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variable* variable);
void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* argument, CounterRef* ref);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* counter);

struct Guard
{
    VM* object;
    void* argument;
    CounterRef ref;
    uint64_t result;

    Guard(VM* sourceObject, void* guardArgument)
        : object(sourceObject), argument(guardArgument)
    {
        ref.counter = &object->context->manager->counter;
        ++ref.counter->refCount;
        result = 0;
    }

    ~Guard()
    {
        if (object->skipNotify == 0)
            Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(argument, &ref);
        ASStringNode* held = ref.counter;
        if (--held->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(held);
    }
};

// Runs a script call and forwards its result through a pointer-to-member callback unless notification is suppressed.
void Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_6(void* unused, VM* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    TextFieldEx* target = obj->target;
    Guard args(vm, argument);
    if (argc > 0)
    {
        Variable value;
        value.type = 0;
        value.field_08 = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_text_TextFieldTI, &value, argv);
        args.result = value.data;
        if (value.Kind() > 9)
        {
            if (value.IsHeap())
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
    }
    if (vm->skipNotify == 0)
        (target->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_6)(&args.ref, args.result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_6

// @f4 0x142408920  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_13 {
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
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance FocusManager;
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
            result.SetUInt32(r);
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
            argv[0].Convert2UInt32(a0);
        }
    }

    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::FocusManager::*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_13)(unsigned long& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::FocusManager, 13, unsigned long, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::FocusManager* object = static_cast<Classes::fl_gfx::FocusManager*>(obj.GetObject());
    UnboxArgV1<unsigned long, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_FocusManager_13)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_FocusManager_13

// @f4 0x1424089e0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_7 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class __multiple_inheritance Instance;
			class Object;
			class ThunkInfo;
			struct TypeInfo;

			class Value
			{
			public:
				Value() : flags(0), bonus(0) {}
				~Value()
				{
					uint32_t f = flags;
					if (static_cast<int32_t>(f & 0x1F) > 9) {
						if (IsWeakFlag(f))
							Scaleform_GFx_AS3_Value_ReleaseWeakRef();
						else
							Scaleform_GFx_AS3_Value_ReleaseInternal();
					}
				}

				static bool IsWeakFlag(uint32_t a_flags) { return ((a_flags >> 9) & 1) != 0; }
				int8_t GetKind() const { return static_cast<int8_t>(flags & 0x1F); }
				bool IsWeakRef() const { return ((flags >> 9) & 1) != 0; }
				void* GetObject() const { return object; }

				void Scaleform_GFx_AS3_Value_ReleaseWeakRef();  // release a weak reference
				void Scaleform_GFx_AS3_Value_ReleaseInternal();  // release a strong reference
				bool Convert2Boolean() const;  // convert to Boolean

				uint32_t flags;   // 00
				uint32_t pad04;   // 04
				void*    bonus;   // 08
				void*    object;  // 10
				uint64_t unk18;   // 18
			};

			class VM
			{
			public:
				void Scaleform_GFx_AS3_Impl_CoerceInternal(const TypeInfo& a_type, Value& a_result, const Value& a_value);  // coerce to type

				bool IsException() const { return exceptionPending; }

				uint8_t unk00[0xA8];
				bool    exceptionPending;  // A8
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;
extern void (Instance::*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_7)(Value& a_result, Object* a_arg0, bool a_arg1);  // the bound method

// src: reasoned - native AS3 thunk: coerces (Object, Boolean) arguments and calls the bound method on 'this'.
void Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_TextField(const ThunkInfo& a_info, VM& vm, const Value& obj, Value& result, uint32_t argc,
                   const Value* argv)
{
	Instance* self = static_cast<Instance*>(obj.GetObject());
	Object* arg0 = 0;
	if (argc > 0) {
		Value converted;
		vm.Scaleform_GFx_AS3_Impl_CoerceInternal(Scaleform_GFx_AS3_fl_text_TextFieldTI, converted, argv[0]);
		arg0 = static_cast<Object*>(converted.GetObject());
	}
	bool arg1 = false;
	if (!vm.IsException() && argc > 1)
		arg1 = argv[1].Convert2Boolean();
	if (vm.IsException())
		return;
	(self->*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_7)(result, arg0, arg1);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_7

// @f4 0x142408ca0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_8 {
struct Value;
struct LocalVM;
extern void Scaleform_GFx_AS3_Impl_CoerceInternal(LocalVM* vm, const void* ti, Value* dst, const Value* src);
extern uint8_t Scaleform_GFx_AS3_fl_text_TextFieldTI[];
extern const Value& Scaleform_GFx_AS3_Value_GetUndefined();
extern void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* v);
extern void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* v);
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
    __forceinline Value(const Value& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                Scaleform_GFx_AS3_Value_AddRefWeakRef(&o);
            } else {
                Scaleform_GFx_AS3_Value_AddRefInternal(&o);
            }
        }
    }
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
struct DefArgs {
    void* d1;
    Value d2;
    __forceinline DefArgs(void* p1, const Value& p2) : d1(p1), d2(p2) {}
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct TextFieldEx : BaseA, BaseB {};

typedef void (TextFieldEx::*MethodPtr)(Value&, void*, const Value&);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_8;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    __forceinline UnboxBase(LocalVM& v, Value& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1 : UnboxBase {
    void* a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxBase(v, res), a1(defs.d1) {
        if (argc > 0) {
            Value tmp;
            Scaleform_GFx_AS3_Impl_CoerceInternal(&v, Scaleform_GFx_AS3_fl_text_TextFieldTI, &tmp, &argv[0]);
            a1 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV2 : UnboxArgV1 {
    const Value* a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxArgV1(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x142408ca0
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    TextFieldEx* obj = (TextFieldEx*)_this.value.vptr.p1;
    DefArgs def_ags(0, Value(Scaleform_GFx_AS3_Value_GetUndefined()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_8)(*args.result, args.a1, *args.a2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_8

// @f4 0x142408f40  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_FocusManager_Sprite {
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

    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance FocusManager;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class Sprite;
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

// Sprite's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_SpriteTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Sprite argument: argv[0] coerced to a Sprite when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::Sprite*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_SpriteTI, value, argv[0]);
            a0 = static_cast<Instances::fl_display::Sprite*>(value.GetObject());
        }
    }

    Instances::fl_display::Sprite* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            argv[1].Convert2UInt32(a1);
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::FocusManager::*Scaleform_GFx_AS3_ThunkFunc2_Method_FocusManager_Sprite)(Value& result, Instances::fl_display::Sprite* a0, unsigned long a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::FocusManager, 15, Value, Instances::fl_display::Sprite*, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::FocusManager* object = static_cast<Classes::fl_gfx::FocusManager*>(obj.GetObject());
    UnboxArgV2<Value, Instances::fl_display::Sprite*, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_FocusManager_Sprite)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_FocusManager_Sprite

// @f4 0x142409040  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_TextFieldEx {
namespace Scaleform
{
    namespace GFx
    {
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
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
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
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                void* GetObject() const { return value.VS.p1; }

                Value() : Flags(kUndefined) { Bonus = 0; }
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
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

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
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T>
            struct Clean
            {
                typedef T type;
            };
            template <typename T>
            struct Clean<const T&>
            {
                typedef T type;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                typename Clean<T0>::type _0;
                typename Clean<T1>::type _1;
            };

            template <typename T0, typename T1, typename T2>
            struct DefArgs3 : public DefArgs2<T0, T1>
            {
                DefArgs3(T0 a0, T1 a1, T2 a2) : DefArgs2<T0, T1>(a0, a1), _2(a2) {}

                typename Clean<T2>::type _2;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            // stand-in: the type description CoerceInternal checks against
            struct TypeInfo
            {
                unsigned Flags;
            };

            namespace Impl
            {
                void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
            }

            namespace Instances
            {
                namespace fl_text
                {
                    class TextField;
                }

                namespace fl_display
                {
                    class BitmapData;
                }
            }
        }
    }
}

// TextField's and BitmapData's type descriptions
extern "C" const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;
extern "C" const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_display_BitmapDataTI;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            struct TypeInfoOf;

            template <>
            struct TypeInfoOf<Instances::fl_text::TextField>
            {
                static const TypeInfo& Get() { return Scaleform_GFx_AS3_fl_text_TextFieldTI; }
            };

            template <>
            struct TypeInfoOf<Instances::fl_display::BitmapData>
            {
                static const TypeInfo& Get() { return Scaleform_GFx_AS3_fl_display_BitmapDataTI; }
            };

            template <class T>
            __forceinline void ReadArg(VM& vm, const Value& v, T*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, TypeInfoOf<T>::Get(), r, v);
                to = static_cast<T*>(r.GetObject());
            }

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }

                typename Clean<T0>::type _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                typename Clean<T1>::type _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template <typename R, typename T0, typename T1, typename T2>
            struct UnboxArgV3 : public UnboxArgV2<R, T0, T1>
            {
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs3<T0, T1, T2>& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                typename Clean<T2>::type _2;
            };

            struct ThunkInfo;

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    // stand-in for the second base
                    class TextFieldExBase2
                    {
                    public:
                        void* unk00;
                    };

                    class TextFieldEx : public Class, public TextFieldExBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1, typename A2>
            struct ThunkFunc3
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// TextFieldEx class method 8
extern "C" const Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx, 8, const Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Instances::fl_text::TextField*, const Scaleform::GFx::ASString&, Scaleform::GFx::AS3::Instances::fl_display::BitmapData*>::TMethod Scaleform_GFx_AS3_ThunkFunc3_Method_TextFieldEx;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc3<Classes::fl_gfx::TextFieldEx, 8, const Value, Instances::fl_text::TextField*, const ASString&, Instances::fl_display::BitmapData*>::TMethod& ThunkFunc3<Classes::fl_gfx::TextFieldEx, 8, const Value, Instances::fl_text::TextField*, const ASString&, Instances::fl_display::BitmapData*>::GetMethod()
            {
                return Scaleform_GFx_AS3_ThunkFunc3_Method_TextFieldEx;
            }

            // src: PC_PDB_2019 0x142409040
            template <>
            void ThunkFunc3<Classes::fl_gfx::TextFieldEx, 8, const Value, Instances::fl_text::TextField*, const ASString&, Instances::fl_display::BitmapData*>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Classes::fl_gfx::TextFieldEx* obj = static_cast<Classes::fl_gfx::TextFieldEx*>(_this.GetObject());
                DefArgs3<Instances::fl_text::TextField*, const ASString&, Instances::fl_display::BitmapData*> def_ags(0, vm.GetStringManager().CreateEmptyString(), 0);
                UnboxArgV3<const Value, Instances::fl_text::TextField*, const ASString&, Instances::fl_display::BitmapData*> args(vm, result, argc, argv, def_ags);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.Result, args._0, args._1, args._2);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_TextFieldEx

// @f4 0x142409380  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_10 {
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

    // Scaleform::GFx::AS3::Value::Convert2Boolean  // src: modding community (Buffout 4 PDB)
    bool Convert2Boolean() const;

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance TextFieldEx;
}
}

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class TextField;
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

// TextField's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A TextField argument: argv[0] coerced to a TextField when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_text::TextField*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, value, argv[0]);
            a0 = static_cast<Instances::fl_text::TextField*>(value.GetObject());
        }
    }

    Instances::fl_text::TextField* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            a1 = argv[1].Convert2Boolean();
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::TextFieldEx::*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_10)(Value& result, Instances::fl_text::TextField* a0, bool a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::TextFieldEx, 10, Value, Instances::fl_text::TextField*, bool>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::TextFieldEx* object = static_cast<Classes::fl_gfx::TextFieldEx*>(obj.GetObject());
    UnboxArgV2<Value, Instances::fl_text::TextField*, bool> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_10)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_10

// @f4 0x142409450  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_11 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,18,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423bf400); the declarations below are named after that copy's types.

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
namespace fl_geom {
// class key unknown (no RTTI)
class __multiple_inheritance Rectangle;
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
            result.SetBool(r);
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

// Rectangle's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Rectangle argument: argv[0] coerced to a Rectangle when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Rectangle*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Rectangle*>(value.GetObject());
        }
    }

    Instances::fl_geom::Rectangle* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Rectangle::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_11)(bool& result, Instances::fl_geom::Rectangle* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Rectangle, 18, bool, Instances::fl_geom::Rectangle*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Rectangle* object = static_cast<Instances::fl_geom::Rectangle*>(obj.GetObject());
    UnboxArgV1<bool, Instances::fl_geom::Rectangle*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_11)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_11

// @f4 0x142409540  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_12 {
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

    // Scaleform::GFx::AS3::Value::Convert2Boolean  // src: modding community (Buffout 4 PDB)
    bool Convert2Boolean() const;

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance TextFieldEx;
}
}

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class TextField;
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

// TextField's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A TextField argument: argv[0] coerced to a TextField when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_text::TextField*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, value, argv[0]);
            a0 = static_cast<Instances::fl_text::TextField*>(value.GetObject());
        }
    }

    Instances::fl_text::TextField* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            a1 = argv[1].Convert2Boolean();
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::TextFieldEx::*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_12)(Value& result, Instances::fl_text::TextField* a0, bool a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::TextFieldEx, 12, Value, Instances::fl_text::TextField*, bool>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::TextFieldEx* object = static_cast<Classes::fl_gfx::TextFieldEx*>(obj.GetObject());
    UnboxArgV2<Value, Instances::fl_text::TextField*, bool> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_12)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_12

// @f4 0x142409610  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_13 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,18,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423bf400); the declarations below are named after that copy's types.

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
namespace fl_geom {
// class key unknown (no RTTI)
class __multiple_inheritance Rectangle;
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
            result.SetBool(r);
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

// Rectangle's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Rectangle argument: argv[0] coerced to a Rectangle when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Rectangle*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Rectangle*>(value.GetObject());
        }
    }

    Instances::fl_geom::Rectangle* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Rectangle::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_13)(bool& result, Instances::fl_geom::Rectangle* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Rectangle, 18, bool, Instances::fl_geom::Rectangle*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Rectangle* object = static_cast<Instances::fl_geom::Rectangle*>(obj.GetObject());
    UnboxArgV1<bool, Instances::fl_geom::Rectangle*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_13)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_13

// @f4 0x1424097f0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_TextField {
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

    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance TextFieldEx;
}
}

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class TextField;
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

// TextField's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A TextField argument: argv[0] coerced to a TextField when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_text::TextField*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, value, argv[0]);
            a0 = static_cast<Instances::fl_text::TextField*>(value.GetObject());
        }
    }

    Instances::fl_text::TextField* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            argv[1].Convert2UInt32(a1);
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::TextFieldEx::*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_TextField)(Value& result, Instances::fl_text::TextField* a0, unsigned long a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::TextFieldEx, 14, Value, Instances::fl_text::TextField*, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::TextFieldEx* object = static_cast<Classes::fl_gfx::TextFieldEx*>(obj.GetObject());
    UnboxArgV2<Value, Instances::fl_text::TextField*, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_TextField)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_TextField

// @f4 0x1424098f0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_15 {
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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance TextFieldEx;
}
}

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class TextField;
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
            result.SetUInt32(r);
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

// TextField's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A TextField argument: argv[0] coerced to a TextField when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_text::TextField*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, value, argv[0]);
            a0 = static_cast<Instances::fl_text::TextField*>(value.GetObject());
        }
    }

    Instances::fl_text::TextField* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::TextFieldEx::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_15)(unsigned long& result, Instances::fl_text::TextField* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::TextFieldEx, 15, unsigned long, Instances::fl_text::TextField*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::TextFieldEx* object = static_cast<Classes::fl_gfx::TextFieldEx*>(obj.GetObject());
    UnboxArgV1<unsigned long, Instances::fl_text::TextField*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_15)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_15

// @f4 0x1424099e0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_16 {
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

    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance TextFieldEx;
}
}

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class TextField;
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

// TextField's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A TextField argument: argv[0] coerced to a TextField when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_text::TextField*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, value, argv[0]);
            a0 = static_cast<Instances::fl_text::TextField*>(value.GetObject());
        }
    }

    Instances::fl_text::TextField* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            argv[1].Convert2UInt32(a1);
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::TextFieldEx::*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_16)(Value& result, Instances::fl_text::TextField* a0, unsigned long a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::TextFieldEx, 16, Value, Instances::fl_text::TextField*, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::TextFieldEx* object = static_cast<Classes::fl_gfx::TextFieldEx*>(obj.GetObject());
    UnboxArgV2<Value, Instances::fl_text::TextField*, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_16)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_16

// @f4 0x142409ae0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_17 {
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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance TextFieldEx;
}
}

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class TextField;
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
            result.SetUInt32(r);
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

// TextField's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A TextField argument: argv[0] coerced to a TextField when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_text::TextField*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, value, argv[0]);
            a0 = static_cast<Instances::fl_text::TextField*>(value.GetObject());
        }
    }

    Instances::fl_text::TextField* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::TextFieldEx::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_17)(unsigned long& result, Instances::fl_text::TextField* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::TextFieldEx, 17, unsigned long, Instances::fl_text::TextField*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::TextFieldEx* object = static_cast<Classes::fl_gfx::TextFieldEx*>(obj.GetObject());
    UnboxArgV1<unsigned long, Instances::fl_text::TextField*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_17)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_17

// @f4 0x142409cb0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_18 {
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

    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance TextFieldEx;
}
}

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class TextField;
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

// TextField's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A TextField argument: argv[0] coerced to a TextField when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_text::TextField*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, value, argv[0]);
            a0 = static_cast<Instances::fl_text::TextField*>(value.GetObject());
        }
    }

    Instances::fl_text::TextField* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            argv[1].Convert2UInt32(a1);
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::TextFieldEx::*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_18)(Value& result, Instances::fl_text::TextField* a0, unsigned long a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::TextFieldEx, 18, Value, Instances::fl_text::TextField*, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::TextFieldEx* object = static_cast<Classes::fl_gfx::TextFieldEx*>(obj.GetObject());
    UnboxArgV2<Value, Instances::fl_text::TextField*, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_18)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_18

// @f4 0x142409ea0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_19 {
// src: PC_PDB_2019 0x142409ea0
// Scaleform AS3 thunk for TextFieldEx class method 19 (a TextField argument, returning a uint): coerces the argument
// to a TextField (null when missing), calls the method through the thunk's member-function pointer unless the VM is
// handling an exception and, again unless it is, boxes the uint into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;
class VM;
struct TypeInfo;

class Value
{
public:
    enum
    {
        kUInt = 3,
        kKindMask = 0x1f
    };

    enum KindType
    {
        kUndefined = 0
    };

    union V1U
    {
        unsigned long VUInt;
        double VNumber;
    };

    struct VU
    {
        V1U V1;
        void* V2;
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return value.pObj; }

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(unsigned long v)
    {
        SetKind(kUInt);
        VU u;
        u.V1.VUInt = v;
        value.vu = u;
    }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            ReleaseInternal();
    }
    void ReleaseWeakRef();
    void ReleaseInternal();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* pBonus;
    union
    {
        VU vu;
        Object* pObj;
    } value;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Impl
{
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Classes
{
namespace fl_gfx
{
class __multiple_inheritance TextFieldEx;
}
}
namespace Instances
{
namespace fl_text
{
class TextField;
}
}

extern const TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;   // the TextField class's type info

typedef void (Classes::fl_gfx::TextFieldEx::*TextFieldExMethod)(unsigned long& result,
                                                                         Instances::fl_text::TextField* a0);
extern TextFieldExMethod Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_19;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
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

template <class T>
inline void ReadArgObject(VM& vm, const TypeInfo& ti, const Value& arg, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ti, coerced, arg);
    result = reinterpret_cast<T*>(coerced.GetObject());
}

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            ReadArgObject(avm, Scaleform_GFx_AS3_fl_text_TextFieldTI, argv[0], a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::TextFieldEx, 19, unsigned long, Instances::fl_text::TextField*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl_gfx::TextFieldEx* self = reinterpret_cast<Classes::fl_gfx::TextFieldEx*>(obj.GetObject());
    UnboxArgV1<unsigned long, Instances::fl_text::TextField*> args(
        vm, result, argc, argv, DefArgs1<Instances::fl_text::TextField*>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_19)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_19

// @f4 0x142409f90  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_20 {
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

    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance TextFieldEx;
}
}

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class TextField;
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

// TextField's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A TextField argument: argv[0] coerced to a TextField when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_text::TextField*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, value, argv[0]);
            a0 = static_cast<Instances::fl_text::TextField*>(value.GetObject());
        }
    }

    Instances::fl_text::TextField* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            argv[1].Convert2UInt32(a1);
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::TextFieldEx::*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_20)(Value& result, Instances::fl_text::TextField* a0, unsigned long a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::TextFieldEx, 20, Value, Instances::fl_text::TextField*, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::TextFieldEx* object = static_cast<Classes::fl_gfx::TextFieldEx*>(obj.GetObject());
    UnboxArgV2<Value, Instances::fl_text::TextField*, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_TextFieldEx_20)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_TextFieldEx_20

// @f4 0x14240a090  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_21 {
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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance TextFieldEx;
}
}

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class TextField;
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
            result.SetUInt32(r);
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

// TextField's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A TextField argument: argv[0] coerced to a TextField when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_text::TextField*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, value, argv[0]);
            a0 = static_cast<Instances::fl_text::TextField*>(value.GetObject());
        }
    }

    Instances::fl_text::TextField* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::TextFieldEx::*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_21)(unsigned long& result, Instances::fl_text::TextField* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::TextFieldEx, 21, unsigned long, Instances::fl_text::TextField*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::TextFieldEx* object = static_cast<Classes::fl_gfx::TextFieldEx*>(obj.GetObject());
    UnboxArgV1<unsigned long, Instances::fl_text::TextField*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_TextFieldEx_21)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_TextFieldEx_21

// @f4 0x14240a180  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectEx_0 {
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

    // Scaleform::GFx::AS3::Value::Convert2Boolean  // src: modding community (Buffout 4 PDB)
    bool Convert2Boolean() const;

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance DisplayObjectEx;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class DisplayObject;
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

// DisplayObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A DisplayObject argument: argv[0] coerced to a DisplayObject when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::DisplayObject*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, value, argv[0]);
            a0 = static_cast<Instances::fl_display::DisplayObject*>(value.GetObject());
        }
    }

    Instances::fl_display::DisplayObject* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            a1 = argv[1].Convert2Boolean();
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::DisplayObjectEx::*Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectEx_0)(Value& result, Instances::fl_display::DisplayObject* a0, bool a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::DisplayObjectEx, 0, Value, Instances::fl_display::DisplayObject*, bool>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::DisplayObjectEx* object = static_cast<Classes::fl_gfx::DisplayObjectEx*>(obj.GetObject());
    UnboxArgV2<Value, Instances::fl_display::DisplayObject*, bool> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectEx_0)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectEx_0

// @f4 0x14240a800  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_DisplayObjectEx_3 {
struct ASStringNode
{
    uint8_t field_00[0x18];
    int32_t refCount;
};

struct ASStringManager
{
    uint8_t field_00[0x40];
    ASStringNode counter;
};

struct StringManager
{
    uint8_t field_00[0x208];
    ASStringManager* manager;
};

struct VM
{
    uint8_t field_00[0x10];
    StringManager* context;
    uint8_t field_18[0x90];
    uint8_t skipNotify;
};

struct Variable
{
    uint32_t type;
    uint64_t field_08;
    uint64_t data;
    uint64_t field_18;

    int Kind() const
    {
        return type & 0x1f;
    }

    bool IsHeap() const
    {
        return ((type >> 9) & 1) != 0;
    }
};

struct BaseA
{
    int32_t field_00;
};

struct BaseB
{
    int32_t field_04;
};

struct DisplayObjectEx : BaseA, BaseB
{
    uint8_t field_08[0x10];
};

struct Value
{
    uint8_t field_00[0x10];
    DisplayObjectEx* target;
};

struct CounterRef
{
    ASStringNode* counter;
};

extern char Scaleform_GFx_AS3_fl_display_DisplayObjectTI;
extern void (DisplayObjectEx::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_3)(CounterRef*, uint64_t);

void Scaleform_GFx_AS3_Impl_CoerceInternal(VM* object, void* name, Variable* result, void* argument);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Variable* variable);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Variable* variable);
void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* argument, CounterRef* ref);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* counter);

struct Guard
{
    VM* object;
    void* argument;
    CounterRef ref;
    uint64_t result;

    Guard(VM* sourceObject, void* guardArgument)
        : object(sourceObject), argument(guardArgument)
    {
        ref.counter = &object->context->manager->counter;
        ++ref.counter->refCount;
        result = 0;
    }

    ~Guard()
    {
        if (object->skipNotify == 0)
            Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(argument, &ref);
        ASStringNode* held = ref.counter;
        if (--held->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(held);
    }
};

// Runs a script call and forwards its result through a pointer-to-member callback unless notification is suppressed.
void Scaleform_GFx_AS3_ThunkFunc1_Func_Classes_fl_gfx_DisplayObjectEx_3(void* unused, VM* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    DisplayObjectEx* target = obj->target;
    Guard args(vm, argument);
    if (argc > 0)
    {
        Variable value;
        value.type = 0;
        value.field_08 = 0;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_display_DisplayObjectTI, &value, argv);
        args.result = value.data;
        if (value.Kind() > 9)
        {
            if (value.IsHeap())
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(&value);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(&value);
        }
    }
    if (vm->skipNotify == 0)
        (target->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_3)(&args.ref, args.result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_DisplayObjectEx_3

// @f4 0x14240aa50  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_IMEEx {
struct Value {
    char field_00[0x10];
    int64_t base;
};

extern char Scaleform_GFx_AS3_fl_gfx_IMECandidateListStyleTI;
extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_IMEEx)(int64_t key, void* argument, void* value);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_IMEEx_at_8;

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
void Scaleform_GFx_AS3_ThunkFunc1_Func_IMEEx(void* unused, Subject* vm, Value* obj, void* argument, uint32_t argc, void* argv)
{
    int64_t base = obj->base;
    void* value = 0;
    if (argc > 0) {
        Variant result;
        Scaleform_GFx_AS3_Impl_CoerceInternal(vm, &Scaleform_GFx_AS3_fl_gfx_IMECandidateListStyleTI, &result, argv);
        value = result.value;
    }
    if (!vm->skip) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_IMEEx(Scaleform_GFx_AS3_ThunkFunc1_Method_IMEEx_at_8 + base, argument, value);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_IMEEx

// @f4 0x14240ab00  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectEx_4 {
// src: PC_PDB_2019 0x14240ab00
// Scaleform AS3 thunk for DisplayObjectEx method 4 (a DisplayObject and a Number argument, result written straight into the
// result value): coerces the first argument to a DisplayObject (null when missing), converts the second (0 when
// missing, skipped after an exception), then, unless the VM is handling an exception, calls the method through the
// thunk's member-function pointer.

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
class Object;
class VM;
struct TypeInfo;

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
        kKindMask = 0x1f
    };

    enum KindType
    {
        kUndefined = 0
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Number(double& result) const;

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void ReleaseWeakRef();
    void Scaleform_GFx_AS3_Value_ReleaseInternal();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* pBonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Impl
{
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Classes
{
namespace fl_gfx
{
class __multiple_inheritance DisplayObjectEx;
}
}
namespace Instances
{
namespace fl_display
{
class DisplayObject;
}
}

extern const TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;   // the DisplayObject class's type info

typedef void (Classes::fl_gfx::DisplayObjectEx::*DisplayObjectExMethod)(const Value& result,
                                                                             Instances::fl_display::DisplayObject* a0,
                                                                             double a1);
extern DisplayObjectExMethod Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectEx_4;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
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

template <class T>
inline void ReadArgObject(VM& vm, const TypeInfo& ti, const Value& arg, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ti, coerced, arg);
    result = reinterpret_cast<T*>(coerced.GetObject());
}

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            ReadArgObject(avm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, argv[0], a0);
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
void ThunkFunc2<Classes::fl_gfx::DisplayObjectEx, 4, const Value, Instances::fl_display::DisplayObject*,
                double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                                     const Value* argv)
{
    Classes::fl_gfx::DisplayObjectEx* self = reinterpret_cast<Classes::fl_gfx::DisplayObjectEx*>(obj.GetObject());
    UnboxArgV2<const Value, Instances::fl_display::DisplayObject*, double> args(
        vm, result, argc, argv, DefArgs2<Instances::fl_display::DisplayObject*, double>(0, NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_DisplayObjectEx_4)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_DisplayObjectEx_4

// @f4 0x14240ad50  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_IMEEx {
namespace Scaleform
{
    namespace GFx
    {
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
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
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
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                void* GetObject() const { return value.VS.p1; }

                Value() : Flags(kUndefined) { Bonus = 0; }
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
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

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
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T>
            struct Clean
            {
                typedef T type;
            };
            template <typename T>
            struct Clean<const T&>
            {
                typedef T type;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                typename Clean<T0>::type _0;
                typename Clean<T1>::type _1;
            };

            template <typename T0, typename T1, typename T2>
            struct DefArgs3 : public DefArgs2<T0, T1>
            {
                DefArgs3(T0 a0, T1 a1, T2 a2) : DefArgs2<T0, T1>(a0, a1), _2(a2) {}

                typename Clean<T2>::type _2;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            // stand-in: the type description CoerceInternal checks against
            struct TypeInfo
            {
                unsigned Flags;
            };

            namespace Impl
            {
                void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class Sprite;
                }
            }
        }
    }
}

// the argument classes' type descriptions
extern "C" const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_display_SpriteTI;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            struct TypeInfoOf;

            template <>
            struct TypeInfoOf<Instances::fl_display::Sprite>
            {
                static const TypeInfo& Get() { return Scaleform_GFx_AS3_fl_display_SpriteTI; }
            };

            template <class T>
            __forceinline void ReadArg(VM& vm, const Value& v, T*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, TypeInfoOf<T>::Get(), r, v);
                to = static_cast<T*>(r.GetObject());
            }

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }

                typename Clean<T0>::type _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                typename Clean<T1>::type _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template <typename R, typename T0, typename T1, typename T2>
            struct UnboxArgV3 : public UnboxArgV2<R, T0, T1>
            {
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs3<T0, T1, T2>& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                typename Clean<T2>::type _2;
            };

            struct ThunkInfo;

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    // stand-in for the second base
                    class IMEExBase2
                    {
                    public:
                        void* unk00;
                    };

                    class IMEEx : public Class, public IMEExBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1, typename A2>
            struct ThunkFunc3
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// IMEEx method 1
extern "C" const Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Classes::fl_gfx::IMEEx, 1, const Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Instances::fl_display::Sprite*, const Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&>::TMethod Scaleform_GFx_AS3_ThunkFunc3_Method_IMEEx;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc3<Classes::fl_gfx::IMEEx, 1, const Value, Instances::fl_display::Sprite*, const ASString&, const ASString&>::TMethod& ThunkFunc3<Classes::fl_gfx::IMEEx, 1, const Value, Instances::fl_display::Sprite*, const ASString&, const ASString&>::GetMethod()
            {
                return Scaleform_GFx_AS3_ThunkFunc3_Method_IMEEx;
            }

            // src: PC_PDB_2019 0x14240ad50
            template <>
            void ThunkFunc3<Classes::fl_gfx::IMEEx, 1, const Value, Instances::fl_display::Sprite*, const ASString&, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Classes::fl_gfx::IMEEx* obj = static_cast<Classes::fl_gfx::IMEEx*>(_this.GetObject());
                StringManager& sm = vm.GetStringManager();
                DefArgs3<Instances::fl_display::Sprite*, const ASString&, const ASString&> def_ags(0, sm.CreateEmptyString(), sm.CreateEmptyString());
                UnboxArgV3<const Value, Instances::fl_display::Sprite*, const ASString&, const ASString&> args(vm, result, argc, argv, def_ags);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.Result, args._0, args._1, args._2);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_IMEEx

// @f4 0x14240aef0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_DisplayObjectEx_5 {
namespace Scaleform {
namespace GFx {
namespace NumberUtil {
// Scaleform::GFx::NumberUtil::NaN  // src: modding community (Buffout 4 PDB)
double NaN();
}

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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance DisplayObjectEx;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class DisplayObject;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r(NumberUtil::NaN()) {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetNumber(r);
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

// DisplayObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void Scaleform_GFx_AS3_Impl_CoerceInternal(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A DisplayObject argument: argv[0] coerced to a DisplayObject when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::DisplayObject*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::Scaleform_GFx_AS3_Impl_CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, value, argv[0]);
            a0 = static_cast<Instances::fl_display::DisplayObject*>(value.GetObject());
        }
    }

    Instances::fl_display::DisplayObject* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::DisplayObjectEx::*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_5)(double& result, Instances::fl_display::DisplayObject* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::DisplayObjectEx, 5, double, Instances::fl_display::DisplayObject*>::Func(ThunkInfo& info, VM& vm, Value& obj, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::DisplayObjectEx* object = static_cast<Classes::fl_gfx::DisplayObjectEx*>(obj.GetObject());
    UnboxArgV1<double, Instances::fl_display::DisplayObject*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_gfx_DisplayObjectEx_5)(args.r, args.a0);
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_gfx_DisplayObjectEx_5

// @f4 0x14240b410  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_Extensions {
extern double Scaleform_GFx_NumberUtil_NaN();
struct RefObj;
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(RefObj* obj);
struct Value;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const Value* val, CheckResult* cr, double& out);
extern bool Scaleform_GFx_AS3_Value_Convert2Boolean(const Value* val);
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Value* val, RefObj* obj);

struct RefObj {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr {
    RefObj* pObject;

    __forceinline SPtr(RefObj* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr(const SPtr& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(p);
            }
        }
    }
};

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

};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU value;
    __forceinline void AssignUnsafe(const SPtr& v) {
        SPtr tmp(v);
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(this, tmp.pObject);
    }
};

struct LocalVM {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Extensions : BaseA, BaseB {};

typedef void (Extensions::*MethodPtr)(SPtr&, double, double, bool);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc3_Method_Extensions;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    SPtr r;

    __forceinline UnboxBase(LocalVM& v, Value& res)
        : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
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
    double a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double d1, double d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Number(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3 : UnboxArgV2 {
    bool a3;

    __forceinline UnboxArgV3(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double d1, double d2, bool d3)
        : UnboxArgV2(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            a3 = Scaleform_GFx_AS3_Value_Convert2Boolean(&argv[2]);
        }
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x14240b410
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Extensions* obj = (Extensions*)_this.value.vptr.p1;
    UnboxArgV3 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), Scaleform_GFx_NumberUtil_NaN(), false);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc3_Method_Extensions)(args.r, args.a1, args.a2, args.a3);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_Extensions

// @f4 0x14240ce50  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_double_DisplayObject {
namespace Scaleform {
namespace GFx {
namespace NumberUtil {
// Scaleform::GFx::NumberUtil::NaN  // src: modding community (Buffout 4 PDB)
double NaN();
}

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
namespace fl_display {
class DisplayObject;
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

// DisplayObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

// A DisplayObject argument: the value coerced to a DisplayObject.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, Instances::fl_display::DisplayObject*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, coerced, value);
    out = static_cast<Instances::fl_display::DisplayObject*>(coerced.GetObject());
}

// The script result of a native method and the native value it is set from.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r(NumberUtil::NaN()) {}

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
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<A0>& defaults)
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
template UnboxArgV1<double, Instances::fl_display::DisplayObject*>::UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs1<Instances::fl_display::DisplayObject*>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_double_DisplayObject

// @f4 0x14240d0e0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_ASString_DisplayObject {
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

struct TypeInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value;

extern "C" {
    void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* self);
}

struct ValueUnion {
    union {
        long VInt;
        void* VObj;
    };
    uint64_t Extra;
};

class Value {
private:
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    ValueUnion value;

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

    CheckResult Convert2String(ASString& result) const;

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

struct ObjectTraits {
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
    virtual bool Coerce(const Value& src, Value& dst);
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
    uint8_t bPad[7];
    uint64_t qMid[37];
    ObjectTraits* pObjectTraits;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Impl {
    void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
};

class Class { uint64_t qF; };

namespace Instances {
namespace fl {
    class Object { uint64_t qF; };
}
namespace fl_display {
    class DisplayObject { uint64_t qF; };
}
namespace fl_utils {
    class ByteArray { uint64_t qF; };
}
namespace fl_text {
    class TextField { uint64_t qF; };
}
namespace fl_external {
    class ExtensionContext { uint64_t qF; };
}
namespace fl_vec {
    class Vector_object { uint64_t qF; };
}
namespace fl_geom {
    class Matrix { uint64_t qF; };
    class ColorTransform { uint64_t qF; };
}
namespace fl_net {
    class URLRequest { uint64_t qF; };
}
}

extern "C" {
    extern const TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;
}

template <class A1>
struct DefArgs1 {
    A1 a1;
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    ASString res;

    UnboxResult(VM& v, Value& r) : vm(v), result(r), res(&vm.GetStringManager().EmptyNode) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    A1 a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def);
};

// src: PC_PDB_2019 0x14240d0e0
template <class R, class A1>
UnboxArgV1<R, A1>::UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def)
    : UnboxResult<R>(v, r), a1(def.a1) {
    if (argc > 0) {
        Value tmp;
        Impl::CoerceInternal(v, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, tmp, argv[0]);
        a1 = static_cast<A1>(tmp.value.VObj);
    }
}

template UnboxArgV1<ASString, Instances::fl_display::DisplayObject*>::UnboxArgV1(
    VM&, Value&, unsigned int, const Value*, const DefArgs1<Instances::fl_display::DisplayObject*>&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_ASString_DisplayObject

// @f4 0x14240d180  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_ASString_fl_text_TextField {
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

struct TypeInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value;

extern "C" {
    void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* self);
}

struct ValueUnion {
    union {
        long VInt;
        void* VObj;
    };
    uint64_t Extra;
};

class Value {
private:
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    ValueUnion value;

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

    CheckResult Convert2String(ASString& result) const;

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

struct ObjectTraits {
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
    virtual bool Coerce(const Value& src, Value& dst);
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
    uint8_t bPad[7];
    uint64_t qMid[37];
    ObjectTraits* pObjectTraits;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Impl {
    void CoerceInternal(VM& vm, const TypeInfo& ti, Value& dst, const Value& src);
}

template <class T>
class SPtr {
public:
    T* pObject;
    SPtr() : pObject(0) {}
};

class Class { uint64_t qF; };

namespace Instances {
namespace fl {
    class Object { uint64_t qF; };
}
namespace fl_display {
    class DisplayObject { uint64_t qF; };
}
namespace fl_utils {
    class ByteArray { uint64_t qF; };
}
namespace fl_text {
    class TextField { uint64_t qF; };
}
namespace fl_external {
    class ExtensionContext { uint64_t qF; };
}
namespace fl_vec {
    class Vector_object { uint64_t qF; };
}
namespace fl_geom {
    class Matrix { uint64_t qF; };
    class ColorTransform { uint64_t qF; };
}
namespace fl_net {
    class URLRequest { uint64_t qF; };
}
}

extern "C" {
    extern const TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;
}

template <class A1>
struct DefArgs1 {
    A1 a1;
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    ASString res;

    UnboxResult(VM& v, Value& r) : vm(v), result(r), res(&vm.GetStringManager().EmptyNode) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    A1 a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def);
};

// src: PC_PDB_2019 0x14240d180
template <class R, class A1>
UnboxArgV1<R, A1>::UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def)
    : UnboxResult<R>(v, r), a1(def.a1) {
    if (argc > 0) {
        Value tmp;
        Impl::CoerceInternal(v, Scaleform_GFx_AS3_fl_text_TextFieldTI, tmp, argv[0]);
        a1 = static_cast<A1>(tmp.value.VObj);
    }
}

template UnboxArgV1<ASString, Instances::fl_text::TextField*>::UnboxArgV1(
    VM&, Value&, unsigned int, const Value*, const DefArgs1<Instances::fl_text::TextField*>&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_ASString_fl_text_TextField

// @f4 0x14240d580  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObject_ulong {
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
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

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
namespace fl_display {
class DisplayObject;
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

// DisplayObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

// A DisplayObject argument: the value coerced to a DisplayObject.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, Instances::fl_display::DisplayObject*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, coerced, value);
    out = static_cast<Instances::fl_display::DisplayObject*>(coerced.GetObject());
}

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.Convert2UInt32(out);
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
template UnboxArgV2<Value, Instances::fl_display::DisplayObject*, unsigned long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_display::DisplayObject*, unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_DisplayObject_ulong

// @f4 0x14240d650  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_display_DisplayObject_double {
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
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Number  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2Number(double& result) const;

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
namespace fl_display {
class DisplayObject;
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

// DisplayObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

// A DisplayObject argument: the value coerced to a DisplayObject.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, Instances::fl_display::DisplayObject*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, coerced, value);
    out = static_cast<Instances::fl_display::DisplayObject*>(coerced.GetObject());
}

// A double argument: Value::Convert2Number.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, double& out)
{
    value.Convert2Number(out);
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
template UnboxArgV2<Value, Instances::fl_display::DisplayObject*, double>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_display::DisplayObject*, double>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_display_DisplayObject_double

// @f4 0x14240d720  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_display_DisplayObject_bool {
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
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Boolean  // src: modding community (Buffout 4 PDB)
    bool Convert2Boolean() const;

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
namespace fl_display {
class DisplayObject;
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

// DisplayObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_DisplayObjectTI;

// A DisplayObject argument: the value coerced to a DisplayObject.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, Instances::fl_display::DisplayObject*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_DisplayObjectTI, coerced, value);
    out = static_cast<Instances::fl_display::DisplayObject*>(coerced.GetObject());
}

// A bool argument: Value::Convert2Boolean.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, bool& out)
{
    out = value.Convert2Boolean();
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
template UnboxArgV2<Value, Instances::fl_display::DisplayObject*, bool>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_display::DisplayObject*, bool>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_display_DisplayObject_bool

// @f4 0x14240d800  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_InteractiveObject_ulong {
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
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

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
namespace fl_display {
class InteractiveObject;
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

// InteractiveObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;

// A InteractiveObject argument: the value coerced to a InteractiveObject.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, Instances::fl_display::InteractiveObject*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, coerced, value);
    out = static_cast<Instances::fl_display::InteractiveObject*>(coerced.GetObject());
}

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.Convert2UInt32(out);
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
template UnboxArgV2<Value, Instances::fl_display::InteractiveObject*, unsigned long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_display::InteractiveObject*, unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_InteractiveObject_ulong

// @f4 0x14240d8d0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_InteractiveObject_bool {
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
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Boolean  // src: modding community (Buffout 4 PDB)
    bool Convert2Boolean() const;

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
namespace fl_display {
class InteractiveObject;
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

// InteractiveObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_display_InteractiveObjectTI;

// A InteractiveObject argument: the value coerced to a InteractiveObject.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, Instances::fl_display::InteractiveObject*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_display_InteractiveObjectTI, coerced, value);
    out = static_cast<Instances::fl_display::InteractiveObject*>(coerced.GetObject());
}

// A bool argument: Value::Convert2Boolean.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, bool& out)
{
    out = value.Convert2Boolean();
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
template UnboxArgV2<Value, Instances::fl_display::InteractiveObject*, bool>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_display::InteractiveObject*, bool>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_InteractiveObject_bool

// @f4 0x14240dd80  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ulong {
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
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult Convert2UInt32(unsigned long& result) const;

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
class TextField;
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

// TextField's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;

// A TextField argument: the value coerced to a TextField.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, Instances::fl_text::TextField*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, coerced, value);
    out = static_cast<Instances::fl_text::TextField*>(coerced.GetObject());
}

// A unsigned long argument: Value::Convert2UInt32.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, unsigned long& out)
{
    value.Convert2UInt32(out);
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
template UnboxArgV2<Value, Instances::fl_text::TextField*, unsigned long>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_text::TextField*, unsigned long>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_ulong

// @f4 0x14240de50  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_bool {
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
            Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void ReleaseWeakRef();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void Scaleform_GFx_AS3_Value_ReleaseInternal();
    // Scaleform::GFx::AS3::Value::Convert2Boolean  // src: modding community (Buffout 4 PDB)
    bool Convert2Boolean() const;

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
class TextField;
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

// TextField's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo Scaleform_GFx_AS3_fl_text_TextFieldTI;

// A TextField argument: the value coerced to a TextField.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, Instances::fl_text::TextField*& out)
{
    Value coerced;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_text_TextFieldTI, coerced, value);
    out = static_cast<Instances::fl_text::TextField*>(coerced.GetObject());
}

// A bool argument: Value::Convert2Boolean.  src: modding community (Buffout 4 PDB)
inline void Unbox(VM& vm, Value& value, bool& out)
{
    out = value.Convert2Boolean();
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
template UnboxArgV2<Value, Instances::fl_text::TextField*, bool>::UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv, const DefArgs2<Instances::fl_text::TextField*, bool>& defaults);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_text_TextField_bool

// @f4 0x142412920  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeex.cpp:228
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_GetCompositionString {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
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
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            enum
            {
                Size_Mask = 0x7FFFFFFF
            };

            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            void Release()
            {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&RefCount)) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        String(const wchar_t* data);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        DataDesc* pData;
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        operator C*() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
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
        };

        class ASString
        {
        public:
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }

            ASStringNode* pNode;
        };

        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_IMEManager = 27
            };
        };

        class StateBag
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual State* GetStateAddRef(State::StateType state) const;
        };

        class IMEManagerBase : public State
        {
        public:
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
            virtual const wchar_t* GetCompositionString();
            virtual void vfb8();
            virtual void vfc0();
            virtual void vfc8();
            virtual void vfd0();
            virtual void vfd8();
            virtual void vfe0();
            virtual void vfe8();
            virtual void vff0();
            virtual void vff8();
            virtual void vf100();
            virtual String GetOSVersion();
        };

        // stand-in: the state bag sits at 0x10
        class MovieImpl
        {
        public:
            Ptr<IMEManagerBase> GetIMEManager() const { return *static_cast<IMEManagerBase*>(States.GetStateAddRef(State::State_IMEManager)); }

            void* unk00[2];
            StateBag States;
        };

        namespace AS3
        {
            class MovieRoot
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }

                void* unk00[2];
                MovieImpl* pMovieImpl;
            };

            class VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                void* unk00[90];
                MovieRoot* pMovieRoot;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    VM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    VM* pVM;
                };
            }

            class Class
            {
            public:
                VM& GetVM() const { return pTraits->GetVM(); }

                void* unk00[5];
                ClassTraits::Traits* pTraits;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    class IMEEx : public Class
                    {
                    public:
                        void GetCompositionString(ASString& result);
                        void GetOSVersion(ASString& result);
                    };

                    // src: PC_PDB_2019 0x142412920
                    void IMEEx::GetCompositionString(ASString& result)
                    {
                        MovieImpl* movie = GetVM().GetMovieRoot()->GetMovieImpl();
                        if (movie)
                        {
                            IMEManagerBase* pime = movie->GetIMEManager();
                            if (pime)
                            {
                                String compString(pime->GetCompositionString());
                                result.AssignNode(result.GetManager()->CreateStringNode(compString.ToCStr(), compString.GetSize()));
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_GetCompositionString

// @f4 0x142412b60  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_imeex.cpp:207
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_GetOSVersion {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class MemoryHeap
    {
    public:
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
        virtual void Free(void* p);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
    class String
    {
    public:
        struct DataDesc
        {
            enum
            {
                Size_Mask = 0x7FFFFFFF
            };

            UPInt GetSize() const { return Size & ((UPInt)0x7FFFFFFFFFFFFFFF); }
            void Release()
            {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&RefCount)) == 0)
                    Scaleform_Memory_pGlobalHeap->Free(this);
            }

            UPInt Size;
            int RefCount;
            char Data[1];
        };

        String(const wchar_t* data);
        ~String() { GetData()->Release(); }

        DataDesc* GetData() const { return (DataDesc*)((UPInt)pData & ~(UPInt)3); }
        const char* ToCStr() const { return GetData()->Data; }
        UPInt GetSize() const { return GetData()->GetSize(); }

        DataDesc* pData;
    };

    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr(C& robj) : pObject(&robj) {}
        ~Ptr()
        {
            if (pObject)
                pObject->Release();
        }
        operator C*() const { return pObject; }

        C* pObject;
    };

    namespace GFx
    {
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
        };

        class ASString
        {
        public:
            ASStringManager* GetManager() const { return pNode->pManager; }
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }

            ASStringNode* pNode;
        };

        class State : public RefCountVImpl
        {
        public:
            enum StateType
            {
                State_IMEManager = 27
            };
        };

        class StateBag
        {
        public:
            virtual void vf00();
            virtual void vf08();
            virtual void vf10();
            virtual State* GetStateAddRef(State::StateType state) const;
        };

        class IMEManagerBase : public State
        {
        public:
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
            virtual const wchar_t* GetCompositionString();
            virtual void vfb8();
            virtual void vfc0();
            virtual void vfc8();
            virtual void vfd0();
            virtual void vfd8();
            virtual void vfe0();
            virtual void vfe8();
            virtual void vff0();
            virtual void vff8();
            virtual void vf100();
            virtual String GetOSVersion();
        };

        // stand-in: the state bag sits at 0x10
        class MovieImpl
        {
        public:
            Ptr<IMEManagerBase> GetIMEManager() const { return *static_cast<IMEManagerBase*>(States.GetStateAddRef(State::State_IMEManager)); }

            void* unk00[2];
            StateBag States;
        };

        namespace AS3
        {
            class MovieRoot
            {
            public:
                MovieImpl* GetMovieImpl() const { return pMovieImpl; }

                void* unk00[2];
                MovieImpl* pMovieImpl;
            };

            class VM
            {
            public:
                MovieRoot* GetMovieRoot() const { return pMovieRoot; }

                void* unk00[90];
                MovieRoot* pMovieRoot;
            };

            namespace ClassTraits
            {
                class Traits
                {
                public:
                    VM& GetVM() const { return *pVM; }

                    void* unk00[16];
                    VM* pVM;
                };
            }

            class Class
            {
            public:
                VM& GetVM() const { return pTraits->GetVM(); }

                void* unk00[5];
                ClassTraits::Traits* pTraits;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    class IMEEx : public Class
                    {
                    public:
                        void GetCompositionString(ASString& result);
                        void GetOSVersion(ASString& result);
                    };

                    // src: PC_PDB_2019 0x142412b60
                    void IMEEx::GetOSVersion(ASString& result)
                    {
                        MovieImpl* movie = GetVM().GetMovieRoot()->GetMovieImpl();
                        if (movie)
                        {
                            IMEManagerBase* pime = movie->GetIMEManager();
                            if (pime)
                            {
                                String version = pime->GetOSVersion();
                                result.AssignNode(result.GetManager()->CreateStringNode(version.ToCStr(), version.GetSize()));
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_IMEEx_GetOSVersion

// @f4 0x142413290  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_mouseeventex.h:118
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_MakeInstance {
// src: PC_PDB_2019 0x142413290

// MouseEventEx instance vtable.
extern "C" const char Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_vftable[];

namespace Scaleform
{

template <class T>
class Pickable
{
    T* pV;
public:
    Pickable() : pV(0) { }
    explicit Pickable(T* p) : pV(p) { }
    Pickable(const Pickable& other) : pV(other.pV) { }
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

namespace Instances
{
namespace fl_gfx
{
class MouseEventEx;
}
}

namespace InstanceTraits
{

class Traits : public Scaleform::GFx::AS3::Traits
{
};

namespace fl_gfx
{
class MouseEventEx : public Traits
{
public:
    static Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx> MakeInstance(MouseEventEx& t);
};
}

}

namespace Instances
{

namespace fl_events
{

class MouseEvent
{
protected:
    const void* vfptr;   // 0x00
    void* unk08;         // 0x08
    void* unk10;         // 0x10
    void* unk18;         // 0x18
    void* unk20;         // 0x20
    void* unk28;         // 0x28
    void* unk30;         // 0x30
    void* unk38;         // 0x38
    void* unk40;         // 0x40
    void* unk48;         // 0x48
    void* unk50;         // 0x50
    void* unk58;         // 0x58
    void* unk60;         // 0x60
    void* unk68;         // 0x68
    void* unk70;         // 0x70
    void* unk78;         // 0x78
    void* unk80;         // 0x80

    explicit MouseEvent(Scaleform::GFx::AS3::InstanceTraits::Traits& t);
};

}

namespace fl_gfx
{

class MouseEventEx : public fl_events::MouseEvent
{
public:
    void* unk88;         // 0x88
    unsigned unk90;      // 0x90

    explicit MouseEventEx(Scaleform::GFx::AS3::InstanceTraits::Traits& t)
        : fl_events::MouseEvent(t)
    {
        vfptr = Scaleform_GFx_AS3_Instances_fl_gfx_MouseEventEx_vftable;
        unk88 = 0;
        unk90 = 0;
    }
};

}

}

}
}
}

Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx>
Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx::MakeInstance(Scaleform::GFx::AS3::InstanceTraits::fl_gfx::MouseEventEx& t)
{
    Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx* p =
        (Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx*)t.Alloc();
    if (p)
        new (p) Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx(t);
    return Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_gfx::MouseEventEx>(p);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_gfx_MouseEventEx_MakeInstance

// @f4 0x142414610  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_systemex.cpp:90
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_getCodeFileNames {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Gfx/AS3_Obj_Gfx_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x142414610
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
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
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void         __stdcall Free(void *p)                    { return Scaleform_Memory_pGlobalHeap->Free(p); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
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
public:
    static void Free(void *p)
    {
        if (p)
            Memory::Free(p);
    }
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
public:
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ArrayDataBase()
        : Data(0), Size(0), Policy() {}
    ~ArrayDataBase()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }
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
public:
    typedef typename ArrayData::ValueType       ValueType;
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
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
}
namespace Scaleform {
template<class C>
class FixedSizeHash
{
};
template<class C, class HashF>
class HashsetEntry
{
};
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
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         int SID = Stat_Default_Mem,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetDH : public HashSetBase<C, HashF, AltHashF, AllocatorDH<C, SID>, Entry>
{
};
template<class C, class HashF = FixedSizeHash<C>,
                  class AltHashF = HashF,
                  int SID = Stat_Default_Mem >
class HashSetUncachedLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, HashsetEntry<C, HashF> >
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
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
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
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
template <typename T>
class Pickable
{
public:
    T* GetPtr() const { return pV; }
private:
    T* pV;
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline operator C* () const            { return pObject; }
};
}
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
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    AddRef()
    {
        RefCount++;
    }
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNodeHolder(ASStringNode* pnode = 0): pNode(pnode) {}
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode *pnode)
    : ASStringNodeHolder(pnode)
    {
    }
};
class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode *pnode)
    : ASConstString(pnode)
    {
        pNode->AddRef();
    }
    ~ASString()
    {
        pNode->Release();
    }
};
class ASStringManager : public RefCountBase<ASStringManager, StatMV_ASString_Mem>
{
public:
    ASString   CreateString(const char *pstr)
    {
        return ASString(CreateStringNode(pstr));
    }
    ASStringNode*  CreateStringNode(const char* pstr);
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder  Builtins[Builtin_Count];
    ASStringManager*    pStringManager;
public:
    ASString        CreateString(const char *pstr) const            { return pStringManager->CreateString(pstr); }
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
class VMAppDomain;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
    typedef SPtr<T> SelfType;
public:
    ~SPtr()
    {
        Release();
    }
public:
    SPtr(Pickable<ObjType> v)
        : pObject(v.GetPtr())
    {
    }
public:
    SelfType& operator =(const SelfType& other)
    {
        return Set(other);
    }
public:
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
public:
    ObjType* operator->() const
    {
        return pObject;
    }
    operator ObjType*() const
    {
        return pObject;
    }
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
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
namespace Abc
{
    class MbiInd
    {
    };
}
}}}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
};
}}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform { namespace Render {
    template <typename T>
    class Matrix3x4Data
    {
    };
    template <typename T>
    class Matrix3x4 : public Matrix3x4Data<T>
    {
    };
    typedef Matrix3x4<float> Matrix3F;
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
struct ThunkInfo
{
};
class Value
{
public:
    typedef Double Number;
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
        kVTableIndClosure,
    };
public:
    Value(const ASString& v);
    ~Value()
    {
        Release();
    }
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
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
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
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
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return VNumber; }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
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
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    void Increment() const
    {
        ++RefCount;
    }
    unsigned Decrement() const
    {
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void SetState(States c) const
    {
        RefCount = (RefCount & ~(Mask_State << Shift_State)) |
                   (((UInt32)c & Mask_State) << Shift_State);
    }
    void ReleaseInternal() const;
private:
    void AddRef() const
    {
        Increment();
        SetState(State_InUse);
        RefCount &= ~Flag_ToBeFinalized;
    }
private:
    void Release() const;
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
class File : public NewOverrideBase<StatMV_VM_AbcFile_Mem>, public RefCountImpl
{
public:
    const String& GetSource() const
    {
        return Source;
    }
    const String& GetName() const
    {
        return GetSource();
    }
private:
    UInt32          DataSize;
    String          Source;
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Array;
}}
class NamespaceSet : public GASRefCountBase
{
};
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_ByteArray,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_int,
    Traits_Vector_uint,
    Traits_Vector_double,
    Traits_Vector_String,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
class Class : public Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
namespace ClassTraits
{
    class Traits : public AS3::Traits
    {
    };
}
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
namespace ClassTraits { namespace fl
{
    class Object : public Traits
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Classes { namespace fl_gfx
{
    class SystemEx : public Class
    {
    public:
        void getCodeFileNames(SPtr<Instances::fl::Array>& result);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
template<class C, int SID = Stat_Default_Mem>
class AbcMultinameHash
{
};
class VMFile : public GASRefCountBase
{
private:
    typedef HashLH<Abc::MbiInd, SPtr<InstanceTraits::Traits>, FixedSizeHash<Abc::MbiInd>, StatMV_VM_VMAbcFile_Mem> TActivationTraitsCache;
    typedef HashSetUncachedLH<Ptr<ASStringNode>, ASStringNodePtrHashFunc, ASStringNodePtrHashFunc, StatMV_VM_VMAbcFile_Mem> TASStringNodeSet;
    VM& VMRef;
    SPtr<VMAppDomain> AppDomain;
    AbcMultinameHash<SPtr<Instances::fl::Namespace>, StatMV_VM_VMAbcFile_Mem> IntNamespaces;
    ArrayLH<SPtr<NamespaceSet>, StatMV_VM_VMAbcFile_Mem> IntNamespaceSets;
    ArrayLH<SPtr<ASStringNode>, StatMV_VM_VMAbcFile_Mem> IntStrings;
    TActivationTraitsCache ActivationTraitsCache;
    ArrayLH<SPtr<ClassTraits::Traits>, StatMV_VM_VMAbcFile_Mem> LoadedClasses;
    TASStringNodeSet ASStringNodeSet;
};
class VMAbcFile : public VMFile
{
public:
    const Abc::File&            GetAbcFile() const    { return *File; }
private:
    Ptr<Abc::File>  File;
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    Pickable<Instances::fl::Array>              MakeArray() const;
public:
    StringManager& GetStringManager() const
    {
        return StringManagerRef;
    }
public:
    UPInt GetAllLoadedAbcFiles(Scaleform::Array<SPtr<VMAbcFile> >* destArray) const;
private:
    bool                Initialized;
    AS3::StringManager& StringManagerRef;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Impl
{
class SparseArray
{
public:
    void PushBack(const Value& v);
};
}
namespace Instances { namespace fl
{
    class Array : public Instances::fl::Object
    {
    public:
        inline void PushBack(const Value& v) { SA.PushBack(v); }
    private:
        Impl::SparseArray SA;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Classes { namespace fl_gfx
{
    void SystemEx::getCodeFileNames(SPtr<Instances::fl::Array>& result)
    {
        (result);
        Scaleform::Array<SPtr<VMAbcFile> > srcArr;
        UPInt n = GetVM().GetAllLoadedAbcFiles(&srcArr);
        SPtr<Instances::fl::Array> destArr = GetVM().MakeArray();
        for (UPInt i = 0; i < n; ++i)
        {
            const Scaleform::String& name = srcArr[i]->GetAbcFile().GetName();
            Value v(GetVM().GetStringManager().CreateString(name.ToCStr()));
            destArr->PushBack(v);
        }
        result = destArr;
    }
}}
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_SystemEx_getCodeFileNames

// @f4 0x142414980  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:315
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getFocus {
namespace Scaleform
{

class MemoryHeap
{
public:
    virtual void vfn00();
    virtual void vfn08();
    virtual void vfn10();
    virtual void vfn18();
    virtual void vfn20();
    virtual void vfn28();
    virtual void vfn30();
    virtual void vfn38();
    virtual void vfn40();
    virtual void vfn48();
    virtual void vfn50();
    virtual void vfn58();
    virtual void Free(void* ptr);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();

    void AddRef() const { ++RefCount; }
    bool AddRef_NotZero() const
    {
        if (RefCount == 0)
            return false;
        ++RefCount;
        return true;
    }
    void Release() const;

    mutable uint32_t RefCount;
};

class WeakPtrProxy
{
public:
    bool IsAlive() const { return pObject != 0; }
    void* GetObject() const { return pObject; }

    void Release()
    {
        if (--RefCount == 0)
            Scaleform_Memory_pGlobalHeap->Free(this);
    }

    int32_t RefCount;
    void* pObject;
};

template <class T>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(T* p) : pObject(p)
    {
        if (pObject)
            pObject->AddRef();
    }
    Ptr(const Ptr<T>& src) : pObject(src.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

template <class T>
class WeakPtr
{
public:
    Ptr<T> GetPtr() const
    {
        Ptr<T> res;
        if (pProxy) {
            if (pProxy->IsAlive()) {
                T* p = static_cast<T*>(pProxy->GetObject());
                if (p->AddRef_NotZero())
                    res.pObject = p;
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return res;
    }

    mutable WeakPtrProxy* pProxy;
};

namespace GFx
{

namespace AS3
{

template <int Stat>
class RefCountBaseGC
{
public:
    virtual ~RefCountBaseGC();

    void Release() const
    {
        if ((RefCount & 0x3FFFFFu) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }

    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;
};

template <class T>
class SPtr
{
public:
    typedef SPtr<T> SelfType;

    SelfType& SetPtr(T* p);

    SelfType& operator=(T* p)
    {
        if (p)
            return SetPtr(p);
        if (pObject) {
            if ((reinterpret_cast<uintptr_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
            pObject = 0;
        }
        return *this;
    }

    T* pObject;
};

class Traits : public RefCountBaseGC<328>
{
public:
    int GetTraitsType() const { return TraitsType; }

    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    void* f68;
    void* f70;
    int TraitsType;
    void* pVM;
};

class Object : public RefCountBaseGC<328>
{
public:
    Traits& GetTraits() const { return *pTraits; }

    Traits* pTraits;
    void* pDynAttrs;
    void* pExtra;
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};
}

namespace fl_display
{
class DisplayObject : public fl::Object
{
};

class InteractiveObject : public DisplayObject
{
};
}
}

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmDisplayObjBase* GetAvmObjImpl();
};

class AvmDisplayObjPrefix
{
public:
    virtual ~AvmDisplayObjPrefix();

    Instances::fl_display::DisplayObject* pAS3RawPtr;
    Instances::fl_display::DisplayObject* pAS3Ptr;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
};

class AvmDisplayObj : public AvmDisplayObjPrefix, public AvmDisplayObjBase
{
public:
    Instances::fl_display::DisplayObject* GetAS3Obj() const
    {
        Instances::fl_display::DisplayObject* p = pAS3Ptr ? pAS3Ptr : pAS3RawPtr;
        if ((reinterpret_cast<uintptr_t>(p) & 1) != 0)
            p = reinterpret_cast<Instances::fl_display::DisplayObject*>(reinterpret_cast<uintptr_t>(p) - 1);
        return p;
    }
};

}

class InteractiveObject : public RefCountNTSImpl
{
public:
    AS3::AvmDisplayObj* GetAvmObj()
    {
        AS3::AvmDisplayObjBase* base = reinterpret_cast<AS3::AvmDisplayObjBase*>(
            reinterpret_cast<uint32_t*>(this) + AvmObjOffset);
        return static_cast<AS3::AvmDisplayObj*>(base->GetAvmObjImpl());
    }

    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    uint32_t f68;
    uint8_t f6C;
    uint8_t AvmObjOffset;
};

struct Block64
{
    uint64_t q0, q1, q2, q3, q4, q5, q6, q7;
};

struct Block512
{
    Block64 b0, b1, b2, b3, b4, b5, b6, b7;
};

struct FocusGroupDescr
{
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint64_t f30;
    WeakPtr<InteractiveObject> LastFocused;
    uint64_t f40;
    uint64_t f48;
    uint64_t f50;
    uint64_t f58;
};

class MovieImpl
{
public:
    Ptr<InteractiveObject> GetFocusedCharacter(unsigned long controllerIdx) const
    {
        uint8_t groupIdx = FocusGroupIndexes[controllerIdx];
        return FocusGroups[groupIdx].LastFocused.GetPtr();
    }

    // 0x2940 = 10560 = 20 * 512 (10240) + 5 * 64 (320)
    Block512 p00, p01, p02, p03, p04, p05, p06, p07, p08, p09;
    Block512 p10, p11, p12, p13, p14, p15, p16, p17, p18, p19;
    Block64 q0, q1, q2, q3, q4;
    FocusGroupDescr FocusGroups[16];
    uint64_t s0, s1;
    uint32_t s2;
    uint8_t FocusGroupIndexes[16];
};

namespace AS3
{

class MovieRoot
{
public:
    void* f00;
    void* f08;
    MovieImpl* pMovieImpl;
};

class VM
{
public:
    // 0x2d0 = 720 = 1 * 512 + 3 * 64 (192) + 2 * 8 (16)
    Block512 v0;
    Block64 v1, v2, v3;
    uint64_t v4, v5;
    MovieRoot* pMovieRoot;
};

class Class : public Object
{
public:
    VM& GetVM() const { return *reinterpret_cast<VM*>(pTraits->pVM); }

    void* pClassData0;
    void* pClassData1;
};

namespace Classes
{
namespace fl_gfx
{

class FocusManager : public Class
{
public:
    void getFocus(
        SPtr<Instances::fl_display::InteractiveObject>& result,
        unsigned long controllerIdx);
};

}
}
}
}
}

// src: PC_PDB_2019 0x142414980
void Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager::getFocus(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>& result,
    unsigned long controllerIdx)
{
    MovieImpl* movieImpl = GetVM().pMovieRoot->pMovieImpl;
    Ptr<GFx::InteractiveObject> focused(movieImpl->GetFocusedCharacter(controllerIdx).GetPtr());
    if (focused) {
        AvmDisplayObj* avmObj = focused->GetAvmObj();
        Instances::fl_display::DisplayObject* as3Obj = avmObj->GetAS3Obj();
        if (as3Obj &&
            (as3Obj->GetTraits().GetTraitsType() == 0x12 ||
             as3Obj->GetTraits().GetTraitsType() >= 0x18)) {
            result.SetPtr(static_cast<Instances::fl_display::InteractiveObject*>(as3Obj));
        } else {
            result = 0;
        }
    } else {
        result = 0;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_getFocus

// @f4 0x142414de0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:522
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getInactiveSelectionTextColor {
namespace Scaleform {
namespace GFx {
	class ASStringNode {
	public:
		char pad00[0x18];
		int RefCount;          // 0x18
		void ReleaseNode();
		void Release() { if (--RefCount == 0) ReleaseNode(); }
	};

	class ASString {
	public:
		ASString(const ASString&);
		~ASString() { pNode->Release(); }
		ASStringNode* pNode;
	};

	class EditorKit {
	public:
		char pad00[0x9c];
		unsigned long InactiveSelectionTextColor;   // 0x9c (name guessed)
	};

namespace AS3 {
	class VM {
	public:
		enum ErrorID { eNullArgumentError = 1507 };

		class Error {
		public:
			Error(ErrorID id, VM& vm);
			int ID;
			ASString Message;
		};

		char pad000[0x3c0];
		bool bTextFieldExEnabled;   // 0x3c0 (name guessed)
	};

	struct Traits {
		char pad00[0x80];
		VM* pVM;                    // 0x80
	};

	class Class {
	public:
		char pad00[0x28];
		Traits* pTraits;  // 0x28
		char pad30[0x20];

		VM& GetVM() const { return *pTraits->pVM; }
	};

	struct TextFieldInfo2 { char pad[0xd8]; EditorKit* pEditorKit; };
	struct TextFieldInfo1 { char pad[0xe0]; TextFieldInfo2* pTextField; };

namespace Instances {
namespace fl_text {
	class TextField {
	public:
		char pad00[0x60];
		TextFieldInfo1* pDispObj;  // 0x60
	};
}
}

namespace Classes {
namespace fl_gfx {
	class TextFieldEx : public Class {
	public:
		const char* VALIGN_NONE;
		const char* VALIGN_TOP;
		const char* VALIGN_CENTER;
		const char* VALIGN_BOTTOM;
		const char* TEXTAUTOSZ_NONE;
		const char* TEXTAUTOSZ_SHRINK;
		const char* TEXTAUTOSZ_FIT;
		const char* VAUTOSIZE_NONE;
		const char* VAUTOSIZE_TOP;
		const char* VAUTOSIZE_CENTER;
		const char* VAUTOSIZE_BOTTOM;

		void getInactiveSelectionTextColor(unsigned long& result, Instances::fl_text::TextField* textField);
	};
}
}
}
}
}

void Scaleform_GFx_AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& err); // VM::ThrowError

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Classes {
namespace fl_gfx {
	// src: PC_PDB_2019 0x142414de0
	void TextFieldEx::getInactiveSelectionTextColor(unsigned long& result, Instances::fl_text::TextField* textField)
	{
		if (!textField) {
			VM& vm = GetVM();
			Scaleform_GFx_AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eNullArgumentError, vm));
			return;
		}
		if (GetVM().bTextFieldExEnabled) {
			EditorKit* pEditorKit = textField->pDispObj->pTextField->pEditorKit;
			if (pEditorKit)
				result = pEditorKit->InactiveSelectionTextColor;
		}
	}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getInactiveSelectionTextColor

// @f4 0x1424152d0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:222
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getTextAutoSize {
namespace Scaleform {
namespace GFx {
	class ASStringNode {
	public:
		char pad00[0x18];
		int RefCount;          // 0x18
		void ReleaseNode();
		void Release() { if (--RefCount == 0) ReleaseNode(); }
	};

	class ASString {
	public:
		ASString(const ASString&);
		~ASString() { pNode->Release(); }
		void operator=(const char* src);
		ASStringNode* pNode;
	};

namespace AS3 {
	class VM {
	public:
		enum ErrorID { eNullArgumentError = 1507 };

		class Error {
		public:
			Error(ErrorID id, VM& vm);
			int ID;
			ASString Message;
		};
	};

	struct Traits {
		char pad00[0x80];
		VM* pVM;                    // 0x80
	};

	class Class {
	public:
		char pad00[0x28];
		Traits* pTraits;  // 0x28
		char pad30[0x20];

		VM& GetVM() const { return *pTraits->pVM; }
	};

	struct TextFormatInfo { char pad[0x149]; unsigned char flags; };
	struct TextFieldInfo1 { char pad[0xe0]; TextFormatInfo* pInfo; };

namespace Instances {
namespace fl_text {
	class TextField {
	public:
		char pad00[0x60];
		TextFieldInfo1* pDispObj;  // 0x60
	};
}
}

namespace Classes {
namespace fl_gfx {
	class TextFieldEx : public Class {
	public:
		const char* VALIGN_NONE;
		const char* VALIGN_TOP;
		const char* VALIGN_CENTER;
		const char* VALIGN_BOTTOM;
		const char* TEXTAUTOSZ_NONE;
		const char* TEXTAUTOSZ_SHRINK;
		const char* TEXTAUTOSZ_FIT;
		const char* VAUTOSIZE_NONE;
		const char* VAUTOSIZE_TOP;
		const char* VAUTOSIZE_CENTER;
		const char* VAUTOSIZE_BOTTOM;

		void getTextAutoSize(ASString& result, Instances::fl_text::TextField* textField);
	};
}
}
}
}
}

void Scaleform_GFx_AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& err); // VM::ThrowError

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Classes {
namespace fl_gfx {
	// src: PC_PDB_2019 0x1424152d0
	void TextFieldEx::getTextAutoSize(ASString& result, Instances::fl_text::TextField* textField)
	{
		if (!textField) {
			VM& vm = GetVM();
			Scaleform_GFx_AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eNullArgumentError, vm));
			return;
		}
		switch ((textField->pDispObj->pInfo->flags >> 4) & 3) {
		case 1:
			result = "shrink";
			break;
		case 2:
			result = "fit";
			break;
		default:
			result = "none";
			break;
		}
	}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_getTextAutoSize

// @f4 0x142415d50  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_focusmanager.cpp:300
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_setFocus {
namespace Scaleform {

class MemoryHeap {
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
    virtual void Free(void* block);
};

} // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountNTSImpl {
public:
    void* vftable;
    mutable int32_t RefCount;

    void AddRef() const {
        ++RefCount;
    }

    void Release() const;
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}
    Ptr(T* p) {
        if (p) {
            p->AddRef();
        }
        pObject = p;
    }
    ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }

    Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }

    operator T*() const { return pObject; }
};

struct WeakPtrProxy {
    int32_t RefCount;
    int32_t Pad04;
    RefCountNTSImpl* pObject;

    void Release() {
        if (--RefCount == 0) {
            Scaleform_Memory_pGlobalHeap->Free(this);
        }
    }
};

template <class T>
class WeakPtr {
public:
    mutable WeakPtrProxy* pProxy;

    T* GetObjectAddRef() const {
        T* pobj = 0;
        if (pProxy) {
            if (pProxy->pObject) {
                pobj = static_cast<T*>(pProxy->pObject);
                int32_t count = pobj->RefCount;
                if (count == 0) {
                    pobj = 0;
                } else {
                    pobj->RefCount = count + 1;
                }
            } else {
                pProxy->Release();
                pProxy = 0;
            }
        }
        return pobj;
    }

    Ptr<T> GetPtr() const {
        T* pobj = GetObjectAddRef();
        Ptr<T> res(pobj);
        if (pobj) {
            pobj->Release();
        }
        return res;
    }
};

namespace GFx {

class InteractiveObject : public RefCountNTSImpl {
};

enum FocusMovedType {
    GFx_FocusMovedByAS = 3
};

struct FocusGroupDescr {
    WeakPtr<InteractiveObject> LastFocused;
    uint64_t f08, f10, f18, f20, f28, f30, f38, f40, f48, f50, f58;
};

class MovieImpl {
public:
    uint8_t headerData[0x2978];
    FocusGroupDescr FocusGroups[15];
    uint8_t postGroupData[0x3c];
    uint8_t FocusGroupsMap[256];

    Ptr<InteractiveObject> GetFocusedCharacter(unsigned int controllerIdx) {
        return FocusGroups[FocusGroupsMap[controllerIdx]].LastFocused.GetPtr();
    }

    void SetKeyboardFocusTo(InteractiveObject* pcharacter, unsigned int controllerIdx, FocusMovedType fmt);
};

namespace AS3 {

class Value;

class MovieRoot {
public:
    uint64_t f00;
    uint64_t f08;
    MovieImpl* pMovieImpl;
};

class ASVM {
public:
    uint8_t vmState[0x2d0];
    MovieRoot* pMovieRoot;

    MovieImpl* GetMovieImpl() const {
        return pMovieRoot->pMovieImpl;
    }
};

class Traits {
public:
    uint8_t traitsState[0x80];
    ASVM* pVM;
};

class Class {
public:
    uint64_t f00, f08, f10, f18, f20;
    Traits* pTraits;

    ASVM& GetVM() const {
        return *pTraits->pVM;
    }
};

namespace Instances {
namespace fl_display {

class InteractiveObject {
public:
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38, f40, f48, f50, f58;
    GFx::InteractiveObject* pDispObj;
};

} // namespace fl_display
} // namespace Instances

namespace Classes {
namespace fl_gfx {

class FocusManager : public Class {
public:
    void setFocus(const Value& result, Instances::fl_display::InteractiveObject* obj, unsigned long controllerIdx);
};

// src: PC_PDB_2019 0x142415d50
void FocusManager::setFocus(const Value&, Instances::fl_display::InteractiveObject* obj, unsigned long controllerIdx)
{
    ASVM& vm = GetVM();
    Ptr<GFx::InteractiveObject> pnewFocus;
    if (obj) {
        pnewFocus = obj->pDispObj;
    }
    Ptr<GFx::InteractiveObject> poldFocus = vm.GetMovieImpl()->GetFocusedCharacter(controllerIdx);
    if (poldFocus != pnewFocus) {
        vm.GetMovieImpl()->SetKeyboardFocusTo(pnewFocus, controllerIdx, GFx::GFx_FocusMovedByAS);
    }
}

} // namespace fl_gfx
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_FocusManager_setFocus

// @f4 0x142416070  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:256
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setImageSubstitutions {
// Scaleform GFx ActionScript 3: TextFieldEx.setImageSubstitutions(textField, substInfo).

namespace Scaleform {

class MemoryHeap
{
public:
    virtual void CreateArena(size_t arena, void* systemAllocator);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* description);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t limit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const void* info);
    virtual void* AllocAligned(size_t size, size_t alignment, const void* info);
    virtual void* Realloc(void* oldPointer, size_t newSize);
    virtual void* AllocAutoHeap(const void* pointer, size_t size, const void* info);
    virtual void Free(void* pointer);
};

}  // namespace Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {
namespace Text {

class DocView
{
public:
    // Replaces character sequences of the text with images.
    struct ImageSubstitutor
    {
        struct Element;

        // The element array (ArrayLH<Element>).
        struct ElementArray
        {
            ~ElementArray();

            Element* data;
            size_t size;
            size_t capacity;
        };

        void operator delete(void* pointer) { Scaleform_Memory_pGlobalHeap->Free(pointer); }

        ElementArray elements;
    };

    void SetCompleteReformatRequired() { reformatFlags |= 2; }

    void* vtable;
    void* documentFields[5];
    ImageSubstitutor* imageSubstitutor;
    uint8_t layoutFields[0x113];
    uint8_t reformatFlags;
};

}  // namespace Text
}  // namespace Render
}  // namespace Scaleform

void Scaleform_ArrayDataBase_dtor_DocView(Scaleform::Render::Text::DocView::ImageSubstitutor::ElementArray* elements);

inline Scaleform::Render::Text::DocView::ImageSubstitutor::ElementArray::~ElementArray()
{
    Scaleform_ArrayDataBase_dtor_DocView(this);
}

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--refCount == 0)
            ReleaseNode();
    }

    const char* data;
    void* manager;
    ASStringNode* nextAlloc;
    uint32_t refCount;
    uint32_t hashFlags;
    size_t size;
};

class ASString
{
public:
    ~ASString() { node->Release(); }
    const char* ToCStr() const { return node->data; }

    ASStringNode* node;
};

class DisplayObjectBase;

template <class T>
class LogBase
{
public:
    void LogScriptWarning(const char* format, ...) const;

    void* vtable;
};

namespace AS3 {

class AvmTextFieldBase
{
public:
    virtual ~AvmTextFieldBase();
};

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
};

}  // namespace AS3

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();

    int32_t refCount;
    void* heap;
};

class DisplayObject : public RefCountNTSImpl, public LogBase<DisplayObjectBase>
{
public:
    ASString GetName() const;
};

class TextField : public DisplayObject
{
public:
    void ClearIdImageDescAssoc();
    void SetDirtyFlag();

    AS3::AvmDisplayObjBase* GetAvmObjImpl() const
    {
        return reinterpret_cast<AS3::AvmDisplayObjBase*>(
            reinterpret_cast<uint8_t*>(const_cast<TextField*>(this)) + static_cast<size_t>(avmObjOffset) * 4);
    }
    AS3::AvmTextFieldBase* GetAvmTextField() const { return GetAvmObjImpl()->ToAvmTextFieldBase(); }


    void* displayFields[9];
    uint8_t depthFields[5];
    uint8_t avmObjOffset;
    uint8_t flagFields[0x72];
    Render::Text::DocView* document;
};

namespace AS3 {

class VM;

namespace ClassTraits {
class Traits;
}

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
        kMethodInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction
    };

    KindType GetKind() const { return static_cast<KindType>(flags & 0x1f); }
    bool IsUndefined() const { return GetKind() == kUndefined; }
    bool IsObject() const { const KindType kind = GetKind(); return kind >= kObject && kind <= kThunkFunction; }
    bool IsString() const { return GetKind() == kString; }
    bool IsNull() const { return (IsObject() || IsString()) && object == 0; }
    bool IsNullOrUndefined() const { return IsNull() || IsUndefined(); }

    uint32_t flags;
    void* bonus;
    void* object;
};

namespace Impl {
class SparseArray
{
public:
    size_t GetSize() const { return length; }
    const Value& At(size_t index) const;

    size_t length;
};
}  // namespace Impl

namespace Instances {
namespace fl {
class Array
{
public:
    size_t GetSize() const { return elements.GetSize(); }
    const Value& At(size_t index) const { return elements.At(index); }

    void* objectFields[8];
    Impl::SparseArray elements;
};
}  // namespace fl

namespace fl_text {
class TextField
{
public:
    GFx::TextField* GetTextField() const { return displayObject; }

    void* objectFields[12];
    GFx::TextField* displayObject;
};
}  // namespace fl_text
}  // namespace Instances

class VM
{
public:
    enum ErrorID
    {
        eNullArgumentError = 1507
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID id;
        ASString message;
    };

    bool IsOfType(const Value& value, const ClassTraits::Traits& traits) const;
    const ClassTraits::Traits& GetClassTraitsArray() const { return *arrayTraits; }

    void* runtimeFields[67];
    ClassTraits::Traits* arrayTraits;
};

class AvmInteractiveObj : public AvmDisplayObjBase
{
public:
    void* displayFields[6];
};

class AvmTextField : public AvmInteractiveObj, public AvmTextFieldBase
{
public:
    void ProceedImageSubstitution(VM& vm, int index, const Value& substitution);
};

namespace ClassTraits {
class Traits
{
public:
    void* traitsFields[16];
    VM* vm;
};
}  // namespace ClassTraits

namespace Classes {
namespace fl_gfx {

class TextFieldEx
{
public:
    VM& GetVM() const { return *traits->vm; }

    void setImageSubstitutions(const Value& result, Instances::fl_text::TextField* textField, const Value& substInfo);

    void* objectFields[5];
    ClassTraits::Traits* traits;
};

}  // namespace fl_gfx
}  // namespace Classes
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

void Scaleform_GFx_AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM& vm, const Scaleform::GFx::AS3::VM::Error& error);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Classes {
namespace fl_gfx {

// src: RTTI (decorated name in the symbol map) 0x142416070
void TextFieldEx::setImageSubstitutions(const Value& result, Instances::fl_text::TextField* textField,
                                        const Value& substInfo)
{
    if (!textField)
    {
        Scaleform_GFx_AS3_VM_ThrowArgumentError(GetVM(), VM::Error(VM::eNullArgumentError, GetVM()));
        return;
    }

    GFx::TextField* display = textField->GetTextField();
    VM& vm = GetVM();
    if (substInfo.IsNullOrUndefined())
    {
        display->ClearIdImageDescAssoc();
        Render::Text::DocView* view = display->document;
        delete view->imageSubstitutor;
        view->imageSubstitutor = 0;
        display->document->SetCompleteReformatRequired();
        display->SetDirtyFlag();
        return;
    }

    if (substInfo.IsObject())
    {
        const Instances::fl::Array* substitutions = static_cast<const Instances::fl::Array*>(substInfo.object);
        if (vm.IsOfType(substInfo, vm.GetClassTraitsArray()))
        {
            for (size_t index = 0, count = substitutions->GetSize(); index < count; ++index)
            {
                const Value& element = substitutions->At(index);
                if (element.IsObject())
                {
                    AvmTextField* avmTextField = static_cast<AvmTextField*>(display->GetAvmTextField());
                    avmTextField->ProceedImageSubstitution(vm, static_cast<int>(index), element);
                }
            }
        }
        else if (substInfo.IsObject())
        {
            AvmTextField* avmTextField = static_cast<AvmTextField*>(display->GetAvmTextField());
            avmTextField->ProceedImageSubstitution(vm, 0, substInfo);
        }
    }
    else
    {
        display->LogScriptWarning(
            "%s.setImageSubstitutions() failed: parameter should be either 'null', object or array",
            display->GetName().ToCStr());
    }
}

}  // namespace fl_gfx
}  // namespace Classes
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setImageSubstitutions

// @f4 0x142416320  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:503
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setInactiveSelectionTextColor {
// src: PC_PDB_2019 0x142416320
// TextFieldEx.setInactiveSelectionTextColor: throws a null-argument error without a text field; with the VM's
// extensions on, sets the colour of an unfocused selection's text on the field's editor.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    char pad00[0x18];
    int RefCount;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace Text
{
class EditorKit
{
public:
    void SetInactiveSelectTextColor(unsigned long color)
    {
        InactiveSelectionTextColor = color;
        InvalidateSelectionColors();
    }

protected:
    void InvalidateSelectionColors();

public:
    char pad00[0x9c];
    unsigned long InactiveSelectionTextColor;
};

class DocView
{
public:
    EditorKit* GetEditorKit() const { return pEditorKit; }

    char pad00[0xd8];
    EditorKit* pEditorKit;
};
}

class TextField
{
public:
    Text::EditorKit* GetEditorKit() const { return pDocument->GetEditorKit(); }

    char pad00[0xe0];
    Text::DocView* pDocument;
};

namespace AS3
{
class VM
{
public:
    enum ErrorID
    {
        eNullArgumentError = 1507
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };


    char pad00[0x3c0];
    bool ExtensionsEnabled;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    char pad00[0x80];
    VM* pVM;
};

class Value;

class Class
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    char pad00[0x28];
    Traits* pTraits;
};

namespace Instances
{
namespace fl_text
{
class TextField
{
public:
    GFx::TextField* GetTextField() const { return pDispObj; }

    char pad00[0x60];
    GFx::TextField* pDispObj;
};
}
}

void Scaleform_GFx_AS3_VM_ThrowArgumentError(VM* apVM, const VM::Error& arError);  // VM::ThrowError

namespace Classes
{
namespace fl_gfx
{
class TextFieldEx : public Class
{
public:
    void setInactiveSelectionTextColor(const Value& result, Instances::fl_text::TextField* textField,
                                       unsigned long selColor);
};

void TextFieldEx::setInactiveSelectionTextColor(const Value& result, Instances::fl_text::TextField* textField,
                                                unsigned long selColor)
{
    if (!textField)
    {
        VM& vm = GetVM();
        Scaleform_GFx_AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    if (!GetVM().ExtensionsEnabled)
        return;
    GFx::TextField* ptf = textField->GetTextField();
    Text::EditorKit* peditor = ptf->GetEditorKit();
    if (peditor)
        peditor->SetInactiveSelectTextColor(selColor);
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setInactiveSelectionTextColor

// @f4 0x1424165e0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:193
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setTextAutoSize {
// src: PC_PDB_2019 0x1424165e0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (SFstrcmp)
    inline int SFstrcmp(const char* dest, const char* src)
    {
        return strcmp(dest, src);
    }

    // src: PDB 1.10.155 (member, operator->, GetPtr)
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
            // src: PDB 1.10.155 (members, ViewTextAutoSize, SetTextAutoSize, SetReformatReq)
            class DocView
            {
            public:
                enum ViewTextAutoSize
                {
                    TAS_None = 0,
                    TAS_Shrink = 1,
                    TAS_Fit = 2
                };

                // bit 0 of RTFlags asks for a reformat
                void SetReformatReq() { RTFlags |= 0x1; }

                // the auto-size mode sits in bits 4 and 5 of AlignProps
                void SetTextAutoSize(ViewTextAutoSize tas)
                {
                    AlignProps = (unsigned char)((AlignProps & ~(0x3 << 4)) | ((tas & 0x3) << 4));
                    SetReformatReq();
                }

                uint8_t unknown000[0x149];
                unsigned char AlignProps;
                unsigned char FlagsEx;
                unsigned char RTFlags;
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members)
        struct ASStringNode
        {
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

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, GetBuffer)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            const char* GetBuffer() const { return pNode->pData; }
        };

        // src: PDB 1.10.155 (base, destructor, operator==)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }

            bool operator==(const char* str) const { return SFstrcmp(GetBuffer(), str) == 0; }
        };

        // src: PDB 1.10.155 (layout)
        class DisplayObject
        {
        public:
            uint8_t unknown000[0x90];
        };

        // src: PDB 1.10.155 (base, layout)
        class InteractiveObject : public DisplayObject
        {
        public:
            uint8_t unknown090[0x48];
        };

        // src: PDB 1.10.155 (base, member, SetTextAutoSize, SetDirtyFlag)
        class TextField : public InteractiveObject
        {
        public:
            void SetTextAutoSize(Render::Text::DocView::ViewTextAutoSize va) { pDocument->SetTextAutoSize(va); }
            void SetDirtyFlag();

            uint8_t unknown0d8[0x8];
            Ptr<Render::Text::DocView> pDocument;
        };

        namespace AS3
        {
            class Value;

            // src: PDB 1.10.155 (ErrorID value, Error with its members and constructor, ThrowArgumentError)
            class VM
            {
            public:
                enum ErrorID
                {
                    eNullArgumentError = 0x5e3
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void Scaleform_GFx_AS3_VM_ThrowArgumentError(const Error& error);   // VM::ThrowArgumentError (src: PDB 1.10.155)
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, GetTraits, GetVM)
            class Object
            {
            public:
                Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }

                uint8_t unknown000[0x28];
                Traits* pTraits;
                uint8_t unknown030[0x10];
            };

            class Class : public Object
            {
            };

            // src: PDB 1.10.155 (base, member)
            class ASVM : public VM
            {
            public:
                uint8_t unknown000[0x3c0];
                bool ExtensionsEnabled;
            };

            namespace Instances
            {
                namespace fl_text
                {
                    // src: PDB 1.10.155 (member, GetTextField)
                    class TextField : public Object
                    {
                    public:
                        GFx::TextField* GetTextField() const { return static_cast<GFx::TextField*>(pDispObj.GetPtr()); }

                        uint8_t unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };
                }
            }
        }

        namespace AS3
        {
            namespace Classes
            {
                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (base, setTextAutoSize)
                    class TextFieldEx : public Class
                    {
                    public:
                        void setTextAutoSize(const Value& result, Instances::fl_text::TextField* textField, const ASString& autoSize);
                    };

                    void TextFieldEx::setTextAutoSize(const Value& result, Instances::fl_text::TextField* textField, const ASString& autoSz)
                    {
                        if (!textField)
                        {
                            GetVM().Scaleform_GFx_AS3_VM_ThrowArgumentError(VM::Error(VM::eNullArgumentError, GetVM()));
                            return;
                        }

                        // the gfx extensions must be on
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        if (vm.ExtensionsEnabled)
                        {
                            GFx::TextField* field = textField->GetTextField();
                            if (autoSz == "none")
                            {
                                field->SetTextAutoSize(Render::Text::DocView::TAS_None);
                            }
                            else
                            {
                                if (autoSz == "shrink")
                                {
                                    field->SetTextAutoSize(Render::Text::DocView::TAS_Shrink);
                                }
                                else if (autoSz == "fit")
                                {
                                    field->SetTextAutoSize(Render::Text::DocView::TAS_Fit);
                                }
                            }
                            field->SetDirtyFlag();
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setTextAutoSize

// @f4 0x1424167a0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:83
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setVerticalAlign {
namespace Scaleform
{
namespace GFx
{

struct ASStringNode
{
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
};

class ASConstString
{
public:
    const char* ToCStr() const { return pNode->pData; }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }

    bool operator==(const char* str) const
    {
        return std::strcmp(pNode->pData, str) == 0;
    }
};

namespace Text
{

class DocView
{
public:
    enum VAlignment
    {
        VAlign_None = 0,
        VAlign_Top = 1,
        VAlign_Bottom = 2,
        VAlign_Center = 3
    };

    void SetVAlignment(VAlignment a)
    {
        uint8_t v = static_cast<uint8_t>(a);
        Flags = static_cast<uint8_t>((Flags & ~0x0Cu) | ((v & 3u) << 2));
        RTFlags |= 1u;
    }

    uint64_t field_000;
    uint64_t field_008;
    uint64_t field_010;
    uint64_t field_018;
    uint64_t field_020;
    uint64_t field_028;
    uint64_t field_030;
    uint64_t field_038;
    uint64_t field_040;
    uint64_t field_048;
    uint64_t field_050;
    uint64_t field_058;
    uint64_t field_060;
    uint64_t field_068;
    uint64_t field_070;
    uint64_t field_078;
    uint64_t field_080;
    uint64_t field_088;
    uint64_t field_090;
    uint64_t field_098;
    uint64_t field_0A0;
    uint64_t field_0A8;
    uint64_t field_0B0;
    uint64_t field_0B8;
    uint64_t field_0C0;
    uint64_t field_0C8;
    uint64_t field_0D0;
    uint64_t field_0D8;
    uint64_t field_0E0;
    uint64_t field_0E8;
    uint64_t field_0F0;
    uint64_t field_0F8;
    uint64_t field_100;
    uint64_t field_108;
    uint64_t field_110;
    uint64_t field_118;
    uint64_t field_120;
    uint64_t field_128;
    uint64_t field_130;
    uint64_t field_138;
    uint64_t field_140;
    uint8_t f148;
    uint8_t Flags;
    uint8_t f14A;
    uint8_t RTFlags;
};

}

class TextField
{
public:
    void SetDirtyFlag();

    uint64_t field_000;
    uint64_t field_008;
    uint64_t field_010;
    uint64_t field_018;
    uint64_t field_020;
    uint64_t field_028;
    uint64_t field_030;
    uint64_t field_038;
    uint64_t field_040;
    uint64_t field_048;
    uint64_t field_050;
    uint64_t field_058;
    uint64_t field_060;
    uint64_t field_068;
    uint64_t field_070;
    uint64_t field_078;
    uint64_t field_080;
    uint64_t field_088;
    uint64_t field_090;
    uint64_t field_098;
    uint64_t field_0A0;
    uint64_t field_0A8;
    uint64_t field_0B0;
    uint64_t field_0B8;
    uint64_t field_0C0;
    uint64_t field_0C8;
    uint64_t field_0D0;
    uint64_t field_0D8;
    Text::DocView* pDocument;
};

namespace AS3
{

class VM
{
public:
    enum ErrorID
    {
        eNullArgumentError = 1507
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    uint64_t field_000;
    uint64_t field_008;
    uint64_t field_010;
    uint64_t field_018;
    uint64_t field_020;
    uint64_t field_028;
    uint64_t field_030;
    uint64_t field_038;
    uint64_t field_040;
    uint64_t field_048;
    uint64_t field_050;
    uint64_t field_058;
    uint64_t field_060;
    uint64_t field_068;
    uint64_t field_070;
    uint64_t field_078;
    uint64_t field_080;
    uint64_t field_088;
    uint64_t field_090;
    uint64_t field_098;
    uint64_t field_0A0;
    uint64_t field_0A8;
    uint64_t field_0B0;
    uint64_t field_0B8;
    uint64_t field_0C0;
    uint64_t field_0C8;
    uint64_t field_0D0;
    uint64_t field_0D8;
    uint64_t field_0E0;
    uint64_t field_0E8;
    uint64_t field_0F0;
    uint64_t field_0F8;
    uint64_t field_100;
    uint64_t field_108;
    uint64_t field_110;
    uint64_t field_118;
    uint64_t field_120;
    uint64_t field_128;
    uint64_t field_130;
    uint64_t field_138;
    uint64_t field_140;
    uint64_t field_148;
    uint64_t field_150;
    uint64_t field_158;
    uint64_t field_160;
    uint64_t field_168;
    uint64_t field_170;
    uint64_t field_178;
    uint64_t field_180;
    uint64_t field_188;
    uint64_t field_190;
    uint64_t field_198;
    uint64_t field_1A0;
    uint64_t field_1A8;
    uint64_t field_1B0;
    uint64_t field_1B8;
    uint64_t field_1C0;
    uint64_t field_1C8;
    uint64_t field_1D0;
    uint64_t field_1D8;
    uint64_t field_1E0;
    uint64_t field_1E8;
    uint64_t field_1F0;
    uint64_t field_1F8;
    uint64_t field_200;
    uint64_t field_208;
    uint64_t field_210;
    uint64_t field_218;
    uint64_t field_220;
    uint64_t field_228;
    uint64_t field_230;
    uint64_t field_238;
    uint64_t field_240;
    uint64_t field_248;
    uint64_t field_250;
    uint64_t field_258;
    uint64_t field_260;
    uint64_t field_268;
    uint64_t field_270;
    uint64_t field_278;
    uint64_t field_280;
    uint64_t field_288;
    uint64_t field_290;
    uint64_t field_298;
    uint64_t field_2A0;
    uint64_t field_2A8;
    uint64_t field_2B0;
    uint64_t field_2B8;
    uint64_t field_2C0;
    uint64_t field_2C8;
    uint64_t field_2D0;
    uint64_t field_2D8;
    uint64_t field_2E0;
    uint64_t field_2E8;
    uint64_t field_2F0;
    uint64_t field_2F8;
    uint64_t field_300;
    uint64_t field_308;
    uint64_t field_310;
    uint64_t field_318;
    uint64_t field_320;
    uint64_t field_328;
    uint64_t field_330;
    uint64_t field_338;
    uint64_t field_340;
    uint64_t field_348;
    uint64_t field_350;
    uint64_t field_358;
    uint64_t field_360;
    uint64_t field_368;
    uint64_t field_370;
    uint64_t field_378;
    uint64_t field_380;
    uint64_t field_388;
    uint64_t field_390;
    uint64_t field_398;
    uint64_t field_3A0;
    uint64_t field_3A8;
    uint64_t field_3B0;
    uint64_t field_3B8;
    bool ExtensionsEnabled;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    void* pVftable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    uint32_t RefCount;
    void* pFirstOwnSlotNum;
    void* pFixedMemSize;
    void* pMemSize;
    void* pFlags;
    void* pObjectType;
    void* pParent;
    void* pConstructor;
    void* pVTable;
    void* pTraitsSlots;
    void* pTraitsNames;
    void* pTraitsData;
    VM* pVM;
};

class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    void* pVftable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    uint32_t RefCount;
    Traits* pTraits;
    void* pDynAttrs;
    void* pExtra;
};

class Class : public Object
{
public:
    void* pClassData0;
    void* pClassData1;
};

class Value
{
public:
    struct Extra
    {
        void* pWeakProxy;
    };

    union VU
    {
        bool VBool;
        int32_t VInt;
        uint32_t VUInt;
        double VNumber;
        void* VPtr;
        struct
        {
            void* pObj;
            void* pAux;
        } VPair;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;
};

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
{
};
}

namespace fl_display
{
class DisplayObject : public fl::Object
{
public:
    void* pLoaderInfo;
    void* pStage;
    void* pParent;
    void* pScale9Grid;
    GFx::TextField* pDispObj;
};

class InteractiveObject : public DisplayObject
{
};
}

namespace fl_text
{
class TextField : public fl_display::InteractiveObject
{
public:
    GFx::TextField* GetTextField() const { return pDispObj; }
};
}
}

namespace Classes
{
namespace fl_gfx
{

class TextFieldEx : public Class
{
public:
    void setVerticalAlign(
        const Value& result,
        Instances::fl_text::TextField* textField,
        const ASString& valign);

    const char* VALIGN_NONE;
    const char* VALIGN_TOP;
    const char* VALIGN_CENTER;
    const char* VALIGN_BOTTOM;
    const char* TEXTAUTOSZ_NONE;
    const char* TEXTAUTOSZ_SHRINK;
    const char* TEXTAUTOSZ_FIT;
    const char* VAUTOSIZE_NONE;
    const char* VAUTOSIZE_TOP;
    const char* VAUTOSIZE_CENTER;
    const char* VAUTOSIZE_BOTTOM;
};

}
}
}
}
}

void Scaleform_GFx_AS3_VM_ThrowArgumentError(Scaleform::GFx::AS3::VM* vm, const Scaleform::GFx::AS3::VM::Error& e);

// src: PC_PDB_2019 0x1424167a0
void Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::setVerticalAlign(
    const Scaleform::GFx::AS3::Value&,
    Scaleform::GFx::AS3::Instances::fl_text::TextField* textField,
    const Scaleform::GFx::ASString& valign)
{
    if (!textField) {
        VM& vm = GetVM();
        Scaleform_GFx_AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eNullArgumentError, vm));
        return;
    }

    if (!GetVM().ExtensionsEnabled)
        return;

    GFx::TextField* tf = textField->GetTextField();
    if (valign == "none")
        tf->pDocument->SetVAlignment(Text::DocView::VAlign_None);
    else if (valign == "top")
        tf->pDocument->SetVAlignment(Text::DocView::VAlign_Top);
    else if (valign == "bottom")
        tf->pDocument->SetVAlignment(Text::DocView::VAlign_Bottom);
    else if (valign == "center")
        tf->pDocument->SetVAlignment(Text::DocView::VAlign_Center);

    tf->SetDirtyFlag();
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setVerticalAlign

// @f4 0x142416940  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:134
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setVerticalAutoSize {
// src: PC_PDB_2019 0x142416940 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, GetPtr, operator->)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members, ViewVAlignment, ClearAutoSizeY, SetAutoSizeY, SetVAlignment, SetReformatReq)
            class DocView
            {
            public:
                enum ViewVAlignment
                {
                    VAlign_None = 0,
                    VAlign_Top = 1,
                    VAlign_Bottom = 2,
                    VAlign_Center = 3
                };

                // the y auto-size bit is 0x2 of Flags
                void ClearAutoSizeY() { Flags &= ~0x2; }
                void SetAutoSizeY();   // DocView::SetAutoSizeY (src: PDB 1.10.155)

                // the vertical alignment is the two bits above bit 1 of AlignProps
                void SetVAlignment(ViewVAlignment valign)
                {
                    AlignProps = static_cast<unsigned char>((AlignProps & ~(0x3 << 2)) | ((valign & 0x3) << 2));
                    SetReformatReq();
                }
                // the reformat request is bit 0x1 of RTFlags
                void SetReformatReq() { RTFlags |= 0x1; }

                uint8_t unknown000[0x148];
                unsigned char Flags;
                unsigned char AlignProps;
                unsigned char FlagsEx;
                unsigned char RTFlags;
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, ReleaseNode, Release, operator==)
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
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (operator==)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            bool operator==(const char* str) const { return strcmp(pNode->pData, str) == 0; }
        };

        // src: PDB 1.10.155 (base, destructor)
        class ASString : public ASConstString
        {
        public:
            ~ASString() { pNode->Release(); }
        };

        class DisplayObject
        {
        };

        // src: PDB 1.10.155 (member, ClearAutoSizeY, SetAutoSizeY, SetVAlignment, SetDirtyFlag)
        class TextField : public DisplayObject
        {
        public:
            void ClearAutoSizeY() { pDocument->ClearAutoSizeY(); }
            void SetAutoSizeY() { pDocument->SetAutoSizeY(); }
            void SetVAlignment(Render::Text::DocView::ViewVAlignment valign) { pDocument->SetVAlignment(valign); }
            void SetDirtyFlag();

            uint8_t unknown000[0xe0];
            Ptr<Render::Text::DocView> pDocument;
        };

        namespace AS3
        {
            class VM;

            // src: PDB 1.10.155 (member, GetVM)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            // src: PDB 1.10.155 (member, operator->)
            template <class T>
            class SPtr
            {
            public:
                T* operator->() const { return pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (member, GetVM)
            class Object
            {
            public:
                VM& GetVM() const { return pTraits->GetVM(); }

                uint8_t unknown000[0x28];
                SPtr<Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            // src: PDB 1.10.155 (size)
            class Class : public Object
            {
            public:
                uint8_t unknown040[0x10];
            };

            class Value;

            // src: PDB 1.10.155 (ErrorID, Error)
            class VM
            {
            public:
                enum ErrorID
                {
                    eNullArgumentError = 0x5e3
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                void Scaleform_GFx_AS3_VM_ThrowArgumentError(const Error& e);   // VM::ThrowArgumentError (src: PDB 1.10.155)

                uint8_t unknown000[0x2d0];
            };

            // src: PDB 1.10.155 (base, member)
            class ASVM : public VM
            {
            public:
                uint8_t unknown2d0[0xf0];
                bool ExtensionsEnabled;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // src: PDB 1.10.155 (members)
                    class DisplayObject : public Object
                    {
                    public:
                        uint8_t unknown040[0x20];
                        Ptr<GFx::DisplayObject> pDispObj;
                    };
                }

                namespace fl_text
                {
                    // src: PDB 1.10.155 (base, GetTextField)
                    class TextField : public fl_display::DisplayObject
                    {
                    public:
                        GFx::TextField* GetTextField() const { return static_cast<GFx::TextField*>(pDispObj.GetPtr()); }
                    };
                }
            }

            namespace Classes
            {
                namespace fl_gfx
                {
                    // src: PDB 1.10.155 (base, setVerticalAutoSize)
                    class TextFieldEx : public Class
                    {
                    public:
                        void setVerticalAutoSize(const Value& result, Instances::fl_text::TextField* textField, const ASString& vautoSize);
                    };

                    // "none" clears the y auto-size and the alignment; otherwise auto-size and the named alignment
                    void TextFieldEx::setVerticalAutoSize(const Value& result, Instances::fl_text::TextField* textField, const ASString& vautoSize)
                    {
                        if (!textField)
                        {
                            GetVM().Scaleform_GFx_AS3_VM_ThrowArgumentError(VM::Error(VM::eNullArgumentError, GetVM()));
                            return;
                        }
                        ASVM& vm = static_cast<ASVM&>(GetVM());
                        if (!vm.ExtensionsEnabled)
                        {
                            return;
                        }
                        GFx::TextField* field = textField->GetTextField();
                        if (vautoSize == "none")
                        {
                            field->ClearAutoSizeY();
                            field->SetVAlignment(Render::Text::DocView::VAlign_None);
                        }
                        else
                        {
                            field->SetAutoSizeY();
                            if (vautoSize == "top")
                            {
                                field->SetVAlignment(Render::Text::DocView::VAlign_Top);
                            }
                            else if (vautoSize == "bottom")
                            {
                                field->SetVAlignment(Render::Text::DocView::VAlign_Bottom);
                            }
                            else if (vautoSize == "center")
                            {
                                field->SetVAlignment(Render::Text::DocView::VAlign_Center);
                            }
                        }
                        field->SetDirtyFlag();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_setVerticalAutoSize

// @f4 0x142416ed0  Scaleform/gfx/as3/obj/gfx/as3_obj_gfx_textfieldex.cpp:314
namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_updateImageSubstitution {
// Scaleform::GFx::AS3::Classes::fl_gfx::TextFieldEx::updateImageSubstitution
// src: PC_PDB_2019 0x142416ed0
// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Gfx/AS3_Obj_Gfx_TextFieldEx.cpp:313 (function body)


namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64          SPInt;
typedef int              SInt32;
typedef unsigned char    UInt8;

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_MemoryHeap.h (MemoryHeap virtual interface)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void        CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void        DestroyArena(UPInt arena) = 0;
    virtual bool        ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void        SetLimitHandler(void* handler) = 0;
    virtual void        SetLimit(UPInt newLimit) = 0;
    virtual void        AddRef() = 0;
    virtual void        Release() = 0;
    virtual void*       Alloc(UPInt size, const void* info) = 0;
    virtual void*       Alloc(UPInt size, UPInt align, const void* info) = 0;
    virtual void*       Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void        Free(void* ptr) = 0;
    virtual void*       AllocAutoHeap(const void* thisPtr, UPInt size, const void* info) = 0;
    virtual void*       AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const void* info) = 0;
    virtual MemoryHeap* GetAllocHeap(const void* thisPtr) = 0;
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Memory.h (Memory; pGlobalHeap is Scaleform_Memory_pGlobalHeap)
class Memory
{
public:
    static MemoryHeap* Scaleform_Memory_pGlobalHeap;

    static void        Free(void* p)                    { Scaleform_Memory_pGlobalHeap->Free(p); }
    static MemoryHeap* GetHeapByAddress(const void* p)  { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(p); }
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_RefCount.h
class RefCountImplCore
{
protected:
    volatile SInt32 RefCount;
public:
    virtual ~RefCountImplCore();
};

class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

class RefCountVImpl : public RefCountImplCore
{
public:
    virtual void AddRef();
    virtual void Release();
};

class RefCountNTSImplCore
{
protected:
    mutable SInt32 RefCount;
public:
    virtual ~RefCountNTSImplCore();
};

template<class C>
class Ptr
{
protected:
    C* pObject;

public:
    Ptr() : pObject(0) { }
    Ptr(C& robj) : pObject(&robj) { }
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }

    const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }

    C* operator -> () const { return pObject; }
    C* GetPtr() const       { return pObject; }
    operator C* () const    { return pObject; }
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Log.h
class LogMessageId
{
    int Id;
public:
    LogMessageId(int id = 0) : Id(id) { }
    LogMessageId(const LogMessageId& other) : Id(other.Id) { }
};

enum LogConstants
{
    Log_Warning = 0x21000   // LogChannel_General | LogMessage_Warning
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Debug.h:28
void LogDebugMessage(LogMessageId id, const char* fmt, ...);

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_String.h
class String
{
protected:
    enum FlagConstants
    {
        Flag_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
    };

    struct DataDesc
    {
        UPInt           Size;
        volatile long   RefCount;       // volatile SInt32 in the source
        char            Data[1];

        void Release()
        {
            if ((_InterlockedExchangeAdd(&RefCount, -1) - 1) == 0)
                Memory::Free(this);
        }

        static UPInt GetLengthFlagBit() { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt        GetSize() const    { return Size & ~GetLengthFlagBit(); }
    };

    enum HeapType
    {
        HT_Mask = 3
    };

    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }

public:
    String(const char* data);
    ~String()
    {
        GetData()->Release();
    }

    const char* ToCStr() const  { return GetData()->Data; }
    UPInt       GetSize() const { return GetData()->GetSize(); }

    static UPInt BernsteinHashFunctionCIS(const void* pdataIn, UPInt size, UPInt seed = 5381);

    bool operator == (const String& str) const
    {
        return strcmp(GetData()->Data, str.GetData()->Data) == 0;
    }

    struct NoCaseHashFunctor
    {
        UPInt operator()(const String& data) const
        {
            UPInt size = data.GetSize();
            return String::BernsteinHashFunctionCIS(data.ToCStr(), size);
        }
    };
};

class StringLH : public String
{
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_StringHash.h (StringLH_HashNode, StringHashLH)
template<class U, class HashF>
struct StringLH_HashNode
{
    StringLH First;
    U        Second;

    template<class K>
    bool operator == (const K& src) const { return (First == src); }

    template<class K>
    static UPInt CalcHash(const K& data) { return HashF()(data); }

    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return StringLH_HashNode<U, HashF>::CalcHash(data); }
    };
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Hash.h (HashsetCachedNodeEntry)
template<class C>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;

    bool  IsEmpty() const                       { return NextInChain == -2; }
    UPInt GetCachedHash(UPInt /*maskValue*/) const { return HashValue; }
};

// src: Scaleform GFx 4.3.28 Src/Kernel/SF_Hash.h (HashSetBase lookup)
template<class C, class AltHashF, class Entry>
class HashSet
{
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType* pTable;

    const Entry& E(UPInt index) const
    {
        return *(((Entry*)(pTable + 1)) + index);
    }
    Entry& E(UPInt index)
    {
        return *(((Entry*)(pTable + 1)) + index);
    }

    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt        index = hashValue;
        const Entry* e     = &E(index);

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

public:
    template<class K>
    C* GetAlt(const K& key)
    {
        SPInt index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
};

template<class U, class HashF = String::NoCaseHashFunctor,
         class HashNode = StringLH_HashNode<U, HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode> >
class StringHashLH
{
public:
    typedef HashSet<HashNode, typename HashNode::NodeAltHashF, Entry> Container;

    Container mHash;

    U* Get(const String& key)
    {
        HashNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
};

namespace Render {

// src: Scaleform GFx 4.3.28 Src/Render/Render_Image.h:1205
class ImageBase : public RefCountVImpl
{
public:
    enum ImageType
    {
        Type_ImageBase
    };
    virtual ImageType GetImageType() const;
};

class Image : public ImageBase
{
};

class ImageSource : public ImageBase
{
};

enum ImageUse
{
    ImageUse_Wrap = 0x0001
};

namespace Text {

// src: Scaleform GFx 4.3.28 Src/Render/Text/Text_Core.h:85
struct ImageDesc : public RefCountNTSImplCore
{
    Ptr<Image> pImage;

    void AddRef() const;
    void Release() const;
};

// src: Scaleform GFx 4.3.28 Src/Render/Text/Text_DocView.h
class DocView
{
public:
    struct ImageSubstitutor
    {
        void RemoveImageDesc(ImageDesc* pimageDesc);
    };

    enum
    {
        RTFlags_CompleteReformatReq = 0x2
    };

    char  pad_00[0x14b];
    UInt8 RTFlags;              // run-time flags (offset from the game's listing)

    void SetCompleteReformatReq() { RTFlags |= RTFlags_CompleteReformatReq; }
};

} // namespace Text
} // namespace Render

namespace GFx {

// src: Scaleform GFx 4.3.28 Src/GFx/AS2/AS2_StringManager.h / GFx_ASString.h (ASStringNode, ASString)
class ASStringNode
{
public:
    const char* pData;
    void*       pManager;
    void*       pNextAlloc;
    unsigned    RefCount;

    void ReleaseNode();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
    ASStringNode* pNode;
public:
    ~ASString()
    {
        pNode->Release();
    }
    const char* ToCStr() const { return pNode->pData; }
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_Resource.h
class Resource
{
public:
    enum ResourceUse
    {
        Use_Bitmap = 1
    };

    virtual ~Resource();
    void AddRef();
    void Release();

    SInt32 RefCount;
    void*  pLib;
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_Loader.h:146
class State : public RefCountImpl
{
public:
    enum StateType
    {
        State_ImageCreator = 14
    };
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ImageCreator.h:49
class ImageCreateInfo
{
public:
    enum CreateType
    {
        Create_Protocol,
        Create_FileImage,
        Create_ExportImage,
        Create_SourceImage
    };
    CreateType           Type;
    Scaleform::MemoryHeap* pHeap;
    unsigned             Use;
    Resource::ResourceUse RUse;
    void*                pLog;
    void*                pFileOpener;
    void*                pIFHRegistry;
    void*                pMovie;

    ImageCreateInfo(CreateType type, Scaleform::MemoryHeap* heap = 0, unsigned imageUse = Render::ImageUse_Wrap,
                    Resource::ResourceUse resourceUse = Resource::Use_Bitmap)
    : Type(type), pHeap(heap), Use(imageUse), RUse(resourceUse),
      pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0)
    {
    }
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ImageCreator.h:115
class ImageCreator : public State
{
public:
    virtual Render::Image* LoadProtocolImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadImageFile(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadExportedImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* CreateImage(const ImageCreateInfo& info, Render::ImageSource* source);
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_Loader.h:1227
class StateBag
{
protected:
    virtual StateBag* GetStateBagImpl() const;
public:
    virtual ~StateBag();
    virtual void   SetState(State::StateType state, State* pstate);
    virtual State* GetStateAddRef(State::StateType state) const;

    // src: Scaleform GFx 4.3.28 Src/GFx/GFx_ImageCreator.h:183
    Ptr<ImageCreator> GetImageCreator() const
    {
        return *(ImageCreator*)GetStateAddRef(State::State_ImageCreator);
    }
};

class MovieDef : public Resource, public StateBag
{
};

class MovieDefImpl : public MovieDef
{
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_ImageResource.h
class ImageResource : public Resource
{
public:
    Render::ImageBase* pImage;

    Render::ImageBase* GetImage() { return pImage; }
};

// src: Scaleform GFx 4.3.28 Src/GFx/GFx_TextField.h (vtable slots up to GetResourceMovieDef, slot 66 in the game)
class TextField
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63();
    virtual void Slot64(); virtual void Slot65();
    virtual MovieDefImpl* GetResourceMovieDef() const;

    char                       pad_08[0xe0 - 0x08];
    Ptr<Render::Text::DocView> pDocument;
    char                       pad_e8[0x120 - 0xe8];
    StringHashLH<Ptr<Render::Text::ImageDesc> >* pImageDescAssoc;

    Render::Text::DocView::ImageSubstitutor* CreateImageSubstitutor();
    void RemoveIdImageDescAssoc(const char* id);
    void SetDirtyFlag();

    void ForceCompleteReformat() { pDocument->SetCompleteReformatReq(); }
    StringHashLH<Ptr<Render::Text::ImageDesc> >* GetImageDescAssoc() const { return pImageDescAssoc; }
};

namespace AS3 {

class Value;
class VM;

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Traits.h:440
class Traits
{
public:
    char pad_00[0x80];
    VM*  pVM;               // VM& VMRef in the source

    VM& GetVM() const { return *pVM; }
};

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_VM.h
class VM
{
public:
    enum ErrorID
    {
        eNullArgumentError = 1507
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
    private:
        int      ID;
        ASString Message;
    };
};

// VM::ThrowArgumentError(const Error&)
void Scaleform_GFx_AS3_VM_ThrowArgumentError(VM& vm, const VM::Error& e);

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/AS3_Object.h
class Class
{
public:
    char    pad_00[0x28];
    Traits* pTraits;

    VM& GetVM() const { return pTraits->GetVM(); }
};

namespace Instances {
namespace fl_text {

// src: Scaleform GFx 4.3.28 Src/GFx/AS3/Obj/Text/AS3_Obj_Text_TextField.h:129
class TextField
{
public:
    char            pad_00[0x60];
    GFx::TextField* pDispObj;

    GFx::TextField* GetTextField() const { return pDispObj; }
};

} // namespace fl_text

namespace fl_display {

class BitmapData
{
public:
    ImageResource* GetImageResource();
};

} // namespace fl_display
} // namespace Instances

namespace Classes {
namespace fl_gfx {

class TextFieldEx : public Class
{
public:
    void updateImageSubstitution(const Value& result, Instances::fl_text::TextField* textField,
                                 const ASString& id, Instances::fl_display::BitmapData* image);
};

void TextFieldEx::updateImageSubstitution(const Value& /*result*/, Instances::fl_text::TextField* textField,
                                          const ASString& id, Instances::fl_display::BitmapData* image)
{
    if (!textField)
    {
        VM& vm = GetVM();
        Scaleform_GFx_AS3_VM_ThrowArgumentError(vm, VM::Error(VM::eNullArgumentError, vm));
        return;
    }

    GFx::TextField* pthis = textField->GetTextField();
    StringHashLH<Ptr<Render::Text::ImageDesc> >* pimageDescAssoc = pthis->GetImageDescAssoc();
    if (pimageDescAssoc)
    {
        Ptr<Render::Text::ImageDesc>* ppimgDesc = pimageDescAssoc->Get(id.ToCStr());
        if (ppimgDesc)
        {
            Render::Text::ImageDesc* pimageDesc = ppimgDesc->GetPtr();
            if (!image)
            {
                // if null or undefined - remove the substitution and reformat
                Render::Text::DocView::ImageSubstitutor* pimgSubst = pthis->CreateImageSubstitutor();
                if (pimgSubst)
                {
                    pimgSubst->RemoveImageDesc(pimageDesc);
                    pthis->ForceCompleteReformat();
                    pthis->RemoveIdImageDescAssoc(id.ToCStr());
                    pthis->SetDirtyFlag();
                }
            }
            else
            {
                ImageResource* pimgRes = image->GetImageResource();

                Ptr<MovieDefImpl> md = pthis->GetResourceMovieDef();
                Ptr<Render::Image> img;
                if (pimgRes->GetImage()->GetImageType() != Render::ImageBase::Type_ImageBase)
                    img = static_cast<Render::Image*>(pimgRes->GetImage());
                else
                {
                    if (!md->GetImageCreator())
                        LogDebugMessage(Log_Warning, "ImageCreator is null in UpdateImageSubstitution");
                    else
                    {
                        ImageCreateInfo cinfo(ImageCreateInfo::Create_SourceImage, Memory::GetHeapByAddress(pthis));
                        img = *md->GetImageCreator()->CreateImage(cinfo, static_cast<Render::ImageSource*>(pimgRes->GetImage()));
                    }
                }
                pimageDesc->pImage = img;
                pthis->SetDirtyFlag();
            }
        }
    }
}

} // namespace fl_gfx
} // namespace Classes
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_gfx_TextFieldEx_updateImageSubstitution
