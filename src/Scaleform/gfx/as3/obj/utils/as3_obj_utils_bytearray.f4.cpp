// Functions of Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include "shared/CheckResult.h"
#include "shared/MemberFnPtr.h"
#include "shared/ThunkInfo.h"
#include "shared/RefObj.h"
#include "shared/RefObject.h"
#include "shared/Resource.h"

// @f4 0x14229b970  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_ByteArray_1_ASString {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils {
class ByteArray : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_ByteArray_1_ASString)(ASString& result);

// src: PC_PDB_2019 0x14229b970
template <>
void ThunkFunc0<Instances::fl_utils::ByteArray, 1, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_ByteArray_1_ASString)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_ByteArray_1_ASString

// @f4 0x14229b9e0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_ByteArray_2_ASString {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x14229b9e0)

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint64_t f0;
    uint8_t* pManager;
    uint64_t f10;
    uint32_t RefCount;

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

    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ASString(const ASString& o) : pNode(o.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value {
public:
    uint32_t Flags;
    uint32_t FlagsHi;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
};
}
}
}

struct StringManager_14229b9e0 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_14229b9e0 {
    uint64_t f0[65];
    StringManager_14229b9e0* StringMgr;
};
struct VM_14229b9e0 {
    uint64_t f0[2];
    VMInner_14229b9e0* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_14229b9e0 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_14229b9e0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14229b9e0 Scaleform_GFx_AS3_ThunkFunc1_Method_fl_utils_ByteArray_2_ASString;

struct UnboxArg_14229b9e0 {
    VM_14229b9e0* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_14229b9e0(VM_14229b9e0& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
        : vm(&v), result(&r), arg(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1f;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(arg.pNode->pManager + 0x68);
                arg.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(arg);
            }
        }
    }
};

struct ASStringEmpty_14229b9e0 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14229b9e0(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14229b9e0() { pNode->Release(); }
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_ByteArray(
    const void*,
    VM_14229b9e0& vm,
    const ThunkInfo_14229b9e0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_14229b9e0 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_14229b9e0 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_utils_ByteArray_2_ASString.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_utils_ByteArray_2_ASString.fn(self, *args.result, args.arg);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_ByteArray_2_ASString

// @f4 0x14229bae0  Scaleform/gfx/as3/as3_marshalling.h:2626
struct VU_14229bae0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229bae0(uint32_t u) : VUInt(u) {}
};

struct Value_14229bae0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229bae0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_14229bae0(u);
    }
};

struct VM_14229bae0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229bae0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229bae0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229bae0 Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_ByteArray_3;

struct UnboxResult_14229bae0 {
    VM_14229bae0* vm;
    Value_14229bae0* result;
    uint32_t val;
    UnboxResult_14229bae0(VM_14229bae0& v, Value_14229bae0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229bae0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229bae0
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_ByteArray_3(
    const void*,
    VM_14229bae0& vm,
    const ThunkInfo_14229bae0& ti,
    Value_14229bae0& result
) {
    UnboxResult_14229bae0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_ByteArray_3.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_ByteArray_3.fn(self, ur.val);
}

// @f4 0x14229bbc0  Scaleform/gfx/as3/as3_marshalling.h:2626
struct VU_14229bbc0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229bbc0(uint32_t u) : VUInt(u) {}
};

struct Value_14229bbc0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229bbc0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_14229bbc0(u);
    }
};

struct VM_14229bbc0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229bbc0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229bbc0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229bbc0 Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_ByteArray_5;

struct UnboxResult_14229bbc0 {
    VM_14229bbc0* vm;
    Value_14229bbc0* result;
    uint32_t val;
    UnboxResult_14229bbc0(VM_14229bbc0& v, Value_14229bbc0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229bbc0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229bbc0
void Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_5(
    const void*,
    VM_14229bbc0& vm,
    const ThunkInfo_14229bbc0& ti,
    Value_14229bbc0& result
) {
    UnboxResult_14229bbc0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_ByteArray_5.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_ByteArray_5.fn(self, ur.val);
}

// @f4 0x14229bca0  Scaleform/gfx/as3/as3_marshalling.h:2626
struct VU_14229bca0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229bca0(uint32_t u) : VUInt(u) {}
};

struct Value_14229bca0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229bca0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_14229bca0(u);
    }
};

struct VM_14229bca0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229bca0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229bca0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229bca0 Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_7;

struct UnboxResult_14229bca0 {
    VM_14229bca0* vm;
    Value_14229bca0* result;
    uint32_t val;
    UnboxResult_14229bca0(VM_14229bca0& v, Value_14229bca0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229bca0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229bca0
void Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_7(
    const void*,
    VM_14229bca0& vm,
    const ThunkInfo_14229bca0& ti,
    Value_14229bca0& result
) {
    UnboxResult_14229bca0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_7.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_7.fn(self, ur.val);
}

// @f4 0x14229bec0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_13 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils {
class ByteArray : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_13)(bool& result);

// src: PC_PDB_2019 0x14229bec0
template <>
void ThunkFunc0<Instances::fl_utils::ByteArray, 13, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_utils::ByteArray*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_13)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_13

// @f4 0x14229bf50  Scaleform/gfx/as3/as3_marshalling.h:2626
struct VU_14229bf50 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229bf50(uint32_t u) : VUInt(u) {}
};

struct Value_14229bf50 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229bf50 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_14229bf50(u);
    }
};

struct VM_14229bf50 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229bf50 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229bf50 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229bf50 Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_14;

