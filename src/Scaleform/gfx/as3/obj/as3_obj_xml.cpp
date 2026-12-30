// Functions of Scaleform/gfx/as3/obj/as3_obj_xml in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <new>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <cstring>
#include <intrin.h>
#include "shared/ASStringManager.h"
#include "shared/ConstructedObject.h"
#include "shared/MemoryHeap.h"
#include "shared/ObjectSlot.h"
#include "shared/TableType.h"
#include "shared/ThunkInfo.h"
#include "shared/ASStringNode.h"
#include "shared/RefCounted.h"
#include "enums/Scaleform_GFx_AS3.h"

// @f4 0x142156460  Scaleform/gfx/as3/obj/as3_obj_int.cpp:169
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_int_toStringProto {
// src: PC_PDB_2019 0x142156460
namespace Scaleform { namespace GFx {

class ASString { public: void* pNode; };

namespace AS3 {

struct ThunkInfo;
class Object;

class Class
{
public:
    Object& GetPrototype();
};

namespace Classes { namespace fl { class int_; class uint; } }

struct StringManagerHolder
{
    char pad[0x78];
    ASString Builtin; // +0x78
};

class VM
{
public:
    void* vtbl;
    void* pad08;
    StringManagerHolder* pStrings; // +0x10
    Classes::fl::int_& Scaleform_GFx_AS3_VM_GetClassSInt() const; // GetClassSInt
};

class Value
{
public:
    unsigned int Flags;
    void* Bonus;
    Object* pObj;
    void* pad18;
    unsigned int GetKind() const { return Flags & 0x1f; }
    bool IsObject() const { switch (GetKind()) { case 12: case 13: case 14: case 15: return true; default: break; } return false; }
    Object* GetObject() const { return pObj; }
    void Assign(const ASString& v);
};

namespace InstanceTraits { namespace fl {
class int_
{
public:
    static void AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
    static void toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

void int_::toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    if (_this.IsObject() && _this.GetObject() == &((Class&)vm.Scaleform_GFx_AS3_VM_GetClassSInt()).GetPrototype())
        result.Assign(vm.pStrings->Builtin);
    else
        AS3toString(ti, vm, _this, result, argc, argv);
}
} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_int_toStringProto

// @f4 0x1421565e0  Scaleform/gfx/as3/obj/as3_obj_int.cpp:179
void Scaleform_GFx_AS3_InstanceTraits_fl_int_toStringProto();

void Scaleform_GFx_AS3_InstanceTraits_fl_int_toLocaleStringProto(void)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_int_toStringProto();
    return;
}

// @f4 0x1421565f0  Scaleform/gfx/as3/obj/as3_obj_int.cpp:185
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_int_valueOfProto {
// src: PC_PDB_2019 0x1421565f0

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;
class Object;
class Class;

class Value;

extern "C" Class* Scaleform_GFx_AS3_VM_GetClassSInt(VM* vm);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* self);

class Value {
public:
    union VU {
        unsigned long long q[2];
        int i;
    };

    unsigned int Flags;
    unsigned char pad04[4];
    unsigned long long Bonus;
    VU value;

    int GetKind() const { return Flags & 0x1f; }
    bool IsWeakRef() const {
        unsigned int hi = Flags >> 9;
        return (hi & 1) != 0;
    }

    Value& operator=(int v) {
        if (GetKind() > 9) {
            if (IsWeakRef()) ReleaseWeakRef();
            else Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
        Flags &= ~((unsigned int)0x1f);
        Flags |= 2;
        VU tmp;
        tmp.i = v;
        value = tmp;
        return *this;
    }

private:
    void ReleaseWeakRef();
};

class Class {
public:
    Object& GetPrototype();
};

namespace InstanceTraits {
namespace fl {

class int_ {
public:
    static void valueOfProto(const ThunkInfo& ti, VM& vm, const Value& self, Value& result, unsigned int argc, const Value* argv);
    static void AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& self, Value& result, unsigned int argc, const Value* argv);
};

void int_::valueOfProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    switch (_this.GetKind()) {
    case 12: case 13: case 14: case 15:
        break;
    default:
        goto fallback;
    }
    void* boxed = (void*)_this.value.q[0];
    if (boxed != (void*)&Scaleform_GFx_AS3_VM_GetClassSInt(&vm)->GetPrototype())
        goto fallback;
    result = 0;
    return;
fallback:
    AS3valueOf(ti, vm, _this, result, argc, argv);
}

} // namespace fl
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_int_valueOfProto

// @f4 0x1421566c0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_QName_1 {
struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t Scaleform_GFx_AS3_ThunkFunc0_Method_QName_1_at_8;
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_QName_1)(uint64_t, void*, Value*, void*);

void Scaleform_GFx_AS3_ThunkFunc0_Func_QName(int32_t first, void* vm, Value* obj, void* result)
{
    Scaleform_GFx_AS3_ThunkFunc0_Method_QName_1(Scaleform_GFx_AS3_ThunkFunc0_Method_QName_1_at_8 + obj->unknown010, result, obj, result);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_QName_1

// @f4 0x142156f20  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Error_long {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;

namespace Instances
{
namespace fl
{
class __multiple_inheritance Error;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

private:
    char fieldsBeforeException[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return value.VS.first.VObj; }

    void AssignUnsafe(const long& number)
    {
        const unsigned long oldFlags = Flags;
        const long input = number;
        SetKind(oldFlags, kInt);
        value = VU(input);
    }

private:
    enum Kind { kInt = 2, kKindMask = 0x1f };

    void SetKind(unsigned long flags, Kind kind)
    {
        const unsigned long otherFlags = flags & ~static_cast<unsigned long>(kKindMask);
        Flags = otherFlags | kind;
    }

    union V1U
    {
        long VInt;
        Object* VObj;

    };
    struct VStruct
    {
        V1U first;
        uint64_t second;

    };
    union VU
    {
        VStruct VS;

        explicit VU(long number) { VS.first.VInt = number; }
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class R>
struct ThunkResult
{
    VM& vm;
    Value& result;
    R value;

    ThunkResult(VM& vm, Value& result) : vm(vm), result(result), value() {}

    void Commit()
    {
        if (!vm.IsException())
        {
            result.AssignUnsafe(value);
        }
    }
};

template<class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl::Error::*Scaleform_GFx_AS3_ThunkFunc0_Method_Error_long)(long&);

// src: PC_PDB_2019 0x142156f20
template<>
void ThunkFunc0<Instances::fl::Error, 0, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> args(vm, result);
    Instances::fl::Error* instance = reinterpret_cast<Instances::fl::Error*>(obj.GetObject());
    (instance->*Scaleform_GFx_AS3_ThunkFunc0_Method_Error_long)(args.value);
    args.Commit();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Error_long

// @f4 0x1421573b0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Math_7 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;
class MemoryHeap;
class StringManager;
class FlashUI;

namespace Classes {
namespace fl {
class Math;
}
}

class CheckResult {
public:
    ~CheckResult() {}
};

class Value {
public:
    struct Extra {
        void* ptr;
    };
    struct VU {
        union {
            void* object;
            double number;
        };
        double tail;
    };

    unsigned long Flags;
    Extra Bonus;
    VU value;

    CheckResult Convert2Number(double& out) const;
};

class GCGuard {
public:
    void* state;
};

template <typename T>
class SPtr {
public:
    T* ptr;
};

class ValueStack {
public:
    void* storage[4];
};

class ValueRegisterFile {
public:
    void* storage[5];
};

class ScopeStackStorage {
public:
    void* storage[4];
};

class VM {
public:
    virtual ~VM() {}

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* MHeap;
    SPtr<VM> XMLSupport_;
    ValueStack OpStack;
    ValueRegisterFile RegisterFile;
    ScopeStackStorage ScopeStack;
    bool HandleException;
};

template <typename C, int N, typename R, typename A1>
class ThunkFunc1 {
public:
    static void Func(const ThunkInfo& info, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

double Scaleform_GFx_NumberUtil_NaN();

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Math_7)(Scaleform::GFx::AS3::Classes::fl::Math*, double*, double);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Math_7_at_8;

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <>
// src: PC_PDB_2019 0x1421573b0
void ThunkFunc1<Classes::fl::Math, 7, double, double>::Func(const ThunkInfo& info, VM& vm, const Value& obj,
                                                             Value& result, unsigned int argc, const Value* argv)
{
    struct ThunkArgs {
        VM* vm;
        union {
            Value* result;
            double resultBits;
        };
        double res;
        double converted;
    };
    void* self = obj.value.object;
    double arg = Scaleform_GFx_NumberUtil_NaN();
    ThunkArgs args;
    args.vm = &vm;
    args.result = &result;
    args.res = Scaleform_GFx_NumberUtil_NaN();
    args.converted = arg;
    if (argc > 0) {
        argv->Convert2Number(args.converted);
        arg = args.converted;
    }
    if (!vm.HandleException) {
        Scaleform_GFx_AS3_ThunkFunc1_Method_Math_7(reinterpret_cast<Classes::fl::Math*>(reinterpret_cast<char*>(self) + Scaleform_GFx_AS3_ThunkFunc1_Method_Math_7_at_8),
                      &args.res, arg);
    }
    if (!args.vm->HandleException) {
        Value* out = args.result;
        out->value.number = args.res;
        out->Flags = (out->Flags & 0xffffffe4u) | 4u;
        out->value.tail = args.resultBits;
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Math_7

// @f4 0x142157b20  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4727
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_toStringProto {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    uint8_t pad00[0x18];
    int32_t refCount;
};

struct ASString
{
    ASStringNode* pNode;
};

namespace AS3 {

struct Object;
struct Class;

struct Value
{
    unsigned long flags;
    uint8_t pad08[8];
    Object* object;
    uint8_t pad18[0x10];
};

struct StringManager
{
    ASString builtins[1];
};

struct XMLSupportVTable
{
    uint8_t pad00[0x58];
    void* (*getITraits)(void*);
};

struct XMLSupport
{
    XMLSupportVTable* vtable;
};

struct Error
{
    uint8_t pad00[8];
    ASString message;
};

struct VM
{
    uint8_t pad00[0x10];
    StringManager* stringManager;
    uint8_t pad18[0x20];
    XMLSupport* xmlSupport;
};

struct ThunkInfo;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

void* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void* traits);
Object* Scaleform_GFx_AS3_Class_GetPrototype(Class* cls);
bool Scaleform_GFx_AS3_IsXMLObject_Object(Object* obj);
void Scaleform_GFx_AS3_Instances_fl_XML_AS3toString(Object* obj, ASString* str);
void Scaleform_GFx_AS3_Value_Assign_ASString(Value* result, const ASString& str);
Error* Scaleform_GFx_AS3_VM_Error_ctor(Error* err, int code, VM* vm);
void Scaleform_GFx_AS3_VM_ThrowTypeError(VM* vm, const Error* err);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

// src: PC_PDB_2019 0x142157b20
// Scaleform::GFx::AS3::InstanceTraits::fl::XML::toStringProto
void Scaleform_GFx_AS3_InstanceTraits_fl_XML_toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    unsigned int type = _this.flags & 0x1f;
    if (type >= 12 && type <= 15)
    {
        XMLSupport* support = vm.xmlSupport;
        void* traits = support->vtable->getITraits(support);
        Class* cls = (Class*)Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(traits);
        Object* object = _this.object;
        if (object == Scaleform_GFx_AS3_Class_GetPrototype(cls))
        {
            Scaleform_GFx_AS3_Value_Assign_ASString(&result, vm.stringManager->builtins[0]);
            return;
        }
    }

    {
        type = _this.flags & 0x1f;
        ASString str;
        ASStringNode* node;
        if (type >= 12 && type <= 15 && Scaleform_GFx_AS3_IsXMLObject_Object(_this.object))
        {
            Object* xmlObj = _this.object;
            str.pNode = vm.stringManager->builtins[0].pNode;
            ++str.pNode->refCount;
            Scaleform_GFx_AS3_Instances_fl_XML_AS3toString(xmlObj, &str);
            Scaleform_GFx_AS3_Value_Assign_ASString(&result, str);
            node = str.pNode;
        }
        else
        {
            Error err;
            Error* e = Scaleform_GFx_AS3_VM_Error_ctor(&err, 1004, &vm);
            Scaleform_GFx_AS3_VM_ThrowTypeError(&vm, e);
            node = err.message.pNode;
        }
        if (--node->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_toStringProto

// @f4 0x142157dd0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4750
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_PropertyIsEnumerableProto {
struct Value;
struct VM;
struct Node;
struct XMLSupport;

struct Value
{
    uint32_t m0;
    uint8_t pad4[0xc];
    void* m10;

    bool IsObject() const
    {
        uint32_t t = m0 & 0x1f;
        return t == 12 || t == 13 || t == 14 || t == 15;
    }
};

struct VM
{
    uint8_t pad0[0x38];
    XMLSupport* m38;
};

struct Node
{
    uint8_t pad0[0x18];
    int m18;
};

struct ErrorLocal
{
    uint8_t pad0[0x8];
    Node* node;
};

struct XMLSupport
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
    virtual void* vf11();
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(void*);
extern "C" void* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void*);
extern "C" void* Scaleform_GFx_AS3_Class_GetPrototype(void*);
extern "C" bool Scaleform_GFx_AS3_IsXMLObject_Object(void*);
extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(void*, int, void*);
extern "C" void Scaleform_GFx_AS3_VM_ThrowTypeError(void*, void*);
extern "C" void Scaleform_GFx_AS3_Instances_fl_Object_AS3propertyIsEnumerable(void*, void*, void*, void*, int, void*);
extern "C" void Scaleform_GFx_AS3_Instances_fl_XML_AS3propertyIsEnumerable(void*, void*, int, void*);

static inline void ReleaseNode(Node* node)
{
    if (--node->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(node);
    }
}

void Scaleform_GFx_AS3_InstanceTraits_fl_XML_PropertyIsEnumerableProto(void* ti, VM* vm, Value* _this, void* result, unsigned int argc, void* argv)
{
    if (_this->IsObject())
    {
        void* r1 = vm->m38->vf11();
        void* all = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(r1);
        void* t10 = _this->m10;
        void* proto = Scaleform_GFx_AS3_Class_GetPrototype(all);
        if (t10 == proto)
        {
            Scaleform_GFx_AS3_Instances_fl_Object_AS3propertyIsEnumerable(ti, vm, _this, result, argc, argv);
            return;
        }
    }
    if (_this->IsObject())
    {
        if (Scaleform_GFx_AS3_IsXMLObject_Object(_this->m10))
        {
            Scaleform_GFx_AS3_Instances_fl_XML_AS3propertyIsEnumerable(_this->m10, result, argc, argv);
            return;
        }
    }
    ErrorLocal tmp;
    void* err = Scaleform_GFx_AS3_VM_Error_ctor(&tmp, 0x3ec, vm);
    Scaleform_GFx_AS3_VM_ThrowTypeError(vm, err);
    ReleaseNode(tmp.node);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_PropertyIsEnumerableProto

// @f4 0x142158730  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Math_15 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Math_15_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Math_15)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Math_15(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Math_15(Scaleform_GFx_AS3_ThunkFunc2_Method_Math_15_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Math_15

// @f4 0x1421588c0  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_RegExp_4 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;

namespace Instances
{
namespace fl
{
class __multiple_inheritance RegExp;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

private:
    char fieldsBeforeException[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return value.VS.first.VObj; }

    void AssignUnsafe(const long& number)
    {
        const unsigned long oldFlags = Flags;
        const long input = number;
        SetKind(oldFlags, kInt);
        value = VU(input);
    }

private:
    enum Kind { kInt = 2, kKindMask = 0x1f };

    void SetKind(unsigned long flags, Kind kind)
    {
        const unsigned long otherFlags = flags & ~static_cast<unsigned long>(kKindMask);
        Flags = otherFlags | kind;
    }

    union V1U
    {
        long VInt;
        Object* VObj;

    };
    struct VStruct
    {
        V1U first;
        uint64_t second;

    };
    union VU
    {
        VStruct VS;

        explicit VU(long number) { VS.first.VInt = number; }
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class R>
struct ThunkResult
{
    VM& vm;
    Value& result;
    R value;

    ThunkResult(VM& vm, Value& result) : vm(vm), result(result), value() {}

    void Commit()
    {
        if (!vm.IsException())
        {
            result.AssignUnsafe(value);
        }
    }
};

template<class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl::RegExp::*Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_4)(long&);

// src: PC_PDB_2019 0x1421588c0
template<>
void ThunkFunc0<Instances::fl::RegExp, 4, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> args(vm, result);
    Instances::fl::RegExp* instance = reinterpret_cast<Instances::fl::RegExp*>(obj.GetObject());
    (instance->*Scaleform_GFx_AS3_ThunkFunc0_Method_RegExp_4)(args.value);
    args.Commit();
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_RegExp_4

// @f4 0x142158930  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Error {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Error_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Error)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Error(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Error(Scaleform_GFx_AS3_ThunkFunc2_Method_Error_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Error

// @f4 0x142158be0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Math_16 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Math_16_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Math_16)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Math_16(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Math_16(Scaleform_GFx_AS3_ThunkFunc2_Method_Math_16_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Math_16

// @f4 0x142158c00  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_RegExp_5 {
// src: PC_PDB_2019 0x142158c00
// Scaleform AS3 thunk for RegExp method 5 (one int argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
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
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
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

namespace Instances
{
namespace fl
{
class __multiple_inheritance RegExp;
}
}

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
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv) : UnboxArgV0<R>(avm, aresult), a0(0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl::RegExp::*RegExpMethod)(Value& result, long a0);
extern RegExpMethod Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_5;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl::RegExp, 5, const Value, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl::RegExp* self = reinterpret_cast<Instances::fl::RegExp*>(obj.GetObject());
    UnboxArgV1<const Value, long> args(vm, result, argc, argv);
    if (!vm.IsException())
        (self->*Scaleform_GFx_AS3_ThunkFunc1_Method_RegExp_5)(args.r, args.a0);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_RegExp_5

// @f4 0x142158c70  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_1 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Date_1_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Date_1)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Classes_1(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Date_1(Scaleform_GFx_AS3_ThunkFunc2_Method_Date_1_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Date_1

// @f4 0x142158c90  Scaleform/gfx/as3/as3_marshalling.h:2626
namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Math {
extern void (*Scaleform_GFx_AS3_ThunkFunc0_Method_Math)(void* self, double* out);
extern int Scaleform_GFx_AS3_ThunkFunc0_Method_Math_at_8;
extern "C" double Scaleform_GFx_NumberUtil_NaN();

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Classes { namespace fl { class Math; } }

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class Value
{
public:
    union VU
    {
        double NValue;
        void* VObj[2];
    };

    uint32_t Flags;
    char pad[4];
    void* Bonus;
    VU value;
};

template <class Obj, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

}
}
}

using namespace Scaleform::GFx::AS3;

struct UnboxArgV0_double
{
    UnboxArgV0_double(VM& v, Value& res) throw() : vm(&v), result(&res), r(Scaleform_GFx_NumberUtil_NaN()) {}
    VM* vm;
    Value* result;
    double r;
};

// src: PC_PDB_2019 0x142158c90
template <>
void ThunkFunc0<Classes::fl::Math, 17, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
    void* self = obj.value.VObj[0];
    UnboxArgV0_double a(vm, result);
    Scaleform_GFx_AS3_ThunkFunc0_Method_Math((char*)self + Scaleform_GFx_AS3_ThunkFunc0_Method_Math_at_8, &a.r);
    if (!a.vm->HandleException)
    {
        Value::VU v;
        v.NValue = a.r;
        Value& res = *a.result;
        uint32_t f = res.Flags;
        res.value.NValue = v.NValue;
        res.Flags = (f & 0xffffffe4) | 4;
        res.value = v;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc0_Func_Math

// @f4 0x1421594f0  Scaleform/gfx/as3/obj/as3_obj_uint.cpp:169
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_uint_toStringProto {
// src: PC_PDB_2019 0x1421594f0
namespace Scaleform { namespace GFx {

class ASString { public: void* pNode; };

namespace AS3 {

struct ThunkInfo;
class Object;

class Class
{
public:
    Object& GetPrototype();
};

namespace Classes { namespace fl { class int_; class uint; } }

struct StringManagerHolder
{
    char pad[0x78];
    ASString Builtin; // +0x78
};

class VM
{
public:
    void* vtbl;
    void* pad08;
    StringManagerHolder* pStrings; // +0x10
    Classes::fl::uint& GetClassUInt() const;
};

class Value
{
public:
    unsigned int Flags;
    void* Bonus;
    Object* pObj;
    void* pad18;
    unsigned int GetKind() const { return Flags & 0x1f; }
    bool IsObject() const { switch (GetKind()) { case 12: case 13: case 14: case 15: return true; default: break; } return false; }
    Object* GetObject() const { return pObj; }
    void Assign(const ASString& v);
};

namespace InstanceTraits { namespace fl {
class uint
{
public:
    static void AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
    static void toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

void uint::toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    if (_this.IsObject() && _this.GetObject() == &((Class&)vm.GetClassUInt()).GetPrototype())
        result.Assign(vm.pStrings->Builtin);
    else
        AS3toString(ti, vm, _this, result, argc, argv);
}
} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_uint_toStringProto

// @f4 0x142159590  Scaleform/gfx/as3/obj/as3_obj_uint.cpp:179
void Scaleform_GFx_AS3_InstanceTraits_fl_uint_toStringProto();

void Scaleform_GFx_AS3_InstanceTraits_fl_uint_toLocaleStringProto(void)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_uint_toStringProto();
    return;
}

// @f4 0x1421595a0  Scaleform/gfx/as3/obj/as3_obj_object.cpp:64
namespace ns_Scaleform_GFx_AS3_Instances_fl_Object_AS3isPrototypeOf {
// src: PC_PDB_2019 0x1421595a0

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned long m_pad[6];
    unsigned long m_refcount;
    void ReleaseNode();
    void Release() { if (--m_refcount == 0) ReleaseNode(); }
};

namespace AS3 {

struct ThunkInfo { char pad[48]; };

class Value {
public:
    enum { kindMask = 0x1f };
    unsigned int Flags;
    unsigned char pad04[4];
    unsigned long long Bonus;
    union { unsigned long long q[2]; } value;

    unsigned int GetKind() const { return Flags & kindMask; }
    bool IsNullish() const {
        unsigned int k = GetKind();
        return k == 0 || (((k - 12) <= 3 || k == 10) && value.q[0] == 0);
    }
    void SetBool(bool b);
};

class Object {};
class Traits;
class Class {
public:
    Object& GetPrototype();
};
class Traits {
public:
    Class& GetConstructor();
    Traits* GetParent() const { return pParent; }
    char pad0[0x90];
    Traits* pParent;
};

class VM {
public:
    enum ErrorID {
        eConvertNullToObjectError = 1009,
        eWrongArgumentCountError = 1063
    };
    class Error {
    public:
        int ID;
        ASStringNode* m_node;
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { m_node->Release(); }
    };
    Traits& GetValueTraits(Value const& v) const throw();
    void ThrowUninitializedError(Error const& e) throw();
};

extern "C" Class* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(Traits* tr) throw();
extern "C" void Scaleform_GFx_AS3_VM_ThrowArgumentError(VM* vm, VM::Error const& e) throw();

namespace Instances {
namespace fl {

class Object {
public:
    static void AS3isPrototypeOf(ThunkInfo const& ti, VM& vm, Value const& _this,
                                 Value& result, unsigned int argc, Value const* argv);
};

void Object::AS3isPrototypeOf(ThunkInfo const& ti, VM& vm, Value const& _this,
                              Value& result, unsigned int argc, Value const* argv)
{
    (void)ti;
    if (_this.IsNullish()) {
        vm.ThrowUninitializedError(VM::Error(VM::eConvertNullToObjectError, vm));
        return;
    }
    if (argc < 1) {
        Scaleform_GFx_AS3_VM_ThrowArgumentError(&vm, VM::Error(VM::eWrongArgumentCountError, vm));
        return;
    }
    Value const& arg = argv[0];
    if (arg.IsNullish()) {
        result.SetBool(false);
        return;
    }
    void* proto = (void*)_this.value.q[0];
    Traits* tr = &vm.GetValueTraits(arg);
    for (;;) {
        if (!tr) {
            result.SetBool(false);
            return;
        }
        Class* cls = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All_2(tr);
        if ((void*)&cls->GetPrototype() == proto) {
            result.SetBool(true);
            return;
        }
        tr = tr->GetParent();
    }
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Object_AS3isPrototypeOf

// @f4 0x1421596d0  Scaleform/gfx/as3/obj/as3_obj_uint.cpp:185
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_uint_valueOfProto {
// src: PC_PDB_2019 0x1421596d0

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(void* obj);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;
class Object;
class Class;

extern "C" Class* Scaleform_GFx_AS3_VM_GetClassUInt(VM*);

class Value {
public:
    enum { kindMask = 0x1f };

    unsigned int Flags;              // +0x00
    unsigned char pad04[4];
    unsigned long long Bonus;        // +0x08
    union VU {
        unsigned int UInt;
        unsigned long long q[2];
    } value;                         // +0x10, 16 bytes

    void Release() {
        int kind = (int)(Flags & kindMask);
        if (kind > 9) {
            unsigned int hi = Flags >> 9;
            unsigned char bit = (unsigned char)(hi & 1);
            if (bit != 0) ReleaseWeakRef();
            else Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }

private:
    void ReleaseWeakRef();  // ?ReleaseWeakRef@Value@AS3@GFx@Scaleform@@AEAAXXZ
};

class Class {
public:
    Object& GetPrototype();  // ?GetPrototype@Class@AS3@GFx@Scaleform@@QEAAAEAVObject@234@XZ
};

namespace InstanceTraits {
namespace fl {

class uint {
public:
    static void valueOfProto(const ThunkInfo& ti, VM& vm, const Value& self,
                             Value& result, unsigned int argc, const Value* argv);
    static void AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& self,
                           Value& result, unsigned int argc, const Value* argv);
};

void uint::valueOfProto(const ThunkInfo& ti, VM& vm, const Value& _this,
                        Value& result, unsigned int argc, const Value* argv)
{
    unsigned int kind = _this.Flags & 0x1f;
    switch (kind) {
    case 12: case 13: case 14: case 15: break;
    default: goto fallback;
    }
    {
        unsigned long long proto = _this.value.q[0];
        if (proto != (unsigned long long)&Scaleform_GFx_AS3_VM_GetClassUInt(&vm)->GetPrototype())
            goto fallback;
    }
    result.Release();
    result.Flags = (result.Flags & ~0x1fu) | 3u;
    {
        Value::VU v;
        v.UInt = 0;
        result.value = v;
    }
    return;
fallback:
    AS3valueOf(ti, vm, _this, result, argc, argv);
}

} // namespace fl
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_uint_valueOfProto

// @f4 0x1421597a0  Scaleform/gfx/as3/obj/as3_obj_number.cpp:197
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Number_toStringProto {
namespace Scaleform { namespace GFx {

class ASString { public: void* pNode; };

namespace AS3 {

struct ThunkInfo { char data[0x30]; };

class Object;

class Class
{
public:
    Object& GetPrototype();
};

class StringManager
{
public:
    char pad00[0x78];
    ASString NumberString;      // 0x78
};

class Value
{
public:
    void Assign(const ASString& str);

    uint32_t Flags;             // 0x00
    char pad04[0xc];
    Object* pObject;            // 0x10
    char pad18[8];
};

class VM
{
public:
    virtual ~VM();
    char pad08[8];
    StringManager* StringManagerRef;    // 0x10
};

extern Class* Scaleform_GFx_AS3_VM_GetClassNumber(VM* vm);

namespace InstanceTraits { namespace fl {

class Number
{
public:
    static void toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
    static void AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1421597a0
void Number::toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    unsigned int kind = _this.Flags & 0x1f;
    if (kind >= 12 && kind <= 15) {
        Object* obj = _this.pObject;
        if (obj == &Scaleform_GFx_AS3_VM_GetClassNumber(&vm)->GetPrototype()) {
            result.Assign(vm.StringManagerRef->NumberString);
            return;
        }
    }
    AS3toString(ti, vm, _this, result, argc, argv);
}
} }

} } }
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Number_toStringProto

// @f4 0x142159970  Scaleform/gfx/as3/obj/as3_obj_number.cpp:207
void Scaleform_GFx_AS3_InstanceTraits_fl_Number_toStringProto();

void Scaleform_GFx_AS3_InstanceTraits_fl_Number_toLocaleStringProto(void)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Number_toStringProto();
    return;
}

// @f4 0x142159ca0  Scaleform/gfx/as3/obj/as3_obj_object.cpp:189
void Scaleform_GFx_AS3_Instances_fl_Object_AS3hasOwnProperty();

void Scaleform_GFx_AS3_Instances_fl_Object_hasOwnPropertyProto(void)
{
    Scaleform_GFx_AS3_Instances_fl_Object_AS3hasOwnProperty();
    return;
}

// @f4 0x142159f00  Scaleform/gfx/as3/obj/as3_obj_object.cpp:196
void Scaleform_GFx_AS3_Instances_fl_Object_AS3propertyIsEnumerable();

void Scaleform_GFx_AS3_Instances_fl_Object_propertyIsEnumerableProto(void)
{
    Scaleform_GFx_AS3_Instances_fl_Object_AS3propertyIsEnumerable();
    return;
}

// @f4 0x14215a380  Scaleform/gfx/as3/obj/as3_obj_object.cpp:253
void Scaleform_GFx_AS3_Instances_fl_Object_AS3isPrototypeOf();

void Scaleform_GFx_AS3_Instances_fl_Object_isPrototypeOfProto(void)
{
    Scaleform_GFx_AS3_Instances_fl_Object_AS3isPrototypeOf();
    return;
}

// @f4 0x14215a5a0  Scaleform/gfx/as3/obj/as3_obj_object.cpp:338
void Scaleform_GFx_AS3_Instances_fl_Object_toStringProto();

void Scaleform_GFx_AS3_Instances_fl_Object_toLocaleStringProto(void)
{
    Scaleform_GFx_AS3_Instances_fl_Object_toStringProto();
    return;
}

// @f4 0x14215a5b0  Scaleform/gfx/as3/obj/as3_obj_object.cpp:345
void Scaleform_GFx_AS3_Value_Assign_AS3_All(void* a, void* b);

void Scaleform_GFx_AS3_Instances_fl_Object_valueOfProto(void* unused1, void* unused2, void* _this, void* result)
{
    Scaleform_GFx_AS3_Value_Assign_AS3_All(result, _this);
}

// @f4 0x14215a7e0  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_ThunkFunction {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_ThunkFunction_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_ThunkFunction)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_ThunkFunction(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_ThunkFunction(Scaleform_GFx_AS3_ThunkFunc2_Method_ThunkFunction_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_ThunkFunction

// @f4 0x14215a8f0  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1789
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_toLocaleStringProto {
struct LocalRefCounted;

struct RefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};

struct Value {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* Scaleform_GFx_AS3_Instances_fl_Array_ToLocaleStringInternal(void* source, RefCounted** out);
void Scaleform_GFx_AS3_Value_Assign_ASString(void* context, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted*);

void Scaleform_GFx_AS3_Instances_fl_Array_toLocaleStringProto(void* ti, void* vm, Value* source, void* result)
{
    RefCounted* local;
    void* value = Scaleform_GFx_AS3_Instances_fl_Array_ToLocaleStringInternal(source->unk10, &local);
    Scaleform_GFx_AS3_Value_Assign_ASString(result, value);
    RefCounted* object = local;
    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((LocalRefCounted*)object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_toLocaleStringProto

// @f4 0x14215a930  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1801
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_toStringProto {
struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* data;
};

struct LocalRefCounted {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;
};

void* Scaleform_GFx_AS3_Instances_fl_Array_ToStringInternal(void* first, LocalRefCounted** outObject, uint8_t* source);
void Scaleform_GFx_AS3_Value_Assign_ASString(void* target, void* result);
void Scaleform_GFx_ASStringNode_ReleaseNode(LocalRefCounted* object);

void Scaleform_GFx_AS3_Instances_fl_Array_toStringProto(void* ti, Context* second, Context* _this, void* target)
{
    LocalRefCounted* object;
    void* result = Scaleform_GFx_AS3_Instances_fl_Array_ToStringInternal(_this->data, &object, second->data + 0x70);
    Scaleform_GFx_AS3_Value_Assign_ASString(target, result);
    LocalRefCounted* obj = object;
    if (--obj->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(obj);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_toStringProto

// @f4 0x14215ad40  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_String_0 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_String_0_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_String_0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_String_0(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_String_0(Scaleform_GFx_AS3_ThunkFunc2_Method_String_0_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_String_0

// @f4 0x14215b470  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1917
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_toStringProto {
struct Object
{
    uint8_t unk00[0x18];
    uint32_t refCount;
};

struct XMLSupport
{
    virtual void* unk00();
    virtual void* unk08();
    virtual void* unk10();
    virtual void* unk18();
    virtual void* unk20();
    virtual void* unk28();
    virtual void* unk30();
    virtual void* unk38();
    virtual void* unk40();
    virtual void* unk48();
    virtual void* unk50();
    virtual void* unk58();
    virtual void* unk60();
    virtual void* unk68();
};

struct StringManager
{
    Object* object;
};

struct VM
{
    uint8_t unk00[0x10];
    StringManager* field10;
    uint8_t unk18[0x20];
    XMLSupport* field38;
};

struct Value
{
    uint32_t flags;
    uint8_t unk04[0x0c];
    void* field10;

    bool IsObject() const
    {
        uint32_t t = flags & 0x1f;
        return t == 12 || t == 13 || t == 14 || t == 15;
    }
};

struct Scratch
{
    void* unk00;
    void* object;
};

struct ASString
{
    Object* node;
    ASString(const StringManager& s)
    {
        node = s.object;
        ++node->refCount;
    }
};

extern "C" void* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void*);
extern "C" void* Scaleform_GFx_AS3_Class_GetPrototype(void*);
extern "C" bool Scaleform_GFx_AS3_IsXMLListObject_Object(void*);
extern "C" void Scaleform_GFx_AS3_Instances_fl_XMLList_AS3toString(void*, ASString*);
extern "C" void Scaleform_GFx_AS3_Value_Assign_ASString(void*, const void*);
extern "C" void* Scaleform_GFx_AS3_VM_Error_ctor(Scratch*, uint32_t, VM*);
extern "C" void Scaleform_GFx_AS3_VM_ThrowTypeError(VM*, void*);
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(Object*);

void Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_toStringProto(void* ti, VM* vm, Value* _this, void* sink)
{
    if (_this->IsObject())
    {
        void* p = vm->field38->unk68();
        void* q = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(p);
        void* held = _this->field10;
        void* r = Scaleform_GFx_AS3_Class_GetPrototype(q);
        if (held == r)
        {
            Scaleform_GFx_AS3_Value_Assign_ASString(sink, vm->field10);
            return;
        }
    }

    Object* object;
    if (_this->IsObject() && Scaleform_GFx_AS3_IsXMLListObject_Object(_this->field10))
    {
        StringManager* slot = vm->field10;
        void* arg = (&_this->field10)[0];
        ASString str(*slot);
        Scaleform_GFx_AS3_Instances_fl_XMLList_AS3toString(arg, &str);
        Scaleform_GFx_AS3_Value_Assign_ASString(sink, &str);
        object = str.node;
    }
    else
    {
        Scratch scratch;
        void* result = Scaleform_GFx_AS3_VM_Error_ctor(&scratch, 0x3ec, vm);
        Scaleform_GFx_AS3_VM_ThrowTypeError(vm, result);
        object = (Object*)scratch.object;
    }

    if (--object->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(object);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_toStringProto

// @f4 0x14215bdb0  Scaleform/gfx/as3/as3_marshalling.h:2636
namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Array_ulong {
namespace Scaleform { namespace GFx { namespace AS3 {
struct ThunkInfo;
class CheckResult { public: bool ok; };
class Value {
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    unsigned long Flags; void* bonus; void* pad0; Value* v;
};
class VM { public: char pad[0xa8]; bool HandleException; bool IsException() const { return HandleException; } };
namespace Instances { namespace fl { class Array { public: char pad[8]; }; } }
}}}
using namespace Scaleform::GFx::AS3;

extern void (*Scaleform_GFx_AS3_ThunkFunc1_Method_Array_ulong)(void* self, Value& result, unsigned long a0);
extern int Scaleform_GFx_AS3_ThunkFunc1_Method_Array_ulong_at_8;

namespace Scaleform { namespace GFx { namespace AS3 {
template <class T, unsigned N, class R, class A0> struct ThunkFunc1 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
// src: PC_PDB_2019 0x14215bdb0
template <> void ThunkFunc1<Instances::fl::Array, 1, const Value, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    char* self = (char*)(*(void**)((char*)&obj + 0x10));
    struct Args { VM& vm; Value& result; unsigned long a0; Args(VM& v, Value& r) : vm(v), result(r), a0(0) {} } args(vm, result);
    if (argc > 0)
        argv[0].Convert2UInt32(args.a0);
    if (!vm.IsException())
        Scaleform_GFx_AS3_ThunkFunc1_Method_Array_ulong(self + Scaleform_GFx_AS3_ThunkFunc1_Method_Array_ulong_at_8, args.result, args.a0);
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc1_Func_Array_ulong

// @f4 0x14215bf20  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:432
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_prefixGet {
struct Value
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
};


struct VM
{
    uint8_t pad0[0x720];
};

struct ASStringNode
{
    uint8_t pad0[0x18];
    uint32_t refCount;
};

struct VMError
{
    uint8_t pad0[0x08];
    ASStringNode* node;
};

enum ErrorID : int
{
    ERROR_ID_3EC = 0x3ec
};

VMError* Scaleform_GFx_AS3_VM_Error_ctor(VMError* error, ErrorID id, VM& vm);
void Scaleform_GFx_AS3_VM_ThrowTypeError(VM& vm, const VMError& error);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
void Scaleform_GFx_AS3_Value_Assign_AS3_All(Value& result, const Value& value);

// src: PC_PDB_2019 0x14215bf20
void Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_prefixGet(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    unsigned int flags = *(const unsigned int*)&_this;
    if ((flags & 0x1f) != 0xb)
    {
        VMError error;
        VMError* created = Scaleform_GFx_AS3_VM_Error_ctor(&error, ERROR_ID_3EC, vm);
        Scaleform_GFx_AS3_VM_ThrowTypeError(vm, *created);
        ASStringNode* node = error.node;
        if (--node->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(node);
        return;
    }

    const Value* source = *(const Value**)((const uint8_t*)&_this + 0x10);
    Scaleform_GFx_AS3_Value_Assign_AS3_All(result, *(const Value*)((const uint8_t*)source + 0x48));
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_prefixGet

// @f4 0x14215c070  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:444
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_uriGet {
struct RefCounted;

struct LocalRefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct Handle
{
    uint64_t unk00;
    LocalRefCounted* ptr;
};

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

void* Scaleform_GFx_AS3_VM_Error_ctor(Handle* out, int tag, void* context);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void* target, void* value);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);
void Scaleform_GFx_AS3_Value_Assign_ASString(void* target, void* value);

void Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_uriGet(void* ti, void* vm, Value* _this, void* result)
{
    if ((_this->flags & 0x1F) != 0x0B)
    {
        Handle handle;
        void* value = Scaleform_GFx_AS3_VM_Error_ctor(&handle, 0x3EC, vm);
        Scaleform_GFx_AS3_VM_ThrowTypeError(vm, value);

        LocalRefCounted* ref = handle.ptr;
        if (--ref->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)ref);
        return;
    }

    void* payload = (uint8_t*)_this->unk10 + 0x38;
    Scaleform_GFx_AS3_Value_Assign_ASString(result, payload);
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_uriGet

// @f4 0x14215c0d0  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:456
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_AS3valueOf {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    void ReleaseNode() throw();
    char pad[0x18];
    int RefCount;       // 0x18
};

class ASString
{
public:
    ~ASString() throw() { ASStringNode* node = pNode; if (--node->RefCount == 0) node->ReleaseNode(); }
    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;
class Value;

class VM
{
public:
    enum ErrorID { eConvertToNamespaceError = 0x3ec };

    class Error
    {
    public:
        Error(ErrorID id, VM& vm) throw();
        ~Error() throw() { ASStringNode* node = Message; if (--node->RefCount == 0) node->ReleaseNode(); }
        ErrorID Id;                 // 0x00
        ASStringNode* Message;      // 0x08
    };

    void ThrowUninitializedError(const Error& err) throw();
};

struct NamespaceObj
{
    char pad[0x38];
    ASString Uri;                   // 0x38
};

class Value
{
public:
    enum { kNamespace = 11 };
    void Assign(const ASString& s) throw();
    unsigned long Flags;            // 0
    unsigned long Bonus[2];         // 8
    NamespaceObj* pObject;          // 0x10
    long long pad[1];
};

namespace InstanceTraits {
namespace fl {

class Namespace
{
public:
    static void AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x14215c0d0
void Namespace::AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    if ((_this.Flags & 0x1f) != Value::kNamespace) {
        vm.ThrowUninitializedError(VM::Error(VM::eConvertToNamespaceError, vm));
        return;
    }
    result.Assign(_this.pObject->Uri);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_AS3valueOf

// @f4 0x14215c130  Scaleform/gfx/as3/as3_marshalling.h:1402
namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Array_2 {
extern "C" int32_t Scaleform_GFx_AS3_ThunkFunc2_Method_Array_2_at_8;
extern "C" void (*Scaleform_GFx_AS3_ThunkFunc2_Method_Array_2)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Value
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void Scaleform_GFx_AS3_ThunkFunc2_Func_Array_2(uint64_t first, uint64_t second, Value* obj, uint64_t result, uint32_t argc, uint64_t argv)
{
    Scaleform_GFx_AS3_ThunkFunc2_Method_Array_2(Scaleform_GFx_AS3_ThunkFunc2_Method_Array_2_at_8 + obj->unknown010, result, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_ThunkFunc2_Func_Array_2

// @f4 0x14215c150  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:480
void Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_toStringProto();

void Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_valueOfProto(void)
{
    Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_toStringProto();
    return;
}

// @f4 0x14215c230  Scaleform/gfx/as3/obj/as3_obj_boolean.cpp:61
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_AS3toString {
// src: PC_PDB_2019 0x14215c230

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    char pad00[0x18];
    unsigned int RefCount;

    void ReleaseNode();
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ~ASString() {
        pNode->Release();
    }
};

namespace AS3 {

enum BuiltinType {
    Builtin_empty = 0,
    Builtin_undefined = 1,
    Builtin_null = 2,
    Builtin_void = 3,
    Builtin_true = 4,
    Builtin_false = 5
};

class StringManager {
public:
    ASString Builtins[65];

    const ASString& GetBuiltin(BuiltinType b) const {
        return Builtins[b];
    }
};

class VM {
public:
    enum ErrorID {
        eInvokeOnIncompatibleObjectError = 0x3ec
    };

    class Error {
    public:
        ErrorID ID;
        ASString Message;

        Error(ErrorID id, VM& vm) throw();
    };

    void* vtable;
    char pad08[8];
    StringManager& StringManagerRef;

    StringManager& GetStringManager() const {
        return StringManagerRef;
    }

    void ThrowUninitializedError(const Error& err) throw();
};

struct ThunkInfo;

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1
    };
    enum {
        kindMask = 0x1f
    };

    uint32_t Flags;
    uint32_t pad04;
    uint64_t Bonus;
    union {
        bool VBool;
        void* VObj;
        uint64_t dummy[2];
    } value;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & kindMask);
    }
    bool AsBool() const {
        return value.VBool;
    }

    void Assign(const ASString& v);
};

namespace InstanceTraits {
namespace fl {

class Boolean {
public:
    static void AS3toString(
        ThunkInfo const& ti,
        VM& vm,
        Value const& _this,
        Value& result,
        unsigned int argc,
        Value const* argv);
};

void Boolean::AS3toString(
    ThunkInfo const& ti,
    VM& vm,
    Value const& _this,
    Value& result,
    unsigned int argc,
    Value const* argv)
{
    if (_this.GetKind() != Value::kBoolean) {
        vm.ThrowUninitializedError(VM::Error((VM::ErrorID)0x3ec, vm));
        return;
    }

    result.Assign(vm.GetStringManager().GetBuiltin(_this.AsBool() ? Builtin_true : Builtin_false));
}

} // namespace fl
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_AS3toString

// @f4 0x14215c550  Scaleform/gfx/as3/obj/as3_obj_boolean.cpp:95
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_valueOfProto {
struct Class;
struct LocalVM;

struct StringNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
    uint32_t unk1c;
};

union VU {
    uint8_t boolean;
    void* object;
    uint64_t words[2];
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    VU data;
};

struct Error {
    uint64_t unk00;
    StringNode* node;
};

struct Handle;
struct RefCounted;
struct TaskState;

extern "C" {
Class* Scaleform_GFx_AS3_VM_GetClassBoolean(LocalVM* vm);
void* Scaleform_GFx_AS3_Class_GetPrototype(Class* cls);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(TaskState*, void*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(TaskState*, void*);
}

void* Scaleform_GFx_AS3_VM_Error_ctor(Handle*, int, void*);
void Scaleform_GFx_AS3_VM_ThrowTypeError(void*, void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);
void Scaleform_GFx_AS3_Value_Assign_AS3_All(void*, void*);

// src: PC_PDB_2019 0x14215c550
extern "C" void Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_valueOfProto(void* ti, LocalVM* vm, Value* _this, Value* result, uint32_t argc, void* argv)
{
    uint32_t kind = _this->flags & 0x1f;
    if (kind >= 12u && kind <= 15u)
    {
        void* object = _this->data.object;
        Class* cls = Scaleform_GFx_AS3_VM_GetClassBoolean(vm);
        void* prototype = Scaleform_GFx_AS3_Class_GetPrototype(cls);
        if (object == prototype)
        {
            uint32_t oldFlags = result->flags;
            int32_t lowKind = (int32_t)(oldFlags & 0x1f);
            if (lowKind > 9)
            {
                uint8_t weakBit = (uint8_t)(oldFlags >> 9) & 1;
                if (weakBit != 0)
                    ((void(*)(Value*))Scaleform_GFx_AS3_Value_ReleaseWeakRef)(result);
                else
                    ((void(*)(Value*))Scaleform_GFx_AS3_Value_ReleaseInternal)(result);
            }
            result->flags &= ~0x1fu;
            result->flags |= 1u;
            VU temp;
            temp.boolean = 0;
            result->data = temp;
            return;
        }
    }

    if ((_this->flags & 0x1f) != 1)
    {
        Error error;
        void* err = Scaleform_GFx_AS3_VM_Error_ctor((Handle*)&error, 0x3ec, vm);
        Scaleform_GFx_AS3_VM_ThrowTypeError(vm, err);
        StringNode* node = error.node;
        if (--node->refCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)node);
    }
    else
    {
        Scaleform_GFx_AS3_Value_Assign_AS3_All(result, _this);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_valueOfProto

// @f4 0x14215c960  Scaleform/gfx/as3/as3_value.h:396
namespace ns_Scaleform_GFx_AS3_Value_ctor_Object_SPtr {
struct Value;
struct Object2;

struct Value
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Value*, void*);

void* Scaleform_GFx_AS3_Value_ctor_Object_SPtr(Value* apArg1, Object2* v)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_Object_SPtr

// @f4 0x14215c9b0  Scaleform/gfx/as3/as3_value.h:396
namespace ns_Scaleform_GFx_AS3_Value_ctor_XML_SPtr {
struct Value;
struct Object2;

struct Value
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Value*, void*);

void* Scaleform_GFx_AS3_Value_ctor_XML_SPtr(Value* apArg1, Object2* v)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_XML_SPtr

// @f4 0x14215c9e0  Scaleform/gfx/as3/as3_value.h:492
namespace ns_Scaleform_GFx_AS3_Value_ctor_XML_Pickable {
struct Value;

struct Value
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void Scaleform_GFx_AS3_Value_PickUnsafe_Object(Value*);

void* Scaleform_GFx_AS3_Value_ctor_XML_Pickable(Value* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    Scaleform_GFx_AS3_Value_PickUnsafe_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_XML_Pickable

// @f4 0x14215ca20  Scaleform/gfx/as3/as3_value.h:396
namespace ns_Scaleform_GFx_AS3_Value_ctor_XMLElement_SPtr {
struct Value;
struct Object2;

struct Value
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Value*, void*);

void* Scaleform_GFx_AS3_Value_ctor_XMLElement_SPtr(Value* apArg1, Object2* v)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_XMLElement_SPtr

// @f4 0x14215ca50  Scaleform/gfx/as3/as3_value.h:396
namespace ns_Scaleform_GFx_AS3_Value_ctor_XMLList_SPtr {
struct Value;
struct Object2;

struct Value
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(Value*, void*);

void* Scaleform_GFx_AS3_Value_ctor_XMLList_SPtr(Value* apArg1, Object2* v)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    Scaleform_GFx_AS3_Value_AssignUnsafe_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_XMLList_SPtr

// @f4 0x14215ca80  Scaleform/gfx/as3/as3_value.h:492
namespace ns_Scaleform_GFx_AS3_Value_ctor_XMLList_Pickable {
struct Value;

struct Value
{
    int Flags; // +0x0
    uint8_t pad4[0x4];
    void* Bonus; // +0x8
};

void Scaleform_GFx_AS3_Value_PickUnsafe_Object(Value*);

void* Scaleform_GFx_AS3_Value_ctor_XMLList_Pickable(Value* apArg1)
{
    apArg1->Flags = 0;
    apArg1->Bonus = 0;
    Scaleform_GFx_AS3_Value_PickUnsafe_Object(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_XMLList_Pickable

// @f4 0x14215cac0  Scaleform/gfx/as3/as3_value.h:655
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Array_SPtr {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_Assign_Object(void*, void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Array_SPtr(void* apArg1, Object* v)
{
    Scaleform_GFx_AS3_Value_Assign_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Array_SPtr

// @f4 0x14215cae0  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_fl_Array(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14215cb00  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Catch(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14215cb20  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Date(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14215cb40  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Domain(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14215cb60  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Error(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14215cb80  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_FunctionBase {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* pV;                                  // +0x00
};

namespace GFx
{
namespace AS3
{
namespace Instances
{
class FunctionBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
};
}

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
        int iValue;
        char m_bytes[16];
    };

    template <class T>
    Value& operator=(Scaleform::Pickable<T> v);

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

// src: PC_PDB_2019 0x14215cb80
template <class T>
Scaleform::GFx::AS3::Value& Scaleform::GFx::AS3::Value::operator=(Scaleform::Pickable<T> v)
{
    T* pValue = v.pV;
    if ((Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags &= 0xffffffee;
    Flags |= 0xe;
    VU temp;
    temp.pObject = pValue;
    value = temp;
    return *this;
}

template Scaleform::GFx::AS3::Value& Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::FunctionBase>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::FunctionBase>);
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_FunctionBase

// @f4 0x14215cbe0  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_fl_Namespace_Pickable {
namespace Scaleform {
template <class T> struct Pickable { T* pV; };
namespace GFx {
namespace AS3 {
namespace Instances { namespace fl { class Namespace; } }

class Value
{
public:
    struct VU { void* p; void* q; VU() {} template <class T> VU(T* v) { p = v; } };
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;

    bool IsWeakRef() const throw() { return (Flags >> 9) & 1; }
    void Scaleform_GFx_AS3_Value_ReleaseInternal() throw();
    template <class T> Value& operator=(Pickable<T> v);
private:
    void ReleaseWeakRef() throw();
};

// src: PC_PDB_2019 0x14215cbe0
template <>
Value& Value::operator=<Instances::fl::Namespace>(Pickable<Instances::fl::Namespace> v)
{
    Instances::fl::Namespace* pNew = v.pV;
    if ((int)(Flags & 0x1f) > 9)
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal();
    }
    Flags = (Flags & ~0x14u) | 0xb;
    value = VU(pNew);
    return *this;
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_fl_Namespace_Pickable

// @f4 0x14215cc40  Scaleform/gfx/as3/as3_value.h:655
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Object_SPtr {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_Assign_Object(void*, void*);

void* Scaleform_GFx_AS3_Value_operator_assign_Object_SPtr(void* apArg1, Object* v)
{
    Scaleform_GFx_AS3_Value_Assign_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_Object_SPtr

// @f4 0x14215cc60  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_QName(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14215cc80  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_RegExp(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14215cca0  Scaleform/gfx/as3/as3_value.h:712
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_ThunkFunction {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* pV;                                  // +0x00
};

namespace GFx
{
namespace AS3
{
namespace Instances
{
class FunctionBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
};

class ThunkFunction : public FunctionBase
{
};
}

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
        int iValue;
        char m_bytes[16];
    };

    template <class T>
    Value& operator=(Scaleform::Pickable<T> v);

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

// src: PC_PDB_2019 0x14215cca0
template <class T>
Scaleform::GFx::AS3::Value& Scaleform::GFx::AS3::Value::operator=(Scaleform::Pickable<T> v)
{
    T* pValue = v.pV;
    if ((Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags &= 0xffffffef;
    Flags |= 0xf;
    VU temp;
    temp.pObject = pValue;
    value = temp;
    return *this;
}

template Scaleform::GFx::AS3::Value& Scaleform::GFx::AS3::Value::operator=<Scaleform::GFx::AS3::Instances::ThunkFunction>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::ThunkFunction>);
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_ThunkFunction

// @f4 0x14215cd00  Scaleform/gfx/as3/as3_value.h:655
namespace ns_Scaleform_GFx_AS3_Value_operator_assign_XML_SPtr {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_GFx_AS3_Value_Assign_Object(void*, void*);

void* Scaleform_GFx_AS3_Value_operator_assign_XML_SPtr(void* apArg1, Object* v)
{
    Scaleform_GFx_AS3_Value_Assign_Object(apArg1, v->m0);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_operator_assign_XML_SPtr

// @f4 0x14215cd20  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_fl_XML(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14215cd40  Scaleform/gfx/as3/as3_value.h:712
void Scaleform_GFx_AS3_Value_Pick_Object(void*);

void* Scaleform_GFx_AS3_Value_operator_assign_XMLText(void* apArg1)
{
    Scaleform_GFx_AS3_Value_Pick_Object(apArg1);
    return apArg1;
}

// @f4 0x14215cee0  Scaleform/kernel/sf_hash.h:283
// The hash value is derived from the namespace kind and a masked code word.
struct NSCode {
    unsigned char pad[0x1C];
    unsigned int code;
};

struct NSKey {
    unsigned char pad0[0x28];
    signed __int64 Kind : 4;
    unsigned __int64 IsInterface : 1;
    unsigned char pad1[0x38 - 0x30];
    NSCode* pCode;
};

extern "C" void Scaleform_HashSetBase_add_NamespaceInstanceFactory(void* thisPtr, void* pmemAddr, NSKey* const& key, unsigned __int64 hash);

void Scaleform_HashSetBase_Add_Namespace(void* thisPtr, void* pmemAddr, NSKey* const& key)
{
    NSKey* p = key;
    unsigned __int64 kindPart = (unsigned __int64)(unsigned int)p->Kind;
    unsigned __int64 codePart = (unsigned __int64)((p->pCode->code & 0xFFFFFFu) << 2);
    Scaleform_HashSetBase_add_NamespaceInstanceFactory(thisPtr, pmemAddr, key, kindPart ^ codePart);
}

// @f4 0x14215cf10  Scaleform/kernel/sf_hash.h:283
extern uint64_t Scaleform_String_BernsteinHashFunction(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_Obj_All(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_HashNode_GFx_AS3_AS3_Obj_All(uint64_t self,uint64_t pmemAddr,int64_t *key)
{
  uint64_t bernsteinHashFunction;
  int64_t value2;

  value2 = -1;
  do {
    value2 = value2 + 1;
  } while (*(char *)(*key + value2) != '\0');
  bernsteinHashFunction = Scaleform_String_BernsteinHashFunction((uint64_t)(*key), (uint64_t)(value2), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_Obj_All((uint64_t)(self), (uint64_t)(pmemAddr), (uint64_t)(key), (uint64_t)(bernsteinHashFunction));
  return;
}

// @f4 0x14215cfa0  Scaleform/kernel/sf_hash.h:933
namespace ns_Scaleform_HashSet_Add_Instances {
namespace Scaleform {

struct String
{
    static uint64_t BernsteinHashFunction(const void* data, uint64_t size, uint64_t seed);
};

namespace GFx { namespace AS3 {

struct ClassInfo;

namespace Instances { namespace fl {

struct ConstStringKey
{
    const char* pStr;
};

class ConstStringHashFn
{
public:
    uint64_t operator()(const ConstStringKey& key) const
    {
        const char* s = key.pStr;
        return String::BernsteinHashFunction(s, strlen(s), 5381);
    }
};

}}}}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF {};
    struct NodeAltHashF {};
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };
};

template <class T, int Id>
struct AllocatorGH {};

template <class T, class HashF>
class HashsetCachedNodeEntry {};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet;

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void* pTable;

private:
    friend class HashSet<C, HashF, AltHashF, Allocator, Entry>;
    template <class K>
    void add(void* pheapAddr, const K& key, uint64_t hashValue);
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    template <class K>
    void Add(const K& key);
};

typedef HashNode<GFx::AS3::Instances::fl::ConstStringKey, const GFx::AS3::ClassInfo*, GFx::AS3::Instances::fl::ConstStringHashFn> ClassNode;
typedef HashSet<ClassNode, ClassNode::NodeHashF, ClassNode::NodeAltHashF,
    AllocatorGH<GFx::AS3::Instances::fl::ConstStringKey, 328>, HashsetCachedNodeEntry<ClassNode, ClassNode::NodeHashF> > ClassHashSet;

// src: PC_PDB_2019 0x14215cfa0
template <>
template <>
void ClassHashSet::Add<ClassNode::NodeRef>(const ClassNode::NodeRef& key)
{
    this->add(this, key, GFx::AS3::Instances::fl::ConstStringHashFn()(*key.pFirst));
}

}
}   // namespace ns_Scaleform_HashSet_Add_Instances

// @f4 0x14215cff0  Scaleform/kernel/sf_hash.h:283
extern uint64_t Scaleform_String_BernsteinHashFunction(uint64_t, uint64_t, uint64_t);
extern void Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_Obj_All_2(uint64_t, uint64_t, uint64_t, uint64_t);

void Scaleform_HashSetBase_Add_HashNode_GFx_AS3_AS3_Obj_All_2(uint64_t self,uint64_t pmemAddr,uint64_t *key)
{
  uint64_t bernsteinHashFunction;
  int64_t value2;

  value2 = -1;
  do {
    value2 = value2 + 1;
  } while (*(char *)(*(int64_t *)*key + value2) != '\0');
  bernsteinHashFunction = Scaleform_String_BernsteinHashFunction((uint64_t)(*(int64_t *)*key), (uint64_t)(value2), (uint64_t)(0x1505));
  Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_Obj_All_2((uint64_t)(self), (uint64_t)(pmemAddr), (uint64_t)(key), (uint64_t)(bernsteinHashFunction));
  return;
}

// @f4 0x14215d090  Scaleform/kernel/sf_hash.h:283
namespace ns_Scaleform_HashSetBase_Add_AS3_Value_HashFunctor_AllocatorGH {
// src: PC_PDB_2019 0x14215d090
// Scaleform HashSetBase<AS3::Value>::Add: hashes the value and adds it to the set.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct HashFunctor
    {
        unsigned __int64 Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const Value& v) const;   // the value hash (not bound to its name)
        unsigned __int64 operator()(const Value& v) const { return Scaleform_GFx_AS3_Value_HashFunctor_operator_call(v); }
    };

    uint8_t data[0x20];
};
}
}

typedef GFx::AS3::Value AS3Value;

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;

        unsigned __int64 GetHash() const { return HashF()(*pFirst); }
    };

    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key);

private:
    template <class K>
    __int64 findIndexAlt(const K& key) const;

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

typedef HashsetCachedEntry<AS3Value, AS3Value::HashFunctor> ValueEntry;

template <>
template <>
void HashSetBase<AS3Value, AS3Value::HashFunctor, AS3Value::HashFunctor, AllocatorGH<AS3Value, 2>, ValueEntry>::Add<AS3Value>(
    void* pmemAddr, const AS3Value& key)
{
    const unsigned __int64 hashValue = AS3Value::HashFunctor()(key);
    add(pmemAddr, key, hashValue);
}
}
}   // namespace ns_Scaleform_HashSetBase_Add_AS3_Value_HashFunctor_AllocatorGH

// @f4 0x14215d1e0  Scaleform/gfx/as3/as3_vm.h:2400
namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_RegExp {
namespace Scaleform { namespace GFx { namespace AS3 {
class Object;
class Value;
class CheckResult {
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};
template <class T> class SPtr { public: T* pObject; };
namespace Instances { namespace fl { class RegExp; } }
class VM {
public:
    template <class T>
    CheckResult ConstructBuiltinObject(SPtr<T>& pobj, const char* gname, unsigned argc, const Value* argv);
private:
    CheckResult constructBuiltinObject(SPtr<Object>& pobj, const char* gname, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14215d1e0
template <>
CheckResult VM::ConstructBuiltinObject<Instances::fl::RegExp>(SPtr<Instances::fl::RegExp>& pobj, const char* gname, unsigned argc, const Value* argv) {
    return constructBuiltinObject(reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
}
}   // namespace ns_Scaleform_GFx_AS3_VM_ConstructBuiltinObject_RegExp

// @f4 0x14215d210  Scaleform/gfx/as3/as3_marshalling.h:1194
namespace ns_Scaleform_GFx_AS3_Convert_int_Scaleform_GFx_AS3_Value {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult
{
public:
    uint8_t unknown000;
};

class Value
{
public:
    CheckResult Convert2Int32(long& result) const;
};

}
}
}

void Scaleform_GFx_AS3_Convert_int_Scaleform_GFx_AS3_Value(int& to, const Scaleform::GFx::AS3::Value& from)
{
    long converted;
    if (from.Convert2Int32(converted).unknown000 != 0)
        to = converted;
}
}   // namespace ns_Scaleform_GFx_AS3_Convert_int_Scaleform_GFx_AS3_Value

// @f4 0x14215d240  Scaleform/gfx/as3/as3_marshalling.h:1209
void Scaleform_GFx_AS3_Value_Convert2Int32(void*, void*, void*);

void Scaleform_GFx_AS3_Convert_long_Scaleform_GFx_AS3_Value(void* apArg1, void* apArg2, void* apArg3)
{
    __int64 tmp;
    Scaleform_GFx_AS3_Value_Convert2Int32(apArg3, &tmp, apArg2);
}

// @f4 0x14215d260  Scaleform/gfx/as3/as3_marshalling.h:1209
void Scaleform_GFx_AS3_Value_Convert2UInt32(void*, void*, void*);

void Scaleform_GFx_AS3_Convert_unsigned_long_Scaleform_GFx_AS3_Value(void* apArg1, void* apArg2, void* apArg3)
{
    __int64 tmp;
    Scaleform_GFx_AS3_Value_Convert2UInt32(apArg3, &tmp, apArg2);
}

// @f4 0x14215d280  Scaleform/gfx/as3/as3_marshalling.h:1209
void Scaleform_GFx_AS3_Value_Convert2Number(void*, void*, void*);

void Scaleform_GFx_AS3_Convert_double_Scaleform_GFx_AS3_Value(void* apArg1, void* apArg2, void* apArg3)
{
    __int64 tmp;
    Scaleform_GFx_AS3_Value_Convert2Number(apArg3, &tmp, apArg2);
}

// @f4 0x14215d2a0  Scaleform/gfx/as3/as3_marshalling.h:1209
namespace ns_Scaleform_GFx_AS3_Convert_fl_utils {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_utils_ByteArrayTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            ReleaseInternal();
    }
    void ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_utils { class ByteArray; } }

template <class To, class From>
void Convert(VM& vm, To& to, const From& from);

// src: PC_PDB_2019 0x14215d2a0
template <>
void Convert<Instances::fl_utils::ByteArray*, Value>(VM& vm, Instances::fl_utils::ByteArray*& to, const Value& from)
{
    Value r;
    Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_utils_ByteArrayTI, r, from);
    to = (Instances::fl_utils::ByteArray*)r.object;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Convert_fl_utils

// @f4 0x14215d3c0  Scaleform/gfx/as3/as3_marshalling.h:1194
namespace ns_Scaleform_GFx_AS3_Convert_Scaleform_GFx_ASString_Scaleform_GFx_AS3_Value_AS3_Obj_All {
struct Value;
struct ASString;
struct ASStringNode;
struct ASStringManager;
struct Object5;

struct Value
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
};

struct ASString
{
    ASStringNode* m0; // +0x0
};

struct ASStringNode
{
    uint8_t pad0[0x8];
    ASStringManager* m8; // +0x8
    bool pad10[0x8];
    int m18; // +0x18
};

struct ASStringManager
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

struct Object5
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

void Scaleform_GFx_AS3_Value_Convert2String_ASString(Value*, void*, void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_AS3_Convert_Scaleform_GFx_ASString_Scaleform_GFx_AS3_Value(ASString* to, Value* apArg2, void* apArg3)
{
    __int64 tmp;
    if ((((unsigned int)((apArg2->m0 & 0x1f) - 0xc)) <= 3 || (apArg2->m0 & 0x1f) == 0xa) && apArg2->m10 == 0)
    {
        Object5* sub;
        sub = (Object5*)&to->m0->m8->m68;
        ++sub->m18;
        void* value3 = to->m0;
        if (--to->m0->m18 == 0)
        {
            Scaleform_GFx_ASStringNode_ReleaseNode(value3);
        }
        to->m0 = (ASStringNode*)sub;
        return;
    }
    Scaleform_GFx_AS3_Value_Convert2String_ASString(apArg2, &tmp, to);
}
}   // namespace ns_Scaleform_GFx_AS3_Convert_Scaleform_GFx_ASString_Scaleform_GFx_AS3_Value_AS3_Obj_All

// @f4 0x14215d430  Scaleform/gfx/as3/as3_marshalling.h:1209
namespace ns_Scaleform_GFx_AS3_Convert_Scaleform_GFx_ASString_Scaleform_GFx_AS3_Value_VM {
// src: PC_PDB_2019 0x14215d430
// Scaleform::GFx::AS3::Convert<ASString, Value> (Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp): a null object or string
// converts to the null string, anything else through Value::Convert2String.

namespace Scaleform { namespace GFx {

    class ASStringManager;

    // src: Scaleform GFx 4 (ASStringNode)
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

        const char* pData;              // 00
        ASStringManager* pManager;      // 08
        ASStringNode* pNextAlloc;       // 10
        unsigned int RefCount;          // 18
        unsigned int HashFlags;         // 1C
        unsigned int Size;              // 20
        ASStringNode* pLower;           // 28
    };

    // src: Scaleform GFx 4 (ASStringManager, reduced)
    class ASStringManager
    {
    public:
        char unk00[0x68];
        ASStringNode NullStringNode;    // 68
    };

    // src: Scaleform GFx 4 (ASConstString / ASString)
    class ASConstString
    {
    public:
        ASStringManager* GetManager() const { return pNode->pManager; }

    protected:
        void AssignNode(ASStringNode* pnode)
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        ASStringNode* pNode;    // 00
    };

    class ASString : public ASConstString
    {
    public:
        void SetNull() { AssignNode(&GetManager()->NullStringNode); }
        void SetNode(ASStringNode* pnode) { AssignNode(pnode); }
    };

namespace AS3 {

    class VM;

    // src: Scaleform GFx 4 (AS3::CheckResult)
    class CheckResult
    {
    public:
        CheckResult(bool result) : Result(result) {}

        bool Result;
    };

    // src: Scaleform GFx 4 (AS3::Value, reduced)
    class Value
    {
    public:
        enum KindType
        {
            kString = 10,
            kObject = 12,
            kClass = 13,
            kFunction = 14,
            kThunkFunction = 15
        };

        KindType GetKind() const { return (KindType)(Flags & 0x1f); }
        bool IsString() const { return GetKind() == kString; }
        bool IsObject() const { return (unsigned int)(GetKind() - kObject) <= kThunkFunction - kObject; }
        bool IsNull() const { return (IsObject() || IsString()) && pValue == 0; }

        CheckResult Convert2String(ASString& result) const;

        unsigned int Flags;     // 00
        void* Bonus;            // 08
        void* pValue;           // 10
        void* pValue2;          // 18
    };

    template <typename TO, typename FROM>
    void Convert(VM& vm, TO& to, const FROM& from);

    template <>
    void Convert<ASString, Value>(VM& vm, ASString& to, const Value& from)
    {
        if (from.IsNull())
            to.SetNull();
        else
            from.Convert2String(to);
    }

}
} }
}   // namespace ns_Scaleform_GFx_AS3_Convert_Scaleform_GFx_ASString_Scaleform_GFx_AS3_Value_VM

// @f4 0x14215d4a0  Scaleform/gfx/as3/as3_marshalling.h:1201
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_unsigned_long {
// src: PC_PDB_2019 0x14215d4a0

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    union Extra {
        unsigned long long _storage[1];
    } Bonus;
    union VU {
        unsigned long ul;
        unsigned long long _storage[2];
        VU() {}
        VU(unsigned long v) : ul(v) {}
    } value;
};

template<class T, class U>
void ConvertUnsafe(T& to, const U& from);

template<>
void ConvertUnsafe<Value, unsigned long>(Value& to, const unsigned long& from) {
    unsigned long v = from;
    unsigned long f = to.Flags;
    to.Flags = (f & 0xffffffe3ul) | 3ul;
    Value::VU tmp(v);
    to.value = tmp;
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_unsigned_long

// @f4 0x14215d4d0  Scaleform/gfx/as3/as3_marshalling.h:1201
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_double {
namespace Scaleform { namespace GFx { namespace AS3 {

struct Value
{
    // The value type and its detail bits live in Flags.
    enum
    {
        VUT_Mask    = 0x1B,
        VUT_Number  = 4
    };

    struct Extra
    {
        void*   Ptr;
    };

    union VU
    {
        double  N;
        int     I;
        void*   Ptr;
        struct { double First; double Second; } Pair;
    };

    unsigned long   Flags;
    Extra           Bonus;
    VU              value;
};

template<class T, class U>
void ConvertUnsafe(T& to, const U& from);

// src: PC_PDB_2019 0x14215d4d0
template<>
void ConvertUnsafe<Value, double>(Value& to, const double& from)
{
    Value::VU v;
    v.N = from;
    to.Flags = (to.Flags & ~Value::VUT_Mask) | Value::VUT_Number;
    to.value = v;
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_double

// @f4 0x14215d500  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Array(uint64_t to,uint64_t *from)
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

// @f4 0x14215d550  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Class(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Class(uint64_t to,uint64_t *from)
{
  uint64_t value1;

  value1 = *from;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  Scaleform_GFx_AS3_Value_AssignUnsafe_Class((uint64_t)(to), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal((uint64_t)(value1));
  return;
}

// @f4 0x14215d5a0  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Domain(uint64_t to,uint64_t *from)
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

// @f4 0x14215d5f0  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_Object(uint64_t to,uint64_t *from)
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

// @f4 0x14215d640  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_QName(uint64_t to,uint64_t *from)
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

// @f4 0x14215d690  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_XML(uint64_t to,uint64_t *from)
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

// @f4 0x14215d6e0  Scaleform/gfx/as3/as3_marshalling.h:1201
extern void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(uint64_t);

void Scaleform_GFx_AS3_ConvertUnsafe_XMLList(uint64_t to,uint64_t *from)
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

// @f4 0x14215d730  Scaleform/gfx/as3/as3_marshalling.h:1201
namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_bool {
struct Payload
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
};

struct Value
{
    uint32_t Flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

void Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_bool(Value* to, const Payload* from)
{
    uint8_t first = from->unk00;

    uint32_t flags = to->Flags;
    flags &= 0xffffffe1;
    flags |= 1;
    to->Flags = flags;

    uint64_t buffer[2];
    *reinterpret_cast<uint8_t*>(&buffer[0]) = first;

    to->unk10 = buffer[0];
    to->unk18 = buffer[1];
}
}   // namespace ns_Scaleform_GFx_AS3_ConvertUnsafe_Scaleform_GFx_AS3_Value_bool

// @f4 0x14215d780  Scaleform/gfx/as3/as3_marshalling.h:166
namespace ns_Scaleform_GFx_AS3_DefaultValue_Scaleform_GFx_AS3_Value {
struct Value;

const Value& Scaleform_GFx_AS3_Value_GetUndefined();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* value);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* value);

// A tagged script value: the low five flag bits hold the kind, bit 9 marks a weak reference.
struct Value
{
    struct Payload
    {
        void* first;
        void* second;
    };

    Value(const Value& other)
        : flags(other.flags), bonus(other.bonus), payload(other.payload)
    {
        other.AddRef();
    }

    int GetKind() const { return (int)(flags & 0x1f); }
    bool IsWeakRef() const { return ((flags >> 9) & 1) != 0; }

    // Kinds above 9 hold a counted reference.
    void AddRef() const
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                Scaleform_GFx_AS3_Value_AddRefWeakRef(this);
            else
                Scaleform_GFx_AS3_Value_AddRefInternal(this);
        }
    }

    unsigned int flags;
    void* bonus;
    Payload payload;
};

// Returns a copy of the shared undefined value.
Value Scaleform_GFx_AS3_DefaultValue_Scaleform_GFx_AS3_Value()
{
    return Scaleform_GFx_AS3_Value_GetUndefined();
}
}   // namespace ns_Scaleform_GFx_AS3_DefaultValue_Scaleform_GFx_AS3_Value

// @f4 0x14215d930  Scaleform/kernel/sf_hash.h:676
namespace ns_Scaleform_HashSetBase_FindAlt_Object {
namespace Scaleform {
template<class K, class V, class Hash> struct HashNode {
    K First;
    V Second;
    struct NodeHashF;
    struct NodeAltHashF {
        size_t operator()(const K& key) const { return Hash()(key); }
    };
    bool operator==(const K& key) const { return First == key; }
};

template<class T, int Stat> struct AllocatorLH;
template<class Node, class Hash> class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template<class Node, class Hash, class AltHash, class Alloc, class Entry>
class HashSetBase {
    struct TableType {
        size_t EntryCount, SizeMask;
        Entry Entries[1];
    };
    TableType* pTable;

    template<class K> intptr_t findIndexAlt(const K& key) const {
        if (!pTable)
            return -1;
        const size_t bucket = AltHash()(key) & pTable->SizeMask;
        intptr_t index = bucket;
        const Entry* entry = &pTable->Entries[index];
        if (entry->NextInChain != -2 && entry->HashValue == bucket) {
            for (;;) {
                if (entry->HashValue == bucket && entry->Value == key)
                    return index;
                index = entry->NextInChain;
                if (index == -1)
                    break;
                entry = &pTable->Entries[index];
            }
        }
        return -1;
    }
public:
    struct ConstIterator {
        const HashSetBase* pHash;
        intptr_t Index;
        ConstIterator() : pHash(0), Index(0) {}
        ConstIterator(const HashSetBase* set, intptr_t i) : pHash(set), Index(i) {}
        ConstIterator& operator=(const ConstIterator& rhs) {
            pHash = rhs.pHash;
            Index = rhs.Index;
            return *this;
        }
    };
    struct Iterator : ConstIterator {
        Iterator() {}
        Iterator(const HashSetBase* set, intptr_t i) : ConstIterator(set, i) {}
    };

    // src: PC_PDB_2019 0x14215d930
    template<class K> ConstIterator FindAlt(const K& key) const {
        const intptr_t index = findIndexAlt(key);
        // Q14: Assign the iterator on both paths before returning its const view.
        Iterator it;
        if (index < 0)
            it = Iterator();
        else
            it = Iterator(this, index);
        return it;
    }
};

namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount, HashFlags, Size;
};
class ASConstString {
protected:
    ASStringNode* pNode;
public:
    unsigned GetHashCode() const { return pNode->HashFlags & 0xffffff; }
    bool operator==(const ASConstString& other) const { return pNode == other.pNode; }
};
class ASString : public ASConstString {};

namespace AS3 {
class Value {
    unsigned long Flags;
    struct Extra { void* pWeakProxy; } Bonus;
    struct VU { uintptr_t first, second; } value;
};
class Object {
public:
    struct DynAttrsKey {
        unsigned long Flags;
        ASString Name;
        bool operator==(const DynAttrsKey& other) const { return Name == other.Name; }
        struct HashFunctor {
            size_t operator()(const DynAttrsKey& key) const { return key.Name.GetHashCode(); }
        };
    };
};
}}

typedef GFx::AS3::Object::DynAttrsKey Key;
typedef HashNode<Key, GFx::AS3::Value, Key::HashFunctor> Node;
typedef HashSetBase<Node, Node::NodeHashF, Node::NodeAltHashF, AllocatorLH<Key, 2>,
                    HashsetCachedNodeEntry<Node, Node::NodeHashF> > DynAttrsSet;
template DynAttrsSet::ConstIterator DynAttrsSet::FindAlt<Key>(const Key&) const;
}
}   // namespace ns_Scaleform_HashSetBase_FindAlt_Object

// @f4 0x14215d9b0  Scaleform/gfx/as3/as3_gc.h:1468
void Scaleform_GFx_AS3_ForEachChild_GC_MethodInd(void* unused, void** slot, void (*callback)())
{
    if (*slot != 0)
        callback();
}

// @f4 0x14215d9c0  Scaleform/gfx/as3/as3_gc.h:1468
void Scaleform_GFx_AS3_ForEachChild_GC_Object(void* unused, void** slot, void (*callback)())
{
    if (*slot != 0)
        callback();
}

// @f4 0x14215d9d0  Scaleform/gfx/as3/as3_gc.h:1468
void Scaleform_GFx_AS3_ForEachChild_GC_Thunk(void* unused, void** slot, void (*callback)())
{
    if (*slot != 0)
        callback();
}

// @f4 0x14215d9e0  Scaleform/gfx/as3/as3_gc.h:1468
void Scaleform_GFx_AS3_ForEachChild_GC_ThunkFunction(void* unused, void** slot, void (*callback)())
{
    if (*slot != 0)
        callback();
}

// @f4 0x14215d9f0  Scaleform/gfx/as3/as3_gc.h:1468
void Scaleform_GFx_AS3_ForEachChild_GC_VTableInd(void* unused, void** slot, void (*callback)())
{
    if (*slot != 0)
        callback();
}

// @f4 0x14215da00  Scaleform/gfx/as3/as3_gc.h:1468
void Scaleform_GFx_AS3_ForEachChild_GC_Scaleform_GFx_AS3_Instances_fl_XML_328(void* unused, void** slot, void (*callback)())
{
    if (*slot != 0)
        callback();
}

// @f4 0x14215da10  Scaleform/gfx/as3/as3_gc.h:1468
void Scaleform_GFx_AS3_ForEachChild_GC_XMLAttr(void* unused, void** slot, void (*callback)())
{
    if (*slot != 0)
        callback();
}

// @f4 0x14215dbb0  Scaleform/kernel/sf_hash.h:355
namespace ns_Scaleform_HashSetBase_Get_AS3 {
// src: PC_PDB_2019 0x14215dbb0 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSetBase<GFx::AS3::Value, Value::HashFunctor, ...>::Get<Value>(const Value&) (symbols file)

// Scaleform::GFx::AS3::Value
class Value
{
public:
    uint8_t data[0x20];
};

// Scaleform::GFx::AS3::Value::HashFunctor
struct LocalHashFunctor
{
    // operator()(const Value&) const
    uint64_t Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const Value& v) const;
};

// Scaleform::HashsetCachedEntry<Value, Value::HashFunctor>
struct Entry
{
    int64_t NextInChain;
    uint64_t HashValue;
    Value Value;
};

// Scaleform::HashSetBase<Value, Value::HashFunctor, Value::HashFunctor, AllocatorGH<Value, 2>, HashsetCachedEntry<Value, Value::HashFunctor> >
class HashSet
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    // findIndexCore<Value>(const Value&, UPInt) const
    int64_t Scaleform_HashSetBase_findIndexCore_Value_HashFunctor(const Value& key, uint64_t hashValue) const;

    int64_t findIndex(const Value& key) const
    {
        if (pTable == 0) {
            return -1;
        }
        uint64_t hashValue = LocalHashFunctor().Scaleform_GFx_AS3_Value_HashFunctor_operator_call(key) & pTable->SizeMask;
        return Scaleform_HashSetBase_findIndexCore_Value_HashFunctor(key, hashValue);
    }

    Entry& E(uint64_t index) { return ((Entry*)(pTable + 1))[index]; }

    Value* Scaleform_HashSetBase_Get_AS3(const Value& key);

    TableType* pTable;
};

Value* HashSet::Scaleform_HashSetBase_Get_AS3(const Value& key)
{
    int64_t index = findIndex(key);
    if (index >= 0) {
        return &E(index).Value;
    }
    return 0;
}
}   // namespace ns_Scaleform_HashSetBase_Get_AS3

// @f4 0x14215dc20  Scaleform/kernel/sf_hash.h:374
namespace ns_Scaleform_HashSetBase_GetAlt_ConstStringKey {
// src: PC_PDB_2019 0x14215dc20
// Scaleform HashSetBase<HashNode<ConstStringKey, const ClassInfo*>>::GetAlt (const): hashes the key string
// (Bernstein hash) and returns the matching class-info node, or null when the table is empty or the key is absent.

namespace Scaleform
{
class String
{
public:
    static unsigned __int64 BernsteinHashFunction(const void* pdataIn, unsigned __int64 size,
                                                  unsigned __int64 seed = 5381);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;

namespace Instances
{
namespace fl
{
struct ConstStringKey
{
    const char* pStr;
};

class ConstStringHashFn
{
public:
    unsigned __int64 operator()(const ConstStringKey& key) const
    {
        return String::BernsteinHashFunction(key.pStr, strlen(key.pStr));
    }
};
}
}
}
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    const C* GetAlt(const K& key) const;

private:
    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    TableType* pTable;
};

typedef GFx::AS3::Instances::fl::ConstStringKey ClassKey;
typedef HashNode<ClassKey, const GFx::AS3::ClassInfo*, GFx::AS3::Instances::fl::ConstStringHashFn> ClassNode;
typedef HashsetCachedNodeEntry<ClassNode, ClassNode::NodeHashF> ClassEntry;

template <>
template <>
const ClassNode* HashSetBase<ClassNode, ClassNode::NodeHashF, ClassNode::NodeAltHashF, AllocatorGH<ClassKey, 328>,
                             ClassEntry>::GetAlt<ClassKey>(const ClassKey& key) const
{
    if (pTable)
    {
        const unsigned __int64 hashValue = ClassNode::NodeAltHashF()(key);
        const TableType* ptable = pTable;
        __int64 index = findIndexCore(key, hashValue & ptable->SizeMask);
        if (index >= 0)
            return &reinterpret_cast<const ClassEntry*>(ptable + 1)[index].Value;
    }
    return 0;
}
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_ConstStringKey

// @f4 0x14215dca0  Scaleform/kernel/sf_hash.h:374
namespace ns_Scaleform_HashSetBase_GetAlt_AS3_Obj_All {
// src: PC_PDB_2019 0x14215dca0
// Scaleform HashSetBase<HashNode<Object::DynAttrsKey, Value>>::GetAlt (const): finds a dynamic attribute by name (cached
// string hash) in the object's attribute table and returns its node, or null when it is not there.

namespace Scaleform
{
namespace GFx
{
class ASStringNode
{
public:
    const char* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASString
{
public:
    unsigned __int64 GetHash() const { return pNode->HashFlags & 0x00FFFFFF; }
    bool operator==(const ASString& str) const { return pNode == str.pNode; }

    ASStringNode* pNode;
};

namespace AS3
{
class Value
{
public:
    uint8_t data[0x20];
};

class Object
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
            unsigned __int64 operator()(const DynAttrsKey& key) const { return key.Name.GetHash(); }
        };

        bool operator==(const DynAttrsKey& other) const { return Name == other.Name; }

        unsigned int Flags;
        ASString Name;
    };
};
}
}

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    template <class K>
    bool operator==(const K& key) const
    {
        return First == key;
    }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class K>
    C* GetAlt(const K& key);

    template <class K>
    const C* GetAlt(const K& key) const;

private:
    Entry& E(unsigned __int64 index) const { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndexAlt(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef GFx::AS3::Object::DynAttrsKey AttrKey;
typedef HashNode<AttrKey, GFx::AS3::Value, AttrKey::HashFunctor> AttrNode;
typedef HashsetCachedNodeEntry<AttrNode, AttrNode::NodeHashF> AttrEntry;

template <>
template <>
const AttrNode* HashSetBase<AttrNode, AttrNode::NodeHashF, AttrNode::NodeAltHashF, AllocatorLH<AttrKey, 2>,
                      AttrEntry>::GetAlt<AttrKey>(const AttrKey& key) const
{
    __int64 index = findIndexAlt(key);
    if (index >= 0)
        return &E(index).Value;
    return 0;
}
}
}   // namespace ns_Scaleform_HashSetBase_GetAlt_AS3_Obj_All

// @f4 0x14215dd10  Scaleform/kernel/sf_hash.h:392
namespace ns_Scaleform_HashSetBase_GetAlt_NamespaceInstanceFactory {
// src: PC_PDB_2019 0x14215dd10

namespace Scaleform {

template <class T, int SID = 2>
struct AllocatorLH {};

template <class C, class HashF>
class HashsetEntry {
public:
    __int64 NextInChain;
    C Value;
};

namespace GFx {

typedef struct {
    char pad[0x1c];
    unsigned int HashFlags;
} ASStringNode;

typedef struct {
    ASStringNode* pNode;
} ASString;

namespace AS3 {

namespace Instances {
namespace fl {
class Namespace;
}
}

namespace Abc {
enum NamespaceKind : unsigned int {
    NS_Public = 0
};
}

struct NamespaceKey {
    Abc::NamespaceKind Kind;
    ASString URI;
};

namespace NamespaceInstanceFactory {
class NamespaceHashFunc {
public:
    inline size_t operator()(const NamespaceKey& key) const {
        return ((key.URI.pNode->HashFlags & 0xffffff) << 2) ^ (size_t)key.Kind;
    }
};
} // namespace NamespaceInstanceFactory

} // namespace AS3
} // namespace GFx

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    typedef struct {
        size_t EntryCount;
        size_t SizeMask;
        Entry Entries[1];
    } TableType;

    TableType* pTable;

    template <class K>
    bool GetAlt(const K& key, C* pval) const;

private:
    template <class K>
    __int64 findIndexCore(const K& key, size_t hashValue) const;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
template <class K>
bool HashSetBase<C, HashF, AltHashF, Allocator, Entry>::GetAlt(const K& key, C* pval) const
{
    TableType* const tbl = pTable;
    if (tbl)
    {
        size_t hash = AltHashF()(key);
        hash &= tbl->SizeMask;
        __int64 index = findIndexCore(key, hash);
        if (index >= 0)
        {
            if (pval)
                *pval = tbl->Entries[index].Value;
            return true;
        }
    }
    return false;
}

} // namespace Scaleform

typedef Scaleform::GFx::AS3::Instances::fl::Namespace* NamespacePtr;
typedef Scaleform::GFx::AS3::NamespaceInstanceFactory::NamespaceHashFunc NSHashFunc;

template bool Scaleform::HashSetBase<
    NamespacePtr,
    NSHashFunc,
    NSHashFunc,
    Scaleform::AllocatorLH<NamespacePtr, 2>,
    Scaleform::HashsetEntry<NamespacePtr, NSHashFunc>
>::GetAlt<Scaleform::GFx::AS3::NamespaceKey>(
    Scaleform::GFx::AS3::NamespaceKey const&,
    NamespacePtr*
) const;
}   // namespace ns_Scaleform_HashSetBase_GetAlt_NamespaceInstanceFactory

// @f4 0x14215dd80  Scaleform/kernel/sf_hash.h:374
namespace ns_Scaleform_HashSetBase_GetAlt_uint64 {
namespace Scaleform {
namespace GFx { namespace AS3 { class Value { public: uint32_t Flags; void* Bonus; void* v[2]; }; } }
template <class T> class FixedSizeHash {};
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {};
    struct NodeAltHashF {};
};
template <class C, int SID> struct AllocatorDH {};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
    template <class K> const C* GetAlt(const K& key) const {
        intptr_t index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
private:
    template <class K> intptr_t findIndexAlt(const K& key) const;
    const Entry& E(size_t index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }
    TableType* pTable;
};
}

using namespace Scaleform;
typedef HashNode<unsigned __int64, GFx::AS3::Value, FixedSizeHash<unsigned __int64> > VNode;
typedef HashSetBase<VNode, VNode::NodeHashF, VNode::NodeAltHashF, AllocatorDH<VNode, 2>, HashsetCachedNodeEntry<VNode, VNode::NodeHashF> > VHash;

// src: PC_PDB_2019 0x14215dd80
template const VNode* VHash::GetAlt<unsigned __int64>(const unsigned __int64& key) const;
}   // namespace ns_Scaleform_HashSetBase_GetAlt_uint64

// @f4 0x14215dde0  Scaleform/gfx/as3/obj/as3_obj_array.cpp:961
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_16_1 {
struct Value;

struct LocalValue;

const LocalValue& Scaleform_GFx_AS3_Value_GetNull();
void Scaleform_GFx_AS3_Value_AddRefInternal(const Value*);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value*);

// A tagged script value: the low five flag bits hold the kind, bit 9 marks a weak reference.
struct LocalValue
{
    struct Payload
    {
        void* first;
        void* second;
    };

    LocalValue(const LocalValue& other)
        : flags(other.flags), bonus(other.bonus), payload(other.payload)
    {
        other.AddRef();
    }

    int GetKind() const { return (int)(flags & 0x1f); }
    bool IsWeakRef() const { return ((flags >> 9) & 1) != 0; }

    // Kinds above 9 hold a counted reference.
    void AddRef() const
    {
        if (GetKind() > 9)
        {
            if (IsWeakRef())
                Scaleform_GFx_AS3_Value_AddRefWeakRef(reinterpret_cast<const Value*>(this));
            else
                Scaleform_GFx_AS3_Value_AddRefInternal(reinterpret_cast<const Value*>(this));
        }
    }

    unsigned int flags;
    void* bonus;
    Payload payload;
};

// Returns a copy of the shared undefined value.
LocalValue Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_16_1()
{
    return Scaleform_GFx_AS3_Value_GetNull();
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_16_1

// @f4 0x14215de40  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_16_0 {
// src: PC_PDB_2019 0x14215de40 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetUndefined() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_16_0()
{
    return Value(Value::GetUndefined());
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_16_0

// @f4 0x14215dea0  Scaleform/gfx/as3/obj/as3_obj_array.cpp:968
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_17_1 {
// src: PC_PDB_2019 0x14215dea0 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetNull() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value Scaleform_GFx_AS3_Impl_GetMethodDefArg_Array_17()
{
    return Value(Value::GetNull());
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_17_1

// @f4 0x14215df00  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_17_0 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class StringManager;
			namespace Instances { namespace fl { class Array; } }

			class Value
			{
			public:
				Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
				{
					uint32_t f = other.Flags;
					if (static_cast<int32_t>(f & 0x1F) > 9) {
						if (other.IsWeakRef())
							other.AddRefWeakRef();
						else
							other.AddRefInternal();
					}
				}

				static const Value& GetUndefined();

				int8_t GetKind() const { return static_cast<int8_t>(Flags & 0x1F); }
				static bool IsRefCounted(int8_t kind) { return kind > 9; }
				bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

				struct VU { void* first; void* second; };

				uint32_t Flags;  // 00
				void* Bonus;     // 08
				VU value;        // 10

			private:
				void AddRefWeakRef() const;
				void AddRefInternal() const;
			};

			namespace Impl
			{
				template <class T, size_t N, size_t M, class R> Value GetMethodDefArg(StringManager& sm);

				// src: PC_PDB_2019 0x14215df00
				template <>
				Value GetMethodDefArg<Instances::fl::Array, 17, 0, const Value&>(StringManager&)
				{
					return Value::GetUndefined();
				}
			}
		}
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_17_0

// @f4 0x14215df60  Scaleform/gfx/as3/obj/as3_obj_array.cpp:975
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_18_1 {
// src: PC_PDB_2019 0x14215df60 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetNull() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_18_1()
{
    return Value(Value::GetNull());
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_18_1

// @f4 0x14215dfc0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_18_0 {
// src: PC_PDB_2019 0x14215dfc0 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetUndefined() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_18_0()
{
    return Value(Value::GetUndefined());
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_18_0

// @f4 0x14215e020  Scaleform/gfx/as3/obj/as3_obj_array.cpp:982
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_19_1 {
// src: PC_PDB_2019 0x14215e020 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetNull() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_19_1()
{
    return Value(Value::GetNull());
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_19_1

// @f4 0x14215e080  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_19_0 {
// src: PC_PDB_2019 0x14215e080 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetUndefined() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_19_0()
{
    return Value(Value::GetUndefined());
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_19_0

// @f4 0x14215e0e0  Scaleform/gfx/as3/obj/as3_obj_array.cpp:940
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_12_1 {
// src: PC_PDB_2019 0x14215e0e0 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetNull() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_12_1()
{
    return Value(Value::GetNull());
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_12_1

// @f4 0x14215e140  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_12_0 {
// src: PC_PDB_2019 0x14215e140 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetUndefined() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_12_0()
{
    return Value(Value::GetUndefined());
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_12_0

// @f4 0x14215e1b0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Array_13 {
// src: PC_PDB_2019 0x14215e1b0 (GetMethodDefArg<...>: returns a copy of the AS3 default value)
namespace Scaleform { namespace GFx { namespace AS3 {
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    static const Value &GetUndefined() throw();
    Value(const Value &v) : Flags(v.Flags), Bits(v.Bits), Object(v.Object), Extra(v.Extra)
    {
        if ((int)(Flags & 0x1f) > 9) {
            unsigned char c = (unsigned char)(Flags >> 9);
            if ((c & 1) != 0)
                v.AddRefWeakRef();
            else
                v.AddRefInternal();
        }
    }
private:
    void AddRefWeakRef() const throw();
    void AddRefInternal() const throw();
};
} } }
using namespace Scaleform::GFx::AS3;
Value Scaleform_GFx_AS3_Impl_GetMethodDefArg_Array_13()
{
    return Value(Value::GetUndefined());
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Array_13

// @f4 0x14215e220  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Array_14 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class Array;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 14 of Array: undefined.  src: PC_PDB_2019 0x14215e220
template <>
Value GetMethodDefArg<Instances::fl::Array, 14, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Array_14

// @f4 0x14215e280  Scaleform/gfx/as3/obj/as3_obj_array.cpp:954
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_15_1 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class Array;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 1 of method 15 of Array: null.  src: PC_PDB_2019 0x14215e280
template <>
Value GetMethodDefArg<Instances::fl::Array, 15, 1, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_15_1

// @f4 0x14215e2e0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_15_0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class Array;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 15 of Array: undefined.  src: PC_PDB_2019 0x14215e2e0
template <>
Value GetMethodDefArg<Instances::fl::Array, 15, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_Array_15_0

// @f4 0x14215e340  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Date {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Classes {
namespace fl {
class Date;
} // namespace fl
} // namespace Classes

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 0 of Date: undefined.  src: PC_PDB_2019 0x14215e340
template <>
Value GetMethodDefArg<Classes::fl::Date, 0, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Date

// @f4 0x14215e5c0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_GlobalObjectCPP_56 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class GlobalObjectCPP;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 56 of GlobalObjectCPP: undefined.  src: PC_PDB_2019 0x14215e5c0
template <>
Value GetMethodDefArg<Instances::fl::GlobalObjectCPP, 56, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_GlobalObjectCPP_56

// @f4 0x14215e6c0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_GlobalObjectCPP_85 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class GlobalObjectCPP;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 85 of GlobalObjectCPP: undefined.  src: PC_PDB_2019 0x14215e6c0
template <>
Value GetMethodDefArg<Instances::fl::GlobalObjectCPP, 85, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_GlobalObjectCPP_85

// @f4 0x14215e760  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_GlobalObjectCPP_88 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class GlobalObjectCPP;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 88 of GlobalObjectCPP: undefined.  src: PC_PDB_2019 0x14215e760
template <>
Value GetMethodDefArg<Instances::fl::GlobalObjectCPP, 88, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_GlobalObjectCPP_88

// @f4 0x14215e7c0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_GlobalObjectCPP_89 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager {};

namespace Instances {
namespace fl {
class GlobalObjectCPP;
}
}

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kFunction = 9
    };

    Value(const Value& other)
        : Flags(other.Flags)
        , Bonus(other.Bonus)
        , value(other.value)
    {
        other.AddRef();
    }

    static const Value& GetUndefined();

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;

    void AddRef() const {
        if (static_cast<int>(Flags & 0x1F) > kFunction) {
            if ((static_cast<uint8_t>(Flags >> 9) & 1) != 0) {
                AddRefWeakRef();
            } else {
                AddRefInternal();
            }
        }
    }

    uint32_t Flags;
    void* Bonus;
    struct V {
        uint64_t a;
        uint64_t b;
    } value;
};

namespace Impl {

template <typename T, int M, int N, typename ArgType>
Value GetMethodDefArg(StringManager& sm);

// src: PC_PDB_2019 0x14215e7c0
template <>
Value GetMethodDefArg<Instances::fl::GlobalObjectCPP, 89, 0, const Value&>(StringManager& sm) {
    (void)sm;
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_GlobalObjectCPP_89

// @f4 0x14215e9a0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3367
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Classes_2 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Classes {
namespace fl {
class XML;
} // namespace fl
} // namespace Classes

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 2 of XML: null.  src: PC_PDB_2019 0x14215e9a0
template <>
Value GetMethodDefArg<Classes::fl::XML, 2, 0, const Value&>(StringManager& sm)
{
    return Value::GetNull();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Classes_2

// @f4 0x14215ea00  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3374
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Classes_3 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

// A script value: kind flags, a weak-reference proxy and a 16-byte payload.
class Value {
public:
    enum KindType {
        kUndefined, kBoolean, kInt, kUInt, kNumber, kString,
        kFunction, kObject, kClass, kNamespace, kThunk, kVTableInd,
        kMethodInd, kThunkClosure, kVTableIndClosure, kInstanceTraits, kClassTraits
    };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    struct VU {
        uint64_t lo;
        uint64_t hi;
    };

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetNull();

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }

    uint32_t Flags;
    void* Bonus;
    VU value;
};

namespace Classes { namespace fl { class XML; } }

namespace Impl {

// The default value of an optional method argument: null.
template <class T, int N, int M, class V>
Value GetMethodDefArg(StringManager&)
{
    return Value::GetNull();
}

// src: PC_PDB_2019 0x14215ea00
template Value GetMethodDefArg<Classes::fl::XML, 3, 0, const Value&>(StringManager&);

}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_Classes_3

// @f4 0x14215ea60  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XML {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 1 of XML: undefined.  src: PC_PDB_2019 0x14215ea60
template <>
Value GetMethodDefArg<Instances::fl::XML, 1, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XML

// @f4 0x14215eae0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_5 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 5 of XML: undefined.  src: PC_PDB_2019 0x14215eae0
template <>
Value GetMethodDefArg<Instances::fl::XML, 5, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_5

// @f4 0x14215eb40  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_6 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 6 of XML: undefined.  src: PC_PDB_2019 0x14215eb40
template <>
Value GetMethodDefArg<Instances::fl::XML, 6, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_6

// @f4 0x14215eba0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_7 {
// Scaleform::GFx::AS3::Value layout: 32 bytes. // src: PDB 1.10.155
struct AS3Value
{
    unsigned int Flags;       // 0x00
    unsigned char pad0[4];    // 0x04
    void* pWeakProxy;         // 0x08  Bonus.pWeakProxy
    __int64 value1;           // 0x10  value.VS._1
    void* pVObj;              // 0x18  value.VS._2.VObj
};

struct StringManager;  // src: PC_PDB_2019 0x14215eba0

extern "C" const AS3Value* Scaleform_GFx_AS3_Value_GetUndefined();          // GetUndefined
extern "C" void Scaleform_GFx_AS3_Value_AddRefWeakRef(const AS3Value*);       // AddRefWeakRef
extern "C" void Scaleform_GFx_AS3_Value_AddRefInternal(const AS3Value*);       // AddRefInternal

// Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl::XML,7,0,Scaleform::GFx::AS3::Value const&>  // src: PC_PDB_2019 0x14215eba0
AS3Value Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML(StringManager&)  // src: PC_PDB_2019 0x14215eba0
{
    const AS3Value* undefValue = Scaleform_GFx_AS3_Value_GetUndefined();
    unsigned int flags = undefValue->Flags;

    AS3Value result;
    result.pWeakProxy = undefValue->pWeakProxy;
    result.Flags = flags;
    result.value1 = undefValue->value1;
    result.pVObj = undefValue->pVObj;

    if ((int)(flags & 0x1Fu) > 9)
    {
        unsigned char refKind = (unsigned char)(flags >> 9);
        if ((refKind & 1u) != 0u)
        {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(undefValue);
            return result;
        }
        Scaleform_GFx_AS3_Value_AddRefInternal(undefValue);
    }
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_7

// @f4 0x14215ec00  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_9 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 9 of XML: undefined.  src: PC_PDB_2019 0x14215ec00
template <>
Value GetMethodDefArg<Instances::fl::XML, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_9

// @f4 0x14215ec60  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XML_20_1 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 1 of method 20 of XML: undefined.  src: PC_PDB_2019 0x14215ec60
template <>
Value GetMethodDefArg<Instances::fl::XML, 20, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XML_20_1

// @f4 0x14215ecc0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XML_20_0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 20 of XML: undefined.  src: PC_PDB_2019 0x14215ecc0
template <>
Value GetMethodDefArg<Instances::fl::XML, 20, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XML_20_0

// @f4 0x14215ed20  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XML_21_1 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 1 of method 21 of XML: undefined.  src: PC_PDB_2019 0x14215ed20
template <>
Value GetMethodDefArg<Instances::fl::XML, 21, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XML_21_1

// @f4 0x14215ed80  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XML_21_0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 21 of XML: undefined.  src: PC_PDB_2019 0x14215ed80
template <>
Value GetMethodDefArg<Instances::fl::XML, 21, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XML_21_0

// @f4 0x14215ede0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_31 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 31 of XML: undefined.  src: PC_PDB_2019 0x14215ede0
template <>
Value GetMethodDefArg<Instances::fl::XML, 31, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_31

// @f4 0x14215ee40  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_32 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 32 of XML: undefined.  src: PC_PDB_2019 0x14215ee40
template <>
Value GetMethodDefArg<Instances::fl::XML, 32, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_32

// @f4 0x14215eea0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XML_33_1 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 1 of method 33 of XML: undefined.  src: PC_PDB_2019 0x14215eea0
template <>
Value GetMethodDefArg<Instances::fl::XML, 33, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XML_33_1

// @f4 0x14215ef00  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XML_33_0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 33 of XML: undefined.  src: PC_PDB_2019 0x14215ef00
template <>
Value GetMethodDefArg<Instances::fl::XML, 33, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XML_33_0

// @f4 0x14215ef60  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_34 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 34 of XML: undefined.  src: PC_PDB_2019 0x14215ef60
template <>
Value GetMethodDefArg<Instances::fl::XML, 34, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_34

// @f4 0x14215efc0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_35 {
namespace Scaleform { namespace GFx { namespace AS3 {
class StringManager;
class Value {
public:
    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), VObj(other.VObj), VObj2(other.VObj2) {
        if (other.IsRefCounted()) {
            if (other.IsWeakRef())
                other.AddRefWeakRef();
            else
                other.AddRefInternal();
        }
    }
    static const Value& GetUndefined();
    enum KindType { kUndefined = 0, kThunkFunction = 9 };
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
public:
    uint32_t Flags;   // 00
    void* Bonus;      // 08
    void* VObj;       // 10
    void* VObj2;      // 18
};
namespace Instances { namespace fl { class XML; } }
namespace Impl {
template <class T, int N, int M, class A>
Value GetMethodDefArg(StringManager& sm);
}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x14215efc0
template <>
Value Impl::GetMethodDefArg<Instances::fl::XML, 35, 0, const Value&>(StringManager& sm) {
    return Value::GetUndefined();
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_35

// @f4 0x14215f020  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_36 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 36 of XML: undefined.  src: PC_PDB_2019 0x14215f020
template <>
Value GetMethodDefArg<Instances::fl::XML, 36, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_36

// @f4 0x14215f080  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_37 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 37 of XML: undefined.  src: PC_PDB_2019 0x14215f080
template <>
Value GetMethodDefArg<Instances::fl::XML, 37, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_37

// @f4 0x14215f0e0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_13 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XML;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 13 of XML: undefined.  src: PC_PDB_2019 0x14215f0e0
template <>
Value GetMethodDefArg<Instances::fl::XML, 13, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XML_13

// @f4 0x14215f140  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XMLList {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 1 of XMLList: undefined.  src: PC_PDB_2019 0x14215f140
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 1, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XMLList

// @f4 0x14215f1a0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_7 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 7 of XMLList: undefined.  src: PC_PDB_2019 0x14215f1a0
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 7, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_7

// @f4 0x14215f200  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_9 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 9 of XMLList: undefined.  src: PC_PDB_2019 0x14215f200
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 9, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_9

// @f4 0x14215f260  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_24 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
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

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Instances { namespace fl { class XMLList; } }

namespace Impl {

// src: PC_PDB_2019 0x14215f260
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Instances::fl::XMLList, 24, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_24

// @f4 0x14215f2c0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_25 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 25 of XMLList: undefined.  src: PC_PDB_2019 0x14215f2c0
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 25, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_25

// @f4 0x14215f320  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XMLList_28_1 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 1 of method 28 of XMLList: undefined.  src: PC_PDB_2019 0x14215f320
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 28, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XMLList_28_1

// @f4 0x14215f380  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XMLList_28_0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 28 of XMLList: undefined.  src: PC_PDB_2019 0x14215f380
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 28, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XMLList_28_0

// @f4 0x14215f3e0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XMLList_29_1 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 1 of method 29 of XMLList: undefined.  src: PC_PDB_2019 0x14215f3e0
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 29, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XMLList_29_1

// @f4 0x14215f440  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XMLList_29_0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 29 of XMLList: undefined.  src: PC_PDB_2019 0x14215f440
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 29, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XMLList_29_0

// @f4 0x14215f4a0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_34 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 34 of XMLList: undefined.  src: PC_PDB_2019 0x14215f4a0
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 34, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_34

// @f4 0x14215f500  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_35 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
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

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Instances { namespace fl { class XMLList; } }

namespace Impl {

// src: PC_PDB_2019 0x14215f500
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Instances::fl::XMLList, 35, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_35

// @f4 0x14215f560  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XMLList_36_1 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 1 of method 36 of XMLList: undefined.  src: PC_PDB_2019 0x14215f560
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 36, 1, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XMLList_36_1

// @f4 0x14215f5c0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XMLList_36_0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 36 of XMLList: undefined.  src: PC_PDB_2019 0x14215f5c0
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 36, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_fl_XMLList_36_0

// @f4 0x14215f620  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_37 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 37 of XMLList: undefined.  src: PC_PDB_2019 0x14215f620
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 37, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_37

// @f4 0x14215f680  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_38 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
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

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Instances { namespace fl { class XMLList; } }

namespace Impl {

// src: PC_PDB_2019 0x14215f680
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Instances::fl::XMLList, 38, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_38

// @f4 0x14215f6e0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_39 {
namespace Scaleform { namespace GFx { namespace AS3 {

class StringManager;

class Value
{
public:
    Value(const Value& src);
    static const Value& GetUndefined();

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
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

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

namespace Instances { namespace fl { class XMLList; } }

namespace Impl {

// src: PC_PDB_2019 0x14215f6e0
template <class T, int Ind, int N, class Arg>
Value GetMethodDefArg(StringManager& sm);

template <>
Value GetMethodDefArg<Instances::fl::XMLList, 39, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_39

// @f4 0x14215f740  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_40 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 40 of XMLList: undefined.  src: PC_PDB_2019 0x14215f740
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 40, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_40

// @f4 0x14215f7a0  Scaleform/gfx/as3/as3_marshalling.h:195
namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_12 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;

namespace Instances {
namespace fl {
class XMLList;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), value(other.value)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    static const Value& GetUndefined();

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {

template <typename T, size_t N, size_t M, typename R>
Value GetMethodDefArg(StringManager& sm);

// Default value of argument 0 of method 12 of XMLList: undefined.  src: PC_PDB_2019 0x14215f7a0
template <>
Value GetMethodDefArg<Instances::fl::XMLList, 12, 0, const Value&>(StringManager& sm)
{
    return Value::GetUndefined();
}

} // namespace Impl
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Impl_GetMethodDefArg_XMLList_12

// @f4 0x14215f800  Scaleform/gfx/as3/as3_instance.h:266
void *Scaleform_GFx_AS3_Traits_Alloc(void *key);
void *Scaleform_GFx_AS3_Instances_fl_Array_ctor(void *parent, void *key);

void **Scaleform_GFx_AS3_InstanceTraits_MakeInstance(void **slot, void *key)
{
    void *parent = Scaleform_GFx_AS3_Traits_Alloc(key);
    if (parent)
        *slot = Scaleform_GFx_AS3_Instances_fl_Array_ctor(parent, key);
    else
        *slot = 0;
    return slot;
}

// @f4 0x14215f8f0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Array {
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

// src: PC_PDB_2019 0x14215f8f0
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Array(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable v)
{
    apThis->Pick(v.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Array

// @f4 0x14215f900  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Catch {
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

// src: PC_PDB_2019 0x14215f900
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Catch(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable v)
{
    apThis->Pick(v.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Catch

// @f4 0x14215f910  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Date {
namespace Scaleform
{

template <class T> class Pickable
{
public:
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
namespace fl
{
class Error : public Object
{
};
} // namespace fl
} // namespace Instances

class Value
{
public:
    void Pick(Object* pObject);
    template <class T> void Pick(Pickable<T> v);
};

template <class T> void Value::Pick(Pickable<T> v)
{
    Pick(v.pV);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// src: PC_PDB_2019 0x14215f910
template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl::Error>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::Error> v);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Date

// @f4 0x14215f920  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Domain {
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

// src: PC_PDB_2019 0x14215f920
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Domain(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable v)
{
    apThis->Pick(v.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Domain

// @f4 0x14215f930  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Error {
// Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Error: 14 bytes.
// src: PC_PDB_2019 0x14215f930
namespace Scaleform { namespace GFx { namespace AS3 {
class Object {};
class Value { public: void Pick(Object* p); };
}}}

// The picked object is passed in by value in the second integer register; the
// wrapper forwards it to Value::Pick(Object*).
struct P { void* pV; };

void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Error(Scaleform::GFx::AS3::Value* self, P v) {
    self->Pick((Scaleform::GFx::AS3::Object*)v.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Error

// @f4 0x14215f940  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_FunctionBase {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    T* pV;                                  // +0x00
};

namespace GFx
{
namespace AS3
{
namespace Instances
{
class FunctionBase
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
};
}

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
        int iValue;
        char m_bytes[16];
    };

    template <class T>
    void Pick(Scaleform::Pickable<T> v);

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

// src: PC_PDB_2019 0x14215f940
template <class T>
void Scaleform::GFx::AS3::Value::Pick(Scaleform::Pickable<T> v)
{
    T* pValue = v.pV;
    if ((Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }
    Flags &= 0xffffffee;
    Flags |= 0xe;
    VU temp;
    temp.pObject = pValue;
    value = temp;
}

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::FunctionBase>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::FunctionBase>);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_FunctionBase

// @f4 0x14215f990  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Namespace {
struct Value
{
    uint32_t flags;
    uint8_t unk04[0x0C];
    void* firstArgument;
    void* secondArgument;
    void Pick(void* firstArgument);
};

extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* state, void* argument);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* state, void* argument);

void Value::Pick(void* v)
{
    uint32_t flags = this->flags;
    void* argument = v;

    if ((int32_t)(flags & 0x1F) > 9)
    {
        uint8_t bit = (uint8_t)(flags >> 9);
        if ((bit & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this, argument);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this, argument);
    }

    struct { void* first; void* second; } pair;
    pair.first = argument;
    this->flags &= 0xFFFFFFEB;
    this->flags |= 0xB;
    *(decltype(pair)*)&this->firstArgument = pair;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_Namespace

// @f4 0x14215f9e0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_QName {
namespace Scaleform {

template <class T>
class Pickable {
public:
    T* pV;
};

namespace GFx {
namespace AS3 {

class Object {
};

class Value {
public:
    void Pick(Object* pObject);
    template <class T>
    void Pick(Pickable<T> v);
};

namespace Instances {
namespace fl {

class RegExp : public Object {
};

}  // namespace fl
}  // namespace Instances
}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 0x14215f9e0
template <class T>
void Scaleform::GFx::AS3::Value::Pick(Scaleform::Pickable<T> v)
{
    Pick(v.pV);
}

template void Scaleform::GFx::AS3::Value::Pick<Scaleform::GFx::AS3::Instances::fl::RegExp>(
    Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::RegExp> v);
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_QName

// @f4 0x14215f9f0  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_RegExp {
// src: PC_PDB_2019 0x14215f9f0

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Object {};
class RegExp : public Object {};

struct PickableRegExp {
    RegExp* pV;
};

class Value {
public:
    // Value::Pick(Object*) keeps a strong reference to the picked object.
    void Pick(Object* pObject);

    void Pick(PickableRegExp v);
};

void Value::Pick(PickableRegExp v) {
    Pick(v.pV);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_RegExp

// @f4 0x14215fa00  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_ThunkFunction {
// The AS3 value is a tagged union: a flags word, an auxiliary pointer and a
// two-word payload.  src: PDB 1.10.155
struct Extra
{
    void* pWeakProxy;
};

union Value1
{
    void* VPtr;
};

union Value2
{
    void* VObj;
};

struct ValueStruct
{
    Value1 _1;
    Value2 _2;
};

union VU
{
    long double VNumber;
    ValueStruct VS;
};

struct Value
{
    unsigned int Flags;
    Extra Bonus;
    VU value;
    void Pick(void* pObject);
};

extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* pValue);   // ReleaseInternal
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* pValue);   // ReleaseWeakRef

void Value::Pick(void* v)
{
    unsigned int flags = Flags;
    if (static_cast<int>(flags & 0x1F) > 9)
    {
        unsigned char weakRef = static_cast<unsigned char>(flags >> 9);
        if ((weakRef & 1) != 0)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(this);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(this);
    }

    VU scratch;
    VU* pScratch = &scratch;
    ValueStruct payload;
    payload._1.VPtr = v;
    payload._2 = pScratch->VS._2;
    Flags &= ~0x10u;
    Flags |= 0xFu;
    value.VS = payload;
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_ThunkFunction

// @f4 0x14215fa50  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XML {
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

// src: PC_PDB_2019 0x14215fa50
void Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XML(Scaleform::GFx::AS3::Value* apThis, ScaleformPickable v)
{
    apThis->Pick(v.pV);
}
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XML

// @f4 0x14215fa60  Scaleform/gfx/as3/as3_value.h:675
namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XMLText {
// src: PC_PDB_2019 0x14215fa60

// The Scaleform AS3 value type is not part of the shared headers, so the part of it this
// template instantiation needs is declared here.

namespace Scaleform
{

// A pointer that hands ownership of the object over to the value it is picked into.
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

// The base of every AS3 object.
class Object
{
public:
    virtual void Unk_00();

    unsigned __int64 m_state;     // 0x08
};

// An AS3 value: the type flags, the extra word and the payload.
class Value
{
public:
    // Takes ownership of the object the pickable hands over.
    template <class T>
    void Pick(Pickable<T> v)
    {
        Pick(v.pV);
    }

    void Pick(Object* pObject);

    unsigned long Flags;          // 0x00
    unsigned __int64 Bonus;       // 0x08
    unsigned __int64 value[2];    // 0x10
};

namespace Instances
{
namespace fl
{

// The object this instantiation picks.
class XMLText : public Object
{
public:
    unsigned __int64 m_data;      // 0x10
};

}  // namespace fl
}  // namespace Instances

template void Value::Pick<Instances::fl::XMLText>(Pickable<Instances::fl::XMLText> v);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Value_Pick_Scaleform_GFx_AS3_Instances_fl_XMLText

// @f4 0x14215fa70  Scaleform/gfx/as3/as3_value.h:677
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_XML {
// Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_XML: 14 bytes.
// Real name (PC_PDB_2019): Scaleform::GFx::AS3::Value::PickUnsafe<Instances::fl::XMLList>
// Sets this Value to reference the picked object without checks.

namespace Scaleform { namespace GFx { namespace AS3 {
namespace Instances { namespace fl { struct XMLList; } }
}}}

namespace Scaleform { namespace GFx { namespace AS3 {

struct PickableXMLList {
    Instances::fl::XMLList* pV;
};

struct ValueExtra {
    uintptr_t data;
};

struct ValueVU {
    uintptr_t pointer;
    ValueExtra extra;
};

struct Value {
    unsigned long Flags;
    uint64_t reserved;
    ValueVU value;
};

// The picked object is stored into a Value by this shared helper.
void Scaleform_GFx_AS3_Value_PickUnsafe_Object(Value* self, PickableXMLList v);

void Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_XML(Value* self, PickableXMLList v)
{
    Scaleform_GFx_AS3_Value_PickUnsafe_Object(self, v);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_Scaleform_GFx_AS3_Instances_fl_XML

// @f4 0x14215fa80  Scaleform/gfx/as3/as3_value.h:677
namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_XMLList {
struct XMLList;
struct Pickable {
    XMLList* pV;
};
struct Value;

extern "C" void Scaleform_GFx_AS3_Value_PickUnsafe_Object(Value* self, Pickable v);

void Scaleform_GFx_AS3_Value_PickUnsafe_XMLList(Value* self, Pickable v) { Scaleform_GFx_AS3_Value_PickUnsafe_Object(self, v); }
}   // namespace ns_Scaleform_GFx_AS3_Value_PickUnsafe_XMLList

// @f4 0x14215fa90  Scaleform/kernel/sf_alg.h:408
namespace ns_Scaleform_Alg_QuickSortSafe_CompareOn {
// src: PC_PDB_2019 0x14215fa90
extern "C" bool Scaleform_Alg_QuickSortSlicedSafe_CompareOn(void* arr, unsigned long long first, unsigned long long last, const void* cmp);
struct Compare { __m128 a; double b; };
struct Array { void* data; unsigned long long size; };
bool Scaleform_Alg_QuickSortSafe_CompareOn(Array* arr, const Compare* less) {
    Compare local;
    local.a = _mm_loadu_ps((const float*)less);
    local.b = _mm_cvtsd_f64(_mm_load_sd((const double*)((const char*)less + 0x10)));
    return Scaleform_Alg_QuickSortSlicedSafe_CompareOn(arr, 0, arr->size, &local);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_CompareOn

// @f4 0x14215fac0  Scaleform/kernel/sf_alg.h:408
namespace ns_Scaleform_Alg_QuickSortSafe_Pair_Value {
namespace Scaleform {
struct ArrayDefaultPolicy;
template<class A, class B> struct Pair;
template<class T, int Category, class Policy> class ArrayDH {
public:
    T* Data;
    unsigned long long Size;
};
namespace GFx { namespace AS3 {
class Value;
class VM;
namespace Impl {
class CompareValuePtr {
public:
    const bool Desc;
    VM& Vm;
    const Value& Func;
};
}}}
namespace Alg {
template<class Array, class Compare>
bool QuickSortSlicedSafe(Array& arr, unsigned long long start, unsigned long long end, Compare less);
template<class Array, class Compare>
bool QuickSortSafe(Array& arr, Compare less);
}}

// src: PC_PDB_2019 0x14215fac0
template<>
bool Scaleform::Alg::QuickSortSafe(
    Scaleform::ArrayDH<Scaleform::Pair<const Scaleform::GFx::AS3::Value*, unsigned long>, 2, Scaleform::ArrayDefaultPolicy>& arr,
    Scaleform::GFx::AS3::Impl::CompareValuePtr less)
{
    return QuickSortSlicedSafe(arr, 0, arr.Size, less);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_Pair_Value

// @f4 0x14215faf0  Scaleform/kernel/sf_alg.h:408
namespace ns_Scaleform_Alg_QuickSortSafe_CompareAsNumber {
// src: PC_PDB_2019 0x14215faf0

namespace Scaleform {

struct ArrayDefaultPolicy {
    int unk00;
};

namespace GFx {

namespace AS3 {

class Value {
public:
    int unk00;
};

namespace Impl {

template<class A, class B, class C>
struct Triple {
    A first;
    B second;
    C third;
};

class CompareAsNumber {
public:
    const bool Desc;
};

} // namespace Impl
} // namespace AS3
} // namespace GFx

template<class T, int N, class P>
class ArrayDH {
    void* pData;
    unsigned __int64 uiSize;
    unsigned __int64 uiCapacity;
public:
    unsigned __int64 size() const { return uiSize; }
};

namespace Alg {

template<class C, class Less>
bool QuickSortSlicedSafe(C& arr, unsigned __int64 uStart, unsigned __int64 uEnd, Less less);

} // namespace Alg
} // namespace Scaleform

bool Scaleform_Alg_QuickSortSafe_CompareAsNumber(
    Scaleform::ArrayDH<
        Scaleform::GFx::AS3::Impl::Triple<double, Scaleform::GFx::AS3::Value const*, unsigned long>,
        2,
        Scaleform::ArrayDefaultPolicy
    >& arr,
    Scaleform::GFx::AS3::Impl::CompareAsNumber less)
{
    return Scaleform::Alg::QuickSortSlicedSafe(arr, 0, arr.size(), less);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_CompareAsNumber

// @f4 0x14215fb10  Scaleform/kernel/sf_alg.h:408
namespace ns_Scaleform_Alg_QuickSortSafe_CompareAsString {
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

void Scaleform_Alg_QuickSortSlicedSafe_CompareAsString(Object2*, int, void*, void*);

void Scaleform_Alg_QuickSortSafe_CompareAsString(Object2* apArg1, Object* less)
{
    StackObj30 tmp;
    void* value = apArg1->m8;
    tmp.m0 = less->m0;
    tmp.m2 = less->m2;
    Scaleform_Alg_QuickSortSlicedSafe_CompareAsString(apArg1, 0, value, &tmp);
}
}   // namespace ns_Scaleform_Alg_QuickSortSafe_CompareAsString

// @f4 0x142160e50  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_long {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform { namespace GFx { namespace AS3 {

class VM
{
};

class CheckResult
{
};

class Value
{
    uint8_t unknown000[0x20];
public:
    CheckResult Convert2Int32(long & result) const;
};

} } }

void Scaleform_GFx_AS3_ReadArg_long(Scaleform::GFx::AS3::VM & vm, unsigned int n, long & result, unsigned int argc, const Scaleform::GFx::AS3::Value * argv)
{
    if (argc > n)
        argv[n].Convert2Int32(result);
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_long

// @f4 0x142160e80  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_unsigned_long {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult
{
public:
    unsigned long unk00;
};

class VM;

class Value
{
public:
    unsigned long Flags;
    class Extra
    {
    public:
        unsigned long long unk00;
    } Bonus;
    class VU
    {
    public:
        unsigned long long unk00;
        unsigned long long unk08;
    } value;

    CheckResult Convert2UInt32(unsigned long& result) const;
};

// src: PC_PDB_2019 0x142160e80
template <typename T>
void ReadArg(VM& vm, unsigned int n, T& result, unsigned int argc, Value const* argv)
{
    if (argc > n)
        argv[n].Convert2UInt32(result);
}

template void ReadArg<unsigned long>(VM&, unsigned int, unsigned long&, unsigned int, Value const*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_unsigned_long

// @f4 0x142160eb0  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_double {
// src: PC_PDB_2019 0x142160eb0

namespace Scaleform {
namespace GFx {
namespace AS3 {

class CheckResult {
public:
    unsigned char Status;
};

class Value {
public:
    unsigned long Flags;
    unsigned long unk04;
    unsigned __int64 Bonus;
    unsigned __int64 valueLo;
    unsigned __int64 valueHi;

    CheckResult Convert2Number(double& result) const;
};

class VM {
public:
    unsigned char Initialized;
};

void ReadArg(VM& vm, unsigned int n, double& result, unsigned int argc, Value const* argv)
{
    if (argc > n)
    {
        argv[n].Convert2Number(result);
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_double

// @f4 0x142160ee0  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray {
// src: PC_PDB_2019 0x142160ee0
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_utils_ByteArrayTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void ReadArg(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_utils_ByteArrayTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_utils_ByteArray

// @f4 0x142160fc0  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_net_URLRequest {
// src: PC_PDB_2019 0x142160fc0
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_net_URLRequestTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
} } }
using namespace Scaleform::GFx::AS3;
void Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_net_URLRequest(VM &vm, unsigned int n, void *& result, unsigned int argc, const Value *argv)
{
    if (argc > n) {
        Value tmp;
        Impl::CoerceInternal(vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_net_URLRequestTI), tmp, argv[n]);
        result = tmp.Object;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_AS3_Instances_fl_net_URLRequest

// @f4 0x142161030  Scaleform/gfx/as3/as3_marshalling.h:2617
namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_ASString {
namespace Scaleform { namespace GFx {
class ASStringManager;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    union { ASStringNode* pLower; ASStringNode* pNextAlloc; };
    unsigned long RefCount, HashFlags;
    unsigned Size;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASStringManager {
    unsigned char allocationState[64];
public:
    ASStringNode EmptyStringNode, NullStringNode;
};

class ASConstString {
protected:
    ASStringNode* pNode;
};

class ASString : public ASConstString {
public:
    void SetNull() {
        ASStringNode* node = &pNode->pManager->NullStringNode;
        node->AddRef();
        pNode->Release();
        pNode = node;
    }
};

namespace AS3 {
class VM;

class CheckResult {
    bool Result;
public:
    explicit CheckResult(bool result) : Result(result) {}
};

class Value {
    enum KindType { kString = 10, kObject = 12, kLastObject = 15 };
    unsigned long Flags;
    unsigned __int64 Bonus;
    union VU { void* VObject; unsigned __int64 raw[2]; } value;
public:
    bool IsNull() const {
        const unsigned long kind = Flags & 0x1f;
        return ((kind >= kObject && kind <= kLastObject) || kind == kString) && !value.VObject;
    }
    CheckResult Convert2String(ASString&) const;
};

template<class T> void ReadArg(VM&, unsigned, T&, unsigned, const Value*);

// src: PC_PDB_2019 0x142161030
template<>
void ReadArg<ASString>(VM&, unsigned n, ASString& result, unsigned argc, const Value* argv) {
    if (argc > n) {
        // Q14: Index directly in both branches instead of binding a local reference.
        if (argv[n].IsNull())
            result.SetNull();
        else
            argv[n].Convert2String(result);
    }
}
}}}
}   // namespace ns_Scaleform_GFx_AS3_ReadArg_Scaleform_GFx_ASString

// @f4 0x1421610c0  Scaleform/kernel/sf_hash.h:291
namespace ns_Scaleform_HashSetBase_RemoveAlt_Instances {
struct ASStringNode { uint8_t unk00[0x1C]; uint32_t hashFlags; };
struct Namespace {
    uint8_t unk00[0x28];
    int64_t kindBits;
    uint64_t unk30;
    ASStringNode* uriNode;
};

__forceinline uintptr_t HashNs(Namespace* ns) {
    uint32_t h = (ns->uriNode->hashFlags & 0xFFFFFFu) << 2;
    uint32_t k = (uint32_t)((ns->kindBits << 60) >> 60);
    return (uintptr_t)k ^ (uintptr_t)h;
}

struct Entry {
    intptr_t NextInChain;
    Namespace* Value;

    __forceinline Entry(const Entry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline uintptr_t GetCachedHash(uintptr_t mask) const { return HashNs(Value) & mask; }
    __forceinline void Clear() { NextInChain = -2; }
};

struct HashSetBase {
    TableType* pTable;
    __forceinline Entry& E(uintptr_t i) { return *(((Entry*)(pTable + 1)) + i); }
    void RemoveAlt(Namespace* const& key);
};

// src: PC_PDB_2019 0x1421610c0
void HashSetBase::RemoveAlt(Namespace* const& key) {
    if (pTable == 0) return;
    uintptr_t hashValue = HashNs(key);
    intptr_t index = (intptr_t)(hashValue & pTable->SizeMask);
    Entry* e = &E((uintptr_t)index);
    if (e->IsEmpty() || e->GetCachedHash(pTable->SizeMask) != (uintptr_t)index) {
        return;
    }
    intptr_t naturalIndex = index;
    intptr_t prevIndex = -1;
    while (e->GetCachedHash(pTable->SizeMask) != (uintptr_t)naturalIndex || e->Value != key) {
        prevIndex = index;
        index = e->NextInChain;
        if (index == -1) return;
        e = &E((uintptr_t)index);
    }
    if (naturalIndex == index) {
        intptr_t nextIndex = e->NextInChain;
        if (nextIndex != -1) {
            Entry* nextEntry = &E((uintptr_t)nextIndex);
            e->Clear();
            new (e) Entry(*nextEntry);
            e = nextEntry;
        }
    } else {
        E((uintptr_t)prevIndex).NextInChain = e->NextInChain;
    }
    e->Clear();
    pTable->EntryCount--;
}
}   // namespace ns_Scaleform_HashSetBase_RemoveAlt_Instances

// @f4 0x142161320  Scaleform/kernel/sf_alg.h:654
namespace ns_Scaleform_Alg_ReverseArray_AS3 {
namespace Scaleform {

typedef size_t UPInt;
typedef ptrdiff_t SPInt;

struct ArrayDefaultPolicy {
    UPInt Capacity;
};

class MemoryHeap;

// ArrayDH<T, SID, SizePolicy>: Scaleform's dynamic array allocated on an explicit heap.
template <class T, int SID, class SizePolicy>
class ArrayDH {
public:
    UPInt GetSize() const { return Size; }
    T& operator[](UPInt index) { return Data[index]; }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
    MemoryHeap* pHeap;
};

namespace GFx {
namespace AS3 {

class Value {
public:
    void Swap(Value& other);

    unsigned long Flags;
    void* Bonus;
    void* value;
    void* value2;
};

} // namespace AS3
} // namespace GFx

namespace Alg {

template <class Array>
void ReverseArray(Array& arr) {
    SPInt from = 0;
    SPInt to = arr.GetSize() - 1;
    while (from < to) {
        arr[from].Swap(arr[to]);
        ++from;
        --to;
    }
}

// src: PC_PDB_2019 0x142161320
template void ReverseArray<ArrayDH<GFx::AS3::Value, 2, ArrayDefaultPolicy> >(
    ArrayDH<GFx::AS3::Value, 2, ArrayDefaultPolicy>& arr);

} // namespace Alg
} // namespace Scaleform
}   // namespace ns_Scaleform_Alg_ReverseArray_AS3

// @f4 0x1421613a0  Scaleform/kernel/sf_hash.h:263
namespace ns_Scaleform_HashSetBase_Set_uint64 {
typedef uint64_t UPInt;
typedef int64_t SPInt;

struct Value
{
    Value& Scaleform_GFx_AS3_Value_Assign_AS3_All(const Value& source);   // Assign

    char data[0x20];
};

// HashNode<uint64, Value>::NodeRef
struct LocalNodeRef
{
    const uint64_t* pFirst;
    const Value* pSecond;
};

struct Entry
{
    bool IsEmpty() const { return nextInChain == -2; }
    UPInt GetCachedHash(UPInt) const { return hashValue; }

    SPInt nextInChain;        // 0x00
    UPInt hashValue;          // 0x08
    uint64_t first;                     // 0x10
    Value second;             // 0x18
};

struct TableType
{
    UPInt entryCount;         // 0x00
    UPInt sizeMask;           // 0x08
    Entry entries[1];         // 0x10
};

inline UPInt SDBM_Hash(const void* dataIn, UPInt size, UPInt seed = 5381)
{
    const uint8_t* data = (const uint8_t*)dataIn;
    UPInt h = seed;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (UPInt)data[size];
    }
    return h;
}

class HashSet
{
public:
    Entry& E(UPInt index) const { return pTable->entries[index]; }
    void Scaleform_HashSetBase_add_Value_AllocatorDH(void* pmemAddr, const LocalNodeRef& key, UPInt hashValue);   // add
    void Scaleform_HashSetBase_Set_uint64(void* pmemAddr, const LocalNodeRef& key);                              // Set

    SPInt FindIndex(const uint64_t& key, UPInt hashValue) const
    {
        UPInt index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || e->GetCachedHash(pTable->sizeMask) != index)
            return -1;
        for (;;)
        {
            if (e->GetCachedHash(pTable->sizeMask) == hashValue && e->first == key)
                return index;
            index = e->nextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

void HashSet::Scaleform_HashSetBase_Set_uint64(void* pmemAddr, const LocalNodeRef& key)
{
    UPInt hashValue = SDBM_Hash(key.pFirst, sizeof(uint64_t));
    if (pTable)
    {
        SPInt index = FindIndex(*key.pFirst, hashValue & pTable->sizeMask);
        if (index >= 0)
        {
            Entry& entry = E(index);
            entry.first = *key.pFirst;
            entry.second.Scaleform_GFx_AS3_Value_Assign_AS3_All(*key.pSecond);
            return;
        }
    }
    Scaleform_HashSetBase_add_Value_AllocatorDH(pmemAddr, key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_Set_uint64

// @f4 0x142161530  Scaleform/kernel/sf_alg.h:31
namespace ns_Scaleform_Alg_Swap_Triple {
struct ASStringNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
};

struct Holder {
    ASStringNode* ptr;
    uint64_t unk08;
    uint32_t unk10;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* object);

void Scaleform_Alg_Swap_Triple(Holder* a, Holder* b)
{
    ASStringNode* aPtr = a->ptr;
    ++aPtr->refCount;

    ASStringNode* aOld = a->ptr;
    uint64_t aUnk08 = a->unk08;
    uint32_t aUnk10 = a->unk10;

    ASStringNode* bPtr = b->ptr;
    ++bPtr->refCount;

    ASStringNode* aOldPtr = a->ptr;
    if (--aOldPtr->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(aOldPtr);

    a->ptr = bPtr;
    a->unk08 = b->unk08;
    a->unk10 = b->unk10;

    ++aPtr->refCount;

    ASStringNode* bOldPtr = b->ptr;
    if (--bOldPtr->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(bOldPtr);

    b->ptr = aPtr;
    b->unk08 = aUnk08;
    b->unk10 = aUnk10;

    if (--aPtr->refCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(aPtr);
}
}   // namespace ns_Scaleform_Alg_Swap_Triple

// @f4 0x1421615d0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_NamespaceInstanceFactory {
struct ASStringNode {
    uint8_t unk00[0x1C];
    uint32_t hashFlags;
};

struct Namespace {
    uint8_t unk00[0x28];
    int64_t kindBits;
    uint64_t unk30;
    ASStringNode* uriNode;
};

struct Entry {
    intptr_t NextInChain;
    Namespace* Value;

    __forceinline Entry(const Entry& e) : NextInChain(e.NextInChain), Value(e.Value) {}
    __forceinline bool IsEmpty() const { return NextInChain == -2; }
    __forceinline void SetValue(Namespace* const& v) { Value = v; }
};

struct HashSetBase {
    TableType* pTable;

    __forceinline Entry& E(uintptr_t index) {
        return *(((Entry*)(pTable + 1)) + index);
    }
    __forceinline void CheckExpand(void* pmemAddr);
    void add(void* pmemAddr, Namespace* const& key, uintptr_t hashValue);
};

extern void Scaleform_HashSetBase_setRawCapacity_NamespaceInstanceFactory(HashSetBase* self, void* pmemAddr, uintptr_t newSize);

__forceinline void HashSetBase::CheckExpand(void* pmemAddr) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_NamespaceInstanceFactory(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_NamespaceInstanceFactory(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
}

__forceinline uintptr_t HashNs(Namespace* ns) {
    uint32_t h = (ns->uriNode->hashFlags & 0xFFFFFFu) << 2;
    uint32_t k = (uint32_t)((ns->kindBits << 60) >> 60);
    return (uintptr_t)k ^ (uintptr_t)h;
}

// src: PC_PDB_2019 0x1421615d0
void HashSetBase::add(void* pmemAddr, Namespace* const& key, uintptr_t hashValue) {
    CheckExpand(pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;

    intptr_t index = (intptr_t)hashValue;
    Entry* naturalEntry = &E((uintptr_t)index);
    if (naturalEntry->IsEmpty()) {
        naturalEntry->NextInChain = -1;
        naturalEntry->SetValue(key);
    } else {
        intptr_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & (intptr_t)pTable->SizeMask;
        } while (!E((uintptr_t)blankIndex).IsEmpty());

        Entry* blankEntry = &E((uintptr_t)blankIndex);
        if ((HashNs(naturalEntry->Value) & pTable->SizeMask) == (uintptr_t)index) {
            new (blankEntry) Entry(*naturalEntry);
            naturalEntry->SetValue(key);
            naturalEntry->NextInChain = blankIndex;
        } else {
            intptr_t collidedIndex = (intptr_t)(HashNs(naturalEntry->Value) & pTable->SizeMask);
            for (;;) {
                Entry* e = &E((uintptr_t)collidedIndex);
                if (e->NextInChain == index) {
                    new (blankEntry) Entry(*naturalEntry);
                    e->NextInChain = blankIndex;
                    break;
                }
                collidedIndex = e->NextInChain;
            }
            naturalEntry->SetValue(key);
            naturalEntry->NextInChain = -1;
        }
    }
}
}   // namespace ns_Scaleform_HashSetBase_add_NamespaceInstanceFactory

// @f4 0x142161760  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_Obj_All {
extern "C" {
void __fastcall Scaleform_HashSetBase_CheckExpand_ConstStringKey(void* self, void* pmemAddr);
}

namespace Scaleform {

struct HashNode {
    uint64_t First;
    uint64_t Second;
};

struct Entry {
    int64_t NextInChain;
    uint64_t HashValue;
    HashNode Value;
    Entry(const Entry& e) : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value) {}
    bool IsEmpty() const { return NextInChain == -2; }
};

struct TableType {
    uint64_t EntryCount;
    uint64_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(int64_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode& key, uint64_t hashValue);
};

// Inserts a cached-hash key-value node into the coalesced hash set.
// src: PC_PDB_2019 0x142161760
void HashSetBase::add(void* pmemAddr, const HashNode& key, uint64_t hashValue) {
    Scaleform_HashSetBase_CheckExpand_ConstStringKey(this, pmemAddr);
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    int64_t index = (int64_t)hashValue;
    Entry* naturalEntry = &E(index);
    if (naturalEntry->IsEmpty()) {
        naturalEntry->NextInChain = -1;
        naturalEntry->Value = key;
    } else {
        int64_t blankIndex = index;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (!E(blankIndex).IsEmpty());
        Entry* blankEntry = &E(blankIndex);
        uint64_t naturalHashValue = naturalEntry->HashValue;
        if (naturalHashValue == (uint64_t)index) {
            new (blankEntry) Entry(*naturalEntry);
            naturalEntry->Value = key;
            naturalEntry->NextInChain = blankIndex;
        } else {
            Entry* e = &E((int64_t)naturalHashValue);
            while (e->NextInChain != index) {
                e = &E(e->NextInChain);
            }
            new (blankEntry) Entry(*naturalEntry);
            e->NextInChain = blankIndex;
            naturalEntry->Value = key;
            naturalEntry->NextInChain = -1;
        }
    }
    naturalEntry->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_Obj_All

// @f4 0x1421618a0  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_AS3_Value_FixedSizeHash_AllocatorDH {
extern "C" {
void __fastcall Scaleform_HashSetBase_setRawCapacity_Value_AllocatorDH(void* self, void* pmemAddr, size_t newSize);
void __fastcall Scaleform_HashsetCachedNodeEntry_ctor_uint64_AS3_Value_int64(void* dst, const void* src, intptr_t next);
void __fastcall Scaleform_HashsetCachedNodeEntry_ctor_uint64_GFx_AS3_Value(void* dst, const void* src);
void __fastcall Scaleform_GFx_AS3_Value_Assign_AS3_All(void* dst, const void* src);
}

namespace Scaleform {

struct LocalValue {
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    uint64_t v0;
    uint64_t v1;
};

struct HashNode {
    uint64_t First;
    LocalValue Second;
};

struct Entry {
    intptr_t NextInChain;
    size_t HashValue;
    HashNode Value;
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
    Entry Entries[1];
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return pTable->Entries[index]; }
    void add(void* pmemAddr, const HashNode& key, size_t hashValue);
};

// Inserts a cached uint64-Value entry into the coalesced hash set.
// src: PC_PDB_2019 0x1421618a0
void HashSetBase::add(void* pmemAddr, const HashNode& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_Value_AllocatorDH(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_Value_AllocatorDH(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        Scaleform_HashsetCachedNodeEntry_ctor_uint64_AS3_Value_int64(pe, &key, -1);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            if (pblank) {
                Scaleform_HashsetCachedNodeEntry_ctor_uint64_GFx_AS3_Value(pblank, pe);
            }
            pe->Value.First = key.First;
            Scaleform_GFx_AS3_Value_Assign_AS3_All(&pe->Value.Second, &key.Second);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            if (pblank) {
                Scaleform_HashsetCachedNodeEntry_ctor_uint64_GFx_AS3_Value(pblank, pe);
            }
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->Value.First = key.First;
            Scaleform_GFx_AS3_Value_Assign_AS3_All(&pe->Value.Second, &key.Second);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_AS3_Value_FixedSizeHash_AllocatorDH

// @f4 0x142161a10  Scaleform/kernel/sf_hash.h:741
namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_Obj_All_2 {
extern void Scaleform_HashSetBase_setRawCapacity_ConstStringKey(void* self, void* pmemAddr, size_t newSize);

namespace Scaleform {

struct NodeRef {
    void* const* pFirst;
    void* const* pSecond;
};

struct HashNode {
    void* First;
    void* Second;
    HashNode(const HashNode& o) : First(o.First), Second(o.Second) {}
    void operator=(const NodeRef& o) { First = *o.pFirst; Second = *o.pSecond; }
};

struct Entry {
    intptr_t NextInChain;
    size_t HashValue;
    HashNode Value;
    Entry(const Entry& o) : NextInChain(o.NextInChain), HashValue(o.HashValue), Value(o.Value) {}
    void SetValue(const NodeRef& key) { Value = key; }
};

struct TableType {
    size_t EntryCount;
    size_t SizeMask;
};

struct HashSetBase {
    TableType* pTable;
    Entry& E(size_t index) { return ((Entry*)(pTable + 1))[index]; }
    void add(void* pmemAddr, const NodeRef& key, size_t hashValue);
};

// Inserts a cached-hash key-value entry into the coalesced hash set, expanding when over 80% full.
// src: PC_PDB_2019 0x142161a10
void HashSetBase::add(void* pmemAddr, const NodeRef& key, size_t hashValue) {
    if (pTable == 0) {
        Scaleform_HashSetBase_setRawCapacity_ConstStringKey(this, pmemAddr, 8);
    } else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4) {
        Scaleform_HashSetBase_setRawCapacity_ConstStringKey(this, pmemAddr, (pTable->SizeMask + 1) * 2);
    }
    hashValue &= pTable->SizeMask;
    pTable->EntryCount++;
    Entry* pe = &E(hashValue);
    if (pe->NextInChain == -2) {
        pe->NextInChain = -1;
        pe->SetValue(key);
    } else {
        size_t blankIndex = hashValue;
        do {
            blankIndex = (blankIndex + 1) & pTable->SizeMask;
        } while (E(blankIndex).NextInChain != -2);
        Entry* pblank = &E(blankIndex);
        size_t naturalIndex = pe->HashValue;
        if (naturalIndex == hashValue) {
            new (pblank) Entry(*pe);
            pe->SetValue(key);
            pe->NextInChain = (intptr_t)blankIndex;
        } else {
            Entry* pprev = &E(naturalIndex);
            while (pprev->NextInChain != (intptr_t)hashValue) {
                pprev = &E(pprev->NextInChain);
            }
            new (pblank) Entry(*pe);
            pprev->NextInChain = (intptr_t)blankIndex;
            pe->SetValue(key);
            pe->NextInChain = -1;
        }
    }
    pe->HashValue = hashValue;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_HashSetBase_add_HashNode_GFx_AS3_AS3_Obj_All_2

// @f4 0x142161ed0  Scaleform/kernel/sf_hash.h:681
namespace ns_Scaleform_HashSetBase_findIndex_AS3 {
// src: PC_PDB_2019 0x142161ed0 (declaration types; members are read and written at byte offsets)
// Scaleform::HashSetBase<GFx::AS3::Value, Value::HashFunctor, ...>::findIndex<Value>(const Value&) const (symbols file)

// Scaleform::GFx::AS3::Value
class LocalValue;

// Scaleform::GFx::AS3::Value::HashFunctor
struct LocalHashFunctor
{
    // operator()(const Value&) const
    uint64_t Scaleform_GFx_AS3_Value_HashFunctor_operator_call(const LocalValue& v) const;
};

// Scaleform::HashSetBase<Value, Value::HashFunctor, Value::HashFunctor, AllocatorGH<Value, 2>, HashsetCachedEntry<Value, Value::HashFunctor> >
class HashSet
{
public:
    struct TableType
    {
        uint64_t EntryCount;
        uint64_t SizeMask;
    };

    // findIndexCore<Value>(const Value&, UPInt) const
    int64_t Scaleform_HashSetBase_findIndexCore_Value_HashFunctor(const LocalValue& key, uint64_t hashValue) const;

    int64_t Scaleform_HashSetBase_findIndex_AS3(const LocalValue& key) const;

    TableType* pTable;
};

int64_t HashSet::Scaleform_HashSetBase_findIndex_AS3(const LocalValue& key) const
{
    if (pTable == 0) {
        return -1;
    }
    uint64_t hashValue = LocalHashFunctor().Scaleform_GFx_AS3_Value_HashFunctor_operator_call(key) & pTable->SizeMask;
    return Scaleform_HashSetBase_findIndexCore_Value_HashFunctor(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndex_AS3

// @f4 0x142161f30  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_ConstStringKey {
namespace Scaleform {
class String { public: static size_t BernsteinHashFunction(const void* pdataIn, size_t size, size_t seed = 5381); };
template <class C, class U, class HashF>
struct HashNode {
    C First;
    U Second;
    struct NodeHashF {};
    struct NodeAltHashF {
        template <class K> size_t operator()(const K& key) const { return HashF()(key); }
    };
};
template <class C, int SID> struct AllocatorGH {};
template <class C, class HashF>
class HashsetCachedNodeEntry {
public:
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase {
public:
    struct TableType { size_t EntryCount; size_t SizeMask; };
private:
    template <class K> intptr_t findIndexAlt(const K& key) const;
    template <class K> intptr_t findIndexCore(const K& key, size_t hashValue) const;
    TableType* pTable;
};
namespace GFx { namespace AS3 {
struct ClassInfo;
namespace Instances { namespace fl {
struct ConstStringKey { const char* pStr; };
class ConstStringHashFn {
public:
    size_t operator()(const ConstStringKey& key) const { return String::BernsteinHashFunction(key.pStr, strlen(key.pStr)); }
};
}}
}}
}

using namespace Scaleform;
using namespace Scaleform::GFx::AS3;
typedef Instances::fl::ConstStringKey CSKey;
typedef HashNode<CSKey, const ClassInfo*, Instances::fl::ConstStringHashFn> CSNode;
typedef HashSetBase<CSNode, CSNode::NodeHashF, CSNode::NodeAltHashF, AllocatorGH<CSKey, 328>, HashsetCachedNodeEntry<CSNode, CSNode::NodeHashF> > CSHash;

// src: PC_PDB_2019 0x142161f30
template <>
template <>
intptr_t CSHash::findIndexAlt<CSKey>(const CSKey& key) const {
    if (pTable == 0)
        return -1;
    size_t hashValue = CSNode::NodeAltHashF()(key) & pTable->SizeMask;
    return findIndexCore(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_ConstStringKey

// @f4 0x142161fd0  Scaleform/kernel/sf_hash.h:690
namespace ns_Scaleform_HashSetBase_findIndexAlt_uint64 {
// Scaleform HashSetBase<HashNode<uint32_t, V>, FixedSizeHash<uint32_t>, ...>::findIndex (cached-hash entries).

typedef uint64_t UPInt;
typedef int64_t SPInt;

inline UPInt SDBM_Hash(const void* dataIn, UPInt size, UPInt seed = 5381)
{
    const uint8_t* data = (const uint8_t*)dataIn;
    UPInt h = seed;
    while (size > 0)
    {
        size--;
        h = (h << 16) + (h << 6) - h + (UPInt)data[size];
    }
    return h;
}

struct ASString { UPInt pNode; };

struct LocalFixedSizeHash
{
    UPInt operator()(const ASString& data) const
    {
        unsigned char* p = (unsigned char*)&data;
        int size = sizeof(ASString);
        return SDBM_Hash(p, size);
    }
};

struct Node
{
    ASString first;
    char second[0x20];

    bool operator==(const ASString& key) const { return first.pNode == key.pNode; }
};

struct Entry
{
    UPInt nextInChain;    // 0x00: -2 when the slot is empty, -1 at the end of a chain
    UPInt hashValue;      // 0x08
    Node value;           // 0x10

    bool IsEmpty() const { return nextInChain == (UPInt)-2; }
    UPInt GetCachedHash(UPInt maskValue) const { return hashValue; }
};

struct TableType
{
    UPInt entryCount;
    UPInt sizeMask;
};

struct HashSet
{
    TableType* table;

    const Entry& E(UPInt index) const
    {
        return ((const Entry*)(table + 1))[index];
    }

    SPInt FindIndexCore(const ASString& key, UPInt hashValue) const
    {
        UPInt index = hashValue;
        const Entry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(table->sizeMask) != index))
            return -1;

        for (;;)
        {
            if (e->GetCachedHash(table->sizeMask) == hashValue && e->value == key)
                return index;

            index = e->nextInChain;
            if (index == (UPInt)-1)
                break;

            e = &E(index);
        }
        return -1;
    }

    SPInt Scaleform_HashSetBase_findIndexAlt_uint64(const ASString& key) const;
};

SPInt HashSet::Scaleform_HashSetBase_findIndexAlt_uint64(const ASString& key) const
{
    if (!table)
        return -1;
    UPInt hashValue = LocalFixedSizeHash()(key) & table->sizeMask;
    return FindIndexCore(key, hashValue);
}
}   // namespace ns_Scaleform_HashSetBase_findIndexAlt_uint64

// @f4 0x142162060  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_ConstStringKey {
// src: PC_PDB_2019 0x142162060
// Scaleform HashSetBase<HashNode<ConstStringKey, const ClassInfo*>>::findIndexCore<ConstStringKey>: walks the
// natural bucket chain (cached hashes) and returns the index of the entry whose name equals the key, or -1.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ClassInfo;

namespace Instances
{
namespace fl
{
struct ConstStringKey
{
    bool operator==(const ConstStringKey& other) const { return strcmp(pStr, other.pStr) == 0; }

    const char* pStr;
};

class ConstStringHashFn
{
};
}
}
}
}

template <class T, int SID>
struct AllocatorGH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    bool operator==(const C& key) const { return First == key; }
    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashF()(Value) & maskValue; }

    __int64 NextInChain;
    C Value;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    unsigned __int64 GetCachedHash(unsigned __int64 maskValue) const { return HashValue; }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

private:
    const Entry& E(unsigned __int64 index) const { return reinterpret_cast<const Entry*>(pTable + 1)[index]; }

    template <class K>
    __int64 findIndex(const K& key) const
    {
        if (!pTable)
            return -1;
        unsigned __int64 hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const
    {
        unsigned __int64 index = hashValue;
        const Entry* e = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        for (;;)
        {
            if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
                return index;
            index = e->NextInChain;
            if (index == (unsigned __int64)-1)
                break;
            e = &E(index);
        }
        return -1;
    }

    TableType* pTable;
};

typedef GFx::AS3::Instances::fl::ConstStringKey ClassKey;
typedef HashNode<ClassKey, const GFx::AS3::ClassInfo*, GFx::AS3::Instances::fl::ConstStringHashFn> ClassNode;
typedef HashsetCachedNodeEntry<ClassNode, ClassNode::NodeHashF> ClassEntry;

template <>
template <>
__int64 HashSetBase<ClassNode, ClassNode::NodeHashF, ClassNode::NodeAltHashF, AllocatorGH<ClassKey, 328>,
                    ClassEntry>::findIndexCore<ClassKey>(const ClassKey& key, unsigned __int64 hashValue) const
{
    unsigned __int64 index = hashValue;
    const ClassEntry* e = &E(index);
    if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
        return -1;
    for (;;)
    {
        if ((e->GetCachedHash(pTable->SizeMask) == hashValue) && (e->Value == key))
            return index;
        index = e->NextInChain;
        if (index == (unsigned __int64)-1)
            break;
        e = &E(index);
    }
    return -1;
}
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_ConstStringKey

// @f4 0x1421620f0  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_Namespace {
// src: PDB 1.10.155 - Scaleform string intern node
struct ASStringNode
{
    char pad[0x18];
    unsigned int RefCount;
    unsigned int HashFlags;
    unsigned int Size;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Instances::fl::Namespace
struct NamespaceObject
{
    char pad0[0x28];
    __int64 Kind : 4;
    unsigned __int64 IsInterface : 1;
    void* VMRef;
    ASStringNode* UriNode;
};

// src: PDB 1.10.155 - Scaleform::GFx::AS3::NamespaceKey
struct NamespaceKey
{
    unsigned int Kind;
    char pad4[4];
    ASStringNode* UriNode;
};

// Hash of a namespace object: its kind mixed with the URI string's hash flags.
static __forceinline unsigned __int64 NamespaceHash(const NamespaceObject* ns, unsigned __int64 sizeMask)
{
    return (((unsigned __int64)(unsigned int)ns->Kind) ^
            ((unsigned __int64)((ns->UriNode->HashFlags & 0xFFFFFFu) << 2))) & sizeMask;
}

struct TableEntry
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
};

struct TableHeader
{
    unsigned __int64 EntryCount;
    unsigned __int64 SizeMask;
    TableEntry Entries[1];
};

struct NamespaceSet
{
    TableHeader* pTable;
};

// Scaleform_HashSetBase_findIndexCore_Namespace: find the index of the namespace matching the key.
unsigned __int64 Scaleform_HashSetBase_findIndexCore_Namespace(NamespaceSet* pSet, const NamespaceKey* key, unsigned __int64 hashValue)
{
    TableHeader* pTable = pSet->pTable;
    unsigned __int64 entryCount = hashValue;
    TableEntry* entry = &pTable->Entries[hashValue];

    if (entry->EntryCount == (unsigned __int64)-2 ||
        NamespaceHash((NamespaceObject*)entry->SizeMask, pTable->SizeMask) != hashValue)
        return (unsigned __int64)-1;

    while (NamespaceHash((NamespaceObject*)entry->SizeMask, pTable->SizeMask) != hashValue ||
           (int)((NamespaceObject*)entry->SizeMask)->Kind != (int)key->Kind ||
           ((NamespaceObject*)entry->SizeMask)->UriNode != key->UriNode)
    {
        entryCount = entry->EntryCount;
        if (entryCount == (unsigned __int64)-1)
            return (unsigned __int64)-1;
        entry = &pTable->Entries[entryCount];
    }

    return entryCount;
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Namespace

// @f4 0x142162240  Scaleform/kernel/sf_hash.h:700
namespace ns_Scaleform_HashSetBase_findIndexCore_Value_HashFunctor_AllocatorGH {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned __int64 Flags;
    unsigned __int64 Bonus;
    unsigned __int64 Data[2];
};

bool StrictEqual(const Value& a, const Value& b);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

struct CachedEntry {
    __int64 Next;
    unsigned __int64 Hash;
    Scaleform::GFx::AS3::Value Value;
};

struct HashSetTable {
    unsigned char Reserved[0x10];
    CachedEntry Entries[1];
};

struct HashSet {
    HashSetTable* pTable;

    // src: PC_PDB_2019 0x142162240
    __int64 FindIndexCore(const Scaleform::GFx::AS3::Value& key, unsigned __int64 hashValue) const;
};

__int64 HashSet::FindIndexCore(const Scaleform::GFx::AS3::Value& key, unsigned __int64 hashValue) const
{
    __int64 index = (__int64)hashValue;
    const CachedEntry* entry = &pTable->Entries[index];

    if (entry->Next == -2)
        return -1;
    if (entry->Hash != hashValue)
        return -1;

    for (;;) {
        if (entry->Hash == hashValue && Scaleform::GFx::AS3::StrictEqual(entry->Value, key))
            return index;
        index = entry->Next;
        if (index == -1)
            return -1;
        entry = &pTable->Entries[index];
    }
}
}   // namespace ns_Scaleform_HashSetBase_findIndexCore_Value_HashFunctor_AllocatorGH

// @f4 0x1421628c0  Scaleform/gfx/as3/as3_marshalling.h:875
void Scaleform_GFx_AS3_Value_Convert2Int32(void*, void*, void*, void*);

void* Scaleform_GFx_AS3_Impl_Coerce_Scaleform_GFx_AS3_Value_long_ctor(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    __int64 tmp;
    Scaleform_GFx_AS3_Value_Convert2Int32(apArg4, &tmp, apArg3, apArg4);
    return apArg1;
}

// @f4 0x1421628e0  Scaleform/gfx/as3/as3_marshalling.h:907
void Scaleform_GFx_AS3_Value_Convert2UInt32(void*, void*, void*, void*);

void* Scaleform_GFx_AS3_Impl_Coerce_Scaleform_GFx_AS3_Value_unsigned_long_ctor(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    __int64 tmp;
    Scaleform_GFx_AS3_Value_Convert2UInt32(apArg4, &tmp, apArg3, apArg4);
    return apArg1;
}

// @f4 0x142162900  Scaleform/gfx/as3/as3_marshalling.h:921
void Scaleform_GFx_AS3_Value_Convert2Number(void*, void*, void*, void*);

void* Scaleform_GFx_AS3_Impl_Coerce_Scaleform_GFx_AS3_Value_double_ctor(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    __int64 tmp;
    Scaleform_GFx_AS3_Value_Convert2Number(apArg4, &tmp, apArg3, apArg4);
    return apArg1;
}

// @f4 0x142162aa0  Scaleform/gfx/as3/as3_marshalling.h:826
namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_ASString {
struct StringManager;

struct ASStringNode {
    char pad0[8];
    StringManager* pManager;
    char pad1[8];
    int RefCount;
};

struct StringManager {
    char pad[0x68];
    ASStringNode EmptyString;
};

struct ASString {
    ASStringNode* pNode;
};

struct Value {
    unsigned int Flags;
    char pad0[8];
    void* value;
};

struct Coerce {
    char unused;
};

struct VM {
    char unused;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
extern "C" void Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* from, ASString* out);

extern "C" Coerce* Scaleform_GFx_AS3_Impl_Coerce_ctor_ASString(Coerce* self, VM& vm, ASString& to, const Value& from)
{
    Coerce* pThis = self;
    unsigned int flags = from.Flags & 0x1f;
    if (((flags - 12) <= 3) || flags == 10) {
        if (from.value == 0) {
            ASStringNode* pOld = to.pNode;
            ASStringNode* pNew = &pOld->pManager->EmptyString;
            ++pNew->RefCount;
            ASStringNode* pVictim = to.pNode;
            if (--pVictim->RefCount == 0)
                Scaleform_GFx_ASStringNode_ReleaseNode(pVictim);
            to.pNode = pNew;
            return pThis;
        }
    }
    ASString result;
    Scaleform_GFx_AS3_Value_Convert2String_ASString(&from, &result);
    return pThis;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Coerce_ctor_ASString

// @f4 0x142162b30  Scaleform/gfx/as3/as3_marshalling.h:297
namespace ns_Scaleform_GFx_AS3_Impl_Convert_Scaleform_GFx_AS3_Value_int_ctor {
namespace Scaleform { namespace GFx { namespace AS3 {

class CheckResult
{
public:
    bool ok;
};

class Value
{
public:
    CheckResult Convert2Int32(long& v) const;
    char data[0x20];
};

namespace Impl {

template <class From, class To>
struct Convert
{
    Convert(To& to, const From& from);
};

// src: PC_PDB_2019 0x142162b30
template <>
Convert<Value, int>::Convert(int& to, const Value& from)
{
    long v;
    if (from.Convert2Int32(v).ok)
        to = v;
}

}}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Convert_Scaleform_GFx_AS3_Value_int_ctor

// @f4 0x142162b70  Scaleform/gfx/as3/as3_marshalling.h:263
namespace ns_Scaleform_GFx_AS3_Impl_Convert_ctor {
namespace Scaleform
{
namespace GFx
{

class ASConstString
{
public:
    void* m0;
    void* m8;
    int m10;
};

class ASString_162b70 : public ASConstString
{
};

namespace AS3
{

class Value_162b70
{
public:
    unsigned long Flags;
    uint8_t pad08[8];
    void* value;
};

class CheckResult_162b70
{
public:
    uint8_t data[8];
};

namespace Impl
{

template <class A, class B>
class Convert;

template <>
class Convert<Scaleform::GFx::AS3::Value_162b70, Scaleform::GFx::ASString_162b70>
{
public:
    Convert(Scaleform::GFx::ASString_162b70& to, Scaleform::GFx::AS3::Value_162b70 const& from);
};

struct ASStringNode_162b70
{
    uint8_t pad0[0x18];
    int refCount;
};

struct ASStringHolder
{
    void* m0;
    void* m8;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode_162b70*);
extern "C" CheckResult_162b70 Scaleform_GFx_AS3_Value_Convert2String_ASString(Scaleform::GFx::AS3::Value_162b70 const*, CheckResult_162b70*, Scaleform::GFx::ASString_162b70&);

// src: PC_PDB_2019 0x142162b70
Convert<Scaleform::GFx::AS3::Value_162b70, Scaleform::GFx::ASString_162b70>::Convert(Scaleform::GFx::ASString_162b70& to, Scaleform::GFx::AS3::Value_162b70 const& from)
{
    unsigned int kind = (unsigned int)from.Flags & 0x1f;
    if ((kind - 0xc) <= 3 || kind == 0xa)
    {
        if (from.value == 0)
        {
            ASStringNode_162b70* node = (ASStringNode_162b70*)((ASStringHolder*)to.m0)->m8;
            node = (ASStringNode_162b70*)((uint8_t*)node + 0x68);
            ++node->refCount;
            ASStringNode_162b70* oldNode = (ASStringNode_162b70*)to.m0;
            if (--oldNode->refCount == 0)
            {
                Scaleform_GFx_ASStringNode_ReleaseNode(oldNode);
            }
            to.m0 = node;
            return;
        }
    }
    CheckResult_162b70 result;
    Scaleform_GFx_AS3_Value_Convert2String_ASString(&from, &result, to);
}

}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_Convert_ctor

// @f4 0x142162c00  Scaleform/gfx/as3/as3_marshalling.h:728
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_ulong {
// src: PC_PDB_2019 0x142162c00
// Scaleform AS3 ConvertUnsafe<unsigned long, Value>: stores the uint into the value (kind set to uint, the value
// union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    enum
    {
        kUInt = 3,
        kKindMask = 0x1f
    };

    struct VU
    {
        unsigned long V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(unsigned long v)
    {
        SetKind(kUInt);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

namespace Impl
{
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, const From& from);
};

template <>
ConvertUnsafe<unsigned long, Value>::ConvertUnsafe(Value& to, const unsigned long& from)
{
    to.AssignUnsafe(from);
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_ulong

// @f4 0x142162c30  Scaleform/gfx/as3/as3_marshalling.h:743
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_double_Scaleform_GFx_AS3_Value_ctor {
// src: PC_PDB_2019 0x142162c30
// Scaleform AS3 ConvertUnsafe<double, Value>: stores the value (kind set, the value union copied whole from a
// temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    enum
    {
        kThisKind = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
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

namespace Impl
{
template <class From, class To>
struct ConvertUnsafe
{
    ConvertUnsafe(To& to, const From& from);
};

template <>
ConvertUnsafe<double, Value>::ConvertUnsafe(Value& to, const double& from)
{
    to.AssignUnsafe(from);
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_double_Scaleform_GFx_AS3_Value_ctor

// @f4 0x142162cd0  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Class {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void* Scaleform_GFx_AS3_Value_AssignUnsafe_Class(void*, void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void* Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Class(void* apArg1, void* to, Object* from)
{
    Scaleform_GFx_AS3_Value_AssignUnsafe_Class(to, from->m0);
    if (from->m0 != 0)
    {
        if ((((unsigned __int64)from->m0) & 1) != 0)
        {
            from->m0 = (Object2*)((uint8_t*)from->m0 - 1);
            return apArg1;
        }
        if ((from->m0->m20 & 0x3fffff) != 0)
        {
            void* value3 = from->m0;
            from->m0->m20 = from->m0->m20 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3);
        }
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Class

// @f4 0x142162db0  Scaleform/gfx/as3/as3_marshalling.h:683
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Object {
namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl { class Object; } }
template <class T> class SPtr;
template <int N>
class RefCountBaseGC
{
public:
    uint32_t RefCount;
private:
    friend class Instances::fl::Object;
    void ReleaseInternal() const throw();
};

class Object : public RefCountBaseGC<328>
{
public:
    char pad[0x20 - 4];
    uint32_t refCountFlags;             // 0x20
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
public:
    void Release() const
    {
        uint32_t c = refCountFlags;
        if (c & 0x3FFFFF)
        {
            const_cast<Object*>(this)->refCountFlags = c - 1;
            ReleaseInternal();
        }
    }
};
}}

template <class T>
class SPtr
{
public:
    SPtr(const SPtr<T>& other);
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

class Value
{
public:
    void AssignUnsafe(AS3::Object* obj) throw();
    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

namespace Impl {

template <class T, class V> class ConvertUnsafe;

template <>
class ConvertUnsafe<SPtr<Instances::fl::Object>, Value>
{
public:
    ConvertUnsafe(Value& to, SPtr<Instances::fl::Object> from);
};

// src: PC_PDB_2019 0x142162db0
ConvertUnsafe<SPtr<Instances::fl::Object>, Value>::ConvertUnsafe(Value& to, SPtr<Instances::fl::Object> from)
{
    to.AssignUnsafe(from.pObject);
}

}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_ctor_Object

// @f4 0x142162f70  Scaleform/gfx/as3/as3_marshalling.h:698
namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_bool_Scaleform_GFx_AS3_Value_ctor {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    enum KindType { kBoolean = 1 };
    enum { kKindMask = 0x1f };

    union VU
    {
        bool BValue;
        double NValue;
        void* VObj[2];
    };

    void PickUnsafe(bool v)
    {
        Flags = (Flags & ~kKindMask) | kBoolean;
        VU t;
        t.BValue = v;
        value = t;
    }

    unsigned long Flags;
    void* Bonus;
    VU value;
};

namespace Impl {

template <class T, class V> class ConvertUnsafe;

template <>
class ConvertUnsafe<bool, Value>
{
public:
    ConvertUnsafe(Value& to, const bool& from);
};

// src: PC_PDB_2019 0x142162f70
ConvertUnsafe<bool, Value>::ConvertUnsafe(Value& to, const bool& from)
{
    to.PickUnsafe(from);
}

}
}}}
}   // namespace ns_Scaleform_GFx_AS3_Impl_ConvertUnsafe_bool_Scaleform_GFx_AS3_Value_ctor

// @f4 0x142162fb0  Scaleform/gfx/as3/as3_marshalling.h:1483
namespace ns_Scaleform_GFx_AS3_DefArgs1_Scaleform_GFx_AS3_Value_ctor {
struct Value
{
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

void Scaleform_GFx_AS3_Value_AddRefWeakRef(Value* value);
void Scaleform_GFx_AS3_Value_AddRefInternal(Value* value);

Value* Scaleform_GFx_AS3_DefArgs1_Scaleform_GFx_AS3_Value_ctor(Value* dest, Value* a0)
{
    dest->flags = a0->flags;
    dest->unk08 = a0->unk08;
    dest->unk10 = a0->unk10;
    dest->unk18 = a0->unk18;

    uint32_t flags = a0->flags;
    if ((int)(flags & 0x1F) > 9)
    {
        uint32_t shifted = flags >> 9;
        if ((uint8_t)shifted & 1)
            Scaleform_GFx_AS3_Value_AddRefWeakRef(a0);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(a0);
    }

    return dest;
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs1_Scaleform_GFx_AS3_Value_ctor

// @f4 0x142163080  Scaleform/gfx/as3/as3_marshalling.h:1497
namespace ns_Scaleform_GFx_AS3_DefArgs2_ctor_AS3_Obj_All {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value(const Value& src);

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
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

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

template <class A0, class A1>
struct DefArgs2
{
    DefArgs2(A0 a0, A1 a1);
    Value _0;
    Value _1;
};

// src: PC_PDB_2019 0x142163080
template <>
DefArgs2<const Value&, const Value&>::DefArgs2(const Value& a0, const Value& a1)
    : _0(a0), _1(a1)
{
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs2_ctor_AS3_Obj_All

// @f4 0x142163130  Scaleform/gfx/as3/as3_marshalling.h:1497
namespace ns_Scaleform_GFx_AS3_DefArgs2_Scaleform_GFx_AS3_Value_long_ctor {
struct Value;

struct Value {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Result {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t value;
};
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Value*);
void Scaleform_GFx_AS3_Value_AddRefInternal(Value*);

Result* Scaleform_GFx_AS3_DefArgs2_Scaleform_GFx_AS3_Value_long_ctor(Result* result, Value* a0, uint32_t a1)
{
    result->flags = a0->flags;
    result->unk08 = a0->unk08;
    result->unk10 = a0->unk10;
    result->unk18 = a0->unk18;

    uint32_t flags = a0->flags;
    if ((int32_t)(flags & 0x1f) > 9)
    {
        if ((uint8_t)((flags >> 9) & 1))
            Scaleform_GFx_AS3_Value_AddRefWeakRef(a0);
        else
            Scaleform_GFx_AS3_Value_AddRefInternal(a0);
    }

    result->value = a1;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs2_Scaleform_GFx_AS3_Value_long_ctor

// @f4 0x142163260  Scaleform/kernel/sf_hash.h:1147
namespace ns_Scaleform_HashNode_ctor_AS3_Obj_All {
namespace Scaleform { namespace GFx { namespace AS3 {

class Value
{
public:
    Value(const Value& src);

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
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

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

}}

template <class K>
struct FixedSizeHash {};

template <class C, class U, class HashF>
struct HashNode
{
    HashNode(const HashNode& src);
    C First;
    U Second;
};

// src: PC_PDB_2019 0x142163260
template <>
HashNode<unsigned __int64, GFx::AS3::Value, FixedSizeHash<unsigned __int64> >::HashNode(const HashNode& src)
    : First(src.First), Second(src.Second)
{
}

}
}   // namespace ns_Scaleform_HashNode_ctor_AS3_Obj_All

// @f4 0x1421632c0  Scaleform/kernel/sf_hash.h:1148
namespace ns_Scaleform_HashNode_ctor_uint64_GFx_AS3_Value_FixedSizeHash_NodeRef {
namespace Scaleform {

namespace GFx { namespace AS3 {

class Value
{
public:
    Value(const Value& src);

    bool IsWeakRef() const { return (Flags >> 9) & 1; }

    uint32_t Flags;     // 0x00
    uint32_t pad04;
    uint64_t v1;        // 0x08
    uint64_t v2;        // 0x10
    uint64_t v3;        // 0x18

private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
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

inline Value::Value(const Value& src)
    : Flags(src.Flags), v1(src.v1), v2(src.v2), v3(src.v3)
{
    src.AddRef();
}

}}

template <class T> struct FixedSizeHash {};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };

    HashNode(const NodeRef& src);

    C First;
    U Second;
};

// src: PC_PDB_2019 0x1421632c0
template <class C, class U, class HashF>
HashNode<C, U, HashF>::HashNode(const NodeRef& src)
    : First(*src.pFirst), Second(*src.pSecond)
{
}

template struct HashNode<unsigned __int64, GFx::AS3::Value, FixedSizeHash<unsigned __int64> >;

}
}   // namespace ns_Scaleform_HashNode_ctor_uint64_GFx_AS3_Value_FixedSizeHash_NodeRef

// @f4 0x1421633c0  Scaleform/kernel/sf_hash.h:153
namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_AS3_Value_HashFunctor {
// src: PC_PDB_2019 0x1421633c0
// Scaleform HashsetCachedEntry<AS3::Value, Value::HashFunctor> copy constructor: copies the chain link, cached hash
// and value, adding a reference when the value is reference-counted.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct HashFunctor
    {
    };

    enum
    {
        kKindMask = 0x1f
    };

    enum KindType
    {
        kUndefined = 0
    };

    Value(const Value& other) : Flags(other.Flags), Bonus(other.Bonus), V1(other.V1), V2(other.V2)
    {
        if (other.IsRefCounted())
            other.AddRef();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

private:
    void AddRef() const
    {
        if (IsWeakRef())
            AddRefWeakRef();
        else
            AddRefInternal();
    }
    void AddRefWeakRef() const;
    void AddRefInternal() const;

public:
    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* V1;
    void* V2;
};
}
}

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    HashsetCachedEntry(const HashsetCachedEntry& e);

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <>
HashsetCachedEntry<GFx::AS3::Value, GFx::AS3::Value::HashFunctor>::HashsetCachedEntry(const HashsetCachedEntry& e)
    : NextInChain(e.NextInChain), HashValue(e.HashValue), Value(e.Value)
{
}
}
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_GFx_AS3_Value_HashFunctor

// @f4 0x142163430  Scaleform/kernel/sf_hash.h:155
namespace ns_Scaleform_HashsetCachedEntry_ctor_AS3_Value_HashFunctor_int64 {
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
template <class C, class HashF>
class HashsetCachedEntry {
public:
    HashsetCachedEntry(const C& key, intptr_t next) : NextInChain(next), Value(key) {}
    intptr_t NextInChain;
    size_t HashValue;
    C Value;
};
}

using namespace Scaleform;
typedef GFx::AS3::Value ASValue;

// src: PC_PDB_2019 0x142163430
template HashsetCachedEntry<ASValue, ASValue::HashFunctor>::HashsetCachedEntry(const ASValue& key, intptr_t next);
}   // namespace ns_Scaleform_HashsetCachedEntry_ctor_AS3_Value_HashFunctor_int64

// @f4 0x142163500  Scaleform/kernel/sf_hash.h:1234
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_uint64_GFx_AS3_Value_FixedSizeHash_int64 {
// src: PC_PDB_2019 0x142163500

namespace Scaleform {

namespace GFx { namespace AS3 {
class Value
{
public:
    unsigned int Flags;
    unsigned int Pad;
    unsigned __int64 D0;
    unsigned __int64 D1;
    unsigned __int64 D2;
private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
public:
    void CallWeak() const { AddRefWeakRef(); }
    void CallInternal() const { AddRefInternal(); }
};
} }

template <class K> class FixedSizeHash { unsigned int dummy; };

template <class K, class V, class H> struct HashNode
{
    K Key;
    V Value_;
    struct NodeHashF { unsigned int dummy; };
};

template <class N, class HF> class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 Pad8;
    N Value;

    HashsetCachedNodeEntry(N const& key, __int64 next);
};

static inline void CopyValue(GFx::AS3::Value& dst, GFx::AS3::Value const& src)
{
    dst.Flags = src.Flags;
    dst.D0 = src.D0;
    dst.D1 = src.D1;
    dst.D2 = src.D2;
}

template <class N, class HF>
HashsetCachedNodeEntry<N, HF>::HashsetCachedNodeEntry(N const& key, __int64 next)
{
    NextInChain = next;
    Value.Key = key.Key;
    CopyValue(Value.Value_, key.Value_);
    unsigned int flags = key.Value_.Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            key.Value_.CallWeak();
        else
            key.Value_.CallInternal();
    }
    NextInChain = NextInChain;
}

typedef HashNode<unsigned __int64, GFx::AS3::Value, FixedSizeHash<unsigned __int64> > Node_t;
template class HashsetCachedNodeEntry<Node_t, Node_t::NodeHashF>;

} // namespace Scaleform
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_HashNode_uint64_GFx_AS3_Value_FixedSizeHash_int64

// @f4 0x142163570  Scaleform/kernel/sf_hash.h:1236
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_uint64_Value_NodeRef {
// src: PC_PDB_2019 0x142163570

namespace Scaleform {

namespace GFx { namespace AS3 {
class Value
{
public:
    unsigned int Flags;
    unsigned int Pad;
    unsigned __int64 D0;
    unsigned __int64 D1;
    unsigned __int64 D2;
private:
    void AddRefInternal() const;
    void AddRefWeakRef() const;
public:
    void CallWeak() const { AddRefWeakRef(); }
    void CallInternal() const { AddRefInternal(); }
};
} }

template <class K> class FixedSizeHash { unsigned int dummy; };

template <class K, class V, class H> struct HashNode
{
    K Key;
    V Value_;
    struct NodeHashF { unsigned int dummy; };
    struct NodeRef
    {
        const K* pFirst;
        const V* pSecond;
    };
};

template <class N, class HF> class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 Pad8;
    N Value;

    HashsetCachedNodeEntry(typename N::NodeRef const& keyRef, __int64 next);
};

template <class N, class HF>
HashsetCachedNodeEntry<N, HF>::HashsetCachedNodeEntry(typename N::NodeRef const& keyRef, __int64 next)
{
    NextInChain = next;
    Value.Key = *keyRef.pFirst;
    const GFx::AS3::Value* p = keyRef.pSecond;
    Value.Value_.Flags = p->Flags;
    Value.Value_.D0 = p->D0;
    Value.Value_.D1 = p->D1;
    Value.Value_.D2 = p->D2;
    unsigned int flags = p->Flags;
    if ((int)(flags & 0x1f) > 9)
    {
        unsigned char weak = (unsigned char)(flags >> 9);
        if (weak & 1)
            p->CallWeak();
        else
            p->CallInternal();
    }
}

typedef HashNode<unsigned __int64, GFx::AS3::Value, FixedSizeHash<unsigned __int64> > Node_t;
template class HashsetCachedNodeEntry<Node_t, Node_t::NodeHashF>;

} // namespace Scaleform
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_uint64_Value_NodeRef

// @f4 0x1421635e0  Scaleform/kernel/sf_hash.h:1232
namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_Obj_All {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    int m18;
};

struct Object2
{
    void* m0;
    void* m8;
    void* m10;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    void* m30;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

void Scaleform_GFx_AS3_Value_AddRefInternal(Object3*, unsigned int);
void Scaleform_GFx_AS3_Value_AddRefWeakRef(Object3*, unsigned int);

void* Scaleform_HashsetCachedNodeEntry_ctor_uint64_GFx_AS3_Value(Object2* apArg1, Object* e)
{
    apArg1->m0 = e->m0;
    apArg1->m8 = e->m8;
    apArg1->m10 = e->m10;
    apArg1->m18 = e->m18;
    Object3* sub = (Object3*)&e->m18;
    apArg1->m20 = sub->m8;
    apArg1->m28 = sub->m10;
    apArg1->m30 = sub->m18;
    unsigned int temp = *reinterpret_cast<int*>(sub);
    int masked = temp & 0x1f;
    if (masked > 9)
    {
        if ((temp >> 9) & 1)
        {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(sub, temp >> 9);
            return apArg1;
        }
        Scaleform_GFx_AS3_Value_AddRefInternal(sub, temp >> 9);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_HashsetCachedNodeEntry_ctor_AS3_Obj_All

// @f4 0x1421638c0  Scaleform/kernel/SF_RefCount.h:397
void Scaleform_RefCountImpl_AddRef(void* object);

ObjectSlot* Scaleform_Ptr_Scaleform_GFx_AS3_NamespaceInstanceFactory_ctor(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        Scaleform_RefCountImpl_AddRef(replacement);
    slot->object = replacement;
    return slot;
}

// @f4 0x142163ce0  Scaleform/gfx/as3/as3_marshalling.h:2152
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_double_ctor {
// src: PC_PDB_2019 0x142163ce0

extern "C" double Scaleform_GFx_NumberUtil_NaN();

namespace Scaleform {
namespace GFx {
namespace AS3 {

class Value {
public:
    unsigned long Flags;
    unsigned long long Bonus;
    unsigned long long value[2];
};

class VM {
public:
    unsigned long long vtable;
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
};

template <class T>
class UnboxArgV0 {
public:
    VM& Vm;
    Value& Result;
    T r;

    UnboxArgV0(VM& vm, Value& result);
};

template <class T>
UnboxArgV0<T>::UnboxArgV0(VM& vm, Value& result)
    : Vm(vm), Result(result), r(Scaleform_GFx_NumberUtil_NaN())
{
}

template class UnboxArgV0<double>;

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_double_ctor

// @f4 0x142163ec0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_long_ctor_AS3_Obj_All {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;

class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value {
public:
    CheckResult Convert2Int32(long& result) const;

    unsigned long Flags;
    void* Bonus;
    void* value[2];
};

template <class T>
struct DefArgs1 {
    T _0;
};

template <class R>
class UnboxArgV0 {
public:
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;          // 00
    Value& result;   // 08
};

template <class R, class A0>
class UnboxArgV1 : public UnboxArgV0<R> {
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<A0>& da);

    A0 a0;  // 10
};

// src: PC_PDB_2019 0x142163ec0
template <>
UnboxArgV1<const Value, unsigned long>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<unsigned long>& da)
    : UnboxArgV0<const Value>(vm, result), a0(da._0)
{
    if (argc > 0) {
        argv[0].Convert2Int32(reinterpret_cast<long&>(a0));
    }
}

}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_long_ctor_AS3_Obj_All

// @f4 0x142163f00  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_unsigned_long_ctor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

struct StackObj48
{
};

void Scaleform_GFx_AS3_Value_Convert2UInt32(void*, void*, Object3*, int);

Object* Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_unsigned_long_ctor(Object* apArg1, void* vm, void* result, int apArg4, void* argv, Object2* da)
{
    StackObj48 tmp;
    apArg1->m8 = result;
    apArg1->m0 = vm;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m0 = da->m0;
    if (apArg4 != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2UInt32(argv, &tmp, sub, apArg4);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_unsigned_long_ctor

// @f4 0x142163f40  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_double_ctor_AS3_Obj_All {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct StackObj48
{
};

void Scaleform_GFx_AS3_Value_Convert2Number(void*, void*, Object3*, int);

Object* Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_double_ctor(Object* apArg1, void* vm, void* result, int apArg4, void* argv, Object2* da)
{
    StackObj48 tmp;
    apArg1->m8 = result;
    apArg1->m0 = vm;
    Object3* sub = (Object3*)&apArg1->m10;
    sub->m0 = da->m0;
    if (apArg4 != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &tmp, sub, apArg4);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_AS3_Value_double_ctor_AS3_Obj_All

// @f4 0x142163f80  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_utils_ByteArray {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo Scaleform_GFx_AS3_fl_utils_ByteArrayTI;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            ReleaseInternal();
    }
    void ReleaseInternal() throw();

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_utils { class ByteArray; } }

template <class T> struct DefArgs1 { T _0; };

template <class T0, class T1> class UnboxArgV1;


template <>
class UnboxArgV1<const Value, Instances::fl_utils::ByteArray*>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_utils::ByteArray*>& da);
    VM& vm;
    Value& result;
    Instances::fl_utils::ByteArray* a0;
};

// src: PC_PDB_2019 0x142163f80
UnboxArgV1<const Value, Instances::fl_utils::ByteArray*>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<Instances::fl_utils::ByteArray*>& da)
    : vm(vm), result(result), a0(da._0)
{
    if (argc > 0)
    {
        Value r;
        Impl::CoerceInternal(vm, Scaleform_GFx_AS3_fl_utils_ByteArrayTI, r, argv[0]);
        a0 = (Instances::fl_utils::ByteArray*)r.object;
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_Instances_fl_utils_ByteArray

// @f4 0x142164010  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_URLRequest {
// src: PC_PDB_2019 0x142164010 (AS3 UnboxArgV1<Value const, Instances::...>::UnboxArgV1)
void Scaleform_GFx_AS3_Value_ReleaseInternal(void *object) throw();
extern char Scaleform_GFx_AS3_fl_net_URLRequestTI[];
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct TypeInfo;
class Value {
public:
    unsigned int Flags; int pad; unsigned long long Bits; void *Object; void *Extra;
    Value() : Flags(0), Bits(0) {}
    ~Value()
    {
        unsigned int v = Flags;
        if ((int)(v & 0x1f) > 9) {
            unsigned char c = (unsigned char)(v >> 9);
            if ((c & 1) != 0)
                ReleaseWeakRef();
            else
                Scaleform_GFx_AS3_Value_ReleaseInternal(this);
        }
    }
private:
    void ReleaseWeakRef() throw();
};
namespace Impl { void CoerceInternal(VM &vm, const TypeInfo &type, Value &result, const Value &value) throw(); }
struct UnboxArg {
    VM *vm;
    void *second;
    void *object;
};
} } }
using namespace Scaleform::GFx::AS3;
UnboxArg *Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_net(UnboxArg *self, VM *vm, void *result, unsigned int argc, const Value *argv, void *const *da)
{
    self->vm = vm;
    self->second = result;
    self->object = *da;
    if (argc) {
        Value tmp;
        Impl::CoerceInternal(*vm, *reinterpret_cast<const TypeInfo *>(Scaleform_GFx_AS3_fl_net_URLRequestTI), tmp, *argv);
        self->object = tmp.Object;
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_URLRequest

// @f4 0x142164180  Scaleform/gfx/as3/as3_marshalling.h:2318
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_double_Scaleform_GFx_AS3_Value_ctor {
struct Result
{
    void* unk00;
    void* unk08;
    double unk10;
    void* unk18;
};

double Scaleform_GFx_NumberUtil_NaN();

Result* Scaleform_GFx_AS3_UnboxArgV1_double_Scaleform_GFx_AS3_Value_ctor(Result* result, void* vm, void* b, int argc, void* argv, void* da)
{
    result->unk00 = vm;
    result->unk08 = b;
    double value = Scaleform_GFx_NumberUtil_NaN();
    result->unk10 = value;
    result->unk18 = (argc != 0) ? argv : da;
    return result;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_double_Scaleform_GFx_AS3_Value_ctor

// @f4 0x1421641c0  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_double_double_ctor {
double Scaleform_GFx_NumberUtil_NaN() throw();

namespace Scaleform { namespace GFx { namespace AS3 {

class VM;

class CheckResult {};

class Value
{
public:
    CheckResult Convert2Number(double& v) const throw();
    char data[0x20];
};

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& v, Value& res) throw() : vm(&v), result(&res), r(Scaleform_GFx_NumberUtil_NaN()) {}
    VM* vm;
    Value* result;
    R r;
};

template <class T>
struct DefArgs1
{
    T _0;
};

template <class R, class A0>
class UnboxArgV1 : public UnboxArgV0<R>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<A0>& da) throw();
    A0 a0;
};

// src: PC_PDB_2019 0x1421641c0
template <>
UnboxArgV1<double, double>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<double>& da) throw()
    : UnboxArgV0<double>(vm, result), a0(da._0)
{
    if (argc)
        argv[0].Convert2Number(a0);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_double_double_ctor

// @f4 0x142164250  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_Array_long {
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
    CheckResult Convert2Int32(long& result) const;
};
namespace Instances {
namespace fl {
class Array;
}
}

template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    T* pObject;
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

// src: PC_PDB_2019 0x142164250
template <>
UnboxArgV1<SPtr<Instances::fl::Array>, long>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<long>& da)
    : UnboxArgV0<SPtr<Instances::fl::Array>>(vm, result), a0(da._0)
{
    if (argc != 0)
    {
        argv[0].Convert2Int32(a0);
    }
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_Array_long

// @f4 0x142164350  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_Object_ASString {
// src: PC_PDB_2019 0x142164350
// Scaleform::GFx::AS3::UnboxArgV1<SPtr<Instances::fl::Object>, const ASString&> constructor
// (Scaleform/GFx/AS3/Obj/AS3_Obj_All.cpp): unboxes the string argument of a native AS3 method, a null value
// becoming the null string and a missing one keeping the default.

namespace Scaleform { namespace GFx {

    class ASStringManager;

    // src: Scaleform GFx 4 (ASStringNode)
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

        const char* pData;              // 00
        ASStringManager* pManager;      // 08
        ASStringNode* pNextAlloc;       // 10
        unsigned int RefCount;          // 18
        unsigned int HashFlags;         // 1C
    };

    // src: Scaleform GFx 4 (ASStringManager, reduced)
    class ASStringManager
    {
    public:
        char unk00[0x68];
        ASStringNode NullStringNode;    // 68
    };

    // src: Scaleform GFx 4 (ASConstString / ASString)
    class ASConstString
    {
    public:
        ASConstString(const ASConstString& src) : pNode(src.pNode) { pNode->AddRef(); }
        ASStringManager* GetManager() const { return pNode->pManager; }

    protected:
        void AssignNode(ASStringNode* pnode)
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        ASStringNode* pNode;    // 00
    };

    class ASString : public ASConstString
    {
    public:
        ASString(const ASString& src) : ASConstString(src) {}
        void SetNull() { AssignNode(&GetManager()->NullStringNode); }
    };

namespace AS3 {

    // src: Scaleform GFx 4 (CheckResult)
    class CheckResult
    {
    public:
        bool Result;
    };

    // src: Scaleform GFx 4 (AS3::Value, reduced)
    class Value
    {
    public:
        enum KindType
        {
            kString = 10,
            kObject = 12,
            kClass = 13,
            kFunction = 14,
            kThunkFunction = 15
        };

        KindType GetKind() const { return (KindType)(Flags & 0x1f); }
        bool IsString() const { return GetKind() == kString; }
        bool IsObject() const { return (unsigned int)(GetKind() - kObject) <= kThunkFunction - kObject; }
        bool IsNull() const { return (IsObject() || IsString()) && pValue == 0; }
        CheckResult Convert2String(ASString& result) const;

        unsigned int Flags;     // 00
        void* Bonus;            // 08
        void* pValue;           // 10
        void* pValue2;          // 18
    };

    class VM;

    namespace Instances { namespace fl { class Object; } }

    // src: Scaleform GFx 4 (SPtr<T>)
    template <class T>
    class SPtr
    {
    public:
        SPtr() : pObject(0) {}

        T* pObject;
    };

    // src: Scaleform GFx 4 (Clean<T>: the value type of an argument type)
    template <class T> struct Clean { typedef T type; };
    template <class T> struct Clean<const T&> { typedef T type; };

    // src: Scaleform GFx 4 (DefArgs1<T1>: default argument values, held by value)
    template <class T1>
    struct DefArgs1
    {
        typename Clean<T1>::type _1;   // 00
    };

    // src: Scaleform GFx 4 (UnboxArgV0<R>)
    template <class R>
    struct UnboxArgV0
    {
        UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

        VM& vm;           // 00
        Value& Result;    // 08
        R r;              // 10
    };

    // src: Scaleform GFx 4 (UnboxArgV1<R, T1>: reads the first native argument, keeping the default when it is missing)
    template <class R, class T1>
    struct UnboxArgV1 : public UnboxArgV0<R>
    {
        UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da);
    };

    template <class R>
    struct UnboxArgV1<R, const ASString&> : public UnboxArgV0<R>
    {
        UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<const ASString&>& da) :
            UnboxArgV0<R>(vm, result),
            _1(da._1)
        {
            if (argc > 0) {
                if (argv[0].IsNull())
                    _1.SetNull();
                else
                    argv[0].Convert2String(_1);
            }
        }

        ASString _1;      // 18
    };

    template struct UnboxArgV1<SPtr<Instances::fl::Object>, const ASString&>;

}   // AS3
} }
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_ctor_fl_Object_ASString

// @f4 0x142164560  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_long_ctor {
namespace Scaleform { namespace GFx {

struct ASStringNode
{
    char pad00[0x18];
    long RefCount;          // 0x18
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ASStringNode* pNode;
};

namespace AS3 {

struct StringBuiltins
{
    char pad00[0x40];
    ASStringNode emptyNode;     // 0x40
};

struct StringManager
{
    char pad00[0x208];
    StringBuiltins* pBuiltins;  // 0x208
};

class CheckResult {};

class Value
{
public:
    CheckResult Convert2Int32(long& v) const throw();
    char data[0x20];
};

class VM
{
public:
    char pad00[0x10];
    StringManager& StringManagerRef;    // 0x10
};

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& v, Value& res) throw()
        : vm(&v), result(&res), r(&v.StringManagerRef.pBuiltins->emptyNode) {}
    VM* vm;
    Value* result;
    R r;
};

template <class T>
struct DefArgs1
{
    T _0;
};

template <class R, class A0>
class UnboxArgV1 : public UnboxArgV0<R>
{
public:
    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<A0>& da) throw();
    A0 a0;
};

// src: PC_PDB_2019 0x142164560
template <>
UnboxArgV1<ASString, long>::UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<long>& da) throw()
    : UnboxArgV0<ASString>(vm, result), a0(da._0)
{
    if (argc)
        argv[0].Convert2Int32(a0);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_long_ctor

// @f4 0x142164760  Scaleform/gfx/as3/as3_marshalling.h:2268
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_double_ctor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct StackObj48
{
};

void Scaleform_GFx_AS3_Value_Convert2Number(void*, void*, Object3*, int);

Object* Scaleform_GFx_AS3_UnboxArgV1_bool_double_ctor(Object* apArg1, void* vm, void* result, int apArg4, void* argv, Object2* da)
{
    StackObj48 tmp;
    apArg1->m8 = result;
    apArg1->m0 = vm;
    apArg1->m10 = 0;
    Object3* sub = (Object3*)&apArg1->m18;
    sub->m0 = da->m0;
    if (apArg4 != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &tmp, sub, apArg4);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_double_ctor

// @f4 0x1421647e0  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Class {
namespace Scaleform { namespace GFx { namespace AS3 { class Value; } } }
namespace Scaleform { namespace GFx { class ASString; } }

extern "C" char Scaleform_GFx_AS3_fl_ClassTI;
extern "C" void Scaleform_GFx_AS3_Impl_CoerceInternal(void* apVM, const void* apTypeInfo, void* apResult, const void* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);
extern "C" void Scaleform_GFx_AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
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

class Class
{
};

template <class T>
inline void UnboxValue(VM& arVM, const Value& arValue, T& arOut)
{
    UnboxValue<T>(arValue, arOut);
}

__forceinline void UnboxValue(VM& arVM, const Value& arValue, Class*& arOut)
{
    Value temp;
    temp.Flags = 0;
    temp.Bonus.pWeak = 0;
    Scaleform_GFx_AS3_Impl_CoerceInternal(&arVM, &Scaleform_GFx_AS3_fl_ClassTI, &temp, &arValue);
    arOut = static_cast<Class*>(temp.value.pObject);
    if ((temp.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(temp.Flags) >> 9) & 1;
        if (bWeak)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef(&temp);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal(&temp);
    }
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

template <class Leading, class T1>
class UnboxArgV1
{
public:
    typedef typename StoredArg<T1>::Type A0;

    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : pVM(&vm), pResult(&result), a0(da._0)
    {
        if (argc != 0)
            UnboxValue(argv[0], a0);
    }

    VM* pVM;                                // +0x00
    Value* pResult;                         // +0x08
    A0 a0;                                  // +0x10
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
            UnboxValue(vm, argv[1], a1);
    }

    A1 a1;                                  // +0x18
};

template class UnboxArgV2<const Value, const ASString&, Class*>;
}
}
}

// src: PC_PDB_2019 0x1421647e0
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Class

// @f4 0x142164910  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_net_URLRequest {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Value;
struct ASStringNode;
struct ASString;

extern "C" {
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(Value* v);
void Scaleform_GFx_AS3_Value_ReleaseInternal(Value* v);
void Scaleform_GFx_AS3_Impl_CoerceInternal(void* vm, const void* typeInfo, Value* outVal, const Value* srcVal);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);
struct CheckResult { bool ok; };
CheckResult* Scaleform_GFx_AS3_Value_Convert2String_ASString(const Value* self, CheckResult* out, ASString& res);
extern uint8_t Scaleform_GFx_AS3_fl_net_URLRequestTI;
}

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

    ASString(ASStringNode* n) : pNode(n) {}
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

struct Value {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    Value() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    bool IsNull() const {
        uint32_t k = Flags & 0x1f;
        return ((k >= 12 && k <= 15) || k == 10) && ValLo == 0;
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

struct VM {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct DefPair {
    void* d1;
    ASString d2;
};

struct UnboxArgV2 {
    VM* vm;
    Value* result;
    void* v1;
    ASString v2;

    UnboxArgV2() : v2(0) {}
};

// src: PC_PDB_2019 0x1421c2340
UnboxArgV2* Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_net_URLRequest(UnboxArgV2* self, VM& vm_, Value& r_, uint32_t argc, const Value* argv, const DefPair& da) {
    self->vm = &vm_;
    self->result = &r_;
    self->v1 = da.d1;
    if (argc > 0) {
        Value conv;
        Scaleform_GFx_AS3_Impl_CoerceInternal(&vm_, &Scaleform_GFx_AS3_fl_net_URLRequestTI, &conv, &argv[0]);
        self->v1 = reinterpret_cast<void*>(conv.ValLo);
    }
    self->v2.pNode = da.d2.pNode;
    self->v2.pNode->AddRef();
    if (!vm_.ExceptionThrown && argc > 1) {
        if (argv[1].IsNull()) {
            ASStringNode* nn = reinterpret_cast<ASStringNode*>(self->v2.pNode->pManager->nullNode);
            self->v2.AssignNode(nn);
        } else {
            CheckResult cr;
            Scaleform_GFx_AS3_Value_Convert2String_ASString(&argv[1], &cr, self->v2);
        }
    }
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_fl_net_URLRequest

// @f4 0x142164a30  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_Scaleform_GFx_AS3_Value_long_ctor {
extern "C" void* Scaleform_GFx_AS3_Value_Convert2Int32(const void* apValue, void* apCheckResult, long* apiValue);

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
    typename StoredArg<U>::Type _1;         // +0x20
};

template <class T>
inline void UnboxValue(const Value& arValue, T& arOut);

template <>
inline void UnboxValue<long>(const Value& arValue, long& arOut)
{
    CheckResult check;
    Scaleform_GFx_AS3_Value_Convert2Int32(&arValue, &check, &arOut);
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
    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs1<T1>& da)
        : UnboxArgHeader<Leading>(vm, result),
          a0(argc != 0 ? argv[0] : da._0)
    {
    }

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
            UnboxValue(argv[1], a1);
    }

    T2 a1;                                  // +0x20
};

template class UnboxArgV2<long, const Value&, long>;
}
}
}

// src: PC_PDB_2019 0x142164a30
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_Scaleform_GFx_AS3_Value_long_ctor

// @f4 0x142164a90  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_double_double_double_ctor {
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
    double m10; // +0x10
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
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

void Scaleform_GFx_AS3_Value_Convert2Number(void*, void*, void*);
double Scaleform_GFx_NumberUtil_NaN(Object*, void*, void*, int);

void* Scaleform_GFx_AS3_UnboxArgV2_double_double_double_ctor(Object* apArg1, VM* vm, void* apArg3, int apArg4, Object6* argv, Object2* da)
{
    StackObj58 tmp;
    apArg1->m0 = vm;
    apArg1->m8 = apArg3;
    double result = Scaleform_GFx_NumberUtil_NaN(apArg1, vm, apArg3, apArg4);
    apArg1->m10 = result;
    Object3* sub = (Object3*)&apArg1->m18;
    sub->m0 = da->m0;
    if (apArg4 != 0)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(argv, &tmp, sub);
    }
    Object4* sub2 = (Object4*)&apArg1->m20;
    sub2->m0 = da->m8;
    if (vm->ma8 == 0 && (unsigned int)apArg4 > 1)
    {
        Scaleform_GFx_AS3_Value_Convert2Number(&argv->m20, &tmp, sub2);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_double_double_double_ctor

// @f4 0x142164b60  Scaleform/gfx/as3/as3_marshalling.h:2342
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Array {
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
    void* m10; // +0x10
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

Object* Scaleform_GFx_AS3_UnboxArgV2_ctor_Array(Object* apArg1, VM* vm, void* result, int apArg4, Object6* argv, Object2* da)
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
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_ctor_Array

// @f4 0x142164cb0  Scaleform/gfx/as3/obj/as3_obj_activation.cpp:57
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Activation_ctor_AS3_Obj_All {
namespace Scaleform {
namespace GFx {

struct ASStringNode
{
    unsigned char pad00[0x18];
    int pPrev;

    void ReleaseNode();
};

struct AString
{
    ASStringNode* pNode;
};

struct NamespaceObject
{
    unsigned char pad00[0x20];
    unsigned int RefCount;
};

struct StringManagerCore
{
    unsigned char pad00[0x40];
    ASStringNode EmptyStringNode;
};

struct StringManager
{
    unsigned char pad00[0x208];
    StringManagerCore* pStringManager;
};

namespace AS3 {

struct VM
{
    unsigned char pad00[0x10];
    StringManager* StringManagerRef;
    unsigned char pad18[0x190];
    NamespaceObject* PublicNamespaceObject;
};

namespace InstanceTraits {

struct Activation
{
    const unsigned char* vtable;
    unsigned char pad08[0x60];
    int MemSize;
    unsigned char pad6c[0xc];
    int TraitsType;

private:
    // src: PC_PDB_2019 0x142164cb0
    Activation(VM& vm);
};

}
}
}
}

using namespace Scaleform::GFx;

extern const unsigned char Scaleform_GFx_AS3_InstanceTraits_Activation_vftable[];

void Scaleform_GFx_AS3_InstanceTraits_RTraits_ctor(Scaleform::GFx::AS3::InstanceTraits::Activation* self, Scaleform::GFx::AS3::VM* vm, const AString* name, NamespaceObject* ns, const void* parent, bool dynamic, bool other);

// src: PC_PDB_2019 0x142164cb0
Scaleform::GFx::AS3::InstanceTraits::Activation::Activation(Scaleform::GFx::AS3::VM& vm)
{
    NamespaceObject* ns = vm.PublicNamespaceObject;
    if (ns != nullptr)
        ns->RefCount = (ns->RefCount + 1) & 0x8fbfffff;

    StringManagerCore* manager = vm.StringManagerRef->pStringManager;
    AString name;
    name.pNode = &manager->EmptyStringNode;
    ++name.pNode->pPrev;

    Scaleform_GFx_AS3_InstanceTraits_RTraits_ctor(this, &vm, &name, ns, nullptr, true, true);

    ASStringNode* node = name.pNode;
    if (--node->pPrev == 0)
        node->ReleaseNode();

    this->TraitsType = ::Scaleform::GFx::AS3::Traits_Activation;
    this->MemSize = 0x40;
    this->vtable = Scaleform_GFx_AS3_InstanceTraits_Activation_vftable;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Activation_ctor_AS3_Obj_All

// @f4 0x142164e20  Scaleform/gfx/as3/obj/as3_obj_argumenterror.cpp:37
// Base constructor of the object.
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(ConstructedObject* object);

extern const char Scaleform_GFx_AS3_ClassTraits_fl_ArgumentError_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* Scaleform_GFx_AS3_ClassTraits_fl_ArgumentError_ctor(ConstructedObject* object)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(object);
    object->vtable = &Scaleform_GFx_AS3_ClassTraits_fl_ArgumentError_vftable;
    return object;
}

// @f4 0x142164e50  Scaleform/gfx/as3/obj/as3_obj_array.cpp:2192
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Array_ctor {
struct Array;

struct Array
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_Array_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_Array_ctor(Array* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_Array_vftable;
    apArg1->m78 = 7;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Array_ctor

// @f4 0x142164e80  Scaleform/gfx/as3/obj/as3_obj_array.cpp:2119
namespace ns_Scaleform_GFx_AS3_Classes_fl_Array_ctor {
struct Array;

struct Array
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
    int m58; // +0x58
    int m5c; // +0x5c
    int m60; // +0x60
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_Array_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_Array_ctor(Array* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_Array_vftable;
    apArg1->m50 = 1;
    apArg1->m54 = 2;
    apArg1->m58 = 4;
    apArg1->m5c = 8;
    apArg1->m60 = 0x10;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Array_ctor

// @f4 0x142164ed0  Scaleform/gfx/as3/obj/as3_obj_array.cpp:2092
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Array_ctor {
extern void* Scaleform_GFx_AS3_InstanceTraits_fl_Array_vftable[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct ClassInfo;

namespace InstanceTraits {

class CTraits {
public:
    CTraits(VM& vm, const ClassInfo& ci);

    void** vftable;
    char pad08[0x68];
    uint64_t Flags;
    uint32_t TraitsType;
};

namespace fl {

class Object : public CTraits {
public:
    Object(VM& vm, const ClassInfo& ci) : CTraits(vm, ci) {
        Flags |= 1;
    }
};

class Array : public Object {
public:
    Array(VM& vm, const ClassInfo& ci);
};

// src: PC_PDB_2019 0x142164ed0
Array::Array(VM& vm, const ClassInfo& ci)
    : Object(vm, ci) {
    vftable = Scaleform_GFx_AS3_InstanceTraits_fl_Array_vftable;
    TraitsType = 7;
}

} // namespace fl
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Array_ctor

// @f4 0x142164f00  Scaleform/gfx/as3/obj/as3_obj_array.cpp:1038
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_ctor {
// src: PC_PDB_2019 0x142164f00
extern "C" char Scaleform_GFx_AS3_Instances_fl_Array_vftable[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {

struct InstanceVM {
    char reserved[0x30];
    void* defaultNamespace;
};

class Traits {
public:
    char reserved[0x80];
    InstanceVM* pVM;
    char tail[0x78];
    void* Ns;
};

}

struct Instance {
    Instance(InstanceTraits::Traits& t);
    void* vtable;
    char reserved[0x38];
};

namespace Instances {
namespace fl {

struct SparseArray {
    void* data0;
    void* data1;
    void* data2;
    uint32_t count;
    char pad[4];
    void* data3;
    char gap[0x10];
    void* data4;
    void* data5;
    void* data6;
    void* defaultNamespace;
    void* data7;
    void* defaultNamespaceCopy;

    void setLastTwo(void* ns) { data7 = 0; defaultNamespaceCopy = ns; }
};

// src: PC_PDB_2019 0x142164f00
struct Array : Instance {
    SparseArray SA;

protected:
    Array(InstanceTraits::Traits& t);
};

Array::Array(InstanceTraits::Traits& t) : Instance(t)
{
    vtable = Scaleform_GFx_AS3_Instances_fl_Array_vftable;
    void* ns = t.pVM->defaultNamespace;
    SA.data0 = 0;
    SA.data1 = 0;
    SA.data2 = 0;
    SA.count = 0;
    SA.data3 = 0;
    SA.data4 = 0;
    SA.data5 = 0;
    SA.data6 = 0;
    SA.defaultNamespace = ns;
    SA.setLastTwo(ns);
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_ctor

// @f4 0x142164fd0  Scaleform/gfx/as3/obj/as3_obj_boolean.cpp:163
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Boolean_ctor {
struct Boolean;

struct Boolean
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_Boolean_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_Boolean_ctor(Boolean* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_Boolean_vftable;
    apArg1->m78 = 1;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Boolean_ctor

// @f4 0x142165000  Scaleform/gfx/as3/obj/as3_obj_boolean.cpp:125
namespace ns_Scaleform_GFx_AS3_Classes_fl_Boolean_ctor {
struct Boolean;

struct Boolean
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_Boolean_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_Boolean_ctor(Boolean* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_Boolean_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Boolean_ctor

// @f4 0x142165030  Scaleform/gfx/as3/obj/as3_obj_boolean.cpp:48
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_ctor {
struct Boolean;

struct Boolean
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_ctor(Boolean* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_vftable;
    apArg1->m78 = 1;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Boolean_ctor

// @f4 0x1421650a0  Scaleform/gfx/as3/obj/as3_obj_catch.cpp:132
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Catch_ctor {
struct Catch;

struct Catch
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_Catch_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_Catch_ctor(Catch* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_Catch_vftable;
    apArg1->m78 = 0x10;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Catch_ctor

// @f4 0x1421650d0  Scaleform/gfx/as3/obj/as3_obj_catch.cpp:112
namespace ns_Scaleform_GFx_AS3_Classes_fl_Catch_ctor {
struct Catch;

struct Catch
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_Catch_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_Catch_ctor(Catch* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_Catch_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Catch_ctor

// @f4 0x142165100  Scaleform/gfx/as3/obj/as3_obj_catch.cpp:53
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Catch_ctor_ClassInfo {
struct Catch;

struct Catch
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_Catch_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Catch_ctor_ClassInfo(Catch* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_Catch_vftable;
    apArg1->m78 = 0x10;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Catch_ctor_ClassInfo

// @f4 0x1421652a0  Scaleform/gfx/as3/obj/as3_obj_catch.cpp:37
namespace ns_Scaleform_GFx_AS3_Instances_fl_Catch_ctor {
struct Catch;

struct Catch
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_Catch_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void*);

void* Scaleform_GFx_AS3_Instances_fl_Catch_ctor(Catch* apArg1)
{
    Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_Catch_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Catch_ctor

// @f4 0x1421652d0  Scaleform/gfx/as3/obj/as3_obj_function.h:574
extern uint8_t Scaleform_GFx_AS3_Instances_CheckTypeTF_vftable[];
extern void Scaleform_GFx_AS3_Instances_FunctionBase_ctor(void);

uint64_t * Scaleform_GFx_AS3_Instances_CheckTypeTF_ctor(uint64_t *self,uint64_t t,uint64_t thunk,uint64_t data_type)
{
  Scaleform_GFx_AS3_Instances_FunctionBase_ctor();
  self[9] = thunk;
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_CheckTypeTF_vftable);
  self[10] = data_type;
  return self;
}

// @f4 0x142165360  Scaleform/gfx/as3/as3_object.h:1275
namespace ns_Scaleform_GFx_AS3_ClassCallConstruct_ctor {
struct ClassCallConstruct;

struct ClassCallConstruct
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassCallConstruct_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_ClassCallConstruct_ctor(ClassCallConstruct* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassCallConstruct_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassCallConstruct_ctor

// @f4 0x142165390  Scaleform/gfx/as3/obj/as3_obj_classclass.cpp:46
namespace ns_Scaleform_GFx_AS3_ClassTraits_ClassClass_ctor {
struct ClassClass;
struct VM;
struct MemoryHeap;
struct Object4;

struct ClassClass
{
    void* m0; // +0x0
    uint8_t pad8[0x80];
    unsigned char m88; // +0x88
};

struct VM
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
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object4* vf10(int, int);
};

struct Object4
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_fl_ClassCI[];
extern unsigned char Scaleform_GFx_AS3_InstanceTraits_ClassClass_vftable[];
extern unsigned char Scaleform_GFx_AS3_Classes_ClassClass_vftable[];
extern unsigned char Scaleform_GFx_AS3_ClassTraits_ClassClass_vftable[];
void* Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(Object4*, void*, void*);
void* Scaleform_GFx_AS3_Class_ctor(Object4*, void*);
void* Scaleform_GFx_AS3_ClassTraits_Traits_ctor_AS3_All(void*, void*);
void* Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void*, Object4*);
void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void*, Object4*);

void* Scaleform_GFx_AS3_ClassTraits_ClassClass_ctor(ClassClass* apArg1, VM* vm)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_AS3_All(apArg1, vm);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_ClassClass_vftable;
    MemoryHeap* value2 = vm->m30;
    Object4* result2 = (Object4*)(vm->m30->vf10(0xf0, 0));
    Object4* value6;
    if (result2 != 0)
    {
        Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(result2, vm, Scaleform_GFx_AS3_fl_ClassCI);
        result2->m0 = Scaleform_GFx_AS3_InstanceTraits_ClassClass_vftable;
        value6 = result2;
    }
    else
    {
        value6 = 0;
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(apArg1, value6);
    Object4* result5 = (Object4*)(value2->vf10(0 + 0x50, 0));
    Object4* value11;
    if (result5 != 0)
    {
        Scaleform_GFx_AS3_Class_ctor(result5, apArg1);
        result5->m0 = Scaleform_GFx_AS3_Classes_ClassClass_vftable;
        value11 = result5;
    }
    else
    {
        value11 = 0;
    }
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(&apArg1->m88, value11);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_ClassClass_ctor

// @f4 0x142165460  Scaleform/gfx/as3/obj/as3_obj_classclass.cpp:27
namespace ns_Scaleform_GFx_AS3_Classes_ClassClass_ctor {
struct ClassClass;

struct ClassClass
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_ClassClass_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_ClassClass_ctor(ClassClass* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_ClassClass_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_ClassClass_ctor

// @f4 0x142165490  Scaleform/gfx/as3/obj/as3_obj_classclass.h:38
namespace ns_Scaleform_GFx_AS3_InstanceTraits_ClassClass_ctor {
struct ClassClass;

struct ClassClass
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_ClassClass_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_ClassClass_ctor(ClassClass* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_ClassClass_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_ClassClass_ctor

// @f4 0x142165520  Scaleform/gfx/as3/obj/as3_obj_date.cpp:1754
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Date_ctor {
struct Date;

struct Date
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_Date_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_Date_ctor(Date* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_Date_vftable;
    apArg1->m78 = 8;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Date_ctor

// @f4 0x142165550  Scaleform/gfx/as3/obj/as3_obj_date.cpp:1677
namespace ns_Scaleform_GFx_AS3_Classes_fl_Date_ctor {
struct Date;

struct Date
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_Date_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_Date_ctor(Date* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_Date_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Date_ctor

// @f4 0x142165580  Scaleform/gfx/as3/obj/as3_obj_date.cpp:1656
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Date_ctor {
struct Date;

struct Date
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_Date_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Date_ctor(Date* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_Date_vftable;
    apArg1->m78 = 8;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Date_ctor

// @f4 0x1421655b0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:214
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_ctor {
struct Date;

struct Date
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    int m40; // +0x40
    unsigned char m44; // +0x44
    uint8_t pad45[0x3];
    void* m48; // +0x48
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_Date_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void*);

void* Scaleform_GFx_AS3_Instances_fl_Date_ctor(Date* apArg1)
{
    Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_Date_vftable;
    apArg1->m40 = 0;
    apArg1->m44 = 0;
    apArg1->m48 = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_ctor

// @f4 0x1421655e0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:934
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_DateHolder_ctor {
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Date;
}
}
}
}
}
uint8_t * Scaleform_GFx_AS3_Instances_fl_Date_DateHolder_ctor(uint8_t *self,double a1,double a2);
namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {
class Date {
public:
    static int DateFromTime(double);
    static int MonthFromYearDay(int, int);
    static double YearFromTime(double);
};
}
}
}
}
}

uint8_t * Scaleform_GFx_AS3_Instances_fl_Date_DateHolder_ctor(uint8_t *self,double time,double tza)
{
    int v1;
    double v2;
    double v3;
    double v4;
    double v5;
    double v6;
    double v7;

    *(double *)(self + 0x20) = tza;
    v7 = time + tza;
    v2 = Scaleform::GFx::AS3::Instances::fl::Date::YearFromTime(v7);
    *(double *)self = v2;
    v3 = floor(v7 / 86400000.0);
    v4 = floor((v2 - 1969.0) * 0.25);
    v5 = floor((v2 - 1901.0) / 100.0);
    v6 = floor((v2 - 1601.0) / 400.0);
    v1 = Scaleform::GFx::AS3::Instances::fl::Date::MonthFromYearDay((int)v2, (int)(v3 - (((v4 + (v2 - 1970.0) * 365.0) - v5) + v6)));
    *(double *)(self + 8) = (double)v1;
    v1 = Scaleform::GFx::AS3::Instances::fl::Date::DateFromTime(v7);
    *(double *)(self + 0x10) = (double)v1;
    v7 = fmod(v7,86400000.0);
    if (0.0 > v7) {
        v7 = v7 + 86400000.0;
    }
    *(double *)(self + 0x18) = v7;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_DateHolder_ctor

// @f4 0x142165720  Scaleform/gfx/as3/obj/as3_obj_definitionerror.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_DefinitionError_ctor {
struct DefinitionError;

struct DefinitionError
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_DefinitionError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_DefinitionError_ctor(DefinitionError* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_DefinitionError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_DefinitionError_ctor

// @f4 0x142165750  Scaleform/gfx/as3/obj/as3_obj_domain.cpp:269
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Domain_ctor {
struct Domain;

struct Domain
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_Domain_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_Domain_ctor(Domain* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_Domain_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Domain_ctor

// @f4 0x142165780  Scaleform/gfx/as3/obj/as3_obj_domain.cpp:234
namespace ns_Scaleform_GFx_AS3_Classes_fl_Domain_ctor {
struct Domain;

struct Domain
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_Domain_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_Domain_ctor(Domain* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_Domain_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Domain_ctor

// @f4 0x1421657b0  Scaleform/gfx/as3/obj/as3_obj_domain.cpp:214
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Domain_ctor {
struct Domain;

struct Domain
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_Domain_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Domain_ctor(Domain* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_Domain_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Domain_ctor

// @f4 0x1421657e0  Scaleform/gfx/as3/obj/as3_obj_domain.cpp:49
namespace ns_Scaleform_GFx_AS3_Instances_fl_Domain_ctor {
struct Domain;
struct Object2;
struct Object3;

struct Domain
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    Object2* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
    unsigned char m48; // +0x48
    uint8_t pad49[0x7];
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};

struct Object3
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_Domain_vftable[];
void* Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void*);
Object3* Scaleform_GFx_AS3_VM_GetFrameAppDomain(void*);
void* Scaleform_String_ctor_SF_String_2(void*);

void* Scaleform_GFx_AS3_Instances_fl_Domain_ctor(Domain* apArg1)
{
    Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(apArg1);
    (&apArg1->m0)[0] = Scaleform_GFx_AS3_Instances_fl_Domain_vftable;
    auto t1 = apArg1->m28->m80;
    Object3* result2 = Scaleform_GFx_AS3_VM_GetFrameAppDomain(t1);
    apArg1->m40 = result2;
    if (result2)
    {
        result2->m20 = (result2->m20 + 1) & 0x8fbfffff;
    }
    Scaleform_String_ctor_SF_String_2(&apArg1->m48);
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    (&apArg1->m60)[0] = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Domain_ctor

// @f4 0x142165860  Scaleform/gfx/as3/obj/as3_obj_error.cpp:244
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor {
struct Error;

struct Error
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_Error_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor(Error* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_Error_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Error_ctor

// @f4 0x142165890  Scaleform/gfx/as3/obj/as3_obj_error.cpp:178
namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_ctor {
struct Error;

struct Error
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_Error_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_Error_ctor(Error* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_Error_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Error_ctor

// @f4 0x1421658c0  Scaleform/gfx/as3/obj/as3_obj_error.cpp:148
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor {
struct Error;

struct Error
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_Error_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor(Error* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_Error_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Error_ctor

// @f4 0x1421658f0  Scaleform/gfx/as3/obj/as3_obj_error.cpp:53
namespace ns_Scaleform_GFx_AS3_Instances_fl_Error_ctor_AS3_Obj_All {
extern const unsigned char Scaleform_GFx_AS3_Instances_fl_Error_vftable[];

namespace Scaleform {
namespace GFx {

class ASStringNode {
public:
    unsigned char pad[0x18];
    int RefCount; // 0x18

    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;
};

class StringManager {
public:
    unsigned char pad[0x40];
    ASStringNode EmptyStringNode; // 0x40
};

class MemoryContext { // src: reasoned
public:
    unsigned char pad[0x208];
    StringManager* pStringManager; // 0x208
};

class VM {
public:
    unsigned char pad[0x10];
    MemoryContext* StringManagerRef; // 0x10
};

namespace AS3 {

namespace InstanceTraits {

class Traits {
public:
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual ASString* GetName(ASString* pstr); // 0x20

    unsigned char pad[0x78];
    VM* pVM; // 0x80
};

}

class Instance {
public:
    void* pVftable;          // 0x00
    unsigned char pad[0x20]; // 0x08
    InstanceTraits::Traits* pTraits; // 0x28

    Instance(InstanceTraits::Traits& t);
};

namespace Instances {
namespace fl {

class Error : public Instance {
public:
    unsigned char pad30[0x10]; // 0x30
    ASString message;          // 0x40
    ASString name;             // 0x48
    int ID;                    // 0x50

protected:
    Error(InstanceTraits::Traits& t);
};

// src: PC_PDB_2019 0x1421658f0
Error::Error(InstanceTraits::Traits& t)
    : Instance(t)
{
    pVftable = (void*)Scaleform_GFx_AS3_Instances_fl_Error_vftable;

    ASString emptyName;

    ASStringNode* pEmptyMessage = &pTraits->pVM->StringManagerRef->pStringManager->EmptyStringNode;
    message.pNode = pEmptyMessage;
    ++pEmptyMessage->RefCount;

    ASStringNode* pEmptyName = &pTraits->pVM->StringManagerRef->pStringManager->EmptyStringNode;
    name.pNode = pEmptyName;
    ++pEmptyName->RefCount;

    ID = 0;

    ASStringNode* pClassName = t.GetName(&emptyName)->pNode;
    ++pClassName->RefCount;

    ASStringNode* pOldName = name.pNode;
    if (--pOldName->RefCount == 0)
        pOldName->ReleaseNode();

    name.pNode = pClassName;

    ASStringNode* pEmptyNameNode = emptyName.pNode;
    if (--pEmptyNameNode->RefCount == 0)
        pEmptyNameNode->ReleaseNode();
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Error_ctor_AS3_Obj_All

// @f4 0x1421659a0  Scaleform/gfx/as3/obj/as3_obj_error.cpp:109
namespace ns_Scaleform_GFx_AS3_Instances_fl_Error_ctor_int {
extern uint8_t Scaleform_GFx_AS3_Instances_fl_Error_vftable[];

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace InstanceTraits {
class Traits;
}
}
}
}

struct ASStringNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
};


struct TraitsContext {
    uint8_t unk00[0x208];
    ASStringManager* owner;
};

struct VMData {
    uint8_t unk00[0x10];
    TraitsContext* context;
};

struct InstanceExtra {
    uint8_t unk00[0x80];
    VMData* data;
};

struct ErrorBase {
    void* vtable;
    uint8_t unk08[0x20];
    InstanceExtra* field28;
    uint8_t unk30[0x10];
    ASStringNode* message;
    ASStringNode* name;
    int ID;
};

extern "C" void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(ErrorBase* obj, Scaleform::GFx::AS3::InstanceTraits::Traits& t);
extern "C" ASStringNode* Scaleform_GFx_ASStringManager_CreateConstStringNode(ASStringManager* owner, const char* name, uint64_t length, uint64_t flags);

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Error : public ErrorBase {
public:
    // src: PC_PDB_2019 0x1421659a0
    Error(InstanceTraits::Traits& t, int id);
};

Error::Error(InstanceTraits::Traits& t, int id)
{
    Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(this, t);
    this->vtable = Scaleform_GFx_AS3_Instances_fl_Error_vftable;

    InstanceExtra* extra = this->field28;
    VMData* data = extra->data;
    TraitsContext* context = data->context;
    ASStringManager* owner = context->owner;

    ASStringNode* node = (ASStringNode*)((uint8_t*)owner + 0x40);
    this->message = node;
    ++node->refCount;

    extra = this->field28;
    data = extra->data;
    context = data->context;
    owner = context->owner;

    this->name = Scaleform_GFx_ASStringManager_CreateConstStringNode(owner, "Error", 5, 0);
    ++this->name->refCount;
    this->ID = id;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Error_ctor_int

// @f4 0x142165a30  Scaleform/gfx/as3/obj/as3_obj_evalerror.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_EvalError_ctor {
struct EvalError;

struct EvalError
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_EvalError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_EvalError_ctor(EvalError* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_EvalError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_EvalError_ctor

// @f4 0x142165a60  Scaleform/gfx/as3/obj/as3_obj_function.cpp:969
namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_ctor {
struct Function;
struct VM;
struct MemoryHeap;
struct Object4;
struct Thunk;
struct Object6;
struct ThunkFunction;
struct Object8;
struct MethodInd;
struct Class;
struct VTableInd;
struct Object12;

struct Function
{
    void* m0;
    uint8_t pad8[0x70];
    int TraitsType;
    uint8_t pad7c[0x54];
    Thunk* ThunkTraits;
    ThunkFunction* ThunkFunctionTraits;
    MethodInd* MethodIndTraits;
    VTableInd* VTableTraits;
};

struct VM
{
    bool pad0[0x30];
    MemoryHeap* m30;
};

struct MemoryHeap
{
    virtual void vf1();
    virtual void vf0();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf9();
    virtual void vf8();
    virtual Object4* vf10(int, int);
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x18];
    int m20;
    uint8_t pad24[0x54];
    int m78;
    uint8_t pad7c[0x74];
    int mf0;
    uint8_t padf4[0x4];
    void* mf8;
    void* m100;
};

struct Thunk
{
    uint8_t pad0[0x20];
    int RefCount;
    uint8_t pad24[0x64];
    Object6* pConstructor;
};

struct Object6
{
    uint8_t pad0[0x20];
    int m20;
};

struct ThunkFunction
{
    uint8_t pad0[0x20];
    int RefCount;
    uint8_t pad24[0x64];
    Object8* pConstructor;
};

struct Object8
{
    uint8_t pad0[0x20];
    int m20;
};

struct MethodInd
{
    uint8_t pad0[0x20];
    int RefCount;
    uint8_t pad24[0x64];
    Class* pConstructor;
};

struct Class
{
    uint8_t pad0[0x20];
    int m20;
};

struct VTableInd
{
    uint8_t pad0[0x20];
    int RefCount;
    uint8_t pad24[0x64];
    Object12* pConstructor;
};

struct Object12
{
    uint8_t pad0[0x20];
    int m20;
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_f[];
extern unsigned char Scaleform_GFx_AS3_fl_FunctionCI[];
extern unsigned char Scaleform_GFx_AS3_fl_FunctionCIThunk[];
extern unsigned char Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_vftable[];
extern unsigned char Scaleform_GFx_AS3_InstanceTraits_Function_vftable[];
extern unsigned char Scaleform_GFx_AS3_ClassTraits_Function_vftable[];
extern unsigned char Scaleform_GFx_AS3_Classes_Function_vftable[];
void* Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(Object4*, void*, void*);
void* Scaleform_GFx_AS3_Class_ctor(Object4*, void*);
void* Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*, void*, void*);
void* Scaleform_GFx_AS3_Traits_Add2VT_ClassInfo(Object4*, void*, void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void* Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(void*, Object4*);
void* Scaleform_GFx_AS3_InstanceTraits_MethodInd_ctor(Object4*, void*);
void* Scaleform_GFx_AS3_InstanceTraits_Thunk_ctor(Object4*, void*);
void* Scaleform_GFx_AS3_InstanceTraits_VTableInd_ctor(Object4*, void*);
void* Scaleform_GFx_AS3_InstanceTraits_Function_RegisterSlots(Object4*);

void* Scaleform_GFx_AS3_ClassTraits_Function_ctor(Function* apArg1, VM* vm, void* ci)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1, vm, ci);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_Function_vftable;
    (&apArg1->ThunkTraits)[0] = 0;
    apArg1->ThunkFunctionTraits = 0;
    apArg1->MethodIndTraits = 0;
    apArg1->VTableTraits = 0;
    MemoryHeap* value2;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_Function;
    value2 = vm->m30;
    Object4* result2 = (Object4*)(vm->m30->vf10(0x108, 0));
    Object4* value7;
    if (result2 != 0)
    {
        Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(result2, vm, ci);
        result2->m0 = Scaleform_GFx_AS3_InstanceTraits_Function_vftable;
        (&result2->mf0)[0] = 0;
        result2->mf8 = 0;
        result2->m100 = 0;
        result2->m78 = 9;
        Scaleform_GFx_AS3_InstanceTraits_Function_RegisterSlots(result2);
        value7 = result2;
    }
    else
    {
        value7 = 0;
    }
    Scaleform_GFx_AS3_ClassTraits_Traits_SetInstanceTraits(apArg1, value7);
    Object4* result6 = (Object4*)(value2->vf10(0 + 0x50, 0));
    Object4* value12;
    if (result6)
    {
        Scaleform_GFx_AS3_Class_ctor(result6, apArg1);
        result6->m0 = Scaleform_GFx_AS3_Classes_Function_vftable;
        value12 = result6;
    }
    else
    {
        value12 = 0;
    }
    Object4* result8 = (Object4*)(vm->m30->vf10(0xf0, 0));
    void* value16;
    if (result8 != 0)
    {
        void* result9 = Scaleform_GFx_AS3_InstanceTraits_Thunk_ctor(result8, vm);
        value16 = result9;
    }
    else
    {
        value16 = 0;
    }
    if (value16 != apArg1->ThunkTraits)
    {
        if (apArg1->ThunkTraits != 0)
        {
            if ((((unsigned __int64)apArg1->ThunkTraits) & 1) != 0)
            {
                apArg1->ThunkTraits = (Thunk*)((uint8_t*)apArg1->ThunkTraits - 1);
            }
            else
            {
                if ((apArg1->ThunkTraits->RefCount & 0x3fffff) != 0)
                {
                    void* value18 = apArg1->ThunkTraits;
                    apArg1->ThunkTraits->RefCount = apArg1->ThunkTraits->RefCount - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value18);
                }
            }
        }
        apArg1->ThunkTraits = (Thunk*)value16;
    }
    if (value12 != 0)
    {
        value12->m20 = (value12->m20 + 1) & 0x8fbfffff;
    }
    void* value28 = apArg1->ThunkTraits;
    if ((void*)value12 != apArg1->ThunkTraits->pConstructor)
    {
        Thunk* value27 = apArg1->ThunkTraits;
        if (apArg1->ThunkTraits->pConstructor != 0)
        {
            void* value26;
            if (0 != (((unsigned __int64)apArg1->ThunkTraits->pConstructor) & 1))
            {
                void* value20 = apArg1->ThunkTraits;
                apArg1->ThunkTraits->pConstructor = (Object6*)((uint8_t*)apArg1->ThunkTraits->pConstructor - 1);
                value26 = value20;
            }
            else
            {
                void* value25 = apArg1->ThunkTraits;
                if ((0x3fffff & apArg1->ThunkTraits->pConstructor->m20) != 0)
                {
                    void* value22 = apArg1->ThunkTraits;
                    void* value23 = apArg1->ThunkTraits->pConstructor;
                    apArg1->ThunkTraits->pConstructor->m20 = apArg1->ThunkTraits->pConstructor->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value23);
                    value25 = value22;
                }
                value26 = value25;
            }
            value27 = (Thunk*)value26;
        }
        value27->pConstructor = (Object6*)value12;
        value28 = value27;
    }
    Object4* result12 = (Object4*)(vm->m30->vf10(0xf0, 0));
    Object4* value33;
    if (result12 != 0)
    {
        Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(result12, vm, Scaleform_GFx_AS3_fl_FunctionCIThunk);
        result12->m0 = Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_vftable;
        result12->m78 = 9;
        Scaleform_GFx_AS3_Traits_Add2VT_ClassInfo(result12, Scaleform_GFx_AS3_fl_FunctionCI, Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_f);
        value33 = result12;
    }
    else
    {
        value33 = 0;
    }
    if ((void*)value33 != apArg1->ThunkFunctionTraits)
    {
        if (apArg1->ThunkFunctionTraits != 0)
        {
            if ((((unsigned __int64)apArg1->ThunkFunctionTraits) & 1) != 0)
            {
                apArg1->ThunkFunctionTraits = (ThunkFunction*)((uint8_t*)apArg1->ThunkFunctionTraits - 1);
            }
            else
            {
                if ((apArg1->ThunkFunctionTraits->RefCount & 0x3fffff) != 0)
                {
                    void* value35 = apArg1->ThunkFunctionTraits;
                    auto t1 = apArg1->ThunkFunctionTraits->RefCount;
                    apArg1->ThunkFunctionTraits->RefCount = t1 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value35);
                }
            }
        }
        apArg1->ThunkFunctionTraits = (ThunkFunction*)value33;
    }
    if (value12 != 0)
    {
        value12->m20 = (value12->m20 + 1) & 0x8fbfffff;
    }
    void* value45 = apArg1->ThunkFunctionTraits;
    if ((void*)value12 != apArg1->ThunkFunctionTraits->pConstructor)
    {
        ThunkFunction* value44 = apArg1->ThunkFunctionTraits;
        if (apArg1->ThunkFunctionTraits->pConstructor != 0)
        {
            void* value43;
            if ((((unsigned __int64)apArg1->ThunkFunctionTraits->pConstructor) & 1) != 0)
            {
                void* value37 = apArg1->ThunkFunctionTraits;
                apArg1->ThunkFunctionTraits->pConstructor = (Object8*)((uint8_t*)apArg1->ThunkFunctionTraits->pConstructor - 1);
                value43 = value37;
            }
            else
            {
                void* value42 = apArg1->ThunkFunctionTraits;
                if ((apArg1->ThunkFunctionTraits->pConstructor->m20 & 0x3fffff) != 0)
                {
                    void* value40 = apArg1->ThunkFunctionTraits->pConstructor;
                    void* value39 = apArg1->ThunkFunctionTraits;
                    apArg1->ThunkFunctionTraits->pConstructor->m20 = apArg1->ThunkFunctionTraits->pConstructor->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value40);
                    value42 = value39;
                }
                value43 = value42;
            }
            value44 = (ThunkFunction*)value43;
        }
        value44->pConstructor = (Object8*)value12;
        value45 = value44;
    }
    Object4* __restrict result17 = (Object4*)(vm->m30->vf10(0xf0, 0));
    void* value49;
    if (result17 != 0)
    {
        value49 = (Scaleform_GFx_AS3_InstanceTraits_MethodInd_ctor(result17, vm));
    }
    else
    {
        value49 = 0;
    }
    if (value49 != apArg1->MethodIndTraits)
    {
        if (apArg1->MethodIndTraits != 0)
        {
            if ((((unsigned __int64)apArg1->MethodIndTraits) & 1) != 0)
            {
                apArg1->MethodIndTraits = (MethodInd*)((uint8_t*)apArg1->MethodIndTraits - 1);
            }
            else
            {
                if ((apArg1->MethodIndTraits->RefCount & 0x3fffff) != 0)
                {
                    void* value51 = apArg1->MethodIndTraits;
                    apArg1->MethodIndTraits->RefCount = apArg1->MethodIndTraits->RefCount - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value51);
                }
            }
        }
        apArg1->MethodIndTraits = (MethodInd*)value49;
    }
    if (value12 != 0)
    {
        value12->m20 = (value12->m20 + 1) & 0x8fbfffff;
    }
    void* value61 = apArg1->MethodIndTraits;
    if ((void*)value12 != apArg1->MethodIndTraits->pConstructor)
    {
        MethodInd* __restrict value60 = apArg1->MethodIndTraits;
        if (apArg1->MethodIndTraits->pConstructor != 0)
        {
            void* value59;
            if ((((unsigned __int64)apArg1->MethodIndTraits->pConstructor) & 1) != 0)
            {
                void* value53 = apArg1->MethodIndTraits;
                apArg1->MethodIndTraits->pConstructor = (Class*)((uint8_t*)apArg1->MethodIndTraits->pConstructor - 1);
                value59 = value53;
            }
            else
            {
                void* value58 = apArg1->MethodIndTraits;
                if ((apArg1->MethodIndTraits->pConstructor->m20 & 0x3fffff) != 0)
                {
                    void* value55 = apArg1->MethodIndTraits;
                    void* value56 = apArg1->MethodIndTraits->pConstructor;
                    apArg1->MethodIndTraits->pConstructor->m20 = apArg1->MethodIndTraits->pConstructor->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value56);
                    value58 = value55;
                }
                value59 = value58;
            }
            value60 = (MethodInd*)value59;
        }
        value60->pConstructor = (Class*)value12;
        value61 = value60;
    }
    Object4* result21 = (Object4*)(vm->m30->vf10(0xf0, 0));
    void* value64;
    if (result21 != 0)
    {
        value64 = Scaleform_GFx_AS3_InstanceTraits_VTableInd_ctor(result21, vm);
    }
    else
    {
        value64 = 0;
    }
    if (value64 != apArg1->VTableTraits)
    {
        if (apArg1->VTableTraits != 0)
        {
            if ((((unsigned __int64)apArg1->VTableTraits) & 1) != 0)
            {
                apArg1->VTableTraits = (VTableInd*)((uint8_t*)apArg1->VTableTraits - 1);
            }
            else
            {
                if ((apArg1->VTableTraits->RefCount & 0x3fffff) != 0)
                {
                    void* value66 = apArg1->VTableTraits;
                    apArg1->VTableTraits->RefCount = apArg1->VTableTraits->RefCount - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value66);
                }
            }
        }
        apArg1->VTableTraits = (VTableInd*)value64;
    }
    if (value12 != 0)
    {
        value12->m20 = (value12->m20 + 1) & 0x8fbfffff;
    }
    void* value76 = apArg1->VTableTraits;
    if (value12 != (void*)apArg1->VTableTraits->pConstructor)
    {
        VTableInd* value75 = apArg1->VTableTraits;
        if (apArg1->VTableTraits->pConstructor != 0)
        {
            void* value74;
            if ((((unsigned __int64)apArg1->VTableTraits->pConstructor) & 1) != 0)
            {
                void* value68 = apArg1->VTableTraits;
                apArg1->VTableTraits->pConstructor = (Object12*)((uint8_t*)apArg1->VTableTraits->pConstructor - 1);
                value74 = value68;
            }
            else
            {
                void* value73 = apArg1->VTableTraits;
                if ((apArg1->VTableTraits->pConstructor->m20 & 0x3fffff) != 0)
                {
                    void* value70 = apArg1->VTableTraits;
                    void* value71 = apArg1->VTableTraits->pConstructor;
                    apArg1->VTableTraits->pConstructor->m20 = apArg1->VTableTraits->pConstructor->m20 - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value71);
                    value73 = value70;
                }
                value74 = value73;
            }
            value75 = (VTableInd*)value74;
        }
        value75->pConstructor = (Object12*)value12;
        value76 = value75;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_Function_ctor

// @f4 0x142165e90  Scaleform/gfx/as3/obj/as3_obj_function.h:510
namespace ns_Scaleform_GFx_AS3_Classes_Function_ctor {
struct Function;

struct Function
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_Function_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_Function_ctor(Function* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_Function_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_Function_ctor

// @f4 0x142165ec0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:767
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_ctor_VM {
struct Function;

struct Function
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
    uint8_t pad7c[0x74];
    int MethodInfoInd; // +0xf0
    uint8_t padf4[0x4];
    void* File; // +0xf8
    void* GOS; // +0x100
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_Function_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);
void Scaleform_GFx_AS3_InstanceTraits_Function_RegisterSlots(void*);

void* Scaleform_GFx_AS3_InstanceTraits_Function_ctor_VM(Function* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_Function_vftable;
    apArg1->MethodInfoInd = 0;
    apArg1->File = 0;
    apArg1->GOS = 0;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_Function;
    Scaleform_GFx_AS3_InstanceTraits_Function_RegisterSlots(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_ctor_VM

// @f4 0x142165f10  Scaleform/gfx/as3/obj/as3_obj_function.cpp:747
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_ctor_VMAbcFile {
struct VMAbcFile;
struct Function;
struct GlobalObjectScript;
struct VM;
struct Object5;

struct VMAbcFile
{
    uint8_t pad0[0x20];
    int RefCount; // +0x20
    uint8_t pad24[0x4];
    VM* VMRef; // +0x28
};

struct Function
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
    uint8_t pad7c[0xc];
    unsigned char m88; // +0x88
    uint8_t pad89[0x67];
    int MethodInfoInd; // +0xf0
    uint8_t padf4[0x4];
    void* File; // +0xf8
    void* GOS; // +0x100
};

struct GlobalObjectScript
{
    uint8_t pad0[0x20];
    int RefCount; // +0x20
};

struct VM
{
    uint8_t pad0[0x1e8];
    Object5* m1e8; // +0x1e8
};

struct Object5
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_Function_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*, void*, void*, int);
void* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void*);
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void*, void*);
void Scaleform_GFx_AS3_InstanceTraits_Function_RegisterSlots(void*);

void* Scaleform_GFx_AS3_InstanceTraits_Function_ctor_VMAbcFile(Function* apArg1, VMAbcFile* file, void* ci, unsigned long mi, GlobalObjectScript* gos)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1, file->VMRef, ci, mi);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_Function_vftable;
    (&apArg1->MethodInfoInd)[0] = mi;
    apArg1->File = file;
    file->RefCount = (file->RefCount + 1) & 0x8fbfffff;
    apArg1->GOS = gos;
    if (gos != 0)
    {
        gos->RefCount = (gos->RefCount + 1) & 0x8fbfffff;
    }
    void* result2 = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(file->VMRef->m1e8->mc8);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(&apArg1->m88, result2);
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_Function;
    Scaleform_GFx_AS3_InstanceTraits_Function_RegisterSlots(apArg1);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_ctor_VMAbcFile

// @f4 0x142165fc0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:372
namespace ns_Scaleform_GFx_AS3_Instances_Function_ctor {
struct Value
{
    uint32_t Flags;
    uint8_t pad4[0x4];
    uint64_t Bonus;
    uint64_t Val1;
    uint64_t Val2;
    __forceinline Value& operator=(const Value& rhs_)
    {
        Flags = rhs_.Flags;
        Bonus = rhs_.Bonus;
        Val1 = rhs_.Val1;
        Val2 = rhs_.Val2;
        memcpy(pad4, rhs_.pad4, sizeof(pad4));
        return *this;
    }
};

struct PageEntry
{
    uint64_t pad0;
    uint64_t m8;
    bool pad10[0x78];
};

struct ArrayPaged
{
    uint64_t NumPages;
    uint64_t Size;
    uint64_t MaxPages;
    void* m18;
    PageEntry** Pages;

    uint64_t GetSize() const { return Size; }
    const PageEntry& Back() const { return Pages[(Size - 1) >> 6][(Size - 1) & 0x3f]; }
};

struct VMAbcFile
{
    uint8_t pad0[0x88];
    Value* LoadedClasses_Data_Policy_Capacity;
    uint64_t ASStringNodeSet_pTable;
    uint8_t pad98[0x50];
    ArrayPaged Methods;
};

struct Traits
{
    uint8_t pad0[0x80];
    VMAbcFile* vm;
};

struct ValueArrayDH
{
    Value* Data;
    uint64_t Size;
    uint64_t Capacity;
    void* Heap;
};

struct Function
{
    void* vtable;
    char pad8[0x20];
    Traits* traits;
    uint8_t pad30[0x18];
    ValueArrayDH StoredScopeStack;

    Function* Scaleform_GFx_AS3_Instances_Function_ctor(Traits& tr, const ValueArrayDH& ss);
};

extern char Scaleform_GFx_AS3_Instances_Function_vftable[];
void* Scaleform_GFx_AS3_Instances_FunctionBase_ctor(void*, void*);
void Scaleform_ArrayDataDH_ctor_AS3(void*, const void*);
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(int64_t*, uint64_t, uint64_t);
extern "C" void Scaleform_GFx_AS3_Value_AddRefWeakRef(void*);
extern "C" void Scaleform_GFx_AS3_Value_AddRefInternal(void*);

static inline void PushBack(ValueArrayDH& arr, Value* src)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH((int64_t*)&arr, (uint64_t)arr.Heap, arr.Size + 1);
    Value* dst = (&arr.Data)[0] + arr.Size - 0x1;
    if (dst != nullptr)
    {
        (&dst->Flags)[0] = src->Flags;
        dst->Bonus = src->Bonus;
        (&dst->Val1)[0] = (&src->Val1)[0];
        dst->Val2 = src->Val2;
        uint32_t flags = src->Flags;
        if ((int)(flags & 0x1f) > 9)
        {
            if (((uint8_t)(flags >> 9) & 1) != 0)
            {
                Scaleform_GFx_AS3_Value_AddRefWeakRef(src);
            }
            else
            {
                Scaleform_GFx_AS3_Value_AddRefInternal(src);
            }
        }
    }
}

template<class T> inline T QLoad(const T& v) { return v; }

Function* Function::Scaleform_GFx_AS3_Instances_Function_ctor(Traits& tr, const ValueArrayDH& ss)
{
    Scaleform_GFx_AS3_Instances_FunctionBase_ctor(this, &tr);
    ((void**)this)[0] = (void*)&Scaleform_GFx_AS3_Instances_Function_vftable;
    Scaleform_ArrayDataDH_ctor_AS3(&this->StoredScopeStack, &ss);

    union { VMAbcFile* file; unsigned char pad_1[12]; };
    file = QLoad(this->traits->vm);
    uint64_t n = (&file->ASStringNodeSet_pTable)[0];
    for (uint64_t i = (file->Methods.GetSize() == 0) ? 0 : file->Methods.Back().m8; i < n; ++i)
    {
        PushBack(this->StoredScopeStack, &file->LoadedClasses_Data_Policy_Capacity[i]);
    }
    return (Function*)(this);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_Function_ctor

// @f4 0x142166100  Scaleform/gfx/as3/obj/as3_obj_function.cpp:344
namespace ns_Scaleform_GFx_AS3_Instances_FunctionAOT_ctor {
// An ActionScript 3 value: its kind and flags, then the value itself (Scaleform::GFx::AS3::Value).
struct Value
{
    uint32_t Flags;
    uint8_t pad4[0x4];
    uint64_t Bonus;
    uint64_t Val1;
    uint64_t Val2;
};

// A method body of an ABC file; only the index of its first default value is read here.
struct MethodBodyInfo
{
    uint64_t pad0;
    uint64_t DefaultValueStart;
    uint8_t pad10[0x78];
};

// A paged array of method bodies (64 per page).
struct MethodBodyArray
{
    uint64_t NumPages;
    uint64_t Size;
    uint64_t MaxPages;
    void* pad18;
    MethodBodyInfo** Pages;

    uint64_t GetSize() const { return Size; }
    const MethodBodyInfo& Back() const { return Pages[(Size - 1) >> 6][(Size - 1) & 0x3f]; }
};

struct VMAbcFile
{
    uint8_t pad0[0x88];
    Value* DefaultValues;
    uint64_t NumDefaultValues;
    uint8_t pad98[0x50];
    MethodBodyArray MethodBodies;
};

struct Traits
{
    uint8_t pad0[0x80];
    VMAbcFile* File;
};

// ArrayDH<Value, 2>: data, size, capacity and the heap the data lives in.
struct ValueArrayDH
{
    Value* Data;
    uint64_t Size;
    uint64_t Capacity;
    void* Heap;
};

struct GlobalObject;

struct FunctionAOT
{
    void* vtable;
    char pad8[0x20];
    Traits* pTraits;
    uint8_t pad30[0x18];
    GlobalObject* GO;
    ValueArrayDH StoredScopeStack;

    FunctionAOT* Scaleform_GFx_AS3_Instances_FunctionAOT_ctor(Traits& t, const ValueArrayDH& ss, GlobalObject& go);
};

// FunctionAOT's vftable
extern char Scaleform_GFx_AS3_Instances_FunctionAOT_vftable[];
// FunctionBase::FunctionBase(InstanceTraits::Traits&)
void* Scaleform_GFx_AS3_Instances_FunctionBase_ctor(void* apThis, Traits* apTraits);
// ArrayDataDH<Value, AllocatorDH<Value, 2>>::ArrayDataDH (copy)
void Scaleform_ArrayDataDH_ctor_AS3(void* apThis, const void* apOther);
// ArrayDataBase<Value, AllocatorDH<Value, 2>>::ResizeNoConstruct
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(ValueArrayDH* apThis, const void* apHeapAddr, uint64_t auiNewSize);
// Value::AddRefWeakRef and Value::AddRefInternal
void Scaleform_GFx_AS3_Value_AddRefWeakRef(const Value* apValue);
void Scaleform_GFx_AS3_Value_AddRefInternal(const Value* apValue);

// Appends a copy of the value, taking a reference to its object (a weak one when the value is weak).
static inline void PushBack(ValueArrayDH& arArray, const Value* apSrc)
{
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(&arArray, arArray.Heap, arArray.Size + 1);
    Value* pDst = arArray.Data + arArray.Size - 1;
    if (pDst)
    {
        pDst->Flags = apSrc->Flags;
        pDst->Bonus = apSrc->Bonus;
        pDst->Val1 = apSrc->Val1;
        pDst->Val2 = apSrc->Val2;
        uint32_t uiFlags = apSrc->Flags;
        if ((int)(uiFlags & 0x1f) > 9)
        {
            if (((uint8_t)(uiFlags >> 9) & 1) != 0)
                Scaleform_GFx_AS3_Value_AddRefWeakRef(apSrc);
            else
                Scaleform_GFx_AS3_Value_AddRefInternal(apSrc);
        }
    }
}

// src: PC_PDB_2019 0x142166100 (Scaleform::GFx::AS3::Instances::FunctionAOT::FunctionAOT)
// Builds the function on its traits, keeps the global object and the scope stack, then appends the file's default
// values from the last method body's first one onwards to the stored scope stack.
FunctionAOT* FunctionAOT::Scaleform_GFx_AS3_Instances_FunctionAOT_ctor(Traits& t, const ValueArrayDH& ss, GlobalObject& go)
{
    Scaleform_GFx_AS3_Instances_FunctionBase_ctor(this, &t);
    vtable = Scaleform_GFx_AS3_Instances_FunctionAOT_vftable;
    GO = &go;
    Scaleform_ArrayDataDH_ctor_AS3(&StoredScopeStack, &ss);

    VMAbcFile* pFile = pTraits->File;
    uint64_t uiNum = pFile->NumDefaultValues;
    for (uint64_t i = (pFile->MethodBodies.GetSize() == 0) ? 0 : pFile->MethodBodies.Back().DefaultValueStart; i < uiNum; ++i)
        PushBack(StoredScopeStack, &pFile->DefaultValues[i]);
    return this;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionAOT_ctor

// @f4 0x142166240  Scaleform/gfx/as3/obj/as3_obj_function.cpp:132
namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_ctor {
struct FunctionBase;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct FunctionBase
{
    void** vtable;
    uint8_t pad8[0x20];
    Object5* pTraits;
    uint8_t pad30[0x10];
    Object4* Prototype;
};

struct Object5
{
    uint8_t pad0[0x80];
    void* m80;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

extern "C" void* Scaleform_GFx_AS3_Instances_FunctionBase_vftable[];

extern "C" void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void*);
Object3* Scaleform_GFx_AS3_VM_MakeObject(void*, void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

FunctionBase* Scaleform_GFx_AS3_Instances_FunctionBase_ctor(FunctionBase* apArg1)
{
    __int64 tmp;
    Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(apArg1);
    {
        FunctionBase*& apArg1_in1 = apArg1;
        (&apArg1_in1->vtable)[0] = Scaleform_GFx_AS3_Instances_FunctionBase_vftable;
        (&apArg1_in1->Prototype)[0] = 0;
    }
    Object5* t = (&apArg1->pTraits)[0];
    void* vm = (&t->m80)[0];
    Object3* result = Scaleform_GFx_AS3_VM_MakeObject(vm, &tmp);
    void* value10 = result->m0;
    if (result->m0 != apArg1->Prototype)
    {
        void* value9 = result->m0;
        if (apArg1->Prototype != 0)
        {
            void* value8;
            if ((((unsigned __int64)apArg1->Prototype) & 1) != 0)
            {
                void* value3 = result->m0;
                (&apArg1->Prototype)[0] = (Object4*)((uint8_t*)apArg1->Prototype - 1);
                value8 = value3;
            }
            else
            {
                void* value7 = (&result->m0)[0];
                if (((&apArg1->Prototype->m20)[0] & 0x3fffff) != 0)
                {
                    void* value5 = (&result->m0)[0];
                    void* value4 = (&apArg1->Prototype)[0];
                    value7 = value5;
                    (&apArg1->Prototype->m20)[0] = (&apArg1->Prototype->m20)[0] - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value4);
                }
                value8 = value7;
            }
            value9 = value8;
        }
        (&apArg1->Prototype)[0] = (Object4*)value9;
        value10 = value9;
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_FunctionBase_ctor

// @f4 0x1421662d0  Scaleform/gfx/as3/obj/as3_obj_global.cpp:1119
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_ctor {
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_CInfo;
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_vftable;

void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void* self, void* arg, void* vtable);
void* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void* arg);
void Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void* self, void* arg);
void Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(void* self, void* arg, int flag);

struct VM
{
    uint8_t pad[0x1d8];
    void* unk1d8;
};

struct Sub
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct GlobalObject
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
    Sub unk88;
    Sub unka8;
};

GlobalObject* Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_ctor(GlobalObject* self, VM* vm)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(self, vm, &Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_CInfo);
    *(void**)self = &Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_vftable;
    void* inner = *(void**)((uint8_t*)vm->unk1d8 + 0xc8);
    void* result = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(inner);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(&self->unk88, result);
    Sub* sub = &self->unka8;
    void* field = sub->unk18;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(sub, field, 0);
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_ctor

// @f4 0x142166340  Scaleform/gfx/as3/obj/as3_obj_global.cpp:114
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObject_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_GlobalObject_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void*);

void* Scaleform_GFx_AS3_Instances_fl_GlobalObject_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_GlobalObject_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObject_ctor

// @f4 0x142166370  Scaleform/gfx/as3/obj/as3_obj_global.cpp:334
#pragma push_macro("NUMBER_OF")
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_ctor {
#define NUMBER_OF(a) (sizeof(a) / sizeof((a)[0]))

namespace Scaleform
{
typedef unsigned short UInt16;
typedef unsigned int UInt32;
typedef unsigned __int64 UPInt;

// The growth policy of Scaleform's arrays: it holds the capacity.
struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}

    UPInt Capacity;
};

// An array allocated in the local heap of its owner.
template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH
{
public:
    ArrayLH() : Data(0), Size(0) {}

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

namespace GFx
{
// Number constants of the ActionScript runtime.
class NumberUtil
{
public:
    static double POSITIVE_INFINITY();
    static double Scaleform_GFx_NumberUtil_NEGATIVE_INFINITY();   // NEGATIVE_INFINITY
    static double Scaleform_GFx_NumberUtil_NaN();   // NaN
};

namespace AS3
{
class Class;
class Traits;
class VM;

namespace InstanceTraits
{
class Traits;
}

namespace Instances
{
namespace fl
{
class GlobalObjectCPP;
class Namespace;
}
}

// A strong pointer to a garbage-collected object.
template <class T>
class SPtr
{
public:
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }

    T* pObject;
};

// A value of the ActionScript virtual machine (undefined when default-constructed).
class Value
{
public:
    Value() : Flags(0) { Bonus.pWeakProxy = 0; }

    UInt32 Flags;
    union
    {
        void* pWeakProxy;
    } Bonus;
    union
    {
        double VNumber;
        void* VObj;
        struct
        {
            void* p1;
            void* p2;
        } VS;
    } value;
};

// The static description of a built-in type.
struct TypeInfo
{
    enum
    {
        CompileTime = 0x01
    };

    UInt32 Flags;
    UInt16 InstanceSize;
    UInt16 ClassMethodNum;
    UInt16 ClassMemberNum;
    UInt16 InstanceMethodNum;
    UInt16 InstanceMemberNum;
    const char* Name;
    const char* PkgName;
    const TypeInfo* Parent;
    const TypeInfo** Implements;
};

// A native method: its thunk, result type, name and namespace.
struct ThunkInfo
{
    void* Method;
    const TypeInfo** ResultType;
    const char* Name;
    const char* NamespaceName;
    UPInt ArgInfo;
    UPInt Reserved;
};

// A native data member: its name, namespace and its offset and kind.
struct MemberInfo
{
    const char* Name;
    const char* NamespaceName;
    UInt32 OffsetAndKind;
};

// The registration record of a built-in class.
struct ClassInfo
{
    const TypeInfo* Type;
    void* Factory;
    const ThunkInfo* ClassMethod;
    const MemberInfo* ClassMember;
    const ThunkInfo* InstanceMethod;
    const MemberInfo* InstanceMember;
};

// The slots and virtual table of a type.
class Traits
{
    friend class Instances::fl::GlobalObjectCPP;

public:
    virtual ~Traits();

    void AddSlot(const MemberInfo& mi);
    Class& Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All() const;   // GetConstructor

protected:
    void Add2VT(const ClassInfo& ci, const ThunkInfo& func);

    char cData08[0x80];
    SPtr<Class> pConstructor;
    char cData90[0x38];
};

namespace InstanceTraits
{
class Traits : public AS3::Traits
{
public:
    SPtr<Instances::fl::Namespace> Ns;
};
}

namespace ClassTraits
{
class Traits : public AS3::Traits
{
public:
    InstanceTraits::Traits& GetInstanceTraits() const { return *ITraits; }

    SPtr<InstanceTraits::Traits> ITraits;
};
}

// An ActionScript object.
class Object
{
public:
    Traits& GetTraits() const { return *pTraits; }

protected:
    const void* pVTable;   // its virtual functions are not declared here (see GlobalObject)
    char cGCData08[0x20];
    SPtr<Traits> pTraits;
    char cDynAttrs30[0x10];
};

class Instance : public Object
{
public:
    Instance(InstanceTraits::Traits& t);
};

class Class : public Object
{
};

namespace Classes
{
namespace fl
{
class uint : public Class
{
};

class String : public Class
{
};
}
}

// E4X support: XML and XMLList exist only when it is enabled.
class XMLSupport
{
public:
    bool IsEnabled() const { return Enabled; }

    virtual ~XMLSupport();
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
    virtual InstanceTraits::Traits* GetITraitsXML() const;
    virtual void Unk0C();
    virtual InstanceTraits::Traits* GetITraitsXMLList() const;

    char cData08[0x20];
    bool Enabled;
};

// The ActionScript 3 virtual machine: its built-in class traits.
class VM
{
public:
    virtual ~VM();

    XMLSupport& GetXMLSupport() const { return *XMLSupport_; }

    Class& GetClassClass() const { return TraitsClassClass->GetInstanceTraits().Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(); }
    Class& GetClassObject() const { return TraitsObject->GetInstanceTraits().Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(); }
    Class& GetClassNamespace() const { return TraitsNamespace->GetInstanceTraits().Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(); }
    Class& GetClassFunction() const { return TraitsFunction->GetInstanceTraits().Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(); }
    Class& GetClassBoolean() const;   // GetClassBoolean
    Class& GetClassNumber() const;   // GetClassNumber
    Class& GetClassSInt() const;   // GetClassSInt
    Classes::fl::uint& GetClassUInt() const;
    Classes::fl::String& GetClassString() const;
    Class& GetClassArray() const;   // GetClassArray
    Class& GetClassQName() const;   // GetClassQName

    char cData08[0x30];
    SPtr<XMLSupport> XMLSupport_;
    char cData40[0x190];
    SPtr<ClassTraits::Traits> TraitsClassClass;
    SPtr<ClassTraits::Traits> TraitsObject;
    SPtr<ClassTraits::Traits> TraitsNamespace;
    SPtr<ClassTraits::Traits> TraitsFunction;
};

namespace Instances
{
namespace fl
{
// A hash of class registrations keyed by constant strings.
template <class T>
class ConstStringHash
{
public:
    ConstStringHash() : pTable(0) {}

    void* pTable;
};

// The base of the global objects (the C++ one below and those of loaded scripts).
class GlobalObject : public Instance
{
public:
    // Q14: the shared symbol map has no name for the virtual table of GlobalObjectCPP, so the derived constructor
    // passes it by address and it is stored here, where the compiler would store it.
    GlobalObject(InstanceTraits::Traits& t, const void* apVTable) : Instance(t) { pVTable = apVTable; }
};

// The global object of the ActionScript 3 runtime: the top-level classes, functions and constants.
class GlobalObjectCPP : public GlobalObject
{
public:
    GlobalObjectCPP(VM& vm, InstanceTraits::Traits& t);

    void AddFixedSlot(Class& c);
    void RegisterClassInfoTable(const ClassInfo* table[]);

    ConstStringHash<const ClassInfo*> CIRegistrationHash;
    const double PositiveInfinity;
    const double NegativeInfinity;
    const double NaN;
    const Value Undefined;   // "undefined" in the original source
    const unsigned long HIDE_NSURI_METHODS;
    const unsigned long INCLUDE_BASES;
    const unsigned long INCLUDE_INTERFACES;
    const unsigned long INCLUDE_VARIABLES;
    const unsigned long INCLUDE_ACCESSORS;
    const unsigned long INCLUDE_METHODS;
    const unsigned long INCLUDE_METADATA;
    const unsigned long INCLUDE_CONSTRUCTOR;
    const unsigned long INCLUDE_TRAITS;
    const unsigned long USE_ITRAITS;
    const unsigned long HIDE_OBJECT;
    const unsigned long FLASH10_FLAGS;
    ArrayLH<Value> Values;
    ArrayLH<SPtr<ClassTraits::Traits> > CTraits;
};
}
}
}
}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern const void* const Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_vftable[];  // the virtual table of GlobalObjectCPP
extern const ClassInfo* Scaleform_GFx_AS3_Classes_ClassRegistrationTable[];   // the built-in class registrations
extern const ThunkInfo f_AS3_Obj_All_2[13];  // the top-level functions
extern const ThunkInfo f_AS3_Obj_All_3[3];   // flash.net
extern const ThunkInfo f_AS3_Obj_All_4[1];   // flash.system
extern const ThunkInfo f_AS3_Obj_All_5[11];  // flash.utils
extern const MemberInfo Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_mi[16]; // the global constants
extern const ThunkInfo f_AS3_Obj_All_6[3];   // avmplus

// src: PC_PDB_2019 0x142166370
Instances::fl::GlobalObjectCPP::GlobalObjectCPP(VM& vm, InstanceTraits::Traits& t)
    : GlobalObject(t, Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_vftable),
      PositiveInfinity(NumberUtil::POSITIVE_INFINITY()),
      NegativeInfinity(NumberUtil::Scaleform_GFx_NumberUtil_NEGATIVE_INFINITY()),
      NaN(NumberUtil::Scaleform_GFx_NumberUtil_NaN()),
      HIDE_NSURI_METHODS(0x0001),
      INCLUDE_BASES(0x0002),
      INCLUDE_INTERFACES(0x0004),
      INCLUDE_VARIABLES(0x0008),
      INCLUDE_ACCESSORS(0x0010),
      INCLUDE_METHODS(0x0020),
      INCLUDE_METADATA(0x0040),
      INCLUDE_CONSTRUCTOR(0x0080),
      INCLUDE_TRAITS(0x0100),
      USE_ITRAITS(0x0200),
      HIDE_OBJECT(0x0400),
      FLASH10_FLAGS(0x05FF)
{
    RegisterClassInfoTable(Scaleform_GFx_AS3_Classes_ClassRegistrationTable);

    // The top-level classes, in slot order.
    AddFixedSlot(vm.GetClassObject());
    AddFixedSlot(vm.GetClassClass());
    AddFixedSlot(vm.GetClassNamespace());
    AddFixedSlot(vm.GetClassFunction());
    AddFixedSlot(vm.GetClassBoolean());
    AddFixedSlot(vm.GetClassNumber());
    AddFixedSlot(vm.GetClassSInt());
    AddFixedSlot(vm.GetClassUInt());
    AddFixedSlot(vm.GetClassString());
    AddFixedSlot(vm.GetClassArray());
    AddFixedSlot(vm.GetClassQName());

    XMLSupport& xmls = vm.GetXMLSupport();
    if (xmls.IsEnabled())
    {
        AddFixedSlot(xmls.GetITraitsXML()->Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All());
        AddFixedSlot(xmls.GetITraitsXMLList()->Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All());
    }

    // The top-level functions and those of the flash.net, flash.system, flash.utils and avmplus packages; the
    // constants are slots of the global object's traits.
    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(f_AS3_Obj_All_2); ++i)
            GetTraits().Add2VT(CInfo, f_AS3_Obj_All_2[i]);
    }
    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "flash.net", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(f_AS3_Obj_All_3); ++i)
            GetTraits().Add2VT(CInfo, f_AS3_Obj_All_3[i]);
    }
    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "flash.system", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(f_AS3_Obj_All_4); ++i)
            GetTraits().Add2VT(CInfo, f_AS3_Obj_All_4[i]);
    }
    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "flash.utils", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(f_AS3_Obj_All_5); ++i)
            GetTraits().Add2VT(CInfo, f_AS3_Obj_All_5[i]);
    }

    for (UPInt i = 0; i < NUMBER_OF(Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_mi); ++i)
        t.AddSlot(Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_mi[i]);

    {
        const TypeInfo TInfo = {TypeInfo::CompileTime, 0, 0, 0, 0, 0, "", "avmplus", NULL};
        const ClassInfo CInfo = {&TInfo, NULL};
        for (UPInt i = 0; i < NUMBER_OF(f_AS3_Obj_All_6); ++i)
            GetTraits().Add2VT(CInfo, f_AS3_Obj_All_6[i]);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectCPP_ctor
#pragma pop_macro("NUMBER_OF")

// @f4 0x142166830  Scaleform/gfx/as3/obj/as3_obj_global.cpp:1156
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_ctor {
extern char Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_CInfo[];
extern char Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_vftable[];
extern char Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_vftable[];

struct GlobalObjectScript;
struct VM;
struct Object3;
struct Object4;
struct VMAbcFile;

struct GlobalObjectScript
{
    void* m0;
    uint8_t pad8[0x80];
    uint8_t m88;
    uint8_t pad89[0x1f];
    uint8_t ma8;
    uint8_t pada9[0x47];
    void* File;
    void* Script;
};

struct VM
{
    uint8_t pad0[0x1d8];
    Object3* m1d8;
};

struct Object3
{
    uint8_t pad0[0xc8];
    void* mc8;
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18;
};

struct VMAbcFile
{
    uint8_t pad0[0x20];
    int RefCount;
};

void* Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*, void*, void*, void*);
void* Scaleform_GFx_AS3_Traits_AddSlots(void*, void*, void*, void*, int);
void* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void*);
void* Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(Object4*, void*, int);
void* Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(void*, void*);

extern "C" void* Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_ctor(GlobalObjectScript* apArg1, VMAbcFile* file, VM* vm, void* script)
{
    __int64 tmp;
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1, vm, Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_CInfo, script);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObject_vftable;
    uintptr_t traitsAddr = (uintptr_t)vm->m1d8;
    void* classPtr = *(void**)(traitsAddr + 0xc8);
    void* result2 = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(classPtr);
    Scaleform_GFx_AS3_SPtr_Scaleform_GFx_AS3_Class_SetPtr(&apArg1->m88, result2);
    Object4* sub = (Object4*)&apArg1->ma8;
    Scaleform_ArrayDataBase_ResizeNoConstruct_Value_AllocatorDH(sub, sub->m18, 0);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_vftable;
    (&apArg1->File)[0] = file;
    if (file != 0)
        file->RefCount = (file->RefCount + 1) & 0x8fbfffff;
    apArg1->Script = script;
    Scaleform_GFx_AS3_Traits_AddSlots(apArg1, &tmp, script, file, 0x48);
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_GlobalObjectScript_ctor

// @f4 0x142166900  Scaleform/gfx/as3/obj/as3_obj_global.cpp:144
namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_ctor {
struct GlobalObjectScript;

struct GlobalObjectScript
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    unsigned char Initialized; // +0x40
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void*);

void* Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_ctor(GlobalObjectScript* apArg1)
{
    Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_vftable;
    apArg1->Initialized = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_GlobalObjectScript_ctor

// @f4 0x142166930  Scaleform/gfx/as3/as3_instance.h:320
namespace ns_Scaleform_GFx_AS3_Instance_ctor_VM {
struct Instance;

struct Instance
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instance_vftable[];
void Scaleform_GFx_AS3_Object_ctor_VM(void*);

void* Scaleform_GFx_AS3_Instance_ctor_VM(Instance* apArg1)
{
    Scaleform_GFx_AS3_Object_ctor_VM(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instance_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instance_ctor_VM

// @f4 0x142166960  Scaleform/gfx/as3/obj/as3_obj_object.cpp:34
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_Interface_vftable[];
extern void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void);

uint64_t * Scaleform_GFx_AS3_InstanceTraits_Interface_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor();
  self[0xe] = self[0xe] | 4;
  *(uint32_t *)(self + 0xd) = 0x40;
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_InstanceTraits_Interface_vftable);
  return self;
}

// @f4 0x1421669c0  Scaleform/gfx/as3/obj/as3_obj_math.cpp:349
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Math_ctor {
struct Math;

struct Math
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_Math_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_Math_ctor(Math* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_Math_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Math_ctor

// @f4 0x1421669f0  Scaleform/gfx/as3/obj/as3_obj_math.cpp:45
extern uint8_t Scaleform_GFx_AS3_Classes_fl_Math_vftable[];
extern void Scaleform_GFx_AS3_Class_ctor(void);

uint64_t * Scaleform_GFx_AS3_Classes_fl_Math_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_Class_ctor();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Classes_fl_Math_vftable);
  self[10] = 0x40026bb1bbb55516;
  self[0xb] = 0x4005bf0a8b145769;
  self[0xc] = 0x3fe62e42fefa39ef;
  self[0xd] = 0x3fdbcb7b1526e50e;
  self[0xe] = 0x3ff71547652b82fe;
  self[0xf] = 0x400921fb54442d18;
  self[0x10] = 0x3fe6a09e667f3bcd;
  self[0x11] = 0x3ff6a09e667f3bcd;
  return self;
}

// @f4 0x142166a90  Scaleform/gfx/as3/obj/as3_obj_function.cpp:597
extern uint8_t Scaleform_GFx_AS3_fl_FunctionCI[];
extern uint8_t Scaleform_GFx_AS3_fl_FunctionCICpp[];
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_MethodInd_vftable[];
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_MethodInd_f[];
extern void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Traits_Add2VT_ClassInfo(uint64_t, uint64_t, uint64_t);

uint64_t * Scaleform_GFx_AS3_InstanceTraits_MethodInd_ctor(uint64_t *self,uint64_t vm)
{
  uint8_t **value1;
  int64_t value2;

  Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor((uint64_t)(self), (uint64_t)(vm), (uint64_t)(Scaleform_GFx_AS3_fl_FunctionCICpp));
  *(uint32_t *)(self + 0xf) = 9;
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_InstanceTraits_MethodInd_vftable);
  value1 = (uint8_t **)Scaleform_GFx_AS3_InstanceTraits_MethodInd_f;
  value2 = 3;
  do {
    Scaleform_GFx_AS3_Traits_Add2VT_ClassInfo((uint64_t)(self), (uint64_t)(Scaleform_GFx_AS3_fl_FunctionCI), (uint64_t)(value1));
    value1 = value1 + 6;
    value2 = value2 + -1;
  } while (value2 != 0);
  return self;
}

// @f4 0x142166b00  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:614
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Namespace_ctor {
struct Namespace;

struct Namespace
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_Namespace_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_Namespace_ctor(Namespace* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_Namespace_vftable;
    apArg1->TraitsType = 6;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Namespace_ctor

// @f4 0x142166b30  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:549
namespace ns_Scaleform_GFx_AS3_Classes_fl_Namespace_ctor {
struct Namespace;

struct Namespace
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_Namespace_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_Namespace_ctor(Namespace* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_Namespace_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Namespace_ctor

// @f4 0x142166b60  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:418
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_ctor {
struct Namespace;
struct VM;
struct MemoryHeap;
struct Object4;

struct Namespace
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    uint32_t m78; // +0x78
    uint8_t pad7c[116];
    void* mf0; // +0xf0
};

struct VM
{
    uint8_t pad0[0x30u];
    MemoryHeap* m30; // +0x30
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
    virtual Object4* vf10(int, int);
};

struct Object4
{
    void* volatile m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
};

extern unsigned char Scaleform_RefCountImplCore_vftable[];
extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_vftable[];
extern unsigned char Scaleform_GFx_AS3_NamespaceInstanceFactory_vftable[];
int Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_ctor(Namespace* apArg1, VM* vm)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1, vm);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_vftable;
    (&apArg1->mf0)[0] = 0;
    apArg1->m78 = 6;
    Object4* result2;
    result2 = (Object4*)(vm->m30->vf10(0 + 0x20u, 0));
    Object4* value4;
    if (result2)
    {
        result2->m0 = Scaleform_RefCountImplCore_vftable;
        (&result2->m0)[0] = Scaleform_GFx_AS3_NamespaceInstanceFactory_vftable;
        (&result2->m8)[0] = 1;
        (&result2->m10)[0] = 0;
        result2->m18 = apArg1;
        value4 = result2;
    }
    else
    {
        value4 = 0;
    }
    if (apArg1->mf0 != nullptr)
    {
        Scaleform_RefCountImpl_Release(apArg1->mf0);
    }
    (&apArg1->mf0)[0] = value4;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Namespace_ctor

// @f4 0x142166c00  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:197
namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_ctor_char {
extern const void* Scaleform_GFx_AS3_Instances_fl_Namespace_vftable[];
namespace Scaleform {
template<class T>class Ptr {public:T* pObject;Ptr():pObject(0){} };
namespace GFx {
class ASStringManager;
struct ASStringNode {
    const char* pData;ASStringManager* pManager;ASStringNode* pLower;unsigned long RefCount,HashFlags;unsigned int Size;
};
class ASStringManager {public:ASStringNode* CreateConstStringNode(const char*,size_t,unsigned long);};
class ASString {
public:ASStringNode* pNode;
    ASString(ASStringManager* manager,const char* text) {
        size_t length=strlen(text);
        pNode=manager->CreateConstStringNode(text,length,0);++pNode->RefCount;
    }
};
namespace AS3 {
class StringManager {public:ASStringNode* Builtins[65];ASStringManager* pStringManager;const char** pStaticStrings;};
template<int Id>class RefCountCollector;
class VM {
public:const void* vtable;bool Initialized,InDestructor,LoadingAbcFile;
    StringManager& StringManagerRef;RefCountCollector<328>* GC;
};
template<int Id>class RefCountBaseGC {
public:
    const void* const* vtable;
    RefCountCollector<Id>* _pRCC;
    const RefCountBaseGC* pNext;const RefCountBaseGC* pPrev;unsigned long RefCount;
    RefCountBaseGC(RefCountCollector<Id>* collector):_pRCC(collector),RefCount(1){}
};
class GASRefCountBase:public RefCountBaseGC<328> {
public:GASRefCountBase(RefCountCollector<328>* collector,const void* const* table):RefCountBaseGC<328>(collector){vtable=table;}
};
class Value {
public:unsigned long Flags;unsigned __int64 Bonus;unsigned __int64 value[2];
    Value():Flags(0),Bonus(0){}
};
class NamespaceInstanceFactory;
namespace Abc {enum NamespaceKind {UnknownNamespace=0};}
namespace Instances {namespace fl {
class Namespace:public GASRefCountBase {
public:
    __int64 Kind:4;unsigned __int64 IsInterface:1;
    VM& VMRef;ASString Uri;Ptr<NamespaceInstanceFactory> pFactory;Value Prefix;
    Namespace(VM& vm,Abc::NamespaceKind kind,const char* uri);
};
// src: PC_PDB_2019 0x142166c00
Namespace::Namespace(VM& vm,Abc::NamespaceKind kind,const char* uri):GASRefCountBase(vm.GC,Scaleform_GFx_AS3_Instances_fl_Namespace_vftable),Kind(kind),IsInterface(false),VMRef(vm),Uri(vm.StringManagerRef.pStringManager,uri) {

}
} }
} }
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_ctor_char

// @f4 0x142166c80  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:214
namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_ctor_NamespaceInstanceFactory {
struct VM;
struct Namespace;
struct ASString;
struct Value;

struct VM
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Namespace
{
    void* m0;
    void* m8;
    uint8_t pad10[0x10];
    int m20;
    uint8_t pad24[0x4];
    void* m28;
    void* m30;
    void* m38;
    void* m40;
    int m48;
    uint8_t pad4c[0x4];
    void* m50;
    void* m58;
    void* m60;
};

struct ASString
{
    ASStringNode* m0;
};


struct Value
{
    uint32_t m0;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
    void* m18;
};

extern uint8_t Scaleform_GFx_AS3_Instances_fl_Namespace_vftable[];
extern "C" void Scaleform_GFx_AS3_Value_AddRefInternal(void*);
extern "C" void Scaleform_GFx_AS3_Value_AddRefWeakRef(void*);
extern "C" void Scaleform_RefCountImpl_AddRef(void*, VM*, void*, unsigned __int64);

Namespace* Scaleform_GFx_AS3_Instances_fl_Namespace_ctor(Namespace* apArg1, VM* vm, void* factory, int kind, ASString* uri, Value* prefix)
{
    void* value = vm->m18;
    apArg1->m20 = 1;
    apArg1->m30 = vm;
    (&apArg1->m8)[0] = value;
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_Namespace_vftable;
    void* hoist2 = apArg1->m28;
    (*(unsigned __int64*)&apArg1->m28) = ((unsigned __int64)(unsigned int)(kind & 0xf)) | (((unsigned __int64)hoist2) & 0xffffffffffffffe0);
    ASStringNode* hoist0 = uri->m0;
    apArg1->m38 = hoist0;
    ++hoist0->RefCount;
    if (factory != 0)
    {
        Scaleform_RefCountImpl_AddRef(factory, vm, factory, ((unsigned __int64)(unsigned int)(kind & 0xf)) | (((unsigned __int64)hoist2) & 0xffffffffffffffe0));
    }
    apArg1->m40 = factory;
    apArg1->m48 = (int)prefix->m0;
    apArg1->m50 = prefix->m8;
    apArg1->m58 = prefix->m10;
    apArg1->m60 = prefix->m18;
    uint32_t flags = prefix->m0;
    if ((int)(flags & 0x1f) > 9)
    {
        if (((uint8_t)(flags >> 9) & 1) != 0)
        {
            Scaleform_GFx_AS3_Value_AddRefWeakRef(prefix);
            return apArg1;
        }
        Scaleform_GFx_AS3_Value_AddRefInternal(prefix);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Namespace_ctor_NamespaceInstanceFactory

// @f4 0x142166dc0  Scaleform/gfx/as3/obj/as3_obj_number.cpp:360
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Number_ctor {
struct Number;

struct Number
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_Number_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_Number_ctor(Number* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_Number_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_Number;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Number_ctor

// @f4 0x142166df0  Scaleform/gfx/as3/obj/as3_obj_number.cpp:308
namespace ns_Scaleform_GFx_AS3_Classes_fl_Number_ctor {
struct Number
{
    void* vtable;
    uint8_t unk08[0x50 - 0x08];
    double NaN;
    double NEGATIVE_INFINITY;
    double POSITIVE_INFINITY;
    uint64_t MIN_VALUE;
    uint64_t MAX_VALUE;
};

void Scaleform_GFx_AS3_Class_ctor(Number* self);
double Scaleform_GFx_NumberUtil_NaN();
double Scaleform_GFx_NumberUtil_NEGATIVE_INFINITY();
double Scaleform_GFx_NumberUtil_POSITIVE_INFINITY();

extern char Scaleform_GFx_AS3_Classes_fl_Number_vftable;

Number* Scaleform_GFx_AS3_Classes_fl_Number_ctor(Number* self)
{
    Scaleform_GFx_AS3_Class_ctor(self);
    self->vtable = &Scaleform_GFx_AS3_Classes_fl_Number_vftable;
    self->NaN = Scaleform_GFx_NumberUtil_NaN();
    self->NEGATIVE_INFINITY = Scaleform_GFx_NumberUtil_NEGATIVE_INFINITY();
    self->POSITIVE_INFINITY = Scaleform_GFx_NumberUtil_POSITIVE_INFINITY();
    self->MIN_VALUE = 0x10000000000000;
    self->MAX_VALUE = 0x7fefffffffffffff;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Number_ctor

// @f4 0x142166e50  Scaleform/gfx/as3/obj/as3_obj_number.cpp:61
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Number_ctor {
struct Number;

struct Number
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_Number_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Number_ctor(Number* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_Number_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_Number;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Number_ctor

// @f4 0x142166e80  Scaleform/gfx/as3/obj/as3_obj_object.cpp:494
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_Object_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_Object_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Object_ctor

// @f4 0x142166eb0  Scaleform/gfx/as3/obj/as3_obj_object.cpp:424
namespace ns_Scaleform_GFx_AS3_Classes_fl_Object_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_Object_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_Object_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_Object_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_Object_ctor

// @f4 0x142166ee0  Scaleform/gfx/as3/obj/as3_obj_object.cpp:379
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_Object_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_Object_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_Object_ctor

// @f4 0x142166f10  Scaleform/gfx/as3/obj/as3_obj_object.cpp:355
namespace ns_Scaleform_GFx_AS3_Instances_fl_Object_ctor_VM {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_Object_vftable[];
void Scaleform_GFx_AS3_Object_ctor_VM(void*);

void* Scaleform_GFx_AS3_Instances_fl_Object_ctor_VM(Object* apArg1)
{
    Scaleform_GFx_AS3_Object_ctor_VM(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_Object_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Object_ctor_VM

// @f4 0x142166f40  Scaleform/gfx/as3/obj/as3_obj_object.cpp:58
namespace ns_Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_Object_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void*);

void* Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits(Object* apArg1)
{
    Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_Object_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Object_ctor_InstanceTraits

// @f4 0x142166f70  Scaleform/gfx/as3/obj/as3_obj_date.cpp:1117
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_Parser_ctor {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{
class Date
{
  public:
    // src: PC_PDB_2019 Scaleform::GFx::AS3::Instances::fl::Date::Parser
    struct Parser
    {
        Parser(const char *str);
        bool Valid, HasYear, HasMonth, HasDay, HasTime, HasTZA;
        int Month, Day, Year, DayOfWeek, TZA, Hour, Minute, Sec;

      private:
        // Token values follow the date keyword interpreter.
        enum StringType
        {
            Unknown,
            MonthName,
            WeekdayName,
            GMT,
            UTC,
            AM,
            PM
        };
        static StringType interpretDateString(const char *, __int64, int *);
        static bool isDigit(char character)
        {
            return character >= '0' && character <= '9';
        }
        static const char *skipDelimiters(const char *str)
        {
            char character = *str;
            while (character && (character <= ' ' || character == ',' || (character == '-' && !isDigit(str[1]))))
                character = *++str;
            return str;
        }
        static const char *parseInteger(const char *str, int &value)
        {
            value = 0;
            while (*str >= '0' && *str <= '9')
            {
                value = value * 10 + *str - '0';
                ++str;
            }
            return str;
        }
    };
};

static_assert(sizeof(Date::Parser) == 40, "date parser");
static_assert(offsetof(Date::Parser, Valid) == 0, "Valid");
static_assert(offsetof(Date::Parser, HasYear) == 1, "HasYear");
static_assert(offsetof(Date::Parser, HasMonth) == 2, "HasMonth");
static_assert(offsetof(Date::Parser, HasDay) == 3, "HasDay");
static_assert(offsetof(Date::Parser, HasTime) == 4, "HasTime");
static_assert(offsetof(Date::Parser, HasTZA) == 5, "HasTZA");
static_assert(offsetof(Date::Parser, Month) == 8, "Month");
static_assert(offsetof(Date::Parser, Day) == 12, "Day");
static_assert(offsetof(Date::Parser, Year) == 16, "Year");
static_assert(offsetof(Date::Parser, DayOfWeek) == 20, "DayOfWeek");
static_assert(offsetof(Date::Parser, TZA) == 24, "TZA");
static_assert(offsetof(Date::Parser, Hour) == 28, "Hour");
static_assert(offsetof(Date::Parser, Minute) == 32, "Minute");
static_assert(offsetof(Date::Parser, Sec) == 36, "Sec");

// src: PC_PDB_2019 0x142166f70
Date::Parser::Parser(const char *str)
    : Valid(true), HasYear(false), HasMonth(false), HasDay(false), HasTime(false), HasTZA(false), Month(-1), Day(-1),
      Year(-1), DayOfWeek(-1), TZA(0), Hour(0), Minute(0), Sec(0)
{
    int val;
    while (*str)
    {
        str = skipDelimiters(str);
        if (!*str)
            break;
        if (*str == '-')
        {
            if (HasYear)
            {
                Valid = false;
                return;
            }
            str = parseInteger(str, Year);
            Year = -Year;
            HasYear = true;
            ++str;
        }
        else if (isDigit(*str))
        {
            str = parseInteger(str, val);
            str = skipDelimiters(str);
            if (*str == ':')
            {
                if (HasTime)
                {
                    Valid = false;
                    return;
                }
                HasTime = true;
                Hour = val;
                ++str;
                str = skipDelimiters(str);
                if (isDigit(*str))
                {
                    str = parseInteger(str, Minute);
                    if (*str == ':')
                    {
                        ++str;
                        str = skipDelimiters(str);
                        if (isDigit(*str))
                            str = parseInteger(str, Sec);
                    }
                }
            }
            else if (*str == '/')
            {
                if (HasYear)
                {
                    Valid = false;
                    return;
                }
                Month = val - 1;
                ++str;
                str = skipDelimiters(str);
                if (!isDigit(*str))
                {
                    Valid = false;
                    return;
                }
                str = parseInteger(str, Day);
                str = skipDelimiters(str);
                if (*str != '/')
                {
                    Valid = false;
                    return;
                }
                ++str;
                str = skipDelimiters(str);
                if (!isDigit(*str))
                {
                    Valid = false;
                    return;
                }
                str = parseInteger(str, Year);
                HasYear = HasMonth = HasDay = true;
            }
            else
            {
                if (!HasDay)
                {
                    if (val > 31)
                    {
                        if (!HasYear)
                        {
                            HasYear = true;
                            Year = val;
                        }
                        else
                        {
                            Valid = false;
                            return;
                        }
                    }
                    else
                    {
                        HasDay = true;
                        Day = val;
                    }
                }
                else
                {
                    if (!HasYear)
                    {
                        HasYear = true;
                        Year = val;
                    }
                    else
                    {
                        Valid = false;
                        return;
                    }
                }
            }
        }
        else
        {
            const char *end = str;
            while (*end > ' ' && *end != ',' && *end != '-')
                ++end;
            StringType type = interpretDateString(str, end - str, &val);
            int sign = 1;
            str = end;
            switch (type)
            {
            case Unknown:
                Valid = false;
                return;
            case MonthName:
                if (HasMonth)
                {
                    Valid = false;
                    return;
                }
                HasMonth = true;
                Month = val;
                break;
            case WeekdayName:
                if (DayOfWeek != -1)
                {
                    Valid = false;
                    return;
                }
                DayOfWeek = val;
                break;
            case GMT: {
                if (HasTZA)
                {
                    Valid = false;
                    return;
                }
                if (*str != '+' && *str != '-')
                {
                    Valid = false;
                    return;
                }
                if (*str == '-')
                    sign = -1;
                ++str;
                if (*str < '0' || *str > '9')
                {
                    Valid = false;
                    return;
                }
                str = parseInteger(str, val);
                HasTZA = true;
                TZA = (val / 100 * 60 + val % 100) * sign * 60000;
                break;
            }
            case UTC:
                if (HasTZA)
                {
                    Valid = false;
                    return;
                }
                HasTZA = true;
                break;
            case PM:
                if (!HasTime || Hour > 12)
                {
                    Valid = false;
                    return;
                }
                if (Hour != 12)
                    Hour += 12;
                break;
            case AM:
                if (!HasTime || Hour > 12)
                {
                    Valid = false;
                    return;
                }
                if (Hour == 12)
                    Hour = 0;
                break;
            }
        }
    }
    if (!HasYear || !HasMonth || !HasDay)
        Valid = false;
}
} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_Parser_ctor

// @f4 0x1421674e0  Scaleform/gfx/as3/as3_object.h:308
void Scaleform_GFx_AS3_Value_ctor_Object(void* self, void* arg);

struct PropRef
{
    uint64_t pSI;
    uint64_t SlotIndex;
};

PropRef* Scaleform_GFx_AS3_PropRef_ctor_Object(PropRef* self, void* arg, uint64_t flags)
{
    self->pSI = flags | 2;
    Scaleform_GFx_AS3_Value_ctor_Object((char*)self + 0x10, arg);
    return self;
}

// @f4 0x142167510  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:439
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_QName_ctor {
struct QName;

struct QName
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_QName_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_QName_ctor(QName* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_QName_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_QName;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_QName_ctor

// @f4 0x142167540  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:391
namespace ns_Scaleform_GFx_AS3_Classes_fl_QName_ctor {
struct QName;

struct QName
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_QName_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_QName_ctor(QName* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_QName_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_QName_ctor

// @f4 0x142167570  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:360
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_ctor {
struct QName;

struct QName
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_QName_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_QName_ctor(QName* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_QName_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_QName;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_QName_ctor

// @f4 0x1421675a0  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:53
namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_ctor_AS3_Obj_All {
struct QName;

struct Sub
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount;
    uint32_t unk1c;
    uint32_t flags;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Sub* unk40;
    Sub* unk48;
};

struct VM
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
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
};

struct Traits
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
    VM* unk80;
};

struct QName
{
    void* vtable;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    Sub* LocalName;
    Sub* Ns;
};

extern void* Scaleform_GFx_AS3_Instances_fl_QName_vftable;

void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(QName* object, Traits* holder);

QName* Scaleform_GFx_AS3_Instances_fl_QName_ctor_AS3_Obj_All(QName* object, Traits* t)
{
    Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(object, t);
    object->vtable = &Scaleform_GFx_AS3_Instances_fl_QName_vftable;

    Sub* sub = *(Sub**)((uint8_t*)object + 0x28);
    VM* inner = *(VM**)((uint8_t*)sub + 0x80);
    uint8_t* base = *(uint8_t**)((uint8_t*)inner + 0x10);
    Sub* target = (Sub*)(*(uint8_t**)(base + 0x208) + 0x40);
    object->LocalName = target;
    ++target->refCount;

    Sub* other = *(Sub**)((uint8_t*)t->unk80 + 0x1a8);
    object->Ns = other;
    if (other != 0)
    {
        uint32_t flags = other->flags;
        ++flags;
        flags &= 0x8fbfffff;
        other->flags = flags;
    }

    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_QName_ctor_AS3_Obj_All

// @f4 0x142167620  Scaleform/gfx/as3/obj/as3_obj_qname.cpp:154
extern uint8_t Scaleform_GFx_AS3_Instances_fl_QName_vftable[];
extern void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_QName_ctor_ASString(uint64_t *self,uint64_t t,int64_t *n,int64_t ns)
{
  int *value1;
  int64_t value2;

  Scaleform_GFx_AS3_Instance_ctor_InstanceTraits();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_QName_vftable);
  value2 = *n;
  self[8] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  self[9] = ns;
  if (ns != 0) {
    *(uint32_t *)(ns + 0x20) = *(int *)(ns + 0x20) + 1U & 0x8fbfffff;
  }
  return self;
}

// @f4 0x142167680  Scaleform/gfx/as3/obj/as3_obj_rangeerror.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_RangeError_ctor {
struct RangeError;

struct RangeError
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_RangeError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_RangeError_ctor(RangeError* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_RangeError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_RangeError_ctor

// @f4 0x1421676b0  Scaleform/gfx/as3/obj/as3_obj_referenceerror.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ReferenceError_ctor {
struct ReferenceError;

struct ReferenceError
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_ReferenceError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_ReferenceError_ctor(ReferenceError* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_ReferenceError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ReferenceError_ctor

// @f4 0x1421676e0  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:480
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_RegExp_ctor {
struct RegExp;

struct RegExp
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_RegExp_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_RegExp_ctor(RegExp* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_RegExp_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_RegExp_ctor

// @f4 0x142167710  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:427
namespace ns_Scaleform_GFx_AS3_Classes_fl_RegExp_ctor {
struct RegExp;

struct RegExp
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_RegExp_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_RegExp_ctor(RegExp* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_RegExp_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_RegExp_ctor

// @f4 0x142167740  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:407
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_ctor {
struct RegExp;

struct RegExp
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_ctor(RegExp* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_RegExp_ctor

// @f4 0x142167770  Scaleform/gfx/as3/obj/as3_obj_regexp.cpp:70
namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_ctor {
struct RegExp;

struct RegExp
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* CompRegExp; // +0x40
    unsigned int MatchOffset; // +0x48
    int MatchLength; // +0x4c
    unsigned char m50; // +0x50
    uint8_t pad51[0x7];
    unsigned char IsGlobal; // +0x58
    uint8_t pad59[0x3];
    int LastIndex; // +0x5c
    int OptionFlags; // +0x60
    unsigned char HasNamedGroups; // +0x64
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_RegExp_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void*);
void Scaleform_String_ctor_SF_String_2(void*);

void* Scaleform_GFx_AS3_Instances_fl_RegExp_ctor(RegExp* apArg1)
{
    Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(apArg1);
    apArg1->CompRegExp = 0;
    apArg1->MatchOffset = 0xffffffff;
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_RegExp_vftable;
    apArg1->MatchLength = 0;
    Scaleform_String_ctor_SF_String_2(&apArg1->m50);
    apArg1->IsGlobal = 0;
    apArg1->LastIndex = 0;
    apArg1->OptionFlags = 0x800;
    apArg1->HasNamedGroups = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_RegExp_ctor

// @f4 0x1421677d0  Scaleform/gfx/as3/obj/as3_obj_securityerror.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_SecurityError_ctor {
struct SecurityError;

struct SecurityError
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_SecurityError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_SecurityError_ctor(SecurityError* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_SecurityError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_SecurityError_ctor

// @f4 0x142167830  Scaleform/gfx/as3/obj/as3_obj_string.cpp:1230
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_String_ctor {
struct String;

struct String
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_String_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_String_ctor(String* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_String_vftable;
    apArg1->m78 = 5;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_String_ctor

// @f4 0x142167860  Scaleform/gfx/as3/obj/as3_obj_string.cpp:1134
namespace ns_Scaleform_GFx_AS3_Classes_fl_String_ctor {
struct String;

struct String
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_String_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_String_ctor(String* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_String_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_String_ctor

// @f4 0x142167890  Scaleform/gfx/as3/obj/as3_obj_string.cpp:90
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_ctor {
struct String;

struct String
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_String_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_String_ctor(String* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_String_vftable;
    apArg1->m78 = 5;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_String_ctor

// @f4 0x1421678c0  Scaleform/gfx/as3/obj/as3_obj_syntaxerror.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_SyntaxError_ctor {
struct SyntaxError;

struct SyntaxError
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_SyntaxError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_SyntaxError_ctor(SyntaxError* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_SyntaxError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_SyntaxError_ctor

// @f4 0x1421678f0  Scaleform/gfx/as3/obj/as3_obj_function.cpp:545
extern uint8_t Scaleform_GFx_AS3_fl_FunctionCI[];
extern uint8_t Scaleform_GFx_AS3_fl_FunctionCICpp[];
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_Thunk_vftable[];
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_Thunk_f[];
extern void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Traits_Add2VT_ClassInfo(uint64_t, uint64_t, uint64_t);

uint64_t * Scaleform_GFx_AS3_InstanceTraits_Thunk_ctor(uint64_t *self,uint64_t vm)
{
  uint8_t **value1;
  int64_t value2;

  Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor((uint64_t)(self), (uint64_t)(vm), (uint64_t)(Scaleform_GFx_AS3_fl_FunctionCICpp));
  *(uint32_t *)(self + 0xf) = 9;
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_InstanceTraits_Thunk_vftable);
  value1 = (uint8_t **)Scaleform_GFx_AS3_InstanceTraits_Thunk_f;
  value2 = 3;
  do {
    Scaleform_GFx_AS3_Traits_Add2VT_ClassInfo((uint64_t)(self), (uint64_t)(Scaleform_GFx_AS3_fl_FunctionCI), (uint64_t)(value1));
    value1 = value1 + 6;
    value2 = value2 + -1;
  } while (value2 != 0);
  return self;
}

// @f4 0x142167960  Scaleform/gfx/as3/obj/as3_obj_function.cpp:702
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_f[];
extern uint8_t Scaleform_GFx_AS3_fl_FunctionCI[];
extern uint8_t Scaleform_GFx_AS3_fl_FunctionCIThunk[];
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_vftable[];
extern void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Traits_Add2VT_ClassInfo(uint64_t, uint64_t, uint64_t);

uint64_t * Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_ctor(uint64_t *self,uint64_t vm)
{
  Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor((uint64_t)(self), (uint64_t)(vm), (uint64_t)(Scaleform_GFx_AS3_fl_FunctionCIThunk));
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_vftable);
  *(uint32_t *)(self + 0xf) = 9;
  Scaleform_GFx_AS3_Traits_Add2VT_ClassInfo((uint64_t)(self), (uint64_t)(Scaleform_GFx_AS3_fl_FunctionCI), (uint64_t)(Scaleform_GFx_AS3_InstanceTraits_ThunkFunction_f));
  return self;
}

// @f4 0x1421679b0  Scaleform/gfx/as3/obj/as3_obj_function.h:213
namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_ctor {
struct ThunkFunction
{
    void* vtable;
    uint8_t unk08[0x48 - 0x08];
    void* Thunk;
};

void Scaleform_GFx_AS3_Instances_FunctionBase_ctor(ThunkFunction* object);

extern char Scaleform_GFx_AS3_Instances_ThunkFunction_vftable;

ThunkFunction* Scaleform_GFx_AS3_Instances_ThunkFunction_ctor(ThunkFunction* object, void* t, void* thunk)
{
    Scaleform_GFx_AS3_Instances_FunctionBase_ctor(object);
    object->vtable = &Scaleform_GFx_AS3_Instances_ThunkFunction_vftable;
    object->Thunk = thunk;
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_ThunkFunction_ctor

// @f4 0x1421679f0  Scaleform/gfx/as3/obj/as3_obj_date.cpp:916
uint8_t * Scaleform_GFx_AS3_Instances_fl_Date_TimeHolder_ctor(uint8_t *self,double time,double tza)
{
    double v1;
    double v2;
    double v3;

    v3 = time + tza;
    *(double *)(self + 0x28) = tza;
    v1 = floor(v3 / 3600000.0);
    v1 = fmod(v1,24.0);
    if (0.0 > v1) {
        v1 = v1 + 24.0;
    }
    *(double *)self = v1;
    v1 = floor(v3 / 60000.0);
    v1 = fmod(v1,60.0);
    if (0.0 > v1) {
        v1 = v1 + 60.0;
    }
    *(double *)(self + 8) = v1;
    v1 = floor(v3 / 1000.0);
    v2 = fmod(v1,60.0);
    v1 = v2;
    if (0.0 > v2) {
        v1 = v2 + 60.0;
    }
    *(double *)(self + 0x10) = v1;
    if (0.0 > v2) {
        v2 = v2 + 60.0;
    }
    *(double *)(self + 0x18) = v2;
    v3 = floor(v3 / 86400000.0);
    *(double *)(self + 0x20) = v3;
    return self;
}

// @f4 0x142167af0  Scaleform/gfx/as3/obj/as3_obj_typeerror.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_TypeError_ctor {
struct TypeError;

struct TypeError
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_TypeError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_TypeError_ctor(TypeError* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_TypeError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_TypeError_ctor

// @f4 0x142167b20  Scaleform/gfx/as3/obj/as3_obj_urierror.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_URIError_ctor {
struct URIError;

struct URIError
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_URIError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_URIError_ctor(URIError* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_URIError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_URIError_ctor

// @f4 0x142167b50  Scaleform/gfx/as3/obj/as3_obj_uninitializederror.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_UninitializedError_ctor {
struct UninitializedError;

struct UninitializedError
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_UninitializedError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_UninitializedError_ctor(UninitializedError* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_UninitializedError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_UninitializedError_ctor

// @f4 0x142167b80  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:123
extern uint8_t Scaleform_GFx_AS3_ClassTraits_UserDefined_vftable[];
extern void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_AS3_All_2(uint64_t, uint64_t, uint64_t);

uint64_t * Scaleform_GFx_AS3_ClassTraits_UserDefined_ctor(uint64_t *self,int64_t file,uint64_t vm,uint64_t info)
{
  Scaleform_GFx_AS3_ClassTraits_Traits_ctor_AS3_All_2((uint64_t)(self), (uint64_t)(vm), (uint64_t)(0));
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_ClassTraits_UserDefined_vftable);
  self[0x1a] = file;
  if (file != 0) {
    *(uint32_t *)(file + 0x20) = *(int *)(file + 0x20) + 1U & 0x8fbfffff;
  }
  self[0xe] = self[0xe] | 0x10;
  self[0x1b] = info;
  return self;
}

// @f4 0x142167bf0  Scaleform/gfx/as3/obj/as3_obj_userdefined.cpp:30
namespace ns_Scaleform_GFx_AS3_Classes_UserDefined_ctor {
namespace Scaleform
{
	struct ArrayDefaultPolicy;

	// src: symbol map
	template <class T, int SID, class Policy>
	class ArrayDH
	{
	public:
		char pad00[0x20];
	};

	namespace GFx
	{
		namespace AS3
		{
			class Value;
			class Object;

			typedef ArrayDH<Value, 2, ArrayDefaultPolicy> ValueArrayDH;

			namespace Classes
			{
				// src: PC_PDB_2019 Scaleform::GFx::AS3::Classes::UserDefined
				class UserDefined;
			}

			struct CheckResult
			{
				bool result;
			};

			struct CallFrame
			{
				char             pad00[8];
				unsigned __int64 scopeStackBase;
				char             pad10[0x78];
			};

			template <class T, int PageShift>
			class Object2
			{
			public:
				unsigned __int64 GetSize() const { return size; }

				T& At(unsigned __int64 aIndex)
				{
					return pages[aIndex >> PageShift][aIndex & ((1 << PageShift) - 1)];
				}

				T& Back() { return At(GetSize() - 1); }

				unsigned __int64 size;
				unsigned __int64 pageCount;
				unsigned __int64 maxPages;
				T**              pages;
			};

			class LocalVM
			{
			public:
				CallFrame& GetCurrentCallFrame() { return callStack.Back(); }

				char                                         pad00[0x88];
				ValueArrayDH                                 scopeStack;
				char                                         padA8[0x48];
				Object2<CallFrame, 6> callStack;
			};

			// src: PC_PDB_2019 Scaleform::GFx::AS3::Traits
			class Traits
			{
				friend class Classes::UserDefined;

			public:
				LocalVM& GetVM() const { return *pVM; }

				char pad00[0x80];
				LocalVM*  pVM;

			private:
				// src: PC_PDB_2019 0x1420d61f0
				void StoreScopeStack(unsigned __int64 aBaseIndex, const ValueArrayDH& arScopeStack);
			};

			namespace ClassTraits
			{
				// src: PC_PDB_2019 Scaleform::GFx::AS3::ClassTraits::Traits
				class Traits
				{
				public:
					virtual void unk00();
					virtual void unk08();
					virtual void unk10();
					virtual void unk18();
					virtual void unk20();
					virtual void unk28();
					virtual void unk30();
					virtual void unk38();
					virtual CheckResult unk40(Object& arObject);
				};

				// src: PC_PDB_2019 Scaleform::GFx::AS3::ClassTraits::UserDefined
				class UserDefined : public Traits
				{
				};
			}

			class Object
			{
			public:
				AS3::Traits& GetTraits() const { return *traits; }

				void**       vtable;
				char         pad08[0x20];
				AS3::Traits* traits;
				char         pad30[0x20];
			};

			namespace Classes
			{
				// src: PC_PDB_2019 Scaleform::GFx::AS3::Classes::UDBase
				class UDBase : public Object
				{
				public:
					// src: PC_PDB_2019 0x1420647b0
					UDBase(ClassTraits::Traits& t);
				};

				// src: PC_PDB_2019 Scaleform::GFx::AS3::Classes::UserDefined
				class UserDefined : public UDBase
				{
				public:
					UserDefined(ClassTraits::UserDefined& t);
				};
			}
		}
	}
}

extern void* Scaleform_GFx_AS3_Classes_UserDefined_vftable;

// src: PC_PDB_2019 0x142167bf0
Scaleform::GFx::AS3::Classes::UserDefined::UserDefined(Scaleform::GFx::AS3::ClassTraits::UserDefined& t) : UDBase(t)
{
	vtable = &Scaleform_GFx_AS3_Classes_UserDefined_vftable;
	if (t.unk40(*this).result) {
		GetTraits().StoreScopeStack(
			GetTraits().GetVM().callStack.GetSize() == 0 ? 0 : GetTraits().GetVM().GetCurrentCallFrame().scopeStackBase,
			GetTraits().GetVM().scopeStack);
	}
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_UserDefined_ctor

// @f4 0x142167e00  Scaleform/gfx/as3/obj/as3_obj_function.cpp:654
extern uint8_t Scaleform_GFx_AS3_fl_FunctionCI[];
extern uint8_t Scaleform_GFx_AS3_fl_FunctionCICpp[];
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_VTableInd_vftable[];
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_VTableInd_f[];
extern void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(uint64_t, uint64_t, uint64_t);
extern void Scaleform_GFx_AS3_Traits_Add2VT_ClassInfo(uint64_t, uint64_t, uint64_t);

uint64_t * Scaleform_GFx_AS3_InstanceTraits_VTableInd_ctor(uint64_t *self,uint64_t vm)
{
  uint8_t **value1;
  int64_t value2;

  Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor((uint64_t)(self), (uint64_t)(vm), (uint64_t)(Scaleform_GFx_AS3_fl_FunctionCICpp));
  *(uint32_t *)(self + 0xf) = 9;
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_InstanceTraits_VTableInd_vftable);
  value1 = (uint8_t **)Scaleform_GFx_AS3_InstanceTraits_VTableInd_f;
  value2 = 3;
  do {
    Scaleform_GFx_AS3_Traits_Add2VT_ClassInfo((uint64_t)(self), (uint64_t)(Scaleform_GFx_AS3_fl_FunctionCI), (uint64_t)(value1));
    value1 = value1 + 6;
    value2 = value2 + -1;
  } while (value2 != 0);
  return self;
}

// @f4 0x142167f10  Scaleform/gfx/as3/obj/as3_obj_namespace.cpp:34
uint32_t * Scaleform_GFx_AS3_Value_ctor_Namespace(uint32_t *self,int64_t v)
{
  *self = 0xb;
  *(uint64_t *)(self + 2) = 0;
  *(int64_t *)(self + 4) = v;
  if (v != 0) {
    *(uint32_t *)(v + 0x20) = *(int *)(v + 0x20) + 1U & 0x8fbfffff;
  }
  return self;
}

// @f4 0x142167f40  Scaleform/gfx/as3/obj/as3_obj_function.cpp:877
uint32_t * Scaleform_GFx_AS3_Value_ctor_ThunkFunction(uint32_t *self,int64_t v)
{
  *self = 0xf;
  *(uint64_t *)(self + 2) = 0;
  *(int64_t *)(self + 4) = v;
  if (v != 0) {
    *(uint32_t *)(v + 0x20) = *(int *)(v + 0x20) + 1U & 0x8fbfffff;
  }
  return self;
}

// @f4 0x142167f70  Scaleform/gfx/as3/as3_value.h:355
namespace ns_Scaleform_GFx_AS3_Value_ctor_uint64 {
// src: PC_PDB_2019 0x142167f70 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct Scaleform_GFx_AS3_Value_Extra
{
    Scaleform_GFx_AS3_Value_Extra() : unk00(0) {}

    uint64_t unk00;   // 00
};

struct Scaleform_GFx_AS3_Value_VU
{
    Scaleform_GFx_AS3_Value_VU(uint32_t aunk00) : unk00(aunk00) {}

    uint32_t unk00;   // 00
    uint8_t pad04[0xc];
};

namespace Scaleform {
namespace GFx {
namespace AS3 {
class Value
{
public:
    Value(unsigned __int64);

    unsigned long Flags;   // 00
    Scaleform_GFx_AS3_Value_Extra Bonus;   // 08 Scaleform::GFx::AS3::Value::Extra
    Scaleform_GFx_AS3_Value_VU value;   // 10 Scaleform::GFx::AS3::Value::VU
};
}
}
}


Scaleform::GFx::AS3::Value::Value(unsigned __int64 v)
    : Flags((unsigned long)0x3), Bonus(), value((uint32_t)v)
{
}
}   // namespace ns_Scaleform_GFx_AS3_Value_ctor_uint64

// @f4 0x142167f90  Scaleform/gfx/as3/obj/as3_obj_array.h:349
struct ValuePtrCollector;

struct ValuePtrCollector
{
    void* m0; // +0x0
    void* Pairs; // +0x8
};

extern unsigned char Scaleform_GFx_AS3_Impl_ValuePtrCollector_vftable[];

ValuePtrCollector* Scaleform_GFx_AS3_Impl_ValuePtrCollector_ctor(ValuePtrCollector* apArg1, void* apArg2)
{
    apArg1->Pairs = apArg2;
    apArg1->m0 = Scaleform_GFx_AS3_Impl_ValuePtrCollector_vftable;
    return apArg1;
}

// @f4 0x142167fb0  Scaleform/gfx/as3/obj/as3_obj_verifyerror.cpp:37
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_VerifyError_ctor {
struct VerifyError;

struct VerifyError
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_VerifyError_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_VerifyError_ctor(VerifyError* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_VerifyError_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_VerifyError_ctor

// @f4 0x142167fe0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:5130
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_XML_ctor {
struct XML;

struct XML
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_XML_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_XML_ctor(XML* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_XML_vftable;
    apArg1->m78 = 0xd;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_XML_ctor

// @f4 0x142168010  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4805
namespace ns_Scaleform_GFx_AS3_Classes_fl_XML_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int m50; // +0x50
    int m54; // +0x54
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_XML_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_XML_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_XML_vftable;
    apArg1->m50 = 0x1010101;
    apArg1->m54 = 2;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_XML_ctor

// @f4 0x142168040  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4713
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_ctor {
struct XML;

struct XML
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int m78; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_XML_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_XML_ctor(XML* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_XML_vftable;
    apArg1->m78 = 0xd;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_XML_ctor

// @f4 0x142168070  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3472
namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_ctor_AS3_Obj_All {
struct Traits
{
    uint8_t unk00[0x80];
    void* holder;
};

struct Holder
{
    uint8_t unk00[0x10];
    void* table;
};

struct Table
{
    uint8_t unk00[0x208];
    void* data;
};


struct XML
{
    void* vtable;
    uint8_t unk08[0x38];
    ASStringNode* data;
    void* unk48;
};

extern "C" char Scaleform_GFx_AS3_Instances_fl_XML_vftable;

extern "C" void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(XML* self);

XML* Scaleform_GFx_AS3_Instances_fl_XML_ctor_AS3_Obj_All(XML* self, Traits* t)
{
    Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(self);
    self->vtable = &Scaleform_GFx_AS3_Instances_fl_XML_vftable;

    Holder* holder = (Holder*)t->holder;
    Table* table = (Table*)holder->table;
    ASStringNode* data = (ASStringNode*)((char*)table->data + 0x40);

    self->data = data;
    ++data->RefCount;
    self->unk48 = 0;
    return self;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XML_ctor_AS3_Obj_All

// @f4 0x1421680d0  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:4147
extern uint8_t Scaleform_GFx_AS3_Instances_fl_XML_vftable[];
extern void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_XML_ctor_ASString(uint64_t *self,uint64_t t,int64_t *n,int64_t p)
{
  int *value1;
  int64_t value2;

  Scaleform_GFx_AS3_Instance_ctor_InstanceTraits();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_XML_vftable);
  value2 = *n;
  self[8] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  self[9] = p;
  if (p != 0) {
    *(uint32_t *)(p + 0x20) = *(int *)(p + 0x20) + 1U & 0x8fbfffff;
  }
  return self;
}

// @f4 0x142168130  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2930
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_ctor {
extern uint64_t Scaleform_GFx_AS3_Instances_fl_XML_vftable;
extern uint64_t Scaleform_GFx_AS3_Instances_fl_XMLAttr_vftable;

struct XML
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t refCount18;
    uint32_t unk1c;
    uint32_t flags20;
    uint64_t unk28;
};

struct Namespace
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
};

struct Holder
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
    void* callback80;
};

struct XMLAttr
{
    void* vtable;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    Holder* holder;
    uint64_t unk30;
    uint64_t unk38;
    XML* field40;
    XML* field48;
    XML* field50;
    XML* field58;
};

void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void*, void*, void*, void*);
XML** Scaleform_GFx_AS3_VM_MakeNamespace(void*, XML**, int, uint64_t*, uint64_t*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(XML*);

XMLAttr* Scaleform_GFx_AS3_Instances_fl_XMLAttr_ctor(XMLAttr* object, void* t, Namespace* ns, XML** n, XML** v, XML* p)
{
    Namespace* src = ns;
    XML** ref4 = n;

    Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(object, t, src, ref4);

    XML* sixth = p;
    object->vtable = &Scaleform_GFx_AS3_Instances_fl_XML_vftable;
    XML* held = *ref4;
    object->field40 = held;
    ++held->refCount18;
    object->field48 = sixth;
    if (sixth != 0)
        sixth->flags20 = (sixth->flags20 + 1) & 0x8fbfffff;

    (&object->vtable)[0] = &Scaleform_GFx_AS3_Instances_fl_XMLAttr_vftable;

    XML** ref5 = v;
    object->field50 = 0;
    XML* other = *ref5;
    object->field58 = other;
    ++other->refCount18;

    Holder* holder = object->holder;
    void* callback = holder->callback80;
    uint64_t* lastArg = &src->unk48;
    XML** result = Scaleform_GFx_AS3_VM_MakeNamespace(callback, &p, 0, &src->unk38, lastArg);
    XML* previous = object->field50;
    XML* next = *result;
    if (next != previous)
    {
        if (previous != 0)
        {
            if (((uintptr_t)previous & 1) != 0)
                object->field50 = (XML*)((char*)previous - 1);
            else if ((previous->flags20 & 0x3fffff) != 0)
            {
                --previous->flags20;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(previous);
            }
        }
        object->field50 = next;
    }
    return object;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLAttr_ctor

// @f4 0x142168210  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3101
extern uint8_t Scaleform_GFx_AS3_Instances_fl_XML_vftable[];
extern uint8_t Scaleform_GFx_AS3_Instances_fl_XMLComment_vftable[];
extern void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_XMLComment_ctor(uint64_t *self,uint64_t t,int64_t *n,int64_t p)
{
  int *value1;
  int64_t value2;

  Scaleform_GFx_AS3_Instance_ctor_InstanceTraits();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_XML_vftable);
  value2 = *n;
  self[8] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  self[9] = p;
  if (p != 0) {
    *(uint32_t *)(p + 0x20) = *(int *)(p + 0x20) + 1U & 0x8fbfffff;
  }
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_XMLComment_vftable);
  return self;
}

// @f4 0x142168280  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:910
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_ctor {
extern "C" void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void* self, void* t, void* ns, const void* n);
extern "C" void* Scaleform_GFx_AS3_VM_MakeNamespace(void* self, void* ret, int kind, const void* uri, const void* prefix);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* self);
extern "C" void* Scaleform_GFx_AS3_Instances_fl_XML_vftable;
extern "C" void* Scaleform_GFx_AS3_Instances_fl_XMLElement_vftable;

namespace Scaleform {
namespace GFx {

struct ASString {
    void* p;
};

namespace AS3 {
namespace InstanceTraits {
struct Traits {};
}

namespace Instances {
namespace fl {

struct Namespace {
    void* vptr;
    char gap08[0x30];
    ASString Uri;
    void* pFactory;
    void* Prefix;
};

struct XML {
    void* vptr;
    char gap08[0x38];
    void* Text;
    void* Parent;
};

struct Array3 {
    void* p0;
    void* p1;
    void* p2;
};

struct XMLElement : XML {
    void* Ns;
    Array3 Namespaces;
    Array3 Attrs;
    Array3 Children;

    XMLElement(InstanceTraits::Traits& t, Namespace& ns, ASString const& n, XML* p);
};

// src: PC_PDB_2019 0x142168280
XMLElement::XMLElement(InstanceTraits::Traits& t, Namespace& ns, ASString const& n, XML* p)
{
    Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(this, &t, &ns, &n);

    void* parentPtr = p;
    vptr = &Scaleform_GFx_AS3_Instances_fl_XML_vftable;
    void* namePtr = n.p;
    Text = namePtr;
    ++*(uint32_t*)((char*)namePtr + 0x18);
    Parent = parentPtr;
    if (parentPtr) {
        uint32_t count = *(uint32_t*)((char*)parentPtr + 0x20);
        ++count;
        count &= 0x8fbfffff;
        *(uint32_t*)((char*)parentPtr + 0x20) = count;
    }

    const void* uri = &ns.Uri;
    void* retbuf = (void*)&p;
    int kind = 0;
    vptr = &Scaleform_GFx_AS3_Instances_fl_XMLElement_vftable;
    Ns = 0;
    Namespaces.p0 = 0;
    Namespaces.p1 = 0;
    Namespaces.p2 = 0;
    Attrs.p0 = 0;
    Attrs.p1 = 0;
    Attrs.p2 = 0;
    Children.p0 = 0;
    Children.p1 = 0;
    Children.p2 = 0;

    void* holder = *(void**)((char*)this + 0x28);
    void* vm = *(void**)((char*)holder + 0x80);
    void* retptr = Scaleform_GFx_AS3_VM_MakeNamespace(vm, retbuf, kind, uri, &ns.Prefix);

    void* old = Ns;
    void* fresh = *(void**)retptr;
    if (fresh != old) {
        if (old) {
            if ((uintptr_t)old & 1) {
                Ns = (void*)((char*)old - 1);
            } else {
                uint32_t count = *(uint32_t*)((char*)old + 0x20);
                if (count & 0x3fffff) {
                    --count;
                    *(uint32_t*)((char*)old + 0x20) = count;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
                }
            }
        }
        Ns = fresh;
    }
}

} // namespace fl
} // namespace Instances
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLElement_ctor

// @f4 0x142168380  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:2011
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_XMLList_ctor {
struct XMLList;

struct XMLList
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_XMLList_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_XMLList_ctor(XMLList* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_XMLList_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_XMLList;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_XMLList_ctor

// @f4 0x1421683b0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1946
namespace ns_Scaleform_GFx_AS3_Classes_fl_XMLList_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_XMLList_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_XMLList_ctor(Object* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_XMLList_vftable;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_XMLList_ctor

// @f4 0x1421683e0  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:1892
extern uint8_t Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_vftable[];
extern void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void);

uint64_t * Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_ctor(uint64_t *self)
{
  Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor();
  self[0xe] = self[0xe] | 1;
  *(uint32_t *)(self + 0xf) = 0xe;
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_InstanceTraits_fl_XMLList_vftable);
  return self;
}

// @f4 0x142168410  Scaleform/gfx/as3/obj/as3_obj_xmllist.cpp:123
namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_ctor {
struct XMLList;

struct XMLList
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* TargetObject; // +0x40
    void* TargetProperty; // +0x48
    void* TargetNamespace; // +0x50
    void* List_Data_Data; // +0x58
    void* List_Data_Size; // +0x60
    void* List_Data_Policy; // +0x68
};

extern unsigned char Scaleform_GFx_AS3_Instances_fl_XMLList_vftable[];
void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void*);

void* Scaleform_GFx_AS3_Instances_fl_XMLList_ctor(XMLList* apArg1)
{
    Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Instances_fl_XMLList_vftable;
    apArg1->TargetObject = 0;
    apArg1->TargetProperty = 0;
    apArg1->TargetNamespace = 0;
    apArg1->List_Data_Data = 0;
    apArg1->List_Data_Size = 0;
    apArg1->List_Data_Policy = 0;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_XMLList_ctor

// @f4 0x142168450  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:124
namespace ns_Scaleform_GFx_AS3_XMLParser_ctor {
struct XMLParser;
struct XML;
struct VM;
struct StringManager;
struct ASStringManager;
struct Object6;
struct Object7;

struct XMLParser
{
    unsigned char NsSep;
    uint8_t pad1[0x3];
    int NodeKind;
    void* ITr;
    void* Parser;
    void* pCurrElem;
    void* RootElements_Data_Data;
    void* RootElements_Data_Size;
    void* RootElements_Data_Policy;
    void* RootElements_Data_pHeap;
    void* Text;
    void* KindStack_Data_Data;
    void* KindStack_Data_Size;
    void* KindStack_Data_Policy;
    void* KindStack_Data_pHeap;
};

struct XML
{
    uint8_t pad0[0x80];
    VM* m80;
};

struct VM
{
    uint8_t pad0[0x10];
    StringManager* m10;
    uint8_t pad18[0x18];
    void* m30;
};

struct StringManager
{
    uint8_t pad0[0x208];
    ASStringManager* pStringManager;
};

struct ASStringManager
{
    uint8_t pad0[0x40];
    unsigned char m40;
};

struct Object6
{
    uint8_t pad0[0x18];
    int m18;
};

struct Object7
{
    uint8_t pad0[0x50];
    unsigned char m50;
    unsigned char m51;
};

extern char Scaleform_GFx_AS3_XMLParser_DeclExpatCallback[];
extern char Scaleform_GFx_AS3_XMLParser_DefaultExpatCallback[];
extern char Scaleform_GFx_AS3_XMLParser_EndDoctypeDeclExpatCallback[];

void Scaleform_GFx_AS3_XMLParser_CharacterDataExpatCallback(void*, const char*);
void Scaleform_GFx_AS3_XMLParser_CommentExpatCallback(void*, const char*);
void Scaleform_GFx_AS3_XMLParser_EndElementExpatCallback(void*, const char*);
void Scaleform_GFx_AS3_XMLParser_ProcessingInstructionExpatCallback(void*, const char*, const char*);
void Scaleform_GFx_AS3_XMLParser_StartDoctypeDeclExpatCallback(void*, const char*, const char*, const char*, int);
void Scaleform_GFx_AS3_XMLParser_StartElementExpatCallback(void*, const char*, const char**);
Object7* Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(void*);
void* XML_SetUserData(void*, void*);
void* XML_SetElementHandler(void*, void*, void*);
void* XML_SetCharacterDataHandler(void*, void*);
void* XML_SetProcessingInstructionHandler(void*, void*);
void* XML_SetCommentHandler(void*, void*);
void* XML_SetDefaultHandler(void*, void*);
void* XML_SetDoctypeDeclHandler(void*, void*, void*);
void* XML_SetXmlDeclHandler(void*, void*);
void* XML_ParserCreate(int, void*);

XMLParser* Scaleform_GFx_AS3_XMLParser_ctor(XMLParser* apArg1, XML* itr)
{
    apArg1->NsSep = 0x3a;
    apArg1->ITr = itr;
    apArg1->NodeKind = 0;
    void* result = XML_ParserCreate(0, itr);
    void* self = apArg1;
    apArg1->Parser = result;
    (&apArg1->pCurrElem)[0] = 0;
    void* value3 = itr->m80->m30;
    apArg1->RootElements_Data_Data = 0;
    apArg1->RootElements_Data_Size = 0;
    apArg1->RootElements_Data_Policy = 0;
    (&apArg1->RootElements_Data_pHeap)[0] = value3;
    ASStringManager* ref = (ASStringManager*)(&itr->m80->m10->pStringManager->m40);
    apArg1->Text = ref;
    ++((Object6*)ref)->m18;
    void* value4 = itr->m80->m30;
    apArg1->KindStack_Data_Data = 0;
    apArg1->KindStack_Data_Size = 0;
    apArg1->KindStack_Data_Policy = 0;
    (&apArg1->KindStack_Data_pHeap)[0] = value4;
    XML_SetUserData(apArg1->Parser, self);
    XML_SetElementHandler(apArg1->Parser, Scaleform_GFx_AS3_XMLParser_StartElementExpatCallback, Scaleform_GFx_AS3_XMLParser_EndElementExpatCallback);
    XML_SetCharacterDataHandler(apArg1->Parser, Scaleform_GFx_AS3_XMLParser_CharacterDataExpatCallback);
    XML_SetXmlDeclHandler(apArg1->Parser, Scaleform_GFx_AS3_XMLParser_DeclExpatCallback);
    XML_SetDoctypeDeclHandler(apArg1->Parser, Scaleform_GFx_AS3_XMLParser_StartDoctypeDeclExpatCallback, Scaleform_GFx_AS3_XMLParser_EndDoctypeDeclExpatCallback);
    XML_SetDefaultHandler(apArg1->Parser, Scaleform_GFx_AS3_XMLParser_DefaultExpatCallback);
    Object7* result8 = Scaleform_GFx_AS3_Traits_GetConstructor_AS3_All(apArg1->ITr);
    if (result8->m50 == 0)
    {
        XML_SetCommentHandler(apArg1->Parser, Scaleform_GFx_AS3_XMLParser_CommentExpatCallback);
    }
    if (result8->m51 == 0)
    {
        XML_SetProcessingInstructionHandler(apArg1->Parser, Scaleform_GFx_AS3_XMLParser_ProcessingInstructionExpatCallback);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_XMLParser_ctor

// @f4 0x142168590  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:3043
extern uint8_t Scaleform_GFx_AS3_Instances_fl_XML_vftable[];
extern uint8_t Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_vftable[];
extern void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_ctor(uint64_t *self,uint64_t t,int64_t *n,int64_t *v, int64_t p)
{
  int *value1;
  int64_t value2;

  Scaleform_GFx_AS3_Instance_ctor_InstanceTraits();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_XML_vftable);
  value2 = *n;
  self[8] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  self[9] = p;
  if (p != 0) {
    *(uint32_t *)(p + 0x20) = *(int *)(p + 0x20) + 1U & 0x8fbfffff;
  }
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_XMLProcInstr_vftable);
  value2 = *v;
  self[10] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  return self;
}

// @f4 0x142168610  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:2880
extern uint8_t Scaleform_GFx_AS3_Instances_fl_XML_vftable[];
extern uint8_t Scaleform_GFx_AS3_Instances_fl_XMLText_vftable[];
extern void Scaleform_GFx_AS3_Instance_ctor_InstanceTraits(void);

uint64_t * Scaleform_GFx_AS3_Instances_fl_XMLText_ctor(uint64_t *self,uint64_t t,int64_t *txt,int64_t p)
{
  int *value1;
  int64_t value2;

  Scaleform_GFx_AS3_Instance_ctor_InstanceTraits();
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_XML_vftable);
  value2 = *txt;
  self[8] = value2;
  value1 = (int *)(value2 + 0x18);
  *value1 = *value1 + 1;
  self[9] = p;
  if (p != 0) {
    *(uint32_t *)(p + 0x20) = *(int *)(p + 0x20) + 1U & 0x8fbfffff;
  }
  *self = reinterpret_cast<uint64_t>(Scaleform_GFx_AS3_Instances_fl_XMLText_vftable);
  return self;
}

// @f4 0x142168680  Scaleform/gfx/as3/obj/as3_obj_int.cpp:324
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_int_ctor {
struct int_;

struct int_
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_int_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_int_ctor(int_* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_int_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_SInt;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_int_ctor

// @f4 0x1421686b0  Scaleform/gfx/as3/obj/as3_obj_int.cpp:277
namespace ns_Scaleform_GFx_AS3_Classes_fl_int_ctor {
struct int_;

struct int_
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    unsigned int MIN_VALUE; // +0x50
    int MAX_VALUE; // +0x54
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_int_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_int_ctor(int_* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_int_vftable;
    apArg1->MIN_VALUE = 0x80000000;
    apArg1->MAX_VALUE = 0x7fffffff;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_int_ctor

// @f4 0x1421686e0  Scaleform/gfx/as3/obj/as3_obj_int.cpp:57
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_int_ctor {
struct int_;

struct int_
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_int_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_int_ctor(int_* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_int_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_SInt;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_int_ctor

// @f4 0x142168710  Scaleform/gfx/as3/obj/as3_obj_uint.cpp:325
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_uint_ctor {
struct uint;

struct uint
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_ClassTraits_fl_uint_vftable[];
void Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(void*);

void* Scaleform_GFx_AS3_ClassTraits_fl_uint_ctor(uint* apArg1)
{
    Scaleform_GFx_AS3_ClassTraits_Traits_ctor_ClassInfo(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_ClassTraits_fl_uint_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_UInt;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_uint_ctor

// @f4 0x142168740  Scaleform/gfx/as3/obj/as3_obj_uint.cpp:277
namespace ns_Scaleform_GFx_AS3_Classes_fl_uint_ctor {
struct uint;

struct uint
{
    void* m0; // +0x0
    uint8_t pad8[0x48];
    int MIN_VALUE; // +0x50
    unsigned int MAX_VALUE; // +0x54
};

extern unsigned char Scaleform_GFx_AS3_Classes_fl_uint_vftable[];
void Scaleform_GFx_AS3_Class_ctor(void*);

void* Scaleform_GFx_AS3_Classes_fl_uint_ctor(uint* apArg1)
{
    Scaleform_GFx_AS3_Class_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_Classes_fl_uint_vftable;
    apArg1->MIN_VALUE = 0;
    apArg1->MAX_VALUE = 0xffffffff;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_Classes_fl_uint_ctor

// @f4 0x142168770  Scaleform/gfx/as3/obj/as3_obj_uint.cpp:57
namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_uint_ctor {
struct uint;

struct uint
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    int TraitsType; // +0x78
};

extern unsigned char Scaleform_GFx_AS3_InstanceTraits_fl_uint_vftable[];
void Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(void*);

void* Scaleform_GFx_AS3_InstanceTraits_fl_uint_ctor(uint* apArg1)
{
    Scaleform_GFx_AS3_InstanceTraits_CTraits_ctor(apArg1);
    apArg1->m0 = Scaleform_GFx_AS3_InstanceTraits_fl_uint_vftable;
    apArg1->TraitsType = Scaleform::GFx::AS3::Traits_UInt;
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_fl_uint_ctor

// @f4 0x142168a20  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_Triple {
struct Manager;
struct RefCountedItem;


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

struct ScrapEntry
{
    ASStringNode* item;
    uint64_t unk08;
    uint64_t unk10;
};

struct ScrapListOwner
{
    ScrapEntry* data;
    uint64_t count;
};
extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(RefCountedItem*);

extern Manager* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor_Triple(ScrapListOwner* owner)
{
    uint64_t remaining = owner->count;
    ScrapEntry* cursor = owner->data + remaining - 1;
    while (remaining != 0)
    {
        ASStringNode* item = cursor->item;
        if (--item->RefCount == 0)
            Scaleform_GFx_ASStringNode_ReleaseNode(reinterpret_cast<RefCountedItem*>(item));
        --cursor;
        --remaining;
    }
    (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->unk60(owner->data);
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_Triple

// @f4 0x142168a90  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorDH {
// src: PC_PDB_2019 0x142168a90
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
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Array
			{
			public:
				SPtr<RefCountBaseGC<328> >* m_pData;
				unsigned __int64 m_uiSize;

				~Array();
			};

			// src: PC_PDB_2019 0x142168a90
			Array::~Array()
			{
				SPtr<RefCountBaseGC<328> >* pData = m_pData;
				unsigned __int64 uiCount = m_uiSize;
				SPtr<RefCountBaseGC<328> >* p = &pData[uiCount - 1];
				if (uiCount != 0)
				{
					do
					{
						p->~SPtr<RefCountBaseGC<328> >();
						--p;
					} while (--uiCount != 0);
				}

				MemoryHeap& mgr = *Scaleform_Memory_pGlobalHeap;
				mgr.Free(m_pData);
			}
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_GFx_AS3_SPtr_Instances_fl_Namespace_AllocatorDH

// @f4 0x142168b10  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_SPtr_ClassTraits_Traits {
// src: PC_PDB_2019 0x142168b10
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
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Array
			{
			public:
				SPtr<RefCountBaseGC<328> >* m_pData;
				unsigned __int64 m_uiSize;

				~Array();
			};

			// src: PC_PDB_2019 0x142168b10
			Array::~Array()
			{
				SPtr<RefCountBaseGC<328> >* pData = m_pData;
				unsigned __int64 uiCount = m_uiSize;
				SPtr<RefCountBaseGC<328> >* p = &pData[uiCount - 1];
				if (uiCount != 0)
				{
					do
					{
						p->~SPtr<RefCountBaseGC<328> >();
						--p;
					} while (--uiCount != 0);
				}

				MemoryHeap& mgr = *Scaleform_Memory_pGlobalHeap;
				mgr.Free(m_pData);
			}
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_SPtr_ClassTraits_Traits

// @f4 0x142168b90  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_GFx_AS3_SPtr_Instances_fl_XML_AllocatorDH {
// src: PC_PDB_2019 0x142168b90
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
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Array
			{
			public:
				SPtr<RefCountBaseGC<328> >* m_pData;
				unsigned __int64 m_uiSize;

				~Array();
			};

			// src: PC_PDB_2019 0x142168b90
			Array::~Array()
			{
				SPtr<RefCountBaseGC<328> >* pData = m_pData;
				unsigned __int64 uiCount = m_uiSize;
				SPtr<RefCountBaseGC<328> >* p = &pData[uiCount - 1];
				if (uiCount != 0)
				{
					do
					{
						p->~SPtr<RefCountBaseGC<328> >();
						--p;
					} while (--uiCount != 0);
				}

				MemoryHeap& mgr = *Scaleform_Memory_pGlobalHeap;
				mgr.Free(m_pData);
			}
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_GFx_AS3_SPtr_Instances_fl_XML_AllocatorDH

// @f4 0x142168c10  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_GFx_AS3_SPtr_Instances_fl_XML_AllocatorLH {
// src: PC_PDB_2019 0x142168c10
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
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Free(void* p);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Array
			{
			public:
				SPtr<RefCountBaseGC<328> >* m_pData;
				unsigned __int64 m_uiSize;

				~Array();
			};

			// src: PC_PDB_2019 0x142168c10
			Array::~Array()
			{
				SPtr<RefCountBaseGC<328> >* pData = m_pData;
				unsigned __int64 uiCount = m_uiSize;
				SPtr<RefCountBaseGC<328> >* p = &pData[uiCount - 1];
				if (uiCount != 0)
				{
					do
					{
						p->~SPtr<RefCountBaseGC<328> >();
						--p;
					} while (--uiCount != 0);
				}

				MemoryHeap& mgr = *Scaleform_Memory_pGlobalHeap;
				mgr.Free(m_pData);
			}
		}
	}
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_GFx_AS3_SPtr_Instances_fl_XML_AllocatorLH

// @f4 0x142168c90  Scaleform/kernel/sf_array.h:94
namespace ns_Scaleform_ArrayDataBase_dtor_XMLAttr {
// src: PC_PDB_2019 0x142168c90
//
// Scaleform::ArrayDataBase::~ArrayDataBase drops a block of ActionScript
// references: it releases the elements from the last one back to the first and
// then hands the block back to the process-wide heap.

typedef unsigned __int64 UPInt;

namespace Scaleform
{
    // The interface of the process-wide heap the engine's containers hand their
    // blocks back to. Its twelfth entry is Free.
    struct HeapInterface
    {
        void* (*Entries[12])(void);
        void  (*Free)(void* self, void* p);   // +0x60
    };

    class Heap
    {
    public:
        HeapInterface* pVtbl;   // +0x00

        void Free(void* p)
        {
            pVtbl->Free(this, p);
        }
    };

    extern Heap* Scaleform_Memory_pGlobalHeap;

    inline void MemFree(void* p)
    {
        Scaleform_Memory_pGlobalHeap->Free(p);
    }

    // How an array grows: the block size it last reserved.
    struct ArrayDefaultPolicy
    {
        UPInt Capacity;   // +0x00
    };

    // The allocator an ActionScript array uses: the memory context the elements
    // of the container are handed out of.
    template <class T, int SID = 2>
    struct AllocatorLH
    {
    };

    // A dynamic array: its block, its element count and its growth policy.
    template <class T, class Allocator, class P = ArrayDefaultPolicy>
    class ArrayDataBase
    {
    public:
        T*    Data;    // +0x00
        UPInt Size;    // +0x08
        P     Policy;  // +0x10

        ~ArrayDataBase()
        {
            UPInt count = Size;
            T*    p     = Data;
            p += count - 1;
            while (count)
            {
                p->~T();
                --p;
                --count;
            }
            MemFree(Data);
        }
    };
}

namespace Scaleform { namespace GFx { namespace AS3 {

    template <unsigned Stat>
    class RefCountBaseGC
    {
    public:
        const void* vfptr;    // +0x00
        void*       unk08;    // +0x08
        void*       unk10;    // +0x10
        void*       unk18;    // +0x18
        unsigned    RefCount; // +0x20
        unsigned    unk24;    // +0x24

    private:
        void ReleaseInternal() const;
        template <class T> friend class SPtr;
    };

    namespace Instances { namespace fl
    {
        class XMLAttr : public RefCountBaseGC<328>
        {
        };
    }}

    // A counted reference to a garbage-collected object. A tagged pointer (low
    // bit set) names a static object and is only untagged; other objects lose a
    // reference and release themselves when they held the last one.
    template <class T>
    class SPtr
    {
    public:
        T* pObject;   // +0x00

        ~SPtr()
        {
            T* p = pObject;
            if (p)
            {
                if ((uintptr_t)p & 1)
                    pObject = (T*)((uintptr_t)p - 1);
                else if (p->RefCount & 0x3fffff)
                {
                    p->RefCount = p->RefCount - 1;
                    p->ReleaseInternal();
                }
            }
        }
    };

}}}

namespace Scaleform
{
    template class ArrayDataBase<GFx::AS3::SPtr<GFx::AS3::Instances::fl::XMLAttr>,
                                 AllocatorLH<GFx::AS3::SPtr<GFx::AS3::Instances::fl::XMLAttr>, 2>,
                                 ArrayDefaultPolicy>;
}
}   // namespace ns_Scaleform_ArrayDataBase_dtor_XMLAttr

// @f4 0x142168e30
namespace ns_Scaleform_GFx_AS3_Instances_fl_ConstStringHash_dtor {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

struct ConstStringKey
{
    unsigned char m_pad[8];
};

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
namespace Instances
{
namespace fl
{
typedef const ClassInfo* ClassInfoPtr;
typedef HashNode<ConstStringKey, ClassInfoPtr, int> ConstStringNode;
typedef HashsetCachedEntry<ConstStringNode, ConstStringNode::NodeHashF> ConstStringEntry;

template <class T>
class ConstStringHash
{
public:
    ~ConstStringHash();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        ConstStringEntry* Entries() { return reinterpret_cast<ConstStringEntry*>(this + 1); }
    };

    TableType* pTable;
};

// src: PC_PDB_2019 0x142168e30
template <>
ConstStringHash<ClassInfoPtr>::~ConstStringHash()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ClassInfoPtr, 2>::Free(pTable);
        pTable = 0;
    }
}
}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ConstStringHash_dtor

// @f4 0x142168ed0
namespace ns_Scaleform_GFx_AS3_DefArgs2_dtor_Value {
struct Value
{
    uint32_t flags;
    uint8_t unk04[28];
};

struct Holder
{
    Value first;
    Value second;
};
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(uint32_t*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(uint32_t*);

static inline void processNode(Value* node)
{
    uint32_t flags = node->flags;
    if ((int32_t)(flags & 0x1F) > 9)
    {
        if ((uint8_t)(flags >> 9) & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((uint32_t*)node);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((uint32_t*)node);
    }
}

void Scaleform_GFx_AS3_DefArgs2_dtor_AS3_Obj_All(Holder* holder)
{
    processNode(&holder->second);
    processNode(&holder->first);
}
}   // namespace ns_Scaleform_GFx_AS3_DefArgs2_dtor_Value

// @f4 0x142168f60  Scaleform/kernel/sf_hash.h:1284
namespace ns_Scaleform_Hash_dtor_ConstStringKey {
// src: PC_PDB_2019 0x142168f60
// Scaleform Hash<ConstStringKey, const ClassInfo*>::~Hash: marks every used entry empty, frees the table through the
// global heap and leaves the hash without a table.

namespace Scaleform
{
class String
{
public:
    static unsigned __int64 BernsteinHashFunction(const void* pdataIn, unsigned __int64 size,
                                                  unsigned __int64 seed = 5381);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;

namespace Instances
{
namespace fl
{
struct ConstStringKey
{
    const char* pStr;
};

class ConstStringHashFn
{
public:
    unsigned __int64 operator()(const ConstStringKey& key) const
    {
        return String::BernsteinHashFunction(key.pStr, strlen(key.pStr));
    }
};
}
}
}
}

// TYPES}

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorGH
{
    static void Free(void* p)
    {
        if (p)
            Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;

        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) {}
        NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}

        unsigned __int64 GetHash() const { return HashF()(*pFirst); }
        operator const C&() const { return *pFirst; }
    };

    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    ~HashSetBase() { Clear(); }

    void Clear()
    {
        if (pTable)
        {
            unsigned __int64 i, n = pTable->SizeMask;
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

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key)
    {
        const unsigned __int64 hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template <class CRef>
    void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};

template <class C, class U, class HashF, class Allocator, class HashNode, class Entry, class Container>
class Hash
{
public:
    ~Hash();

    Container mHash;
};

// TYPEDEFS{
typedef GFx::AS3::Instances::fl::ConstStringKey AddKey;
typedef const GFx::AS3::ClassInfo* AddValue;
typedef GFx::AS3::Instances::fl::ConstStringHashFn AddHashF;
typedef AllocatorGH<AddKey, 328> AddAllocator;
// }TYPEDEFS
typedef HashNode<AddKey, AddValue, AddHashF> AddNode;
typedef HashsetCachedNodeEntry<AddNode, AddNode::NodeHashF> AddEntry;
typedef HashSet<AddNode, AddNode::NodeHashF, AddNode::NodeAltHashF, AddAllocator, AddEntry> AddSet;

template <>
Hash<AddKey, AddValue, AddHashF, AddAllocator, AddNode, AddEntry, AddSet>::~Hash()
{
}
}
}   // namespace ns_Scaleform_Hash_dtor_ConstStringKey

// @f4 0x142169010  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_Namespace {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSet_dtor_Namespace(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSet_dtor_Namespace

// @f4 0x142169070  Scaleform/kernel/sf_hash.h:919
namespace ns_Scaleform_HashSet_dtor_ConstStringKey {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
namespace Instances
{
namespace fl
{
struct ConstStringKey
{
    unsigned char m_pad[8];
};
class ConstStringHashFn;
}
}
}
}

template <class Key>
class FixedSizeHash;

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSet
{
public:
    ~HashSet();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::Instances::fl::ConstStringKey ConstStringKey;
typedef const GFx::AS3::ClassInfo* ClassInfoPtr;
typedef HashNode<ConstStringKey, ClassInfoPtr, GFx::AS3::Instances::fl::ConstStringHashFn> ConstStringNode;
typedef HashsetCachedNodeEntry<ConstStringNode, ConstStringNode::NodeHashF> ConstStringEntry;

// src: PC_PDB_2019 0x142169070
template <>
HashSet<ConstStringNode, ConstStringNode::NodeHashF, ConstStringNode::NodeAltHashF,
         AllocatorGH<ConstStringKey, 328>, ConstStringEntry>::~HashSet()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ConstStringKey, 328>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSet_dtor_ConstStringKey

// @f4 0x1421690e0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_NamespaceInstanceFactory {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetBase_dtor_NamespaceInstanceFactory(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetBase_dtor_NamespaceInstanceFactory

// @f4 0x142169140  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_ConstStringKey {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void HeapOperation08();
    virtual void HeapOperation10();
    virtual void HeapOperation18();
    virtual void HeapOperation20();
    virtual void HeapOperation28();
    virtual void HeapOperation30();
    virtual void HeapOperation38();
    virtual void HeapOperation40();
    virtual void HeapOperation48();
    virtual void HeapOperation50();
    virtual void HeapOperation58();
    virtual void Free(void* address);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

template <class T, int Stat>
struct AllocatorGH
{
    static void Free(void* address)
    {
        if (address)
            Scaleform_Memory_pGlobalHeap->Free(address);
    }
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
namespace Instances
{
namespace fl
{
struct ConstStringKey
{
    unsigned char m_pad[8];
};
class ConstStringHashFn;
}
}
}
}

template <class Key>
class FixedSizeHash;

template <class Key, class Value, class Hash>
struct HashNode
{
    struct NodeHashF;
    struct NodeAltHashF;

    Key First;
    Value Second;
};

template <class Node, class Hash>
class HashsetCachedNodeEntry
{
public:
    enum { Empty = -2 };

    void Clear()
    {
        if (NextInChain != Empty)
        {
            Value.~Node();
            NextInChain = Empty;
        }
    }

private:
    intptr_t NextInChain;
    size_t HashValue;
    Node Value;
};

template <class Node, class Hash, class AltHash, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();

private:
    struct TableType
    {
        size_t EntryCount;
        size_t SizeMask;

        Entry* Entries() { return reinterpret_cast<Entry*>(this + 1); }
    };

    TableType* pTable;
};

typedef GFx::AS3::Instances::fl::ConstStringKey ConstStringKey;
typedef const GFx::AS3::ClassInfo* ClassInfoPtr;
typedef HashNode<ConstStringKey, ClassInfoPtr, GFx::AS3::Instances::fl::ConstStringHashFn> ConstStringNode;
typedef HashsetCachedNodeEntry<ConstStringNode, ConstStringNode::NodeHashF> ConstStringEntry;

// src: PC_PDB_2019 0x142169140
template <>
HashSetBase<ConstStringNode, ConstStringNode::NodeHashF, ConstStringNode::NodeAltHashF,
             AllocatorGH<ConstStringKey, 328>, ConstStringEntry>::~HashSetBase()
{
    if (pTable)
    {
        const size_t sizeMask = pTable->SizeMask;
        for (size_t index = 0; index <= sizeMask; ++index)
            pTable->Entries()[index].Clear();
        AllocatorGH<ConstStringKey, 328>::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_dtor_ConstStringKey

// @f4 0x1421691a0  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_uint64 {
// src: PC_PDB_2019 0x1421691a0
// Scaleform HashSetBase<HashNode<UInt64, AS3::Value>>::~HashSetBase: releases the values of all used entries, marks
// them empty, frees the table through the global heap and leaves the set without a table.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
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

    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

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
    void* Bonus;
    void* V1;
    void* V2;
};
}
}

template <class C>
class FixedSizeHash
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };

    struct NodeAltHashF
    {
    };

    C First;
    U Second;
};

class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

template <class T, int SID>
struct AllocatorDH
{
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    bool IsEmpty() const { return NextInChain == -2; }
    void Clear()
    {
        Value.~C();
        NextInChain = -2;
    }

    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    ~HashSetBase();

private:
    Entry& E(unsigned __int64 index) { return reinterpret_cast<Entry*>(pTable + 1)[index]; }

    TableType* pTable;
};

typedef HashNode<unsigned __int64, GFx::AS3::Value, FixedSizeHash<unsigned __int64> > SetC;
typedef SetC::NodeHashF SetHashF;
typedef SetC::NodeAltHashF SetAltHashF;
typedef AllocatorDH<SetC, 2> SetAllocator;
typedef HashsetCachedNodeEntry<SetC, SetHashF> SetEntry;

template <>
HashSetBase<SetC, SetHashF, SetAltHashF, SetAllocator, SetEntry>::~HashSetBase()
{
    if (pTable)
    {
        unsigned __int64 i, n = pTable->SizeMask;
        for (i = 0; i <= n; i++)
        {
            SetEntry* e = &E(i);
            if (!e->IsEmpty())
                e->Clear();
        }
        SetAllocator::Free(pTable);
        pTable = 0;
    }
}
}
}   // namespace ns_Scaleform_HashSetBase_dtor_uint64

// @f4 0x142169240  Scaleform/kernel/sf_hash.h:202
namespace ns_Scaleform_HashSetBase_dtor_Value_HashFunctor_AllocatorGH {
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct GlobalHeap
{
    static MemoryHeap& get() { return *Scaleform_Memory_pGlobalHeap; }
    static void Free(void* p) { if (p) get().Free(p); }
};

namespace Scaleform {

template <class T, int SID> struct AllocatorGH {};
template <class T, class H> class HashsetCachedEntry {};

namespace GFx { namespace AS3 {

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            ReleaseInternal();
    }
    void ReleaseInternal() throw();

    struct HashFunctor {};

    unsigned long Flags;
    void* Bonus;
    void* object;
    void* extra;
private:
    void ReleaseWeakRef() throw();
};

} }

struct SetEntry
{
    int64_t nextInChain;            // 0x00
    int64_t hashValue;              // 0x08
    GFx::AS3::Value value;          // 0x10
};

struct SetTable
{
    uint64_t entryCount;            // 0x00
    uint64_t sizeMask;              // 0x08
    SetEntry entries[1];            // 0x10
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    ~HashSetBase();

    SetTable* pTable;
};

// src: PC_PDB_2019 0x142169240
template <>
HashSetBase<GFx::AS3::Value, GFx::AS3::Value::HashFunctor, GFx::AS3::Value::HashFunctor,
            AllocatorGH<GFx::AS3::Value, 2>, HashsetCachedEntry<GFx::AS3::Value, GFx::AS3::Value::HashFunctor> >::~HashSetBase()
{
    if (pTable)
    {
        uint64_t mask = pTable->sizeMask;
        for (uint64_t i = 0; i <= mask; ++i)
        {
            SetEntry& entry = pTable->entries[i];
            if (entry.nextInChain != -2)
            {
                entry.value.~Value();
                entry.nextInChain = -2;
            }
        }
        GlobalHeap::Free(pTable);
        pTable = 0;
    }
}

}
}   // namespace ns_Scaleform_HashSetBase_dtor_Value_HashFunctor_AllocatorGH

// @f4 0x142169300  Scaleform/kernel/sf_hash.h:1082
namespace ns_Scaleform_HashSetUncachedLH_dtor_AS3 {
struct Element
{
    int64_t unknown000;
    uint8_t CreateArena[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct MemoryHeap
{
    virtual void unknown000() = 0;
    virtual void CreateArena() = 0;
    virtual void DestroyArena() = 0;
    virtual void ArenaIsEmpty() = 0;
    virtual void CreateHeap() = 0;
    virtual void SetLimitHandler() = 0;
    virtual void SetLimit() = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void Realloc() = 0;
    virtual void Free(Buffer* buffer) = 0;
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_HashSetUncachedLH_dtor_AS3(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        Scaleform_Memory_pGlobalHeap->Free(buffer);
        object->buffer = NULL;
    }
}
}   // namespace ns_Scaleform_HashSetUncachedLH_dtor_AS3

// @f4 0x142169640  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_unsigned_long_dtor {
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
    VStruct(uint32_t v) { _1.VUInt = v; }
    V1U _1;
    V2U _2;
};

struct Value
{
    enum KindType { kUInt = 3 };
    void SetKind(KindType k) { Flags = (Flags & ~0x1cu) | k; }
    void AssignUnsafe(uint32_t v)
    {
        SetKind(kUInt);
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
    ~UnboxArgV0() throw();

    VM& Vm;
    Value& Result;
    T r;
};

// src: PC_PDB_2019 0x142169640
template <>
UnboxArgV0<unsigned long>::~UnboxArgV0() throw()
{
    if (!Vm.HandleException)
    {
        Value& result = Result;
        result.AssignUnsafe(r);
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_unsigned_long_dtor

// @f4 0x142169680  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_double_dtor {
// src: PC_PDB_2019 0x142169680
// Scaleform AS3 UnboxArgV0<double>'s destructor: unless the VM is handling an exception, stores the returned number
// into the result value (kind set to number, the value union copied whole from a temporary).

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
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double VNumber;
        void* VPtr;
    };

    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.VNumber = v;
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
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <>
UnboxArgV0<double>::~UnboxArgV0()
{
    if (!vm.IsException())
        BoxArgV(result, r);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_double_dtor

// @f4 0x142169b20  Scaleform/gfx/as3/as3_marshalling.h:2156
namespace ns_Scaleform_GFx_AS3_UnboxArgV0_bool_dtor {
// src: PC_PDB_2019 0x142169b20
// Scaleform AS3 UnboxArgV0<bool>'s destructor: unless the VM is handling an exception, stores the returned bool into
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
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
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
    ~UnboxArgV0();

    VM& vm;
    Value& result;
    R r;
};

template <>
UnboxArgV0<bool>::~UnboxArgV0()
{
    if (!vm.IsException())
        BoxArgV(result, r);
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV0_bool_dtor

// @f4 0x142169bd0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_Scaleform_GFx_AS3_Value_dtor {
// src: PC_PDB_2019 0x142169bd0
// Scaleform AS3 UnboxArgV1<long, Scaleform::GFx::AS3::Value const&>'s destructor: unless the VM is handling an exception, stores the returned long into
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

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    ~UnboxArgV1();

    A0 a0;
};

template <>
UnboxArgV1<long, Scaleform::GFx::AS3::Value const&>::~UnboxArgV1()
{
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_long_Scaleform_GFx_AS3_Value_dtor

// @f4 0x142169c60
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_double_Scaleform_GFx_AS3_Value_dtor {
namespace Scaleform { namespace GFx { namespace AS3 {

struct VMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ValueData data;

    void SetNumber(double value)
    {
        ValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

template<class T>
class UnboxArgV0_169c60
{
public:
    VMState* vm;
    Value* result;
};

template<class T0, class T1>
class UnboxArgV1_169c60 : public UnboxArgV0_169c60<T0>
{
public:
    T1 a0;
    ~UnboxArgV1_169c60();
};

// src: PC_PDB_2019 0x142169c60
template<>
UnboxArgV1_169c60<double, double>::~UnboxArgV1_169c60()
{
    if (!this->vm->exceptionRaised)
        this->result->SetNumber(a0);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_double_Scaleform_GFx_AS3_Value_dtor

// @f4 0x142169ca0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_double_double_dtor {
namespace Scaleform { namespace GFx { namespace AS3 {

struct VMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ValueData data;

    void SetNumber(double value)
    {
        ValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

template<class T>
class UnboxArgV0_169ca0
{
public:
    VMState* vm;
    Value* result;
};

template<class T0, class T1>
class UnboxArgV1_169ca0 : public UnboxArgV0_169ca0<T0>
{
public:
    T1 a0;
    ~UnboxArgV1_169ca0();
};

// src: PC_PDB_2019 0x142169ca0
template<>
UnboxArgV1_169ca0<double, double>::~UnboxArgV1_169ca0()
{
    if (!this->vm->exceptionRaised)
        this->result->SetNumber(a0);
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_double_double_dtor

// @f4 0x142169ce0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_Array_Value {
struct Object_169ce0;
struct VM;
struct Array;

struct Object_169ce0
{
    VM* m0;
    void* m8;
    Array* m10;
};

struct VM
{
    uint8_t pad0[0xa8];
    unsigned char ma8;
};

struct Array
{
    uint8_t pad0[0x20];
    int RefCount;
};

extern "C" void* Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void*, void*);
extern "C" void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

// src: PC_PDB_2019 0x142169ce0
void Scaleform_GFx_AS3_UnboxArgV1_dtor_Array_Value(Object_169ce0* apArg1)
{
    if (apArg1->m0->ma8 == 0)
    {
        void* value4 = apArg1->m8;
        Array* value3 = apArg1->m10;
        if (value3 != 0)
        {
            value3->RefCount = (value3->RefCount + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(value4, value3);
        if (value3 != 0)
        {
            if ((((unsigned __int64)value3) & 1) == 0)
            {
                if ((value3->RefCount & 0x3fffff) != 0)
                {
                    value3->RefCount = value3->RefCount - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3);
                }
            }
        }
    }
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Array*)((uint8_t*)apArg1->m10 - 1);
            return;
        }
        if ((apArg1->m10->RefCount & 0x3fffff) != 0)
        {
            void* value8 = apArg1->m10;
            apArg1->m10->RefCount = apArg1->m10->RefCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value8);
            return;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_Array_Value

// @f4 0x142169d80
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Array_long {
struct Object;
struct VM;
struct Array;

struct Object
{
    VM* m0; // +0x0
    void* m8; // +0x8
    Array* m10; // +0x10
};

struct VM
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Array
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void* Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void*, void*);
void* Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void Scaleform_GFx_AS3_UnboxArgV1_dtor_fl_Array_long(Object* apArg1)
{
    if (apArg1->m0->ma8 == 0)
    {
        void* value4 = apArg1->m8;
        Array* value3 = apArg1->m10;
        if ((&apArg1->m10)[0] != 0)
        {
            void* value = apArg1->m8;
            void* value2 = apArg1->m10;
            apArg1->m10->m20 = (apArg1->m10->m20 + 1) & 0x8fbfffff;
            value3 = (Array*)value2;
            value4 = value;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(value4, value3);
        if ((value3 != 0 && (((unsigned __int64)value3) & 1) == 0) && (value3->m20 & 0x3fffff) != 0)
        {
            value3->m20 = value3->m20 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value3);
        }
    }
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Array*)((uint8_t*)apArg1->m10 - 1);
            return;
        }
        if ((apArg1->m10->m20 & 0x3fffff) != 0)
        {
            void* value8 = (&apArg1->m10)[0];
            apArg1->m10->m20 = apArg1->m10->m20 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value8);
            return;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Array_long

// @f4 0x142169e20
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Class {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0; // +0x0
    void* m8; // +0x8
    Object4* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_Class(void*, void*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);
void Scaleform_GFx_ASStringNode_ReleaseNode(void*);

void Scaleform_GFx_AS3_UnboxArgV1_dtor_Class(Object* apArg1)
{
    void* value = apArg1->m18;
    if (--apArg1->m18->m18 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(value);
    }
    if (apArg1->m0->ma8 == 0)
    {
        Object4* value5 = apArg1->m10;
        void* value6 = apArg1->m8;
        if (apArg1->m10 != 0)
        {
            void* value3 = apArg1->m8;
            void* value4 = apArg1->m10;
            apArg1->m10->m20 = (apArg1->m10->m20 + 1) & 0x8fbfffff;
            value5 = (Object4*)value4;
            value6 = value3;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Class(value6, value5);
        if ((value5 != 0 && (((unsigned __int64)value5) & 1) == 0) && (value5->m20 & 0x3fffff) != 0)
        {
            value5->m20 = value5->m20 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value5);
        }
    }
    if (apArg1->m10 != 0)
    {
        if ((((unsigned __int64)apArg1->m10) & 1) != 0)
        {
            apArg1->m10 = (Object4*)((uint8_t*)apArg1->m10 - 1);
            return;
        }
        if ((apArg1->m10->m20 & 0x3fffff) != 0)
        {
            void* value10 = apArg1->m10;
            apArg1->m10->m20 = apArg1->m10->m20 - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(value10);
            return;
        }
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_Class

// @f4 0x142169f80
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_XML {
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_Object(void* value, void* object);
extern "C" void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);

namespace Scaleform { namespace GFx { namespace AS3 {

namespace Instances { namespace fl {
class XML
{
public:
    uint8_t pad0[0x20];
    uint32_t RefCount;
};
}}

class VM
{
public:
    uint8_t pad0[0xa8];
    uint8_t HandleException;
};

template <class T>
class SPtr_169f80
{
public:
    T* pObject;
};

class Value;

class UnboxArgV1_169f80
{
public:
    ~UnboxArgV1_169f80();
    VM* vm;
    Value* result;
    SPtr_169f80<Instances::fl::XML> value;
    const Value* source;
};

// src: PC_PDB_2019 0x142169f80
UnboxArgV1_169f80::~UnboxArgV1_169f80()
{
    if (vm->HandleException == 0)
    {
        Value* resultValue = result;
        Instances::fl::XML* object = value.pObject;
        if (object != 0)
        {
            object->RefCount = (object->RefCount + 1) & 0x8fbfffff;
        }
        Scaleform_GFx_AS3_Value_AssignUnsafe_Object(resultValue, object);
        if (object != 0)
        {
            if ((((uintptr_t)object) & 1) == 0)
            {
                if ((object->RefCount & 0x3fffff) != 0)
                {
                    object->RefCount = object->RefCount - 1;
                    Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(object);
                }
            }
        }
    }
    Instances::fl::XML* old = value.pObject;
    if (old != 0)
    {
        if ((((uintptr_t)old) & 1) != 0)
        {
            value.pObject = (Instances::fl::XML*)((uint8_t*)old - 1);
            return;
        }
        if ((old->RefCount & 0x3fffff) != 0)
        {
            old->RefCount = old->RefCount - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(old);
        }
    }
}

}}}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_XML

// @f4 0x14216a0c0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_ASString {

struct VM
{
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct Holder
{
    VM* owner;
    void* context;
    ASStringNode* second;
    ASStringNode* first;
};

extern "C" void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* item);
extern "C" void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* context, void* key);

void Scaleform_GFx_AS3_UnboxArgV1_dtor_ASString(Holder* holder)
{
    ASStringNode* first = holder->first;
    if (--first->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(first);

    if (holder->owner->flagA8 == 0)
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(holder->context, &holder->second);

    ASStringNode* second = holder->second;
    if (--second->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode(second);
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_ASString

// @f4 0x14216a110
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_ASString_Value {
struct VM
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};


struct Object
{
    VM* unknown000;
    void* unknown008;
    ASStringNode* unknown010;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* object, ASStringNode** counter);
void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* counter);

void Scaleform_GFx_AS3_UnboxArgV1_dtor_ASString_Value(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(object->unknown008, &object->unknown010);
    }
    ASStringNode* counter = object->unknown010;
    if (--counter->RefCount == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(counter);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_dtor_ASString_Value

// @f4 0x14216a150
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_long_dtor {
struct Source
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Counter
{
    uint8_t unknown000[0x18];
    uint32_t unknown018;
};

struct Object
{
    Source* unknown000;
    void* unknown008;
    Counter* unknown010;
};

void Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(void* object, Counter** counter);
void Scaleform_GFx_ASStringNode_ReleaseNode(Counter* counter);

void Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_long_dtor(Object* object)
{
    if (object->unknown000->unknown0a8 == 0)
    {
        Scaleform_GFx_AS3_Value_AssignUnsafe_ASString(object->unknown008, &object->unknown010);
    }
    Counter* counter = object->unknown010;
    if (--counter->unknown018 == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(counter);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_Scaleform_GFx_ASString_long_dtor

// @f4 0x14216a1b0
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_Scaleform_GFx_ASString_dtor {

void Scaleform_GFx_ASStringNode_ReleaseNode(RefCounted*);

struct VM {
    uint8_t unk00[0xa8];
    uint8_t flagA8;
};

struct VU {
    uint8_t first;
    uint8_t unk01[0xf];
};

struct Value {
    uint32_t flags;
    uint8_t unk04[0xc];
    VU payload;
};

struct Context {
    VM* observed;
    Value* target;
    uint8_t byte10;
    uint8_t unk11[7];
    ASStringNode* refObj;
};

void Scaleform_GFx_AS3_UnboxArgV1_bool_Scaleform_GFx_ASString_dtor(Context* context)
{
    ASStringNode* ref = context->refObj;
    if (--ref->RefCount == 0)
        Scaleform_GFx_ASStringNode_ReleaseNode((RefCounted*)ref);

    if (context->observed->flagA8 == 0)
    {
        Value* target = context->target;
        uint8_t first = context->byte10;
        target->flags = (target->flags & 0xffffffe1u) | 1u;
        VU payload;
        payload.first = first;
        target->payload = payload;
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_Scaleform_GFx_ASString_dtor

// @f4 0x14216a210
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_Scaleform_GFx_AS3_Value_dtor {
// src: PC_PDB_2019 0x14216a210 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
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

void Scaleform_GFx_AS3_UnboxArgV1_bool_Scaleform_GFx_AS3_Value_dtor(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_Scaleform_GFx_AS3_Value_dtor

// @f4 0x14216a250
namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_double_dtor {
// src: PC_PDB_2019 0x14216a250 (AS3 UnboxArgV1/V2/V3<bool, ...>::~UnboxArg)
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

void Scaleform_GFx_AS3_UnboxArgV1_bool_double_dtor(UnboxArgV1Bool *self)
{
    if (!self->vm->HandleException) {
        Value *out = self->result;
        bool converted = self->r;
        out->SetBool(converted);
    }
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV1_bool_double_dtor

// @f4 0x14216a2c0
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_Scaleform_GFx_AS3_Value_long_dtor {
// src: PC_PDB_2019 0x14216a2c0
// Scaleform AS3 UnboxArgV2<long, Scaleform::GFx::AS3::Value const&, long>'s destructor: unless the VM is handling an exception, stores the returned long into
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
UnboxArgV2<long, Scaleform::GFx::AS3::Value const&, long>::~UnboxArgV2()
{
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_long_Scaleform_GFx_AS3_Value_long_dtor

// @f4 0x14216a300
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_double_double_double_dtor {
// src: PC_PDB_2019 0x14216a300
// Scaleform AS3 UnboxArgV2<double, double, double>'s destructor: unless the VM is handling an exception, stores the returned double into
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
        kThisKind = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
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
UnboxArgV2<double, double, double>::~UnboxArgV2()
{
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_double_double_double_dtor

// @f4 0x14216a380
namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_bool_Value {
// src: PC_PDB_2019 0x14216a380
// Scaleform AS3 UnboxArgV2<bool, Scaleform::GFx::AS3::Value const&, Scaleform::GFx::AS3::Value const&>'s destructor: unless the VM is handling an exception, stores the returned bool into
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
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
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
UnboxArgV2<bool, Scaleform::GFx::AS3::Value const&, Scaleform::GFx::AS3::Value const&>::~UnboxArgV2()
{
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_UnboxArgV2_dtor_bool_Value

// @f4 0x14216a3d0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ArgumentError_dtor {
// src: PC_PDB_2019 0x14216a3d0
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) ArgumentError : public Traits
					{
					public:
						~ArgumentError();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216a3d0
Scaleform::GFx::AS3::ClassTraits::fl::ArgumentError::~ArgumentError()
{
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_ArgumentError_dtor

// @f4 0x14216a430
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Array_dtor {
// src: PC_PDB_2019 0x14216a430
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) Array : public Traits
					{
					public:
						~Array();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216a430
Scaleform::GFx::AS3::ClassTraits::fl::Array::~Array()
{
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Array_dtor

// @f4 0x14216a4b0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_dtor {
struct Owner;
struct SubPart;

struct Array {
    uint8_t unk00[0x58];
    int32_t SA_DefaultValue_Flags;
    uint8_t unk5c[0x1c];
    uint8_t unk78;
    uint8_t unk79[0x1f];
    uint8_t unk98;
};
void Scaleform_HashSetBase_dtor_uint64(SubPart*);
void Scaleform_ArrayDataBase_dtor_Value_AllocatorDH(SubPart*);
void Scaleform_GFx_AS3_Value_ReleaseWeakRef(uint32_t*);
void Scaleform_GFx_AS3_Value_ReleaseInternal(uint32_t*);
void Scaleform_GFx_AS3_Instance_dtor(Owner*);

void Scaleform_GFx_AS3_Instances_fl_Array_dtor(Array* object)
{
    Scaleform_HashSetBase_dtor_uint64((SubPart*)&object->unk98);
    Scaleform_ArrayDataBase_dtor_Value_AllocatorDH((SubPart*)&object->unk78);

    int32_t flags = object->SA_DefaultValue_Flags;
    if ((flags & 0x1f) > 9)
    {
        uint8_t highBit = static_cast<uint8_t>(static_cast<uint32_t>(flags) >> 9);
        if (highBit & 1)
            Scaleform_GFx_AS3_Value_ReleaseWeakRef((uint32_t*)&object->SA_DefaultValue_Flags);
        else
            Scaleform_GFx_AS3_Value_ReleaseInternal((uint32_t*)&object->SA_DefaultValue_Flags);
    }
    return Scaleform_GFx_AS3_Instance_dtor((Owner*)object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Array_dtor

// @f4 0x14216a530  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:817
namespace ns_Scaleform_GFx_AS3_Instances_fl_AttrGetFirst_dtor {
extern char Scaleform_GFx_AS3_Instances_fl_AttrGetFirst_vftable;
extern char Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable;

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);

struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct AttrGetFirst {
    void* vtable;
    char unk08[8];
    void* First;
};

void Scaleform_GFx_AS3_Instances_fl_AttrGetFirst_dtor(AttrGetFirst* self)
{
    self->vtable = &Scaleform_GFx_AS3_Instances_fl_AttrGetFirst_vftable;

    void* ref = self->First;
    if (ref != 0)
    {
        if (((uintptr_t)ref & 1) != 0)
        {
            self->First = (void*)((uintptr_t)ref - 1);
        }
        else
        {
            RefCounted* obj = (RefCounted*)ref;
            uint32_t flags = obj->flags;
            if ((flags & 0x3fffff) != 0)
            {
                obj->flags = flags - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }

    self->vtable = &Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_AttrGetFirst_dtor

// @f4 0x14216a590
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Boolean_dtor {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: Scaleform SDK (garbage-collected ref count: count in the low 22 bits)
template <int Stat>
class RefCountBaseGC
{
public:
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const throw();

    char m_pad[0x20];
    uint32_t RefCount;  // +0x20
};

// src: Scaleform SDK (AS3 strong pointer; a set low bit marks a pointer that holds no reference)
template <class T>
class SPtr
{
public:
    ~SPtr()
    {
        if (pObject)
        {
            if ((size_t)pObject & 1)
                pObject = (T*)((size_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

// src: RTTI
class Traits
{
public:
    virtual ~Traits() throw();

    char m_pad[0xc0];
};

namespace InstanceTraits {
// src: RTTI
class Traits : public RefCountBaseGC<328>
{
};
}

namespace ClassTraits {
// src: RTTI
class Traits : public AS3::Traits
{
public:
    SPtr<InstanceTraits::Traits> ITraits;  // +0xc8
};

namespace fl {
// src: RTTI
class Object : public ClassTraits::Traits
{
};

// src: RTTI
class __declspec(novtable) Boolean : public fl::Object
{
public:
    virtual ~Boolean();
};

// src: PC_PDB_2019 0x14216a590
Boolean::~Boolean()
{
}

}  // fl
}  // ClassTraits
}  // AS3
}  // GFx
}  // Scaleform
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Boolean_dtor

// @f4 0x14216a630
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Catch_dtor {
// src: PC_PDB_2019 0x14216a630
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) Catch : public Traits
					{
					public:
						~Catch();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216a630
Scaleform::GFx::AS3::ClassTraits::fl::Catch::~Catch()
{
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Catch_dtor

// @f4 0x14216a6c0
namespace ns_Scaleform_GFx_AS3_Instances_CheckTypeTF_dtor {
struct Owner;

extern void* Scaleform_GFx_AS3_Instances_FunctionBase_vftable;
void Scaleform_GFx_AS3_Instance_dtor(Owner*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);

struct RefCounted
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct CheckTypeTF
{
    void* vtable;
    uint64_t _pRCC;
    uint64_t pNext;
    uint64_t pPrev;
    uint64_t unk20;
    uint64_t pTraits;
    uint64_t DynAttrs;
    uint64_t pUserDataHolder;
    uint64_t Prototype;
};

void Scaleform_GFx_AS3_Instances_CheckTypeTF_dtor(CheckTypeTF* object)
{
    object->vtable = &Scaleform_GFx_AS3_Instances_FunctionBase_vftable;

    uint64_t handle = object->Prototype;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->Prototype = handle - 1;
            Scaleform_GFx_AS3_Instance_dtor((Owner*)object);
            return;
        }

        RefCounted* ref = (RefCounted*)handle;
        uint32_t count = ref->refCount;
        if ((count & 0x3fffff) != 0)
        {
            ref->refCount = count - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(ref);
        }
    }

    Scaleform_GFx_AS3_Instance_dtor((Owner*)object);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_CheckTypeTF_dtor

// @f4 0x14216a730  Scaleform/gfx/as3/obj/as3_obj_xml.cpp:843
namespace ns_Scaleform_GFx_AS3_Instances_fl_ChildGetFirst_dtor {
extern char Scaleform_GFx_AS3_Instances_fl_ChildGetFirst_vftable;
extern char Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable;

void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void* object);

struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct ChildGetFirst {
    void* vtable;
    char unk08[8];
    void* First;
};

void Scaleform_GFx_AS3_Instances_fl_ChildGetFirst_dtor(ChildGetFirst* self)
{
    self->vtable = &Scaleform_GFx_AS3_Instances_fl_ChildGetFirst_vftable;

    void* ref = self->First;
    if (ref != 0)
    {
        if (((uintptr_t)ref & 1) != 0)
        {
            self->First = (void*)((uintptr_t)ref - 1);
        }
        else
        {
            RefCounted* obj = (RefCounted*)ref;
            uint32_t flags = obj->flags;
            if ((flags & 0x3fffff) != 0)
            {
                obj->flags = flags - 1;
                Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(obj);
            }
        }
    }

    self->vtable = &Scaleform_GFx_AS3_Instances_fl_XMLElement_CallBack_vftable;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_ChildGetFirst_dtor

// @f4 0x14216a820
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Date_dtor {
// src: PC_PDB_2019 0x14216a820
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) Date : public Traits
					{
					public:
						~Date();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216a820
Scaleform::GFx::AS3::ClassTraits::fl::Date::~Date()
{
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Date_dtor

// @f4 0x14216a8b0
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_DefinitionError_dtor {
// src: PC_PDB_2019 0x14216a8b0
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) DefinitionError : public Traits
					{
					public:
						~DefinitionError();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216a8b0
Scaleform::GFx::AS3::ClassTraits::fl::DefinitionError::~DefinitionError()
{
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_DefinitionError_dtor

// @f4 0x14216a910
namespace ns_Scaleform_DelegatedFile_dtor {
struct DelegatedFile;

struct DelegatedFile
{
    uint8_t pad0[0x10];
    void* pFile; // +0x10
};

void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);

void Scaleform_DelegatedFile_dtor(DelegatedFile* apArg1)
{
    if (apArg1->pFile != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pFile);
    }
    Scaleform_RefCountImplCore_dtor(apArg1);
}
}   // namespace ns_Scaleform_DelegatedFile_dtor

// @f4 0x14216a940
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Domain_dtor {
// src: PC_PDB_2019 0x14216a940
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) Domain : public Traits
					{
					public:
						~Domain();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216a940
Scaleform::GFx::AS3::ClassTraits::fl::Domain::~Domain()
{
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Domain_dtor

// @f4 0x14216a9c0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Domain_dtor {
struct Manager;
struct Owner;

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
    virtual void Free(void* block);
};

extern Manager* Scaleform_Memory_pGlobalHeap;

struct RefBlock
{
    uint32_t unk00;
    uint32_t unk04;
    long refCount;
};

struct SharedBlock
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t flags;
};

struct Domain
{
    uint8_t unk00[0x40];
    uint64_t VMDomain;
    uint64_t Path;
    void* FileData_Data_Data;
};
void Scaleform_GFx_AS3_Instance_dtor(Owner*);
void Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(void*);

void Scaleform_GFx_AS3_Instances_fl_Domain_dtor(Domain* object)
{
    (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(object->FileData_Data_Data);

    RefBlock* refBlock = (RefBlock*)(object->Path & ~(uint64_t)3);
    if (_InterlockedDecrement(&refBlock->refCount) == 0)
        (*reinterpret_cast<MemoryHeap**>(&Scaleform_Memory_pGlobalHeap))->Free(refBlock);

    uint64_t handle = object->VMDomain;
    if (handle != 0)
    {
        if ((handle & 1) != 0)
        {
            object->VMDomain = handle - 1;
            Scaleform_GFx_AS3_Instance_dtor(reinterpret_cast<Owner*>(object));
            return;
        }

        SharedBlock* block = (SharedBlock*)handle;
        uint32_t flags = block->flags;
        if ((flags & 0x3fffff) != 0)
        {
            block->flags = flags - 1;
            Scaleform_GFx_AS3_RefCountBaseGC_328_ReleaseInternal(block);
        }
    }

    Scaleform_GFx_AS3_Instance_dtor(reinterpret_cast<Owner*>(object));
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Domain_dtor

// @f4 0x14216aa60
namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Error_dtor {
// src: PC_PDB_2019 0x14216aa60
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			template <int STAT>
			class RefCountBaseGC
			{
			public:
				char m_pad[0x20];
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

			template <class T>
			class SPtr
			{
			public:
				T* pObject;

				~SPtr() throw()
				{
					if (pObject != 0)
					{
						if (reinterpret_cast<uintptr_t>(pObject) & 1)
							pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
						else
							pObject->Release();
					}
				}
			};

			class Traits
			{
			public:
				virtual ~Traits();
			};

			namespace ClassTraits
			{
				namespace fl
				{
					class __declspec(novtable) Error : public Traits
					{
					public:
						~Error();

						char m_pad[0xC0];
						SPtr<RefCountBaseGC<328> > m_sp;
					};
				}
			}
		}
	}
}

// src: PC_PDB_2019 0x14216aa60
Scaleform::GFx::AS3::ClassTraits::fl::Error::~Error()
{
}
}   // namespace ns_Scaleform_GFx_AS3_ClassTraits_fl_Error_dtor

// @f4 0x14216aae0
namespace ns_Scaleform_GFx_AS3_Instances_fl_Error_dtor {
// addr: 0x14216aae0
// src: FUN

struct ASStringNode
{
    char pad00[0x18];
    uint32_t refCount;
};

void Scaleform_GFx_ASStringNode_ReleaseNode(ASStringNode* node);

struct Error
{
    char pad00[0x40];
    ASStringNode* message;
    ASStringNode* name;
};

void Scaleform_GFx_AS3_Instance_dtor(Error* holder);

void Scaleform_GFx_AS3_Instances_fl_Error_dtor(Error* holder)
{
    auto first2 = holder->name;
    if (--first2->refCount == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(first2);
    }
    auto second2 = holder->message;
    if (--second2->refCount == 0)
    {
        Scaleform_GFx_ASStringNode_ReleaseNode(second2);
    }
    Scaleform_GFx_AS3_Instance_dtor(holder);
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Error_dtor
