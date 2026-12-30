// Functions of Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include "shared/CheckResult.h"
#include "shared/MemberFnPtr.h"
#include "shared/ThunkInfo.h"

// @f4 0x1422ab9c0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_uint_4 {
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

namespace Instances { namespace fl_vec {
class Vector_uint : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_4)(ASString& result);

// src: PC_PDB_2019 0x1422ab9c0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_uint, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_uint* obj = static_cast<Instances::fl_vec::Vector_uint*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_4)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_uint_4

// @f4 0x1422aba30  Scaleform/gfx/as3/as3_marshalling.h:2626
struct VU_1422aba30 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422aba30(uint32_t u) : VUInt(u) {}
};

struct Value_1422aba30 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422aba30 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422aba30(u);
    }
};

struct VM_1422aba30 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422aba30 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422aba30 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422aba30 Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_ulong;

struct UnboxResult_1422aba30 {
    VM_1422aba30* vm;
    Value_1422aba30* result;
    uint32_t val;
    UnboxResult_1422aba30(VM_1422aba30& v, Value_1422aba30& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422aba30() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422aba30
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_double(
    const void*,
    VM_1422aba30& vm,
    const ThunkInfo_1422aba30& ti,
    Value_1422aba30& result
) {
    UnboxResult_1422aba30 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_ulong.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_ulong.fn(self, ur.val);
}

// @f4 0x1422abb70  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_double_3 {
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

namespace Instances { namespace fl_vec {
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_3)(bool& result);

// src: PC_PDB_2019 0x1422abb70
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 3, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_vec::Vector_double*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_3)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_double_3

// @f4 0x1422abbe0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_double_4 {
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

namespace Instances { namespace fl_vec {
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_4)(ASString& result);

// src: PC_PDB_2019 0x1422abbe0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_double_4)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_double_4

// @f4 0x1422abc50  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_String_ulong {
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
    enum { kKindMask = 0x1f, kUInt = 3 };
    union V {
        V() {}
        V(uint32_t v) { VU = v; }
        uint32_t VU;
        struct { void* p1; void* p2; } VS;
    };
    void* GetObject() const { return value.VS.p1; }
    void SetUInt32(uint32_t v) {
        Flags = (Flags & ~kKindMask) | kUInt;
        value = V(v);
    }
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    V value;          // 10
};
namespace Instances { namespace fl_vec {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Vector_String : public ObjectBase, public ArrayBase {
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
            result.SetUInt32(r);
    }
    VM& vm;
    Value& result;
    T r;
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_vec::Vector_String::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_ulong)(unsigned long& result);   // Method

// src: PC_PDB_2019 0x1422abc50
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 0, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*) {
    Instances::fl_vec::Vector_String* self = static_cast<Instances::fl_vec::Vector_String*>(obj.GetObject());
    UnboxArgV0<unsigned long> args(vm, result);
    (self->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_ulong)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_String_ulong

// @f4 0x1422abe80  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_String_3 {
namespace Scaleform { namespace GFx { namespace AS3 {

class Object;

class Value {
public:
    enum { kBoolean = 1, kKindMask = 0x1f };
    union VU {
        VU() {}
        VU(bool v) { VB = v; }
        bool VB;
        Object* VObj;
        struct {
            void* p0;
            void* p1;
        } VPair;
    };
    Object* GetObject() const { return value.VObj; }
    void SetKind(unsigned k) { Flags = (Flags & ~static_cast<unsigned>(kKindMask)) | k; }
    void SetBool(bool v) {
        SetKind(kBoolean);
        value = VU(v);
    }
    unsigned Flags;   // 00
    void* Bonus;      // 08
    VU value;         // 10
};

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

template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& v, Value& res) : vm(v), result(res), r() {}
    ~UnboxArgV0() {
        if (!vm.IsException())
            result.SetBool(r);
    }
    VM& vm;
    Value& result;
    R r;
};

namespace Instances { namespace fl_vec {
class VectorBase {
public:
    virtual ~VectorBase();
};
class VectorStringData {
public:
    void* pData;
};
class Vector_String : public VectorBase, public VectorStringData {
};
}}

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*);
};

}}}

extern void (Scaleform::GFx::AS3::Instances::fl_vec::Vector_String::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_3)(bool&);   // ThunkFunc0<Vector_String,3,bool>::Method

// src: PC_PDB_2019 0x1422abe80
template <>
void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_vec::Vector_String, 3, bool>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned, const Value*) {
    Instances::fl_vec::Vector_String* obj = reinterpret_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0<bool> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_3)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_String_3

// @f4 0x1422abef0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_String_4 {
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

namespace Instances { namespace fl_vec {
class Vector_String : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_String::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_4)(ASString& result);

// src: PC_PDB_2019 0x1422abef0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_String* obj = static_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_String_4)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_String_4

// @f4 0x1422abf60  Scaleform/gfx/as3/as3_marshalling.h:2626
struct VU_1422abf60 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422abf60(uint32_t u) : VUInt(u) {}
};

struct Value_1422abf60 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422abf60 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422abf60(u);
    }
};

struct VM_1422abf60 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422abf60 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422abf60 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422abf60 Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_ulong;

struct UnboxResult_1422abf60 {
    VM_1422abf60* vm;
    Value_1422abf60* result;
    uint32_t val;
    UnboxResult_1422abf60(VM_1422abf60& v, Value_1422abf60& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422abf60() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422abf60
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_object(
    const void*,
    VM_1422abf60& vm,
    const ThunkInfo_1422abf60& ti,
    Value_1422abf60& result
) {
    UnboxResult_1422abf60 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_ulong.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_ulong.fn(self, ur.val);
}

// @f4 0x1422ac0a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_object_3 {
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

namespace Instances { namespace fl_vec {
class Vector_object : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_object::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_3)(bool& result);

// src: PC_PDB_2019 0x1422ac0a0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_object, 3, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_vec::Vector_object*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_3)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_object_3

// @f4 0x1422ac110  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_object_4 {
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

namespace Instances { namespace fl_vec {
class Vector_object : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_object::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_4)(ASString& result);

// src: PC_PDB_2019 0x1422ac110
template <>
void ThunkFunc0<Instances::fl_vec::Vector_object, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_object* obj = static_cast<Instances::fl_vec::Vector_object*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_object_4)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_object_4

// @f4 0x1422ac300  Scaleform/gfx/as3/as3_marshalling.h:2626
struct VU_1422ac300 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422ac300(uint32_t u) : VUInt(u) {}
};

struct Value_1422ac300 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422ac300 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422ac300(u);
    }
};

struct VM_1422ac300 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422ac300 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422ac300 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422ac300 Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_ulong;

struct UnboxResult_1422ac300 {
    VM_1422ac300* vm;
    Value_1422ac300* result;
    uint32_t val;
    UnboxResult_1422ac300(VM_1422ac300& v, Value_1422ac300& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422ac300() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422ac300
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_int(
    const void*,
    VM_1422ac300& vm,
    const ThunkInfo_1422ac300& ti,
    Value_1422ac300& result
) {
    UnboxResult_1422ac300 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_ulong.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_ulong.fn(self, ur.val);
}

// @f4 0x1422ac710  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_int_3 {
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

namespace Instances { namespace fl_vec {
class Vector_int : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_int::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_3)(bool& result);

// src: PC_PDB_2019 0x1422ac710
template <>
void ThunkFunc0<Instances::fl_vec::Vector_int, 3, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_vec::Vector_int*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_3)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_int_3

// @f4 0x1422ac780  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_int_4 {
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

namespace Instances { namespace fl_vec {
class Vector_int : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_int::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_4)(ASString& result);

// src: PC_PDB_2019 0x1422ac780
template <>
void ThunkFunc0<Instances::fl_vec::Vector_int, 4, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_int* obj = static_cast<Instances::fl_vec::Vector_int*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_int_4)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_int_4

// @f4 0x1422ac7f0  Scaleform/gfx/as3/as3_marshalling.h:2626
struct VU_1422ac7f0 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_1422ac7f0(uint32_t u) : VUInt(u) {}
};

struct Value_1422ac7f0 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422ac7f0 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_1422ac7f0(u);
    }
};

struct VM_1422ac7f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_1422ac7f0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_1422ac7f0 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422ac7f0 Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_ulong;

struct UnboxResult_1422ac7f0 {
    VM_1422ac7f0* vm;
    Value_1422ac7f0* result;
    uint32_t val;
    UnboxResult_1422ac7f0(VM_1422ac7f0& v, Value_1422ac7f0& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_1422ac7f0() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x1422ac7f0
void Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_uint(
    const void*,
    VM_1422ac7f0& vm,
    const ThunkInfo_1422ac7f0& ti,
    Value_1422ac7f0& result
) {
    UnboxResult_1422ac7f0 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_ulong.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_ulong.fn(self, ur.val);
}

// @f4 0x1422ac930  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_uint_3 {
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

namespace Instances { namespace fl_vec {
class Vector_uint : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_3)(bool& result);

// src: PC_PDB_2019 0x1422ac930
template <>
void ThunkFunc0<Instances::fl_vec::Vector_uint, 3, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_vec::Vector_uint*>(obj.GetObject())->*Scaleform_GFx_AS3_ThunkFunc0_Method_fl_vec_Vector_uint_3)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_fl_vec_Vector_uint_3

// @f4 0x1422acbd0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:504
namespace ns_Scaleform_GFx_AS3_VectorBase_Concat_Ptr {
// src: PC_PDB_2019 0x1422acbd0

namespace Scaleform {

extern "C" const void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable[];
extern "C" const void* Scaleform_GFx_AS3_VectorBase_vftable[];

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    void PushBack(const typename ArrayData::ValueType& val);

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}

    void PushBack(const T& val) { this->Data.PushBack(val); }
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    unsigned char Data[176];
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr& o);
    ~Ptr();
    Ptr& operator=(const Ptr& o);
    T* GetPtr() const { return pObject; }
};

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Object;
class Class;
class Traits;
class VTable;
class VMAbcFile;
class WeakProxy;
struct TypeInfo;
struct ThunkInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class Multiname;
class PropRef;
struct SlotInfo {
    enum Attribute {};
};
struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
template <int SID>
class RefCountCollector;

namespace InstanceTraits {
class Traits;
class Function;
}

namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
class QName;
class Catch;
class Domain;
}
namespace fl_vec {
class Vector;
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
}
namespace fl_system {
class ApplicationDomain;
}
}

namespace Instances {
class Function;
class ThunkFunction;
namespace fl {
class Object;
class Namespace;
class Array;
class GlobalObject;
class GlobalObjectCPP;
class GlobalObjectScript;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
class Vector_object;
}
}

class VMAppDomain;
class XMLSupport;
class StringManager;
class FlashUI;
enum BuiltinTraitsType {};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    struct VStruct {
        union V1U {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode* VStr;
            Object* VObj;
            Class* VClass;
            Instances::Function* VFunct;
            const ThunkInfo* VThunk;
            Instances::ThunkFunction* VThunkFunct;
            Instances::fl::Namespace* VNs;
            InstanceTraits::Traits* ITr;
            ClassTraits::Traits* CTr;
        } _1;
        union V2U {
            Object* VObj;
            Class* VClass;
            void* pRaw;
        } _2;
    };

    union VU {
        double VNumber;
        VStruct VS;
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:
    const Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;

    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:
    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void Scaleform_GFx_AS3_VM_ThrowError(const Error& e);
    void Scaleform_GFx_AS3_VM_ThrowRangeError(const Error& e);
    void Scaleform_GFx_AS3_VM_ThrowTypeError(const Error& e);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.GetPtr());
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm, const void* vt) : vftable(vt), Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().Scaleform_GFx_AS3_VM_ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, Scaleform_GFx_AS3_VectorBase_vftable), ValueA(pheap) {}

    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj) {
    VM& vm = GetVM();
    const ClassTraits::Traits& ct = currObj.GetTraits().Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2().GetClassTraits();
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);
    v->Append(currObj);

    for (unsigned int i = 0; i < argc; ++i) {
        const Value& val = argv[i];
        const Traits& vt = vm.GetValueTraits(val);
        const ClassTraits::Traits& arg_ct = vm.GetClassTraits(val);
        if (vt.IsObjectType()) {
            if (vm.GetClassTraitsArray().IsParentTypeOf(arg_ct)) {
                GetVM().Scaleform_GFx_AS3_VM_ThrowError(VM::Error(VM::eNotImplementedError, GetVM()));
                return;
            }
            if (&ct == &arg_ct) {
                v->Append(*static_cast<const T*>(val.GetObject()));
            } else {
                GetVM().Scaleform_GFx_AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        } else {
            if (ct.IsParentTypeOf(GetVM().GetClassTraits(val))) {
                v->PushBack(val);
            } else {
                GetVM().Scaleform_GFx_AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        }
    }
}

template void VectorBase<Ptr<ASStringNode>>::Concat<Instances::fl_vec::Vector_String>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_String&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Concat_Ptr

// @f4 0x1422acda0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:504
namespace ns_Scaleform_GFx_AS3_VectorBase_Concat_double {
extern const char Scaleform_GFx_AS3_VectorBase_double_vftable[];
extern const char Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable[];

namespace Scaleform
{
class MemoryHeap;

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}

    uint64_t Capacity;
};

template <class T>
struct ArrayDataBase
{
    ArrayDataBase() : Data(0), Size(0), Policy() {}

    T* Data;
    uint64_t Size;
    ArrayDefaultPolicy Policy;
};

template <class T>
struct ArrayDataDH : ArrayDataBase<T>
{
    ArrayDataDH(MemoryHeap* heap) : pHeap(heap) {}

    const MemoryHeap* pHeap;
};

// A dynamic array that allocates from a given heap.
template <class T>
class ArrayDH
{
public:
    explicit ArrayDH(MemoryHeap* heap) : Data(heap) {}

    ArrayDataDH<T> Data;
};

namespace GFx
{
class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    ASStringNode* pLower;
    int32_t RefCount;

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
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3
{
    class VM;
    class Class;
    class Object;
    class Value;

    namespace ClassTraits
    {
        class Traits;
    }

    class Traits
    {
    public:
        void* Alloc() const;
        Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2() const;
        Class& GetConstructor() const { return Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(); }
        bool IsArrayLike() const { return (Flags & 1) != 0; }
        VM& GetVM() const { return *pVM; }

        uint8_t TraitsData[0x70];
        uint8_t Flags;
        void* pParent;
        VM* pVM;
    };

    namespace ClassTraits
    {
        class Traits : public AS3::Traits
        {
        public:
            bool IsParentTypeOf(const Traits& other) const;
        };
    }

    namespace InstanceTraits
    {
        class Traits : public AS3::Traits
        {
        };
    }

    class Object
    {
    public:
        AS3::Traits& GetTraits() const { return *pTraits; }

        const void* pVtable;
        uint8_t RefCountData[0x20];
        AS3::Traits* pTraits;
        uint8_t DynamicAttrs[0x10];
    };

    class Class : public Object
    {
    public:
        const ClassTraits::Traits& GetClassTraits() const { return static_cast<const ClassTraits::Traits&>(GetTraits()); }
    };

    class Value
    {
    public:
        void Pick(Object* v);
        double AsNumber() const { return value.VNumber; }
        Object* GetObject() const { return value.VObj; }

        unsigned long Flags;
        void* Bonus;
        union
        {
            double VNumber;
            Object* VObj;
            uint64_t Raw[2];
        } value;
    };

    class VM
    {
    public:
        enum ErrorID
        {
            eNotImplementedYet = 1001,
            eCheckTypeFailedError = 1034
        };

        class Error
        {
        public:
            Error(ErrorID id, VM& vm);

            int ID;
            ASString Message;
        };

        Traits& GetValueTraits(const Value& v) const;
        const ClassTraits::Traits& GetClassTraits(const Value& v) const;
        const ClassTraits::Traits& GetClassTraitsArray() const { return *pClassTraitsArray; }
        MemoryHeap* GetMemoryHeap() const { return pHeap; }
        void Scaleform_GFx_AS3_VM_ThrowError(const Error& e);
        void ThrowError(const Error& e) { Scaleform_GFx_AS3_VM_ThrowError(e); }
        void ThrowUninitializedError(const Error& e);

        uint8_t VMHeader[0x30];
        MemoryHeap* pHeap;
        uint8_t VMState[0x1e0];
        const ClassTraits::Traits* pClassTraitsArray;
    };

    class ArrayBase
    {
    public:
        ArrayBase(VM& vm, const void* vtable)
        {
            Fixed = false;
            pVM = &vm;
            pVtable = vtable;
        }

        VM& GetVM() const { return *pVM; }

        const void* pVtable;
        bool Fixed;
        VM* pVM;
    };

    namespace Instances
    {
        namespace fl_vec
        {
            class Vector_double;
        }
    }

    template <class T>
    class VectorBase : public ArrayBase
    {
    public:
        VectorBase(MemoryHeap* heap, VM& vm) : ArrayBase(vm, Scaleform_GFx_AS3_VectorBase_double_vftable), ValueA(heap) {}

        void Append(const VectorBase& other);

        template <class TR>
        void Concat(Value& result, unsigned argc, const Value* const argv, TR& currObj);

        ArrayDH<T> ValueA;
    };

    namespace Instances
    {
        namespace fl
        {
            class Object : public AS3::Object
            {
            public:
                InstanceTraits::Traits& GetInstanceTraits() const { return static_cast<InstanceTraits::Traits&>(GetTraits()); }

            protected:
                Object(InstanceTraits::Traits& t);
            };
        }

        namespace fl_vec
        {
            // Installs the vector class's virtual table once the Object part is built.
            class VectorInstance : public fl::Object
            {
            protected:
                VectorInstance(InstanceTraits::Traits& t, const void* vtable) : fl::Object(t) { pVtable = vtable; }
            };

            class Vector_double : public VectorInstance
            {
            public:
                Vector_double(InstanceTraits::Traits& t) : VectorInstance(t, Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_vftable), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

                void PushBack(double v);

                VectorBase<double> V;
            };
        }
    }
}
}
}

// src: PC_PDB_2019 0x1422acda0
template <>
template <>
void Scaleform::GFx::AS3::VectorBase<double>::Concat<Scaleform::GFx::AS3::Instances::fl_vec::Vector_double>(
    Scaleform::GFx::AS3::Value& result, unsigned argc, const Scaleform::GFx::AS3::Value* const argv,
    Scaleform::GFx::AS3::Instances::fl_vec::Vector_double& currObj)
{
    typedef Instances::fl_vec::Vector_double TR;

    VM& vm = GetVM();
    const ClassTraits::Traits& ctr = currObj.GetInstanceTraits().GetConstructor().GetClassTraits();
    InstanceTraits::Traits& itr = currObj.GetInstanceTraits();

    // The result is a new vector of the same type holding this vector's elements.
    TR* r = new (itr.Alloc()) TR(itr);
    result.Pick(r);
    r->V.Append(currObj.V);

    for (unsigned i = 0; i < argc; ++i)
    {
        const Value& arg = argv[i];
        const Traits& argTraits = vm.GetValueTraits(arg);
        const ClassTraits::Traits& argClassTraits = vm.GetClassTraits(arg);

        if (argTraits.IsArrayLike())
        {
            if (vm.GetClassTraitsArray().IsParentTypeOf(argClassTraits))
            {
                // Concatenating a plain Array is not supported.
                GetVM().ThrowError(VM::Error(VM::eNotImplementedYet, GetVM()));
                return;
            }

            if (&ctr != &argClassTraits)
            {
                GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }

            r->V.Append(static_cast<TR*>(arg.GetObject())->V);
        }
        else
        {
            if (!ctr.IsParentTypeOf(GetVM().GetClassTraits(arg)))
            {
                GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }

            r->PushBack(arg.AsNumber());
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Concat_double

// @f4 0x1422acf70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:504
namespace ns_Scaleform_GFx_AS3_VectorBase_Concat_long {
// src: PC_PDB_2019 0x1422acf70

namespace Scaleform {

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
class AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    void PushBack(const typename ArrayData::ValueType& val);

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}

    void PushBack(const T& val) { this->Data.PushBack(val); }
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    unsigned char Data[176];
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr& o);
    ~Ptr();
    Ptr& operator=(const Ptr& o);
    T* GetPtr() const { return pObject; }
};

extern "C" const void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_vftable[];
extern "C" const void* Scaleform_GFx_AS3_VectorBase_long_vftable[];

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Object;
class Class;
class Traits;
class VTable;
class VMAbcFile;
class WeakProxy;
struct TypeInfo;
struct ThunkInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class Multiname;
class PropRef;
struct SlotInfo {
    enum Attribute {};
};
struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
template <int SID>
class RefCountCollector;

namespace InstanceTraits {
class Traits;
class Function;
}

namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
class QName;
class Catch;
class Domain;
}
namespace fl_vec {
class Vector;
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
}
namespace fl_system {
class ApplicationDomain;
}
}

namespace Instances {
class Function;
class ThunkFunction;
namespace fl {
class Object;
class Namespace;
class Array;
class GlobalObject;
class GlobalObjectCPP;
class GlobalObjectScript;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
class Vector_object;
}
}

class VMAppDomain;
class XMLSupport;
class StringManager;
class FlashUI;
enum BuiltinTraitsType {};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    struct VStruct {
        union V1U {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode* VStr;
            Object* VObj;
            Class* VClass;
            Instances::Function* VFunct;
            const ThunkInfo* VThunk;
            Instances::ThunkFunction* VThunkFunct;
            Instances::fl::Namespace* VNs;
            InstanceTraits::Traits* ITr;
            ClassTraits::Traits* CTr;
        } _1;
        union V2U {
            Object* VObj;
            Class* VClass;
            void* pRaw;
        } _2;
    };

    union VU {
        double VNumber;
        VStruct VS;
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:

    const Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:

    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:

    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;


    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:

    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
public:
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void Scaleform_GFx_AS3_VM_ThrowError(const Error& e);
    void ThrowRangeError(const Error& e);
    void Scaleform_GFx_AS3_VM_ThrowTypeError(const Error& e);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.GetPtr());
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm, const void* vt) : vftable(vt), Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, Scaleform_GFx_AS3_VectorBase_long_vftable), ValueA(pheap) {}

    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V(t.GetVM().GetMemoryHeap(), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj) {
    VM& vm = GetVM();
    const ClassTraits::Traits& ct = currObj.GetTraits().Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2().GetClassTraits();
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);
    v->Append(currObj);

    for (unsigned int i = 0; i < argc; ++i) {
        const Value& val = argv[i];
        const Traits& vt = vm.GetValueTraits(val);
        const ClassTraits::Traits& arg_ct = vm.GetClassTraits(val);
        if (vt.IsObjectType()) {
            if (vm.GetClassTraitsArray().IsParentTypeOf(arg_ct)) {
                GetVM().Scaleform_GFx_AS3_VM_ThrowError(VM::Error(VM::eNotImplementedError, GetVM()));
                return;
            }
            if (&ct == &arg_ct) {
                v->Append(*static_cast<const T*>(val.GetObject()));
            } else {
                GetVM().Scaleform_GFx_AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        } else {
            if (ct.IsParentTypeOf(GetVM().GetClassTraits(val))) {
                v->PushBack(val);
            } else {
                GetVM().Scaleform_GFx_AS3_VM_ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        }
    }
}

template void VectorBase<long>::Concat<Instances::fl_vec::Vector_int>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_int&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Concat_long

// @f4 0x1422ad140  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:504
namespace ns_Scaleform_GFx_AS3_VectorBase_Concat_Vector_object {
// src: PC_PDB_2019 0x1422ad140

namespace Scaleform {

extern "C" const void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable[];
extern "C" const void* Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_vftable[];

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    void PushBack(const typename ArrayData::ValueType& val);

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}

    void PushBack(const T& val) { this->Data.PushBack(val); }
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    unsigned char Data[176];
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr& o);
    ~Ptr();
    Ptr& operator=(const Ptr& o);
    T* GetPtr() const { return pObject; }
};

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Object;
class Class;
class Traits;
class VTable;
class VMAbcFile;
class WeakProxy;
struct TypeInfo;
struct ThunkInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class Multiname;
class PropRef;
struct SlotInfo {
    enum Attribute {};
};
struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
template <int SID>
class RefCountCollector;

namespace InstanceTraits {
class Traits;
class Function;
}

namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
class QName;
class Catch;
class Domain;
}
namespace fl_vec {
class Vector;
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
}
namespace fl_system {
class ApplicationDomain;
}
}

namespace Instances {
class Function;
class ThunkFunction;
namespace fl {
class Object;
class Namespace;
class Array;
class GlobalObject;
class GlobalObjectCPP;
class GlobalObjectScript;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
class Vector_object;
}
}