struct UnboxResult_14229bf50 {
    VM_14229bf50* vm;
    Value_14229bf50* result;
    uint32_t val;
    UnboxResult_14229bf50(VM_14229bf50& v, Value_14229bf50& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229bf50() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229bf50
void Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_14(
    const void*,
    VM_14229bf50& vm,
    const ThunkInfo_14229bf50& ti,
    Value_14229bf50& result
) {
    UnboxResult_14229bf50 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_14.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_14.fn(self, ur.val);
}

// @f4 0x14229bfc0  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_fl_utils_15 {
// Scaleform GFx AS3 method thunk: converts the arguments to the native method's parameter types, stopping at
// the first exception, and unless one was raised calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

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
    enum KindType
    {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(long v) { VInt = v; }
        explicit VU(unsigned long v) { VUInt = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }
    void SetBool(bool v) { SetKind(kBoolean); value2 = VU(v); }
    void SetInt32(long v) { SetKind(kInt); value2 = VU(v); }
    void SetUInt32(unsigned long v) { SetKind(kUInt); value2 = VU(v); }
    void SetNumber(double v) { SetKind(kNumber); value2 = VU(v); }

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value2.VObj; }

    bool Convert2Boolean() const;
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;
    CheckResult Convert2Number(double& result) const;

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    VU value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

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

// The type information of an AS3 class, for coercing values to it.
template <class T>
struct ClassTypeInfo;

inline void Coerce(VM& vm, const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(VM& vm, const Value& v, unsigned long& result) { v.Convert2UInt32(result); }
inline void Coerce(VM& vm, const Value& v, double& result) { v.Convert2Number(result); }
inline void Coerce(VM& vm, const Value& v, bool& result) { result = v.Convert2Boolean(); }

template <class T>
inline void Coerce(VM& vm, const Value& v, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ClassTypeInfo<T>::Get(), coerced, v);
    result = static_cast<T*>(coerced.GetObject());
}

template <class T>
inline T DefaultArg() { return T(); }

// Converted arguments of a native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(DefaultArg<A0>())
    {
        if (argc > 0)
            Coerce(vm, argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

template <class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<A0>
{
    UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV1<A0>(vm, result, argc, argv), a1(DefaultArg<A1>())
    {
        if (!vm.IsException() && argc > 1)
            Coerce(vm, argv[1], a1);
    }

    A1 a1;
};

template <class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<A0, A1>
{
    UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV2<A0, A1>(vm, result, argc, argv), a2(DefaultArg<A2>())
    {
        if (!vm.IsException() && argc > 2)
            Coerce(vm, argv[2], a2);
    }

    A2 a2;
};

template <class A0, class A1, class A2, class A3>
struct UnboxArgV4 : UnboxArgV3<A0, A1, A2>
{
    UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV3<A0, A1, A2>(vm, result, argc, argv), a3(DefaultArg<A3>())
    {
        if (!vm.IsException() && argc > 3)
            Coerce(vm, argv[3], a3);
    }

    A3 a3;
};

template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1, class A2, class A3>
struct ThunkFunc4
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

double Scaleform_GFx_NumberUtil_NaN();

inline void ReturnValue(Value& result, bool v) { result.SetBool(v); }
inline void ReturnValue(Value& result, long v) { result.SetInt32(v); }
inline void ReturnValue(Value& result, unsigned long v) { result.SetUInt32(v); }
inline void ReturnValue(Value& result, double v) { result.SetNumber(v); }

template <class R>
inline R DefaultResult() { return R(); }
template <>
inline double DefaultResult<double>() { return Scaleform_GFx_NumberUtil_NaN(); }

// Holds a native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class R>
struct UnboxArgR0
{
    UnboxArgR0(VM& vm, Value& result) : _vm(vm), Result(result), r(DefaultResult<R>()) {}
    ~UnboxArgR0()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    R r;
};

template <class R, class A0>
struct UnboxArgR1 : UnboxArgR0<R>
{
    UnboxArgR1(VM& vm, Value& result, unsigned argc, const Value* argv) : UnboxArgR0<R>(vm, result), a0(DefaultArg<A0>())
    {
        if (argc > 0)
            Coerce(vm, argv[0], a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgR2 : UnboxArgR1<R, A0>
{
    UnboxArgR2(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgR1<R, A0>(vm, result, argc, argv), a1(DefaultArg<A1>())
    {
        if (!vm.IsException() && argc > 1)
            Coerce(vm, argv[1], a1);
    }

    A1 a1;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgR3 : UnboxArgR2<R, A0, A1>
{
    UnboxArgR3(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgR2<R, A0, A1>(vm, result, argc, argv), a2(DefaultArg<A2>())
    {
        if (!vm.IsException() && argc > 2)
            Coerce(vm, argv[2], a2);
    }

    A2 a2;
};

namespace Instances { namespace fl_utils {
class ByteArray : public AS3::Object
{
};
}}

}}}

extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_utils_ByteArrayTI;

namespace Scaleform { namespace GFx { namespace AS3 {

template <>
struct ClassTypeInfo<Instances::fl_utils::ByteArray>
{
    static const TypeInfo& Get() { return Scaleform_GFx_AS3_fl_utils_ByteArrayTI; }
};

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc3_Method_fl_utils_15)(Value& result, Instances::fl_utils::ByteArray* a0, unsigned long a1, unsigned long a2);

// src: PC_PDB_2019 0x14229bfc0
template <>
void ThunkFunc3<Instances::fl_utils::ByteArray, 15, const Value, Instances::fl_utils::ByteArray*, unsigned long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
    unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV3<Instances::fl_utils::ByteArray*, unsigned long, unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc3_Method_fl_utils_15)(args.Result, args.a0, args.a1, args.a2);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_fl_utils_15

// @f4 0x14229c0f0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_16 {
namespace Scaleform
{
	namespace GFx
	{
		double Scaleform_GFx_NumberUtil_NaN();  // NumberUtil::POSITIVE_INFINITY

		namespace AS3
		{
			struct ThunkInfo;
			namespace Instances { namespace fl_utils { class ByteArray; } }

			class VM
			{
			public:
				bool IsException() const { return HandleException; }

				uint8_t unk00[0xA8];
				bool HandleException;  // A8
			};

			class Value
			{
			public:
				union VU
				{
					VU() {}
					explicit VU(double v) : VNumber(v) {}
					double VNumber;
					struct { void* first; void* second; } VPair;
				};

				void SetNumber(double v)
				{
					Flags = (Flags & ~0x1Bu) | 4;
					value = VU(v);
				}

				uint32_t Flags;  // 00
				void* Bonus;     // 08
				VU value;        // 10
			};

			template <class R>
			class UnboxArgV0
			{
			public:
				UnboxArgV0(VM& a_vm, Value& a_result) : vm(a_vm), result(a_result), r(Scaleform_GFx_NumberUtil_NaN()) {}
				~UnboxArgV0()
				{
					if (!vm.IsException())
						result.SetNumber(r);
				}

				VM& vm;          // 00
				Value& result;   // 08
				R r;             // 10
			};

			template <class T, size_t N, class R>
			struct ThunkFunc0
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_16_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_16)(void* self, double* result);

// src: PC_PDB_2019 0x14229c0f0
template <>
void ThunkFunc0<Instances::fl_utils::ByteArray, 16, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
	char* self = static_cast<char*>(obj.value.VPair.first);
	UnboxArgV0<double> args(vm, result);
	Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_16(self + Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_16_at_8, &args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_16

// @f4 0x14229c240  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_17 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a number through its out-parameter
// and, unless the call raised an exception, stores the number in the result value.

// Scaleform::GFx::NumberUtil::NaN.
double Scaleform_GFx_NumberUtil_NaN();

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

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
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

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

    unsigned Flags;
    void* Bonus;
    VU value;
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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Number
{
    UnboxArgV0Number(VM& vm, Value& result) : _vm(vm), Result(result), r(Scaleform_GFx_NumberUtil_NaN()) {}
    ~UnboxArgV0Number()
    {
        if (!_vm.IsException())
            Result.SetNumber(r);
    }

    VM& _vm;
    Value& Result;
    double r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils {
class ByteArray : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_17)(double& result);

// src: PC_PDB_2019 0x14229c240
template <>
void ThunkFunc0<Instances::fl_utils::ByteArray, 17, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_17)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_17

// @f4 0x14229c2b0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_18 {
struct LocalVU {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit LocalVU(uint32_t u) : VUInt(u) {}
};

struct Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = LocalVU(u);
    }
};

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_18;

struct UnboxResult {
    LocalVM* vm;
    Value* result;
    uint32_t val;
    UnboxResult(LocalVM& v, Value& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229c2b0
void Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_18(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_18.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_18.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_18

// @f4 0x14229c320  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_ByteArray_19 {
struct ASStringNode;
struct ASString;
struct Value;

extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2UInt32(const Value* val, CheckResult* cr, uint32_t& out);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* val, CheckResult* cr, ASString& out);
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
        void* p1;
        struct { void* a; void* b; } vptr;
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
    StringMgrHolder* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct ByteArray : BaseA, BaseB {};

typedef void (ByteArray::*MethodPtr)(ASString&, uint32_t, const ASString&);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc2_Method_ByteArray_19;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    ASString r;

    __forceinline UnboxBase(LocalVM& v, Value& res)
        : vm(&v), result(&res), r(&vm->strHolder->stringMgr->emptyNode, 0) {}
    __forceinline ~UnboxBase() {
        if (!vm->handleException) {
            Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(result, r);
        }
    }
};

struct UnboxArgV1 : UnboxBase {
    uint32_t a1;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, uint32_t d1)
        : UnboxBase(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[0], &cr, a1);
        }
    }
};

struct UnboxArgV2 : UnboxArgV1 {
    ASString a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, uint32_t d1, const ASString& d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            uint32_t kind = argv[1].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[1].value.p1 == 0) {
                a2.SetNull();
            } else {
                CheckResult cr;
                Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv[1], &cr, a2);
            }
        }
    }
};

struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x14229c320
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    ByteArray* obj = (ByteArray*)_this.value.p1;
    ASString def2(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2 args(vm, result, argc, argv, 0u, def2);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_ByteArray_19)(args.r, args.a1, args.a2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_ByteArray_19

// @f4 0x14229c5b0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_21 {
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
    enum { kKindMask = 0x1f, kBoolean = 1, kInt = 2, kUInt = 3 };
    union V {
        V() {}
        V(bool v) { VB = v; }
        V(uint32_t v) { VU = v; }
        V(long v) { VI = v; }
        long VI;
        bool VB;
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    void SetSInt32(long v) {
        Flags = (Flags & ~kKindMask) | kInt;
        value = V(v);
    }
    void SetBool(bool v) {
        Flags = (Flags & ~kKindMask) | kBoolean;
        value = V(v);
    }
    void* GetObject() const { return value.VS.p1; }
    void SetUInt32(uint32_t v) {
        Flags = (Flags & ~kKindMask) | kUInt;
        value = V(v);
    }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
namespace Instances { namespace fl_utils {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class ByteArray : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R>
class ThunkFunc0 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
template <class T>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r() {}
    __forceinline ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetSInt32(r);
    }
    VM& vm;
    Value& result;
    T r;
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_21)(long& result);   // Method

// src: PC_PDB_2019 0x14229c5b0
template <>
void ThunkFunc0<Instances::fl_utils::ByteArray, 21, long>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    Instances::fl_utils::ByteArray* self = static_cast<Instances::fl_utils::ByteArray*>(obj.GetObject());
    UnboxArgV0<long> args(vm, result);
    (self->*Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_21)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_21

// @f4 0x14229c620  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_22 {
struct LocalVU {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit LocalVU(uint32_t u) : VUInt(u) {}
};

struct Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = LocalVU(u);
    }
};

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_22;

struct UnboxResult {
    LocalVM* vm;
    Value* result;
    uint32_t val;
    UnboxResult(LocalVM& v, Value& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229c620
void Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_22(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_22.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_22.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_22

// @f4 0x14229c770  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_Timer_long {
struct LocalVU {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit LocalVU(uint32_t u) : VUInt(u) {}
};

struct Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = LocalVU(u);
    }
};

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_Timer_long;

struct UnboxResult {
    LocalVM* vm;
    Value* result;
    uint32_t val;
    UnboxResult(LocalVM& v, Value& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229c770
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_Timer_0(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_Timer_long.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_Timer_long.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_Timer_long

// @f4 0x14229c7e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_23 {
struct LocalVU {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit LocalVU(uint32_t u) : VUInt(u) {}
};

struct Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = LocalVU(u);
    }
};

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_23;

struct UnboxResult {
    LocalVM* vm;
    Value* result;
    uint32_t val;
    UnboxResult(LocalVM& v, Value& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229c7e0
void Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_23(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_23.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_23.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_23

// @f4 0x14229c850  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_Timer_1 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a number through its out-parameter
// and, unless the call raised an exception, stores the number in the result value.

// Scaleform::GFx::NumberUtil::NaN.
double Scaleform_GFx_NumberUtil_NaN();

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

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
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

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

    unsigned Flags;
    void* Bonus;
    VU value;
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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Number
{
    UnboxArgV0Number(VM& vm, Value& result) : _vm(vm), Result(result), r(Scaleform_GFx_NumberUtil_NaN()) {}
    ~UnboxArgV0Number()
    {
        if (!_vm.IsException())
            Result.SetNumber(r);
    }

    VM& _vm;
    Value& Result;
    double r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils {
class Timer : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::Timer::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_Timer_1)(double& result);

// src: PC_PDB_2019 0x14229c850
template <>
void ThunkFunc0<Instances::fl_utils::Timer, 1, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_utils::Timer* obj = static_cast<Instances::fl_utils::Timer*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_Timer_1)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_Timer_1

// @f4 0x14229c8c0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_24 {
struct LocalVU {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit LocalVU(uint32_t u) : VUInt(u) {}
};

struct Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = LocalVU(u);
    }
};

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_24;

struct UnboxResult {
    LocalVM* vm;
    Value* result;
    uint32_t val;
    UnboxResult(LocalVM& v, Value& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229c8c0
void Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_24(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_24.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_24.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_24

// @f4 0x14229c930  Scaleform/gfx/as3/obj/utils/as3_obj_utils_timer.cpp:262
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Timer_MakeClassTraits {
// Memory heap: allocation is the eleventh virtual function.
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
    virtual void* unk50(size_t size, const void* info);
};

struct VM
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    MemoryHeap* heap;
};

struct ClassTraits;
struct EventDispatcher;
struct Class;

extern const char Scaleform_GFx_AS3_fl_utils_TimerCI;
extern const char Scaleform_GFx_AS3_ClassTraits_fl_utils_Timer_vftable;
extern const char Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_vftable;

void Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(ClassTraits* self, VM* machine, const void* classInfo);
void Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(EventDispatcher* self, VM* machine, const void* classInfo);
void Scaleform_GFx_AS3_Class_ctor(Class* self, ClassTraits* classTraits);
void Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(ClassTraits* self, EventDispatcher* instanceTraits);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits(VM* machine)
    {
        Scaleform_GFx_AS3_ClassTraits_fl_events_EventDispatcher_ctor(this, machine, &Scaleform_GFx_AS3_fl_utils_TimerCI);
        vtable = &Scaleform_GFx_AS3_ClassTraits_fl_utils_Timer_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Instance traits of this class.
struct EventDispatcher
{
    const void* vtable;
    uint8_t unk08[0xe8];

    EventDispatcher(VM* machine)
    {
        Scaleform_GFx_AS3_InstanceTraits_fl_events_EventDispatcher_ctor(this, machine, &Scaleform_GFx_AS3_fl_utils_TimerCI);
        vtable = &Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_vftable;
    }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class(ClassTraits* classTraits) { Scaleform_GFx_AS3_Class_ctor(this, classTraits); }

    static void* operator new(size_t size, MemoryHeap* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer
{
    ClassTraits* pointer;

    explicit TraitsPointer(ClassTraits* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer Scaleform_GFx_AS3_ClassTraits_fl_utils_Timer_MakeClassTraits(VM* vm)
{
    MemoryHeap* heap = vm->heap;

    TraitsPointer classTraits(new (heap) ClassTraits(vm));

    EventDispatcher* instanceTraits = new (heap) EventDispatcher(vm);
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(classTraits.pointer, instanceTraits);

    new (heap) Class(classTraits.pointer);
    return classTraits;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_Timer_MakeClassTraits

// @f4 0x14229caa0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_25 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils {
class ByteArray : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_25)(ASString& result);

// src: PC_PDB_2019 0x14229caa0
template <>
void ThunkFunc0<Instances::fl_utils::ByteArray, 25, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_25)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_25

// @f4 0x14229cb10  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_Timer_3 {
struct LocalVU {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit LocalVU(uint32_t u) : VUInt(u) {}
};

struct Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = LocalVU(u);
    }
};

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_Timer_3;

struct UnboxResult {
    LocalVM* vm;
    Value* result;
    uint32_t val;
    UnboxResult(LocalVM& v, Value& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229cb10
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_Timer_3(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_Timer_3.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_Timer_3.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_Timer_3

// @f4 0x14229cb80  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ByteArray_26 {
// src: PC_PDB_2019 0x14229cb80
// Scaleform AS3 thunk for ByteArray method 26 (a uint argument, returning a String): the result starts as the empty
// string and the argument as 0 (converted when given); unless the VM is handling an exception the method is called
// through the thunk's member-function pointer and, again unless it is, the string is assigned to the result value.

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
    Object* GetObject() const { return pObj; }
    void AssignUnsafe(const ASString& v);
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_utils
{
class __multiple_inheritance ByteArray;
}
}

typedef void (Instances::fl_utils::ByteArray::*ByteArrayMethod)(ASString& result, unsigned long a0);
extern ByteArrayMethod Scaleform_GFx_AS3_ThunkFunc1_Method_ByteArray_26;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

inline void BoxArgV(Value& arResult, const ASString& arValue)
{
    arResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(vm.GetStringManager().CreateEmptyString()) {}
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
            argv[0].Convert2UInt32(a0);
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
void ThunkFunc1<Instances::fl_utils::ByteArray, 26, ASString, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
                                                                             const Value& obj, Value& result,
                                                                             unsigned int argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* self = reinterpret_cast<Instances::fl_utils::ByteArray*>(obj.GetObject());
    UnboxArgV1<ASString, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_ByteArray_26)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ByteArray_26

// @f4 0x14229cd90  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_27 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils {
class ByteArray : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_27)(ASString& result);

// src: PC_PDB_2019 0x14229cd90
template <>
void ThunkFunc0<Instances::fl_utils::ByteArray, 27, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_ByteArray_27)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_27

// @f4 0x14229ce00  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_Timer_5 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    unsigned Flags;
    void* Bonus;
    VU value;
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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_utils {
class Timer : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::Timer::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_Timer_5)(bool& result);

// src: PC_PDB_2019 0x14229ce00
template <>
void ThunkFunc0<Instances::fl_utils::Timer, 5, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_utils::Timer*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_Timer_5)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_Timer_5

// @f4 0x14229d120  Scaleform/gfx/as3/as3_marshalling.h:2671
namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_fl_utils_31 {
// Scaleform GFx AS3 method thunk: converts the arguments to the native method's parameter types, stopping at
// the first exception, and unless one was raised calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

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
    enum KindType
    {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(long v) { VInt = v; }
        explicit VU(unsigned long v) { VUInt = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }
    void SetBool(bool v) { SetKind(kBoolean); value2 = VU(v); }
    void SetInt32(long v) { SetKind(kInt); value2 = VU(v); }
    void SetUInt32(unsigned long v) { SetKind(kUInt); value2 = VU(v); }
    void SetNumber(double v) { SetKind(kNumber); value2 = VU(v); }

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value2.VObj; }

    bool Convert2Boolean() const;
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;
    CheckResult Convert2Number(double& result) const;

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    void Scaleform_GFx_AS3_Value_ReleaseInternal();

    unsigned Flags;
    void* Bonus;
    VU value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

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

// The type information of an AS3 class, for coercing values to it.
template <class T>
struct ClassTypeInfo;

inline void Coerce(VM& vm, const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(VM& vm, const Value& v, unsigned long& result) { v.Convert2UInt32(result); }
inline void Coerce(VM& vm, const Value& v, double& result) { v.Convert2Number(result); }
inline void Coerce(VM& vm, const Value& v, bool& result) { result = v.Convert2Boolean(); }

template <class T>
inline void Coerce(VM& vm, const Value& v, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ClassTypeInfo<T>::Get(), coerced, v);
    result = static_cast<T*>(coerced.GetObject());
}

template <class T>
inline T DefaultArg() { return T(); }

// Converted arguments of a native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(DefaultArg<A0>())
    {
        if (argc > 0)
            Coerce(vm, argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

template <class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<A0>
{
    UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV1<A0>(vm, result, argc, argv), a1(DefaultArg<A1>())
    {
        if (!vm.IsException() && argc > 1)
            Coerce(vm, argv[1], a1);
    }

    A1 a1;
};

template <class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<A0, A1>
{
    UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV2<A0, A1>(vm, result, argc, argv), a2(DefaultArg<A2>())
    {
        if (!vm.IsException() && argc > 2)
            Coerce(vm, argv[2], a2);
    }

    A2 a2;
};

template <class A0, class A1, class A2, class A3>
struct UnboxArgV4 : UnboxArgV3<A0, A1, A2>
{
    UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV3<A0, A1, A2>(vm, result, argc, argv), a3(DefaultArg<A3>())
    {
        if (!vm.IsException() && argc > 3)
            Coerce(vm, argv[3], a3);
    }

    A3 a3;
};

template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1, class A2, class A3>
struct ThunkFunc4
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

double Scaleform_GFx_NumberUtil_NaN();

inline void ReturnValue(Value& result, bool v) { result.SetBool(v); }
inline void ReturnValue(Value& result, long v) { result.SetInt32(v); }
inline void ReturnValue(Value& result, unsigned long v) { result.SetUInt32(v); }
inline void ReturnValue(Value& result, double v) { result.SetNumber(v); }

template <class R>
inline R DefaultResult() { return R(); }
template <>
inline double DefaultResult<double>() { return Scaleform_GFx_NumberUtil_NaN(); }

// Holds a native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class R>
struct UnboxArgR0
{
    UnboxArgR0(VM& vm, Value& result) : _vm(vm), Result(result), r(DefaultResult<R>()) {}
    ~UnboxArgR0()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    R r;
};

template <class R, class A0>
struct UnboxArgR1 : UnboxArgR0<R>
{
    UnboxArgR1(VM& vm, Value& result, unsigned argc, const Value* argv) : UnboxArgR0<R>(vm, result), a0(DefaultArg<A0>())
    {
        if (argc > 0)
            Coerce(vm, argv[0], a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgR2 : UnboxArgR1<R, A0>
{
    UnboxArgR2(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgR1<R, A0>(vm, result, argc, argv), a1(DefaultArg<A1>())
    {
        if (!vm.IsException() && argc > 1)
            Coerce(vm, argv[1], a1);
    }

    A1 a1;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgR3 : UnboxArgR2<R, A0, A1>
{
    UnboxArgR3(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgR2<R, A0, A1>(vm, result, argc, argv), a2(DefaultArg<A2>())
    {
        if (!vm.IsException() && argc > 2)
            Coerce(vm, argv[2], a2);
    }

    A2 a2;
};

namespace Instances { namespace fl_utils {
class ByteArray : public AS3::Object
{
};
}}

}}}

extern const Scaleform::GFx::AS3::TypeInfo Scaleform_GFx_AS3_fl_utils_ByteArrayTI;

namespace Scaleform { namespace GFx { namespace AS3 {

template <>
struct ClassTypeInfo<Instances::fl_utils::ByteArray>
{
    static const TypeInfo& Get() { return Scaleform_GFx_AS3_fl_utils_ByteArrayTI; }
};

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*Scaleform_GFx_AS3_ThunkFunc3_Method_fl_utils_31)(Value& result, Instances::fl_utils::ByteArray* a0, unsigned long a1, unsigned long a2);

// src: PC_PDB_2019 0x14229d120
template <>
void ThunkFunc3<Instances::fl_utils::ByteArray, 31, const Value, Instances::fl_utils::ByteArray*, unsigned long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
    unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV3<Instances::fl_utils::ByteArray*, unsigned long, unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*Scaleform_GFx_AS3_ThunkFunc3_Method_fl_utils_31)(args.Result, args.a0, args.a1, args.a2);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc3_Func_fl_utils_31

// @f4 0x14229d250  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_ByteArray_1_ulong {
struct LocalVU {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit LocalVU(uint32_t u) : VUInt(u) {}
};

struct Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = LocalVU(u);
    }
};

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_ByteArray_1_ulong;

struct UnboxResult {
    LocalVM* vm;
    Value* result;
    uint32_t val;
    UnboxResult(LocalVM& v, Value& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229d250
void Scaleform_GFx_AS3_ThunkFunc0_Func_ByteArray_1(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_ByteArray_1_ulong.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_ByteArray_1_ulong.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_ByteArray_1_ulong

// @f4 0x14229d350  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Classes_fl_utils_ByteArray_2 {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct Value;
struct ASString;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* val, CheckResult* cr, ASString& out);
extern void Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_utils(void* unbox);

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
struct ByteArray : BaseA, BaseB {};

typedef void (ByteArray::*MethodPtr)(SPtr&, const ASString&);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_fl_utils_ByteArray_2;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    void* r;

    __forceinline UnboxBase(LocalVM& v, Value& res)
        : vm(&v), result(&res), r(0) {}
};
struct UnboxArgV1 : UnboxBase {
    ASStringNode* a1Node;

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const ASString& d1)
        : UnboxBase(v, res), a1Node(d1.pNode) {
        ++a1Node->refCount;
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                ASStringNode* nn = &a1Node->pManager->nullNode;
                ++nn->refCount;
                ASStringNode* old = a1Node;
                if (--old->refCount == 0) {
                    Scaleform_GFx_ASStringNode_ReleaseNode(old);
                }
                a1Node = nn;
            } else {
                CheckResult cr;
                Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv[0], &cr, *(ASString*)&a1Node);
            }
        }
    }
    __forceinline ~UnboxArgV1() {
        Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_utils(this);
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x14229d350
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    ByteArray* obj = (ByteArray*)_this.value.vptr.p1;
    ASString def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV1 args(vm, result, argc, argv, def1);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc1_Method_Classes_fl_utils_ByteArray_2)(*(SPtr*)&args.r, *(const ASString*)&args.a1Node);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Classes_fl_utils_ByteArray_2

// @f4 0x14229d560  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_ByteArray_35 {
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

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                ASString _0;
                ASString _1;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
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

                ASString _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                ASString _1;
            };

            // the AS3 argument unboxing (out of line at 0x1421c1f90)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            struct ThunkInfo;

            namespace Instances
            {
                namespace fl_events
                {
                    // stand-in for the dispatcher base
                    class EventDispatcher
                    {
                    public:
                        void* unk00;
                    };
                }

                namespace fl_utils
                {
                    // stand-in for the second base (the data input/output interface)
                    class DataIOBase
                    {
                    public:
                        void* unk00;
                    };

                    class ByteArray : public fl_events::EventDispatcher, public DataIOBase
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1>
            struct ThunkFunc2
            {
                typedef void (T::*TMethod)(R&, A0, A1);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };

        }
    }
}

// ByteArray's method 35 (bound by the thunk table)
extern "C" const Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray, 35, const Scaleform::GFx::AS3::Value, const Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&>::TMethod Scaleform_GFx_AS3_ThunkFunc2_Method_ByteArray_35;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc2<Instances::fl_utils::ByteArray, 35, const Value, const ASString&, const ASString&>::TMethod& ThunkFunc2<Instances::fl_utils::ByteArray, 35, const Value, const ASString&, const ASString&>::GetMethod()
            {
                return Scaleform_GFx_AS3_ThunkFunc2_Method_ByteArray_35;
            }

            // src: PC_PDB_2019 0x14229d560
            template <typename T, int N, typename R, typename A0, typename A1>
            void ThunkFunc2<T, N, R, A0, A1>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                T* obj = static_cast<T*>(_this.GetObject());
                StringManager& sm = vm.GetStringManager();
                DefArgs2<A0, A1> def_ags(sm.CreateEmptyString(), sm.CreateEmptyString());
                UnboxArgV2<R, A0, A1> args(vm, result, argc, argv, def_ags);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.Result, args._0, args._1);
            }

            template void ThunkFunc2<Instances::fl_utils::ByteArray, 35, const Value, const ASString&, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_ByteArray_35

// @f4 0x14229d760  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ByteArray_36 {
struct Value;

extern "C" {
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* v);
void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* v);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v);
const Value& Scaleform_GFx_AS3_Value_GetUndefined();
}

struct VU {
    uint64_t lo;
    uint64_t hi;
};

struct Value {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                Scaleform_GFx_AS3_Value_AddRefWeakRef(&other);
            } else {
                Scaleform_GFx_AS3_Value_AddRefInternal(&other);
            }
        }
    }
    ~Value();
};

Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr {
    void (*fn)(void*, Value&, const Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_ByteArray_36;

static inline Value GetDef() {
    return Scaleform_GFx_AS3_Value_GetUndefined();
}

static inline const Value& PassRef(const Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Value* result;

    UnboxArgV0(LocalVM& v, Value& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1 : public UnboxArgV0 {
    const Value* v1;

    UnboxArgV1(LocalVM& vm, Value& r, uint32_t argc, const Value* argv, const Value& def)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14229d760
void Scaleform_GFx_AS3_ThunkFunc1_Func_ByteArray_36(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result,
    uint32_t argc,
    const Value* argv
) {
    void* obj = ti.obj;
    Value def_ags(PassRef(GetDef()));
    UnboxArgV1 args(vm, result, argc, argv, def_ags);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_ByteArray_36.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_ByteArray_36.fn(self, *args.result, *args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ByteArray_36

// @f4 0x14229d980  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ByteArray_39 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x14229d980)

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint64_t f0;
    uint8_t* pManager;
    uint64_t f10;
    uint32_t RefCount;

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

    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ASString(const ASString& o) : pNode(o.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value {
public:
    uint32_t Flags;
    uint32_t FlagsHi;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
};
}
}
}

struct StringManager {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner {
    uint64_t f0[65];
    StringManager* StringMgr;
};
struct LocalVM {
    uint64_t f0[2];
    VMInner* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_ByteArray_39;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg(LocalVM& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
        : vm(&v), result(&r), arg(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1f;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(arg.pNode->pManager + 0x68);
                arg.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(arg);
            }
        }
    }
};

struct ASStringEmpty {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty() { pNode->Release(); }
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_ByteArray_39(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_ByteArray_39.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_ByteArray_39.fn(self, *args.result, args.arg);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ByteArray_39

// @f4 0x14229da80  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_ByteArray_ulong {
struct LocalVU {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit LocalVU(uint32_t u) : VUInt(u) {}
};

struct Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = LocalVU(u);
    }
};

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_ByteArray_ulong;

struct UnboxResult {
    LocalVM* vm;
    Value* result;
    uint32_t val;
    UnboxResult(LocalVM& v, Value& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229da80
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_ByteArray_0(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_ByteArray_ulong.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_utils_ByteArray_ulong.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_utils_ByteArray_ulong

// @f4 0x14229daf0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ByteArray_40 {
struct Value;

extern "C" {
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* v);
void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* v);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v);
const Value& Scaleform_GFx_AS3_Value_GetUndefined();
}

struct VU {
    uint64_t lo;
    uint64_t hi;
};

struct Value {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                Scaleform_GFx_AS3_Value_AddRefWeakRef(&other);
            } else {
                Scaleform_GFx_AS3_Value_AddRefInternal(&other);
            }
        }
    }
    ~Value();
};

Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr {
    void (*fn)(void*, Value&, const Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_ByteArray_40;

static inline Value GetDef() {
    return Scaleform_GFx_AS3_Value_GetUndefined();
}

static inline const Value& PassRef(const Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Value* result;

    UnboxArgV0(LocalVM& v, Value& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1 : public UnboxArgV0 {
    const Value* v1;

    UnboxArgV1(LocalVM& vm, Value& r, uint32_t argc, const Value* argv, const Value& def)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14229daf0
void Scaleform_GFx_AS3_ThunkFunc1_Func_ByteArray_40(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result,
    uint32_t argc,
    const Value* argv
) {
    void* obj = ti.obj;
    Value def_ags(PassRef(GetDef()));
    UnboxArgV1 args(vm, result, argc, argv, def_ags);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_ByteArray_40.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_ByteArray_40.fn(self, *args.result, *args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ByteArray_40

// @f4 0x14229dc30  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ByteArray_41 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x14229dc30)

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint64_t f0;
    uint8_t* pManager;
    uint64_t f10;
    uint32_t RefCount;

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

    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ASString(const ASString& o) : pNode(o.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value {
public:
    uint32_t Flags;
    uint32_t FlagsHi;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
};
}
}
}

struct StringManager {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner {
    uint64_t f0[65];
    StringManager* StringMgr;
};
struct LocalVM {
    uint64_t f0[2];
    VMInner* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct MemberFnPtr {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_ByteArray_41;

struct UnboxArg {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg(LocalVM& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
        : vm(&v), result(&r), arg(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1f;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(arg.pNode->pManager + 0x68);
                arg.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(arg);
            }
        }
    }
};

struct ASStringEmpty {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty() { pNode->Release(); }
};

void Scaleform_GFx_AS3_ThunkFunc1_Func_ByteArray_41(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_ByteArray_41.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_ByteArray_41.fn(self, *args.result, args.arg);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_ByteArray_41

// @f4 0x14229e8d0  Scaleform/kernel/sf_hash.h:567
namespace ns_Scaleform_HashSetBase_Iterator_RemoveAlt_HashNode {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};
template <class T, int SID> struct AllocatorDH {};

class String {
public:
    struct DataDesc {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };
    uintptr_t HeapTypeBits;

    __forceinline DataDesc* GetData() const {
        return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<uintptr_t>(3));
    }
    __forceinline uint64_t GetSize() const {
        return GetData()->Size & 0x7fffffffffffffffULL;
    }
    __forceinline const char* ToCStr() const {
        return GetData()->Data;
    }
    static uint64_t BernsteinHashFunctionCIS(const void* pdataIn, uint64_t size, uint64_t seed);
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    __forceinline void Clear() { Value.~T(); NextInChain = -2; }

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    void Clear();

    bool IsEmpty() const { return NextInChain == -2; }
    bool IsEndOfChain() const { return NextInChain == -1; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    HashNode(const HashNode& src);
    template <class K>
    static uint64_t CalcHash(const K& src);
    template <class K>
    bool operator==(const K& src) const;

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {
        template <class K>
        __forceinline uint64_t operator()(const K& data) const {
            return HashF()(data);
        }
    };
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    __forceinline Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    void RemoveAlt(const K& key);

    struct Iterator {
        HashSetBase* pHash;
        int64_t Index;

        template <class K>
        void RemoveAlt(const K& key);
    };
};

namespace GFx {
namespace AS3 {
class Value {
public:
    uint64_t unk00[4];
    struct HashFunctor {};
};
}
}
}

typedef Scaleform::HashNode<Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Value::HashFunctor> NodeT;
typedef Scaleform::HashsetCachedNodeEntry<NodeT, NodeT::NodeHashF> EntryT;
struct AltHashF_T {
    __forceinline uint64_t operator()(const NodeT& n) const {
        return NodeT::CalcHash(n);
    }
};
typedef Scaleform::HashSetBase<NodeT, NodeT::NodeHashF, NodeT::NodeAltHashF, Scaleform::AllocatorLH<Scaleform::GFx::AS3::Value, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x14229e8d0
template <>
template <>
void TargetHashSet::Iterator::RemoveAlt<NodeT >(const NodeT& key)
{
    TargetHashSet* ph = pHash;
    uint64_t hashValue = AltHashF_T()(key);
    int64_t index = hashValue & ph->pTable->SizeMask;

    EntryT* e = &ph->E(index);

    if (e->IsEmpty() || (e->GetCachedHash(ph->pTable->SizeMask) != static_cast<uint64_t>(index)))
        return;

    int64_t naturalIndex = index;
    int64_t prevIndex = -1;

    while ((e->GetCachedHash(ph->pTable->SizeMask) != static_cast<uint64_t>(naturalIndex)) || !(e->Value == key)) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1)
            return;
        e = &ph->E(index);
    }

    if (index == Index) {
        if (naturalIndex == index) {
            if (!e->IsEndOfChain()) {
                EntryT* nextEntry = &ph->E(e->NextInChain);
                e->Clear();
                new (e) EntryT(*nextEntry);
                Index--;
                e = nextEntry;
            }
        } else {
            ph->E(prevIndex).NextInChain = e->NextInChain;
        }

        e->Clear();
        ph->pTable->EntryCount--;
    }
}
}   // namespace ns_Scaleform_HashSetBase_Iterator_RemoveAlt_HashNode

// @f4 0x14229ea00  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_AS3_Value_HashFunctor {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = &data;
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) {
        if (p) {
            p->AddRef();
        }
        pObject = p;
    }
    __forceinline Ptr(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        pObject = o.pObject;
    }
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K> __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    HashNode(const HashNode& src);
    __forceinline HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond) {}
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
    void ReleaseNode();
    __forceinline void AddRef() { ++RefCount; }
    __forceinline void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};
class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(const ASString& s) : pNode(s.pNode) { pNode->AddRef(); }
    __forceinline ASString& operator=(const ASString& s) {
        ASStringNode* p = s.pNode;
        p->AddRef();
        pNode->Release();
        pNode = p;
        return *this;
    }
};
struct ASStringHashFunctor {
    __forceinline uint64_t operator()(const ASString& s) const {
        return s.pNode->HashFlags;
    }
};
namespace AS3 {
class Value {
public:
    uint8_t unk00[0x20];
    void Assign(const Value& o);
    __forceinline Value& operator=(const Value& o) { Assign(o); return *this; }
    struct HashFunctor {};
};
class Object {
public:
    struct DynAttrsKey {
        uint32_t Flags;
        uint32_t unk04;
        ASString Name;
        struct HashFunctor {};
    };
};
}}

typedef GFx::AS3::Value ValItem;
typedef HashNode<ValItem, ValItem, ValItem::HashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<ValItem, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x14229ea00
template <>
template <>
void TargetHashSet::add<ValT >(void* pmemAddr, const ValT& key, uint64_t hashValue)
{
    CheckExpand(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);
        uint64_t mainIndex = naturalEntry->GetCachedHash(pTable->SizeMask);

        if (mainIndex == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = mainIndex;
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_add_AS3_Value_HashFunctor

// @f4 0x14229eb70  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_Value_HashFunctor_NodeRef {
namespace Scaleform {

template <class T, int SID> struct AllocatorLH {};
template <class T, int SID> struct AllocatorGH {};

class String {
protected:
    struct NoInit {};
    __forceinline String(NoInit) {}
public:
    uintptr_t HeapTypeBits;
    String(const String& src);
    void operator=(const String& src);
    struct NoCaseHashFunctor {};
};

class StringLH : public String {
private:
    void CopyConstructHelper(const String& src);
public:
    __forceinline StringLH(const String& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline StringLH(const StringLH& src) : String(NoInit()) {
        CopyConstructHelper(src);
    }
    __forceinline void operator=(const String& src) {
        String::operator=(src);
    }
    __forceinline void operator=(const StringLH& src) {
        String::operator=(src);
    }
};

template <class T>
class IdentityHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        return reinterpret_cast<uint64_t>(data);
    }
};

template <class T>
class FixedSizeHash {
public:
    __forceinline uint64_t operator()(const T& data) const {
        const uint8_t* p = &data;
        uint64_t h = 5381;
        uint64_t n = sizeof(T);
        while (n > 0) {
            h = h * 65599 + p[--n];
        }
        return h;
    }
};

template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) {
        if (p) {
            p->AddRef();
        }
        pObject = p;
    }
    __forceinline Ptr(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        pObject = o.pObject;
    }
    __forceinline ~Ptr() {
        if (pObject) {
            pObject->Release();
        }
    }
    __forceinline Ptr& operator=(const Ptr& o) {
        if (o.pObject) {
            o.pObject->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline Ptr& operator=(T* p) {
        if (p) {
            p->AddRef();
        }
        if (pObject) {
            pObject->Release();
        }
        pObject = p;
        return *this;
    }
};

template <class T, class HashF>
class HashsetCachedEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K> __forceinline HashsetCachedEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedEntry(const HashsetCachedEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class T, class HashF>
class HashsetNodeEntry {
public:
    int64_t NextInChain;
    T Value;

    template <class K>
    __forceinline HashsetNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetNodeEntry(const HashsetNodeEntry& e) : NextInChain(e.NextInChain), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t maskValue) const { return HashF()(Value) & maskValue; }
    void SetCachedHash(uint64_t) {}
};

template <class T, class HashF>
class HashsetCachedNodeEntry {
public:
    int64_t NextInChain;
    uint64_t HashValue;
    T Value;

    template <class K>
    __forceinline HashsetCachedNodeEntry(const K& key, int64_t next) : NextInChain(next), Value(key) {}
    __forceinline HashsetCachedNodeEntry(const HashsetCachedNodeEntry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}

    bool IsEmpty() const { return NextInChain == -2; }
    uint64_t GetCachedHash(uint64_t) const { return HashValue; }
    void SetCachedHash(uint64_t hashValue) { HashValue = hashValue; }
};

template <class C, class U, class HashF>
struct HashNode {
    struct NodeRef {
        const C* pFirst;
        const U* pSecond;
    };

    C First;
    U Second;

    HashNode(const HashNode& src);
    HashNode(const NodeRef& src);
    __forceinline void operator=(const NodeRef& src) { First = *src.pFirst; Second = *src.pSecond; }

    struct NodeHashF {
        __forceinline uint64_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    TableType* pTable;

    Entry& E(uint64_t index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    void CheckExpand(void* pmemAddr);

private:
    void setRawCapacity(void* pheapAddr, uint64_t newSize);

    __forceinline void checkExpandInline(void* pmemAddr) {
        if (pTable == 0) {
            setRawCapacity(pmemAddr, 8);
        } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
            setRawCapacity(pmemAddr, (pTable->SizeMask + 1) * 2);
        }
    }

    template <class K>
    void add(void* pmemAddr, const K& key, uint64_t hashValue);
};

namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    uint32_t HashFlags;
    void ReleaseNode();
    __forceinline void AddRef() { ++RefCount; }
    __forceinline void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};
class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(const ASString& s) : pNode(s.pNode) { pNode->AddRef(); }
    __forceinline ASString& operator=(const ASString& s) {
        ASStringNode* p = s.pNode;
        p->AddRef();
        pNode->Release();
        pNode = p;
        return *this;
    }
};
struct ASStringHashFunctor {
    __forceinline uint64_t operator()(const ASString& s) const {
        return s.pNode->HashFlags;
    }
};
namespace AS3 {
class Value {
public:
    uint8_t unk00[0x20];
    void Assign(const Value& o);
    __forceinline Value& operator=(const Value& o) { Assign(o); return *this; }
    struct HashFunctor {};
};
class Object {
public:
    struct DynAttrsKey {
        uint32_t Flags;
        uint32_t unk04;
        ASString Name;
        struct HashFunctor {};
    };
};
}}

typedef GFx::AS3::Value ValItem;
typedef HashNode<ValItem, ValItem, ValItem::HashFunctor> ValT;
typedef HashsetCachedNodeEntry<ValT, ValT::NodeHashF> EntryT;
typedef HashSetBase<ValT, ValT::NodeHashF, ValT::NodeAltHashF, AllocatorLH<ValItem, 2>, EntryT> TargetHashSet;

// src: PC_PDB_2019 0x14229eb70
template <>
template <>
void TargetHashSet::add<ValT::NodeRef >(void* pmemAddr, const ValT::NodeRef& key, uint64_t hashValue)
{
    checkExpandInline(pmemAddr);

    hashValue &= pTable->SizeMask;
    uint64_t index = hashValue;
    pTable->EntryCount++;

    EntryT* naturalEntry = &E(index);

    if (naturalEntry->IsEmpty()) {
        new (naturalEntry) EntryT(key, -1);
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());

        EntryT* blankEntry = &E(blankIndex);
        uint64_t mainIndex = naturalEntry->GetCachedHash(pTable->SizeMask);

        if (mainIndex == index) {
            new (blankEntry) EntryT(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            int64_t collidedIndex = mainIndex;
            for (;;) {
                EntryT* e = &E(collidedIndex);
                if (e->NextInChain == static_cast<int64_t>(index)) {
                    new (blankEntry) EntryT(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }

    naturalEntry->SetCachedHash(hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_add_Value_HashFunctor_NodeRef

// @f4 0x14229f130  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_utils_ByteArray_ASString {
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

template <class A1>
struct DefArgs1 {
    ASString a1;
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    SPtr<Instances::fl_utils::ByteArray> res; UnboxResult(VM& v, Value& r) : vm(v), result(r), res() {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    ASString a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def);
};

// src: PC_PDB_2019 0x14229f130
template <class R, class A1>
UnboxArgV1<R, A1>::UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def)
    : UnboxResult<R>(v, r), a1(def.a1) {
    if (argc > 0) {
        if (argv[0].IsNull()) {
            a1.AssignNode(&a1.pNode->pManager->NullNode);
        } else {
            argv[0].Convert2String(a1);
        }
    }
}

template UnboxArgV1<SPtr<Instances::fl_utils::ByteArray>, const ASString&>::UnboxArgV1(
    VM&, Value&, unsigned int, const Value*, const DefArgs1<const ASString&>&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_utils_ByteArray_ASString

// @f4 0x14229f850
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_utils_ByteArray_ASString {
// src: PC_PDB_2019 0x14229f850
// Scaleform AS3 UnboxArgV1<SPtr<ByteArray>, const ASString&>'s destructor: drops the unboxed string argument,
// then (unless the VM is handling an exception) boxes the returned display object into the result value, and
// finally drops the returned pointer.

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

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef() { RefCount = (RefCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl_utils
{
class ByteArray : public Object
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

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
    void AssignUnsafe(Object* apObject);   // stores the object into the value
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AssignUnsafe(value.pObject);
}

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

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    ~UnboxArgV1();

    typename UnboxClean<A0>::type a0;
};

template <>
UnboxArgV1<SPtr<Instances::fl_utils::ByteArray>, const ASString&>::~UnboxArgV1()
{
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_utils_ByteArray_ASString

// @f4 0x1422a0340
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_scalar_deleting_dtor {
namespace Scaleform {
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
    virtual void v11();
    virtual void Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    virtual ~RefCountBaseGC();
    void Release() const {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    mutable uint32_t RefCount;   // 20
};
template <class T>
class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* pObject;
};
namespace InstanceTraits { class Traits : public RefCountBaseGC<328> {}; }
class Traits {
public:
    virtual ~Traits();
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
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
};
namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    SPtr<InstanceTraits::Traits> ITraits;   // c8
};
namespace fl { class Object : public ClassTraits::Traits {}; }
namespace fl_utils {
class IDataOutput : public fl::Object {
public:
    void* Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_scalar_deleting_dtor(unsigned flags);   // vector deleting destructor
};
}
}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422a0340
void* ClassTraits::fl_utils::IDataOutput::Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_scalar_deleting_dtor(unsigned flags) {
    this->IDataOutput::~IDataOutput();
    if (flags & 1)
        AS3::Traits::operator delete(this);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_utils_IDataOutput_scalar_deleting_dtor

// @f4 0x1422a0d80  Scaleform/gfx/as3/obj/utils/as3_obj_utils_proxy.cpp:264
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_DeleteProperty {
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void *), Scaleform_GFx_AS3_Value_ReleaseInternal(void *);
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
  bool Result;

public:
  CheckResult(bool b) : Result(b) {}
  operator bool() const { return Result; }
};
class Object;

class Value {
public:
  unsigned long Flags;
  void *Bonus;
  union {
    Object *object;
    void *words[2];
  } value;
  Value() : Flags(0), Bonus(0) {}

  bool Convert2Boolean() const;
  void Swap(Value &);
  ~Value() {
    if (static_cast<int>(Flags & 31) > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
      else
        Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
  }
};
extern Value Scaleform_GFx_AS3_Value_ctor_Object(Object *);
class AbsoluteIndex {
public:
  __int64 index;
  AbsoluteIndex(long i) : index(i) {}
};
class VTable {
public:
  Value GetValue(AbsoluteIndex) const;
};
class VM {
public:
  char state[168];
  bool Exception;

private:
  void ExecuteInternalUnsafe(const Value &, const Value &, Value &, unsigned,
                             const Value *, bool);

public:
  void Execute(const Value &func, const Value &obj, Value &result,
               unsigned count, const Value *args) {
    Value temp;
    ExecuteInternalUnsafe(func, obj, temp, count, args, false);
    temp.Swap(result);
  }
};
class Traits {
public:
  char traitsData[128];
  VM *pVM;
  VTable &GetVT() const;
};
class Multiname;
class Object {
public:
  virtual ~Object();
  char objectData[32];
  Traits *pTraits;
  char slotData[16];
  CheckResult DeleteDynamicSlotValuePair(const Multiname &);
};
namespace Instances {
namespace fl_utils {
class Proxy : public Object {
public:
  long callPropertyInd, deletePropertyInd;

protected:
  long GetMethodInd(const char *) const;
  CheckResult MakeName(const Multiname &, Value &) const;

protected:
  virtual CheckResult DeleteProperty(const Multiname &);
};
// src: PC_PDB_2019 0x1422a0d80
CheckResult Proxy::DeleteProperty(const Multiname &prop_name) {
  bool success = true;
  if (!DeleteDynamicSlotValuePair(prop_name)) {
    VM &vm = *pTraits->pVM;
    if (deletePropertyInd < 0)
      deletePropertyInd = GetMethodInd("deleteProperty");
    Value funct = pTraits->GetVT().GetValue(deletePropertyInd), result, name;
    if (!MakeName(prop_name, name))
      return false;
    vm.Execute(funct, Scaleform_GFx_AS3_Value_ctor_Object(this), result, 1, &name);
    if (vm.Exception)
      return false;
    success = result.Convert2Boolean();
  }
  return success;
}
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_DeleteProperty

// @f4 0x1422a10d0  Scaleform/gfx/as3/obj/utils/as3_obj_utils_timer.cpp:168
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_ExecuteEvent {
namespace Scaleform {
namespace GFx {

class ASString { public: void* pNode; };

namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x20];
public:
    uint32_t RefCount;
};

class VM;

namespace Instances {

namespace fl {
class Object;
}
}

template <class T>
class SPtr
{
public:
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((uintptr_t)p & 1)
                pObject = (T*)((uintptr_t)p - 1);
            else if (p->RefCount & 0x3FFFFF)
            {
                p->RefCount = p->RefCount - 1;
                p->ReleaseInternal();
            }
        }
    }
    SPtr& SetPtr(T* p) throw();
    T* pObject;
};

struct Builtins { char pad[0x288]; ASString timer; ASString timerComplete; };
class VM { public: char pad[0x2d0]; Builtins* pBuiltins; };
struct Traits { char pad[0x80]; VM* pVM; };

namespace Instances {

namespace fl {
class Object : public RefCountBaseGC<328>
{
public:
    char pad2[4];
    Traits* pTraits;
};
}

namespace fl_events {

class Event : public fl::Object { public: char pad3[0x50 - 0x30]; };

class TimerEvent : public Event
{
public:
    SPtr<fl::Object> Target;
};

class EventDispatcher : public fl::Object
{
public:
    char pad4[0x58 - 0x30];
protected:
    bool DispatchSingleEvent(Event* e, bool capture);
};

}

namespace fl_utils {

struct IntervalTimer { char pad[0x50]; int CurrentCount; };

class Timer : public fl_events::EventDispatcher
{
public:
    int RepeatCount;
    int CurrentCount;
    double Delay;
    IntervalTimer* pCoreTimer;
    void ExecuteEvent();
protected:
    SPtr<fl_events::TimerEvent> CreateTimerEventObject(const ASString& type);
};

// src: PC_PDB_2019 0x1422a10d0
void Timer::ExecuteEvent()
{
    CurrentCount = pCoreTimer->CurrentCount;
    VM* vm = pTraits->pVM;
    SPtr<fl_events::TimerEvent> efe = CreateTimerEventObject(vm->pBuiltins->timer);
    efe.pObject->Target.SetPtr(this);
    DispatchSingleEvent(efe.pObject, false);
    if (CurrentCount >= RepeatCount)
    {
        SPtr<fl_events::TimerEvent> efe2 = CreateTimerEventObject(vm->pBuiltins->timerComplete);
        efe2.pObject->Target.SetPtr(this);
        DispatchSingleEvent(efe2.pObject, false);
    }
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Timer_ExecuteEvent

// @f4 0x1422a11c0  Scaleform/gfx/as3/obj/utils/as3_obj_utils_proxy.cpp:300
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_ExecutePropertyUnsafe {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

template <typename T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}

    T* GetPtr() const { return pV; }
    T* operator->() const { return pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t Size;
    uint32_t HashFlags;
};

class ASString {
public:
    ~ASString() {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class VM;
class Traits;
class VTable;
class Object;
class Multiname;
class SlotInfo;
class Value;

namespace Instances {
namespace fl {
class Array;
}
namespace fl_utils {
class Proxy;
}
}

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}

    operator bool() const { return Result; }

private:
    bool Result;
};

class AbsoluteIndex {
public:
    explicit AbsoluteIndex(SPInt ind) : Index(ind) {}

    SPInt Index;
};

extern "C" {
void Scaleform_GFx_AS3_Value_ctor_Object(Value* self, Object* v);
void Scaleform_GFx_AS3_Value_PickUnsafe_Object(Value* self, void* v);
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kThunkFunction = 6,
        kThunkClosure = 7,
        kVTableInd = 8,
        kVTableIndClosure = 9,
        kString = 10,
        kFunction = 11,
        kObject = 12,
        kClass = 13,
        kNamespace = 14,
        kMethodClosure = 15
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        void* VPtr;
        Object* VObj;
        ASStringNode* VStr;
        uint64_t Raw0;
    };

    Value() : Flags(kUndefined) {
        Bonus.pWeakProxy = NULL;
    }

    Value(Object* v) {
        Scaleform_GFx_AS3_Value_ctor_Object(this, v);
    }

    ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1Fu);
    }

    bool IsWeakRef() const {
        return (Flags & 0x200u) != 0;
    }

    bool IsNull() const {
        const KindType k = GetKind();
        return ((k >= kObject && k <= kMethodClosure) || k == kString) && value.VObj == NULL;
    }

    bool IsUndefined() const {
        return GetKind() == kUndefined;
    }

    bool IsNullOrUndefined() const {
        return IsUndefined() || IsNull();
    }

    template <typename T>
    void PickUnsafe(Pickable<T> v) {
        Scaleform_GFx_AS3_Value_PickUnsafe_Object(this, v.GetPtr());
    }

    void Swap(Value& other);

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    Extra Bonus;
    VU value;
    uint64_t AuxValue;
};

namespace Impl {

class SparseArray {
public:
    void Append(unsigned int argc, const Value* argv);
};

}  // namespace Impl

class SlotInfo {
public:
    CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;
};

class VTable {
public:
    Value GetValue(AbsoluteIndex ind) const;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }
    VTable& GetVT() const;

    uint64_t BaseField0;
    uint64_t BaseField1;
    uint64_t BaseField2;
    uint64_t BaseField3;
    uint64_t BaseField4;
    uint64_t BaseField5;
    uint64_t BaseField6;
    uint64_t BaseField7;
    uint64_t BaseField8;
    uint64_t BaseField9;
    uint64_t BaseField10;
    uint64_t BaseField11;
    uint64_t BaseField12;
    uint64_t BaseField13;
    uint64_t BaseField14;
    uint64_t BaseField15;
    VM* pVM;
};

class VM {
public:
    enum ErrorID {
        eCallOfNonFunctionError = 1006
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    bool IsException() const { return HandleException; }

    void ThrowUninitializedError(const Error& e);
    Pickable<Instances::fl::Array> MakeArray() const;

private:
    friend class Instances::fl_utils::Proxy;

    void ExecuteInternalUnsafe(
        const Value& funct,
        const Value& _this,
        Value& result,
        unsigned int argc,
        const Value* argv,
        bool discard_result);

    uint64_t VMField0;
    uint64_t VMField1;
    uint64_t VMField2;
    uint64_t VMField3;
    uint64_t VMField4;
    uint64_t VMField5;
    uint64_t VMField6;
    uint64_t VMField7;
    uint64_t VMField8;
    uint64_t VMField9;
    uint64_t VMField10;
    uint64_t VMField11;
    uint64_t VMField12;
    uint64_t VMField13;
    uint64_t VMField14;
    uint64_t VMField15;
    uint64_t VMField16;
    uint64_t VMField17;
    uint64_t VMField18;
    uint64_t VMField19;
    uint64_t VMField20;
    bool HandleException;
};

const SlotInfo* FindFixedSlot(
    VM& vm,
    const Traits& t,
    const Multiname& mn,
    UPInt& index,
    Object* obj);

class GASRefCountBase {
public:
    virtual ~GASRefCountBase();

    uint64_t RefCountAndFlags;
    void* pRCC;
    uint64_t AllocNode;
    uint64_t AllocNode2;
};

class Object : public GASRefCountBase {
public:
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }

    Traits* pTraits;
    uint64_t DynAttrs0;
    uint64_t DynAttrs1;
};

namespace Instances {

namespace fl {

class Object : public AS3::Object {
public:
};

class Array : public fl::Object {
public:
    void Append(unsigned int argc, const Value* argv) {
        SA.Append(argc, argv);
    }

    Impl::SparseArray SA;
};

}  // namespace fl

namespace fl_utils {

class Proxy : public Instances::fl::Object {
protected:
    virtual CheckResult ExecutePropertyUnsafe(
        const Multiname& prop_name,
        Value& result,
        unsigned int argc,
        const Value* argv);

    long GetMethodInd(const char* name) const;
    CheckResult MakeName(const Multiname& prop_name, Value& value) const;

    long callPropertyInd;
    long deletePropertyInd;
    long getDescendantsInd;
    long getPropertyInd;
    long hasPropertyInd;
    long isAttributeInd;
    long nextNameInd;
    long nextNameIndexInd;
    long nextValueInd;
    long setPropertyInd;
};

}  // namespace fl_utils
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x1422a11c0
Scaleform::GFx::AS3::CheckResult
Scaleform::GFx::AS3::Instances::fl_utils::Proxy::ExecutePropertyUnsafe(
    const Multiname& prop_name,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    VM& vm = GetVM();
    Value _this(this);
    UPInt index;

    const SlotInfo* si = FindFixedSlot(GetVM(), GetTraits(), prop_name, index, this);
    if (si != NULL) {
        Value funct;
        if (si->GetSlotValueUnsafe(funct, this)) {
            if (funct.IsNullOrUndefined()) {
                vm.ThrowUninitializedError(VM::Error(VM::eCallOfNonFunctionError, vm));
            } else {
                vm.ExecuteInternalUnsafe(funct, _this, result, argc, argv, false);
            }
        }
    } else {
        if (callPropertyInd < 0) {
            callPropertyInd = GetMethodInd("callProperty");
        }

        const Value funct = GetTraits().GetVT().GetValue(AbsoluteIndex(callPropertyInd));
        Pickable<Instances::fl::Array> array = vm.MakeArray();
        array->Append(argc, argv);

        Value args[2];
        args[1].PickUnsafe(array);

        if (!MakeName(prop_name, args[0])) {
            return false;
        }

        Value tmp;
        vm.ExecuteInternalUnsafe(funct, _this, tmp, 2, args, false);
        tmp.Swap(result);
    }

    return !vm.IsException();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_ExecutePropertyUnsafe

// @f4 0x1422a1680  Scaleform/gfx/as3/obj/utils/as3_obj_utils_dictionary.cpp:165
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_FindKey {
namespace Scaleform {
namespace GFx {
struct ASStringNode;
namespace AS3 {
class CheckResult {
public:
  bool Result;
  CheckResult(const CheckResult &other) : Result(other.Result) {}
  operator bool() const { return Result; }
};
CheckResult GetStrNumber(ASStringNode *, double &);
class Value {
public:
  unsigned long Flags;
  void *Bonus;
  union {
    double number;
    ASStringNode *string;
    void *object;
  } V;
  void *extra;
  enum Kind { kInt = 2, kUInt = 3, kNumber = 4, kString = 10 };
  int kind() const { return Flags & 31; }
  Value(double value) : Flags(kNumber), Bonus(0) { V.number = value; }

private:
  void ReleaseWeakRef();

public:
  ~Value();
  CheckResult Convert2Number(double &) const;
  struct HashFunctor {
    size_t operator()(const Value &) const;
  };
};
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value *);
inline Value::~Value() {
  const unsigned long flags = Flags;
  if (static_cast<int>(flags & 31) > 9) {
    if (static_cast<unsigned char>(flags >> 9) & 1)
      ReleaseWeakRef();
    else
      Scaleform_GFx_AS3_Value_ReleaseInternal(this);
  }
}
extern size_t Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const void *, const Value &);
inline size_t Value::HashFunctor::operator()(const Value &v) const {
  return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(this, v);
}
bool StrictEqual(const Value &, const Value &);
class Multiname {
public:
  unsigned long Kind;
  void *Obj;
  Value Name;
};
} // namespace AS3
} // namespace GFx
template <class K, class V, class H> struct HashNode {
  K First;
  V Second;
  struct NodeHashF {};
  struct NodeAltHashF {};
};
template <class T, int Id> struct AllocatorLH {};
template <class C, class H> class HashsetCachedNodeEntry {
public:
  __int64 NextInChain;
  size_t HashValue;
  C Data;
};
template <class C, class H, class A, class Alloc, class Entry>
class HashSetBase {
  struct Table {
    size_t EntryCount, SizeMask;
    Entry entries[1];
  };
  Table *pTable;

public:
  struct Iterator {
    const HashSetBase *pTable;
    __int64 Index;
    Iterator() : pTable(0), Index(0) {}
    Iterator(const HashSetBase *table, __int64 i) : pTable(table), Index(i) {}
  };
  typedef GFx::AS3::Value Value;

private:
  template <class K> __int64 findIndexCore(const K &key, size_t hash) const {
    __int64 index = hash;
    const Entry *e = &pTable->entries[index];
    if (e->NextInChain == -2 || e->HashValue != hash)
      return -1;
    for (;;) {
      if (e->HashValue == hash && GFx::AS3::StrictEqual(e->Data.First, key))
        return index;
      index = e->NextInChain;
      if (index == -1)
        return -1;
      e = &pTable->entries[index];
    }
  }

public:
  Iterator Find(const Value &key) const {
    if (pTable) {
      size_t hash = Value::HashFunctor()(key) & pTable->SizeMask;
      __int64 index = findIndexCore(key, hash);
      if (index >= 0)
        return Iterator(this, index);
    }
    return Iterator();
  }
};
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl_utils {
typedef HashNode<Value, Value, Value::HashFunctor> Node;
typedef HashSetBase<Node, Node::NodeHashF, Node::NodeAltHashF,
                    AllocatorLH<Value, 2>,
                    HashsetCachedNodeEntry<Node, Node::NodeHashF>>
    ValueHash;
class Dictionary {
  char objectState[64];
  bool WeakKeys;
  ValueHash ValueH;

protected:
  ValueHash::Iterator FindKey(const Multiname &) const;
};
// src: PC_PDB_2019 0x1422a1680
ValueHash::Iterator Dictionary::FindKey(const Multiname &prop_name) const {
  ValueHash::Iterator result;
  const Value &name = prop_name.Name;
  double num;
  switch (name.kind()) {
  case Value::kInt:
  case Value::kUInt:
    if (name.Convert2Number(num)) {
      result = ValueH.Find(Value(num));
    }
    break;
  case Value::kString:
    if (GetStrNumber(name.V.string, num)) {
      result = ValueH.Find(Value(num));
      break;
    }
  default:
    result = ValueH.Find(name);
  }
  return result;
}
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Dictionary_FindKey

// @f4 0x1422a1d30  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_Proxy_1 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct LocalVU {
    union {
        bool VBool;
        uint64_t raw;
    };
    uint64_t hi;
    LocalVU() {}
    explicit LocalVU(bool b) : VBool(b) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetBool(bool b) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = LocalVU(b);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }

    ~Value();
};

}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* self);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_fl_utils_Proxy_1;

static inline Scaleform::GFx::AS3::Value GetDef() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0() {
        if (!vm->ExceptionThrown) {
            result->SetBool(arg);
        }
    }
};

struct UnboxArgV1 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422a1d30
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_Proxy_1(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value def_ags(PassRef(GetDef()));
    UnboxArgV1 args(vm, result, argc, argv, def_ags);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_utils_Proxy_1.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_utils_Proxy_1.fn(self, args.arg, *args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_Proxy_1

// @f4 0x1422a1eb0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Proxy_2 {
struct Value;

extern "C" {
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* v);
void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* v);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v);
const Value& Scaleform_GFx_AS3_Value_GetUndefined();
}

struct VU {
    uint64_t lo;
    uint64_t hi;
};

struct Value {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                Scaleform_GFx_AS3_Value_AddRefWeakRef(&other);
            } else {
                Scaleform_GFx_AS3_Value_AddRefInternal(&other);
            }
        }
    }
    ~Value();
};

Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr {
    void (*fn)(void*, Value&, const Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Proxy_2;

static inline Value GetDef() {
    return Scaleform_GFx_AS3_Value_GetUndefined();
}

static inline const Value& PassRef(const Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Value* result;

    UnboxArgV0(LocalVM& v, Value& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1 : public UnboxArgV0 {
    const Value* v1;

    UnboxArgV1(LocalVM& vm, Value& r, uint32_t argc, const Value* argv, const Value& def)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422a1eb0
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_Proxy_2(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result,
    uint32_t argc,
    const Value* argv
) {
    void* obj = ti.obj;
    Value def_ags(PassRef(GetDef()));
    UnboxArgV1 args(vm, result, argc, argv, def_ags);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Proxy_2.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Proxy_2.fn(self, *args.result, *args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Proxy_2

// @f4 0x1422a1ff0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_Proxy_3 {
struct Value;

extern "C" {
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* v);
void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* v);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v);
const Value& Scaleform_GFx_AS3_Value_GetUndefined();
}

struct Extra {
    uint64_t lo;
    uint64_t hi;
};

struct Value {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    Extra value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                Scaleform_GFx_AS3_Value_AddRefWeakRef(&other);
            } else {
                Scaleform_GFx_AS3_Value_AddRefInternal(&other);
            }
        }
    }
    ~Value();
};

Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr {
    void (*fn)(void*, Value&, const Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_fl_utils_Proxy_3;

static inline Value GetDef() {
    return Scaleform_GFx_AS3_Value_GetUndefined();
}

static inline const Value& PassRef(const Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Value* result;

    UnboxArgV0(LocalVM& v, Value& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1 : public UnboxArgV0 {
    const Value* v1;

    UnboxArgV1(LocalVM& vm, Value& r, uint32_t argc, const Value* argv, const Value& def)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422a1ff0
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_Proxy_3(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result,
    uint32_t argc,
    const Value* argv
) {
    void* obj = ti.obj;
    Value def_ags(PassRef(GetDef()));
    UnboxArgV1 args(vm, result, argc, argv, def_ags);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_utils_Proxy_3.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_utils_Proxy_3.fn(self, *args.result, *args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_Proxy_3

// @f4 0x1422a2130  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Proxy_4 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct LocalVU {
    union {
        bool VBool;
        uint64_t raw;
    };
    uint64_t hi;
    LocalVU() {}
    explicit LocalVU(bool b) : VBool(b) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetBool(bool b) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = LocalVU(b);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }

    ~Value();
};

}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* self);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Proxy_4;

static inline Scaleform::GFx::AS3::Value GetDef() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0() {
        if (!vm->ExceptionThrown) {
            result->SetBool(arg);
        }
    }
};

struct UnboxArgV1 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422a2130
void Scaleform_GFx_AS3_ThunkFunc1_Func_Proxy_4(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value def_ags(PassRef(GetDef()));
    UnboxArgV1 args(vm, result, argc, argv, def_ags);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Proxy_4.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Proxy_4.fn(self, args.arg, *args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Proxy_4

// @f4 0x1422a22b0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_Proxy_5 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct LocalVU {
    union {
        bool VBool;
        uint64_t raw;
    };
    uint64_t hi;
    LocalVU() {}
    explicit LocalVU(bool b) : VBool(b) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetBool(bool b) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = LocalVU(b);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }

    ~Value();
};

}
}
}

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* self);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
}

struct LocalVM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_fl_utils_Proxy_5;

static inline Scaleform::GFx::AS3::Value GetDef() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0() {
        if (!vm->ExceptionThrown) {
            result->SetBool(arg);
        }
    }
};

struct UnboxArgV1 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422a22b0
void Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_Proxy_5(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value def_ags(PassRef(GetDef()));
    UnboxArgV1 args(vm, result, argc, argv, def_ags);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_fl_utils_Proxy_5.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_fl_utils_Proxy_5.fn(self, args.arg, *args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_Proxy_5

// @f4 0x1422a2430  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Proxy_6 {
// src: PC_PDB_2019 0x1422a2430
// Scaleform AS3 thunk for Proxy method 6 (a int argument, returning a String): the result starts as the empty
// string and the argument as 0 (converted when given); unless the VM is handling an exception the method is called
// through the thunk's member-function pointer and, again unless it is, the string is assigned to the result value.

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
    Object* GetObject() const { return pObj; }
    void AssignUnsafe(const ASString& v);
    CheckResult Convert2Int32(long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_utils
{
class __multiple_inheritance Proxy;
}
}

typedef void (Instances::fl_utils::Proxy::*ProxyMethod)(ASString& result, long a0);
extern ProxyMethod Scaleform_GFx_AS3_ThunkFunc1_Method_Proxy_6;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

inline void BoxArgV(Value& arResult, const ASString& arValue)
{
    arResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(vm.GetStringManager().CreateEmptyString()) {}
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
            argv[0].Convert2Int32(a0);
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
void ThunkFunc1<Instances::fl_utils::Proxy, 6, ASString, long>::Func(const ThunkInfo& ti, VM& vm,
                                                                             const Value& obj, Value& result,
                                                                             unsigned int argc, const Value* argv)
{
    Instances::fl_utils::Proxy* self = reinterpret_cast<Instances::fl_utils::Proxy*>(obj.GetObject());
    UnboxArgV1<ASString, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_Proxy_6)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Proxy_6

// @f4 0x1422a24e0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_Proxy_7 {
// src: PC_PDB_2019 0x1422a24e0
// Scaleform AS3 thunk for Proxy method 7 (one int argument, returns a int): unboxes the argument (0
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
namespace fl_utils
{
class __multiple_inheritance Proxy;
}
}

typedef void (Instances::fl_utils::Proxy::*ProxyMethod)(long& result, long a0);
extern ProxyMethod Scaleform_GFx_AS3_ThunkFunc1_Method_fl_utils_Proxy_7;   // the thunk's method pointer (code, this adjustment)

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
    CheckResult Convert2Int32(long& result) const;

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

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_utils::Proxy, 7, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_utils::Proxy* self = reinterpret_cast<Instances::fl_utils::Proxy*>(obj.GetObject());
    UnboxArgV1<long, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_fl_utils_Proxy_7)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_fl_utils_Proxy_7

// @f4 0x1422a2610  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_utils_Proxy_9 {
// src: PC_PDB_2019 0x1422a2610

extern "C" {
    void Scaleform_GFx_AS3_Value_AddRefInternal(void const*);
    void Scaleform_GFx_AS3_Value_AddRefWeakRef(void const*);
    void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);
    void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void*);
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    enum KindType {
        kNotANumber = 0
    };

    unsigned long Flags;
    uint64_t Bonus;
    struct VU {
        uint64_t v[2];
    } value;

    Value() : Flags(0), Bonus(0) {
        value.v[0] = 0;
        value.v[1] = 0;
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1f);
    }

    bool IsWeakRef() const {
        return (Flags >> 9) & 1;
    }

    __forceinline void AddRef() const {
        if (GetKind() > 9) {
            if (IsWeakRef())
                Scaleform_GFx_AS3_Value_AddRefWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_AddRefInternal(this);
        }
    }

    __forceinline void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef())
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    __forceinline Value(const Value& other) {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    __forceinline ~Value() {
        Release();
    }

    static const Value& GetUndefined();
};

class StringManager {};

class VM {
public:
    char pad_00[0x10];
    StringManager stringManager;
    char pad_sm[0x97];
    bool HandleException;

    __forceinline bool IsException() const {
        return HandleException;
    }

    __forceinline StringManager& GetStringManager() {
        return stringManager;
    }
};

template <typename T>
struct Clean {
    typedef T type;
};

template <typename T>
struct Clean<const T&> {
    typedef T type;
};

namespace Impl {
    template <class C, int M, int N, typename T>
    __forceinline Value GetMethodDefArg(StringManager&) {
        return Value::GetUndefined();
    }
}

template <typename A0>
struct DefArgs1 {
    __forceinline DefArgs1(A0 a0) : _0(a0) {}
    typename Clean<A0>::type _0;
};

template <typename A0, typename A1>
struct DefArgs2 : public DefArgs1<A0> {
    __forceinline DefArgs2(A0 a0, A1 a1) : DefArgs1<A0>(a0), _1(a1) {}
    typename Clean<A1>::type _1;
};

template <typename R>
class UnboxArgV0 {
public:
    __forceinline UnboxArgV0(VM& vm, Value& result) : Vm(vm), r(result) {}
    VM& Vm;
    Value& r;
};

template <typename R, typename A0>
class UnboxArgV1 : public UnboxArgV0<R> {
public:
    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(vm, result), a0(argc > 0 ? argv[0] : da._0) {}
    const Value& a0;
};

template <typename R, typename A0, typename A1>
class UnboxArgV2 : public UnboxArgV1<R, A0> {
public:
    __forceinline UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, da), a1(argc > 1 ? argv[1] : da._1) {}
    const Value& a1;
};