class VMAppDomain;
class XMLSupport;
class StringManager;
class FlashUI;
enum BuiltinTraitsType {};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    struct VStruct {
        union V1U {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode* VStr;
            Object* VObj;
            Class* VClass;
            Instances::Function* VFunct;
            const ThunkInfo* VThunk;
            Instances::ThunkFunction* VThunkFunct;
            Instances::fl::Namespace* VNs;
            InstanceTraits::Traits* ITr;
            ClassTraits::Traits* CTr;
        } _1;
        union V2U {
            Object* VObj;
            Class* VClass;
            void* pRaw;
        } _2;
    };

    union VU {
        double VNumber;
        VStruct VS;
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:
    const Class& GetConstructor() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;

    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:
    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowError(const Error& e);
    void ThrowRangeError(const Error& e);
    void ThrowTypeError(const Error& e);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.GetPtr());
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm, const void* vt) : vftable(vt), Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_vftable), ValueA(pheap) {}

    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj) {
    VM& vm = GetVM();
    const ClassTraits::Traits& ct = currObj.GetTraits().GetConstructor().GetClassTraits();
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);
    v->Append(currObj);

    for (unsigned int i = 0; i < argc; ++i) {
        const Value& val = argv[i];
        const Traits& vt = vm.GetValueTraits(val);
        const ClassTraits::Traits& arg_ct = vm.GetClassTraits(val);
        if (vt.IsObjectType()) {
            if (vm.GetClassTraitsArray().IsParentTypeOf(arg_ct)) {
                GetVM().ThrowError(VM::Error(VM::eNotImplementedError, GetVM()));
                return;
            }
            if (&ct == &arg_ct) {
                v->Append(*static_cast<const T*>(val.GetObject()));
            } else {
                GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        } else {
            if (ct.IsParentTypeOf(GetVM().GetClassTraits(val))) {
                v->PushBack(val);
            } else {
                GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        }
    }
}

template void VectorBase<Value>::Concat<Instances::fl_vec::Vector_object>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_object&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Concat_Vector_object

// @f4 0x1422ad350  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:504
namespace ns_Scaleform_GFx_AS3_VectorBase_Concat_ulong {
// src: PC_PDB_2019 0x1422ad350

namespace Scaleform {

extern "C" const void* Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable[];
extern "C" const void* Scaleform_GFx_AS3_VectorBase_unsigned_long_vftable[];

class MemoryHeap;

template <int SID>
class NewOverrideBase {
};

struct ArrayDefaultPolicy {
    ArrayDefaultPolicy() : Capacity(0) {}
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;
    ArrayDataBase() : Data(nullptr), Size(0), Policy() {}

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, int SID>
struct AllocatorDH {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy> {
    ArrayDataDH(MemoryHeap* pheap) : pHeap(pheap) {}

    void PushBack(const T& val);

    const MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayBase(MemoryHeap* pheap) : Data(pheap) {}

    void PushBack(const typename ArrayData::ValueType& val);

    ArrayData Data;
};

template <class T, int SID, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > {
public:
    typedef ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, Policy> > BaseType;
    ArrayDH(MemoryHeap* pheap) : BaseType(pheap) {}

    void PushBack(const T& val) { this->Data.PushBack(val); }
};

template <class T, int SID, class Policy>
class ArrayLH_POD {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int SID, class Policy>
class ArrayLH {
public:
    T* Data;
    unsigned __int64 Size;
    unsigned __int64 Capacity;
};

template <class T, int N1, int N2, int SID>
class ArrayPagedCC {
public:
    unsigned char Data[176];
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr& o);
    ~Ptr();
    Ptr& operator=(const Ptr& o);
    T* GetPtr() const { return pObject; }
};

namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    unsigned long RefCount;
    unsigned long HashFlags;
    unsigned int Size;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

class VM;
class Object;
class Class;
class Traits;
class VTable;
class VMAbcFile;
class WeakProxy;
struct TypeInfo;
struct ThunkInfo;
class GlobalSlotIndex;
class AbsoluteIndex;
class Multiname;
class PropRef;
struct SlotInfo {
    enum Attribute {};
};
struct CheckResult {
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};
template <int SID>
class RefCountCollector;

namespace InstanceTraits {
class Traits;
class Function;
}

namespace ClassTraits {
class Traits;
class ClassClass;
class Function;
namespace fl {
class Object;
class Namespace;
class Boolean;
class Number;
class int_;
class uint;
class String;
class Array;
class QName;
class Catch;
class Domain;
}
namespace fl_vec {
class Vector;
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
}
namespace fl_system {
class ApplicationDomain;
}
}

namespace Instances {
class Function;
class ThunkFunction;
namespace fl {
class Object;
class Namespace;
class Array;
class GlobalObject;
class GlobalObjectCPP;
class GlobalObjectScript;
class XMLList;
}
namespace fl_vec {
class Vector_int;
class Vector_uint;
class Vector_double;
class Vector_String;
class Vector_object;
}
}

class VMAppDomain;
class XMLSupport;
class StringManager;
class FlashUI;
enum BuiltinTraitsType {};

template <class T>
class SPtr {
public:
    T* pObject;

    T* GetPtr() const { return pObject; }
    T& operator*() const { return *pObject; }
    T* operator->() const { return pObject; }
};

template <class T>
class AutoPtr {
public:
    T* pObject;
    bool Owner;
};

class Value {
public:
    struct VStruct {
        union V1U {
            bool VBool;
            long VInt;
            unsigned long VUInt;
            ASStringNode* VStr;
            Object* VObj;
            Class* VClass;
            Instances::Function* VFunct;
            const ThunkInfo* VThunk;
            Instances::ThunkFunction* VThunkFunct;
            Instances::fl::Namespace* VNs;
            InstanceTraits::Traits* ITr;
            ClassTraits::Traits* CTr;
        } _1;
        union V2U {
            Object* VObj;
            Class* VClass;
            void* pRaw;
        } _2;
    };

    union VU {
        double VNumber;
        VStruct VS;
    };

    union Extra {
        WeakProxy* pWeakProxy;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    void Pick(Object* pObj);

    operator long() const { return value.VS._1.VInt; }
    operator unsigned long() const { return value.VS._1.VUInt; }
    operator ASStringNode*() const { return value.VS._1.VStr; }
    Object* GetObject() const { return value.VS._1.VObj; }
};

template <int SID>
class RefCountBaseGC : public NewOverrideBase<SID> {
public:
    const void* vftable;

    union {
        RefCountCollector<SID>* _pRCC;
        unsigned __int64 pRCCRaw;
    };
    union {
        const RefCountBaseGC<SID>* pNext;
        const RefCountBaseGC<SID>* pNextRoot;
    };
    union {
        const RefCountBaseGC<SID>* pPrev;
        const RefCountBaseGC<SID>* pPrevRoot;
    };
    unsigned long RefCount;
};

class GASRefCountBase : public RefCountBaseGC<328> {
public:
};

class Slots {
public:
    unsigned char Data[48];
};

class AbsoluteIndex {
public:
    __int64 Index;
};

class Traits : public GASRefCountBase, public Slots {
public:
    const Class& GetConstructor() const;
    void* Alloc() const;

    VM& GetVM() const { return *pVM; }
    bool IsObjectType() const { return (Flags & 1) != 0; }

    AbsoluteIndex FirstOwnSlotInd;
    unsigned __int64 FixedValueSlotNumber;
    unsigned int MemSize;
    __int64 Flags;
    BuiltinTraitsType TraitsType;
    VM* pVM;
    SPtr<Class> pConstructor;
    SPtr<const Traits> pParent;
    AutoPtr<VTable> pVTable;
    ArrayDH<Value, 2, ArrayDefaultPolicy> InitScope;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    SPtr<Instances::fl::Namespace> Ns;
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;

    SPtr<InstanceTraits::Traits> ITraits;
};
} // namespace ClassTraits

class Object : public GASRefCountBase {
public:
    struct DynAttrsKey {
        class HashFunctor {};
    };
    class UserDataHolder;

    const Traits& GetTraits() const { return *pTraits; }
    Traits& GetTraits() { return *pTraits; }

    SPtr<Traits> pTraits;
    unsigned __int64 DynAttrs;
    UserDataHolder* pUserDataHolder;
};

class Instance : public Object {
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object {
public:
    const ClassTraits::Traits& GetClassTraits() const {
        return reinterpret_cast<const ClassTraits::Traits&>(GetTraits());
    }

    SPtr<Class> ParentClass;
    SPtr<Object> pPrototype;
};

namespace Instances {
namespace fl {
class Object : public Instance {
protected:
    Object(InstanceTraits::Traits& t);
};
} // namespace fl
} // namespace Instances

class ValueStack {
public:
    unsigned char Data[32];
};

class ValueRegisterFile {
public:
    unsigned char Data[40];
};

class VM : public NewOverrideBase<329> {
public:
    enum ErrorID {
        eNotImplementedError = 1001,
        eCheckTypeFailedError = 1034,
        eVectorFixedError = 1126,
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        ~Error() {}

        ErrorID ID;
        ASString Message;
    };

    class GCGuard {
    public:
        void* pGC;
    };

    const void* vftable;

    Traits& GetValueTraits(const Value& v) const;
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowError(const Error& e);
    void ThrowRangeError(const Error& e);
    void ThrowTypeError(const Error& e);

    MemoryHeap* GetMemoryHeap() const { return MHeap; }
    const ClassTraits::Traits& GetClassTraitsArray() const {
        return reinterpret_cast<const ClassTraits::Traits&>(*TraitsArray.GetPtr());
    }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ArrayDH<Value, 2, ArrayDefaultPolicy> ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    ArrayLH<Instances::fl::GlobalObject*, 2, ArrayDefaultPolicy> GlobalObjects;
    ArrayPagedCC<int, 6, 64, 329> CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
    SPtr<Instances::fl::Namespace> XMLNamespace;
    SPtr<ClassTraits::ClassClass> TraitsClassClass;
    SPtr<ClassTraits::fl::Object> TraitsObject;
    SPtr<ClassTraits::fl::Namespace> TraitsNamespace;
    SPtr<ClassTraits::Function> TraitsFunction;
    SPtr<ClassTraits::fl::Boolean> TraitsBoolean;
    SPtr<ClassTraits::fl::Number> TraitsNumber;
    SPtr<ClassTraits::fl::int_> TraitsInt;
    SPtr<ClassTraits::fl::uint> TraitsUint;
    SPtr<ClassTraits::fl::String> TraitsString;
    SPtr<ClassTraits::fl::Array> TraitsArray;
};

class ArrayBase {
public:
    ArrayBase(VM& vm, const void* vt) : vftable(vt), Fixed(false), VMRef(vm) {}

    VM& GetVM() const { return VMRef; }
    bool GetFixed() const { return Fixed; }
    CheckResult CheckFixed() {
        if (Fixed) {
            GetVM().ThrowRangeError(VM::Error(VM::eVectorFixedError, GetVM()));
        }
        return !Fixed;
    }

    const void* vftable;
    bool Fixed;
    VM& VMRef;
};

template <class ValueT>
class VectorBase : public AS3::ArrayBase {
public:
    VectorBase(MemoryHeap* pheap, VM& vm) : AS3::ArrayBase(vm, Scaleform_GFx_AS3_VectorBase_unsigned_long_vftable), ValueA(pheap) {}

    void Append(const VectorBase<ValueT>& other);
    void PushBack(const ValueT& v) {
        if (CheckFixed()) {
            ValueA.PushBack(v);
        }
    }

    template <class T>
    void Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj);

    ArrayDH<ValueT, 2, ArrayDefaultPolicy> ValueA;
};

namespace Instances {
namespace fl_vec {

class Vector_int : public fl::Object {
public:
    Vector_int(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_int& other) { V.Append(other.V); }
    void PushBack(long v);

    VectorBase<long> V;
};

class Vector_uint : public fl::Object {
public:
    Vector_uint(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_uint& other) { V.Append(other.V); }
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;
};

class Vector_String : public fl::Object {
public:
    Vector_String(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_String& other) { V.Append(other.V); }
    void PushBack(ASStringNode* v);

    VectorBase<Ptr<ASStringNode> > V;
};

class Vector_object : public fl::Object {
public:
    Vector_object(InstanceTraits::Traits& t)
        : fl::Object(t), V((vftable = Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_vftable, t.GetVM().GetMemoryHeap()), t.GetVM()) {}

    void Append(const Vector_object& other) { V.Append(other.V); }
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;
};

} // namespace fl_vec
} // namespace Instances

template <class ValueT>
template <class T>
void VectorBase<ValueT>::Concat(Value& result, unsigned int argc, const Value* const argv, T& currObj) {
    VM& vm = GetVM();
    const ClassTraits::Traits& ct = currObj.GetTraits().GetConstructor().GetClassTraits();
    InstanceTraits::Traits& it = reinterpret_cast<InstanceTraits::Traits&>(currObj.GetTraits());
    T* v = new (it.Alloc()) T(it);
    result.Pick(v);
    v->Append(currObj);

    for (unsigned int i = 0; i < argc; ++i) {
        const Value& val = argv[i];
        const Traits& vt = vm.GetValueTraits(val);
        const ClassTraits::Traits& arg_ct = vm.GetClassTraits(val);
        if (vt.IsObjectType()) {
            if (vm.GetClassTraitsArray().IsParentTypeOf(arg_ct)) {
                GetVM().ThrowError(VM::Error(VM::eNotImplementedError, GetVM()));
                return;
            }
            if (&ct == &arg_ct) {
                v->Append(*static_cast<const T*>(val.GetObject()));
            } else {
                GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        } else {
            if (ct.IsParentTypeOf(GetVM().GetClassTraits(val))) {
                v->PushBack(val);
            } else {
                GetVM().ThrowTypeError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                return;
            }
        }
    }
}

template void VectorBase<unsigned long>::Concat<Instances::fl_vec::Vector_uint>(Value&, unsigned int, const Value* const, Instances::fl_vec::Vector_uint&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Concat_ulong

// @f4 0x1422ad900  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:938
namespace ns_Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_Value {
// src: PC_PDB_2019 0x1422ad900 (Scaleform/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp)
// VectorBase<Value>::DeleteMultipleAt<Vector_object>: copies the removed values into the 'deleted' vector, then
// removes them.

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
struct ArrayDataDH {
    typedef T ValueType;

    void PushBack(const T& val);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    const void* pHeap;
};

// src: Scaleform SDK (ArrayBase)
template <class ArrayData>
class ArrayBase {
public:
    typedef typename ArrayData::ValueType ValueType;

    UPInt GetSize() const { return Data.Size; }
    void PushBack(const ValueType& val) { Data.PushBack(val); }
    void RemoveMultipleAt(UPInt index, UPInt num);
    ValueType& operator[](UPInt index) { return Data.Data[index]; }

    ArrayData Data;
};

// src: Scaleform SDK (ArrayDH)
template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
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

// src: Scaleform SDK (AS3 Value, 32 bytes)
class Value {
public:
    unsigned Flags;
    void* Bonus;
    void* value[2];
};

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

    void ThrowSecurityError(const Error& e);   // 0x1420d87c0, the name the shared symbols give this address
};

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

namespace Instances { namespace fl_vec { class Vector_object; } }

// src: Scaleform SDK (AS3 VectorBase<T>)
template <class T>
class VectorBase : public ArrayBase {
public:
    CheckResult PushBack(const T& v)
    {
        if (CheckFixed())
        {
            ValueA.PushBack(v);
            return true;
        }
        return false;
    }

protected:
    template <class VectorType>
    void DeleteMultipleAt(UPInt pos, UPInt count, VectorType& deleted)
    {
        for (UPInt i = 0; i < count && pos + i < ValueA.GetSize(); ++i)
            deleted.PushBack(ValueA[pos + i]);
        ValueA.RemoveMultipleAt(pos, count);
    }

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // 18
};

namespace Instances {
namespace fl {
// src: Scaleform SDK (AS3 Object instance, reduced)
class Object {
public:
    void* vtable;
    char m_unk08[0x38];
};
}

namespace fl_vec {
// src: Scaleform SDK (AS3 Vector.<*> instance)
class Vector_object : public fl::Object {
public:
    void PushBack(const Value& v) { V.PushBack(v); }

    VectorBase<Value> V;   // 40
};
}
}

template void VectorBase<Value>::DeleteMultipleAt<Instances::fl_vec::Vector_object>(UPInt pos, UPInt count, Instances::fl_vec::Vector_object& deleted);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_DeleteMultipleAt_Value

// @f4 0x1422b1ec0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:588
namespace ns_Scaleform_GFx_AS3_VectorBase_long_Pop_long {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    void Resize(size_t newSize);
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Pop(long& result);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<long>::Pop(long& result) {
    if (!CheckFixed()) {
        return;
    }
    if (static_cast<uint32_t>(V.Size) > 0) {
        long val = V.Data[V.Size - 1];
        V.Resize(V.Size - 1);
        result = val;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_Pop_long

// @f4 0x1422b1f50  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:588
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Pop_unsigned_long {
namespace Scaleform
{
	struct ArrayDefaultPolicy {};
	template <class T, int SID> struct AllocatorDH {};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataDH
	{
		void Resize(size_t newSize);
		T* Data;
		size_t Size;
		size_t Policy;
	};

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
			int RefCount;  // 18
		};

		class ASString
		{
		public:
			~ASString() { pNode->Release(); }
			ASStringNode* pNode;
		};

		namespace AS3
		{
			class VM
			{
			public:
				enum ErrorID { eVectorFixedError = 1126 };

				class Error
				{
				public:
					Error(ErrorID id, VM& vm);
					ErrorID ID;
					ASString Message;
				};

				void ThrowSecurityError(const Error& e);
			};

			template <class T>
			class VectorBase
			{
			public:
				bool CheckFixed() const
				{
					if (Fixed)
						GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
					return !Fixed;
				}
				VM& GetVM() const { return *pVM; }
				uint32_t GetSize() const { return static_cast<uint32_t>(V.Size); }

				template <class U> void Pop(U& result);

				uint64_t unk00;  // 00
				bool Fixed;      // 08
				VM* pVM;         // 10
				ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;  // 18
			};

			// src: PC_PDB_2019 0x1422b1f50
			template <>
			template <>
			void VectorBase<unsigned long>::Pop<unsigned long>(unsigned long& result)
			{
				if (CheckFixed() && GetSize() > 0) {
					const unsigned long back = V.Data[V.Size - 1];
					V.Resize(V.Size - 1);
					result = back;
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Pop_unsigned_long

// @f4 0x1422b2070  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:588
namespace ns_Scaleform_GFx_AS3_VectorBase_Pop_Ptr {
namespace Scaleform
{

template <class T>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr<T>& src)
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

    operator T*() const { return pObject; }

    T* pObject;
};

struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, int SID>
struct AllocatorDH
{
};

template <class T, class Allocator, class SizePolicy>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);

    T* Data;
    size_t Size;
    SizePolicy Policy;
};

template <class T, int SID, class SizePolicy = ArrayDefaultPolicy>
class ArrayDataDH : public ArrayDataBase<T, AllocatorDH<T, SID>, SizePolicy>
{
public:
    const void* pHeap;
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
    ASStringNode* pLower;
    uint32_t RefCount;
};

class ASStringManager
{
public:
    void* pHeap;
    void* pStringNodePages;
    void* pFreeStringNodes;
    void* pTextBufferPages;
    void* pFreeTextBuffers;
    void* pLog;
    size_t AllocSize;
    size_t StringSetTable;
    size_t StringSetBuckets;
    size_t StringSetCount;
    size_t StringSetReserve;
    size_t StringSetMask;
    size_t StringSetFlags;
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0)
            p->ReleaseNode();
    }

    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    void Clear()
    {
        AssignNode(&pNode->pManager->EmptyStringNode);
    }

    ASStringNode* pNode;
};

namespace AS3
{

class VM
{
public:
    enum ErrorID
    {
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& e);
};

class VectorBaseBase
{
public:
    virtual ~VectorBaseBase();

    bool Fixed;
    VM* pVM;
};

template <class T>
class VectorBase : public VectorBaseBase
{
public:
    template <class RT>
    void Pop(RT& result);

    ArrayDataDH<T, 2> V;
};

}
}
}

// src: PC_PDB_2019 0x1422b2070
template <>
template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode> >::Pop<Scaleform::GFx::ASString>(
    Scaleform::GFx::ASString& result)
{
    if (Fixed) {
        VM* vm = pVM;
        vm->ThrowSecurityError(VM::Error(VM::eVectorFixedError, *vm));
    }

    if (!Fixed && static_cast<uint32_t>(V.Size) > 0) {
        ArrayDataDH<Ptr<GFx::ASStringNode>, 2>& arr = V;
        Ptr<GFx::ASStringNode> val(arr.Data[arr.Size - 1]);
        size_t oldSize = arr.Size;
        size_t newSize = oldSize - 1;
        arr.ResizeNoConstruct(arr.pHeap, newSize);
        if (newSize > oldSize) {
            Ptr<GFx::ASStringNode>* p = arr.Data + oldSize;
            size_t count = newSize - oldSize;
            while (count) {
                new (p) Ptr<GFx::ASStringNode>();
                ++p;
                --count;
            }
        }
        if (val)
            result.AssignNode(val);
        else
            result.Clear();
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Pop_Ptr

// @f4 0x1422b3c00  Scaleform/kernel/sf_alg.h:654
namespace ns_Scaleform_Alg_ReverseArray_Ptr {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    char pad00[0x18];
    unsigned int RefCount; // +0x18

    void AddRef() { ++RefCount; }
    void ReleaseNode();
};

class ASStringPtr {
public:
    ASStringNode* pNode;

    ASStringPtr(const ASStringPtr& o) {
        if (o.pNode)
            o.pNode->AddRef();
        pNode = o.pNode;
    }
    ~ASStringPtr() {
        if (pNode) {
            if (--pNode->RefCount == 0)
                pNode->ReleaseNode();
        }
    }
    ASStringPtr& operator=(const ASStringPtr& o) {
        if (o.pNode)
            o.pNode->AddRef();
        ASStringNode* old = pNode;
        if (old) {
            if (--old->RefCount == 0)
                old->ReleaseNode();
        }
        pNode = o.pNode;
        return *this;
    }
};

template <class T>
__forceinline void Swap(T& a, T& b) {
    T tmp(a);
    a = b;
    b = tmp;
}

class Arr {
public:
    ASStringPtr* Data; // +0x00
    unsigned __int64 Size; // +0x08

    void Reverse();
};

void Arr::Reverse() {
    __int64 j = static_cast<__int64>(Size) - 1;
    for (__int64 i = 0; i < j; ++i, --j) {
        Swap(Data[i], Data[j]);
    }
}

}
}
}   // namespace ns_Scaleform_Alg_ReverseArray_Ptr

// @f4 0x1422b3ee0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:638
namespace ns_Scaleform_GFx_AS3_VectorBase_Shift_Value {
namespace Scaleform {

typedef size_t UPInt;

class MemoryHeap;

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
    MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase {
public:
    void RemoveAt(UPInt index);

    UPInt GetSize() const { return Data.Size; }

    ArrayData Data;
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
public:
    T& operator[](UPInt index) { return this->Data.Data[index]; }
};

namespace GFx {

class ASStringManager;

class ASStringNode {
public:
    void ReleaseNode();

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value {
public:
    void Assign(const Value& other);

    Value& operator=(const Value& other) {
        Assign(other);
        return *this;
    }

    unsigned long Flags;
    void* Bonus;
    void* pValue;
    void* pValueExtra;
};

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

    void ThrowSecurityError(const Error& e);
};

class ArrayBase {
public:
    VM& GetVM() const { return VMRef; }

    bool CheckFixed() const {
        if (Fixed) {
            VM& vm = GetVM();
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }

    void* pUnknown00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase {
public:
    template <class U>
    void Shift(U& result) {
        if (CheckFixed() && ValueA.GetSize() != 0) {
            result = ValueA[0];
            ValueA.RemoveAt(0);
        }
    }

    ArrayDH<T> ValueA;
};

// src: PC_PDB_2019 0x1422b3ee0
template void VectorBase<Value>::Shift<Value>(Value& result);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Shift_Value

// @f4 0x1422b76d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:833
namespace ns_Scaleform_GFx_AS3_VectorBase_Splice_Ptr {
// Scaleform GFx AS3: Vector.<String>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_String; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_String
{
public:
    static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_String : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_String TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b76d0
template <>
template <>
void VectorBase<Ptr<ASStringNode> >::Splice<Instances::fl_vec::Vector_String>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_String& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_String> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_String> r = InstanceTraits::fl_vec::Vector_String::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Splice_Ptr

// @f4 0x1422b7870  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:833
namespace ns_Scaleform_GFx_AS3_VectorBase_Splice_double {
// Scaleform GFx AS3: Vector.<Number>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_double; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_double
{
public:
    static Pickable<Instances::fl_vec::Vector_double> MakeInstance(Vector_double& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_double : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_double TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b7870
template <>
template <>
void VectorBase<double>::Splice<Instances::fl_vec::Vector_double>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_double& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_double> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_double> r = InstanceTraits::fl_vec::Vector_double::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Splice_double

// @f4 0x1422b7a10  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:833
namespace ns_Scaleform_GFx_AS3_VectorBase_Splice_long {
// Scaleform GFx AS3: Vector.<int>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_int; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_int
{
public:
    static Pickable<Instances::fl_vec::Vector_int> MakeInstance(Vector_int& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_int : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_int TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b7a10
template <>
template <>
void VectorBase<SInt32>::Splice<Instances::fl_vec::Vector_int>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_int& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_int> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_int> r = InstanceTraits::fl_vec::Vector_int::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Splice_long

// @f4 0x1422b7bb0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:833
namespace ns_Scaleform_GFx_AS3_VectorBase_Splice_Vector_object {
// Scaleform GFx AS3: Vector.<Object>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_object; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_object
{
public:
    static Pickable<Instances::fl_vec::Vector_object> MakeInstance(Vector_object& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_object : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_object TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b7bb0
template <>
template <>
void VectorBase<Value>::Splice<Instances::fl_vec::Vector_object>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_object& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_object> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_object> r = InstanceTraits::fl_vec::Vector_object::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Splice_Vector_object

// @f4 0x1422b7d50  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:833
namespace ns_Scaleform_GFx_AS3_VectorBase_Splice_ulong {
// Scaleform GFx AS3: Vector.<uint>.splice(), the VectorBase<T>::Splice template body.

namespace Scaleform {

typedef long SInt32;
typedef unsigned long UInt32;
typedef unsigned __int64 UPInt;

template <class C>
class Ptr
{
public:
    C* pObject;
};

namespace Alg {
template <class T>
inline const T Min(const T a, const T b) { return (a < b) ? a : b; }
}

template <class T, int SID, class Policy>
class ArrayDH
{
public:
    UPInt GetSize() const { return Size; }

    T* Data;
    UPInt Size;
    UPInt Capacity;
    void* pHeap;
};

class ArrayDefaultPolicy
{
};

template <class T>
class Pickable
{
public:
    explicit Pickable(T* p) : pV(p) {}
    T* GetPtr() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

namespace GFx {

struct ASStringNode
{
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

class ASString
{
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }

private:
    bool Result;
};

class Object;
class Traits;

class Value
{
public:
    CheckResult Convert2Int32(SInt32& result) const;
    CheckResult Convert2UInt32(UInt32& result) const;
    void Pick(Object* v);
    template <class T>
    void Pick(const Pickable<T>& v) { Pick(v.GetPtr()); }

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

// stand-in: only what Splice reaches
class VM
{
public:
    enum ErrorID
    {
        eOutOfRangeError = 1125,
        eVectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

    private:
        int ID;
        ASString Message;
    };

    // ThrowRangeError is folded into this name in the symbol map
    void ThrowSecurityError(const Error& e);
};

// stand-in: only the fields reached here
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

    void* unk00[5];
    Traits* pTraits;                              // +0x28
};

namespace Instances { namespace fl_vec { class Vector_uint; } }

namespace InstanceTraits { namespace fl_vec {
class Vector_uint
{
public:
    static Pickable<Instances::fl_vec::Vector_uint> MakeInstance(Vector_uint& t);
};
} }

namespace Instances {
namespace fl {
class Object : public AS3::Object
{
};
}
namespace fl_vec {
class Vector_uint : public fl::Object
{
public:
    typedef InstanceTraits::fl_vec::Vector_uint TraitsType;

    TraitsType& GetInstanceTraits() const { return reinterpret_cast<TraitsType&>(GetTraits()); }
};
}
}

// stand-in: only the fields reached here
class ArrayBase
{
public:
    VM& GetVM() const { return VMRef; }

    CheckResult CheckFixed() const
    {
        if (Fixed)
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
        return !Fixed;
    }

    void* unk00;
    bool Fixed;
    VM& VMRef;
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    UPInt GetSize() const { return ValueA.GetSize(); }

    template <class V>
    void Splice(Value& result, unsigned argc, const Value* const argv, V& currObj);

protected:
    void Insert(UPInt pos, unsigned argc, const Value* argv);
    template <class V>
    void DeleteMultipleAt(UPInt ind, UPInt num, V& v);

public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422b7d50
template <>
template <>
void VectorBase<UInt32>::Splice<Instances::fl_vec::Vector_uint>(Value& result, unsigned argc, const Value* const argv, Instances::fl_vec::Vector_uint& currObj)
{
    if (!CheckFixed())
        return;

    SInt32 startIndex = 0;
    if (argc > 0 && !argv[0].Convert2Int32(startIndex))
        return;

    UInt32 deleteCount = 0;
    const UInt32 size = static_cast<UInt32>(GetSize());
    if (startIndex < 0)
        startIndex += size;

    if (argc > 1)
    {
        if (!argv[1].Convert2UInt32(deleteCount))
            return;
        const SInt32 end = startIndex + deleteCount;
        if (end < 0 || static_cast<UInt32>(end) > size)
            return GetVM().ThrowSecurityError(VM::Error(VM::eOutOfRangeError, GetVM()));
    }
    else
        deleteCount = size - startIndex;

    // r is the PDB's stack local (the MakeInstance return slot); vec is its register copy.
    Pickable<Instances::fl_vec::Vector_uint> vec(NULL);
    {
        Pickable<Instances::fl_vec::Vector_uint> r = InstanceTraits::fl_vec::Vector_uint::MakeInstance(currObj.GetInstanceTraits());
        vec = r;
    }
    result.Pick(vec);

    if (startIndex <= static_cast<SInt32>(size) && startIndex >= 0)
    {
        DeleteMultipleAt(startIndex, deleteCount, *vec);

        if (argc > 2)
        {
            startIndex = Alg::Min<SInt32>(static_cast<SInt32>(GetSize()), startIndex);
            Insert(startIndex, argc - 2, argv + 2);
        }
    }
}

} } } // namespace Scaleform::GFx::AS3
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Splice_ulong

// @f4 0x1422b85e0  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Vector_String {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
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
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_vec {
class Vector_String : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422b85e0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_vec::Vector_String>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_vec::Vector_String> from)
{
    to.AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Vector_String

// @f4 0x1422b8650  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Vector_double {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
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
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_vec {
class Vector_double : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422b8650
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_vec::Vector_double>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_vec::Vector_double> from)
{
    to.AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Vector_double

// @f4 0x1422b86c0  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Vector_int {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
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
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_vec {
class Vector_int : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422b86c0
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_vec::Vector_int>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_vec::Vector_int> from)
{
    to.AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Vector_int

// @f4 0x1422b8730  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Vector_object {
// Scaleform GFx AS3: stores an object reference in a value; the by-value reference is released on return.

namespace Scaleform { namespace GFx { namespace AS3 {

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Object : public GASRefCountBase
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object; a pointer with the low bit set is a weak reference that is not
// counted.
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
        if (pObject)
        {
            if ((reinterpret_cast<size_t>(pObject) & 1) != 0)
                pObject = reinterpret_cast<T*>(reinterpret_cast<size_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void AssignUnsafe(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace Impl {

// Converts From to To without checking the type.
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, From from);
};

}

namespace Instances { namespace fl_vec {
class Vector_object : public Instances::fl::Object
{
};
}}

// src: PC_PDB_2019 0x1422b8730
template <>
Impl::ConvertUnsafe<SPtr<Instances::fl_vec::Vector_object>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl_vec::Vector_object> from)
{
    to.AssignUnsafe(from.GetPtr());
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Vector_object

// @f4 0x1422b8a10  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_Scaleform_GFx_ASString_ctor {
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
    long res; UnboxResult(VM& v, Value& r) : vm(v), result(r), res(0) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    ASString a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1<A1>& def);
};

// src: PC_PDB_2019 0x1422b8a10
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

template UnboxArgV1<long, const ASString&>::UnboxArgV1(
    VM&, Value&, unsigned int, const Value*, const DefArgs1<const ASString&>&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_Scaleform_GFx_ASString_ctor

// @f4 0x1422badb0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_int_dtor {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Free(void* p);   // 60
};
}
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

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
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
public:
    uint32_t RefCount;   // 20
};
class Object : public RefCountBaseGC<328> {
};
template <class T>
class SPtr {
public:
    SPtr(const SPtr& o) : pObject(o.pObject) { if (pObject) pObject->AddRef(); }
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<char*>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* GetPtr() const { return pObject; }
    T* pObject;
};
class Traits {
public:
    virtual ~Traits();
    virtual void v1();
    virtual void v2();
    virtual void v3();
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
namespace InstanceTraits { namespace fl_vec { class Vector_int : public Object {}; } }
namespace ClassTraits { namespace fl_vec {
class __declspec(novtable) Vector_int : public Traits {
public:
    virtual ~Vector_int();
    SPtr<InstanceTraits::fl_vec::Vector_int> pInstanceTraits;   // c8
};
}}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422badb0
ClassTraits::fl_vec::Vector_int::~Vector_int() {
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_vec_Vector_int_dtor

// @f4 0x1422bb6b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:256
namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_operator_call_long {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;

class Value
{
public:
    enum { kInt = 2 };

    Value(long v) throw() : Flags(kInt), Bonus(0), VInt(v) {}

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    long VInt;
    void* pad18;

    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();      // Release
    bool IsWeakRef() const throw() { return (Flags >> 9) & 1; }

    ~Value() throw()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
int CompareFunct(VM& vm, const Value& func, const Value& a, const Value& b);
}

template <class T>
class VectorBase
{
public:
    class CompareValuePtr
    {
    public:
        bool operator()(const T* a, const T* b) const;

        VM& Vm;
        const Value& Func;
    };
};

// src: PC_PDB_2019 0x1422bb6b0
template <>
bool VectorBase<long>::CompareValuePtr::operator()(const long* a, const long* b) const
{
    Value vb(*b);
    Value va(*a);
    return Impl::CompareFunct(Vm, Func, va, vb) < 0;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_operator_call_long

// @f4 0x1422bb8c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:256
namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_operator_call_Ptr {
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {
class VM;
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    Value(ASStringNode* p);
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace Impl {
int CompareFunct(VM& vm, const Value& funct, const Value& a, const Value& b);
}
template <class T>
class VectorBase {
public:
    class CompareValuePtr {
    public:
        VM* pVM;
        const Value* Func;
        bool Call(const T* a, const T* b) const;
    };
};
}
}
}

template <>
bool Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::CompareValuePtr::Call(
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>* a,
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>* b) const
{
    GFx::ASStringNode* pa = a->pObject;
    VM& vm = *pVM;
    return Impl::CompareFunct(vm, *Func, Value(pa), Value(b->pObject)) < 0;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_operator_call_Ptr

// @f4 0x1422bbb50  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:106
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_operator_call_Ptr {
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
};
template <class T1, class T2>
struct Pair {
    T1 First;
    T2 Second;
    __forceinline Pair(const T1& f, const T2& s) : First(f), Second(s) {}
};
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
    __forceinline void PushBack(const T& val) { Data.PushBack(val); }
};
namespace GFx {
struct ASStringNode;
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:

    uint32_t Flags;
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }

    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    Value(ASStringNode* p);
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
    CheckResult Convert2Number(double& result) const;
};
template <class T>
class VectorBase {
public:
    class Value2NumberCollector {
    public:
        void* vftable;
        ArrayDH<Pair<double, unsigned long>>* Pairs;
        void Call(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Value2NumberCollector::Call(
    unsigned long ind, const Scaleform::Ptr<Scaleform::GFx::ASStringNode>& v)
{
    double num;
    Value value(v.pObject);
    if (value.Convert2Number(num)) {
        Pairs->PushBack(Pair<double, unsigned long>(num, ind));
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2NumberCollector_operator_call_Ptr

// @f4 0x1422bbcf0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:198
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_operator_call_long {
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(ASStringNode* p) : pNode(p) {
        ++pNode->RefCount;
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->RefCount;
    }
    __forceinline ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};
struct StringManagerBuiltins {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};
struct StringManager {
    uint8_t unk00[0x208];
    StringManagerBuiltins* pBuiltins;
};
}
template <class T1, class T2>
struct Pair {
    T1 First;
    T2 Second;
    __forceinline Pair(const T1& f, const T2& s) : First(f), Second(s) {}
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) { Data.PushBack(val); }
};
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:

    uint32_t Flags;
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }

    uint32_t unk04;
    void* Bonus;
    long Val;
    uint8_t unk14[0x0c];

    __forceinline Value(long v) : Flags(2), Bonus(0), Val(v) {}
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
    CheckResult Convert2String(ASString& result) const;
};
class VM {
public:
    uint8_t unk00[0x10];
    StringManager* pStringManager;
    __forceinline ASString CreateEmptyString() const {
        return ASString(&pStringManager->pBuiltins->EmptyNode);
    }
};
template <class T>
class VectorBase {
public:
    class Value2StrCollector {
    public:
        void* vftable;
        VM* pVM;
        ArrayDH<Pair<ASString, unsigned long>>* Pairs;
        void Call(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<long>::Value2StrCollector::Call(
    unsigned long ind, const long& v)
{
    GFx::ASString str(pVM->CreateEmptyString());
    if (!Value(v).Convert2String(str)) {
        return;
    }
    Pairs->PushBack(Pair<GFx::ASString, unsigned long>(str, ind));
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_operator_call_long

// @f4 0x1422bbe00  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:184
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_operator_call_AS3_Obj_Vec_All {
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(ASStringNode* p) : pNode(p) {
        ++pNode->RefCount;
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->RefCount;
    }
    __forceinline ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};
struct StringManagerBuiltins {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};
struct StringManager {
    uint8_t unk00[0x208];
    StringManagerBuiltins* pBuiltins;
};
}
template <class T1, class T2>
struct Pair {
    T1 First;
    T2 Second;
    __forceinline Pair(const T1& f, const T2& s) : First(f), Second(s) {}
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) { Data.PushBack(val); }
};
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:

    uint32_t Flags;
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }

    uint32_t unk04;
    void* Bonus;
    unsigned long Val;
    uint8_t unk14[0x0c];

    __forceinline Value(unsigned long v) : Flags(3), Bonus(0), Val(v) {}
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
    CheckResult Convert2String(ASString& result) const;
};
class VM {
public:
    uint8_t unk00[0x10];
    StringManager* pStringManager;
    __forceinline ASString CreateEmptyString() const {
        return ASString(&pStringManager->pBuiltins->EmptyNode);
    }
};
template <class T>
class VectorBase {
public:
    class Value2StrCollector {
    public:
        void* vftable;
        VM* pVM;
        ArrayDH<Pair<ASString, unsigned long>>* Pairs;
        void Call(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<unsigned long>::Value2StrCollector::Call(
    unsigned long ind, const unsigned long& v)
{
    GFx::ASString str(pVM->CreateEmptyString());
    if (!Value(v).Convert2String(str)) {
        return;
    }
    Pairs->PushBack(Pair<GFx::ASString, unsigned long>(str, ind));
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_operator_call_AS3_Obj_Vec_All

// @f4 0x1422bc020  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:161
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_operator_call_Ptr {
// src: PDB 1.10.155

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(ASStringNode* p) : pNode(p) {
        ++pNode->RefCount;
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->RefCount;
    }
    __forceinline ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};
}
template <class T1, class T2>
struct Pair {
    T1 First;
    T2 Second;
    __forceinline Pair(const T1& f, const T2& s) : First(f), Second(s) {}
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) { Data.PushBack(val); }
};
namespace GFx {
namespace AS3 {
template <class T>
class VectorBase {
public:
    class Value2StrCollector {
    public:
        void* vftable;
        void* pVM;
        ArrayDH<Pair<ASString, unsigned long>>* Pairs;
        void Call(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Value2StrCollector::Call(
    unsigned long ind, const Scaleform::Ptr<Scaleform::GFx::ASStringNode>& v)
{
    GFx::ASString str(v.pObject);
    Pairs->PushBack(Pair<GFx::ASString, unsigned long>(str, ind));
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_operator_call_Ptr

// @f4 0x1422bc0a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:147
namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_operator_call_Value {
// src: PDB 1.10.155

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
class ASString {
public:
    ASStringNode* pNode;
    __forceinline ASString(ASStringNode* p) : pNode(p) {
        ++pNode->RefCount;
    }
    __forceinline ASString(const ASString& o) : pNode(o.pNode) {
        ++pNode->RefCount;
    }
    __forceinline ~ASString() {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};
struct StringManagerBuiltins {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};
struct StringManager {
    uint8_t unk00[0x208];
    StringManagerBuiltins* pBuiltins;
};
}
template <class T1, class T2>
struct Pair {
    T1 First;
    T2 Second;
    __forceinline Pair(const T1& f, const T2& s) : First(f), Second(s) {}
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
    __forceinline void PushBack(const T& val) { Data.PushBack(val); }
};
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2String(ASString& result) const;
};
class VM {
public:
    uint8_t unk00[0x10];
    StringManager* pStringManager;
    __forceinline ASString CreateEmptyString() const {
        return ASString(&pStringManager->pBuiltins->EmptyNode);
    }
};
template <class T>
class VectorBase {
public:
    class Value2StrCollector {
    public:
        void* vftable;
        VM* pVM;
        ArrayDH<Pair<ASString, unsigned long>>* Pairs;
        void Call(unsigned long ind, const T& v);
    };
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Value2StrCollector::Call(
    unsigned long ind, const Scaleform::GFx::AS3::Value& v)
{
    GFx::ASString str(pVM->CreateEmptyString());
    if (v.Convert2String(str)) {
        Pairs->PushBack(Pair<GFx::ASString, unsigned long>(str, ind));
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Value2StrCollector_operator_call_Value

// @f4 0x1422be2a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:181
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3toLocaleString {
// src: PC_PDB_2019 0x1422be2a0
// Scaleform AS3 Vector.<String>.toLocaleString: joins the elements with the VM's built-in "," string and stores the
// result in the caller's string.

namespace Scaleform
{
namespace GFx
{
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

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }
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
class ASStringManager
{
public:
    const ASString& GetBuiltin(int index) const { return Builtins[index]; }

    ASString Builtins[15];
};

class VM
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    ASStringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const;
};

namespace Instances
{
namespace fl_vec
{
class Vector_String
{
public:
    void AS3toLocaleString(ASString& result);

    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;
    uint8_t unk30[0x40 - 0x30];
    ArrayBase V;
};

void Vector_String::AS3toLocaleString(ASString& result)
{
    result = V.ToString(GetVM().GetStringManager().GetBuiltin(14));
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_AS3toLocaleString

// @f4 0x1422be300  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:181
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3toLocaleString {
// src: PC_PDB_2019 0x1422be300
// Scaleform AS3 Vector.<double>.toLocaleString: joins the elements with the VM's built-in "," string and stores the
// result in the caller's string.

namespace Scaleform
{
namespace GFx
{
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

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }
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
class ASStringManager
{
public:
    const ASString& GetBuiltin(int index) const { return Builtins[index]; }

    ASString Builtins[15];
};

class VM
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    ASStringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const;
};

namespace Instances
{
namespace fl_vec
{
class Vector_double
{
public:
    void AS3toLocaleString(ASString& result);

    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;
    uint8_t unk30[0x40 - 0x30];
    ArrayBase V;
};

void Vector_double::AS3toLocaleString(ASString& result)
{
    result = V.ToString(GetVM().GetStringManager().GetBuiltin(14));
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3toLocaleString

// @f4 0x1422be360  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:181
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3toLocaleString {
// src: PC_PDB_2019 0x1422be360
// Scaleform AS3 Vector.<int>.toLocaleString: joins the elements with the VM's built-in "," string and stores the
// result in the caller's string.

namespace Scaleform
{
namespace GFx
{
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

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }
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
class ASStringManager
{
public:
    const ASString& GetBuiltin(int index) const { return Builtins[index]; }

    ASString Builtins[15];
};

class VM
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    ASStringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const;
};

namespace Instances
{
namespace fl_vec
{
class Vector_int
{
public:
    void AS3toLocaleString(ASString& result);

    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;
    uint8_t unk30[0x40 - 0x30];
    ArrayBase V;
};

void Vector_int::AS3toLocaleString(ASString& result)
{
    result = V.ToString(GetVM().GetStringManager().GetBuiltin(14));
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_AS3toLocaleString

// @f4 0x1422be420  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:181
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3toLocaleString {
// src: PC_PDB_2019 0x1422be420
// Scaleform AS3 Vector.<uint>.toLocaleString: joins the elements with the VM's built-in "," string and stores the
// result in the caller's string.

namespace Scaleform
{
namespace GFx
{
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

    uint8_t unk00[0x18];
    int RefCount;
};

class ASString
{
public:
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    void operator=(const ASString& src) { AssignNode(src.pNode); }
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
class ASStringManager
{
public:
    const ASString& GetBuiltin(int index) const { return Builtins[index]; }

    ASString Builtins[15];
};

class VM
{
public:
    ASStringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    ASStringManager* pStringManager;
};

class Traits
{
public:
    VM& GetVM() const { return *pVM; }

    uint8_t unk00[0x80];
    VM* pVM;
};

class ArrayBase
{
public:
    ASString ToString(const ASString& sep) const;
};

namespace Instances
{
namespace fl_vec
{
class Vector_uint
{
public:
    void AS3toLocaleString(ASString& result);

    VM& GetVM() const { return pTraits->GetVM(); }

    uint8_t unk00[0x28];
    Traits* pTraits;
    uint8_t unk30[0x40 - 0x30];
    ArrayBase V;
};

void Vector_uint::AS3toLocaleString(ASString& result)
{
    result = V.ToString(GetVM().GetStringManager().GetBuiltin(14));
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_AS3toLocaleString

// @f4 0x1422be4e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:175
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3toString {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t pad00[0x18];
    uint32_t RefCount;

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

class ASConstString {
public:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    ~ASString() {
        pNode->Release();
    }

    void AssignNode(ASStringNode* pnode) {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASString& operator=(const ASString& src) {
        AssignNode(src.pNode);
        return *this;
    }
};

namespace AS3 {

class StringManager {
public:
    uint8_t pad00[0x70];
    ASString BuiltinComma;
};

class VM {
public:
    uint8_t pad00[0x10];
    StringManager* StringManagerRef;
};

class Traits {
public:
    uint8_t pad00[0x80];
    VM* pVM;
};

class ArrayBase {
public:
    ASString ToString(const ASString& sep) const;
};

template <typename T>
class VectorBase : public ArrayBase {
public:
    uint8_t pad00[0x38];
};

namespace Instances {

namespace fl {

class Object {
public:
    uint8_t pad00[0x28];
    Traits* pTraits;
    uint8_t pad30[0x10];
};

} // namespace fl

namespace fl_vec {

class Vector_double : public fl::Object {
public:
    VectorBase<double> V;

    void AS3toString(ASString& result);
};

// src: PC_PDB_2019 0x1422be4e0
void Vector_double::AS3toString(ASString& result) {
    result = V.ToString(pTraits->pVM->StringManagerRef->BuiltinComma);
}

} // namespace fl_vec
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_AS3toString

// @f4 0x1422be5a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:176
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3toString {
namespace Scaleform { namespace GFx {
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
    void ReleaseNode();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int RefCount;   // 18
};
class ASString {
public:
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* pnode) {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }
    ASString& operator=(const ASString& src) { AssignNode(src.pNode); return *this; }
    ASStringNode* pNode;
};
namespace AS3 {
enum BuiltinType { AS3Builtin_comma = 14 };
class StringManager {
public:
    const ASString& GetBuiltin(BuiltinType btype) const { return Builtins[btype]; }
    ASString Builtins[15];   // 00
};
class VM {
public:
    StringManager& GetStringManager() const { return *StringManagerRef; }
    uint64_t unk00;
    uint64_t unk08;
    StringManager* StringManagerRef;   // 10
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
class ArrayBase {
public:
    ASString ToString(const ASString& sep) const;
};
class Object {
public:
    virtual ~Object();
    VM& GetVM() const { return GetTraits().GetVM(); }
    Traits& GetTraits() const { return *pTraits; }
    StringManager& GetStringManager() const { return GetVM().GetStringManager(); }
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    Traits* pTraits;   // 28
    uint64_t unk30;
    uint64_t unk38;
};
namespace Instances { namespace fl_vec {
class Vector_object : public Object {
public:
    void AS3toString(ASString& result);
    ArrayBase V;   // 40
};
}}
}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3::Instances::fl_vec;

// src: PC_PDB_2019 0x1422be5a0
void Vector_object::AS3toString(ASString& result) {
    result = V.ToString(GetStringManager().GetBuiltin(AS3::AS3Builtin_comma));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_AS3toString

// @f4 0x1422bea80  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:370
namespace ns_Scaleform_GFx_AS3_VectorBase_long_Append_ArrayDH {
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
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append(const ArrayDH<long>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<long>::Append(const ArrayDH<long>& arr) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < arr.Data.Size; ++i) {
        V.PushBack(arr.Data.Data[i]);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_Append_ArrayDH

// @f4 0x1422beb70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:362
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Append_AS3_Obj_Vec_All {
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
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append(const VectorBase<unsigned long>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<unsigned long>::Append(const VectorBase<unsigned long>& other) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < static_cast<uint32_t>(other.V.Size); ++i) {
        V.PushBack(other.V.Data[i]);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Append_AS3_Obj_Vec_All

// @f4 0x1422bec70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:370
namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Append_ArrayDH {
// src: PC_PDB_2019 0x1422bec70
// Scaleform::GFx::AS3::VectorBase<unsigned long>::Append
namespace Scaleform {

struct ArrayDefaultPolicy {
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SI>
struct AllocatorDH {
    static void Construct(T* p, const T& v) { if (p) *p = v; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;                 // +0x00
    uint64_t Size;           // +0x08
    SizePolicy Policy;       // +0x10

    uint64_t GetCapacity() const { return Policy.GetCapacity(); }

    void Reserve(const void* heap, uint64_t newCapacity);

    void ResizeNoConstruct(const void* heap, uint64_t newSize) {
        const uint64_t oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (GetCapacity() >> 1))
                Reserve(heap, newSize);
        } else if (newSize > GetCapacity()) {
            Reserve(heap, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, int SI, class P>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, SI>, P> {
    const void* pHeap;       // +0x18

    uint64_t GetSize() const { return this->Size; }
    const T& operator[](uint64_t i) const { return this->Data[i]; }

    void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        AllocatorDH<T, SI>::Construct(this->Data + this->Size - 1, val);
    }
};

namespace GFx {

struct ASStringNode {
    void ReleaseNode();
    uint8_t pad[0x18];
    uint32_t refCount;       // +0x18
};

struct ASString {
    ASStringNode* node;      // +0x00
    ~ASString() {
        ASStringNode* n = node;
        if (--n->refCount == 0)
            n->ReleaseNode();
    }
};

namespace AS3 {

class VM {
public:
    enum ErrorID { SecurityError = 0x466 };

    class Error {
    public:
        Error(ErrorID id, VM& vm);
        uint64_t reserved;   // +0x00
        ASString message;    // +0x08
    };

    void ThrowSecurityError(const Error& e);

    uint64_t reserved0;      // +0x00
    uint8_t sealed;          // +0x08
    uint8_t pad[7];
    VM* self;                // +0x10
};

template <class T>
class VectorBase : public VM {
public:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;   // +0x18
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

typedef Scaleform::ArrayDH<unsigned long, 2, Scaleform::ArrayDefaultPolicy> ArrT;
typedef Scaleform::GFx::AS3::VectorBase<unsigned long> VecT;

void Scaleform_GFx_AS3_VectorBase_unsigned_long_Append(VecT* self, const ArrT& arr) {
    if (self->sealed) {
        Scaleform::GFx::AS3::VM* vm = self->self;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::SecurityError, *vm));
    }
    if (self->sealed)
        return;
    uint64_t i = 0;
    while (i < arr.GetSize()) {
        self->ValueA.PushBack(arr[i]);
        ++i;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_unsigned_long_Append_ArrayDH

// @f4 0x1422bed60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:362
namespace ns_Scaleform_GFx_AS3_VectorBase_double_Append_AS3_Obj_Vec_All {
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
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append(const VectorBase<double>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<double>::Append(const VectorBase<double>& other) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < static_cast<uint32_t>(other.V.Size); ++i) {
        V.PushBack(other.V.Data[i]);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_Append_AS3_Obj_Vec_All

// @f4 0x1422bee50  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:370
namespace ns_Scaleform_GFx_AS3_VectorBase_double_Append_ArrayDH {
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
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append(const ArrayDH<double>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<double>::Append(const ArrayDH<double>& arr) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < arr.Data.Size; ++i) {
        V.PushBack(arr.Data.Data[i]);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_Append_ArrayDH

// @f4 0x1422bf010  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:370
namespace ns_Scaleform_GFx_AS3_VectorBase_Append_ArrayDH {
// src: PDB 1.10.155

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(const Ptr<T>& o) {
        if (o.pObject) {
            ++o.pObject->RefCount;
        }
        pObject = o.pObject;
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append(const ArrayDH<T>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Append(
    const Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>& arr)
{
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < arr.Data.Size; ++i) {
        V.PushBack(arr.Data.Data[i]);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Append_ArrayDH

// @f4 0x1422bf0d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:362
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Append_AS3_Obj_Vec_All {
// src: PDB 1.10.155

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
template <class T>
struct ArrayDH {
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> Data;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class Value {
private:
    void AddRefWeakRef() const;
public:

    uint32_t Flags;
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }

    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    void AddRefInternal() const;
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , V1(other.V1)
        , V2(other.V2)
    {
        if (other.GetKind() > 9) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }
};
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void Append(const VectorBase<Value>& other);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Append(const VectorBase<Value>& other) {
    if (!CheckFixed()) {
        return;
    }
    for (size_t i = 0; i < static_cast<uint32_t>(other.V.Size); ++i) {
        V.PushBack(other.V.Data[i]);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Append_AS3_Obj_Vec_All

// @f4 0x1422bf1e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:370
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Append_ArrayDH {
// Scaleform::String::InitStruct vftable
extern const void* const Scaleform_String_InitStruct_vftable[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    template <class T>
    class Pickable
    {
    public:
        explicit Pickable(T* p) : pV(p) {}
        T* GetPtr() const { return pV; }
        T* operator->() const { return pV; }

        T* pV;
    };

    template <class C>
    class Ptr
    {
    public:
        C* pObject;
    };

    class MemoryHeap;

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, int SID>
    struct AllocatorDH
    {
    };

    template <class T>
    inline T* Construct(void* p, const T& source)
    {
        return ::new (p) T(source);
    }

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataDH : public ArrayDataBase<T, Allocator, SizePolicy>
    {
        void PushBack(const T& val)
        {
            this->ResizeNoConstruct(pHeap, this->Size + 1);
            Construct(this->Data + this->Size - 1, val);
        }

        MemoryHeap* pHeap;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayDH
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        const T& operator[](UPInt index) const { return Data.Data[index]; }
        void PushBack(const T& val) { Data.PushBack(val); }

        ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> Data;
    };

    namespace Alg
    {
        template <class T>
        inline T Min(T a, T b) { return (a < b) ? a : b; }
    }

    class MsgFormat;

    class StringDataPtr
    {
    public:
        const char* ToCStr() const { return pStr; }
        UPInt GetSize() const { return Size; }

        const char* pStr;
        UPInt Size;
    };

    class Formatter
    {
    public:
        virtual ~Formatter();
        virtual void vf08();
        virtual void vf10();
        virtual void Convert();

        MsgFormat* pParentFmt;
        bool IsConverted;
    };

    // stand-in without virtuals: the game's InitStruct vftable (Scaleform_String_InitStruct_vftable) has no symbol-map
    // name, so the dtor stores it by hand.
    class String
    {
    public:
        class InitStruct
        {
        public:
            ~InitStruct() { vfptr = Scaleform_String_InitStruct_vftable; }

            const void* const* vfptr;
        };
    };

    class NumericBase
    {
    public:
        unsigned int Precision : 5;
        unsigned int Width : 5;
        char PrefixChar : 7;
        char SeparatorChar : 7;
        bool ShowSign : 1;
        bool BigLetters : 1;
        bool BlankPrefix : 1;
        bool AlignLeft : 1;
        bool SharpSign : 1;
        char* ValueStr;
    };

    class LongFormatter : public Formatter, public String::InitStruct, public NumericBase
    {
    public:
        LongFormatter(unsigned long val);
        LongFormatter(long val);

        virtual void Convert();
        UPInt Scaleform_LongFormatter_GetSize() const;

        void SetBase(unsigned base) { Base = base; }
        void SetBigLetters(bool v) { BigLetters = v; }
        // returns the formatted text; the out-of-line helper has no symbol-map name
        StringDataPtr Scaleform_LongFormatter_GetResult() const;
        const char* ToCStr() const { return ValueStr; }

        unsigned int Base : 5;
        const bool SignedValue : 1;
        bool IsLongLong : 1;
        const __int64 Value;
        char Buff[29];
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

        class ASString
        {
        public:
            explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }

            void Append(const char* str, UPInt len);

            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        class ASStringManager
        {
        public:
            ASStringNode* CreateConstStringNode(const char* pstr, UPInt length, unsigned long stringFlags);
            ASStringNode* CreateStringNode(const char* pstr, UPInt length);
            ASString CreateString(const char* pstr, UPInt length) { return ASString(CreateStringNode(pstr, length)); }
            ASString CreateConstString(const char* pstr, UPInt length, unsigned long stringFlags = 0)
            {
                return ASString(CreateConstStringNode(pstr, length, stringFlags));
            }
            ASString CreateConstString(const char* pstr) { return CreateConstString(pstr, strlen(pstr)); }
        };

        namespace AS3
        {
            class StringManager
            {
            public:
                ASString CreateConstString(const char* pstr) { return pStringManager->CreateConstString(pstr); }
                ASString CreateString(const char* pstr, UPInt length) { return pStringManager->CreateString(pstr, length); }
                const ASString& GetBuiltin(int ind) const { return reinterpret_cast<const ASString&>(Builtins[ind]); }

                ASStringNode* Builtins[65];
                ASStringManager* pStringManager;
            };

            struct ThunkInfo;

            // stand-in: only the fields reached here
            class VM
            {
            public:
                enum ErrorID
                {
                    eInvalidRadixError = 1003,
                    eInvokeOnIncompatibleObjectError = 1004,
                    eOutOfRangeError = 1125,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                StringManager& GetStringManager() const { return StringManagerRef; }
                void ThrowUninitializedError(const Error& e);
                // ThrowRangeError is folded into this name in the symbol map
                void ThrowSecurityError(const Error& e);

                void* unk00[2];
                StringManager& StringManagerRef;
            };

            class Object;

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
                    kNumber = 4
                };
                typedef double Number;

                Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
                {
                    if (other.IsRefCounted())
                    {
                        if (other.IsWeakRef())
                            other.AddRefWeakRef();
                        else
                            other.AddRefInternal();
                    }
                }

                void Assign(const ASString& v);
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void AddRefWeakRef() const;
                void AddRefInternal() const;

            public:
                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsUndefined() const { return GetKind() == kUndefined; }
                bool IsNumber() const { return GetKind() == kNumber; }
                Number AsNumber() const { return value.VNumber; }
                CheckResult Convert2UInt32(unsigned long& result) const;
                CheckResult Convert2Int32(long& result) const;
                void Pick(Object* v);

                unsigned Flags;
                void* Bonus;
                union
                {
                    unsigned VUInt;
                    void* VPtr;
                    double VNumber;
                    unsigned __int64 VU64[2];
                } value;
            };

            class Object
            {
            public:
                void* unk00[5];
                void* pTraits;
            };

            namespace Instances
            {
                namespace fl
                {
                    class Object : public AS3::Object
                    {
                    };
                }

                namespace fl_vec
                {
                    class Vector_String : public fl::Object
                    {
                    };
                }
            }

            namespace InstanceTraits
            {
                namespace fl_vec
                {
                    class Vector_String
                    {
                    public:
                        static Pickable<Instances::fl_vec::Vector_String> MakeInstance(Vector_String& t);
                    };
                }
            }

            // stand-in: only the fields reached here
            class ArrayBase
            {
            public:
                virtual void vf00();

                // ThrowRangeError is folded into ThrowSecurityError in the symbol map
                bool CheckFixed() const
                {
                    if (Fixed)
                    {
                        VM& vm = VMRef;
                        vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
                    }
                    return !Fixed;
                }

                bool Fixed;
                VM& VMRef;
            };

            template <class T>
            class VectorBase : public ArrayBase
            {
            public:
                void Append(const ArrayDH<T, 2, ArrayDefaultPolicy>& arr);

                ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
            };

            // src: PC_PDB_2019 0x1422bf1e0
            template <>
            void VectorBase<Value>::Append(const ArrayDH<Value, 2, ArrayDefaultPolicy>& arr)
            {
                if (!CheckFixed())
                    return;
                for (UPInt i = 0; i < arr.GetSize(); ++i)
                    ValueA.PushBack(arr[i]);
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Append_ArrayDH

// @f4 0x1422bf2f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:371
namespace ns_Scaleform_GFx_AS3_ArrayBase_Append_Instances {
// src: PC_PDB_2019 0x1422bf2f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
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

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node and from another string, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node) : ASConstString(node) { pNode->AddRef(); }
            ASString(const ASString& other) : ASConstString(other.pNode) { pNode->AddRef(); }
            ~ASString() { pNode->Release(); }
        };

        namespace AS3
        {
            class Value;

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor, DoNotCheck, operator bool)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

                void DoNotCheck() const {}
                operator bool() const { return Result; }
                bool operator!() const { return !Result; }

            private:
                bool Result;
            };

            namespace ClassTraits
            {
                // src: PDB 1.10.155 (class, IsParentTypeOf)
                class Traits
                {
                public:
                    bool IsParentTypeOf(const Traits& other) const;
                };
            }

            // src: PDB 1.10.155 (class, the error record, the error identifiers, the throw methods, GetClassTraits); the
            // members are gaps
            class VM
            {
            public:
                // src: PDB 1.10.155 (enumeration, the type check and fixed vector errors)
                enum ErrorID
                {
                    eCheckTypeFailedError = 0x40a,
                    eVectorFixedError = 0x466
                };

                // src: PDB 1.10.155 (class, members ID and Message, the constructor)
                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    ErrorID ID;
                    ASString Message;
                };

                // the map names these two calls ThrowSecurityError and ThrowUninitializedError (the PDB: ThrowRangeError and
                // ThrowTypeError); the shared map's names are what the checker binds
                void ThrowSecurityError(const Error& e);
                void ThrowUninitializedError(const Error& e);

                const ClassTraits::Traits& GetClassTraits(const Value& v) const;

            private:
                unsigned char unknown000[0x2d0];
            };

            namespace Impl
            {
                // src: PDB 1.10.155 (class, members Length and ValueA, GetSize, At); the members are gaps
                class SparseArray
                {
                public:
                    unsigned __int64 GetSize() const { return Length; }
                    const Value& At(unsigned __int64 index) const;

                private:
                    unsigned __int64 Length;
                    unsigned char unknown008[0x60];
                };
            }

            // src: PDB 1.10.155 (class template, base, the first three virtual slots, the reference count word)
            template <int Id>
            class RefCountCollector;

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

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            class Object : public GASRefCountBase
            {
            public:
                unsigned char unknown028[0x18];
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public AS3::Object
                    {
                    };

                    // src: PDB 1.10.155 (class, base, member SA, GetSize, At)
                    class Array : public Object
                    {
                    public:
                        unsigned __int64 GetSize() const { return SA.GetSize(); }
                        const Value& At(unsigned __int64 index) const { return SA.At(index); }

                    private:
                        Impl::SparseArray SA;
                    };
                }
            }

            // src: PDB 1.10.155 (class, members Fixed and VMRef, the virtual slots, the check and append methods)
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();

                VM& GetVM() const { return VMRef; }
                bool GetFixed() const { return Fixed; }

                // Check data type compatibility.
                CheckResult OfCorrectType(const Value& v, const ClassTraits::Traits& tr) const
                {
                    return tr.IsParentTypeOf(GetVM().GetClassTraits(v));
                }

                CheckResult OfCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const;
                CheckResult CheckFixed() const;
                CheckResult CheckCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const;

                virtual unsigned long GetArraySize() const = 0;
                virtual void GetValue(unsigned long, Value&) const = 0;
                virtual void GetValueUnsafe(unsigned long, Value&) const = 0;

                void Append(const Instances::fl::Array& arr, const ClassTraits::Traits& tr);

            protected:
                virtual void PushBackValueUnsafe(const Value& v) = 0;

            private:
                bool Fixed;
                VM& VMRef;
            };

            // src: PC_PDB_2019 0x1422cb150 (function name, parameter names)
            // @f4-second-body 0x1422cb150
            // every element of the array has to be of a type the given class traits are a parent of
            CheckResult ArrayBase::OfCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const
            {
                for (unsigned position = 0; position < arr.GetSize(); ++position)
                {
                    const Value& item = arr.At(position);

                    if (!OfCorrectType(item, tr))
                        return false;
                }

                return true;
            }

            // src: PC_PDB_2019 0x1422c07e0 (function name)
            // @f4-second-body 0x1422c07e0
            // a fixed-length vector cannot grow: the range error is raised and the check fails
            CheckResult ArrayBase::CheckFixed() const
            {
                if (GetFixed())
                    GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));

                return !GetFixed();
            }

            // src: PC_PDB_2019 0x1422c0660 (function name, parameter names)
            // @f4-second-body 0x1422c0660
            // a wrong element type raises the type error and fails the check
            CheckResult ArrayBase::CheckCorrectType(const Instances::fl::Array& arr, const ClassTraits::Traits& tr) const
            {
                bool passed = true;

                if (!OfCorrectType(arr, tr))
                {
                    VM& machine = GetVM();

                    machine.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, machine));

                    passed = false;
                }

                return passed;
            }

            // written after the Scaleform GFx 4.3 source's structure: every element of the array is appended once the vector is
            // not fixed and every element has the right type
            void ArrayBase::Append(const Instances::fl::Array& arr, const ClassTraits::Traits& tr)
            {
                if (!CheckFixed() || !CheckCorrectType(arr, tr))
                    return;

                for (unsigned __int64 position = 0; position < arr.GetSize(); ++position)
                    PushBackValueUnsafe(arr.At(position));
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_Append_Instances

// @f4 0x1422bf7d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:380
namespace ns_Scaleform_GFx_AS3_ArrayBase_AppendCoerce_Instances {
namespace Scaleform
{
    typedef unsigned __int64 UPInt;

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

            const char* pData;
            void* pManager;
            void* pNextAlloc;
            unsigned RefCount;
        };

        class ASString
        {
        public:
            ~ASString() { pNode->Release(); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class VM
            {
            public:
                enum ErrorID
                {
                    eCheckTypeFailedError = 1034,
                    eVectorFixedError = 1126
                };

                class Error
                {
                public:
                    Error(ErrorID id, VM& vm);

                    int ID;
                    ASString Message;
                };

                void ThrowSecurityError(const Error& e);
                void ThrowUninitializedError(const Error& e);
            };

            class Value
            {
            public:
                Value() : Flags(0), Bonus(0) {}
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

                enum KindType
                {
                    kUndefined = 0,
                    kString = 10
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:
                unsigned long Flags;
                void* Bonus;
                void* value[2];
            };

            namespace Impl
            {
                class SparseArray
                {
                public:
                    UPInt GetSize() const { return Length; }
                    const Value& At(UPInt ind) const;

                    UPInt Length;
                };
            }

            namespace Instances
            {
                namespace fl
                {
                    class Object
                    {
                    public:
                        virtual ~Object();

                        void* unk08[7];
                    };

                    class Array : public Object
                    {
                    public:
                        UPInt GetSize() const { return SA.GetSize(); }
                        const Value& At(UPInt ind) const { return SA.At(ind); }

                        Impl::SparseArray SA;
                    };
                }
            }

            namespace ClassTraits
            {
                class Traits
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
                    virtual bool Coerce(const Value& value, Value& result) const;
                };
            }

            class ArrayBase
            {
            public:
                virtual ~ArrayBase();
                virtual void vf08();
                virtual void vf10();
                virtual void vf18();
                virtual void PushBack(const Value& v);

                VM& GetVM() const { return VMRef; }
                bool CheckFixed() const
                {
                    if (Fixed)
                    {
                        VM& vm = GetVM();
                        vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
                    }
                    return !Fixed;
                }

                void AppendCoerce(const Instances::fl::Array& arr, const ClassTraits::Traits& tr);

                bool Fixed;
                VM& VMRef;
            };

            // src: PC_PDB_2019 0x1422bf7d0
            void ArrayBase::AppendCoerce(const Instances::fl::Array& arr, const ClassTraits::Traits& tr)
            {
                if (!CheckFixed())
                    return;
                const UPInt size = arr.GetSize();
                for (UPInt i = 0; i < size; ++i)
                {
                    Value r;
                    if (!tr.Coerce(arr.At(i), r))
                        return GetVM().ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, GetVM()));
                    PushBack(r);
                }
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_AppendCoerce_Instances

// @f4 0x1422bfde0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:482
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_String_Call {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    uint8_t unk00[0x210];
    ClassTraits::Traits* pElemTraits;

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr {
    VecInst* pObject;
    VecSPtr(VecInst* p) : pObject(p) {}
    ~VecSPtr() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" Scaleform::Pickable<VecInst>* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_MakeInstance(Scaleform::Pickable<VecInst>* out, void* instTraits);

struct Vector_String {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422bfde0
void Vector_String::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst> pk;
                VecSPtr v(Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_String_MakeInstance(&pk, pTraits->pInstTraits)->pV);
                Scaleform::GFx::AS3::VM* vm = v.pObject->pTraits->pVM;
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *vm->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_String_Call

// @f4 0x1422bff60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:482
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_double_Call {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    uint8_t unk00[0x1f8];
    ClassTraits::Traits* pElemTraits;

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr {
    VecInst* pObject;
    VecSPtr(VecInst* p) : pObject(p) {}
    ~VecSPtr() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" Scaleform::Pickable<VecInst>* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_MakeInstance(Scaleform::Pickable<VecInst>* out, void* instTraits);

struct Vector_double {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422bff60
void Vector_double::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst> pk;
                VecSPtr v(Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_double_MakeInstance(&pk, pTraits->pInstTraits)->pV);
                Scaleform::GFx::AS3::VM* vm = v.pObject->pTraits->pVM;
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *vm->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_double_Call

// @f4 0x1422c00e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:482
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_int_Call {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    uint8_t unk00[0x200];
    ClassTraits::Traits* pElemTraits;

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr {
    VecInst* pObject;
    VecSPtr(VecInst* p) : pObject(p) {}
    ~VecSPtr() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" Scaleform::Pickable<VecInst>* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_MakeInstance(Scaleform::Pickable<VecInst>* out, void* instTraits);

struct Vector_int {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422c00e0
void Vector_int::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst> pk;
                VecSPtr v(Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_int_MakeInstance(&pk, pTraits->pInstTraits)->pV);
                Scaleform::GFx::AS3::VM* vm = v.pObject->pTraits->pVM;
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *vm->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_int_Call

// @f4 0x1422c0260  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:514
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_object_Call {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
    ClassTraits::Traits* pElemTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr {
    VecInst* pObject;
    VecSPtr(VecInst* p) : pObject(p) {}
    ~VecSPtr() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" {
Scaleform::Pickable<VecInst>* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_MakeInstance(Scaleform::Pickable<VecInst>* out, void* instTraits);
Scaleform::GFx::AS3::Object* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(Scaleform::GFx::AS3::Traits* tr);
}

struct Vector_object {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422c0260
void Vector_object::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst> pk;
                VecSPtr v(Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_object_MakeInstance(&pk, pTraits->pInstTraits)->pV);
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(v.pObject->pTraits)->pTraits->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_object_Call

// @f4 0x1422c03f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:482
namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_uint_Call {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

namespace AS3 {

class Value;
class Object;

namespace ClassTraits {
class Traits;
}

class Traits {
public:
    uint8_t unk00[0x80];
    class VM* pVM;
    uint8_t unk88[0x40];
    void* pInstTraits;
};

class VM {
public:
    enum ErrorID {
        eTypeCoercionFailedError = 0x40a,
        eWrongArgumentCountError = 0x458
    };
    class Error {
    public:
        uint64_t ID;
        ASStringNode* Message;
        Error(ErrorID id, VM& vm);
        ~Error() { Message->Release(); }
    };

    uint8_t unk00[0x208];
    ClassTraits::Traits* pElemTraits;

    Traits& GetValueTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
    void ThrowSecurityError(const Error& e);
};

class Value {
public:
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsUndefined() const { return (Flags & 0x1f) == 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k - 12U) <= 3U || k == 10U) && ValLo == 0;
    }

    void Assign(const Value& v);
    void Assign(Object* v);
};

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;
private:
    void ReleaseInternal() const;
public:
    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

class Object : public RefCountBaseGC<328> {
public:
    uint8_t unk24[0x04];
    Traits* pTraits;
};

class ArrayBase {
public:
    bool AppendCoerce(const Value& v, const ClassTraits::Traits& tr);
};

}  // namespace AS3
}  // namespace GFx

template <typename T>
class Pickable {
public:
    T* pV;
    Pickable() {}
    Pickable(T* p) : pV(p) {}
};

}  // namespace Scaleform

struct VecInst : public Scaleform::GFx::AS3::Object {
    uint8_t unk30[0x10];
    Scaleform::GFx::AS3::ArrayBase V;
};

struct VecSPtr {
    VecInst* pObject;
    VecSPtr(VecInst* p) : pObject(p) {}
    ~VecSPtr() {
        uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
        if ((raw & 1) == 0) {
            pObject->Release();
        }
    }
};

extern "C" Scaleform::Pickable<VecInst>* Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_MakeInstance(Scaleform::Pickable<VecInst>* out, void* instTraits);

struct Vector_uint {
    uint8_t unk00[0x28];
    Scaleform::GFx::AS3::Traits* pTraits;

    void Call(const Scaleform::GFx::AS3::Value& _this, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv);
};

// src: PC_PDB_2019 0x1422c03f0
void Vector_uint::Call(const Scaleform::GFx::AS3::Value&, Scaleform::GFx::AS3::Value& result, uint32_t argc, const Scaleform::GFx::AS3::Value* argv) {
    if (argc == 1) {
        const Scaleform::GFx::AS3::Value& arg = argv[0];
        if (arg.IsUndefined() || arg.IsNull()) {
            result.Assign(arg);
        } else {
            if (&pTraits->pVM->GetValueTraits(arg) == pTraits->pInstTraits) {
                result.Assign(arg);
            } else {
                Scaleform::Pickable<VecInst> pk;
                VecSPtr v(Scaleform_GFx_AS3_InstanceTraits_fl_vec_Vector_uint_MakeInstance(&pk, pTraits->pInstTraits)->pV);
                Scaleform::GFx::AS3::VM* vm = v.pObject->pTraits->pVM;
                const Scaleform::GFx::AS3::ClassTraits::Traits& elemTr = *vm->pElemTraits;
                if (v.pObject->V.AppendCoerce(arg, elemTr)) {
                    result.Assign(v.pObject);
                } else {
                    Scaleform::GFx::AS3::VM* vm2 = pTraits->pVM;
                    vm2->ThrowUninitializedError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eTypeCoercionFailedError, *vm2));
                }
            }
        }
    } else {
        Scaleform::GFx::AS3::VM* vm = pTraits->pVM;
        vm->ThrowSecurityError(Scaleform::GFx::AS3::VM::Error(Scaleform::GFx::AS3::VM::eWrongArgumentCountError, *vm));
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_vec_Vector_uint_Call

// @f4 0x1422c0570  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:284
namespace ns_Scaleform_GFx_AS3_ArrayBase_CheckCallable {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value {
public:
    enum KindType {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kThunkFunction,
        kString
    };
    enum {
        kKindMask = 0x1F
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }

    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    void ThrowUninitializedError(const Error& e);
};

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class ArrayBase {
public:
    virtual ~ArrayBase();

    VM& GetVM() const { return VMRef; }
    CheckResult CheckCallable(const Value& callback) const;

    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 0x1422c0570
CheckResult ArrayBase::CheckCallable(const Value& callback) const {
    const Value::KindType kind = callback.GetKind();
    if (kind > Value::kNumber && static_cast<unsigned int>(kind - Value::kClassTraits) > 3) {
        return true;
    }
    VM& vm = GetVM();
    vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
    return false;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_CheckCallable

// @f4 0x1422c05e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:303
namespace ns_Scaleform_GFx_AS3_ArrayBase_CheckCoerce {
// src: PC_PDB_2019 0x1422c05e0
namespace Scaleform { namespace GFx {
class ASStringNode { public: char nodeState[0x18]; int refs; void ReleaseNode(); void Release() { if (--refs == 0) ReleaseNode(); } };
namespace AS3 {
class Value;
namespace ClassTraits {
class Traits { public:
    struct Methods { void* preceding[11]; bool (*Coerce)(const Traits*,const Value&,Value&); };
    Methods* methods;
};
}
class VM {
public:
    enum ErrorID { CheckTypeFailed = 1034 };
    class Error { public:
        ErrorID id;
        ASStringNode* message;
        Error(ErrorID,VM&);
        ~Error() { message->Release(); }
    };
    void ThrowUninitializedError(const Error&);
};
class CheckResult { bool result; public: CheckResult(bool value) : result(value) {} };
class ArrayBase {
    char arrayState[16];
    VM* vm;
public:
    CheckResult CheckCoerce(const ClassTraits::Traits&,const Value&,Value&) const;
};
CheckResult ArrayBase::CheckCoerce(const ClassTraits::Traits& tr,const Value& v,Value& coerced) const {
    if (!tr.methods->Coerce(&tr,v,coerced)) {
        VM& machine = *vm;
        machine.ThrowUninitializedError(VM::Error(VM::CheckTypeFailed,machine));
        return false;
    }
    return true;
}
} } }
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_CheckCoerce

// @f4 0x1422c0720  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:246
namespace ns_Scaleform_GFx_AS3_ArrayBase_CheckCorrectType_uint {
namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned int RefCount;
};

class ASString {
public:
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

class Value {
public:
    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

namespace ClassTraits {
class Traits {
public:
    bool IsParentTypeOf(const Traits& other) const;
};
} // namespace ClassTraits

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 1034
    };

    class Error {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID ID;
        ASString Message;
    };

    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowUninitializedError(const Error& e);
};

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class ArrayBase {
public:
    virtual ~ArrayBase();

    VM& GetVM() const { return VMRef; }
    CheckResult CheckCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const;

    bool Fixed;
    VM& VMRef;
};

// src: PC_PDB_2019 0x1422c0720
CheckResult ArrayBase::CheckCorrectType(unsigned int argc, const Value* const argv,
                                        const ClassTraits::Traits& tr) const {
    unsigned int i = 0;
    if (argc != 0) {
        for (; i < argc; ++i) {
            if (!tr.IsParentTypeOf(GetVM().GetClassTraits(argv[i]))) {
                VM& vm = GetVM();
                vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
                return false;
            }
        }
        return true;
    }
    return true;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_CheckCorrectType_uint

// @f4 0x1422c07e0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:238
namespace ns_Scaleform_GFx_AS3_ArrayBase_CheckFixed {
// src: PC_PDB_2019 0x1422c07e0
namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char*   pData;
    void*         pManager;
    ASStringNode* pNextAlloc;
    unsigned      RefCount;
};

class ASString
{
public:
    ~ASString()
    {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eVectorFixedError = 1126 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        int      ID;
        ASString Message;
    };

    void ThrowSecurityError(const Error& error);
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();

    CheckResult CheckFixed() const;

    bool Fixed;
    VM&  VMRef;
};

CheckResult ArrayBase::CheckFixed() const
{
    if (Fixed)
    {
        VM& vm = VMRef;
        vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
    }
    return !Fixed;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_CheckFixed

// @f4 0x1422c0a70  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:51
namespace ns_Scaleform_GFx_AS3_Impl_CompareFunct {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
class Value;

namespace Impl {
    // src: PC_PDB_2019 0x1422c0a70
    int CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
}

class CheckResult {
    bool ok;
public:
    CheckResult(bool b = false) : ok(b) {}
    operator bool() const { return ok; }
};

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* val);
extern "C" bool Scaleform_GFx_NumberUtil_IsNEGATIVE_ZERO(double v);
extern "C" bool Scaleform_GFx_NumberUtil_IsPOSITIVE_ZERO(double v);

class Value {
    friend int Impl::CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

public:
    enum KindType {
        kNotANumber = 0
    };

    unsigned long Flags;
    uint64_t Bonus;
    struct VU {
        uint64_t v[2];
    } value;

    Value() : Flags(0), Bonus(0) {}

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & 0x1f);
    }

    bool IsWeakRef() const
    {
        return (Flags >> 9) & 1;
    }

    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    ~Value()
    {
        Release();
    }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    void AddRef() const
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    CheckResult Convert2Number(double& v) const;
    static const Value& GetUndefined();
};

class VM {
    friend int Impl::CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b);
    void ExecuteInternalUnsafe(const Value& funct, const Value& target, Value& result, unsigned int argc, const Value* argv, bool isNew);

public:
    char pad_00[0xa8];
    bool HandleException;
};

namespace NumberUtil {
    inline bool IsNEGATIVE_INFINITY(double v)
    {
        return *(const uint64_t*)&v == 0xfff0000000000000ULL;
    }
    inline bool IsPOSITIVE_INFINITY(double v)
    {
        return *(const uint64_t*)&v == 0x7ff0000000000000ULL;
    }
}

namespace Impl {

// src: PC_PDB_2019 0x1422c0a70
int CompareFunct(VM& vm, const Value& Funct, const Value& a, const Value& b)
{
    Value result;
    Value argv[2] = { a, b };
    const Value& target = Value::GetUndefined();
    vm.ExecuteInternalUnsafe(Funct, target, result, 2, argv, false);
    if (!vm.HandleException)
    {
        double n;
        if (result.Convert2Number(n))
        {
            if (NumberUtil::IsNEGATIVE_INFINITY(n))
                return -1;
            if (NumberUtil::IsPOSITIVE_INFINITY(n))
                return 1;
            if (Scaleform_GFx_NumberUtil_IsNEGATIVE_ZERO(n))
                return -1;
            if (Scaleform_GFx_NumberUtil_IsPOSITIVE_ZERO(n))
                return 1;
            if (n != 0.0)
                return n < 0.0 ? -1 : 1;
        }
    }
    return 0;
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_CompareFunct

// @f4 0x1422c1310  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:260
namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_Equal_long {
// src: PC_PDB_2019 0x1422c1310
//
// Scaleform GFx AS3 vector support: the element comparison that a sorted vector
// uses. CompareValuePtr holds the virtual machine and the ActionScript function
// value that decides the order; Equal compares two elements by handing both,
// boxed as int values, to that function and reporting whether it says "equal".

namespace Scaleform { namespace GFx { namespace AS3 {

class VM;
class Value;

// Drops the strong reference held by a value of a reference-counted type.
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* pvalue);

class Value
{
public:
    // The boxed element kinds this unit needs.
    enum ValueType
    {
        VT_Int    = 2,
        VT_UInt   = 3,
        VT_Number = 4
    };

    explicit Value(long v);
    ~Value();

private:
    void ReleaseWeakRef();

public:
    int      Type;              // 0x00: value type tag in the low five bits
    int      Flags;             // 0x04
    uint64_t Unk08;             // 0x08
    union
    {
        long   Int32Value;      // 0x10
        double NumberValue;
        void*  pData;
    } V;
    uint64_t Unk18;             // 0x18
};

// Boxes an integer as an int value.
inline Value::Value(long v)
{
    Type = VT_Int;
    Unk08 = 0;
    V.Int32Value = v;
}

// Releases whatever the value holds: only the reference-counted types (tags
// above 9) own anything, and bit 9 marks a weak reference on those.
inline Value::~Value()
{
    if ((Type & 0x1f) > 9)
    {
        if ((uint8_t)((uint32_t)Type >> 9) & 1)
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
}

namespace Impl {

// Compares two values with the given function value: 0 when they are equal.
int CompareFunct(VM& vm, const Value& funct, const Value& first, const Value& second);

}

template<class T>
class VectorBase
{
public:
    struct CompareValuePtr
    {
        VM&           Vm;       // 0x00
        const Value&  Func;     // 0x08

        bool Equal(const T* a, const T* b) const
        {
            return Impl::CompareFunct(Vm, Func, Value(*a), Value(*b)) == 0;
        }
    };
};

template bool VectorBase<long>::CompareValuePtr::Equal(const long* a, const long* b) const;

}}}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_Equal_long

// @f4 0x1422c13c0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:260
namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_Equal_ulong {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;

class Value
{
public:
    enum { kUInt = 3 };

    Value(unsigned long v) throw() : Flags(kUInt), Bonus(0), VUInt(v) {}

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    unsigned long VUInt;
    void* pad18;

    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();      // Release
    bool IsWeakRef() const throw() { return (Flags >> 9) & 1; }

    ~Value() throw()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal();
        }
    }

private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
int CompareFunct(VM& vm, const Value& func, const Value& a, const Value& b);
}

template <class T>
class VectorBase
{
public:
    class CompareValuePtr
    {
    public:
        bool Equal(const T* a, const T* b) const;

        VM& Vm;
        const Value& Func;
    };
};

// src: PC_PDB_2019 0x1422c13c0
template <>
bool VectorBase<unsigned long>::CompareValuePtr::Equal(const unsigned long* a, const unsigned long* b) const
{
    Value vb(*b);
    Value va(*a);
    return Impl::CompareFunct(Vm, Func, va, vb) == 0;
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_Equal_ulong

// @f4 0x1422c1520  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:260
namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_Equal_Ptr {
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
struct ASStringNode;
namespace AS3 {
class VM;
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    Value(ASStringNode* p);
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace Impl {
int CompareFunct(VM& vm, const Value& funct, const Value& a, const Value& b);
}
template <class T>
class VectorBase {
public:
    class CompareValuePtr {
    public:
        VM* pVM;
        const Value* Func;
        bool Equal(const T* a, const T* b) const;
    };
};
}
}
}

template <>
bool Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::CompareValuePtr::Equal(
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>* a,
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>* b) const
{
    GFx::ASStringNode* pa = a->pObject;
    VM& vm = *pVM;
    return Impl::CompareFunct(vm, *Func, Value(pa), Value(b->pObject)) == 0;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_CompareValuePtr_Equal_Ptr

// @f4 0x1422c2010  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_String_5 {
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

namespace Instances { namespace fl_vec {
class Vector_String : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_String::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_5)(ASString& result);

// src: PC_PDB_2019 0x1422c2010
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_String* obj = static_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_5)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_String_5

// @f4 0x1422c2080  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_String_16 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.Scaleform_GFx_AS3_Value_AssignUnsafe_Object(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec {
class Vector_String : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_String::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_16)(SPtr<Instances::fl_vec::Vector_String>& result);

// src: PC_PDB_2019 0x1422c2080
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 16, SPtr<Instances::fl_vec::Vector_String> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_String* obj = static_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_String> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_16)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_String_16

// @f4 0x1422c2130  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_String_17 {
namespace Scaleform { namespace GFx {

class ASStringManager;

// A shared string node; freed through the manager when its count drops to zero.
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;          // 0x00
    ASStringManager* pManager;  // 0x08
    ASStringNode* pNextAlloc;   // 0x10
    uint32_t RefCount;          // 0x18
    uint32_t HashFlags;         // 0x1c
    uint32_t Size;              // 0x20
};

// Owns the string nodes; the empty string's node is embedded.
class ASStringManager {
public:
    ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;   // 0x40
};

// A reference-counted string.
class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

// The builtin strings and the manager that creates the rest.
class StringManager {
public:
    ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

    ASStringNode* Builtins[65];        // 0x000
    ASStringManager* pStringManager;   // 0x208
};

class Object {};

class Value {
public:
    Object* GetObject() const { return value.VObj; }

    void AssignUnsafe(const ASString& v);

    unsigned long Flags;
    void* Bonus;
    union VU {
        Object* VObj;
        void* VPtr;
    } value;
    uint8_t unk18[8];
};

struct ThunkInfo;

class VM {
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;                  // 0x08
    bool InDestructor;                 // 0x09
    bool LoadingAbcFile;               // 0x0a
    StringManager& StringManagerRef;   // 0x10
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;              // 0xa8
};

namespace Instances { namespace fl_vec {
class __multiple_inheritance Vector_String;
} }

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// The method table entry the thunk calls (Vector.<String> method 17).
extern void (Instances::fl_vec::Vector_String::* const Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_17)(ASString& result);

namespace Scaleform { namespace GFx { namespace AS3 {

// Holds the string result of a thunked call and stores it in the AS3 result when no exception was thrown.
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& result) : vm(_vm), Result(result), r(vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& vm;
    Value& Result;
    R r;
};

template <class T, size_t N, class R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R>
void ThunkFunc0<T, N, R>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
    T* _this = (T*)obj.GetObject();
    UnboxArgV0<R> args(vm, result);
    (_this->*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_17)(args.r);
}

// src: PC_PDB_2019 0x1422c2130
template struct ThunkFunc0<Instances::fl_vec::Vector_String, 17, ASString>;

} } }
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_String_17

// @f4 0x1422c21a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_String_15 {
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

namespace Instances { namespace fl_vec {
class Vector_String : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_String::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_15)(ASString& result);

// src: PC_PDB_2019 0x1422c21a0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_String, 15, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_String* obj = static_cast<Instances::fl_vec::Vector_String*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_String_15)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_String_15

// @f4 0x1422c2210  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_double_5 {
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

namespace Instances { namespace fl_vec {
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_5)(ASString& result);

// src: PC_PDB_2019 0x1422c2210
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_5)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_double_5

// @f4 0x1422c2280  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_double_16 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.Scaleform_GFx_AS3_Value_AssignUnsafe_Object(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec {
class Vector_double : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_16)(SPtr<Instances::fl_vec::Vector_double>& result);

// src: PC_PDB_2019 0x1422c2280
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 16, SPtr<Instances::fl_vec::Vector_double> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_double> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_16)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_double_16

// @f4 0x1422c2330  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_double_17 {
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

namespace Instances { namespace fl_vec {
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_17)(double& result);

// src: PC_PDB_2019 0x1422c2330
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 17, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_17)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_double_17

// @f4 0x1422c23a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_double_15 {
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

namespace Instances { namespace fl_vec {
class Vector_double : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_double::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_15)(double& result);

// src: PC_PDB_2019 0x1422c23a0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_double, 15, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_double* obj = static_cast<Instances::fl_vec::Vector_double*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_double_15)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_double_15

// @f4 0x1422c2410  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_int_5 {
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

namespace Instances { namespace fl_vec {
class Vector_int : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_int::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_5)(ASString& result);

// src: PC_PDB_2019 0x1422c2410
template <>
void ThunkFunc0<Instances::fl_vec::Vector_int, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_int* obj = static_cast<Instances::fl_vec::Vector_int*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_5)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_int_5

// @f4 0x1422c2480  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_int_16 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.Scaleform_GFx_AS3_Value_AssignUnsafe_Object(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec {
class Vector_int : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_int::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_16)(SPtr<Instances::fl_vec::Vector_int>& result);

// src: PC_PDB_2019 0x1422c2480
template <>
void ThunkFunc0<Instances::fl_vec::Vector_int, 16, SPtr<Instances::fl_vec::Vector_int> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_int* obj = static_cast<Instances::fl_vec::Vector_int*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_int> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_16)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_int_16

// @f4 0x1422c2530  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_int_17 {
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

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_17;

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

// src: PC_PDB_2019 0x1422c2530
void Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_int_17(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_17.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_17.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_int_17

// @f4 0x1422c25a0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_int_15 {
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

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_15;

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

// src: PC_PDB_2019 0x1422c25a0
void Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_int_15(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_15.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_int_15.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_int_15

// @f4 0x1422c2610  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_object_5 {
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

namespace Instances { namespace fl_vec {
class Vector_object : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_object::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_5)(ASString& result);

// src: PC_PDB_2019 0x1422c2610
template <>
void ThunkFunc0<Instances::fl_vec::Vector_object, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_object* obj = static_cast<Instances::fl_vec::Vector_object*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_5)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_object_5

// @f4 0x1422c2680  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_object_16 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.Scaleform_GFx_AS3_Value_AssignUnsafe_Object(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec {
class Vector_object : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_object::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_16)(SPtr<Instances::fl_vec::Vector_object>& result);

// src: PC_PDB_2019 0x1422c2680
template <>
void ThunkFunc0<Instances::fl_vec::Vector_object, 16, SPtr<Instances::fl_vec::Vector_object> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_object* obj = static_cast<Instances::fl_vec::Vector_object*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_object> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_object_16)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_object_16

// @f4 0x1422c2770  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_uint_5 {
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

namespace Instances { namespace fl_vec {
class Vector_uint : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_5)(ASString& result);

// src: PC_PDB_2019 0x1422c2770
template <>
void ThunkFunc0<Instances::fl_vec::Vector_uint, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_uint* obj = static_cast<Instances::fl_vec::Vector_uint*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_5)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_uint_5

// @f4 0x1422c27e0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_uint_16 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.Scaleform_GFx_AS3_Value_AssignUnsafe_Object(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_vec {
class Vector_uint : public AS3::Instances::fl::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_16)(SPtr<Instances::fl_vec::Vector_uint>& result);

// src: PC_PDB_2019 0x1422c27e0
template <>
void ThunkFunc0<Instances::fl_vec::Vector_uint, 16, SPtr<Instances::fl_vec::Vector_uint> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_uint* obj = static_cast<Instances::fl_vec::Vector_uint*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_vec::Vector_uint> args(vm, result);
    (obj->*Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_16)(args.r);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_uint_16

// @f4 0x1422c2890  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_uint_17 {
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

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_17;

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

// src: PC_PDB_2019 0x1422c2890
void Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_uint_17(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_17.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_17.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_uint_17

// @f4 0x1422c2900  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_uint_15 {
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

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_15;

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

// src: PC_PDB_2019 0x1422c2900
void Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_uint_15(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result
) {
    UnboxResult args(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_15.adj;
    Scaleform_GFx_AS3_ThunkFunc0_Method_Vector_uint_15.fn(self, args.val);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Vector_uint_15

// @f4 0x1422c2970  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_String_6 {
struct ASStringNode;
struct ASString;
struct Value;

extern "C" {
ASStringNode* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* mgr, const char* s, size_t len, uint32_t flags);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct CheckResult { bool ok; };
CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* self, CheckResult* out, ASString& res);
void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(Value* self, const ASString& s);
extern uint8_t str_empty_14;
}

struct ASStringManager {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode {
    uint8_t unk00[0x08];
    ASStringManager* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString {
    ASStringNode* pNode;

    ASString(ASStringNode* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder {
    uint8_t unk00[0x208];
    ASStringManager* mgr;
};

struct LocalVM {
    uint8_t unk00[0x10];
    StringManagerHolder* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager* GetStringManager() const { return holder->mgr; }
};

struct MemberFnPtr {
    void (*fn)(void*, ASString&, const ASString&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_6;

struct UnboxArgV0 {
    LocalVM* vm;
    Value* result;
    ASString arg;

    UnboxArgV0(LocalVM& v, Value& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0() {
        if (!vm->ExceptionThrown) {
            Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(result, arg);
        }
    }
};

struct UnboxArgV1 : public UnboxArgV0 {
    ASString v1;

    UnboxArgV1(LocalVM& vm, Value& r, uint32_t argc, const Value* argv, const ASString& def)
        : UnboxArgV0(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode* nn = reinterpret_cast<ASStringNode*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult cr;
                Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef {
    ASStringNode* pNode;

    explicit ASStringDef(ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    ~ASStringDef() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c2970
void Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_String_6(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result,
    uint32_t argc,
    const Value* argv
) {
    void* obj = ti.obj;
    ASStringManager* sm = vm.GetStringManager();
    ASStringDef defStr(Scaleform_GFx_ASStringManager_CreateConstStringNode(sm, reinterpret_cast<const char*>(&str_empty_14), 1, 0));
    UnboxArgV1 args(vm, result, argc, argv, *reinterpret_cast<const ASString*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_6.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_6.fn(self, args.arg, args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_String_6

// @f4 0x1422c2ad0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_String_19 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), ValLo(other.ValLo), ValHi(other.ValHi) {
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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_19;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV1 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c2ad0
void Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_String_19(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_19.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_String_19.fn(self, args.arg, *args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_String_19

// @f4 0x1422c2cb0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_double_6 {
struct ASStringNode;
struct ASString;
struct Value;

extern "C" {
ASStringNode* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* mgr, const char* s, size_t len, uint32_t flags);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct CheckResult { bool ok; };
CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* self, CheckResult* out, ASString& res);
void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(Value* self, const ASString& s);
extern uint8_t str_empty_14;
}

struct ASStringManager {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode {
    uint8_t unk00[0x08];
    ASStringManager* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString {
    ASStringNode* pNode;

    ASString(ASStringNode* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder {
    uint8_t unk00[0x208];
    ASStringManager* mgr;
};

struct LocalVM {
    uint8_t unk00[0x10];
    StringManagerHolder* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager* GetStringManager() const { return holder->mgr; }
};

struct MemberFnPtr {
    void (*fn)(void*, ASString&, const ASString&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_6;

struct UnboxArgV0 {
    LocalVM* vm;
    Value* result;
    ASString arg;

    UnboxArgV0(LocalVM& v, Value& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0() {
        if (!vm->ExceptionThrown) {
            Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(result, arg);
        }
    }
};

struct UnboxArgV1 : public UnboxArgV0 {
    ASString v1;

    UnboxArgV1(LocalVM& vm, Value& r, uint32_t argc, const Value* argv, const ASString& def)
        : UnboxArgV0(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode* nn = reinterpret_cast<ASStringNode*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult cr;
                Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef {
    ASStringNode* pNode;

    explicit ASStringDef(ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    ~ASStringDef() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c2cb0
void Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_double_6(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result,
    uint32_t argc,
    const Value* argv
) {
    void* obj = ti.obj;
    ASStringManager* sm = vm.GetStringManager();
    ASStringDef defStr(Scaleform_GFx_ASStringManager_CreateConstStringNode(sm, reinterpret_cast<const char*>(&str_empty_14), 1, 0));
    UnboxArgV1 args(vm, result, argc, argv, *reinterpret_cast<const ASString*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_6.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_6.fn(self, args.arg, args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_double_6

// @f4 0x1422c2e10  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_double_19 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), ValLo(other.ValLo), ValHi(other.ValHi) {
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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_19;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV1 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c2e10
void Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_double_19(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_19.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_double_19.fn(self, args.arg, *args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_double_19

// @f4 0x1422c2ff0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_int_6 {
struct ASStringNode;
struct ASString;
struct Value;

extern "C" {
ASStringNode* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* mgr, const char* s, size_t len, uint32_t flags);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct CheckResult { bool ok; };
CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* self, CheckResult* out, ASString& res);
void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(Value* self, const ASString& s);
extern uint8_t str_empty_14;
}

struct ASStringManager {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode {
    uint8_t unk00[0x08];
    ASStringManager* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString {
    ASStringNode* pNode;

    ASString(ASStringNode* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder {
    uint8_t unk00[0x208];
    ASStringManager* mgr;
};

struct LocalVM {
    uint8_t unk00[0x10];
    StringManagerHolder* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager* GetStringManager() const { return holder->mgr; }
};

struct MemberFnPtr {
    void (*fn)(void*, ASString&, const ASString&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_6;

struct UnboxArgV0 {
    LocalVM* vm;
    Value* result;
    ASString arg;

    UnboxArgV0(LocalVM& v, Value& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0() {
        if (!vm->ExceptionThrown) {
            Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(result, arg);
        }
    }
};

struct UnboxArgV1 : public UnboxArgV0 {
    ASString v1;

    UnboxArgV1(LocalVM& vm, Value& r, uint32_t argc, const Value* argv, const ASString& def)
        : UnboxArgV0(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode* nn = reinterpret_cast<ASStringNode*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult cr;
                Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef {
    ASStringNode* pNode;

    explicit ASStringDef(ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    ~ASStringDef() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c2ff0
void Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_int_6(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result,
    uint32_t argc,
    const Value* argv
) {
    void* obj = ti.obj;
    ASStringManager* sm = vm.GetStringManager();
    ASStringDef defStr(Scaleform_GFx_ASStringManager_CreateConstStringNode(sm, reinterpret_cast<const char*>(&str_empty_14), 1, 0));
    UnboxArgV1 args(vm, result, argc, argv, *reinterpret_cast<const ASString*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_6.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_6.fn(self, args.arg, args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_int_6

// @f4 0x1422c3150  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_int_19 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), ValLo(other.ValLo), ValHi(other.ValHi) {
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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_19;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV1 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c3150
void Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_int_19(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_19.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_int_19.fn(self, args.arg, *args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_int_19

// @f4 0x1422c3330  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_object_6 {
struct ASStringNode;
struct ASString;
struct Value;

extern "C" {
ASStringNode* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* mgr, const char* s, size_t len, uint32_t flags);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct CheckResult { bool ok; };
CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* self, CheckResult* out, ASString& res);
void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(Value* self, const ASString& s);
extern uint8_t str_empty_14;
}

struct ASStringManager {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode {
    uint8_t unk00[0x08];
    ASStringManager* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString {
    ASStringNode* pNode;

    ASString(ASStringNode* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder {
    uint8_t unk00[0x208];
    ASStringManager* mgr;
};

struct LocalVM {
    uint8_t unk00[0x10];
    StringManagerHolder* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager* GetStringManager() const { return holder->mgr; }
};

struct MemberFnPtr {
    void (*fn)(void*, ASString&, const ASString&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_6;

struct UnboxArgV0 {
    LocalVM* vm;
    Value* result;
    ASString arg;

    UnboxArgV0(LocalVM& v, Value& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0() {
        if (!vm->ExceptionThrown) {
            Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(result, arg);
        }
    }
};

struct UnboxArgV1 : public UnboxArgV0 {
    ASString v1;

    UnboxArgV1(LocalVM& vm, Value& r, uint32_t argc, const Value* argv, const ASString& def)
        : UnboxArgV0(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode* nn = reinterpret_cast<ASStringNode*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult cr;
                Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef {
    ASStringNode* pNode;

    explicit ASStringDef(ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    ~ASStringDef() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c3330
void Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_object_6(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result,
    uint32_t argc,
    const Value* argv
) {
    void* obj = ti.obj;
    ASStringManager* sm = vm.GetStringManager();
    ASStringDef defStr(Scaleform_GFx_ASStringManager_CreateConstStringNode(sm, reinterpret_cast<const char*>(&str_empty_14), 1, 0));
    UnboxArgV1 args(vm, result, argc, argv, *reinterpret_cast<const ASString*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_6.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_6.fn(self, args.arg, args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_object_6

// @f4 0x1422c3490  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_object_19 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), ValLo(other.ValLo), ValHi(other.ValHi) {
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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_19;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV1 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c3490
void Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_object_19(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_19.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_object_19.fn(self, args.arg, *args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_object_19

// @f4 0x1422c3670  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_uint_6 {
struct ASStringNode;
struct ASString;
struct Value;

extern "C" {
ASStringNode* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* mgr, const char* s, size_t len, uint32_t flags);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct CheckResult { bool ok; };
CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* self, CheckResult* out, ASString& res);
void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(Value* self, const ASString& s);
extern uint8_t str_empty_14;
}

struct ASStringManager {
    uint8_t unk00[0x40];
    uint8_t emptyNode[0x28];
    uint8_t nullNode[0x28];
};

struct ASStringNode {
    uint8_t unk00[0x08];
    ASStringManager* pManager;
    uint8_t unk10[0x08];
    uint32_t RefCount;

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(this);
        }
    }
};

struct ASString {
    ASStringNode* pNode;

    ASString(ASStringNode* n) : pNode(n) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct Value {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
    }
};

struct StringManagerHolder {
    uint8_t unk00[0x208];
    ASStringManager* mgr;
};

struct LocalVM {
    uint8_t unk00[0x10];
    StringManagerHolder* holder;
    uint8_t unk18[0x90];
    bool ExceptionThrown;

    ASStringManager* GetStringManager() const { return holder->mgr; }
};

struct MemberFnPtr {
    void (*fn)(void*, ASString&, const ASString&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_6;

struct UnboxArgV0 {
    LocalVM* vm;
    Value* result;
    ASString arg;

    UnboxArgV0(LocalVM& v, Value& r)
        : vm(&v), result(&r), arg(reinterpret_cast<ASStringNode*>(vm->holder->mgr->emptyNode)) {}
    ~UnboxArgV0() {
        if (!vm->ExceptionThrown) {
            Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(result, arg);
        }
    }
};

struct UnboxArgV1 : public UnboxArgV0 {
    ASString v1;

    UnboxArgV1(LocalVM& vm, Value& r, uint32_t argc, const Value* argv, const ASString& def)
        : UnboxArgV0(vm, r), v1(def) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                ASStringNode* nn = reinterpret_cast<ASStringNode*>(v1.pNode->pManager->nullNode);
                v1.AssignNode(nn);
            } else {
                CheckResult cr;
                Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv[0], &cr, v1);
            }
        }
    }
};

struct ASStringDef {
    ASStringNode* pNode;

    explicit ASStringDef(ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            Scaleform_GFx_ASStringNode_ReleaseNode(pNode);
        }
    }
    ~ASStringDef() {
        pNode->Release();
    }
};

// src: PC_PDB_2019 0x1422c3670
void Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_uint_6(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Value& result,
    uint32_t argc,
    const Value* argv
) {
    void* obj = ti.obj;
    ASStringManager* sm = vm.GetStringManager();
    ASStringDef defStr(Scaleform_GFx_ASStringManager_CreateConstStringNode(sm, reinterpret_cast<const char*>(&str_empty_14), 1, 0));
    UnboxArgV1 args(vm, result, argc, argv, *reinterpret_cast<const ASString*>(&defStr));
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_6.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_6.fn(self, args.arg, args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_uint_6

// @f4 0x1422c37d0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_uint_19 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), ValLo(other.ValLo), ValHi(other.ValHi) {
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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_19;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}

static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV1 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422c37d0
void Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_uint_19(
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
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_19.adj;
        Scaleform_GFx_AS3_ThunkFunc1_Method_Vector_uint_19.fn(self, args.arg, *args.v1);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Vector_uint_19

// @f4 0x1422c39b0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_7 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct LocalVU {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    LocalVU() {}
    explicit LocalVU(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = LocalVU(v);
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
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_7;

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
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
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c39b0
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_7(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_7.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_7.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_7

// @f4 0x1422c3e10  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_9 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

struct LocalVU {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_9;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c3e10
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_9(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_9.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_9.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_9

// @f4 0x1422c4120  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_21 {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct Value;
struct ASString;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* val, CheckResult* cr, int32_t& out);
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

struct LocalVU {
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
    __forceinline LocalVU(int32_t v) : vint(v) {}
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    LocalVU value;
    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = LocalVU(v);
    }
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
struct Vector_String : BaseA, BaseB {};

typedef void (Vector_String::*MethodPtr)(int32_t&, const ASString&, int32_t);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_21;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    int32_t r;

    __forceinline UnboxBase(LocalVM& v, Value& res)
        : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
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
    int32_t a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const ASString& d1, int32_t d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x1422c4120
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Vector_String* obj = (Vector_String*)_this.value.vptr.p1;
    ASString def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2 args(vm, result, argc, argv, def1, 0);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_21)(args.r, args.a1, args.a2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_21

// @f4 0x1422c42c0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_22 {
struct ASStringNode;
extern void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct Value;
struct ASString;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* val, CheckResult* cr, int32_t& out);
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

struct LocalVU {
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
    __forceinline LocalVU(int32_t v) : vint(v) {}
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    LocalVU value;
    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = LocalVU(v);
    }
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
struct Vector_String : BaseA, BaseB {};

typedef void (Vector_String::*MethodPtr)(int32_t&, const ASString&, int32_t);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_22;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    int32_t r;

    __forceinline UnboxBase(LocalVM& v, Value& res)
        : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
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
    int32_t a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const ASString& d1, int32_t d2)
        : UnboxArgV1(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr; Scaleform_GFx_AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x1422c42c0
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Vector_String* obj = (Vector_String*)_this.value.vptr.p1;
    ASString def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2 args(vm, result, argc, argv, def1, 0x7FFFFFFF);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_22)(args.r, args.a1, args.a2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_22

// @f4 0x1422c4460  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_11 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct LocalVU {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    LocalVU() {}
    explicit LocalVU(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = LocalVU(v);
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
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_11;

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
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
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c4460
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_11(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_11.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_11.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_11

// @f4 0x1422c46f0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_14 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

struct LocalVU {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_14;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c46f0
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_14(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_14.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_String_14.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_String_14

// @f4 0x1422c49a0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_7 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct LocalVU {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    LocalVU() {}
    explicit LocalVU(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = LocalVU(v);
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
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_7;

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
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
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c49a0
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_7(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_7.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_7.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_7

// @f4 0x1422c4bf0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_8 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;
class Value;

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* val);

class Value {
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

public:
    enum KindType {
        kNotANumber = 0
    };

    unsigned long Flags;
    uint64_t Bonus;
    struct VU {
        void* pInstance;
        uint64_t v[1];
    } value;

    Value() : Flags(0), Bonus(0) {}

    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & 0x1f);
    }

    bool IsWeakRef() const
    {
        return (Flags >> 9) & 1;
    }

    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    ~Value()
    {
        Release();
    }

    void Release()
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

    void AddRef() const
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    static const Value& GetUndefined();
    static const Value& GetNull();
};

class VM {
public:
    char pad_00[0xa8];
    bool HandleException;
};

template <typename A0, typename A1>
struct DefArgs2 {
    DefArgs2(const Value& a0, const Value& a1) : a0(a0), a1(a1) {}
    Value a0;
    Value a1;
};

namespace Instances {
namespace fl_vec {
    class Base1 { char b1[8]; };
    class Base2 { char b2[8]; };
    class Vector_double : public Base1, public Base2 {
    public:
        void Method(Value&, const Value&, const Value&);
    };
}
}

namespace Impl {
    template <typename T, int N, int ArgN, typename ArgType>
    Value GetMethodDefArg(void*);

    template <>
    inline Value GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 0, const Value&>(void*)
    {
        return Value::GetUndefined();
    }

    template <>
    inline Value GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 1, const Value&>(void*)
    {
        return Value::GetNull();
    }
}

typedef void (Instances::fl_vec::Vector_double::*MethodPtr)(Value&, const Value&, const Value&);
extern "C" {
    extern MethodPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_8;
}

template <typename T, int N, typename R, typename A1, typename A2>
struct ThunkFunc2 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1422c4bf0
template <>
void ThunkFunc2<
    Instances::fl_vec::Vector_double,
    8,
    const Value,
    const Value&,
    const Value&
>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv
)
{
    Instances::fl_vec::Vector_double* pThis = (Instances::fl_vec::Vector_double*)obj.value.pInstance;

    DefArgs2<const Value&, const Value&> def_ags(
        Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 0, const Value&>(0),
        Impl::GetMethodDefArg<Instances::fl_vec::Vector_double, 8, 1, const Value&>(0)
    );

    const Value* a0 = (argc != 0) ? argv : &def_ags.a0;
    const Value* a1 = (argc > 1) ? argv + 1 : &def_ags.a1;

    if (!vm.HandleException)
    {
        (pThis->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_8)(result, *a0, *a1);
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_8

// @f4 0x1422c4e00  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_9 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

struct LocalVU {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_9;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c4e00
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_9(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_9.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_9.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_9

// @f4 0x1422c5110  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_21 {
// src: PC_PDB_2019 0x1422c5110
// Scaleform AS3 thunk for Vector_double method 21 (Number and int arguments, returns a int): unboxes the arguments (defaults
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
namespace fl_vec
{
class __multiple_inheritance Vector_double;
}
}

typedef void (Instances::fl_vec::Vector_double::*Vector_doubleMethod)(long& result, double a0, long a1);
extern Vector_doubleMethod Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_21;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc2<Instances::fl_vec::Vector_double, 21, long, double, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_vec::Vector_double* self = reinterpret_cast<Instances::fl_vec::Vector_double*>(obj.GetObject());
    UnboxArgV2<long, double, long> args(
        vm, result, argc, argv,
        DefArgs2<double, long>(NumberUtil::POSITIVE_INFINITY(), 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_21)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_21

// @f4 0x1422c5220  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_22 {
extern double Scaleform_GFx_NumberUtil_NaN();

struct Value;
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Number(const Value* val, CheckResult* outRes, double& out);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* val, CheckResult* outRes, int32_t& out);

struct LocalVU {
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
    __forceinline LocalVU(int32_t v) : vint(v) {}
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    LocalVU value;

    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = LocalVU(v);
    }
};

struct LocalVM {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Vector_double : BaseA, BaseB {};

typedef void (Vector_double::*MethodPtr)(int32_t&, double, int32_t);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_22;

struct UnboxBase {
    LocalVM* vm;
    Value* result;
    int32_t r;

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

    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double def1)
        : UnboxBase(v, res), a1(def1) {
        if (argc > 0) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Number(&argv[0], &cr, a1);
        }
    }
};

struct UnboxArgV2 : UnboxArgV1 {
    int32_t a2;

    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, double def1, int32_t def2)
        : UnboxArgV1(v, res, argc, argv, def1), a2(def2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};


struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};

// src: PC_PDB_2019 0x1422c5220
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Vector_double* obj = (Vector_double*)_this.value.vptr.p1;
    UnboxArgV2 args(vm, result, argc, argv, Scaleform_GFx_NumberUtil_NaN(), 0x7FFFFFFF);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_22)(args.r, args.a1, args.a2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_22

// @f4 0x1422c5340  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_11 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct LocalVU {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    LocalVU() {}
    explicit LocalVU(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = LocalVU(v);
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
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_11;

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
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
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c5340
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_11(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_11.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_11.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_11

// @f4 0x1422c55d0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_14 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

struct LocalVU {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_14;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c55d0
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_14(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_14.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_double_14.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_double_14

// @f4 0x1422c5880  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_7 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct LocalVU {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    LocalVU() {}
    explicit LocalVU(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = LocalVU(v);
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
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_7;

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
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
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c5880
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_7(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_7.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_7.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_7

// @f4 0x1422c5ce0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_9 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

struct LocalVU {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_9;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c5ce0
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_9(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_9.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_9.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_9

// @f4 0x1422c5ff0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_21 {
// src: PC_PDB_2019 0x1422c5ff0
// Scaleform AS3 thunk for Vector_int method 21 (int and int arguments, returns a int): unboxes the arguments (defaults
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
namespace fl_vec
{
class __multiple_inheritance Vector_int;
}
}

typedef void (Instances::fl_vec::Vector_int::*Vector_intMethod)(long& result, long a0, long a1);
extern Vector_intMethod Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_21;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc2<Instances::fl_vec::Vector_int, 21, long, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_vec::Vector_int* self = reinterpret_cast<Instances::fl_vec::Vector_int*>(obj.GetObject());
    UnboxArgV2<long, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_21)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_21

// @f4 0x1422c60f0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_22 {

struct LocalVU {
    union {
        int32_t vInt;
        uint32_t vUInt;
        uint64_t raw0;
    };
    uint64_t raw1;
    explicit LocalVU(int32_t v) : vInt(v) {}
};

struct Value {
    uint32_t flags;
    uint32_t pad04;
    void* bonus;
    LocalVU value;

    void SetSInt32(int32_t v) {
        flags = (flags & 0xffffffe2u) | 2u;
        LocalVU vu(v);
        value = vu;
    }
};

struct LocalVM { uint8_t pad00[0xa8]; bool exception; };
struct BaseA { void* a; };
struct BaseB { void* b; };
struct Obj : BaseA, BaseB {};

typedef void (Obj::*Method)(int32_t&, int32_t, int32_t);
extern "C" Method Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_22;
extern "C" CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* self, CheckResult* outRet, int32_t* outVal);

struct CallState {
    LocalVM& vm;
    Value& result;
    int32_t resVal;
    uint32_t pad14;
    int32_t a1;
    uint32_t pad1c;
    int32_t a2;
    CallState(LocalVM& v, Value& r) : vm(v), result(r), resVal(0), a1(0) {}
    ~CallState() {
        if (!vm.exception) {
            result.SetSInt32(resVal);
        }
    }
};

// Dispatches a 2-argument Scaleform AS3 method returning a 32-bit integer.
// src: PC_PDB_2019 0x1422c60f0
void Func(
    const void* ti,
    LocalVM& vm,
    const Value& selfVal,
    Value& result,
    uint32_t argc,
    const Value* argv)
{
    (void)ti;
    Obj* obj = reinterpret_cast<Obj*>(selfVal.value.raw0);
    CallState args(vm, result);
    if (argc > 0) {
        CheckResult cr;
        Scaleform_GFx_AS3_Value_Convert2Int32(&argv[0], &cr, &args.a1);
    }
    args.a2 = 0x7fffffff;
    if (!vm.exception) {
        if (argc > 1) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Int32(&argv[1], &cr, &args.a2);
        }
        if (!vm.exception) {
            (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_22)(args.resVal, args.a1, args.a2);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_22

// @f4 0x1422c61f0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_11 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct LocalVU {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    LocalVU() {}
    explicit LocalVU(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = LocalVU(v);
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
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_11;

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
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
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c61f0
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_11(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_11.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_11.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_11

// @f4 0x1422c6480  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_14 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

struct LocalVU {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_14;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c6480
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_14(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_14.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_int_14.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_int_14

// @f4 0x1422c6730  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_7 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct LocalVU {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    LocalVU() {}
    explicit LocalVU(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = LocalVU(v);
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
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_7;

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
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
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c6730
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_7(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_7.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_7.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_7

// @f4 0x1422c6b90  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_9 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

struct LocalVU {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_9;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c6b90
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_9(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_9.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_9.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_9

// @f4 0x1422c6ea0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_21 {
struct Value;

extern const Value& Scaleform_GFx_AS3_Value_GetUndefined();
extern void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* v);
extern void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* v);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* v);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* val, CheckResult* cr, int32_t& out);

struct VU {
    union {
        int32_t vint;
        struct { void* p1; void* p2; } vptr;
    };
    __forceinline VU() {}
    __forceinline VU(int32_t v) : vint(v) {}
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
    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = VU(v);
    }
};

struct DefArgs {
    Value d1;
    int32_t d2;
    __forceinline DefArgs(const Value& a, int32_t b) : d1(a), d2(b) {}
};

struct LocalVM { uint8_t unk00[0xA8]; bool handleException; };
struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Vector_object : BaseA, BaseB {};
typedef void (Vector_object::*MethodPtr)(int32_t&, const Value&, int32_t);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_21;

struct UnboxBase {
    LocalVM* vm; Value* result; int32_t r;
    __forceinline UnboxBase(LocalVM& v, Value& res) : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase() {
        if (!vm->handleException) { result->AssignUnsafe(r); }
    }
};
struct UnboxArgV1 : UnboxBase {
    const Value* a1;
    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const Value& d1)
        : UnboxBase(v, res), a1(argc > 0 ? &argv[0] : &d1) {}
};
struct UnboxArgV2 : UnboxArgV1 {
    int32_t a2;
    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxArgV1(v, res, argc, argv, defs.d1), a2(defs.d2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};
struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};
// src: PC_PDB_2019 0x1422c6ea0
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Vector_object* obj = (Vector_object*)_this.value.vptr.p1;
    DefArgs def_ags(Value(Scaleform_GFx_AS3_Value_GetUndefined()), 0);
    UnboxArgV2 args(vm, result, argc, argv, def_ags);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_21)(args.r, *args.a1, args.a2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_21

// @f4 0x1422c7070  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_22 {
struct Value;

extern const Value& Scaleform_GFx_AS3_Value_GetUndefined();
extern void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* v);
extern void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* v);
extern void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* v);
extern void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v);
extern CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* val, CheckResult* cr, int32_t& out);

struct VU {
    union {
        int32_t vint;
        struct { void* p1; void* p2; } vptr;
    };
    __forceinline VU() {}
    __forceinline VU(int32_t v) : vint(v) {}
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
    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = VU(v);
    }
};

struct DefArgs {
    Value d1;
    int32_t d2;
    __forceinline DefArgs(const Value& a, int32_t b) : d1(a), d2(b) {}
};

struct LocalVM { uint8_t unk00[0xA8]; bool handleException; };
struct BaseA { uint64_t a; };
struct BaseB { uint64_t b; };
struct Vector_object : BaseA, BaseB {};
typedef void (Vector_object::*MethodPtr)(int32_t&, const Value&, int32_t);
extern MethodPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_22;

struct UnboxBase {
    LocalVM* vm; Value* result; int32_t r;
    __forceinline UnboxBase(LocalVM& v, Value& res) : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase() {
        if (!vm->handleException) { result->AssignUnsafe(r); }
    }
};
struct UnboxArgV1 : UnboxBase {
    const Value* a1;
    __forceinline UnboxArgV1(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const Value& d1)
        : UnboxBase(v, res), a1(argc > 0 ? &argv[0] : &d1) {}
};
struct UnboxArgV2 : UnboxArgV1 {
    int32_t a2;
    __forceinline UnboxArgV2(LocalVM& v, Value& res, uint32_t argc, const Value* argv, const DefArgs& defs)
        : UnboxArgV1(v, res, argc, argv, defs.d1), a2(defs.d2) {
        if (!v.handleException && argc > 1) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Int32(&argv[1], &cr, a2);
        }
    }
};
struct ThunkInfo {
    static void Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv);
};
// src: PC_PDB_2019 0x1422c7070
void ThunkInfo::Func(const ThunkInfo& ti, LocalVM& vm, const Value& _this, Value& result, uint32_t argc, const Value* argv) {
    Vector_object* obj = (Vector_object*)_this.value.vptr.p1;
    DefArgs def_ags(Value(Scaleform_GFx_AS3_Value_GetUndefined()), 0x7FFFFFFF);
    UnboxArgV2 args(vm, result, argc, argv, def_ags);
    if (!vm.handleException) {
        (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_22)(args.r, *args.a1, args.a2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_22

// @f4 0x1422c7240  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_11 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct LocalVU {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    LocalVU() {}
    explicit LocalVU(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = LocalVU(v);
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
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_11;

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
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
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c7240
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_11(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_11.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_11.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_11

// @f4 0x1422c74d0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_14 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

struct LocalVU {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_14;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c74d0
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_14(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_14.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_object_14.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_object_14

// @f4 0x1422c7780  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_7 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct LocalVU {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    LocalVU() {}
    explicit LocalVU(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = LocalVU(v);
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
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_7;

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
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
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c7780
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_7(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_7.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_7.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_7

// @f4 0x1422c7be0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_9 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

struct LocalVU {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_9;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c7be0
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_9(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_9.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_9.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_9

// @f4 0x1422c7ef0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_21 {
// src: PC_PDB_2019 0x1422c7ef0
// Scaleform AS3 thunk for Vector_uint method 21 (uint and int arguments, returns a int): unboxes the arguments (defaults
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
namespace fl_vec
{
class __multiple_inheritance Vector_uint;
}
}

typedef void (Instances::fl_vec::Vector_uint::*Vector_uintMethod)(long& result, unsigned long a0, long a1);
extern Vector_uintMethod Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_21;   // the thunk's method pointer (code, this adjustment)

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
    CheckResult Convert2UInt32(unsigned long& result) const;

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
void ThunkFunc2<Instances::fl_vec::Vector_uint, 21, long, unsigned long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_vec::Vector_uint* self = reinterpret_cast<Instances::fl_vec::Vector_uint*>(obj.GetObject());
    UnboxArgV2<long, unsigned long, long> args(
        vm, result, argc, argv,
        DefArgs2<unsigned long, long>(0, 0));
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_21)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_21

// @f4 0x1422c7ff0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_22 {

struct LocalVU {
    union {
        int32_t vInt;
        uint32_t vUInt;
        uint64_t raw0;
    };
    uint64_t raw1;
    explicit LocalVU(int32_t v) : vInt(v) {}
};

struct Value {
    uint32_t flags;
    uint32_t pad04;
    void* bonus;
    LocalVU value;

    void SetSInt32(int32_t v) {
        flags = (flags & 0xffffffe2u) | 2u;
        LocalVU vu(v);
        value = vu;
    }
};

struct LocalVM { uint8_t pad00[0xa8]; bool exception; };
struct BaseA { void* a; };
struct BaseB { void* b; };
struct Obj : BaseA, BaseB {};

typedef void (Obj::*Method)(int32_t&, uint32_t, int32_t);
extern "C" Method Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_22;
extern "C" CheckResult* Scaleform_GFx_AS3_Value_Convert2Int32(const Value* self, CheckResult* outRet, int32_t* outVal);
extern "C" CheckResult* Scaleform_GFx_AS3_Value_Convert2UInt32(const Value* self, CheckResult* outRet, uint32_t* outVal);

struct CallState {
    LocalVM& vm;
    Value& result;
    int32_t resVal;
    uint32_t pad14;
    uint32_t a1;
    uint32_t pad1c;
    int32_t a2;
    CallState(LocalVM& v, Value& r) : vm(v), result(r), resVal(0), a1(0) {}
    ~CallState() {
        if (!vm.exception) {
            result.SetSInt32(resVal);
        }
    }
};

// Dispatches a 2-argument Scaleform AS3 method returning a 32-bit integer.
// src: PC_PDB_2019 0x1422c7ff0
void Func(
    const void* ti,
    LocalVM& vm,
    const Value& selfVal,
    Value& result,
    uint32_t argc,
    const Value* argv)
{
    (void)ti;
    Obj* obj = reinterpret_cast<Obj*>(selfVal.value.raw0);
    CallState args(vm, result);
    if (argc > 0) {
        CheckResult cr;
        Scaleform_GFx_AS3_Value_Convert2UInt32(&argv[0], &cr, &args.a1);
    }
    args.a2 = 0x7fffffff;
    if (!vm.exception) {
        if (argc > 1) {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2Int32(&argv[1], &cr, &args.a2);
        }
        if (!vm.exception) {
            (obj->*Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_22)(args.resVal, args.a1, args.a2);
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_22

// @f4 0x1422c80f0  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_11 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct LocalVU {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    LocalVU() {}
    explicit LocalVU(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = LocalVU(v);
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
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_11;

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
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
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c80f0
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_11(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_11.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_11.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_11

// @f4 0x1422c8380  Scaleform/gfx/as3/as3_marshalling.h:2653
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_14 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

private:
    void ReleaseInternal() const;

public:
    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            ReleaseInternal();
        }
    }
};

template <typename T>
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
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<T*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct Obj : public RefCountBaseGC<328> {};

struct LocalVU {
    uint64_t raw;
    uint64_t hi;
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    LocalVU value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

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
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Scaleform::GFx::AS3::Value* val, Scaleform::GFx::AS3::Obj* obj);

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
    void (*fn)(void*, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj>&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_14;

static inline void AssignSPtr(Scaleform::GFx::AS3::Value* result, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> p) {
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(result, p.pObject);
}

static inline Scaleform::GFx::AS3::Value GetDef1() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0 {
    LocalVM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Obj> arg;

    UnboxArgV0(LocalVM& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r) {}
    ~UnboxArgV0() {
        Scaleform::GFx::AS3::Value* r = result;
        if (!vm->ExceptionThrown) {
            AssignSPtr(r, arg);
        }
    }
};

struct UnboxArgV2 : public UnboxArgV0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2(LocalVM& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1422c8380
void Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_14(
    const void*,
    LocalVM& vm,
    const ThunkInfo& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair def_ags(PassRef(GetDef1()), PassRef(GetDef2()));
    UnboxArgV2 args(vm, result, argc, argv, def_ags.d1, def_ags.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_14.adj;
        Scaleform_GFx_AS3_ThunkFunc2_Method_Vector_uint_14.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Vector_uint_14

// @f4 0x1422c9150  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_string.cpp:342
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_GetProperty {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) { Result = r; }
    __forceinline operator bool() const { return Result; }
};

class Multiname;

class Value {
public:
    uint64_t f00[4];
    void Assign(ASStringNode* n);
    void Assign(const Value& v);
};

class VM {
public:
    enum ErrorID {
        eOutOfRangeError = 0x465
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

struct InstTraits_GP {
    uint64_t f00[0x10];
    VM* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_GP* pTraits;
    uint64_t f30[2];

    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
};

struct VectorObj_GP : public Object {
    uint64_t vbaseVtable;
    bool Fixed;
    VM* pVM;
    ASStringNode** Data;
    size_t Size;

    CheckResult Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_GetProperty(const Multiname& prop_name, Value& value);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorObj_GP::Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_GetProperty(
    const Multiname& prop_name,
    Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < static_cast<unsigned long>(Size)) {
            value.Assign(Data[ind]);
            return CheckResult(true);
        }
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_String_GetProperty

// @f4 0x1422c9210  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_double.cpp:342
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_GetProperty {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) { Result = r; }
    __forceinline operator bool() const { return Result; }
};

class Multiname;

class Value {
public:
    uint64_t f00[4];
    void Assign(ASStringNode* n);
    void Assign(const Value& v);
};

class VM {
public:
    enum ErrorID {
        eOutOfRangeError = 0x465
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

struct InstTraits_GP {
    uint64_t f00[0x10];
    VM* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_GP* pTraits;
    uint64_t f30[2];

    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
};

struct VectorObj_GP : public Object {
    uint64_t vbaseVtable;
    bool Fixed;
    VM* pVM;
    double* Data;
    size_t Size;

    CheckResult Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_GetProperty(const Multiname& prop_name, Value& value);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" void Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_Get(const void* self, unsigned long ind, Scaleform::GFx::AS3::Value& v);

Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorObj_GP::Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_GetProperty(
    const Multiname& prop_name,
    Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < static_cast<unsigned long>(Size)) {
            Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_Get(this, ind, value);
            return CheckResult(true);
        }
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_double_GetProperty

// @f4 0x1422c92d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_int.cpp:342
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_GetProperty {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) { Result = r; }
    __forceinline operator bool() const { return Result; }
};

class Multiname;

class Value {
public:
    uint64_t f00[4];
    void Assign(ASStringNode* n);
    void Assign(const Value& v);
};

class VM {
public:
    enum ErrorID {
        eOutOfRangeError = 0x465
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

struct InstTraits_GP {
    uint64_t f00[0x10];
    VM* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_GP* pTraits;
    uint64_t f30[2];

    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
};

struct VectorObj_GP : public Object {
    uint64_t vbaseVtable;
    bool Fixed;
    VM* pVM;
    long* Data;
    size_t Size;

    CheckResult Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_GetProperty(const Multiname& prop_name, Value& value);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern "C" void Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_Get(const void* self, unsigned long ind, Scaleform::GFx::AS3::Value& v);

Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorObj_GP::Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_GetProperty(
    const Multiname& prop_name,
    Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < static_cast<unsigned long>(Size)) {
            Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_Get(this, ind, value);
            return CheckResult(true);
        }
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_int_GetProperty

// @f4 0x1422c9390  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_object.cpp:359
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetProperty {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class CheckResult {
public:
    bool Result;
    __forceinline CheckResult(bool r) { Result = r; }
    __forceinline operator bool() const { return Result; }
};

class Multiname;

class Value {
public:
    uint64_t f00[4];
    void Assign(ASStringNode* n);
    void Assign(const Value& v);
};

class VM {
public:
    enum ErrorID {
        eOutOfRangeError = 0x465
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
};

CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

struct InstTraits_GP {
    uint64_t f00[0x10];
    VM* pVM;
};

class Object {
public:
    uint64_t f00[4];
    InstTraits_GP* pTraits;
    uint64_t f30[2];

    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);
};

struct VectorObj_GP : public Object {
    uint64_t vbaseVtable;
    bool Fixed;
    VM* pVM;
    Value* Data;
    size_t Size;

    CheckResult Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetProperty(const Multiname& prop_name, Value& value);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorObj_GP::Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetProperty(
    const Multiname& prop_name,
    Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind)) {
        if (ind < static_cast<unsigned long>(Size)) {
            value.Assign(Data[ind]);
            return CheckResult(true);
        }
        VM& vm = *pTraits->pVM;
        vm.ThrowSecurityError(VM::Error(VM::eOutOfRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_object_GetProperty

// @f4 0x1422c9450  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.cpp:342
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_GetProperty {
// src: PC_PDB_2019 0x1422c9450
//
// Reads one element of a Vector.<uint> by property name. A numeric name inside
// the vector reads the element, one outside it throws, anything else is left to
// the ordinary object property lookup.

namespace Scaleform { namespace GFx {

// The shared block behind a string. The number of strings still pointing at it
// sits at +0x18.
class ASStringNode
{
public:
    char*     pText;      // +0x00
    void*     pPool;      // +0x08
    uintptr_t Size;       // +0x10
    int       RefCount;   // +0x18
    int       Length;     // +0x1c
    void*     pExtra;     // +0x20

    void ReleaseNode();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

// A string: one counted reference to a shared node.
class ASString
{
public:
    ASStringNode* pNode;   // +0x00

    ~ASString()
    {
        pNode->Release();
    }
};

}}

namespace Scaleform { namespace GFx { namespace AS3 {

class Value;
class Multiname;

// What a property or conversion reports: nothing but a flag.
class CheckResult
{
public:
    bool Result;   // +0x00

    CheckResult(bool result) : Result(result) {}
    CheckResult(const CheckResult& other) : Result(other.Result) {}
};

class VM;

// The machine an ActionScript program runs on.
class VM
{
public:
    enum ErrorID
    {
        kVectorRangeError = 0x465
    };

    // An error on its way to the handler: the id and the message built from it.
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);

        ErrorID                      Code;      // +0x00
        Scaleform::GFx::ASString     Message;   // +0x08
    };

    void ThrowSecurityError(const Error& error);
};

// The runtime's global object; it is the machine's own base.
class Global : public VM
{
};

// The traits of an object: the global object they belong to sits at +0x80.
class Traits
{
public:
    const void* vfptr;    // +0x00
    void*       unk08;
    void*       unk10;
    void*       unk18;
    void*       unk20;
    void*       unk28;
    void*       unk30;
    void*       unk38;
    void*       unk40;
    void*       unk48;
    void*       unk50;
    void*       unk58;
    void*       unk60;
    void*       unk68;
    void*       unk70;
    void*       unk78;
    Global*     pGlobal;  // +0x80
};

// The base of every ActionScript object: a reference count, its traits, and
// the property operations it supports.
class Object
{
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    VM& GetVM() const
    {
        return *pTraits->pGlobal;
    }

    void*   unk08;         // +0x08
    void*   unk10;
    void*   unk18;
    void*   unk20;
    Traits* pTraits;       // +0x28
};

// The element index a numeric property name stands for.
CheckResult GetVectorInd(const Multiname& prop_name, unsigned long& ind);

namespace Instances {

namespace fl
{
class Object : public Scaleform::GFx::AS3::Object
{
public:
    void* unk30;
    void* unk38;
};
}

namespace fl_vec
{

// The storage of a vector: the elements, how many of them are used, and how
// many fit.
template <class T>
class VectorBase
{
public:
    T* GetData() const
    {
        return pData;
    }

    unsigned GetSize() const
    {
        return Size;
    }

    void*    unk00;
    void*    unk08;
    void*    unk10;
    T*       pData;      // +0x18
    unsigned Size;       // +0x20
    unsigned Capacity;   // +0x24
    void*    unk28;
    void*    unk30;
};

class Vector_uint : public fl::Object
{
public:
    virtual CheckResult GetProperty(const Multiname& prop_name, Value& value);

    void Get(unsigned long ind, Value& value) const;

    VectorBase<unsigned long> V;   // +0x40
};

CheckResult Vector_uint::GetProperty(const Multiname& prop_name, Value& value)
{
    unsigned long ind;
    if (GetVectorInd(prop_name, ind).Result)
    {
        if (ind < V.GetSize())
        {
            Get(ind, value);
            return CheckResult(true);
        }

        VM& vm = GetVM();
        vm.ThrowSecurityError(VM::Error(VM::kVectorRangeError, vm));
        return CheckResult(false);
    }
    return Object::GetProperty(prop_name, value);
}

}

}

} } }
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_GetProperty

// @f4 0x1422ca180  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:947
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Insert {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    uint64_t Bonus;
    uint64_t V1;
    uint64_t V2;

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), V1(other.V1), V2(other.V2)
    {
        other.AddRef();
    }

    ~Value()
    {
        Release();
    }

private:
    void AddRef() const {
        int f = static_cast<int>(Flags);
        if ((f & 0x1f) > 9) {
            if (static_cast<uint8_t>(static_cast<uint32_t>(f) >> 9) & 1) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

    void Release() {
        int f = static_cast<int>(Flags);
        if ((f & 0x1f) > 9) {
            if (static_cast<uint8_t>(static_cast<uint32_t>(f) >> 9) & 1) {
                ReleaseWeakRef();
            } else {
                ReleaseInternal();
            }
        }
    }

    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();
    void ReleaseInternal();
};

class ArrayBase {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

} // namespace AS3
} // namespace GFx

struct ArrayDefaultPolicy {};

template <class T, int SID>
struct AllocatorDH {};

template <class T, class Alloc, class SizePolicy>
struct ArrayDataDH {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

template <class ArrayData>
class ArrayBase {
public:
    ArrayData Data;
    void InsertAt(unsigned __int64 index, const GFx::AS3::Value& val);
};

template <class T, int SID, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> > {
};

namespace GFx {
namespace AS3 {

template <class T>
class VectorBase : public ArrayBase {
protected:
    Scaleform::ArrayDH<T, 2, Scaleform::ArrayDefaultPolicy> ValueA;

    void Insert(unsigned __int64 pos, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1422ca180
template <>
void VectorBase<Value>::Insert(unsigned __int64 pos, unsigned int argc, const Value* argv)
{
    for (unsigned __int64 i = 0; i < argc; ++i) {
        ValueA.InsertAt(pos + i, Value(argv[i]));
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Insert

// @f4 0x1422cbf40  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:606
namespace ns_Scaleform_GFx_AS3_VectorBase_double_PushBack_uint {
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(void* v);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* v);
extern "C" void Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Display_All(void* arr, const void* heap, size_t newCap);

namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint64_t f00[3];
    uint32_t RefCount;
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
    __forceinline ~ASString()
    {
        ASStringNode* p = pNode;
        if (--p->RefCount == 0) {
            p->ReleaseNode();
        }
    }
};

namespace AS3 {

class Value {
public:
    struct FlagBits {
        uint32_t Kind : 5;
        uint32_t Unused : 4;
        uint32_t WeakRef : 1;
    };
    union {
        uint32_t Flags;
        FlagBits Bits;
    };
    uint32_t Pad04;
    void* Bonus;
    union {
        long i32;
        unsigned long u32;
        double f64;
        void* ptr;
    } value;
    uint64_t Extra;

    __forceinline Value() : Flags(0), Bonus(nullptr) {}
    __forceinline ~Value()
    {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1F) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1) {
                Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};

class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40A,
        eFixedRangeError = 0x466
    };
    class Error {
    public:
        int32_t ID;
        ASString Message;
        Error(ErrorID id, VM& vm);
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};

namespace ClassTraits {
class Traits {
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
    virtual bool Coerce(const Value& value, Value& result) const;
};
} // namespace ClassTraits

struct ArrayDataDH_PB {
    double* Data;
    size_t Size;
    size_t Capacity;
    const void* pHeap;

    __forceinline void ResizeNoConstruct(size_t newSize)
    {
        size_t oldSize = Size;
        const void* heap = pHeap;
        if (newSize < oldSize) {
            if (newSize < (Capacity >> 1)) {
                Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Display_All(this, heap, newSize);
            }
        } else if (newSize > Capacity) {
            Scaleform_ArrayDataBase_Reserve_double_AS3_Obj_Display_All(this, heap, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    __forceinline void PushBack(double val)
    {
        ResizeNoConstruct(Size + 1);
        ::new (Data + Size - 1) double(val);
    }
};

template <typename T>
class VectorBase {
public:
    uint64_t vtable;
    bool Fixed;
    VM* pVM;
    ArrayDataDH_PB V;

    void PushBack(unsigned int argc, const Value* argv, const ClassTraits::Traits& tr);
};

template <>
void VectorBase<double>::PushBack(unsigned int argc, const Value* argv, const ClassTraits::Traits& tr)
{
    if (Fixed) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eFixedRangeError, vm));
    }
    if (Fixed) {
        return;
    }

    for (unsigned int i = 0; i < argc; ++i) {
        Value v;
        if (!tr.Coerce(argv[i], v)) {
            VM& vm = *pVM;
            vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
            return;
        }
        V.PushBack(v.value.f64);
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_PushBack_uint

// @f4 0x1422cc110  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:598
namespace ns_Scaleform_GFx_AS3_VectorBase_PushBack_AS3_Obj_Vec_All {
// src: PDB 1.10.155

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(const Ptr<T>& o) {
        if (o.pObject) {
            ++o.pObject->RefCount;
        }
        pObject = o.pObject;
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void LocalPushBack(const T& v);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::LocalPushBack(
    const Scaleform::Ptr<Scaleform::GFx::ASStringNode>& v)
{
    if (!CheckFixed()) {
        return;
    }
    V.PushBack(v);
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_PushBack_AS3_Obj_Vec_All

// @f4 0x1422cc1b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:606
namespace ns_Scaleform_GFx_AS3_VectorBase_PushBack_uint {
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr(T* p) : pObject(p) {
        if (pObject) {
            ++pObject->RefCount;
        }
    }
    __forceinline Ptr(const Ptr<T>& o) {
        if (o.pObject) {
            ++o.pObject->RefCount;
        }
        pObject = o.pObject;
    }
    __forceinline ~Ptr() {
        T* old = pObject;
        if (old) {
            if (--old->RefCount == 0) {
                old->ReleaseNode();
            }
        }
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void PushBack(const T& val) {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        ::new (this->Data + this->Size - 1) T(val);
    }
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    ASStringNode* VStr;
    uint64_t unk18;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorFixedError = 0x466
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    void LocalPushBack(unsigned argc, const Value* argv, const ClassTraits::Traits& tr);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::LocalPushBack(
    unsigned argc, const Value* argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed()) {
        return;
    }
    for (unsigned i = 0; i < argc; ++i) {
        Value r;
        if (!tr.CoerceValue(argv[i], r)) {
            VM& vm = *pVM;
            vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
            return;
        }
        V.PushBack(Ptr<GFx::ASStringNode>(r.VStr));
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_PushBack_uint

// @f4 0x1422cc3d0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:606
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_PushBack_uint {
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorFixedError = 0x466
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
protected:
    void PushBackUnsafe(const Value& v);
public:
    void PushBack(unsigned argc, const Value* argv, const ClassTraits::Traits& tr);
};
}
}
}

template <>
void Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::PushBack(
    unsigned argc, const Value* argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed()) {
        return;
    }
    for (unsigned i = 0; i < argc; ++i) {
        Value r;
        if (!tr.CoerceValue(argv[i], r)) {
            VM& vm = *pVM;
            vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
            return;
        }
        PushBackUnsafe(r);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_PushBack_uint

// @f4 0x1422cc5f0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vector_uint.h:116
namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_PushBack {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat>
struct AllocatorDH {};

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    T* Data;
    UPInt Size;
    SizePolicy Policy;
    void Reserve(const void* pheapAddr, UPInt newCapacity);
};

template <class T, int N, class SizePolicy>
struct ArrayDH : ArrayDataBase<T, AllocatorDH<T, N>, SizePolicy> {
    void* pHeap;

    void PushBack(const T& val)
    {
        void* pheap = pHeap;
        UPInt oldSize = this->Size;
        UPInt newSize = oldSize + 1;
        if (newSize < oldSize)
        {
            if (newSize < (this->Policy.Capacity >> 1))
                this->Reserve(pheap, newSize);
        }
        else if (newSize > this->Policy.Capacity)
        {
            this->Reserve(pheap, newSize + (newSize >> 2));
        }
        this->Size = newSize;
        T* p = this->Data + newSize - 1;
        if (p)
            *p = val;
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

class ASString
{
public:
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

namespace AS3 {

class VM
{
public:
    enum ErrorID { eVectorFixedError = 0x466 };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;       // 0x08
    };

    void ThrowSecurityError(const Error& err);
};

template <class T>
class VectorBase
{
public:
    bool CheckFixed()
    {
        if (Fixed)
        {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return Fixed;
    }

    void* vptr;
    bool Fixed;             // 0x08
    VM& VMRef;              // 0x10
    ArrayDH<T, 2, ArrayDefaultPolicy> Data;     // 0x18
};

namespace Instances {

namespace fl {
class Object
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    char pad[0x40 - 8];
};
}

namespace fl_vec {

class Vector_uint : public fl::Object
{
public:
    void PushBack(unsigned long v);

    VectorBase<unsigned long> V;    // 0x40
};

// src: PC_PDB_2019 0x1422cc5f0
void Vector_uint::PushBack(unsigned long v)
{
    if (!V.CheckFixed())
        V.Data.PushBack(v);
}

}}}}}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_vec_Vector_uint_PushBack

// @f4 0x1422cc8a0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:963
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_PushBackUnsafe {
namespace Scaleform {

typedef unsigned __int64 UPInt;
struct ArrayDefaultPolicy { UPInt Capacity; };
class MemoryHeap;

template<class T, int Stat> struct AllocatorDH {};

template<class T, class Allocator, class Policy>
class ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* heap, UPInt size);
    T* Data;
    UPInt Size;
    Policy SizePolicy;
};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayDataBase<T, AllocatorDH<T, Stat>, Policy>
{
public:
    void PushBack(const T& val)
    {
        this->ResizeNoConstruct(pHeap, this->Size + 1);
        new (this->Data + (this->Size - 1)) T(val);
    }
    MemoryHeap* pHeap;
};

namespace GFx { namespace AS3 {

class Value;
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* apValue);

class Value
{
public:
    Value(const Value& src) : Flags(src.Flags), Bonus(src.Bonus), value(src.value)
    {
        if (src.IsRefCounted())
        {
            if (src.IsWeakRef())
                src.AddRefWeakRef();
            else
                src.AddRefInternal();
        }
    }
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

    enum KindType { kLastValueKind = 9 };  // kinds above this one hold a reference

    KindType GetKind() const { return (KindType)(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsRefCounted() const { return GetKind() > kLastValueKind; }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

    unsigned long Flags;
    struct Extra { void* pFirst; } Bonus;
    struct VU { void* First; void* Second; } value;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();
    void* uiUnknown08;  // meaning unknown
    void* uiUnknown10;  // meaning unknown
};

template<class T>
class VectorBase : public ArrayBase
{
protected:
    void PushBackUnsafe(const T& v);
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
};

// src: PC_PDB_2019 0x1422cc8a0
template<class T>
void VectorBase<T>::PushBackUnsafe(const T& v)
{
    T tmp(v);
    ValueA.PushBack(tmp);
}

template class VectorBase<Value>;

}}}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_PushBackUnsafe

// @f4 0x1422cd8b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:402
namespace ns_Scaleform_GFx_AS3_VectorBase_long_Resize {
// src: PC_PDB_2019 0x1422cd8b0 (Scaleform/GFx/AS3/Obj/Vec/AS3_Obj_Vec_All.cpp)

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

    void ThrowSecurityError(const Error& e);   // 0x1420d87c0, the name the shared symbols give this address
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
            GetVM().ThrowSecurityError(VM::Error(VM::eVectorFixedError, GetVM()));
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
        if (CheckFixed()) {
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

template CheckResult VectorBase<long>::Resize(UPInt newSise);

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_Resize

// @f4 0x1422cda60  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:402
namespace ns_Scaleform_GFx_AS3_VectorBase_Resize {
// src: PDB 1.10.155

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr() : pObject(0) {}
    __forceinline Ptr(T* p) : pObject(p) {
        if (pObject) {
            ++pObject->RefCount;
        }
    }
    __forceinline Ptr<T>& operator=(const Ptr<T>& o) {
        if (o.pObject) {
            ++o.pObject->RefCount;
        }
        T* old = pObject;
        if (old) {
            if (--old->RefCount == 0) {
                old->ReleaseNode();
            }
        }
        pObject = o.pObject;
        return *this;
    }
    __forceinline ~Ptr() {
        T* old = pObject;
        if (old) {
            if (--old->RefCount == 0) {
                old->ReleaseNode();
            }
        }
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
    void ResizeNoConstruct(const void* pheapAddr, size_t newSize);
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    __forceinline void Resize(size_t newSize) {
        size_t oldSize = this->Size;
        this->ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize) {
            T* p = this->Data + oldSize;
            size_t cnt = newSize - oldSize;
            for (; cnt; --cnt, ++p) {
                ::new (p) T();
            }
        }
    }
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
struct StringManagerBuiltins {
    uint8_t unk00[0x68];
    ASStringNode NullNode;
};
struct StringManager {
    uint8_t unk00[0x208];
    StringManagerBuiltins* pBuiltins;
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class VM {
public:
    uint8_t unk00[0x10];
    StringManager* pStringManager;
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    CheckResult LocalResize(size_t newSize);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::LocalResize(size_t newSise) {
    if (CheckFixed()) {
        size_t oldSize = V.Size;
        V.Resize(newSise);
        for (size_t i = oldSize; i < newSise; ++i) {
            V.Data[i] = Ptr<GFx::ASStringNode>(&pVM->pStringManager->pBuiltins->NullNode);
        }
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Resize

// @f4 0x1422cdbb0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:402
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Resize {
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
template <class ArrayData>
struct ArrayBase {
    ArrayData Data;
    void Resize(size_t newSize);
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    static const Value& GetNull();
    void AddRefInternal() const;
    void Assign(const Value& other);
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , V1(other.V1)
        , V2(other.V2)
    {
        if (other.GetKind() > 9) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
class VM {
public:
    enum ErrorID { eVectorFixedError = 0x466 };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayBase<ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy>> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    CheckResult LocalResize(size_t newSize);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::LocalResize(size_t newSise) {
    if (CheckFixed()) {
        size_t oldSize = V.Data.Size;
        V.Resize(newSise);
        for (size_t i = oldSize; i < newSise; ++i) {
            V.Data.Data[i].Assign(Value(Value::GetNull()));
        }
        return true;
    }
    return false;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Resize

// @f4 0x1422ce370  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:422
namespace ns_Scaleform_GFx_AS3_VectorBase_long_Set {
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
    void Resize(size_t newSize);
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    long VInt;
    uint8_t unk14[0x0c];

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465,
        eVectorFixedError = 0x466
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    __forceinline bool CheckFixed() const {
        if (Fixed) {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::eVectorFixedError, vm));
        }
        return !Fixed;
    }
    __forceinline CheckResult ResizeInline(size_t newSize) {
        if (CheckFixed()) {
            size_t oldSize = V.Size;
            V.Resize(newSize);
            for (size_t i = oldSize; i < newSize; ++i) {
                V.Data[i] = 0;
            }
            return true;
        }
        return false;
    }
    CheckResult Set(uint32_t ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<long>::Set(
    uint32_t ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<uint32_t>(V.Size)) {
        if (!ResizeInline(ind + 1)) {
            return false;
        }
    }
    Value r;
    if (!tr.CoerceValue(v, r)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    V.Data[ind] = r.VInt;
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_long_Set

// @f4 0x1422ce530  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:422
namespace ns_Scaleform_GFx_AS3_VectorBase_double_Set {
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    double VNumber;
    uint64_t unk18;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    CheckResult Resize(size_t newSize);
    CheckResult Set(uint32_t ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<double>::Set(
    uint32_t ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<uint32_t>(V.Size)) {
        if (!Resize(ind + 1)) {
            return false;
        }
    }
    Value r;
    if (!tr.CoerceValue(v, r)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    V.Data[ind] = r.VNumber;
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_Set

// @f4 0x1422ce660  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:422
namespace ns_Scaleform_GFx_AS3_VectorBase_Set {
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
template <class T>
class Ptr {
public:
    T* pObject;
    __forceinline Ptr<T>& operator=(T* p) {
        if (p) {
            ++p->RefCount;
        }
        T* old = pObject;
        if (old) {
            if (--old->RefCount == 0) {
                old->ReleaseNode();
            }
        }
        pObject = p;
        return *this;
    }
};
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    ASStringNode* VStr;
    uint64_t unk18;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    CheckResult Resize(size_t newSize);
    CheckResult Set(uint32_t ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::Ptr<Scaleform::GFx::ASStringNode>>::Set(
    uint32_t ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<uint32_t>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<uint32_t>(V.Size)) {
        if (!Resize(ind + 1)) {
            return false;
        }
    }
    Value r;
    if (!tr.CoerceValue(v, r)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    V.Data[ind] = r.VStr;
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Set

// @f4 0x1422ce7b0  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:422
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Set {
// src: PDB 1.10.155

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void*);

namespace Scaleform {
struct ArrayDefaultPolicy {};
template <class T, int SID> struct AllocatorDH {};
template <class T, class Alloc, class Policy>
struct ArrayDataBase {
    T* Data;
    size_t Size;
    size_t PolicyCapacity;
};
template <class T, class Alloc, class Policy>
struct ArrayDataDH : public ArrayDataBase<T, Alloc, Policy> {
    const void* pHeap;
};
namespace GFx {
struct ASStringNode {
    uint8_t unk00[0x18];
    uint32_t RefCount;
    void ReleaseNode();
};
namespace AS3 {
class CheckResult {
public:
    bool Result;
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};
class Value {
private:
    void ReleaseWeakRef();
public:
    uint32_t Flags;
    uint32_t unk04;
    void* Bonus;
    uint64_t V1;
    uint64_t V2;

    __forceinline Value() : Flags(0), Bonus(0) {}
    __forceinline int GetKind() const { return static_cast<int>(Flags & 0x1f); }
    __forceinline bool IsWeakRef() const { return ((Flags & (1u << 9)) >> 9) != 0; }
    __forceinline ~Value() {
        if (GetKind() > 9) {
            if (IsWeakRef()) {
                ReleaseWeakRef();
            } else {
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
            }
        }
    }
};
namespace ClassTraits {
class Traits {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void pad10();
    virtual bool CoerceValue(const Value& value, Value& result) const;
};
}
class VM {
public:
    enum ErrorID {
        eCheckTypeFailedError = 0x40a,
        eVectorRangeError = 0x465
    };
    class Error {
    public:
        int ID;
        uint32_t unk04;
        ASStringNode* pNode;
        Error(ErrorID id, VM& vm);
        __forceinline ~Error() {
            ASStringNode* p = pNode;
            if (--p->RefCount == 0) {
                p->ReleaseNode();
            }
        }
    };
    void ThrowSecurityError(const Error& e);
    void ThrowUninitializedError(const Error& e);
};
template <class T>
class VectorBase {
public:
    void* vftable;
    bool Fixed;
    uint8_t unk09[7];
    VM* pVM;
    ArrayDataDH<T, AllocatorDH<T, 2>, ArrayDefaultPolicy> V;

    CheckResult Resize(size_t newSize);
    void SetUnsafe(unsigned long ind, const Value& v);
    CheckResult Set(unsigned long ind, const Value& v, const ClassTraits::Traits& tr);
};
}
}
}

template <>
Scaleform::GFx::AS3::CheckResult Scaleform::GFx::AS3::VectorBase<Scaleform::GFx::AS3::Value>::Set(
    unsigned long ind, const Value& v, const ClassTraits::Traits& tr)
{
    if (Fixed && ind >= static_cast<unsigned long>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind > static_cast<unsigned long>(V.Size)) {
        VM& vm = *pVM;
        vm.ThrowSecurityError(VM::Error(VM::eVectorRangeError, vm));
        return false;
    }
    if (ind == static_cast<unsigned long>(V.Size)) {
        if (!Resize(ind + 1)) {
            return false;
        }
    }
    Value r;
    if (!tr.CoerceValue(v, r)) {
        VM& vm = *pVM;
        vm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, vm));
        return false;
    }
    SetUnsafe(ind, r);
    return true;
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Set

// @f4 0x1422cee10  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:958
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_SetUnsafe {
void Scaleform_GFx_AS3_Value_ReleaseInternal(void* value);

namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value(const Value& src)
        : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
    {
        src.AddRef();
    }
    ~Value()
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
    void Assign(const Value& other);

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();
    void AddRef() const
    {
        if ((int)(Flags & 0x1f) > 9)
        {
            if (IsWeakRef())
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }
};

class ArrayBase
{
public:
    char pad00[0x18];
};

template <class T>
class VectorBase : public ArrayBase
{
public:
    // src: PC_PDB_2019 0x1422cee10
    void SetUnsafe(unsigned long ind, const Value& v);

    Value* ValueAData;          // 0x18
    uint64_t ValueASize;        // 0x20
    uint64_t ValueACapacity;    // 0x28
};

template <>
void VectorBase<Value>::SetUnsafe(unsigned long ind, const Value& v)
{
    Value tmp(v);
    ValueAData[ind].Assign(tmp);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_SetUnsafe

// @f4 0x1422cf250  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.cpp:322
namespace ns_Scaleform_GFx_AS3_ArrayBase_ToString {
// src: PC_PDB_2019 0x1422cf250 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (members, constructor, destructor, AppendString, operator+=, ToCStr, GetSize)
    class StringBuffer
    {
    public:
        StringBuffer(MemoryHeap* heap);
        ~StringBuffer();

        void AppendString(const char* str, __int64 len = -1);
        void operator+=(const char* str) { AppendString(str); }

        const char* ToCStr() const { return pData ? pData : ""; }
        unsigned __int64 GetSize() const { return Size; }

        char* pData;
        unsigned __int64 Size;
        unsigned __int64 BufferSize;
        unsigned __int64 GrowSize;
        bool LengthIsSize;
        MemoryHeap* pHeap;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (members; the two-member union at 0x10 as its gap, AddRef)
        struct ASStringNode
        {
            void AddRef() { RefCount++; }

            const char* pData;
            ASStringManager* pManager;
            uint8_t unknown010[0x8];
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (CreateStringNode)
        class ASStringManager
        {
        public:
            ASStringNode* CreateStringNode(const char* chars, unsigned __int64 length);
        };

        // src: PDB 1.10.155 (member, ToCStr)
        class ASConstString
        {
        public:
            const char* ToCStr() const { return pNode->pData; }

            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (base, constructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* node)
            {
                pNode = node;
                pNode->AddRef();
            }
        };

        namespace AS3
        {
            enum BuiltinType
            {
            };
        }

        // src: PDB 1.10.155 (the builtin string holders as a gap, pStringManager, pStaticStrings, CreateString)
        template <class Kind, int Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateString(const char* chars, unsigned __int64 length) const
            {
                return ASString(pStringManager->CreateStringNode(chars, length));
            }

            uint8_t unknown000[0x208];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            // src: PDB 1.10.155 (base: the builtin string manager with 65 strings)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            // src: PDB 1.10.155 (member, operator bool)
            class CheckResult
            {
            public:
                operator bool() const { return Result; }

                bool Result;
            };

            class WeakProxy;

            // src: PDB 1.10.155 (members, constructor, destructor, Convert2String, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kClassTraits = 9
                };

                union Extra
                {
                    Extra() : pWeakProxy(0) {}

                    WeakProxy* pWeakProxy;
                };

                Value() : Flags(kUndefined) {}
                ~Value() { Release(); }

                CheckResult Convert2String(StringBuffer& out) const;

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
                            ReleaseInternal();
                        }
                    }
                }

                void ReleaseInternal();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                uint8_t unknown010[0x10];

            private:
                void ReleaseWeakRef();
            };

            // src: PDB 1.10.155 (members at 0x10 and 0x30, GetStringManager, GetMemoryHeap)
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                MemoryHeap* GetMemoryHeap() const { return MHeap; }

                uint8_t unknown000[0x10];
                StringManager& StringManagerRef;
                uint8_t unknown018[0x18];
                MemoryHeap* const MHeap;
            };

            // src: PDB 1.10.155 (members, virtual slots 0-3, GetVM)
            class ArrayBase
            {
            public:
                virtual ~ArrayBase();
                virtual unsigned long GetArraySize() const = 0;
                virtual void GetValue(unsigned long index, Value& value) const = 0;
                virtual void GetValueUnsafe(unsigned long index, Value& value) const = 0;

                VM& GetVM() const { return VMRef; }

                ASString ToString(const ASString& sep) const;

                bool Fixed;
                VM& VMRef;
            };

            // the elements' text joined with the separator between them; a failed conversion ends the join early
            ASString ArrayBase::ToString(const ASString& sep) const
            {
                StringBuffer buff(GetVM().GetMemoryHeap());

                const unsigned long count = GetArraySize();
                for (unsigned long index = 0; index < count; ++index)
                {
                    if (index > 0)
                        buff += sep.ToCStr();

                    Value v;
                    GetValueUnsafe(index, v);

                    if (!v.Convert2String(buff))
                        break;
                }

                return GetVM().GetStringManager().CreateString(buff.ToCStr(), buff.GetSize());
            }
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ArrayBase_ToString

// @f4 0x1422cf660  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:622
namespace ns_Scaleform_GFx_AS3_VectorBase_double_Unshift {
namespace Scaleform {

struct ArrayDefaultPolicy;
template<class T, int Stat> struct AllocatorDH;
template<class T, class Alloc, class Policy> struct ArrayDataDH
{
    typedef T ValueType;
    T* Data;
};

template<class Storage> class ArrayBase
{
public:
    void InsertMultipleAt(size_t pos, size_t count, const typename Storage::ValueType& value);
    Storage Data;
};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Stat>, Policy> > {};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString
{
public:
    ~ASConstString() { pNode->Release(); }
    ASStringNode* pNode;
};
class ASString : public ASConstString {};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    union Extra { void* uiUnknown08; /* meaning unknown */ } Bonus;
    union VU {
        double VNumber;
        // Inferred from the two-pointer representation of a bound callable.
        struct { void* Function; void* Receiver; } Closure;
    } value;
};

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const;
};
}

class VM
{
public:
    enum ErrorID { TypeErrorID = 0x40a, FixedVectorErrorID = 0x466 }; // inferred names
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowSecurityError(const Error& error);
    void ThrowUninitializedError(const Error& error);
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class ArrayBase
{
public:
    CheckResult CheckFixed() const
    {
        if (Fixed) {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::FixedVectorErrorID, vm));
        }
        return !Fixed;
    }

    CheckResult OfCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        for (unsigned int i = 0; i < argc; ++i)
            if (!tr.IsParentTypeOf(VMRef.GetClassTraits(argv[i])))
                return false;
        return true;
    }

    CheckResult CheckCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        if (OfCorrectType(argc, argv, tr))
            return true;
        VM& vm = VMRef;
        vm.ThrowUninitializedError(VM::Error(VM::TypeErrorID, vm));
        return false;
    }

protected:
    virtual unsigned long GetArraySize() const = 0;
    bool Fixed; // inferred name
    VM& VMRef; // inferred name
};

template<class T>
class VectorBase : public ArrayBase
{
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
public:
    void Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr);
};

// src: PC_PDB_2019 0x1422cf660
template<class T>
void VectorBase<T>::Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed() || !CheckCorrectType(argc, argv, tr))
        return;
    ValueA.InsertMultipleAt(0, argc, T());
    for (unsigned int i = 0; i < argc; ++i)
        ValueA.Data.Data[i] = argv[i].value.VNumber;
}

template void VectorBase<double>::Unshift(unsigned int, const Value* const, const ClassTraits::Traits&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_double_Unshift

// @f4 0x1422cf810  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:622
namespace ns_Scaleform_GFx_AS3_VectorBase_Unshift {
namespace Scaleform {

struct ArrayDefaultPolicy;
template<class T, int Stat> struct AllocatorDH;
template<class T, class Alloc, class Policy> struct ArrayDataDH
{
    typedef T ValueType;
    T* Data;
    size_t Size;
    void Resize(size_t);
};

template<class Storage> class ArrayBase
{
public:
    void InsertMultipleAt(size_t pos, size_t count, const typename Storage::ValueType& value);
    Storage Data;
};

template<class T, int Stat, class Policy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Stat>, Policy> > {};

template<class C> class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr& operator=(C* p)
    {
        if (p) p->AddRef();
        if (pObject) pObject->Release();
        pObject = p;
        return *this;
    }
    C* pObject;
};

namespace GFx {

struct ASStringNode
{
    const char* pData;
    class ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned long RefCount;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASConstString
{
public:
    ~ASConstString() { pNode->Release(); }
    ASStringNode* pNode;
};
class ASString : public ASConstString {};

namespace AS3 {

class Value
{
public:
    unsigned long Flags;
    union Extra { void* uiUnknown08; /* meaning unknown */ } Bonus;
    struct VU {
        union {
            long VInt;
            ASStringNode* VStr;
            void* Object; // inferred from the object representation
        };
        void* uiUnknown18; // meaning unknown
    } value;
};

namespace ClassTraits {
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const;
};
}

class VM
{
public:
    enum ErrorID { TypeErrorID = 0x40a, FixedVectorErrorID = 0x466 }; // inferred names
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        ErrorID ID;
        ASString Message;
    };
    const ClassTraits::Traits& GetClassTraits(const Value& v) const;
    void ThrowSecurityError(const Error& error);
    void ThrowUninitializedError(const Error& error);
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class ArrayBase
{
public:
    CheckResult CheckFixed() const
    {
        if (Fixed) {
            VM& vm = VMRef;
            vm.ThrowSecurityError(VM::Error(VM::FixedVectorErrorID, vm));
        }
        return !Fixed;
    }

    CheckResult OfCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        for (unsigned int i = 0; i < argc; ++i)
            if (!tr.IsParentTypeOf(VMRef.GetClassTraits(argv[i])))
                return false;
        return true;
    }

    CheckResult CheckCorrectType(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        if (OfCorrectType(argc, argv, tr))
            return true;
        VM& vm = VMRef;
        vm.ThrowUninitializedError(VM::Error(VM::TypeErrorID, vm));
        return false;
    }

protected:
    virtual unsigned long GetArraySize() const = 0;
    bool Fixed; // inferred name
    VM& VMRef; // inferred name
};

template<class T>
class VectorBase : public ArrayBase
{
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA;
public:
    void Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr);
};

// src: PC_PDB_2019 0x1422cf810
template<class T>
void VectorBase<T>::Unshift(unsigned int argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (!CheckFixed() || !CheckCorrectType(argc, argv, tr))
        return;
    ValueA.InsertMultipleAt(0, argc, T());
    for (unsigned int i = 0; i < argc; ++i)
        ValueA.Data.Data[i] = argv[i].value.VStr;
}

template void VectorBase<Ptr<ASStringNode> >::Unshift(unsigned int, const Value* const, const ClassTraits::Traits&);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Unshift

// @f4 0x1422cf960  Scaleform/gfx/as3/obj/vec/as3_obj_vec_vectorbase.h:622
namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Unshift {
namespace Scaleform
{
namespace GFx
{
class ASStringManager;

// src: reasoned from the string node's release operation
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode(); // src: PC_PDB_2019 0x1421aca00
};

class ASString
{
public:
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }

private:
    ASStringNode* pNode; // src: reasoned from the string destructor
};

namespace AS3
{
namespace ClassTraits
{
class Traits
{
public:
    bool IsParentTypeOf(const Traits& other) const; // src: PC_PDB_2019 0x1420b4e80
};
}

class WeakProxy;
class Object;

// src: PC_PDB_2019 0x1422cf960
class Value
{
public:
    Value() : Flags(0)
    {
        Bonus.pWeakProxy = 0;
    }

    ~Value()
    {
        if (GetKind() > LastPrimitiveKind)
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

private:
    enum Kind { LastPrimitiveKind = 9, KindMask = 0x1f };
    enum { WeakRefBit = 9 }; // src: reasoned from the release tests

    Kind GetKind() const { return static_cast<Kind>(Flags & KindMask); }
    bool IsWeakRef() const { return static_cast<unsigned char>(Flags >> WeakRefBit) & 1; }

    void ReleaseInternal(); // src: PC_PDB_2019 0x1420c6890
    void ReleaseWeakRef(); // src: PC_PDB_2019 0x1420c6b30

    unsigned long Flags;
    union Extra
    {
        WeakProxy* pWeakProxy;
    } Bonus;
    union VU
    {
        struct
        {
            Object* pReceiver;
            Object* pFunction;
        } Closure;
        double Number;
        ASStringNode* pString;
    } value;
};

class VM
{
public:
    // src: reasoned from the fixed-vector and type checks
    enum ErrorID
    {
        TypeCheckFailedError = 1034,
        VectorFixedError = 1126
    };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm); // src: PC_PDB_2019 0x14205fb80

    private:
        ErrorID ID;
        ASString Message;
    };

    const ClassTraits::Traits& GetClassTraits(const Value& value) const; // src: PC_PDB_2019 0x1420a3550
    void ThrowSecurityError(const Error& error) throw(); // Q14: exception specification for temporary cleanup. src: PC_PDB_2019 0x1420d87c0
    void ThrowUninitializedError(const Error& error) throw(); // Q14: exception specification for temporary cleanup. src: PC_PDB_2019 0x1420d8800
};

// src: PC_PDB_2019 0x1422c07e0
class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}
    ~CheckResult() {}

    operator bool() const { return Result; }

private:
    bool Result;
};

class ArrayBase
{
public:
    virtual ~ArrayBase();

    // src: PC_PDB_2019 0x1422c07e0
    // Q14: This check is inlined into the vector operation.
    __forceinline CheckResult CheckFixed() const
    {
        if (Fixed)
        {
            VM& vm = *pVM;
            vm.ThrowSecurityError(VM::Error(VM::VectorFixedError, vm));
        }
        return CheckResult(!Fixed);
    }

    // src: PC_PDB_2019 0x1422c0720
    // Q14: This check is inlined into the vector operation.
    __forceinline CheckResult CheckCorrectType(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr) const
    {
        for (unsigned index = 0; index < argc; ++index)
        {
            const VM& vm = *pVM;
            const ClassTraits::Traits& valueTraits = vm.GetClassTraits(argv[index]);
            if (!tr.IsParentTypeOf(valueTraits))
            {
                VM& vm = *pVM;
                vm.ThrowUninitializedError(VM::Error(VM::TypeCheckFailedError, vm));
                return CheckResult(false);
            }
        }
        return CheckResult(true);
    }

protected:
    bool Fixed; // src: reasoned from the fixed-vector error
    VM* pVM; // src: reasoned from the VM member calls
};
}
}

class MemoryHeap;

// src: PC_PDB_2019 0x1422ca7c0
struct ArrayDefaultPolicy
{
    size_t Capacity;
};

template <class T, int Stat>
struct AllocatorDH;

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH
{
    T* Data;
    size_t Size;
    SizePolicy Policy;
    MemoryHeap* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    void InsertMultipleAt(size_t index, size_t count, const GFx::AS3::Value& value) throw(); // Q14: exception specification for temporary cleanup. src: PC_PDB_2019 0x1422ca7c0

protected:
    ArrayData Data;
};

template <class T, int Stat, class SizePolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, Stat>, SizePolicy> >
{
};

namespace GFx
{
namespace AS3
{
template <class T>
class VectorBase : public ArrayBase
{
public:
    void Unshift(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr);

protected:
    void SetUnsafe(unsigned long index, const Value& value); // src: PC_PDB_2019 0x1422cee10

private:
    ArrayDH<T, 2, ArrayDefaultPolicy> ValueA; // src: PC_PDB_2019 0x1422cf960
};

// src: PC_PDB_2019 0x1422cf960
template <>
void VectorBase<Value>::Unshift(unsigned argc, const Value* const argv, const ClassTraits::Traits& tr)
{
    if (CheckFixed() && CheckCorrectType(argc, argv, tr))
    {
        ValueA.InsertMultipleAt(0, argc, Value());

        for (unsigned index = 0; index < argc; ++index)
            SetUnsafe(index, argv[index]);
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_VectorBase_Scaleform_GFx_AS3_Value_Unshift