namespace Instances {
    namespace fl {
        class Object {
            int a;
        };
    }
    namespace fl_utils {
        class AdditionalBase {
            int b;
        };
        class Proxy : public Instances::fl::Object, public AdditionalBase {
        public:
            void flash_proxysetProperty(const Value&, const Value&, const Value&);
        };
    }
}

}
}
}

typedef void (Scaleform::GFx::AS3::Instances::fl_utils::Proxy::*TMethod_Proxy_setProperty)(
    const Scaleform::GFx::AS3::Value&,
    const Scaleform::GFx::AS3::Value&,
    const Scaleform::GFx::AS3::Value&
);
extern "C" const TMethod_Proxy_setProperty Scaleform_GFx_AS3_ThunkFunc2_Method_fl_utils_Proxy_9;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;

template <typename T, int N, typename R, typename A0, typename A1>
struct ThunkFunc2 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_utils::Proxy, 9, const Value, const Value&, const Value&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::Proxy& _this = static_cast<Instances::fl_utils::Proxy&>(*(Instances::fl_utils::Proxy*)obj.value.v[0]);
    StringManager& sm = vm.GetStringManager();
    DefArgs2<const Value&, const Value&> def_ags(
        Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 9, 0, const Value&>(sm),
        Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 9, 1, const Value&>(sm)
    );
    UnboxArgV2<const Value, const Value&, const Value&> args(vm, result, argc, argv, def_ags);

    if (vm.IsException())
        return;

    (_this.*Scaleform_GFx_AS3_ThunkFunc2_Method_fl_utils_Proxy_9)(args.r, args.a0, args.a1);
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_fl_utils_Proxy_9

// @f4 0x1422a2950  Scaleform/gfx/as3/obj/utils/as3_obj_utils_proxy.cpp:487
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_GetDescendants {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Utils/AS3_Obj_Utils_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422a2950
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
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
class MemoryHeap;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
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
    const MemoryHeap* pHeap;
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b);
}}
namespace Scaleform {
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
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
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
template<class C>
class Ptr
{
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
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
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
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    SPtr(ObjType* v = 0)
        : pObject(v)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }
public:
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
struct ThunkInfo;
}}}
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
class CheckResult
{
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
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
    inline
    Value() : Flags(kUndefined)
    {
    }
    explicit Value(Object* v);
    ~Value()
    {
        Release();
    }
public:
    void Swap(Value& other);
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
// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value Scaleform_GFx_AS3_Value_ctor_Object(Object* v);

template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
}}}
namespace Scaleform { namespace Alg {
template <>
inline
void Swap<GFx::AS3::Value>(GFx::AS3::Value& l, GFx::AS3::Value& r)
{
    l.Swap(r);
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
protected:
    SPInt Index;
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
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void ReleaseInternal() const;
private:
    void AddRef() const;
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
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
namespace Scaleform { namespace GFx { namespace AS3
{
    class CallFrame;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList;
}}
class Multiname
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
    VTable& GetVT();
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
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
    VTable& GetVT() const;
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
inline
VTable& Object::GetVT()
{
    return GetTraits().GetVT();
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase
{
public:
    struct Page
    {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase
{
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
    };
private:
    UInt16      MaxReservedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
typedef ValueRegisterFile RegistersType;
class XMLSupport : public GASRefCountBase
{
public:
    bool IsEnabled() const { return Enabled; }
private:
    bool Enabled;
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    enum ErrorID
    {
        eOutOfMemoryError                               = 1000,
        eNotImplementedError                            = 1001,
        eInvalidPrecisionError                          = 1002,
        eInvalidRadixError                              = 1003,
        eInvokeOnIncompatibleObjectError                = 1004,
        eArrayIndexNotIntegerError                      = 1005,
        eCallOfNonFunctionError                         = 1006,
        eConstructOfNonFunctionError                    = 1007,
        eAmbiguousBindingError                          = 1008,
        eConvertNullToObjectError                       = 1009,
        eConvertUndefinedToObjectError                  = 1010,
        eIllegalOpcodeError                             = 1011,
        eLastInstExceedsCodeSizeError                   = 1012,
        eFindVarWithNoScopeError                        = 1013,
        eClassNotFoundError                             = 1014,
        eIllegalSetDxns                                 = 1015,
        eDescendentsError                               = 1016,
        eScopeStackOverflowError                        = 1017,
        eScopeStackUnderflowError                       = 1018,
        eGetScopeObjectBoundsError                      = 1019,
        eCannotFallOffMethodError                       = 1020,
        eInvalidBranchTargetError                       = 1021,
        eIllegalVoidError                               = 1022,
        eStackOverflowError                             = 1023,
        eStackUnderflowError                            = 1024,
        eInvalidRegisterError                           = 1025,
        eSlotExceedsCountError                          = 1026,
        eMethodInfoExceedsCountError                    = 1027,
        eDispIdExceedsCountError                        = 1028,
        eDispIdUndefinedError                           = 1029,
        eStackDepthUnbalancedError                      = 1030,
        eScopeDepthUnbalancedError                      = 1031,
        eCpoolIndexRangeError                           = 1032,
        eCpoolEntryWrongTypeError                       = 1033,
        eCheckTypeFailedError                           = 1034,
        eIllegalSuperCallError                          = 1035,
        eCannotAssignToMethodError                      = 1037,
        eRedefinedError                                 = 1038,
        eCannotVerifyUntilReferencedError               = 1039,
        eCantUseInstanceofOnNonObjectError              = 1040,
        eIsTypeMustBeClassError                         = 1041,
        eInvalidMagicError                              = 1042,
        eInvalidCodeLengthError                         = 1043,
        eInvalidMethodInfoFlagsError                    = 1044,
        eUnsupportedTraitsKindError                     = 1045,
        eMethodInfoOrderError                           = 1046,
        eMissingEntryPointError                         = 1047,
        ePrototypeTypeError                             = 1049,
        eConvertToPrimitiveError                        = 1050,
        eIllegalEarlyBindingError                       = 1051,
        eInvalidURIError                                = 1052,
        eIllegalOverrideError                           = 1053,
        eIllegalExceptionHandlerError                   = 1054,
        eWriteSealedError                               = 1056,
        eIllegalSlotError                               = 1057,
        eIllegalOperandTypeError                        = 1058,
        eClassInfoOrderError                            = 1059,
        eClassInfoExceedsCountError                     = 1060,
        eNumberOutOfRangeError                          = 1061,
        eWrongArgumentCountError                        = 1063,
        eCannotCallMethodAsConstructor                  = 1064,
        eUndefinedVarError                              = 1065,
        eFunctionConstructorError                       = 1066,
        eIllegalNativeMethodBodyError                   = 1067,
        eCannotMergeTypesError                          = 1068,
        eReadSealedError                                = 1069,
        ePropertyNotFoundError                          = 1069,
        eCallNotFoundError                              = 1070,
        eAlreadyBoundError                              = 1071,
        eZeroDispIdError                                = 1072,
        eDuplicateDispIdError                           = 1073,
        eConstWriteError                                = 1074,
        eMathNotFunctionError                           = 1075,
        eMathNotConstructorError                        = 1076,
        eWriteOnlyError                                 = 1077,
        eIllegalOpMultinameError                        = 1078,
        eIllegalNativeMethodError                       = 1079,
        eIllegalNamespaceError                          = 1080,
        eReadSealedErrorNs                              = 1081,
        eNoDefaultNamespaceError                        = 1082,
        eXMLPrefixNotBound                              = 1083,
        eXMLBadQName                                    = 1084,
        eXMLUnterminatedElementTag                      = 1085,
        eXMLOnlyWorksWithOneItemLists                   = 1086,
        eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
        eXMLMarkupMustBeWellFormed                      = 1088,
        eXMLAssigmentOneItemLists                       = 1089,
        eXMLMalformedElement                            = 1090,
        eXMLUnterminatedCData                           = 1091,
        eXMLUnterminatedXMLDecl                         = 1092,
        eXMLUnterminatedDocTypeDecl                     = 1093,
        eXMLUnterminatedComment                         = 1094,
        eXMLUnterminatedAttribute                       = 1095,
        eXMLUnterminatedElement                         = 1096,
        eXMLUnterminatedProcessingInstruction           = 1097,
        eXMLNamespaceWithPrefixAndNoURI                 = 1098,
        eRegExpFlagsArgumentError                       = 1100,
        eNoScopeError                                   = 1101,
        eIllegalDefaultValue                            = 1102,
        eCannotExtendFinalClass                         = 1103,
        eXMLDuplicateAttribute                          = 1104,
        eCorruptABCError                                = 1107,
        eInvalidBaseClassError                          = 1108,
        eDanglingFunctionError                          = 1109,
        eCannotExtendError                              = 1110,
        eCannotImplementError                           = 1111,
        eCoerceArgumentCountError                       = 1112,
        eInvalidNewActivationError                      = 1113,
        eNoGlobalScopeError                             = 1114,
        eNotConstructorError                            = 1115,
        eApplyError                                     = 1116,
        eXMLInvalidName                                 = 1117,
        eXMLIllegalCyclicalLoop                         = 1118,
        eDeleteTypeError                                = 1119,
        eDeleteSealedError                              = 1120,
        eDuplicateMethodBodyError                       = 1121,
        eIllegalInterfaceMethodBodyError                = 1122,
        eFilterError                                    = 1123,
        eInvalidHasNextError                            = 1124,
        eOutOfRangeError                                = 1125,
        eVectorFixedError                               = 1126,
        eTypeAppOfNonParamType                          = 1127,
        eWrongTypeArgCountError                         = 1128,
        eFileOpenError                                  = 1500,
        eFileWriteError                                 = 1501,
        eScriptTimeoutError                             = 1502,
        eScriptTerminatedError                          = 1503,
        eEndOfFileError                                 = 1504,
        eStringIndexOutOfBoundsError                    = 1505,
        eInvalidRangeError                              = 1506,
        eNullArgumentError                              = 1507,
        eInvalidArgumentError                           = 1508,
        eShellCompressedDataError                       = 1509,
        eArrayFilterNonNullObjectError                  = 1510,
        eParamRangeError                                = 2006,
        eNullPointerError                               = 2007,
        eInvalidEnumError                               = 2008,
        eCannotInstantiateError                         = 2012,
        eArgumentError                                  = 2015,
        eAddObjectItselfError                           = 2024,
        eMustBeChildError                               = 2025,
        eMustBeNonNegative                              = 2027,
        eEOFError                                       = 2030,
        eCompressedDataError                            = 2058,
        eIllegalOperationError                          = 2077,
        eProxyGetPropertyError                          = 2088,
        eProxySetPropertyError                          = 2089,
        eProxyCallPropertyError                         = 2090,
        eProxyHasPropertyError                          = 2091,
        eProxyDeletePropertyError                       = 2092,
        eProxyGetDescendantsError                       = 2093,
        eProxyNextNameIndexError                        = 2105,
        eProxyNextNameError                             = 2106,
        eProxyNextValueError                            = 2107,
        eSceneNotFound                                  = 2108,
        eFrameLabelNotFoundInScene                      = 2109,
        eSWFHasInvalidData                              = 2136,
    };
public:
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
public:
    typedef ValueStack OpStackType;
public:
    void ThrowVerifyError(const Error& e);
    bool IsException() const
    {
        return HandleException;
    }
public:
    template<class C>
    CheckResult ConstructBuiltinObject(SPtr<C> &pobj, const char* gname,
                                       unsigned argc = 0, const Value* argv = 0)
    {
        return constructBuiltinObject(
            reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
    }
private:
    CheckResult constructBuiltinObject(SPtr<Object> &pobj, const char* gname,
                                       unsigned argc, const Value* argv);
private:
	void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
public:
    inline
    void Execute(const Value& func, const Value& _this,
                 Value& result, unsigned argc, const Value* argv)
    {
        Value _result;
        ExecuteInternalUnsafe(func, _this, _result, argc, argv);
        Alg::Swap(_result, result);
    }
private:
    class GCGuard
    {
    };
public:
    const XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
private:
    bool                Initialized;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
    SPtr<XMLSupport>    XMLSupport_;
    OpStackType         OpStack;
    RegistersType       RegisterFile;
    ScopeStackType      ScopeStack;
    bool                HandleException;
};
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
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    class Proxy : public Instances::fl::Object
    {
    protected:
        CheckResult MakeName(const Multiname& prop_name, Value& name) const;
        SInt32 GetMethodInd(const char* name) const;
        virtual void GetDescendants(fl::XMLList& list, const Multiname& prop_name);
    public:
        mutable SInt32  callPropertyInd;
        mutable SInt32  deletePropertyInd;
        mutable SInt32  getDescendantsInd;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem>
{
public:
    Value GetValue(AbsoluteIndex ind) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList : public Instances::fl::Object
    {
    public:
        void Apppend(XMLList& v);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    void Proxy::GetDescendants(fl::XMLList& list, const Multiname& prop_name)
    {
        VM& vm = GetVM();
        const XMLSupport& xmls = vm.GetXMLSupport();
        if (!xmls.IsEnabled())
            return vm.ThrowVerifyError(VM::Error(VM::eNotImplementedError, vm ));
        if (getDescendantsInd < 0)
            getDescendantsInd = GetMethodInd("getDescendants");
        const Value funct = GetVT().GetValue(AbsoluteIndex(getDescendantsInd));
        Value result;
        Value name;
        if (!MakeName(prop_name, name))
            return;
        vm.Execute(
            funct,
            Scaleform_GFx_AS3_Value_ctor_Object(this),
            result,
            1,
            &name
            );
        if (vm.IsException())
            return;
        SPtr<fl::XMLList> new_list;
        if (!vm.ConstructBuiltinObject(new_list, "XMLList", 1, &result))
            return;
        list.Apppend(*new_list);
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_GetDescendants

// @f4 0x1422a2d30  Scaleform/gfx/as3/obj/utils/as3_obj_utils_proxy.cpp:184
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_GetMethodInd {
// src: PC_PDB_2019 0x1422a2d30 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, enumeration, member and method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member Capacity; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release); the node's release is called out of line
        struct ASStringNode
        {
            void AddRef() { RefCount++; }

            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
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
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* pnode)
            {
                pNode = pnode;
            }
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* pnode) : ASConstString(pnode)
            {
                pNode->AddRef();
            }

            ~ASString() { pNode->Release(); }

            bool operator==(const ASString& other) const { return pNode == other.pNode; }
        };

        // src: PDB 1.10.155 (class, CreateConstString, CreateConstStringNode)
        class ASStringManager
        {
        public:
            ASString CreateConstString(const char* pstr) { return ASString(CreateConstStringNode(pstr, strlen(pstr), 0)); }

            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateConstString)
        template <class Kind, unsigned Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VMAbcFile;

            // src: PDB 1.10.155 (enumeration)
            enum BuiltinType
            {
                BuiltinType_Unused
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Abc
            {
                // src: PDB 1.10.155 (enumeration and enumerators)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public,
                    NS_Protected,
                    NS_StaticProtected,
                    NS_Private,
                    NS_Explicit,
                    NS_PackageInternal
                };
            }

            // src: PDB 1.10.155 (class, base, member RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class VM;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members Kind, IsInterface, VMRef and Uri, GetKind, GetUri); the members after Uri are one gap
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef;
                        ASString Uri;
                        unsigned char unknown048[0x30];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members StringManagerRef and ProxyNamespace, GetStringManager, GetProxyNamespace); the rest is gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetProxyNamespace() const { return *ProxyNamespace; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x1a8];
                SPtr<Instances::fl::Namespace> ProxyNamespace;
                unsigned char unknown1c8[0x108];
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, GetValueInd)
            class SlotInfo
            {
            public:
                long GetValueInd() const { return ValueInd; }
                const Instances::fl::Namespace& GetNamespace() const { return *pNs; }

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // FindSlotInfoIndex, FindSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                const unsigned long* FindSlotValues(const ASString& name) const;

                __int64 GetPrevSlotIndex(__int64 ind) const
                {
                    if (static_cast<unsigned __int64>(ind) < FirstOwnSlotNum)
                        return Parent->GetPrevSlotIndex(ind);

                    return VArray[ind - FirstOwnSlotNum].Prev;
                }

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    AbsoluteIndex ind = FindSlotInfoIndex(name, ns);

                    return (ind.IsValid() ? &GetSlotInfo(ind) : 0);
                }

            protected:
                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class, bases, GetVM, FindSlotInfo)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    return Slots::FindSlotInfo(name, ns);
                }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x20];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM, GetStringManager); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PC_PDB_2019 0x14209c580 (function name, parameter names)
            // @f4-second-body 0x14209c580
            // written after the Scaleform GFx 4.3 source
            AbsoluteIndex Slots::FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const
            {
                // The namespace must match as well: one object can hold equally named slots of different namespaces
                const unsigned long* found = FindSlotValues(name);

                if (found)
                {
                    for (__int64 cursor = *found; cursor >= 0; cursor = GetPrevSlotIndex(cursor))
                    {
                        const AbsoluteIndex slot(cursor);
                        const SlotInfo& record = GetSlotInfo(slot);
                        const Instances::fl::Namespace& recordNs = record.GetNamespace();

                        if (recordNs.GetKind() == ns.GetKind())
                        {
                            switch (ns.GetKind())
                            {
                            case Abc::NS_Protected:
                                return slot;
                            case Abc::NS_Private:
                                if (&ns == &recordNs)
                                    return slot;
                                break;
                            default:
                                if (recordNs.GetUri() == ns.GetUri())
                                    return slot;
                                break;
                            }
                        }
                    }
                }

                return AbsoluteIndex(-1);
            }

            // src: PDB 1.10.155 (class, base)
            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_utils
                {
                    // src: PDB 1.10.155 (class, base, the cached method slot numbers, GetMethodInd)
                    class Proxy : public fl::Object
                    {
                    protected:
                        long GetMethodInd(const char* name) const;

                    private:
                        long callPropertyInd;
                        long deletePropertyInd;
                        long getDescendantsInd;
                        long getPropertyInd;
                        long hasPropertyInd;
                        long isAttributeInd;
                        long nextNameInd;
                        long nextNameIndexInd;
                        long nextValueInd;
                        long setPropertyInd;
                    };

                    // The slot number of one of the proxy's methods: its name is looked up in the object's traits, under the proxy namespace
                    // src: PC_PDB_2019 0x1422a2d30 (function name, parameter name)
                    // written after the Scaleform GFx 4.3 source
                    long Proxy::GetMethodInd(const char* name) const
                    {
                        VM& machine = GetVM();
                        StringManager& strings = GetStringManager();
                        Instances::fl::Namespace& proxyNs = machine.GetProxyNamespace();
                        const Traits& traits = GetTraits();
                        const SlotInfo* slot = traits.FindSlotInfo(strings.CreateConstString(name), proxyNs);
                        return slot->GetValueInd();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_GetMethodInd

// @f4 0x1422a2f30  Scaleform/gfx/as3/obj/utils/as3_obj_utils_proxy.cpp:411
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_GetNextDynPropIndex {
// src: PC_PDB_2019 0x1422a2f30
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Utils/AS3_Obj_Utils_Proxy.cpp:183,410
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Index.h, AS3_Slot.h, AS3_Traits.h, AS3_VM.h, AS3_Value.h
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h, Src/Kernel/SF_Array.h, Src/Kernel/SF_ArrayPaged.h

namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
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
class MemoryHeap;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    UPInt Capacity;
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
    MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    const typename ArrayData::ValueType& operator[](UPInt index) const
    {
        return Data.Data[index];
    }

protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
    T DefaultValue;
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b);
}}
namespace Scaleform {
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
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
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
template<class C>
class Ptr
{
    C* pObject;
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
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    UInt32 RefCount;
    UInt32 HashFlags;
    unsigned Size;

    void AddRef() { ++RefCount; }

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode();
};

struct ASStringNodeHolder
{
    explicit ASStringNodeHolder(ASStringNode* node) : pNode(node) {}
    ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node)
    {
        pNode->AddRef();
    }

    ASString(const ASString& other) : ASConstString(other)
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
    ASStringNode* CreateConstStringNode(const char* str, UPInt length, UInt32 flags);

    ASString CreateConstString(const char* str)
    {
        return ASString(CreateConstStringNode(str, strlen(str), 0));
    }
};

template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder Builtins[Builtin_Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;

public:
    ASString CreateConstString(const char* str) const
    {
        return pStringManager->CreateConstString(str);
    }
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

class StringManager : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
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
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }

    ObjType& operator*() const { return *pObject; }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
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
class CheckResult
{
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
class Value
{
public:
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
    inline
    Value() : Flags(kUndefined)
    {
    }
    explicit Value(UInt32 v) : Flags(kUInt), value(v) {}
    ~Value()
    {
        Release();
    }
public:
    void Swap(Value& other);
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
    CheckResult Convert2UInt32(UInt32& result) const;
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
        VU(UInt32 v) { VS._1.VUInt = v; }

        double VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
// Q14: The constructor's kit symbol is missing. The hidden result pointer and Object* argument match Value::Value(Object*).
Value Scaleform_GFx_AS3_Value_ctor_Object(Object* v);

template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace Alg {
template <>
inline
void Swap<GFx::AS3::Value>(GFx::AS3::Value& l, GFx::AS3::Value& r)
{
    l.Swap(r);
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
    bool operator<(UPInt other) const
    {
        return Index < 0 ? true : static_cast<UPInt>(Index) < other;
    }

    UInt32 Get() const { return static_cast<UInt32>(Index); }
    bool IsValid() const { return Index >= 0; }

protected:
    SPInt Index;
};

class GlobalSlotIndex
{
public:
    explicit GlobalSlotIndex(UInt32 ind) : Index(ind) {}

    GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
    {
        Index = other.Index;
        return *this;
    }

    UInt32 Get() const { return Index; }

protected:
    UInt32 Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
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
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class CallFrame;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class VMAbcFile;
namespace Abc { class TraitInfo; }

class SlotInfo
{
public:
    SInt32 GetValueInd() const { return static_cast<SInt32>(ValueInd); }

private:
    SInt32 ReadOnly : 2;
    SInt32 DontEnum : 2;
    SInt32 DontDelete : 2;
    SInt32 Internal : 2;
    SInt32 CppBinding : 2;
    SInt32 BindType : 5;
    SInt32 ValueInd : 17;
    SInt32 Padding01;
    SPtr<const Instances::fl::Namespace> pNs;
    mutable SPtr<const ClassTraits::Traits> CTraits;
    SPtr<VMAbcFile> File;
    const Abc::TraitInfo* TI;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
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
    VTable& GetVT() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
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

    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
    {
        if (ind < FirstOwnSlotNum)
            return Parent->GetSlotInfo(ind);
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }

    const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
    {
        AbsoluteIndex ind = FindSlotInfoIndex(name, ns);
        return ind.IsValid() ? &GetSlotInfo(ind) : 0;
    }

protected:
    AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

private:
    struct Pair
    {
        Ptr<ASStringNode> Key;
        SPInt Prev;
        SlotInfo Value;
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
    VTable& GetVT() const;

    const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
    {
        return Slots::FindSlotInfo(name, ns);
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
inline
VTable& Object::GetVT() const
{
    return GetTraits().GetVT();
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI;
class XMLSupport;
class ASRefCountCollector;
class VMAppDomain;
namespace Instances { namespace fl { class GlobalObject; } }

class VSBase
{
protected:
    Value* pCurrent;
    Value* pStack;
};

class ValueStack : public VSBase
{
    struct Page;
    Page* pCurrentPage;
    Page* pReserved;
};

class VRFBase
{
protected:
    UInt16 ReservedNum;
    Value* pRF;
};

class ValueRegisterFile : public VRFBase
{
    struct Page;
    UInt16 MaxReservedPageSize;
    UInt16 MaxAllocatedPageSize;
    Page* pCurrentPage;
    Page* pReserved;
};

typedef ValueStack OpStackType;
typedef ValueRegisterFile RegistersType;
typedef ArrayDH<Value> ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;

namespace Abc
{
    class MbiInd
    {
        UPInt Index;
    };
}

class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
    bool DiscardResult;
    bool ACopy;
    UPInt ScopeStackBaseInd;
    const UPInt* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    Abc::MbiInd MBIIndex;
    const ScopeStackType* pSavedScope;
    const Traits* OriginationTraits;
    ScopeStackType* pScopeStack;
    Value* PrevInitialStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevFirstStackPos;
    Value Invoker;
};

class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    Instances::fl::Namespace& GetProxyNamespace() const { return *ProxyNamespace; }
    bool IsException() const { return HandleException; }

    void Execute(const Value& func, const Value& _this,
                 Value& result, unsigned argc, const Value* argv)
    {
        Value _result;
        ExecuteInternalUnsafe(func, _this, _result, argc, argv);
        Alg::Swap(_result, result);
    }

private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result,
                               unsigned argc, const Value* argv, bool result_on_stack = false);

    class GCGuard
    {
        ASRefCountCollector& GC;
    };

    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    AS3::StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    OpStackType OpStack;
    RegistersType RegisterFile;
    ScopeStackType ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    TGlobalObjects GlobalObjects;
    CallStackType CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    class Proxy : public Instances::fl::Object
    {
    protected:
        virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    public:
        mutable SInt32  callPropertyInd;
        mutable SInt32  deletePropertyInd;
        mutable SInt32  getDescendantsInd;
        mutable SInt32  getPropertyInd;
        mutable SInt32  hasPropertyInd;
        mutable SInt32  isAttributeInd;
        mutable SInt32  nextNameInd;
        mutable SInt32  nextNameIndexInd;
        mutable SInt32  nextValueInd;
        mutable SInt32  setPropertyInd;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem>
{
public:
    Value GetValue(AbsoluteIndex ind) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    GlobalSlotIndex Proxy::GetNextDynPropIndex(GlobalSlotIndex ind) const
    {
        GlobalSlotIndex gind(0);
        VM& vm = GetVM();

        // Q14: The original unity build inlines Proxy::GetMethodInd for this literal.
        if (nextNameIndexInd < 0)
        {
            StringManager& sm = vm.GetStringManager();
            Instances::fl::Namespace& ns = vm.GetProxyNamespace();
            const Traits& tr = GetTraits();
            const SlotInfo* si = tr.FindSlotInfo(sm.CreateConstString("nextNameIndex"), ns);
            nextNameIndexInd = si->GetValueInd();
        }

        const Value funct = GetVT().GetValue(AbsoluteIndex(nextNameIndexInd));
        Value next;
        const Value args[1] = {Value(ind.Get())};

        vm.Execute(funct, Scaleform_GFx_AS3_Value_ctor_Object(const_cast<Proxy*>(this)), next, 1, args);

        if (!vm.IsException())
        {
            UInt32 next_ind;
            if (next.Convert2UInt32(next_ind))
                gind = GlobalSlotIndex(next_ind);
        }

        return gind;
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_GetNextDynPropIndex

// @f4 0x1422a3200  Scaleform/gfx/as3/obj/utils/as3_obj_utils_proxy.cpp:382
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_GetNextPropertyName {
// src: PC_PDB_2019 0x1422a3200
// src: f4decomp 0x1422a2f30 (Scaleform declarations and inline definitions)
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Utils/AS3_Obj_Utils_Proxy.cpp:183,381
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Index.h, AS3_Slot.h, AS3_Traits.h, AS3_VM.h, AS3_Value.h
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h, Src/Kernel/SF_Array.h, Src/Kernel/SF_ArrayPaged.h

namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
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
class MemoryHeap;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    UPInt Capacity;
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
    MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    const typename ArrayData::ValueType& operator[](UPInt index) const
    {
        return Data.Data[index];
    }

protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
    T DefaultValue;
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b);
}}
namespace Scaleform {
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
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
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
template<class C>
class Ptr
{
    C* pObject;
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
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    UInt32 RefCount;
    UInt32 HashFlags;
    unsigned Size;

    void AddRef() { ++RefCount; }

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode();
};

struct ASStringNodeHolder
{
    explicit ASStringNodeHolder(ASStringNode* node) : pNode(node) {}
    ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node)
    {
        pNode->AddRef();
    }

    ASString(const ASString& other) : ASConstString(other)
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
    ASStringNode* CreateConstStringNode(const char* str, UPInt length, UInt32 flags);

    ASString CreateConstString(const char* str)
    {
        return ASString(CreateConstStringNode(str, strlen(str), 0));
    }
};

template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder Builtins[Builtin_Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;

public:
    ASString CreateConstString(const char* str) const
    {
        return pStringManager->CreateConstString(str);
    }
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

class StringManager : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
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
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }

    ObjType& operator*() const { return *pObject; }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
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
class Value
{
public:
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
    inline
    Value() : Flags(kUndefined)
    {
    }
    explicit Value(UInt32 v) : Flags(kUInt), value(v) {}
    ~Value()
    {
        Release();
    }
public:
    void Swap(Value& other);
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
        VU(UInt32 v) { VS._1.VUInt = v; }

        double VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
// Q14: The constructor's kit symbol is missing. The hidden result pointer and Object* argument match Value::Value(Object*).
Value Scaleform_GFx_AS3_Value_ctor_Object(Object* v);

template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace Alg {
template <>
inline
void Swap<GFx::AS3::Value>(GFx::AS3::Value& l, GFx::AS3::Value& r)
{
    l.Swap(r);
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
    bool operator<(UPInt other) const
    {
        return Index < 0 ? true : static_cast<UPInt>(Index) < other;
    }

    UInt32 Get() const { return static_cast<UInt32>(Index); }
    bool IsValid() const { return Index >= 0; }

protected:
    SPInt Index;
};

class GlobalSlotIndex
{
public:
    explicit GlobalSlotIndex(UInt32 ind) : Index(ind) {}

    GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
    {
        Index = other.Index;
        return *this;
    }

    UInt32 Get() const { return Index; }

protected:
    UInt32 Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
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
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class CallFrame;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class VMAbcFile;
namespace Abc { class TraitInfo; }

class SlotInfo
{
public:
    SInt32 GetValueInd() const { return static_cast<SInt32>(ValueInd); }

private:
    SInt32 ReadOnly : 2;
    SInt32 DontEnum : 2;
    SInt32 DontDelete : 2;
    SInt32 Internal : 2;
    SInt32 CppBinding : 2;
    SInt32 BindType : 5;
    SInt32 ValueInd : 17;
    SInt32 Padding01;
    SPtr<const Instances::fl::Namespace> pNs;
    mutable SPtr<const ClassTraits::Traits> CTraits;
    SPtr<VMAbcFile> File;
    const Abc::TraitInfo* TI;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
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
    VTable& GetVT() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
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

    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
    {
        if (ind < FirstOwnSlotNum)
            return Parent->GetSlotInfo(ind);
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }

    const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
    {
        AbsoluteIndex ind = FindSlotInfoIndex(name, ns);
        return ind.IsValid() ? &GetSlotInfo(ind) : 0;
    }

protected:
    AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

private:
    struct Pair
    {
        Ptr<ASStringNode> Key;
        SPInt Prev;
        SlotInfo Value;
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
    VTable& GetVT() const;

    const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
    {
        return Slots::FindSlotInfo(name, ns);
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
inline
VTable& Object::GetVT() const
{
    return GetTraits().GetVT();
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI;
class XMLSupport;
class ASRefCountCollector;
class VMAppDomain;
namespace Instances { namespace fl { class GlobalObject; } }

class VSBase
{
protected:
    Value* pCurrent;
    Value* pStack;
};

class ValueStack : public VSBase
{
    struct Page;
    Page* pCurrentPage;
    Page* pReserved;
};

class VRFBase
{
protected:
    UInt16 ReservedNum;
    Value* pRF;
};

class ValueRegisterFile : public VRFBase
{
    struct Page;
    UInt16 MaxReservedPageSize;
    UInt16 MaxAllocatedPageSize;
    Page* pCurrentPage;
    Page* pReserved;
};

typedef ValueStack OpStackType;
typedef ValueRegisterFile RegistersType;
typedef ArrayDH<Value> ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;

namespace Abc
{
    class MbiInd
    {
        UPInt Index;
    };
}

class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
    bool DiscardResult;
    bool ACopy;
    UPInt ScopeStackBaseInd;
    const UPInt* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    Abc::MbiInd MBIIndex;
    const ScopeStackType* pSavedScope;
    const Traits* OriginationTraits;
    ScopeStackType* pScopeStack;
    Value* PrevInitialStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevFirstStackPos;
    Value Invoker;
};

class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    Instances::fl::Namespace& GetProxyNamespace() const { return *ProxyNamespace; }

    void Execute(const Value& func, const Value& _this,
                 Value& result, unsigned argc, const Value* argv)
    {
        Value _result;
        ExecuteInternalUnsafe(func, _this, _result, argc, argv);
        Alg::Swap(_result, result);
    }

private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result,
                               unsigned argc, const Value* argv, bool result_on_stack = false);

    class GCGuard
    {
        ASRefCountCollector& GC;
    };

    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    AS3::StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    OpStackType OpStack;
    RegistersType RegisterFile;
    ScopeStackType ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    TGlobalObjects GlobalObjects;
    CallStackType CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    class Proxy : public Instances::fl::Object
    {
    protected:
        virtual void GetNextPropertyName(Value& name, GlobalSlotIndex ind) const;
    public:
        mutable SInt32  callPropertyInd;
        mutable SInt32  deletePropertyInd;
        mutable SInt32  getDescendantsInd;
        mutable SInt32  getPropertyInd;
        mutable SInt32  hasPropertyInd;
        mutable SInt32  isAttributeInd;
        mutable SInt32  nextNameInd;
        mutable SInt32  nextNameIndexInd;
        mutable SInt32  nextValueInd;
        mutable SInt32  setPropertyInd;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem>
{
public:
    Value GetValue(AbsoluteIndex ind) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    void Proxy::GetNextPropertyName(Value& name, GlobalSlotIndex ind) const
    {
        VM& vm = GetVM();

        // Q14: The original unity build inlines Proxy::GetMethodInd for this literal.
        if (nextNameInd < 0)
        {
            StringManager& sm = vm.GetStringManager();
            Instances::fl::Namespace& ns = vm.GetProxyNamespace();
            const Traits& tr = GetTraits();
            const SlotInfo* si = tr.FindSlotInfo(sm.CreateConstString("nextName"), ns);
            nextNameInd = si->GetValueInd();
        }

        const Value funct = GetVT().GetValue(AbsoluteIndex(nextNameInd));
        const Value args[1] = {Value(ind.Get())};

        vm.Execute(funct, Scaleform_GFx_AS3_Value_ctor_Object(const_cast<Proxy*>(this)), name, 1, args);
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_GetNextPropertyName

// @f4 0x1422a3400  Scaleform/gfx/as3/obj/utils/as3_obj_utils_proxy.cpp:460
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_GetNextPropertyValue {
// src: PC_PDB_2019 0x1422a3400
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Utils/AS3_Obj_Utils_Proxy.cpp:183,459
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Index.h, AS3_Slot.h, AS3_Traits.h, AS3_VM.h, AS3_Value.h
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h, Src/Kernel/SF_Array.h, Src/Kernel/SF_ArrayPaged.h

namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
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
class MemoryHeap;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    UPInt Capacity;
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
    MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    const typename ArrayData::ValueType& operator[](UPInt index) const
    {
        return Data.Data[index];
    }

protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
    T DefaultValue;
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b);
}}
namespace Scaleform {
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
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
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
template<class C>
class Ptr
{
    C* pObject;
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
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    UInt32 RefCount;
    UInt32 HashFlags;
    unsigned Size;

    void AddRef() { ++RefCount; }

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode();
};

struct ASStringNodeHolder
{
    explicit ASStringNodeHolder(ASStringNode* node) : pNode(node) {}
    ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node)
    {
        pNode->AddRef();
    }

    ASString(const ASString& other) : ASConstString(other)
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
    ASStringNode* CreateConstStringNode(const char* str, UPInt length, UInt32 flags);

    ASString CreateConstString(const char* str)
    {
        return ASString(CreateConstStringNode(str, strlen(str), 0));
    }
};

template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder Builtins[Builtin_Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;

public:
    ASString CreateConstString(const char* str) const
    {
        return pStringManager->CreateConstString(str);
    }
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

class StringManager : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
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
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }

    ObjType& operator*() const { return *pObject; }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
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
class Value
{
public:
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
    inline
    Value() : Flags(kUndefined)
    {
    }
    explicit Value(UInt32 v) : Flags(kUInt), value(v) {}
    ~Value()
    {
        Release();
    }
public:
    void Swap(Value& other);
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
        VU(UInt32 v) { VS._1.VUInt = v; }

        double VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
// Q14: The constructor's kit symbol is missing. The hidden result pointer and Object* argument match Value::Value(Object*).
Value Scaleform_GFx_AS3_Value_ctor_Object(Object* v);

template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace Alg {
template <>
inline
void Swap<GFx::AS3::Value>(GFx::AS3::Value& l, GFx::AS3::Value& r)
{
    l.Swap(r);
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
    bool operator<(UPInt other) const
    {
        return Index < 0 ? true : static_cast<UPInt>(Index) < other;
    }

    UInt32 Get() const { return static_cast<UInt32>(Index); }
    bool IsValid() const { return Index >= 0; }

protected:
    SPInt Index;
};

class GlobalSlotIndex
{
public:
    explicit GlobalSlotIndex(UInt32 ind) : Index(ind) {}

    UInt32 Get() const { return Index; }

protected:
    UInt32 Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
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
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class CallFrame;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class VMAbcFile;
namespace Abc { class TraitInfo; }

class SlotInfo
{
public:
    SInt32 GetValueInd() const { return static_cast<SInt32>(ValueInd); }

private:
    SInt32 ReadOnly : 2;
    SInt32 DontEnum : 2;
    SInt32 DontDelete : 2;
    SInt32 Internal : 2;
    SInt32 CppBinding : 2;
    SInt32 BindType : 5;
    SInt32 ValueInd : 17;
    SInt32 Padding01;
    SPtr<const Instances::fl::Namespace> pNs;
    mutable SPtr<const ClassTraits::Traits> CTraits;
    SPtr<VMAbcFile> File;
    const Abc::TraitInfo* TI;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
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
    VTable& GetVT() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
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

    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
    {
        if (ind < FirstOwnSlotNum)
            return Parent->GetSlotInfo(ind);
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }

    const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
    {
        AbsoluteIndex ind = FindSlotInfoIndex(name, ns);
        return ind.IsValid() ? &GetSlotInfo(ind) : 0;
    }

protected:
    AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

private:
    struct Pair
    {
        Ptr<ASStringNode> Key;
        SPInt Prev;
        SlotInfo Value;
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
    VTable& GetVT() const;

    const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
    {
        return Slots::FindSlotInfo(name, ns);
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
inline
VTable& Object::GetVT() const
{
    return GetTraits().GetVT();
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI;
class XMLSupport;
class ASRefCountCollector;
class VMAppDomain;
namespace Instances { namespace fl { class GlobalObject; } }

class VSBase
{
protected:
    Value* pCurrent;
    Value* pStack;
};

class ValueStack : public VSBase
{
    struct Page;
    Page* pCurrentPage;
    Page* pReserved;
};

class VRFBase
{
protected:
    UInt16 ReservedNum;
    Value* pRF;
};

class ValueRegisterFile : public VRFBase
{
    struct Page;
    UInt16 MaxReservedPageSize;
    UInt16 MaxAllocatedPageSize;
    Page* pCurrentPage;
    Page* pReserved;
};

typedef ValueStack OpStackType;
typedef ValueRegisterFile RegistersType;
typedef ArrayDH<Value> ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;

namespace Abc
{
    class MbiInd
    {
        UPInt Index;
    };
}

class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
    bool DiscardResult;
    bool ACopy;
    UPInt ScopeStackBaseInd;
    const UPInt* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    Abc::MbiInd MBIIndex;
    const ScopeStackType* pSavedScope;
    const Traits* OriginationTraits;
    ScopeStackType* pScopeStack;
    Value* PrevInitialStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevFirstStackPos;
    Value Invoker;
};

class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    Instances::fl::Namespace& GetProxyNamespace() const { return *ProxyNamespace; }

    void Execute(const Value& func, const Value& _this,
                 Value& result, unsigned argc, const Value* argv)
    {
        Value _result;
        ExecuteInternalUnsafe(func, _this, _result, argc, argv);
        Alg::Swap(_result, result);
    }

private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result,
                               unsigned argc, const Value* argv, bool result_on_stack = false);

    class GCGuard
    {
        ASRefCountCollector& GC;
    };

    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    AS3::StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    OpStackType OpStack;
    RegistersType RegisterFile;
    ScopeStackType ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    TGlobalObjects GlobalObjects;
    CallStackType CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    class Proxy : public Instances::fl::Object
    {
    protected:
        virtual void GetNextPropertyValue(Value& value, GlobalSlotIndex ind);
    public:
        mutable SInt32  callPropertyInd;
        mutable SInt32  deletePropertyInd;
        mutable SInt32  getDescendantsInd;
        mutable SInt32  getPropertyInd;
        mutable SInt32  hasPropertyInd;
        mutable SInt32  isAttributeInd;
        mutable SInt32  nextNameInd;
        mutable SInt32  nextNameIndexInd;
        mutable SInt32  nextValueInd;
        mutable SInt32  setPropertyInd;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem>
{
public:
    Value GetValue(AbsoluteIndex ind) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    void Proxy::GetNextPropertyValue(Value& value, GlobalSlotIndex ind)
    {
        VM& vm = GetVM();

        // Q14: The original unity build inlines Proxy::GetMethodInd for this literal.
        if (nextValueInd < 0)
        {
            StringManager& sm = vm.GetStringManager();
            Instances::fl::Namespace& ns = vm.GetProxyNamespace();
            const Traits& tr = GetTraits();
            const SlotInfo* si = tr.FindSlotInfo(sm.CreateConstString("nextValue"), ns);
            nextValueInd = si->GetValueInd();
        }

        const Value funct = GetVT().GetValue(AbsoluteIndex(nextValueInd));
        const Value args[1] = {Value(ind.Get())};

        vm.Execute(funct, Scaleform_GFx_AS3_Value_ctor_Object(this), value, 1, args);
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_GetNextPropertyValue

// @f4 0x1422a3600  Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.cpp:1009
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_GetProperty {
// src: PC_PDB_2019 0x1422a3600 (declaration types; members are read and written at byte offsets)
// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::GetProperty(const Multiname& prop_name, Value& value) (symbols file)

struct LocalMultiname;

// Scaleform::GFx::AS3::CheckResult
class LocalCheckResult
{
public:
    LocalCheckResult(bool result) : Result(result) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

// Scaleform::GFx::AS3::Value
struct Value
{
    uint8_t pad00[0x20];

    // Value::SetUInt32
    void Scaleform_GFx_AS3_Value_SetUInt32(uint32_t v);
};

// Scaleform::GFx::AS3::GetArrayInd
LocalCheckResult Scaleform_GFx_AS3_GetArrayInd_Multiname(const LocalMultiname& prop_name, uint32_t& ind);

class LocalVM;

// Scaleform::GFx::AS3::VM::Error
class LocalError
{
public:
    LocalError(int id, LocalVM& vm);
    ~LocalError();

    int ID;
    void* Message;
};

// Scaleform::GFx::AS3::VM
class LocalVM
{
public:
    enum { eParamRangeError = 1508 };

    // VM::ThrowRangeError
    void Scaleform_GFx_AS3_VM_ThrowArgumentError(const LocalError& e);
};

struct Traits
{
    uint8_t pad00[0x80];
    LocalVM* pVM;
    LocalVM& GetVM() const { return *pVM; }
};

// Scaleform::GFx::AS3::Instances::fl::Object
class LocalObject
{
public:
    Traits& GetTraits() const { return *pTraits; }
    LocalVM& GetVM() const { return GetTraits().GetVM(); }

    // Object::GetProperty
    LocalCheckResult Scaleform_GFx_AS3_Object_GetProperty(const LocalMultiname& prop_name, Value& value);

    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x18];
};

// Scaleform::GFx::AS3::Instances::fl_utils::ByteArray
class ByteArray : public LocalObject
{
public:
    LocalCheckResult Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_GetProperty(const LocalMultiname& prop_name, Value& value);

    uint32_t GetLength() const { return Length; }

    uint8_t Get(uint32_t ind) const
    {
        if (ind < GetLength())
            return Data[ind];
        LocalVM& vm = GetVM();
        vm.Scaleform_GFx_AS3_VM_ThrowArgumentError(LocalError(LocalVM::eParamRangeError, vm));
        return 0;
    }

    uint32_t Length;        // 0x48
    uint8_t* Data;          // 0x50
};

LocalCheckResult ByteArray::Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_GetProperty(const LocalMultiname& prop_name, Value& value)
{
    uint32_t ind;
    if (Scaleform_GFx_AS3_GetArrayInd_Multiname(prop_name, ind))
    {
        if (ind < GetLength())
        {
            value.Scaleform_GFx_AS3_Value_SetUInt32(Get(ind));
            return true;
        }
        return false;
    }
    return LocalObject::Scaleform_GFx_AS3_Object_GetProperty(prop_name, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_GetProperty

// @f4 0x1422a3780  Scaleform/gfx/as3/obj/utils/as3_obj_utils_proxy.cpp:227
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_GetProperty {
namespace Scaleform {

typedef uint64_t UPInt;
typedef int64_t SPInt;

namespace GFx {

struct ASStringNode;

namespace AS3 {

class VM;
class Traits;
class VTable;
class Object;
class Multiname;
class SlotInfo;
class Value;

namespace Instances {
namespace fl_utils {
class Proxy;
}
}

class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}

    operator bool() const { return Result; }

private:
    bool Result;
};

class AbsoluteIndex {
public:
    explicit AbsoluteIndex(SPInt ind) : Index(ind) {}

    SPInt Index;
};

extern "C" {
Value* Scaleform_GFx_AS3_Value_ctor_Object(Value* self, Object* v);
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kThunkFunction = 6,
        kThunkClosure = 7,
        kVTableInd = 8,
        kVTableIndClosure = 9,
        kString = 10,
        kFunction = 11,
        kObject = 12,
        kClass = 13,
        kNamespace = 14,
        kMethodClosure = 15
    };

    union Extra {
        void* pWeakProxy;
    };

    union VU {
        void* VPtr;
        Object* VObj;
        ASStringNode* VStr;
        uint64_t Raw0;
    };

    enum NoInitTag { kNoInit };

    Value() : Flags(kUndefined) {
        Bonus.pWeakProxy = NULL;
    }

    explicit Value(NoInitTag) {}

    ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1Fu);
    }

    bool IsWeakRef() const {
        return (Flags & 0x200u) != 0;
    }

    void Swap(Value& other);

private:
    void ReleaseWeakRef();
    void ReleaseInternal();

    unsigned long Flags;
    Extra Bonus;
    VU value;
    uint64_t AuxValue;
};

class SlotInfo {
public:
    CheckResult GetSlotValueUnsafe(Value& value, Object* obj) const;
};

class VTable {
public:
    Value GetValue(AbsoluteIndex ind) const;
};

class Traits {
public:
    VM& GetVM() const { return *pVM; }
    VTable& GetVT() const;

    uint64_t BaseField0;
    uint64_t BaseField1;
    uint64_t BaseField2;
    uint64_t BaseField3;
    uint64_t BaseField4;
    uint64_t BaseField5;
    uint64_t BaseField6;
    uint64_t BaseField7;
    uint64_t BaseField8;
    uint64_t BaseField9;
    uint64_t BaseField10;
    uint64_t BaseField11;
    uint64_t BaseField12;
    uint64_t BaseField13;
    uint64_t BaseField14;
    uint64_t BaseField15;
    VM* pVM;
};

class VM {
public:
    bool IsException() const { return HandleException; }

private:
    friend class Instances::fl_utils::Proxy;

    void ExecuteInternalUnsafe(
        const Value& funct,
        const Value& _this,
        Value& result,
        unsigned int argc,
        const Value* argv,
        bool discard_result);

    uint64_t VMField0;
    uint64_t VMField1;
    uint64_t VMField2;
    uint64_t VMField3;
    uint64_t VMField4;
    uint64_t VMField5;
    uint64_t VMField6;
    uint64_t VMField7;
    uint64_t VMField8;
    uint64_t VMField9;
    uint64_t VMField10;
    uint64_t VMField11;
    uint64_t VMField12;
    uint64_t VMField13;
    uint64_t VMField14;
    uint64_t VMField15;
    uint64_t VMField16;
    uint64_t VMField17;
    uint64_t VMField18;
    uint64_t VMField19;
    uint64_t VMField20;
    bool HandleException;
};

const SlotInfo* FindFixedSlot(
    VM& vm,
    const Traits& t,
    const Multiname& mn,
    UPInt& index,
    Object* obj);

class GASRefCountBase {
public:
    virtual ~GASRefCountBase();

    uint64_t RefCountAndFlags;
    void* pRCC;
    uint64_t AllocNode;
    uint64_t AllocNode2;
};

class Object : public GASRefCountBase {
public:
    Traits& GetTraits() const { return *pTraits; }
    VM& GetVM() const { return GetTraits().GetVM(); }

    Traits* pTraits;
    uint64_t DynAttrs0;
    uint64_t DynAttrs1;
};

namespace Instances {

namespace fl {

class Object : public AS3::Object {
public:
};

}  // namespace fl

namespace fl_utils {

class Proxy : public Instances::fl::Object {
protected:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    long GetMethodInd(const char* name) const;
    CheckResult MakeName(const Multiname& prop_name, Value& value) const;

    long callPropertyInd;
    long deletePropertyInd;
    long getDescendantsInd;
    long getPropertyInd;
    long hasPropertyInd;
    long isAttributeInd;
    long nextNameInd;
    long nextNameIndexInd;
    long nextValueInd;
    long setPropertyInd;
};

}  // namespace fl_utils
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x1422a3780
Scaleform::GFx::AS3::CheckResult
Scaleform::GFx::AS3::Instances::fl_utils::Proxy::GetProperty(
    const Multiname& prop_name,
    Value& value) {
    VM& vm = GetVM();
    UPInt index;
    const SlotInfo* si = FindFixedSlot(vm, GetTraits(), prop_name, index, this);
    if (si != NULL) {
        Value v;
        if (si->GetSlotValueUnsafe(v, this)) {
            v.Swap(value);
            return true;
        }
    }

    if (getPropertyInd < 0) {
        getPropertyInd = GetMethodInd("getProperty");
    }

    Value funct = GetTraits().GetVT().GetValue(AbsoluteIndex(getPropertyInd));
    Value name;
    if (!MakeName(prop_name, name)) {
        return false;
    }

    {
        Value _this(Value::kNoInit);
        Value* pThis = Scaleform_GFx_AS3_Value_ctor_Object(&_this, this);
        Value result;
        vm.ExecuteInternalUnsafe(funct, *pThis, result, 1, &name, false);
        result.Swap(value);
    }

    return !vm.IsException();
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_GetProperty

// @f4 0x1422a3a90  Scaleform/gfx/as3/obj/utils/as3_obj_utils_proxy.cpp:347
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_HasProperty {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Utils/AS3_Obj_Utils_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422a3a90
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
class MemoryHeap;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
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
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b);
}}
namespace Scaleform {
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
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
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
template<class C>
class Ptr
{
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
struct ASStringNode
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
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
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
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
class CheckResult
{
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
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
    inline
    Value() : Flags(kUndefined)
    {
    }
    explicit Value(Object* v);
    ~Value()
    {
        Release();
    }
public:
    void Swap(Value& other);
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
    bool Convert2Boolean() const;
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
// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value Scaleform_GFx_AS3_Value_ctor_Object(Object* v);

template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace Alg {
template <>
inline
void Swap<GFx::AS3::Value>(GFx::AS3::Value& l, GFx::AS3::Value& r)
{
    l.Swap(r);
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
protected:
    SPInt Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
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
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class CallFrame;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Multiname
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
const SlotInfo*
FindFixedSlot(VM& vm, const Traits& t, const Multiname& mn, UPInt& index, Object* obj);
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
    VTable& GetVT();
public:
    inline const SlotInfo* FindFixedSlot(
        const Multiname& name,
        UPInt& index
        )
    {
        return AS3::FindFixedSlot(GetVM(), GetTraits(), name, index, this);
    }
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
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
    VTable& GetVT() const;
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
inline
VTable& Object::GetVT()
{
    return GetTraits().GetVT();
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VRFBase
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
private:
	void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
public:
    inline
    void Execute(const Value& func, const Value& _this,
                 Value& result, unsigned argc, const Value* argv)
    {
        Value _result;
        ExecuteInternalUnsafe(func, _this, _result, argc, argv);
        Alg::Swap(_result, result);
    }
};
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
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    class Proxy : public Instances::fl::Object
    {
    protected:
        CheckResult MakeName(const Multiname& prop_name, Value& name) const;
        SInt32 GetMethodInd(const char* name) const;
        virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);
    public:
        mutable SInt32  callPropertyInd;
        mutable SInt32  deletePropertyInd;
        mutable SInt32  getDescendantsInd;
        mutable SInt32  getPropertyInd;
        mutable SInt32  hasPropertyInd;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem>
{
public:
    Value GetValue(AbsoluteIndex ind) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    bool Proxy::HasProperty(const Multiname& prop_name, bool check_prototype)
    {
        (check_prototype);
        UPInt index;
        const SlotInfo* si = FindFixedSlot(prop_name, index);
        if (si)
            return true;
        bool result = false;
        VM& vm = GetVM();
        if (hasPropertyInd < 0)
            hasPropertyInd = GetMethodInd("hasProperty");
        const Value funct = GetVT().GetValue(AbsoluteIndex(hasPropertyInd));
        Value r;
        Value name;
        if (!MakeName(prop_name, name))
            return false;
        vm.Execute(
            funct,
            Scaleform_GFx_AS3_Value_ctor_Object(this),
            r,
            1,
            &name
            );
        result = r.Convert2Boolean();
        return result;
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_HasProperty

// @f4 0x1422a3d40  Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.h:523
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_ByteArray_MakeInstance {
// src: PC_PDB_2019 0x1422a3d40
// Allocates and constructs an AS3 ByteArray instance from its InstanceTraits.

extern void* Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_vftable;

struct ByteArrayClassObj
{
    uint8_t pad00[0x50];
    uint32_t DefaultEncoding;
};

extern ByteArrayClassObj* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(const void* pTraits);

namespace Scaleform
{
    template <typename T>
    class Pickable
    {
    public:
        T* pV;
        explicit Pickable(T* p) : pV(p) {}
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
                class Traits : public AS3::Traits
                {
                };

                namespace fl_utils
                {
                    class ByteArray;
                }
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                        friend class Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray;
                    protected:
                        void* vtable;
                        uint8_t pad08[0x38];
                        Object(InstanceTraits::Traits& t);
                    };
                }

                namespace fl_utils
                {
                    struct ByteArrayData
                    {
                        uint8_t* Data;
                        size_t Size;
                        size_t Capacity;
                        void Init() { Data = 0; Size = 0; Capacity = 0; }
                    };

                    class ByteArray : public fl::Object
                    {
                    public:
                        uint32_t Encoding : 3;
                        uint32_t Cached : 1;
                        uint32_t Flag4 : 1;
                        uint32_t Position;
                        uint32_t Length;
                        uint32_t pad4c;
                        ByteArrayData Arr;
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_utils
                {
                    class ByteArray : public Traits
                    {
                    public:
                        static Pickable<Instances::fl_utils::ByteArray> MakeInstance(ByteArray& t);
                    };
                }
            }
        }
    }
}

Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray>
Scaleform::GFx::AS3::InstanceTraits::fl_utils::ByteArray::MakeInstance(ByteArray& t)
{
    Instances::fl_utils::ByteArray* ba = static_cast<Instances::fl_utils::ByteArray*>(t.Alloc());
    if (ba)
    {
        new (ba) Instances::fl::Object(t);
        ba->vtable = &Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_vftable;
        ba->Encoding = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(&t)->DefaultEncoding;
        ba->Cached = 0;
        ba->Flag4 = 0;
        ba->Position = 0;
        ba->Length = 0;
        ba->Arr.Init();
        return Pickable<Instances::fl_utils::ByteArray>(ba);
    }
    return Pickable<Instances::fl_utils::ByteArray>(0);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_ByteArray_MakeInstance

// @f4 0x1422a3f00  Scaleform/gfx/as3/obj/utils/as3_obj_utils_timer.h:196
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_MakeInstance {
// src: PC_PDB_2019 0x1422a3f00

extern const void* Scaleform_GFx_AS3_Instances_fl_utils_Timer_vftable;   // Instances::fl_utils::Timer vtable

namespace Scaleform {

template<class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}

    T* pV;
};

namespace GFx { namespace AS3 {

class Traits
{
public:
    void* Alloc() const;
};

namespace InstanceTraits {

class Traits : public AS3::Traits
{
};

namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits
{
};
}

namespace fl_utils {
class Timer;
}

}

namespace Instances {

namespace fl_events {

class EventDispatcher
{
public:
    const void* vtable;
    uint64_t unk08[0x0a];

protected:
    EventDispatcher(InstanceTraits::Traits& t);
};

}

namespace fl_utils {

class Timer : public fl_events::EventDispatcher
{
public:
    Timer(InstanceTraits::Traits& t)
        : fl_events::EventDispatcher(t)
    {
        vtable = &Scaleform_GFx_AS3_Instances_fl_utils_Timer_vftable;
        pIntervalTimer = 0;
        DelayTime = 0;
        RepeatCount = 0;
    }

    void* pIntervalTimer;   // +0x58
    uint64_t DelayTime;     // +0x60
    uint64_t RepeatCount;   // +0x68
};

}

}

namespace InstanceTraits { namespace fl_utils {

class Timer : public fl_events::EventDispatcher
{
public:
    static Pickable<Instances::fl_utils::Timer> MakeInstance(Timer& t);
};

Pickable<Instances::fl_utils::Timer> Timer::MakeInstance(Timer& t)
{
    return Pickable<Instances::fl_utils::Timer>(new (t.Alloc()) Instances::fl_utils::Timer(t));
}

} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_utils_Timer_MakeInstance

// @f4 0x1422a3f80  Scaleform/gfx/as3/obj/utils/as3_obj_utils_proxy.cpp:161
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_MakeName {
// src: PC_PDB_2019 0x1422a3f80 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, constructor, GetPtr)
    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* object) : pV(object) {}

        T* GetPtr() const { return pV; }

        T* pV;
    };

    namespace GFx
    {
        // src: PDB 1.10.155 (members, AddRef, Release, ReleaseNode)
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
            uint8_t unknown01c[0x8];
        };

        // src: PDB 1.10.155 (member)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base)
        class ASConstString : protected ASStringNodeHolder
        {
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

        // src: PDB 1.10.155 (member, GetEmptyStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

            uint8_t unknown000[0x40];
            ASStringNode EmptyStringNode;
        };

        // src: PDB 1.10.155 (members, CreateEmptyString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateEmptyString() const { return ASString(pStringManager->GetEmptyStringNode()); }

            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };

            // src: PDB 1.10.155 (base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (enum values)
                enum MultinameKind
                {
                    MN_QName = 0
                };

                // src: PDB 1.10.155 (enum values)
                enum MultinameKindBits
                {
                    MN_NS_Mask = 3,
                    MN_NS_Qualified = 0,
                    MN_NS_Runtime = 1
                };
            }

            // src: PDB 1.10.155 (member, constructor, destructor, conversion)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}

                operator bool() const { return Result; }

                bool Result;
            };

            class Object;

            // src: PDB 1.10.155 (Convert2String, Assign, Pick, operator=, layout)
            class Value
            {
            public:
                CheckResult Convert2String(ASString& result) const;

                void Assign(const Value& other);
                void Pick(Object* object);

                template <class T>
                void Pick(Pickable<T> object)
                {
                    Pick(object.GetPtr());
                }

                Value& operator=(const Value& other)
                {
                    Assign(other);
                    return *this;
                }

                template <class T>
                Value& operator=(Pickable<T> object)
                {
                    Pick(object);
                    return *this;
                }

                uint8_t unknown000[0x20];
            };

            class VM;

            // src: PDB 1.10.155 (member, GetVM, Alloc)
            class Traits
            {
            public:
                VM& GetVM() const { return *pVM; }
                void* Alloc() const;

                uint8_t unknown000[0x80];
                VM* pVM;
            };

            namespace InstanceTraits
            {
                // src: PDB 1.10.155 (base)
                class Traits : public AS3::Traits
                {
                };
            }

            template <class T> class SPtr;

            // src: PDB 1.10.155 (member, operator*)
            template <class T>
            class SPtr
            {
            public:
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (base, member, GetInstanceTraits)
                class Traits : public AS3::Traits
                {
                public:
                    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

                    uint8_t unknown088[0x40];
                    SPtr<InstanceTraits::Traits> ITraits;
                };

                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class QName : public ClassTraits::Traits
                    {
                    };
                }
            }

            // src: PDB 1.10.155 (members, GetStringManager, GetClassTraitsQName, IsException)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                const ClassTraits::fl::QName& GetClassTraitsQName() const { return *TraitsQName; }
                bool IsException() const { return HandleException; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x90];
                bool HandleException;
                uint8_t unknown0a9[0x177];
                SPtr<ClassTraits::fl::QName> TraitsQName;
            };

            // src: PDB 1.10.155 (base, member, GetTraits, GetVM, GetStringManager)
            class Object
            {
            public:
                AS3::Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                uint8_t unknown000[0x28];
                SPtr<AS3::Traits> pTraits;
                uint8_t unknown030[0x10];
            };

            namespace InstanceTraits
            {
                namespace fl
                {
                    class QName;
                }
            }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base)
                    class Object : public AS3::Object
                    {
                    };

                    class Namespace;

                    // src: PDB 1.10.155 (base, constructor)
                    class QName : public Instances::fl::Object
                    {
                        friend class InstanceTraits::fl::QName;

                    protected:
                        QName(InstanceTraits::Traits& traits, const ASString& localName, Namespace* space);
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, MakeInstance)
                    class QName : public InstanceTraits::Traits
                    {
                    public:
                        Pickable<Instances::fl::QName> MakeInstance(InstanceTraits::Traits& traits, const ASString& localName,
                                                                    Instances::fl::Namespace* space)
                        {
                            return Pickable<Instances::fl::QName>(new (traits.Alloc()) Instances::fl::QName(traits, localName, space));
                        }
                    };
                }
            }

            // src: PDB 1.10.155 (members, kind tests, GetName, GetNamespace)
            class Multiname
            {
            public:
                Abc::MultinameKind GetKind() const { return Kind; }
                Abc::MultinameKindBits getNamespaceBits() const
                {
                    return static_cast<Abc::MultinameKindBits>(static_cast<unsigned int>(Kind) &
                                                               static_cast<unsigned int>(Abc::MN_NS_Mask));
                }
                bool IsQName() const
                {
                    const Abc::MultinameKindBits bits = getNamespaceBits();
                    return bits == Abc::MN_NS_Qualified || bits == Abc::MN_NS_Runtime;
                }

                const Value& GetName() const { return Name; }
                Instances::fl::Namespace& GetNamespace() const;   // Multiname::GetNamespace (src: PDB 1.10.155)

                Abc::MultinameKind Kind;
                uint8_t unknown004[0xc];
                Value Name;
            };

            namespace Instances
            {
                namespace fl_utils
                {
                    // src: PDB 1.10.155 (base, members, MakeName)
                    class Proxy : public Instances::fl::Object
                    {
                    protected:
                        CheckResult MakeName(const Multiname& prop_name, Value& name) const;

                    public:
                        long callPropertyInd;
                        long deletePropertyInd;
                        long getDescendantsInd;
                        long getPropertyInd;
                        long hasPropertyInd;
                        long isAttributeInd;
                        long nextNameInd;
                        long nextNameIndexInd;
                        long nextValueInd;
                        long setPropertyInd;
                    };

                    CheckResult Proxy::MakeName(const Multiname& prop_name, Value& name) const
                    {
                        VM& machine = GetVM();

                        if (prop_name.IsQName())
                        {
                            // a qualified name becomes a new QName object built from its string form
                            StringManager& strings = GetStringManager();
                            const Value& nameValue = prop_name.GetName();
                            ASString str_name = strings.CreateEmptyString();

                            if (!nameValue.Convert2String(str_name))
                            {
                                return false;
                            }

                            InstanceTraits::fl::QName& qnameTraits =
                                static_cast<InstanceTraits::fl::QName&>(machine.GetClassTraitsQName().GetInstanceTraits());
                            name = qnameTraits.MakeInstance(qnameTraits, str_name, &prop_name.GetNamespace());
                        }
                        else
                        {
                            // any other kind of name is handed over as it is
                            name = prop_name.GetName();
                        }

                        return !machine.IsException();
                    }
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_MakeName

// @f4 0x1422a4400  Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.cpp:938
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ReadUTFBytes {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }   // 0x1420c65c0 where not inlined

    const char*      pData;      // guessed names: Scaleform ASStringNode
    class ASStringManager* pManager;
    ASStringNode*    pLower;
    int              RefCount;   // at 0x18
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, unsigned __int64 length);
    ASStringNode* CreateStringNode(const wchar_t* pwstr, __int64 length);
};

class ASConstString
{
public:
    explicit ASConstString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASConstString() { pNode->Release(); }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) {}

    // 0x142071a30 where not inlined.
    void operator=(const ASString& src)
    {
        ASStringNode* pnode = src.pNode;
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};

namespace AS3 {

class CheckResult
{
public:
    bool Result;
};

// Guessed: the AS3 string manager holds the built-in string nodes, then the GFx string manager.
class StringManager
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    ASStringNode*    Builtins[65];
    ASStringManager* pStringManager;   // at 0x208
};

// Reduced layouts: only the fields this function reads.
class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManagerRef; }

    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;   // meaning unknown
    StringManager*   pStringManagerRef;   // guessed name, at 0x10
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 uiUnknown58;
    unsigned __int64 uiUnknown60;
    unsigned __int64 uiUnknown68;
    unsigned __int64 uiUnknown70;
    unsigned __int64 uiUnknown78;
    VM*              pVM;   // guessed name, at 0x80
};

namespace Instances {
namespace fl {

class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    unsigned __int64 uiUnknown00;   // meaning unknown (vtable, GC links)
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    Traits*          pTraits;   // guessed name, at 0x28
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
};

}

namespace fl_utils {

template <class T>
class ArrayLH_POD
{
public:
    T*               Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

class ByteArray : public fl::Object
{
public:
protected:
    CheckResult ReadUTFBytes(ASString& result, unsigned long len);
    void ThrowEOFError();
public:

    unsigned int  Encoding : 3;
    unsigned int  Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char> Data;   // at 0x50
};

}
}
}
}
}

// src: PC_PDB_2019 0x1422a4400
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::ReadUTFBytes(Scaleform::GFx::ASString& result, unsigned long len)
{
    CheckResult kResult;
    if (Position + len > Data.Size)
    {
        ThrowEOFError();
        kResult.Result = false;
        return kResult;
    }

    if (len > 2)
    {
        const unsigned char* pdata = Data.Data + Position;
        // UTF-8 byte order mark.
        if (pdata[0] == 0xEF && pdata[1] == 0xBB && pdata[2] == 0xBF)
        {
            Position += 3;
            len -= 3;
        }
    }
    result = ASString(GetVM().GetStringManager().GetStringManager().CreateStringNode(
        reinterpret_cast<const char*>(Data.Data + Position), len));
    Position += len;
    kResult.Result = true;
    return kResult;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ReadUTFBytes

// @f4 0x1422a4730  Scaleform/gfx/as3/obj/utils/as3_obj_utils_proxy.cpp:195
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_SetProperty {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Utils/AS3_Obj_Utils_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422a4730
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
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
class MemoryHeap;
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
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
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
    const MemoryHeap* pHeap;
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
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b);
}}
namespace Scaleform {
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
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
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
template<class C>
class Ptr
{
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
struct ASStringNode
{
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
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
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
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
class CheckResult
{
public:
    CheckResult(bool r)
        : Result(r)
    {
    }
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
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
    inline
    Value(const Value& other)
    : Flags(other.Flags)
    , Bonus(other.Bonus)
    , value(other.value)
    {
        other.AddRef();
    }
    inline
    Value() : Flags(kUndefined)
    {
    }
    explicit Value(Object* v);
    ~Value()
    {
        Release();
    }
public:
    void Swap(Value& other);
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
    void AddRefInternal() const;
    void ReleaseInternal();
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    inline
    void AddRef() const
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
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
// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value Scaleform_GFx_AS3_Value_ctor_Object(Object* v);

template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
}}}
namespace Scaleform { namespace Alg {
template <>
inline
void Swap<GFx::AS3::Value>(GFx::AS3::Value& l, GFx::AS3::Value& r)
{
    l.Swap(r);
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
protected:
    SPInt Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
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
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class SlotInfo
{
public:
    CheckResult SetSlotValue(VM& vm, const Value& v, Object* const obj) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Multiname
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
const SlotInfo*
FindFixedSlot(VM& vm, const Traits& t, const Multiname& mn, UPInt& index, Object* obj);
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
    VTable& GetVT();
public:
    inline const SlotInfo* FindFixedSlot(
        const Multiname& name,
        UPInt& index
        )
    {
        return AS3::FindFixedSlot(GetVM(), GetTraits(), name, index, this);
    }
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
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
    VTable& GetVT() const;
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
inline
VTable& Object::GetVT()
{
    return GetTraits().GetVT();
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
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase
{
public:
    struct Page
    {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase
{
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
    };
private:
    UInt16      MaxReservedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
typedef ValueRegisterFile RegistersType;
class XMLSupport : public GASRefCountBase
{
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    typedef ValueStack OpStackType;
public:
    bool IsException() const
    {
        return HandleException;
    }
private:
	void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
public:
    inline
    void Execute(const Value& func, const Value& _this,
                 Value& result, unsigned argc, const Value* argv)
    {
        Value _result;
        ExecuteInternalUnsafe(func, _this, _result, argc, argv);
        Alg::Swap(_result, result);
    }
private:
    class GCGuard
    {
    };
private:
    bool                Initialized;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
    SPtr<XMLSupport>    XMLSupport_;
    OpStackType         OpStack;
    RegistersType       RegisterFile;
    ScopeStackType      ScopeStack;
    bool                HandleException;
};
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
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    class Proxy : public Instances::fl::Object
    {
    protected:
        CheckResult MakeName(const Multiname& prop_name, Value& name) const;
        SInt32 GetMethodInd(const char* name) const;
        virtual CheckResult SetProperty(const Multiname& prop_name, const Value& value);
    public:
        mutable SInt32  callPropertyInd;
        mutable SInt32  deletePropertyInd;
        mutable SInt32  getDescendantsInd;
        mutable SInt32  getPropertyInd;
        mutable SInt32  hasPropertyInd;
        mutable SInt32  isAttributeInd;
        mutable SInt32  nextNameInd;
        mutable SInt32  nextNameIndexInd;
        mutable SInt32  nextValueInd;
        mutable SInt32  setPropertyInd;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem>
{
public:
    Value GetValue(AbsoluteIndex ind) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    CheckResult Proxy::SetProperty(const Multiname& prop_name, const Value& value)
    {
        VM& vm = GetVM();
        UPInt index;
        const SlotInfo* si = FindFixedSlot(prop_name, index);
        if (si)
            return si->SetSlotValue(vm, value, this);
        if (setPropertyInd < 0)
            setPropertyInd = GetMethodInd("setProperty");
        const Value funct = GetVT().GetValue(AbsoluteIndex(setPropertyInd));
        Value result;
        Value args[2] = {Value(), value};
        if (!MakeName(prop_name, args[0]))
            return false;
        vm.Execute(
            funct,
            Scaleform_GFx_AS3_Value_ctor_Object(this),
            result,
            2,
            args
            );
        return !vm.IsException();
    }
}}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_Proxy_SetProperty

// @f4 0x1422a5bb0  Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.cpp:396
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readMultiByte {
extern const char *Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ASCII_Names[], *Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_UTF8_Names[], *Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_UTF16_Names[];
namespace Scaleform {
namespace GFx {
class ASStringManager;
struct ASStringNode {
  const char *pData;
  ASStringManager *pManager;
  ASStringNode *pLower;
  unsigned long RefCount, HashFlags, Size;
  void ReleaseNode();
  void release() {
    if (!--RefCount)
      ReleaseNode();
  }
};
class ASString {
public:
  ASStringNode *pNode;
  explicit ASString(ASStringNode *node) : pNode(node) { ++pNode->RefCount; }
  ~ASString() { pNode->release(); }
  ASString &operator=(const ASString &other) {
    ASStringNode *next = other.pNode;
    ++next->RefCount;
    pNode->release();
    pNode = next;
    return *this;
  }
};
class ASStringManager {
public:
  ASStringNode *CreateStringNode(const char *, unsigned __int64);
  ASStringNode *CreateStringNode(const wchar_t *, __int64);
};
namespace AS3 {
struct StringManager {
  void *Builtins[65];
  ASStringManager *pStringManager;
};
class VM {
public:
  enum ErrorID { UnknownCharset = 1508 };
  class Error {
    int ID;
    ASString Message;

  public:
    Error(ErrorID id, VM &vm);
  };
  void *base[2];
  StringManager &StringManagerRef;
  void ThrowUninitializedError(const Error &);
};
struct Traits {
  char objectState[128];
  VM *pVM;
};
namespace Instances {
namespace fl_utils {
class ByteArray {
  char objectState[40];
  Traits *pTraits;
  void *pSlots, *pDynamicAttrs;
  unsigned EncodingAndEndian;
  unsigned long Position, Length;
  struct {
    unsigned char *data;
    size_t size;
    size_t capacity;
  } Data;
  ASStringManager *strings() {
    return pTraits->pVM->StringManagerRef.pStringManager;
  }

protected:
  void ThrowEOFError();

private:
  static bool hasCharset(const ASString &charSet, const char *const *aliases) {
    for (unsigned i = 0; aliases[i]; ++i)
      if (strcmp(charSet.pNode->pData, aliases[i]) == 0)
        return true;
    return false;
  }

public:
  void readMultiByte(ASString &, unsigned long, const ASString &);
};

// src: PC_PDB_2019 0x1422a5bb0
void ByteArray::readMultiByte(ASString &result, unsigned long length,
                              const ASString &charSet) {
  if (hasCharset(charSet, Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_ASCII_Names)) {
    unsigned long count = length < Length ? length : Length;
    result = ASString(strings()->CreateStringNode(
        reinterpret_cast<const char *>(Data.data + Position), count));
    Position += count;
    return;
  }
  if (hasCharset(charSet, Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_UTF8_Names)) {
    if (Position + length > Data.size) {
      ThrowEOFError();
      return;
    }
    if (length > 2) {
      const unsigned char *bytes = Data.data + Position;
      if (bytes[0] == 0xef && bytes[1] == 0xbb && bytes[2] == 0xbf) {
        Position += 3;
        length -= 3;
      }
    }
    result = ASString(strings()->CreateStringNode(
        reinterpret_cast<const char *>(Data.data + Position), length));
    Position += length;
    return;
  }
  if (hasCharset(charSet, Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_UTF16_Names)) {
    unsigned long count = length < Length ? length : Length;
    result = ASString(strings()->CreateStringNode(
        reinterpret_cast<const wchar_t *>(Data.data + Position), count));
    Position += count;
    return;
  }
  {
    VM &vm = *pTraits->pVM;
    vm.ThrowUninitializedError(VM::Error(VM::UnknownCharset, vm));
  }
}
} // namespace fl_utils
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_readMultiByte

// @f4 0x1422a6170  Scaleform/kernel/sf_hash.h:829
namespace ns_Scaleform_HashSetBase_setRawCapacity_AS3_Value_HashFunctor {
// src: PC_PDB_2019 0x1422a6170

extern "C" void Scaleform_RefCountImpl_Release(void* p);

namespace Scaleform {
namespace Alg {
uint8_t UpperBit(size_t val);
}

struct AllocInfo {
    uint32_t StatId;
    __forceinline AllocInfo(uint32_t id) : StatId(id) {}
};

class MemoryHeap {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void* Alloc(size_t size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, size_t newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAutoHeapAlign(const void* pthis, size_t size, size_t align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* pthis, size_t size, const AllocInfo* info = 0);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int SID>
struct AllocatorLH {
    __forceinline static void* Alloc(const void* pheapAddr, size_t size) {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    __forceinline static void Free(void* ptr) {
        Scaleform_Memory_pGlobalHeap->Free(ptr);
    }
};

template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;

    struct NodeHashF {
        __forceinline size_t operator()(const HashNode& data) const {
            return HashF()(data.First);
        }
    };
    struct NodeAltHashF {};
};

template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetCachedEntry {
public:
    ptrdiff_t NextInChain;
    size_t HashValue;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF>
class HashsetNodeEntry {
public:
    ptrdiff_t NextInChain;
    C Value;

    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void Free() {
        Value.~C();
        NextInChain = -2;
    }
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    enum { HashMinSize = 8 };
    struct TableType {
        size_t EntryCount;
        size_t SizeMask;
    };

    TableType* pTable;

    __forceinline HashSetBase() : pTable(0) {}

    __forceinline Entry& E(size_t index) {
        return *(reinterpret_cast<Entry*>(pTable + 1) + index);
    }

    void Clear();

private:
    template <class CRef>
    void add(void* pheapAddr, const CRef& key, size_t hashValue);
    void setRawCapacity(void* pheapAddr, size_t newSize);
};
}

extern "C" size_t Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const void* hf, const void* val);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* val);

namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t flagsHi;
    uint64_t Bonus;
    uint64_t val0;
    uint64_t val1;

private:
    void ReleaseWeakRef();
public:

    __forceinline KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1f);
    }
    __forceinline bool IsWeakRef() const {
        return ((Flags >> 9) & 1) != 0;
    }

    __forceinline ~Value() {
        if (GetKind() > kVTableIndClosure) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }

    struct HashFunctor {
        __forceinline size_t operator()(const Value& v) const {
            return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(this, &v);
        }
    };
};
}}}

typedef Scaleform::GFx::AS3::Value AS3Val;
typedef Scaleform::HashNode<AS3Val, AS3Val, AS3Val::HashFunctor> NodeT;
typedef NodeT::NodeHashF HashFT;
typedef Scaleform::AllocatorLH<AS3Val, 2> AllocT;
typedef Scaleform::HashsetCachedNodeEntry<NodeT, HashFT> EntryT;
typedef Scaleform::HashSetBase<NodeT, HashFT, NodeT::NodeAltHashF, AllocT, EntryT> SelfSet;

template <>
void SelfSet::setRawCapacity(void* pheapAddr, size_t newSize) {

    if (newSize == 0) {
        Clear();
        return;
    }
    if (newSize < HashMinSize) {
        newSize = HashMinSize;
    } else {
        newSize = size_t(1) << (Scaleform::Alg::UpperBit(newSize - 1) + 1);
    }
    SelfSet newHash;
    newHash.pTable = static_cast<TableType*>(
        AllocT::Alloc(pheapAddr, sizeof(TableType) + sizeof(EntryT) * newSize));
    newHash.pTable->EntryCount = 0;
    newHash.pTable->SizeMask = newSize - 1;
    for (size_t i = 0; i < newSize; ++i) {
        newHash.E(i).NextInChain = -2;
    }
    if (pTable) {
        for (size_t i = 0, n = pTable->SizeMask; i <= n; ++i) {
            EntryT* e = &E(i);
            if (!e->IsEmpty()) {
                newHash.add<NodeT>(pheapAddr, e->Value, HashFT()(e->Value));
                e->Free();
            }
        }
        AllocT::Free(pTable);
    }
    pTable = newHash.pTable;
}
}   // namespace ns_Scaleform_HashSetBase_setRawCapacity_AS3_Value_HashFunctor

// @f4 0x1422a6470  Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.cpp:501
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_toString {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }   // 0x1420c65c0 where not inlined

    const char*      pData;      // guessed names: Scaleform ASStringNode
    class ASStringManager* pManager;
    ASStringNode*    pLower;
    int              RefCount;   // at 0x18
};

class ASStringManager
{
public:
    ASStringNode* CreateStringNode(const char* pstr, unsigned __int64 length);
    ASStringNode* CreateStringNode(const wchar_t* pwstr, __int64 length);
};

class ASConstString
{
public:
    explicit ASConstString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASConstString() { pNode->Release(); }

    ASStringNode* pNode;
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* pnode) : ASConstString(pnode) {}

    // 0x142071a30 where not inlined.
    void operator=(const ASString& src)
    {
        ASStringNode* pnode = src.pNode;
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
};

namespace AS3 {

// Guessed: the AS3 string manager holds the built-in string nodes, then the GFx string manager.
class StringManager
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    ASStringNode*    Builtins[65];
    ASStringManager* pStringManager;   // at 0x208
};

// Reduced layouts: only the fields this function reads.
class VM
{
public:
    StringManager& GetStringManager() const { return *pStringManagerRef; }

    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;   // meaning unknown
    StringManager*   pStringManagerRef;   // guessed name, at 0x10
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    unsigned __int64 uiUnknown00;   // meaning unknown
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
    unsigned __int64 uiUnknown40;
    unsigned __int64 uiUnknown48;
    unsigned __int64 uiUnknown50;
    unsigned __int64 uiUnknown58;
    unsigned __int64 uiUnknown60;
    unsigned __int64 uiUnknown68;
    unsigned __int64 uiUnknown70;
    unsigned __int64 uiUnknown78;
    VM*              pVM;   // guessed name, at 0x80
};

namespace Instances {
namespace fl {

class Object
{
public:
    VM& GetVM() const { return pTraits->GetVM(); }

    unsigned __int64 uiUnknown00;   // meaning unknown (vtable, GC links)
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    Traits*          pTraits;   // guessed name, at 0x28
    unsigned __int64 uiUnknown30;
    unsigned __int64 uiUnknown38;
};

}

namespace fl_utils {

template <class T>
class ArrayLH_POD
{
public:
    T*               Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

class ByteArray : public fl::Object
{
public:
    void toString(ASString& result);

    unsigned int  Encoding : 3;
    unsigned int  Endian : 2;
    unsigned long Position;
    unsigned long Length;
    ArrayLH_POD<unsigned char> Data;   // at 0x50
};

}
}
}
}
}

// src: PC_PDB_2019 0x1422a6470
void Scaleform::GFx::AS3::Instances::fl_utils::ByteArray::toString(Scaleform::GFx::ASString& result)
{
    const unsigned char* pdata = Data.Data;
    unsigned __int64 size = Data.Size;

    if (size > 1)
    {
        // UTF-16 byte order mark, big endian.
        if (pdata[0] == 0xFE && pdata[1] == 0xFF)
        {
            result = ASString(GetVM().GetStringManager().GetStringManager().CreateStringNode(
                reinterpret_cast<const wchar_t*>(pdata + 2), static_cast<__int64>((size - 2) / 2)));
            return;
        }
        // UTF-16 byte order mark, little endian.
        if (pdata[0] == 0xFF && pdata[1] == 0xFE)
        {
            result = ASString(GetVM().GetStringManager().GetStringManager().CreateStringNode(
                reinterpret_cast<const wchar_t*>(pdata + 2), static_cast<__int64>((size - 2) / 2)));
            return;
        }
        // UTF-8 byte order mark.
        if (size > 2 && pdata[0] == 0xEF && pdata[1] == 0xBB && pdata[2] == 0xBF)
        {
            result = ASString(GetVM().GetStringManager().GetStringManager().CreateStringNode(
                reinterpret_cast<const char*>(pdata + 3), size - 3));
            return;
        }
    }
    result = ASString(GetVM().GetStringManager().GetStringManager().CreateStringNode(
        reinterpret_cast<const char*>(pdata), size));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_toString

// @f4 0x1422a66e0  Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.cpp:596
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeBytes {
// src: PC_PDB_2019 0x1422a66e0

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    unsigned long m_pad[6];   // 24 bytes -> refcount at +0x18
    unsigned long m_refcount;
    void ReleaseNode();
    void Release()
    {
        if (--m_refcount == 0)
            ReleaseNode();
    }
};

namespace AS3
{
class VM
{
public:
    enum ErrorID { E_SecurityError = 0x7d6 };
    class Error
    {
    public:
        void* m_vfptr;
        ASStringNode* m_node;
        Error(ErrorID id, VM& vm);
        ~Error() throw() { m_node->Release(); }
    };
    void ThrowSecurityError(Error const& error);
};

class Value
{
public:
    unsigned long Flags;
    unsigned long Bonus;
    unsigned long long value;
};

namespace Instances
{
namespace fl_utils
{
class ByteArray
{
    char m_pad0[0x28];
    void* m_pVMHolder;
    char m_pad1[0x14];
public:
    unsigned long Position;
    unsigned long Length;
    unsigned char* Data;   // +0x50

    void writeBytes(Value const& result, ByteArray* bytes, unsigned long offset, unsigned long length);
protected:
    void Write(void const* src, unsigned long len);
};
}
}
}
}
}

using namespace Scaleform::GFx::AS3;
using Scaleform::GFx::AS3::Instances::fl_utils::ByteArray;

void ByteArray::writeBytes(Value const& result, ByteArray* bytes,
                           unsigned long offset, unsigned long length)
{
    if (!bytes)
        return;
    unsigned long len = bytes->Length;
    unsigned long pos = offset;
    if (len < pos)
        pos = len;
    unsigned long count = length;
    if (count == 0)
        count = len - pos;
    unsigned long remaining = len - pos;
    if (count > remaining)
    {
        void** holder = &m_pVMHolder;
        VM* vm = *(VM**)((char*)*holder + 0x80);
        vm->ThrowSecurityError(VM::Error(VM::E_SecurityError, *vm));
        return;
    }
    if (count == 0)
        return;
    Write(bytes->Data + pos, count);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeBytes

// @f4 0x1422a67b0  Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.cpp:739
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeFile {
struct Child;
struct FindResult;

struct RefObj;
struct TaggedObject;
struct File;
struct DispatchOwner;
struct SysFile;
struct SimpleGuard;
struct String;
void Scaleform_GFx_ASStringNode_ReleaseNode(RefObject*);
void Scaleform_RefCountImpl_Release(Child*);
void Scaleform_RefCountImplCore_dtor(SysFile* arena);
void Scaleform_SysFile_ctor_SF_SysFile(SysFile* arena);
void* Scaleform_GFx_AS3_VM_Error_ctor(FindResult*,uint32_t,void*);
void Scaleform_GFx_AS3_VM_ThrowTypeError(Resource* resource, void* result);
void Scaleform_GFx_AS3_VM_ThrowError(void*,void*);
void* Scaleform_String_ctor_uint64(String* out, void* base, uint32_t count);
bool Scaleform_SysFile_Open(SysFile* arena, void* result, uint32_t first, uint32_t second);

extern void* Scaleform_Memory_pGlobalHeap;

struct RefObj
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t refCount;
};

struct SimpleGuard
{
    void* unk00;
    RefObj* unk08;

    ~SimpleGuard()
    {
        RefObj* obj = unk08;
        if (--obj->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefObject*)obj);
    }
};

struct TaggedObject
{
    void* unk00;
    long refCount;
};

struct DispatchTable
{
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
    void (*unk60)(DispatchOwner* self, TaggedObject* obj);
};

struct DispatchOwner
{
    DispatchTable* unk00;
};

struct ProviderTable
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    uint32_t (*unk48)(File* self, void* arg, uint32_t value);
};

struct File
{
    ProviderTable* unk00;
};

struct SysFile
{
    void* unk00;
    void* unk08;
    File* pFile_pObject;

    ~SysFile()
    {
        File* provider = pFile_pObject;
        if (provider)
            Scaleform_RefCountImpl_Release((Child*)provider);
        Scaleform_RefCountImplCore_dtor(this);
    }
};

struct String
{
    uintptr_t unk00;
};

struct Traits
{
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
    Resource* unk80;
};

struct ContextContent
{
    void* unk00;
    uint8_t* unk08;
    void* unk10;
    void* unk18;
    uint32_t unk20;
};

struct ByteArray
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Traits* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    uint32_t unk48;
    uint32_t unk4c;
    void* unk50;
    void writeFile(void* unused, ContextContent** context);
};

void ByteArray::writeFile(void* unused, ContextContent** filename)
{
    Traits* holder = unk28;
    ContextContent* content = *filename;
    Resource* resource = holder->unk80;
    uint8_t* tail = content->unk08;

    if ((uint8_t*)content == tail + 0x68)
    {
        SimpleGuard guard;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor((FindResult*)&guard, 0x5e3, resource);
        Scaleform_GFx_AS3_VM_ThrowTypeError(resource, result);
    }
    else
    {
        SysFile file;
        Scaleform_SysFile_ctor_SF_SysFile(&file);

        ContextContent* current = *filename;
        uint32_t count = current->unk20;
        void* base = current->unk00;
        String tag;
        void* result = Scaleform_String_ctor_uint64(&tag, base, count);
        bool ok = Scaleform_SysFile_Open(&file, result, 0xb, 0x1b6);

        TaggedObject* released = (TaggedObject*)(tag.unk00 & ~(uintptr_t)3);
        if (_InterlockedDecrement(&released->refCount) == 0)
        {
            DispatchOwner* owner = (*reinterpret_cast<DispatchOwner**>(&Scaleform_Memory_pGlobalHeap));
            owner->unk00->unk60(owner, released);
        }

        if (!ok || file.pFile_pObject->unk00->unk48(file.pFile_pObject, unk50, unk48) != unk48)
        {
            SimpleGuard guard;
            void* errorResult = Scaleform_GFx_AS3_VM_Error_ctor((FindResult*)&guard, 0x5dd, resource);
            Scaleform_GFx_AS3_VM_ThrowError(resource, errorResult);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeFile

// @f4 0x1422a6bc0  Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.cpp:684
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeObject {
namespace Scaleform { namespace GFx {
class ASStringNode { public: void Release() { if (--RefCount == 0) ReleaseNode(); } void ReleaseNode(); uint8_t pad[0x18]; int RefCount; };
class ASString {
public:
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};
namespace AS3 {
class Value;
class VM {
public:
    enum ErrorID { eNotImplementedYet = 1001 };
    class Error {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void Scaleform_GFx_AS3_VM_ThrowError(const Error& e);   // ThrowError
};
class Traits { public: uint8_t pad[0x80]; VM* pVM; };
namespace Instances { namespace fl_utils {
class ByteArray {
public:
    virtual ~ByteArray();
    VM& GetVM() const { return *pTraits->pVM; }
    void writeObject(const Value& result, const Value& value);
    uint64_t unk08, unk10, unk18, unk20;
    Traits* pTraits;   // 28
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422a6bc0
void Instances::fl_utils::ByteArray::writeObject(const Value&, const Value&) {
    VM& vm = GetVM();
    vm.Scaleform_GFx_AS3_VM_ThrowError(VM::Error(VM::eNotImplementedYet, vm));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeObject

// @f4 0x1422a6d80  Scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.cpp:723
namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUTFBytes {
// src: PC_PDB_2019 0x1422a6d80
namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void ReleaseNode();
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    const char* pData;        // +0x00
    void* pManager;           // +0x08
    ASStringNode* pNextAlloc; // +0x10
    int RefCount;             // +0x18
    unsigned int HashFlags;   // +0x1c
    unsigned int Size;        // +0x20
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    const char* ToCStr() const { return pNode->pData; }
    unsigned int GetSize() const { return pNode->Size; }
    ASStringNode* pNode;
};

class ASStringManager
{
public:
    char pad[0x40];
    ASStringNode EmptyStringNode; // +0x40
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class Value
{
public:
    enum KindType { kUndefined = 0, kClass = 10, kObject = 12, kVTableInd = 15 };
    KindType GetKind() const { return (KindType)(Flags & 0x1f); }
    bool IsNullOrUndefined() const
    {
        KindType k = GetKind();
        if (k == kUndefined)
            return true;
        return ((k >= kObject && k <= kVTableInd) || k == kClass) && pObject == 0;
    }
    CheckResult Convert2String(ASString& result) const;
    unsigned long Flags;      // +0x00
    void* Bonus;              // +0x08
    void* pObject;            // +0x10
    void* pad18;
};

class StringManager
{
public:
    __forceinline ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }
    char pad[0x208];
    ASStringManager* pStringManager; // +0x208
};

class VM
{
public:
    enum ErrorID { eNullArgumentError = 1507 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
    StringManager& GetStringManager() const { return *pStringManager; }
    char pad[0x10];
    StringManager* pStringManager; // +0x10
};

class Traits
{
public:
    char pad[0x80];
    VM* pVM; // +0x80
};

namespace Instances { namespace fl_utils {

class ByteArray
{
public:
    void writeUTFBytes(const Value& result, const Value& value);
protected:
    void Write(const void* src, unsigned long size);
public:
    VM& GetVM() const { return *pTraits->pVM; }
    char pad[0x28];
    Traits* pTraits; // +0x28
};

void ByteArray::writeUTFBytes(const Value& result, const Value& value)
{
    if (value.IsNullOrUndefined())
    {
        VM& vm = GetVM();
        vm.ThrowUninitializedError(VM::Error(VM::eNullArgumentError, vm));
        return;
    }
    ASString str = GetVM().GetStringManager().CreateEmptyString();
    if (value.Convert2String(str))
        Write(str.ToCStr(), str.GetSize());
}

} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray_writeUTFBytes
